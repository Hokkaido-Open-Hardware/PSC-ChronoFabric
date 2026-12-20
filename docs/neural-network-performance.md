# PSC-ChronoFabric のニューラルネット性能

## Tang Mega 138K の DDR3 版

80 MHz の PLE 8 PE、50 MHz の AHB バスモデルによるチップ RTL シミュレーション。連続入力の定常 960 tick で全出力が有効となり、小型は **24.209 µs/tick（41,306 推論/秒）**、大型の既定構成は **370.280 µs/tick（2,701 推論/秒）**。小型の 1 PE は 45.9565 µs/tick、大型は 1 PE の容量を超えた。[測定条件と SNN](tang138k-sv-performance.md) · [連続入力の CSV](tang138k-extra.csv)

## CPU_V1 と SDRAM 版の測定

膜電位と発火を更新する LIF リングの結果は、専用の評価ページに掲載した。 [10 万ニューロンの SNN のストリーミング実行](snn-streaming-performance.md) · [従来のタイル処理](spiking-neural-network-performance.md)

現行ツリーで CPU_V1 単体と SDRAM 版 PLE 8 PE を再測定し、下表の小型版と大型版3構成の平均クロック数を再現した。小型版は各 4,096 tick、大型版は各 1,024 tick で参照出力と一致した。README のチップシミュレーションでは大型版の AUTO が 8 PE を選択し、CPU 強制版とともに GPIO 経由の全 64 tick が Icarus の参照出力と一致した。 [今回の測定結果](readme-sv-regression.md#全結合ニューラルネットワーク) · [測定 JSON](../report/ple8_simulation/readme-rerun/dedicated.json)

## 大型版 2 → 16 → 64 → 16 → 2

2,112 接続の全結合回路を、各ニューロンで個別に加算する構成、2 入力の部分和を共有する構成、4 入力の部分和を共有する構成で比較した。評価用の固定 ±1 重みと整数バイアスを使う。重み、量子化、valid とリセットの動作、入力エッジから出力までの 3 クロックのレイテンシーは各構成で共通。

固定 ±1 重みとの積は加減算と符号反転に展開した。既定構成を 8 PE 向けに生成した命令列は 258 行・2,064 スロットで、`MUL16` は 0 件。 [PE の乗算 RTL](../hardware/rtl/accelerator/ple/src/ple_pe.sv#L99)

数値は CPU_V1 RTL シミュレーションにおける平均 CPU サイクル/tick。各 PE 列はその数の PE を搭載し、全 PE を使用した結果。

| 部分和の構成 | CPU 単体（強制） | 1 PE | 2 PE | 4 PE | 8 PE | 同じ構成の CPU に対する 8 PE の速度比 |
|---|---:|---:|---:|---:|---:|---:|
| 個別に計算 `SUM_GROUP=1` | 25,984.94 | 容量超過 | 容量超過 | 8,420.80 | 6,050.80 | 4.29 倍 |
| 2 入力を共有 `SUM_GROUP=2` | 24,554.58 | 容量超過 | 容量超過 | 7,415.80 | 4,980.80 | 4.93 倍 |
| **4 入力を共有 `SUM_GROUP=4`（既定値）** | **23,155.86** | 容量超過 | **10,915.80** | **6,493.80** | **4,037.80** | **5.73 倍** |

既定の `SUM_GROUP=4` で測定できた構成を示す。1 PE は命令容量を超過した。

```mermaid
---
config:
  xyChart:
    width: 600
    height: 430
---
xychart-beta
    title "大型ニューラルネットの実行構成別の処理時間"
    x-axis ["CPU 単体", "2 PE", "4 PE", "8 PE"]
    y-axis "平均 CPU サイクル/tick" 0 --> 25000
    bar [23155.86, 10915.80, 6493.80, 4037.80]
```

既定の構成では、8 PE の命令行が個別に計算した場合の 432 行から 258 行に減り、平均サイクル数が 33.3% 減った。1 PE では既定の構成でも 1,855 行が必要で、現在の上限は 1,024 行。SV2Rust の AUTO は測定した 1 PE 構成で CPU 単体を選び、2・4・8 PE 構成では搭載数と同じ実行幅を選ぶ。1 GHz を仮定した換算では CPU 単体が 23.16 µs/tick、8 PE が 4.04 µs/tick。実機の周波数や測定値はこの換算に含まれない。

## 従来の小型版

入力の和と差の絶対値でスコアを計算し、スコアと valid を各段でまとめて保持した。入出力と 1 クロックのレイテンシーを維持した。数値は大型版と同じ構成条件で測った平均 CPU サイクル/tick。

| RTL | CPU 単体（強制） | 1 PE | 2 PE | 4 PE | 8 PE |
|---|---:|---:|---:|---:|---:|
| 変更前 | 273.71 | 2,201.76 | 665.71 | 509.71 | 495.71 |
| 変更後 | **211.94** | 1,486.68 | 508.76 | 465.76 | 474.76 |

小型版は測定した全搭載構成で AUTO が CPU 単体を選ぶ。

<a name="pscos-elf"></a>

## PSC-OS（Rust）の ELF 実行

CPU_V1 の Rust カーネルへ PLE のロード・実行サービスを追加した。ユーザー ELF は 1 tick ごとに入力を渡し、カーネルが PLE を実行して出力を返す。カーネルはユーザーバッファと搭載 PE 数を検証し、ELF の終了や例外時に PLE を解放する。大型版のファイルを収めるため、RV32 版 ELF のファイル上限を 48 KiB にした。ロード上限は 16 ページ。大型版の生成サイズは CPU 単体が 42,460 バイト、8 PE が 42,288 バイトで、両方とも 11 ページでロードできる。

基板向けの既定設定は 1 PE。大型版の AUTO は CPU 単体を選ぶ。8 PE シミュレーション向けに生成すると AUTO は 8 PE を選ぶ。CPU を強制する場合は `ENABLE_PLE=0` を付ける。 [SV2Rust の PSC-OS 向け手順](../SV2Rust/README.md#psc-osrustのsdカードから実行する)

CPU_V1 の SoC シミュレーションで Rust カーネルを起動し、通常の ELF ローダーを小型の U モードランチャーから呼び出した。以下は同一入力の **64 tick 全体**の平均 CPU サイクル/tick。入力取得、PLE 版のシステムコール、出力取得、測定カウンターの読み出しを含む。SD からのファイル読込、PLE 命令の転送と初期化、UART 出力は計測区間外。

| 回路 | 搭載 PE 数 | CPU 単体（強制） | PLE |
|---|---:|---:|---:|
| 大型ニューラルネット | 1 | 47,353.64 | 容量超過 |
| 大型ニューラルネット | 8 | 47,354.45 | **13,661.16（3.47 倍）** |
| `counter` | 1 | **177.20** | 8,469.00 |

大型版の CPU・PLE は SystemVerilog と全 64 tick の出力が一致した。1 PE 版 ELF を 8 PE 構成に渡すとカーネルが拒否し、そのあとに実行した 8 PE 版も全出力が一致した。1 PE の `counter` も CPU 版と 2 回の PLE 実行が一致した。RV32 の通常イメージ検証、ホスト側 28 テストと SV2Rust の 7 テストが通った。

現行ツリーの8 PE SoCでも、小型UモードランチャーからCPU版とPLE版の大型ネットを実行し、それぞれ **47,354.45** と **13,661.16 CPU クロック/tick** を再現した。両ELFとも64 tickの全出力が参照と一致した。 [再実行の条件とUARTログ](readme-sv-regression.md#psc-os-上のelf実行)

[1 PE の UART ログ](../tmp/pscos-ple.M2K9NS/pe1/run/uart.log) · [8 PE の UART ログ](../tmp/pscos-ple.M2K9NS/pe8/run/uart.log)

Rust 側の変更は `software/os_rust/src/drivers/ple.rs`、ドライバーのモジュール登録、`src/board/psc_one/config.rs`、`src/kernel/{kernel_syscall,syscall,kernel_elf,elf_loader}.rs`。生成側は `SV2Rust/simulate.py`、`SV2Rust/ple/compiler/backend.py`、`SV2Rust/ple/runtime/pscos.rs`、`SV2Rust/bench/{pscos.rs,pscos.ld}`、`hardware/sim/Makefile.psc_fpga` を変更した。

## 測定と照合

- Verilator で CPU_V1、AXI キャッシュ、SDRAM 版 PLE を実行した。命令キャッシュは 8 KiB、データキャッシュは 4 KiB。PLE キャッシュは 1 PE で合計 8 KiB、2・4・8 PE で合計 64 KiB。CPU 単体は SV2Rust の RV32IM バックエンドを明示的に使い、PLE の稼働カウンターが 0 だったことを確認した。
- 同一の入力列で大型版 1,024 tick、小型版 4,096 tick を実行した。先頭 64 tick を除いた平均を掲載した。計測区間には入力を設定して出力を取得する CPU の処理を含み、起動時の命令転送と検証用の出力記録を除いた。
- 性能測定した全構成で全 tick の出力が Icarus Verilog と一致した。大型版の 3 構成では、独立した Python の内積モデルとも全出力と全論理状態を 1,024 tick 照合した。状態には 96 個の隠れ層の活性値と valid レジスターが含まれる。小型版は符号付き 8 ビット入力の全 65,536 通りとリセット・無効入力を含む計 66,319 tick で変更前の RTL と一致した。
- チップ全体のシミュレーションは CPU 単体を強制した場合と 8 PE を使った場合の双方で実行し、同じ 64 tick の全出力が一致した。今回のネットワークの FPGA 実機性能は未測定。

[大型版 RTL](../user_rtl/neural_network/neural_network_large.sv) · [小型版 RTL](../user_rtl/neural_network/neural_network.sv) · [独立照合スクリプト](../user_rtl/neural_network/check_large.py) · [AUTO の測定プロファイル](../SV2Rust/ple/results/auto-sdram.json)

## 再実行

リポジトリのルートで実行する。大型版の既定値を測り、同じベンチマークで `-P SUM_GROUP=1` または `-P SUM_GROUP=2` を指定すると部分和の他の構成も測れる。各コマンドは新しい作業ディレクトリを使う。

```sh
work=$(mktemp -d tmp/neural-benchmark.XXXXXX)
python3 -B user_rtl/neural_network/check_large.py "$work/golden"
python3 -B SV2Rust/ple/benchmark/tune.py neural_network_large \
  --target 1:8 --target 2:64 --target 4:64 --target 8:64 \
  --work "$work/large" --output "$work/large.json" --ticks 1024 --warmup 64
python3 -B SV2Rust/ple/benchmark/tune.py neural_network \
  --target 1:8 --target 2:64 --target 4:64 --target 8:64 \
  --work "$work/small" --output "$work/small.json" --ticks 4096 --warmup 64

make -C hardware/sim -f Makefile.psc_fpga simulate_FPGA \
  SV_FILE=neural_network_large TICKS=64 CPU_VERSION=v1 ENABLE_PLE=0
make -C hardware/sim -f Makefile.psc_fpga simulate_FPGA \
  SV_FILE=neural_network_large TICKS=64 CPU_VERSION=v1 ENABLE_PLE=1

make -C hardware/sim -f Makefile.psc_fpga sd_FPGA \
  SV_FILE=neural_network_large TICKS=64 APP_NAME=NNBOARD
make -C hardware/sim -f Makefile.psc_fpga sd_FPGA \
  SV_FILE=neural_network_large TICKS=64 APP_NAME=NNPLE SV_PLE_TARGET=sim
make -C hardware/sim -f Makefile.psc_fpga elf_FPGA \
  SV_FILE=neural_network_large TICKS=64 APP_NAME=NNCPU ENABLE_PLE=0
```

対応する SD イメージで PSC-OS を起動し、`fabric_run nnboard` または `fabric_run nnple` を実行する。同じ SD に CPU 版 ELF を追加すれば `fabric_run nncpu` で CPU 単体の結果を確認できる。
