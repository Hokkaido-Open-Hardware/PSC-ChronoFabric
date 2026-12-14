# PLE GPIO 接続と counter 波形の作業レポート

2026-12-15。CPU_V1 を搭載した `PSC_ONE_Chip_sim` で `counter` を32周期実行し、全周期で元の SystemVerilog と一致した。[最終波形](../hardware/sim/wave/PSC_ONE_Chip_test.fst)・[実行ログ](../tmp/ple-pin-check/counter-continuous.log)

## 変更内容

| 変更ファイル | 内容 |
|---|---|
| `hardware/rtl/tang20k/top/PSC_ONE_Chip.v`、`PSC_ONE_Chip_sim.v`（同ディレクトリ） | `PLE_CLK` と双方向の `PLE_GPIO[31:0]` を接続。ベンチ用の追加 GPIO 端子と内部ドライバを削除 |
| `hardware/rtl/soc/soc_top/PSC_ONE_SOC.v`、`hardware/rtl/soc/mmio/GPIO/PSC_RV32_GPIO.v` | PLE 用 GPIO を追加。方向ビットが 1 のピンを駆動し、0 のピンを Z にする。メインクロックで同期した PLE_CLK の立ち上がりで入力を採取し、エッジ数を更新 |
| `hardware/rtl/soc/cpu_v1/src/PSC_ONE_RV32_core.v`、`hardware/rtl/soc/cache/src/cache_dma_controller_io.sv` | GPIO データ、方向、エッジ数の MMIO をデコード。アドレスは順に `0x1000_C000`、`0x1000_C004`、`0x1000_C008` |
| `hardware/rtl/tang138k/top/PSC_ONE_138K_Chip.v` | SoC の追加ポートに対応。138K ボードの外部ピン接続は対象外 |
| `SV2Rust/simulate.py`、`SV2Rust/bench/simulate_soc.rs` | CPU_V1 がエッジ数を待って回路を1 tick 進め、結果を GPIO に書く。counter の入力は初回リセット、全周期で en=1 |
| `hardware/sim/Makefile.psc_fpga`、`hardware/sim/cocotb_tb/cpu/sv2rust_chip.py` | チップベンチを起動し、各周期内の GPIO 出力を観測。波形は `$dumpvars(0)` で固定名に保存 |
| `hardware/sim/cocotb_tb/cpu/RV32_chip_test.py` | 既存のチップテストに PLE_CLK と GPIO 入力刺激を追加 |
| `SV2Rust/benchmark.py`、`SV2Rust/bench/v1_tb.sv` | 作業途中で単体ベンチの波形出力にも対応。最終の simulate_FPGA は PSC_ONE_Chip_sim を使用 |

CPU_legacy と CPU_V2 のソースに差分はない。ステージング、コミット、プッシュは実施していない。

## 検証結果

- **最終 counter 波形**。メインクロック周期は 10 ns、PLE_CLK 周期は 20,000 ns。FST を読み戻して立ち上がり32回を確認した。初回はリセット値 0、その後の31周期で GPIO が各周期に1度ずつ変化し、1 から 31 まで順に出力された。立ち上がりから出力更新までのシミュレーション上の遅延は 0.50～1.27 µs。入力ベクトルはファームウェア内にあり、この試験で観測した外部端子はクロックと結果出力である。
- **GPIO の双方向動作**。Icarus のチップテストは入力、出力・解放ともに成功（2/2）。Verilator は出力試験が成功し、cocotb からの直接入力は失敗（1/2）。入力パターン `0xA55A1234` が 0 と読まれる問題が残る。[Icarus ログ](../tmp/ple-pin-check/icarus-bidir.log)・[Verilator ログ](../tmp/ple-pin-check/verilator-bidir.log)
- **CPU_V1 基本回帰**。作業途中の実行で55件中54件成功。失敗は `lpu_test1` で、期待値 `0x0000BEEF` に対して実測値は `0xDEAD0003`。原因は未特定。最終のクロック同期・刺激変更後に再実行したのは counter で、基本回帰の全件再実行は行っていない。[回帰ログ](../hardware/sim/log/test_result_20261215_025648.log)
- **評価範囲**。counter ファームウェアは結果出力用に全32ビットを出力設定する。この試験では OUT 命令ごとに対象ビットだけを出力にする動作は未検証。実機試験と性能ベンチマークは未実施。

## 再実行

リポジトリ直下から以下を実行する。counter の波形は毎回 `hardware/sim/wave/PSC_ONE_Chip_test.fst` に保存される。

```sh
make -C hardware/sim -f Makefile.psc_fpga simulate_FPGA SV_FILE=counter TICKS=32 PLE_CLK_PERIOD_NS=20000
make -C hardware/sim -f Makefile.cpu simulate_PSC_ONE_TESTS CPU_VERSION=v1 TEST_PROGRAM_LIST=basic SIM_FAST=1
```
