# PSC-ChronoFabric

## 1. プロジェクト概要

**PSC-ChronoFabric は、FPGA の中に専用の回路として作る論理回路を、コンピュータ上で仮想的に動かすプロジェクトです。** たとえば、合図を受けるたびに数を一つ増やすカウンターは、今の数と入力から次の数を計算すれば、プログラムでも同じように動かせます。

その計算を担当するのが、RISC-V を採用した CPU_V1 です。専用アクセラレータ **PSC Logic Engine（PLE）** は、**VLIW（Very Long Instruction Word、超長命令語）** 形式の命令を実行します。PLE の RTL は 1・2・4・8 PE に対応します。Tang Nano 20K 向けの SD ブート構成は、**PLE 1 基、内部の演算器 1 PE** です。過去の図や資料では、旧名称の「PSC-FPGA」を使っています。

[![Phase 4B の構成図。RISC-V CPU が PLE を制御し、最大 8 基の演算器が回路の次の状態を計算する。](docs/PSC-FPGA.png)](docs/PSC-FPGA.png)

現行の SDRAM 版 PLE は **1,024 命令行、各 512 ワードの状態バンク 2 面**を持ちます。1 命令行には搭載 PE 数と同じ数の 64 ビットスロットがあります。Tang Nano 20K 向けの既定容量は **I-Cache 8 KiB、D-Cache 4 KiB、PLE 専用キャッシュ 8 KiB** です。8 PE のチップシミュレーションでは、合計 64 KiB の PLE 専用キャッシュを PE ごとのバンクに分けます。PLE と CPU のキャッシュは共通の AXI ブリッジから SDRAM にアクセスします。 [ボードトップの RTL](hardware/rtl/tang20k/top/PSC_ONE_Chip.v) · [SDRAM の構成](docs/evaluation.md#ple-sdram)

Tang Mega 138K 向けの DDR3 版では、8 PE と 64 KiB の専用キャッシュを使ったチップの RTL シミュレーションで、**大型の全結合ネットで毎秒約 2,685 推論、10 万ニューロンの SNN で 1 ステップ 21.730 ms、4×4 の Ising 焼きなましで 512 スイープ 567.267 ms** でした。[回路別の性能と計測区間](docs/tang138k-sv-performance.md)

[L1・共有 L2 搭載後の Tang Mega 138K 実機](#tang-mega-138k-の-snn-実機測定)では、10 万ニューロンの状態を共有 L2 に保持し、PLE 60 MHz で **常駐更新 79.50 Hz、全結果の回収込み 41.93 Hz** を確認しました。

### ASAP7 による ASIC 評価

1 GHz で配置配線した各ブロックを寄生抽出後に解析しました。**PLE は全 4 構成が 1 GHz を満たし、1.5 GHz は CPU を含む全構成で未達**でした。Fmax はセットアップ・ホールドの両方に合格した最高の解析点です。電力は全構成が合格した 500 MHz での推定値です。

| 評価対象 | Fmax (MHz) | コア面積 (mm²) | 電力 @ 500 MHz (mW) |
|---|---:|---:|---:|
| PSC-RV32IM | 951.47 | 0.01198100 | 7.549 |
| PLE 1 PE | 1,025.22 | 0.00407056 | 2.894 |
| PLE 2 PE | 1,174.54 | 0.00610132 | 4.323 |
| PLE 4 PE | 1,177.72 | 0.01033370 | 7.219 |
| PLE 8 PE | 1,139.73 | 0.01890930 | 12.696 |

ASAP7 は研究用の予測 PDK です。外部メモリとキャッシュは集計から除外しました。[評価条件・周波数別の結果・レイアウト](ASIC/README.md)

### FABulous FPGA の ASAP7 評価

構成メモリ・制御回路、スイッチマトリクス、プログラマブル配線、内部 I/O・終端タイルを含むファブリックを配置配線しました。全 3 構成で詳細配線 DRC 違反は 0 件でした。

| LUT4 数 | コア面積 (mm²) | LUT4/mm² |
|---:|---:|---:|
| 128 | 0.0379517 | 3,373 |
| 512 | 0.126860 | 4,036 |
| 2,048 | 0.460823 | 4,444 |

CPU と PLE 8 PE の単体コア面積の合計は 0.0308903 mm² です。最大構成の密度で約 137 LUT4 分の面積に相当します。統合に必要な面積は含まず、機能の等価性も示しません。ユーザー回路の Fmax と実効電力は未評価です。[評価結果・条件・GDSII](ASIC/README.md#fabulous-fpga)

## 2. 開発の背景と目的

機器の制御では、「入力によってどんな結果が出るか」と「その結果がいつ出るか」の両方が重要です。たとえばセンサーの値を一定間隔で読み取るなら、次の読み取りまでに今回の処理を終える必要があります。

このプロジェクトでは、回路設計の動きを一回の更新ごとに再現し、その処理がどの速さで間に合うかを調べます。設計を変えるたびに対象回路を FPGA に配置し直す工程を、プログラムの変換と実行で置き換えられる範囲を探っています。

## 3. ChronoFabricの仕組み

1. 回路を記述する言語 SystemVerilog で書かれた設計を、CPU で動くプログラムや PLE 向けの命令に変換します。
2. PLE 向けの変換では、コンパイラが計算の順序を調べ、互いの結果を待つ必要がない演算を一つの VLIW 命令にまとめます。たとえば、別々のカウンターの次の値は同時に計算できます。実行時は CPU が入力を渡し、PLE の各演算器が命令に割り当てられた計算を進めます。
3. 計算がそろうと、次の値をまとめて反映します。たとえばカウンターの現在値が 7 なら、その回の計算は 7 を基準に行い、更新で 8 に進みます。

SV2Rust の AUTO は、展開した回路と対象ハードウェアに一致する測定プロファイルから、**変換時に** CPU 単体または PLE と実行 PE 数を選びます。生成したコードは各 tick で同じ方式を使います。測定値がない組み合わせでは CPU 単体を選びます。 [比較表とプロファイル作成手順](docs/sv2rust-auto-performance.md)

この一回の更新を **1 tick（ティック）** と呼びます。仮想論理回路の動作周波数は、この更新を 1 秒間に何回行うかを表します。1 kHz で動かす場合は、1 ミリ秒ごとに 1 tick を処理します。

[![チップの RTL シミュレーション波形。外部クロック PLE_CLK に合わせて、GPIO に出力されるカウンター値が 1 ずつ増える。](docs/PLE_counter.png)](docs/PLE_counter.png)

図は、8 ビットのカウンターを PLE で動かしたときのチップの RTL シミュレーション波形です。外部クロック `PLE_CLK` の立ち上がりを合図に 1 tick 進み、計算後のカウンター値が `PLE_GPIO[31:0]` に出力されます。バス表示では値が 0、1、2、…と増え、その下のビット別表示では最下位ビット `PLE_GPIO[0]` が更新ごとに反転します。図をクリックすると原寸で表示できます。[シミュレーションの実行手順](#systemverilog回路をcpu_v1で実行する)

## 4. 従来のFPGAとの違い

| 方式 | どう動くか | 規模と速度を左右するもの |
| --- | --- | --- |
| 一般的な CPU | 決められた演算器やメモリを使い、プログラムの命令に従って処理を進めます。 | 1 回の処理に必要な命令やメモリへのアクセスが増えると、時間がかかります。 |
| 従来の FPGA | 書き換え可能な論理素子と配線を設定して、設計した回路をチップ上に作ります。独立した部分は同時に動きます。 | 回路が大きくなると、より多くの論理素子や配線を使います。動作周波数は、信号が経路を伝わる時間などで決まります。 |
| PSC-ChronoFabric | FPGA 上の CPU と PLE で対象回路の動きを計算します。PLE の VLIW 命令では、演算器ごとの処理をまとめて指定します。 | 同じ実行基盤では、1 tick に必要な計算やデータのやりとりが増えるほど、維持できる更新周波数は下がる傾向があります。 |

PLE で独立した演算を並列に進めると、1 tick にかかる時間を短縮できます。効果は、並列に処理できる演算の量と、CPU と PLE の間でデータを渡す時間に左右されます。

## 5. 主な特徴

- **回路の動作を更新ごとに照合できます。** 同じ入力を元の SystemVerilog と変換後のプログラムに与え、各 tick の出力を比べます。
- **処理時間から、更新できる速さを見積もれます。** Rust 版 PSC-OS で動く回路プログラムでは、CPU のクロック数を数えて各 tick の処理時間を求めます。平均だけでなく、測定中に最も時間がかかった tick も記録します。
- **指定した周期に間に合ったかを監視できます。** 目標周波数を指定して実行し、処理の開始が遅れた時間も含めて、期限を超えた回数と最大の超過時間を確認できます。ここでいうリアルタイム性は、必要な周期内に更新を終えられることです。

## 6. 性能評価と実機動作実績

### Tang Mega 138K の SNN 実機測定

Rust 版 PSC-OS 上で、Andes AE350（**CPU 800 MHz**）の `SNNCPU.ELF` と、8 PE（**PLE 用 Fabric 60 MHz**）の `SNNPLE.ELF` を比較しました。各 PE の命令 L1 は 256 行、共有 L2 は 256 KiB、8 バンク、1 ライン 256 ビットです。10 万ニューロンを 1 回ずつ更新する処理を 1 sweep とし、両実装で 8 sweep ずつ測定しました。

#### 実機の Timing Report

| 測定項目 | SNNCPU（800 MHz） | SNNPLE（60 MHz） |
|---|---:|---:|
| 平均演算クロック数（実測） | 2,481,250.38 CPU clk/sweep | 754,064.50 PLE busy clk/sweep |
| 演算時間（換算） | 3.102 ms/sweep | 12.568 ms/sweep |
| 演算更新周波数 | 322.42 Hz | 79.57 Hz |
| 常駐更新周波数（起動・完了応答込み） | — | 79.50 Hz |
| E2E 更新周波数（PLE は全結果の回収込み） | 238.49 Hz | 41.93 Hz |
| E2E ニューロン更新数/秒 | 23,849,338 | 4,192,898 |
| 演算結果の不一致（語） | 0 / 200,000 | 0 / 200,000 |

演算時間は実機で測った平均クロック数を各動作周波数で割った換算値です。更新周波数は各計測区間の平均所要時間の逆数で、1 Hz は毎秒 1 sweep に相当します。PLE の演算は 60 MHz の busy カウンタ、常駐更新と E2E は 800 MHz の CPU サイクルカウンタで計測しました。初期化、UART 出力、正解照合は計測から除いています。

CPU 版の E2E は、入出力を含む各タイルの処理時間を 1 sweep 分合計した値です。[CPU 版の計測処理](user_rtl/spiking_neural_network/pscos.rs)

PLE の**常駐更新**は、状態を L2 に保持したまま入力を設定し、実行を開始して完了応答を受け取るまでです。**E2E** には、さらに毎 sweep で全 100,000 ニューロンの状態を CPU に読み戻す時間を含めます。[常駐版の計測処理](user_rtl/spiking_neural_network/resident.rs)

- **実行速度**は CPU 単独版が演算で **4.05 倍**、E2E で **5.69 倍**高速でした。
- **1 クロック当たりの更新数**は PLE が CPU の **3.29 倍**で、1 sweep の演算クロック数は **69.6% 減少**しました。CPU と PLE では 1 クロックの長さが異なるため、実時間では CPU のほうが短くなります。
- **PLE の実機構成間の比較**では、初期のタイル別実行の E2E **2.14 Hz** から今回の **41.93 Hz** へ、約 **19.6 倍**に向上しました。キャッシュ構成、タイルの並列実行、状態の常駐化、動作周波数の変更を含む比較です。

#### キャッシュの実測値と RTL シミュレーションの照合

| PLE の実機カウンタ | 結果 |
|---|---:|
| 命令 L1 ヒット率（初回 / 定常時） | 80% / 100% |
| 共有 L2 ヒット率 | 100% |
| PLE からの DDR3 読み出し / 書き込み（8 sweep 合計） | 0 回 / 0 回 |

10 万ニューロンの状態を共有 L2 に常駐させることで、初期化後の 8 sweep を PLE から DDR3 にアクセスせずに連続更新できました。CPU や OS の DDR3 アクセスはこの集計に含みません。

平均演算クロック数は、[同じ 60 MHz 構成の RTL シミュレーション](docs/ae350-ple-hierarchy/split.md)と FPGA 実機で **ともに 754,064.50 busy clk/sweep** と完全に一致しました。全結果回収込みの E2E は RTL バス試験で 48.55 Hz、実機で 41.93 Hz でした。RTL バス試験には AE350 の命令実行と OS の処理時間を含みません。

### Tang Mega 138K の一般 SV・ニューラルネット・Ising

2026 年 12 月 21 日に Tang 138K の 8 バンク版 RTL を再評価しました。**PLE 80 MHz、AE350 側の AHB バスモデル 50 MHz、DDR3 機能モデル**を使い、初期化を除いて入出力と完了確認を計時しています。AE350 の命令実行と OS は含みません。以下は 80 MHz 構成のシミュレーション結果で、この構成の実機性能は未測定です。

| 対象 | 有効 8 PE での結果 | 計測した処理 |
|---|---:|---|
| カウンター | 7.727 µs/tick | 毎回カウント |
| 画像処理 | 88.329 µs/tick | 4 画素が有効なら約 45,285 画素/秒 |
| モーター制御 | 113.823 µs/tick | 4 軸同時更新、1 PE 比 5.68 倍 |
| 小型ネット 2 → 4 → 2 | 24.316 µs/tick | 連続入力で約 41,126 推論/秒 |
| 大型ネット 2 → 16 → 64 → 16 → 2 | 372.405 µs/tick | 連続入力で約 2,685 推論/秒 |
| SNN 10 万ニューロン | 21.730 ms/ステップ | 全状態を毎回回収すると 24.357 ms |
| Ising 4×4・混合結合 | 548.612 µs/半スイープ | 開始・一時停止を含む 512 スイープは 567.267 ms |

- 一般 SV は **48 条件中 45 条件**で元の SV と全 74,664 出力語が一致しました。1 PE と比較できた 22 条件中 19 条件で高速化し、速度比の中央値は **1.84 倍**でした。大型ネットの 1 PE は容量超過、除算回路の 1・8 PE は命令未対応です。
- **Ising** は 4×4 の全 2,122 tick が一致し、混合結合と強磁性でそれぞれ基底エネルギー −20、−24 に達しました。8×8 の全展開は容量超過です。別途、256×256 の最初の 1 スイープをタイルに分けて測ると、MMIO 転送と PLE 実行の合計は **1,120.520 ms** でした。ホスト側の近傍収集と集計を除く値です。
- 追加回路は 18 条件中 16 条件で全出力が一致し、大型ネットと CPU 模擬回路の 1 PE は容量を超えました。SD 系は SPI 単体が 8 PE で **27.176 µs/tick**、制御回路全体は 1・8 PE とも容量超過です。

[全回路の性能と測定手順](docs/tang138k-sv-performance.md) · [回帰試験と測定 CSV](docs/ple-regression-20261221/README.md)

[AE350 の L1・共有 L2 常駐版](docs/ae350-ple-hierarchy/README.md) では、10 万ニューロン × 8 sweep の更新を起動・応答込みで平均 9.431 ms、全状態の読み戻し込みで 14.782 ms と測定しました。PLE 80 MHz の RTL バス試験で、この構成の実機の所要時間は未測定です。Tang 138K の CPU は既定 800 MHz 設定です。[80 MHz との比較と配置配線の判定](docs/ae350-ple-hierarchy/implementation.md)を確認してください。

[初期のタイル版 SNNCPU.ELF と SNNPLE.ELF の Timing Report](SV2Rust/README.md#snn-の実機計測) は、上記のストリーム試験とは別に、タイルごとの処理と転送込みの時間を表示します。

#### キャッシュの並列化と SNN のタイル並列実行

同じ 8 PE の NNPLE でキャッシュの並列化を比較すると、**380.607 → 372.968 µs/tick（1.0205 倍）**でした。こちらは 64 tick の MMIO トレース全体の平均です。上表の連続推論は常に入力を有効にし、1,024 tick の先頭 64 tick を除いた平均です。[4 回路・44 条件の比較](docs/tang138k-ple-cache-banks.md)

10 万ニューロンの SNN では、現行 RTL の実行設定を切り替えて同じ入力を 3 ステップ与えました。`0x5d` では命令を再利用し、各 PE が 32 ニューロンのタイルを 1 個ずつ担当します。

| ストリーム設定 | 平均 PLE busy クロック／ステップ | 入力設定から完了応答まで |
|---|---:|---:|
| `plain`（`0x00`） | 32,126,130 | 401.582 ms |
| `combined`（`0x5d`） | 1,737,978 | 21.730 ms |

更新速度の差は **18.48 倍**です。複数のストリーム機能を同時に切り替えた結果で、キャッシュ単独の効果とは区別しています。初期化を除く更新速度は **46.02 Hz**。規模や発火分布を変えた 21 条件で延べ 2,622,560 個の状態が参照結果と一致しました。[SNN のステップ別記録](docs/ple-regression-20261221/snn.csv)

[8 バンク版の配置配線記録](docs/tang138k-ple-cache-banks.md)では、`clk_x1` の Fmax は 80.096 MHz で、80 MHz 制約でのセットアップ・ホールド違反はともに 0 件でした。チップ全体ではリセット解除と HDMI のパルス幅に違反が残っています。今回は RTL シミュレーションのみ再実行しました。

### CPU_V1 と SDRAM 版の評価

以下のシミュレーションは 2026 年 12 月 21 日の再測定です。[測定データと再実行手順](docs/ple-regression-20261221/README.md) に各試験の条件をまとめました。

- **SDRAM 版の CPU・PLE 比較**を 8 PE 搭載構成で再実行しました。一般 17 回路は CPU 単体と PLE 指定の全 34 条件で参照出力と一致しました。除算の 1 条件は CPU にフォールバックし、残る 16 回路はいずれも CPU 単体の方が短時間でした。モーター 32 軸では CPU 単体の **37,659.12** から 8 PE の **33,006.72 CPU クロック/tick** へ短縮しました。 [今回の再実行結果](docs/ple-regression-20261221/README.md) · [搭載 1/2/4/8 PE の AUTO 評価](docs/sv2rust-auto-performance.md)
- **全結合ニューラルネット**では、大型の **2 → 16 → 64 → 16 → 2** が CPU 単体の **23,155.86** から PLE 8 PE の **13,455.80 CPU クロック/tick** へ短縮し、**1.72 倍**でした。小型の **2 → 4 → 2** は CPU 単体の **211.94** が PLE 8 PE の **1,142.76 CPU クロック/tick** より短い結果でした。各構成で元の SystemVerilog と全出力が一致しました。 [構成別・PSC-OS 上の測定結果](docs/neural-network-performance.md)
- **SDRAM 版の SNN**では、10 万ニューロンの 3 ステップを PLE 8 PE で再測定しました。更新のみではラインストリーミングが平均 **8,761,438**、汎用自律 DMA が **10,484,373 CPU クロック／ステップ**でした。ラインストリーミングの起動は **3,125 回から 1 回**に減り、全結果の回収・集計込みでは **11,211,148 クロック／ステップ**でした。 [更新と全回収の比較](docs/ple-regression-20261221/README.md) · [SNN の測定条件](docs/snn-streaming-performance.md)
- **2次元 Ising 焼きなまし回路**では、既定の 4×4・混合結合を CPU_V1 の RTL シミュレーションで評価しました。平均は CPU 単体で **25,510.068 CPU クロック／半スイープ**、PLE 8 PE で **19,790.475 クロック（1.29 倍の処理速度）**でした。CPU 単体の全 4,624 tick と PLE 8 PE の全 2,122 tick で Icarus の参照出力と一致しました。 [行列サイズ別の性能・解の品質・再実行手順](docs/ising-anneal-performance.md)
- **汎用タイル実行**では、256×256 の Ising 回路の更新と集計を、自律 DMA 8 PE で **41,697,078 CPU クロック／スイープ**で完了しました。同じ測定の CPU 管理型 PLE 8 PE 比 **2.26 倍**、CPU_V1 単体比 **1.96 倍**でした。 [タイル実行の測定結果](#汎用タイル実行による-ising-回路の性能)
- **実機**では、Tang Nano 20K 上で CPU_V1 が **60 MHz** の設定で動作しています。Rust 版 PSC-OS で算術・論理演算回路（ALU）を 32 tick 実行し、正常終了を確認しました。このときの処理時間は平均 **703.28 CPU クロック/tick** で、更新周波数に換算すると **85.31 kHz** です。SD カード内のファイルを一覧表示する `fat32_ls` も、試験版 `test_1.8.2` で正常動作が報告されています。[`fabric_run` の実機ログ](#psc-os-での-fabric_run-実機ログ) · [Tang Nano 20K のクロック設定](hardware/rtl/tang20k/top/PSC_ONE_Chip.v) · [FAT32 一覧表示の実機確認](docs/evaluation.md#fat32-ls)
- **Tang Nano 20K の 1 PE 構成**は、Gowin EDA の配置配線後に CPU の Fmax が **60.151 MHz** でした。60 MHz 制約でセットアップ・ホールド違反はともに 0 件です。[配置配線結果](#tang-nano-20k-の配置配線結果)

### Tang Nano 20K 向け MNIST 性能評価（RTL シミュレーション）

PSC-RV32IM（CPU_V1）と 8 PLE をともに 60 MHz で動かし、既存の共有 AXI バス、SDRAM コントローラ、GW2AR SDRAM モデルを通して測定しました。MNIST テスト先頭の 1 枚では、**8 PLE の処理速度は Native Rust の 1.169 倍**でした。両方式とも「7」と認識し、全 10 クラスの INT32 スコアが一致しました。

| 構成 | 画像入力 clk | 推論 clk | 合計 clk | 合計 ms | 画像/秒 | 対 Native |
|---|---:|---:|---:|---:|---:|---:|
| PSC-RV32IM / SDRAM / Native Rust | 7,616 | 1,730,695 | 1,738,311 | 28.971850 | 34.52 | 1.000 |
| PSC-RV32IM / SDRAM / 8 PLE | 7,634 | 1,479,717 | 1,487,351 | 24.789183 | 40.34 | 1.169 |

8 PLE 版はゼロ入力を省き、CPU が共有 SDRAM に転送したデータを PLE が処理します。CPU による転送準備、キャッシュ同期、結果回収も計測に含めました。PLE 稼働率は 58.91%、稼働中の演算スロット使用率は 2.76% です。実機測定と 8 PLE の配置可否の検証は行っていません。[MNIST の測定条件・待ち時間の内訳・再実行手順](user_rtl/MNIST/README.md#tang-nano-20k--sdram)

## 7. 想定される応用分野

必要な更新周期に収まることを確認できれば、次のような用途が考えられます。

- **低速なデジタル回路**。パルスの数を数える回路や、決められた間隔で信号を切り替える回路。
- **機器の制御**。センサーの値を定期的に読み取り、装置の状態に応じて動作を切り替える制御回路の試作。
- **大規模ニューラルネットワークなど、規模が大きく更新頻度の低い論理回路**。入力が一定間隔で届く推論処理が候補です。モデルの重みを読み出す時間と演算時間を合わせて、次の入力までに処理を終えられる規模を検討します。
- **回路設計の学習と検証**。入力によって回路の出力がどう変わるかを一回ずつ追い、必要な周期で処理できるか調べる実験。

## 8. 現在の開発状況

Rust 版 PSC-OS の `fabric_run` は、CPU 単体の ELF と、カーネルのシステムコールで PLE を使う ELF を実行できます。PLE の MMIO と実行状態はカーネルが管理します。周波数測定と期限監視では、ビルド時に固定した入力列を使います。外部クロックに同期して GPIO に出力する経路は、カウンターを使ったチップシミュレーションで検証しています。 [タイミング測定の操作マニュアル](docs/manual/manual.md) · [GPIO の検証結果](docs/evaluation.md#gpio-counter)

Tang Nano 20K 向けの構成は、CPU_V1 と 1 PE の SDRAM 版 PLE、8 KiB の PLE 専用キャッシュで固定しています。CSR `0x7f0` の `cpu_cache_wb` で PLE キャッシュと D-Cache を順に書き戻します。現行 PLE 構成の実機動作と更新性能は未測定です。 [PLE 専用キャッシュの RTL](hardware/rtl/accelerator/ple/src/ple_cache.sv) · [PSC-OS Rust のキャッシュ保守](software/os_rust/src/drivers/cache.rs)

## 技術者向けの詳細

### Phase 4B の構成図で追う、回路の 1 tick

この図は Phase 4B の内部メモリ版 8 PE を示しています。 [概要の構成図](#1-プロジェクト概要) · [構成図の原画像（3072 × 2048）](docs/PSC-FPGA.png) · [CPU_V1 の RTL](hardware/rtl/soc/cpu_v1/) · [PLE の RTL](hardware/rtl/accelerator/ple/src/)

1. **左上｜CPU_V1 が入力を渡す**。32 ビットのメモリマップド I/O（MMIO）を通じて PLE に入力を書き込み、実行を指示します。
2. **左中央｜VLIW 命令を各 PE に発行する**。PLE は命令の取得（F）、オペランドの準備（P）、演算と書き戻し（E）の 3 段階で処理します。8 PE 構成の図では、命令内の各スロットが PE 0〜7 に対応します。
3. **左下｜状態をまとめて更新する**。現在の状態を State RAM A から読み、次の状態を State RAM B に書きます。すべての計算が終わったところで A と B の役割を入れ替え、同じ tick では更新前の状態を一貫して参照します。

### VLIW の命令形式とスケジューリング

コンパイラは演算間のデータ依存関係と状態 RAM のバンク割り当てを考慮し、各演算をどの命令行・スロットで実行するかを静的に決めます。1 スロットは 64 ビットで、1・2・4・8 PE 構成の命令幅は形式タグを除いてそれぞれ 64・128・256・512 ビットです。内部メモリ版では結果を後続の演算に転送し、同じバンクへのアクセスが競合した場合は要求を分けて処理します。 [VLIW スケジューラ](SV2Rust/ple/compiler/schedule.py) · [内部メモリ版の発行タイミング](docs/evaluation.md#vliw-format) · [SDRAM 版の RTL](hardware/rtl/accelerator/ple/src/ple_sdram.sv)

各 PE の演算器は、加減算、論理演算、シフトに加え、入力の下位 16 ビット同士から 32 ビットの積を求める `MUL16` を備えます。大型ネットの測定では ±1 重みを加減算に展開しており、8 PE の命令列に `MUL16` は 0 件でした。 [PE の演算 RTL](hardware/rtl/accelerator/ple/src/ple_pe.sv#L99) · [大型ネットの RTL](user_rtl/neural_network/neural_network_large.sv)

### 測定結果

#### 汎用タイル実行による Ising 回路の性能

以下は CPU_V1 と SDRAM 版の測定です。Tang 138K の DDR3 版では汎用タイル DMA を無効にしています。[Tang 138K のタイル計測](docs/tang138k-sv-performance.md#ising-のタイル実行)

4×4 タイルで位相 A の全タイルを更新してから位相 B に進み、エネルギーとスピン数の集計までを計時しました。下表は混合結合の最初の 1 スイープに要した CPU クロック数です。

| 行列 | CPU 単体（タイル） | CPU 管理型 PLE 8 PE | 自律 DMA 8 PE |
|---|---:|---:|---:|
| 4×4 | 23,493 | 26,152 | 122,237 |
| 8×8 | 82,601 | 94,011 | 139,193 |
| 16×16 | 317,579 | 367,022 | 261,426 |
| 32×32 | 1,266,373 | 1,466,335 | 741,603 |
| 64×64 | 5,096,285 | 5,879,438 | 2,701,874 |
| 128×128 | 20,396,729 | 23,515,826 | 10,449,897 |
| 256×256 | 81,853,572 | 94,432,966 | 41,697,078 |

256×256 では自律 DMA が CPU 単体の **1.96 倍**、CPU 管理型 PLE の **2.26 倍**でした。4×4 と 8×8 では CPU 単体が最速です。全 21 条件で Python 参照モデルと一致し、64×64 までは元の SystemVerilog も照合しました。[再測定 CSV](docs/ple-regression-20261221/tiles-v1.csv) · [端数タイルを含む 1・2・4・8 PE 検証](docs/ple-regression-20261221/dma-verify.csv) · [過去の PE 数別比較](docs/ising-tile-performance.md)

#### Phase 4B の内部メモリ版の性能

現行ツリーで Phase 4B の 32 軸構成を再測定しました。CPU 単独（RV32IM）は **18,987.60 クロック/tick**、内部メモリ版の PLE 8 PE は **1,606 クロック/tick**で **11.82 倍**でした。8 PE の内訳は PLE 内部が 590 クロック、CPU 側の付帯処理が 1,016 クロックです。4/8/16/32 軸の各構成で、全 4,096 tick の出力と論理状態が元の SystemVerilog と一致しました。 [軸数別の再測定表](docs/evaluation.md#ple-vliw) · [再測定手順](docs/evaluation.md#vliw-reproduction)

```mermaid
---
config:
  xyChart:
    width: 600
    height: 430
---
xychart-beta
    title "Phase 4B 内部メモリ版・32 軸モーター制御"
    x-axis ["CPU 単体", "8 PE"]
    y-axis "平均 CPU クロック/tick" 0 --> 20000
    bar [18987.60, 1606]
```

実行基盤のクロックを 1 GHz と仮定すると、1,606 クロック/tick は約 622.7 kHz の更新周波数に相当します。 [CPU_V1 単独での性能・合成規模・メモリ使用量](SV2Rust/results/benchmark.md)

#### Tang Nano 20K の配置配線結果

- **今回の SD ブート版（1 PE、専用キャッシュ 8 KiB）**は Logic 17,664 / 20,736、BSRAM 43 / 46 を使用しました。Fmax は 60.151 MHz でした。旧 SDRAM 版の 8 PE・64 KiB 構成はこのデバイスの容量を超えるため、第 6 節の比較には RTL シミュレーション値を使っています。[過去の 8 PE 合成結果](docs/snn-streaming-gowin.csv)
- **実行幅切り替え対応後の SD ブート版 1 PE・PLE 専用キャッシュ 8 KiB**。Gowin 作業コピーの静的タイミング解析では、CPU の **60.000 MHz** 制約に対する Fmax が **60.082 MHz** で、セットアップ違反とホールド違反はともに 0 件です。キャッシュ容量を比較した以前の測定では **60.739 MHz** でした。 [実行幅切り替え対応後の評価](docs/sv2rust-auto-performance.md#機能検証) · [キャッシュ比較時の評価](docs/ple-cache-performance.md#配置配線と実機測定の範囲)
- SDRAM 版 2 PE や旧内部メモリ版 1 PE の結果は、過去の評価構成として記録しています。 [過去の配置配線結果](docs/evaluation.md#tang-nano-20k)

#### 周波数と期限の検証

- **PSC-OS の Rust 実行経路**では、CPU_V1 の `cycle` / `cycleh` で入力取得から出力取得までの処理を測ります。`--bench` は 10,000 tick を測定し、`--auto` は観測した最長の処理時間に対応する周波数の 80%（Safe Fmax）を目標に設定します。`--freq` で目標を指定でき、`--monitor` で連続実行して期限超過を集計できます。この経路はビルド時に決まる入力列を使います。期限判定には処理の開始遅延も含むため、処理時間に基づく判定が PASS でも期限超過の件数を確認します。[測定区間とレポートの読み方](docs/manual/manual.md#6-レポートの読み方)
- **チップの RTL シミュレーション**では、CPU クロックを 100 MHz に設定し、模擬の外部クロック `PLE_CLK` の各周期内に CPU 単独で結果を GPIO へ書き終えるかを調べました。所定の入力列で、8 ビットカウンターは約 498.5 kHz で 32 tick、4 レーンの画像処理回路は約 21.7 kHz で 8 tick の出力が一致し、期限に間に合いました。[カウンターと画像処理回路の試験結果](docs/evaluation.md#gpio-counter) · [再実行手順](docs/evaluation.md#gpio-reproduction)

#### PSC-OS での fabric_run 実機ログ

Tang Nano 20K の CPU_V1（60 MHz）上で Rust 版 PSC-OS の `fabric_run ALU.ELF` を実行したときのログです。CPU が変換後の算術・論理演算回路を実行し、各 tick の出力 `p_y` を表示します。`Average Fmax` は測定した 32 tick の平均処理時間に基づく換算値です。実機で一定周期を保てる上限は、目標周波数を指定した別の試験で評価する項目です。

<details>
<summary>32 tick の出力とタイミングレポート</summary>

```text
PSC_OS> fabric_run ALU.ELF
fabric_run: loading ALU.ELF
tick 0: Outputs { p_y: 2916670178 }
tick 1: Outputs { p_y: 0 }
tick 2: Outputs { p_y: 0 }
tick 3: Outputs { p_y: 0 }
tick 4: Outputs { p_y: 0 }
tick 5: Outputs { p_y: 1517745161 }
tick 6: Outputs { p_y: 1 }
tick 7: Outputs { p_y: 0 }
tick 8: Outputs { p_y: 0 }
tick 9: Outputs { p_y: 0 }
tick 10: Outputs { p_y: 1614538279 }
tick 11: Outputs { p_y: 0 }
tick 12: Outputs { p_y: 0 }
tick 13: Outputs { p_y: 0 }
tick 14: Outputs { p_y: 0 }
tick 15: Outputs { p_y: 1584497618 }
tick 16: Outputs { p_y: 0 }
tick 17: Outputs { p_y: 0 }
tick 18: Outputs { p_y: 4294967295 }
tick 19: Outputs { p_y: 0 }
tick 20: Outputs { p_y: 0 }
tick 21: Outputs { p_y: 0 }
tick 22: Outputs { p_y: 0 }
tick 23: Outputs { p_y: 0 }
tick 24: Outputs { p_y: 0 }
tick 25: Outputs { p_y: 1 }
tick 26: Outputs { p_y: 0 }
tick 27: Outputs { p_y: 0 }
tick 28: Outputs { p_y: 1395803511 }
tick 29: Outputs { p_y: 771130155 }
tick 30: Outputs { p_y: 1 }
tick 31: Outputs { p_y: 0 }
==================================================
PSC-FPGA Virtual Logic Timing Report
==================================================
System Clock       : 60.00 MHz
Execution Mode     : Rust (E2E)
Measured Ticks     : 32
Counter read pair  : 20 clk (included)
--- Execution Cycles ---
Min Cycles         : 530 clk/tick
Avg Cycles         : 703.28 clk/tick
Max Cycles         : 998 clk/tick
--- Virtual Clock Frequency ---
Peak Fmax          : 113.21 kHz
Average Fmax       : 85.31 kHz
Worst Fmax         : 60.12 kHz
Safe Fmax          : 48.10 kHz
Safety Margin      : 20 %
Observed virtual timing only. No WCET or physical FPGA Fmax guarantee.
==================================================
fabric_run: exit 0
```

</details>

### 手元で試す

#### Tang Mega 138K のチップシミュレーション

リポジトリ直下から一般 SV を測り、同じ実行ファイルで Ising と SNN も評価できます。[連続推論、追加回路、CSV の照合を含む手順](docs/tang138k-sv-performance.md#再実行)

```sh
mkdir -p tmp
work=$(mktemp -d "$PWD/tmp/tang138k.XXXXXXXX")
python3 -B SV2Rust/ple/benchmark/tang138k.py --work "$work/sv" --csv "$work/sv.csv" --jobs 8
exe=$(sed -n 's/^BENCH_EXE=//p' "$work/sv/build.log")
python3 -B SV2Rust/ple/benchmark/tang138k_ising.py --work "$work/ising" --exe "$exe"
python3 -B user_rtl/spiking_neural_network/evaluate_tang138k.py --work "$work/snn" --exe "$exe" --jobs 8
```

<a name="systemverilog回路をcpu_v1で実行する"></a>

#### SystemVerilog のカウンターを CPU_V1 で照合する

[SV2Rust](SV2Rust/README.md) は単一クロックの SystemVerilog 回路を、CPU_V1 で動く `no_std` Rust と PLE 命令に変換します。

[必要なツール](SV2Rust/README.md)を準備し、リポジトリ直下から実行します。

```sh
cd hardware/sim
make -f Makefile.psc_fpga simulate_FPGA SV_FILE=counter
make -f Makefile.psc_fpga simulate_FPGA SV_FILE=neural_network_large SV_BACKEND=auto TICKS=64
```

チップの RTL シミュレーションで、元の回路と CPU_V1 上のプログラムの全出力を 1 tick ごとに比較します。既定は 32 tick です。`TICKS=64` を追加すると 64 tick を比較できます。

`simulate_FPGA` の既定は 8 PE・PLE キャッシュ 64 KiB のチップシミュレーションです。`SV_BACKEND=auto` を指定すると CPU 単体と実行 PE 数を自動選択し、`ENABLE_PLE=0` では CPU 単体を強制します。Tang Nano 20K の FPGA 向けビルドは 1 PE・PLE キャッシュ 8 KiB です。1 PE の MMIO 用 Rust ソースは、リポジトリ直下で PE 数と命令行数を指定して生成できます。 [変換オプション](SV2Rust/README.md#hardwaresim-から-cpu_v1-と-ple-で実行する) · [Tang Nano 20K 向けの RTL](hardware/rtl/tang20k/top/PSC_ONE_Chip.v)

```sh
mkdir -p tmp
python3 -B SV2Rust/sv2rust.py user_rtl/counter/counter.sv --top counter \
    --mode PLE --ple-lanes 1 --ple-code-depth 1024 -o tmp/counter-1pe.rs
```

`hardware/sim` からほかのシミュレーションを起動するときは、`make -f makefiles/Makefile.cpu` のように指定します。従来の掃除ターゲットは `make -f makefiles/Makefile clean` で実行できます。

<details>
<summary>SD カードから Rust 版 PSC-OS を起動して実行する</summary>

同じ `hardware/sim` ディレクトリで、OS とアプリを含む SD イメージを生成・検証します。

```sh
make -f Makefile.psc_fpga sd_FPGA SV_FILE=counter APP_NAME=hogehoge CPU_CLOCK_HZ=60000000
```

リポジトリ直下の `tmp/psc_fpga/sd/HOGEHOGE/` から `KERNEL.MEM`、`USER.MEM`、`HOGEHOGE.ELF` を MBR 形式の SD カードの FAT32 パーティション直下にコピーします。起動後、PSC-OS のシェルで実行します。

```text
PSC_OS> fabric_run hogehoge
```

ELF だけを生成する場合は `elf_FPGA` を使います。`sd_FPGA` と `elf_FPGA` の既定は `SV_BACKEND=auto`、対象は Tang Nano 20K の 1 PE です。`SV_BACKEND=ple` で PLE を指定でき、`SV_PLE_TARGET=sim` は 8 PE シミュレーション用です。大型ネットは基板向けでは CPU 単体を選びます。PLE 版 ELF と 32 KiB を超える ELF には、対応する Rust 版の `KERNEL.MEM` と `USER.MEM` を使います。 [PSC-OS の生成手順](SV2Rust/README.md#psc-osrustのsdカードから実行する)

`CPU_CLOCK_HZ` は FPGA に書き込んだ構成の CPU クロックに合わせます。Tang Nano 20K の RTL の既定値は 60 MHz です。

実機ログと同じ ALU を試すには、同じディレクトリで次のコマンドを実行します。生成した `ALU.ELF` を SD カードのルートにコピーし、PSC-OS で `fabric_run ALU.ELF` を実行します。

```sh
make -f Makefile.psc_fpga elf_FPGA SV_FILE=alu APP_NAME=ALU CPU_CLOCK_HZ=60000000 TICKS=32 ENABLE_PLE=0
```

</details>

### ソースコードと検証資料

| 調べたいこと | 参照先 |
| --- | --- |
| CPU、メモリ、周辺回路の構成 | [CPU_V1](hardware/rtl/soc/cpu_v1/README.md) · [SDRAM 版 PLE](docs/evaluation.md#ple-sdram) |
| OS のビルドとアプリの実行 | [Rust 版 PSC-OS](software/os_rust/README.md) · [C 版 PSC-OS](software/os/README.md) |
| 変換できる回路と検証方法 | [回路例](user_rtl/) · [SV2Rust ガイド](SV2Rust/README.md) |
| Tang Mega 138K の回路別性能 | [一般 SV・全結合ネット・SNN・Ising](docs/tang138k-sv-performance.md) · [SNN の改善前後](docs/tang138k-snn-bottleneck.md) |
| CPU_V1 と SDRAM 版などの性能 | [CPU・PE 自動選択](docs/sv2rust-auto-performance.md) · [全結合ニューラルネット](docs/neural-network-performance.md) · [旧 SDRAM 版の SNN](docs/snn-streaming-performance.md) · [Ising 焼きなまし](docs/ising-anneal-performance.md) · [Ising のタイル実行](docs/ising-tile-performance.md) · [自律タイルDMAと4回路の比較](docs/tile-dma-performance.md) · [バンク化キャッシュ](docs/ple-banked-cache-performance.md) · [評価結果の一覧](docs/evaluation.md) · [ホスト上での比較](SV2Rust/practical/README.md) |
| README 掲載の SV テストの再実行 | [PLE 8 PE の再実行結果・測定データ・コマンド](docs/ple-regression-20261221/README.md) |
