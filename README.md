# PSC-ChronoFabric

## 1. プロジェクト概要

**PSC-ChronoFabric は、FPGA の中に専用の回路として作る論理回路を、コンピュータ上で仮想的に動かすプロジェクトです。** たとえば、合図を受けるたびに数を一つ増やすカウンターは、今の数と入力から次の数を計算すれば、プログラムでも同じように動かせます。

その計算を担当するのが、RISC-V を採用した CPU_V1 です。専用アクセラレータ **PSC Logic Engine（PLE）** は、**VLIW（Very Long Instruction Word、超長命令語）** 方式で回路の演算を並列に処理します。VLIW は、同時に進められる複数の演算を一つの命令に束ねる方式です。PLE の評価構成では、**1 基の PLE に最大 8 基の演算器（PE）** を備え、最大 8 演算を同時に実行します。過去の図や資料では、旧名称の「PSC-FPGA」を使っています。

[![Phase 4B の構成図。RISC-V CPU が PLE を制御し、最大 8 基の演算器が回路の次の状態を計算する。](docs/PSC-FPGA.png)](docs/PSC-FPGA.png)

現行の SDRAM 版 PLE は **1,024 命令行**を持ち、8 PE では 1 行に 64 ビットの命令スロットが 8 個並びます。命令、状態、作業データへのアクセスには CPU_V1 のデータキャッシュを共有します。[現行の SDRAM 構成図とメモリマップ](docs/evaluation.md#ple-sdram)

## 2. 開発の背景と目的

機器の制御では、「入力によってどんな結果が出るか」と「その結果がいつ出るか」の両方が重要です。たとえばセンサーの値を一定間隔で読み取るなら、次の読み取りまでに今回の処理を終える必要があります。

このプロジェクトでは、回路設計の動きを一回の更新ごとに再現し、その処理がどの速さで間に合うかを調べます。設計を変えるたびに対象回路を FPGA に配置し直す工程を、プログラムの変換と実行で置き換えられる範囲を探っています。

## 3. ChronoFabricの仕組み

1. 回路を記述する言語 SystemVerilog で書かれた設計を、CPU で動くプログラムや PLE 向けの命令に変換します。
2. PLE 向けの変換では、コンパイラが計算の順序を調べ、互いの結果を待つ必要がない演算を一つの VLIW 命令にまとめます。たとえば、別々のカウンターの次の値は同時に計算できます。実行時は CPU が入力を渡し、PLE の各演算器が命令に割り当てられた計算を進めます。
3. 計算がそろうと、次の値をまとめて反映します。たとえばカウンターの現在値が 7 なら、その回の計算は 7 を基準に行い、更新で 8 に進みます。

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

- **8 PE の VLIW シミュレーション**では、32 軸モーター制御回路で 8 演算の同時実行を確認しました。同じ回路と入力を使った比較では、CPU 単独の場合の約 12 倍の速さで 1 tick を処理しました。[Phase 4B の評価結果](docs/evaluation.md#ple-vliw)
- **実機**では、Tang Nano 20K 上で CPU_V1 が **60 MHz** の設定で動作しています。Rust 版 PSC-OS で算術・論理演算回路（ALU）を 32 tick 実行し、正常終了を確認しました。このときの処理時間は平均 **703.28 CPU クロック/tick** で、更新周波数に換算すると **85.31 kHz** です。SD カード内のファイルを一覧表示する `fat32_ls` も、試験版 `test_1.8.2` で正常動作が報告されています。[`fabric_run` の実機ログ](#psc-os-での-fabric_run-実機ログ) · [Tang Nano 20K のクロック設定](hardware/rtl/tang20k/top/PSC_ONE_Chip.v) · [FAT32 一覧表示の実機確認](docs/evaluation.md#fat32-ls)
- **現行構成の設計評価**では、外部メモリ（SDRAM）を使う PLE の演算器 2 基を含めて合成と配置配線が完了しました。CPU の 60 MHz の周期に対して、設計ツールによるタイミング検査で違反はありませんでした。[CPU と PLE の構成](hardware/rtl/soc/soc_top/PSC_ONE_SOC.v)

## 7. 想定される応用分野

必要な更新周期に収まることを確認できれば、次のような用途が考えられます。

- **低速なデジタル回路**。パルスの数を数える回路や、決められた間隔で信号を切り替える回路。
- **機器の制御**。センサーの値を定期的に読み取り、装置の状態に応じて動作を切り替える制御回路の試作。
- **大規模ニューラルネットワークなど、規模が大きく更新頻度の低い論理回路**。入力が一定間隔で届く推論処理が候補です。モデルの重みを読み出す時間と演算時間を合わせて、次の入力までに処理を終えられる規模を検討します。
- **回路設計の学習と検証**。入力によって回路の出力がどう変わるかを一回ずつ追い、必要な周期で処理できるか調べる実験。

## 8. 現在の開発状況

対応する SystemVerilog 回路を Rust に変換して CPU_V1 で実行する経路と、PLE 向けに VLIW 命令を生成するコンパイラを実装しています。PSC-OS の周波数測定と期限監視は、テスト用の入力列を使う Rust アプリで利用できます。外部クロックに合わせて GPIO に出力する経路は、カウンターを使ってチップのシミュレーションで検証しています。[タイミング測定の操作マニュアル](docs/manual/manual.md) · [GPIO の検証結果](docs/evaluation.md#gpio-counter)

SDRAM 版 PLE の 2 PE 構成は合成・配置配線済みです。PLE を使った回路演算の実機での動作・性能は未確認です。今後は、実機で入出力を含めた更新周期と期限超過を評価し、さらに演算器を増やす場合の回路規模を調べます。[SDRAM 版の構成と検証](docs/evaluation.md#ple-sdram) · [SDRAM 版の RTL](hardware/rtl/accelerator/ple/src/ple_sdram.sv)

## 技術者向けの詳細

### 図で追う、回路の 1 tick

[概要の構成図](#1-プロジェクト概要) · [構成図の原画像を開く（3072 × 2048）](docs/PSC-FPGA.png) · [CPU_V1 の RTL](hardware/rtl/soc/cpu_v1/) · [PLE の RTL](hardware/rtl/accelerator/ple/src/)

1. **左上｜CPU_V1 が入力を渡す**。32 ビットのメモリマップド I/O（MMIO）を通じて PLE に入力を書き込み、実行を指示します。
2. **左中央｜VLIW 命令を各 PE に発行する**。PLE は命令の取得（F）、オペランドの準備（P）、演算と書き戻し（E）の 3 段階で処理します。8 PE 構成の図では、命令内の各スロットが PE 0〜7 に対応します。
3. **左下｜状態をまとめて更新する**。現在の状態を State RAM A から読み、次の状態を State RAM B に書きます。すべての計算が終わったところで A と B の役割を入れ替え、同じ tick では更新前の状態を一貫して参照します。

### VLIW の命令形式とスケジューリング

コンパイラは演算間のデータ依存関係と状態 RAM のバンク割り当てを考慮し、各演算をどの命令行・スロットで実行するかを静的に決めます。1 スロットは 64 ビットで、1・2・4・8 PE 構成の命令幅は形式タグを除いてそれぞれ 64・128・256・512 ビットです。後続の演算は、先行する演算の結果を書き戻し経路から受け取れます。同じメモリバンクへのアクセスが競合すると、PLE は要求を分けて処理します。[VLIW スケジューラ](SV2Rust/ple/compiler/schedule.py) · [命令形式と発行タイミング](docs/evaluation.md#vliw-format)

### 測定結果

#### 右下の性能表の読み方

図の `clk/tick` は、仮想回路を 1 tick 進めるのに必要な実行基盤のクロック数です。Phase 4B では CPU_V1 と PLE の RTL シミュレーションで、CPU 側の付帯処理を含む定常時の平均クロック数を測定しました。32 軸構成の CPU 単独（RV32IM）は約 **18,988 クロック/tick**、8 PE 版は **1,589 クロック/tick** で、**11.95 倍**の高速化でした。8 PE 版の内訳は PLE 内部が 590 クロック、CPU 側の付帯処理が 999 クロックです。元の SystemVerilog と照合し、4,096 tick にわたって全出力と全論理状態の一致を確認しました。[1・2・4・8 PE の比較](docs/evaluation.md#ple-vliw) · [再測定手順](docs/evaluation.md#vliw-reproduction)

実行基盤のクロックを 1 GHz と仮定すると、1,589 クロック/tick は約 629.3 kHz の更新周波数に相当します。これは仮定に基づく換算値です。[CPU_V1 単独での性能・合成規模・メモリ使用量](SV2Rust/results/benchmark.md)

#### Tang Nano 20K の配置配線結果

- **命令取得とシフタの高速化後の SDRAM 版 2 PE（2026-12-17）**。Gowin の配置配線結果では、CPU クロック `cpu_clk` の設定が **60.000 MHz**、静的タイミング解析の Fmax が **60.267 MHz** です。`cpu_clk` のセットアップ違反とホールド違反はともに 0 件です。
- **旧内部メモリ版 1 PE（2026-12-14）**。静的タイミング解析の Fmax は **48.611 MHz** で、当時の 81 MHz 制約を満たしていませんでした。この試作版の実機動作は未確認です。[1 PE・2 PE の配置配線結果](docs/evaluation.md#tang-nano-20k)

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

<a name="systemverilog回路をcpu_v1で実行する"></a>

#### SystemVerilog のカウンターを CPU_V1 と PLE で動かす

[SV2Rust](SV2Rust/README.md) は単一クロックの SystemVerilog 回路を、CPU_V1 で動く `no_std` Rust と PLE 命令に変換します。PLE 命令の幅は SoC の `PLE_PE_COUNT` に合わせます。

[必要なツール](SV2Rust/README.md)を準備し、リポジトリ直下から実行します。

```sh
cd hardware/sim
make -f Makefile.psc_fpga simulate_FPGA SV_FILE=counter
```

チップの RTL シミュレーションで、元の回路と変換後のプログラムの全出力を 1 tick ごとに比較します。`ENABLE_PLE=0` を付けると CPU_V1 単独で実行します。既定は 32 tick です。`TICKS=64` を追加すると 64 tick まで比較できます。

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

ELF だけを生成する場合は [Makefile.psc_fpga](hardware/sim/Makefile.psc_fpga) の `elf_FPGA` を使います。

`CPU_CLOCK_HZ` は FPGA に書き込んだ構成の CPU クロックに合わせます。現在の Tang Nano 20K の RTL での既定値は 60 MHz です。操作マニュアルの 80 MHz は以前の設定です。

実機ログと同じ ALU を試すには、同じディレクトリで次のコマンドを実行します。生成した `ALU.ELF` を SD カードのルートにコピーし、PSC-OS で `fabric_run ALU.ELF` を実行します。

```sh
make -f Makefile.psc_fpga elf_FPGA SV_FILE=alu APP_NAME=ALU CPU_CLOCK_HZ=60000000 TICKS=32
```

</details>

### ソースコードと検証資料

| 調べたいこと | 参照先 |
| --- | --- |
| CPU、メモリ、周辺回路の構成 | [ハードウェア概要](hardware/README.md) |
| OS のビルドとアプリの実行 | [ソフトウェア概要](software/README.md) · [Rust 版 PSC-OS](software/os_rust/) |
| 変換できる回路と検証方法 | [回路例](user_rtl/) · [SV2Rust ガイド](SV2Rust/README.md) |
| 回路ごとの性能 | [CPU_V1 での測定](SV2Rust/results/benchmark.md) · [ホスト上での比較](SV2Rust/practical/README.md) · [評価結果の一覧](docs/evaluation.md) |
