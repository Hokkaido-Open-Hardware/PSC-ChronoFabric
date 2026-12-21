# 実行手順と変更箇所

すべてリポジトリのルートから実行する。既定の CPU は 800 MHz。80 MHz 測定を再現するときは最初に `export AE350_CORE_MHZ=80 FPGA_SIM_CLK_MHZ=80 CPU_CLOCK_HZ=80000000` を指定する。通常版は `PLE_L1_ROWS=0 PLE_L2_KIB=64 PLE_PES=8`、ELF は `--resident` なし。下記は常駐版の 256 行での例。回路に記録した設定を +0x124 から読める。使用できる .fs は[配置配線判定](implementation.md)に従う。

## RTL 試験

Verilator、Icarus Verilog、Yosys、SV2Rust 用 Python 環境、Rust の riscv32im-unknown-none-elf ターゲットを使用する。通常トレースは 28 構成をビルドするので時間がかかる。単一構成の試験のみなら行列比較の行を省ける。

```bash
set -eu
mkdir -p tmp
work=$(mktemp -d "$PWD/tmp/ple-eval.XXXXXXXX")
export TMPDIR="$work" PYTHONDONTWRITEBYTECODE=1
sim=hardware/sim
snn=user_rtl/spiking_neural_network
make -C "$sim" -f makefiles/Makefile.tang138k.cpu simulate_AE350_CACHE TEST_BUILD_ROOT="$work"
python3 -B SV2Rust/ple/test_regression.py
python3 -B "$sim/python_tool/ae350_hierarchy.py" --work "$work/matrix" --jobs 3
make -C "$sim" -f makefiles/Makefile.tang138k.cpu simulate_AE350_COUNTER \
    TEST_BUILD_ROOT="$work" \
    'AE350_COUNTER_FLAGS=--timescale 1ns/1ps -DAE350_COUNTER ../../user_rtl/counter/counter.sv -GL1=256 -GKIB=256'
make -C "$sim" -f makefiles/Makefile.tang138k.cpu build_AE350_SV \
    TEST_BUILD_ROOT="$work" 'AE350_BENCH_FLAGS=-GL1=256 -GKIB=256' > "$work/build.log"
exe=$(sed -n 's/^BENCH_EXE=//p' "$work/build.log")
python3 -B "$snn/build_pscos.py" --resident --exe "$exe" --work "$work/apps"
python3 -B "$snn/test_resident.py" --exe "$exe" --installed "$work/apps/SNNPLE.txt" --work "$work/ring"
python3 -B "$sim/python_tool/test_ple_stream_group.py" --exe "$exe" --work "$work/groups"
python3 -B "$sim/python_tool/test_ae350_nn.py" --work "$work/nn" --exe "$exe" --elf report/snn-ae350-XJarx51L/sd/NNPLE.ELF
python3 -B "$sim/python_tool/build_ae350_diag.py" --work "$work/diag" --exe "$exe" --elf report/snn-ae350-XJarx51L/sd/NNPLE.ELF
```

### CPU_V1 の命令実行による補助試験

`AE350_V1_DRIVER` は、1 sweep ごとの 18 回の MMIO を、生成した RV32 の LUI、ADDI、SW、LW で発行する。コアは各区間でリセットしており、初回のフェッチ待ちも含む。理想 ROM、バス側のテスト用変換、初期化と全データ取得に使うバスモデル、ゲスト OS の有無は実機と異なる。合成される AE350 と CPU_V1 の命令実行部は変更していない。CPU_V1 の PLE ラッパーは新しい入力を 0 に接続した。

```bash
make -C "$sim" -f makefiles/Makefile.tang138k.cpu build_AE350_SV TEST_BUILD_ROOT="$work" \
    'AE350_BENCH_FLAGS=--timescale 1ns/1ps -GL1=256 -GKIB=256 -DAE350_V1_DRIVER $(filter-out %/PSC_ONE_RV32_core.v,$(CPU_V1_CORE_FILES))' > "$work/v1.log"
v1=$(sed -n 's/^BENCH_EXE=//p' "$work/v1.log")
python3 -B "$snn/test_resident.py" --exe "$v1" --installed "$work/apps/SNNPLE.txt" --work "$work/cpu-v1"
```

### カーネルと FPGA

```bash
make -C software/os_rust BOARD=tang138k BUILD="$work/kernel" CARGO_TARGET_DIR="$work/os-target" \
    "$work/kernel/KERNEL.MEM" "$work/kernel/USER.MEM"
PLE_PES=8 PLE_L1_ROWS=256 PLE_L2_KIB=256 PLE_PLACE=3 \
    bash hardware/rtl/tang138k/timing/rebuild.sh --fresh
```

Gowin は v0.9.4 のベンダー IP と現行 RTL を隔離ディレクトリで合成し、元の CST と USER_LOGIC 無効時の SDC で配置配線する。冒頭の作業先の `final/PSC-ChronoFabric_TANG138K/impl/pnr/` に出力する。.fs が存在しても `check_data.py` の不合格や未配線を見落とさない。このスクリプトは GUI プロジェクトと GAR を書き換えない。別作業で GUI プロジェクトには評価版を反映した。

## 何を検査したか

- Icarus のキャッシュ単体試験で 1/2/4/8 バンク、競合、補充、dirty 追い出し、TEMP、部分・全語ストア、Flush を検査。既存の SDRAM 試験は 1/2/4/8 PE の各 1 way と 2 way に合格。SV2Rust の PLE 回帰は 8 テスト成功。
- EXTS 試験は割込み、マスク、完了、キュー、DDR_H、DMA、再生、部分書込み、カーソルの巻戻り、dirty 書戻し、保守後の外部変更、未定義レジスタへのエラーを検査。カウンタは元の counter.sv と 32 tick 一致。
- TEMP の同一行旧値と次行の依存、連続発行の 34 演算、128/129 行境界、末尾処理、前タイル依存の通常実行への復帰を試験。NNPLE は 64 tick を 2 回、出力と内部状態を照合。NNDIAG の状態列・TEMP と逆パターンも検査。ALUPLE、CNTPLE は各 32 tick を 2 回照合。
- SNN は元 RTL と Rust の 900,009 エッジ、通常の 16 タイル入力を 2 回、常駐の 3,125 タイル × 8 回を照合。常駐試験では全 25,000 ラインの送出アドレスと内容、全 200,000 語の読戻しを検査した。テスト済み入力の一致であり、形式的な全入力等価性証明は実施していない。
- `report/snn-ae350-XJarx51L/default800-replay.py 256` はローカル保存した検証用データを使う。Unicorn 2.1.4 で起動、FAT32、カーネル、シェル、ELF の命令を実行し、MMIO 応答を RTL ログと参照出力から再生。9 本が exit 0、341,749 操作が一致。UART、SD、例外入口などを模擬しており、このログの rdcycle は性能値として使用しない。

## ファイル一覧

下表は今回の L1/L2 と 800 MHz 試験の変更範囲。以前の作業で変更済みだったファイルも含む。

|ファイル|変更内容|
|---|---|
|`hardware/rtl/accelerator/ple/src/ple_sdram.sv`|命令行の再利用と失効、直前結果の転送、空段の省略、グループ実行の TEMP 世代と依存判定、統計、状態窓|
|`hardware/rtl/accelerator/ple/src/ple_pe.sv`|短い発行間隔に対して最終演算選択とオペランドの段を合わせる|
|`hardware/rtl/soc/soc_tang138k_top/PSC_AE350_PLE_cache.sv`|L2 のアドレス割当てとイベント出力|
|`hardware/rtl/soc/soc_tang138k_top/PSC_AE350_PLE.sv`|L1、L2、Flush、統計の接続|
|`hardware/rtl/soc/soc_tang138k_top/PSC_ONE_138K_SOC.v`、`hardware/rtl/tang138k/top/PSC_ONE_138K_Chip.v`|階層パラメータと統計の読取りデコード|
|`hardware/rtl/tang138k/timing/rebuild.sh`|隔離コピー内のパラメータ選択と配置候補の切替|
|`hardware/sim/testbench/ae350_bus_tb.sv`、`ae350_sv_bench.svh`、`ae350_v1_driver.svh`|800 MHz、状態窓、CPU_V1 命令発行、転送照合|
|`hardware/sim/testbench/ae350_cache_tb.sv`、`ae350_temp_tb.sv`、`ae350_hierarchy_profile.svh`|イベント端子、PE 別・段別の内訳|
|`hardware/sim/python_tool/ae350_hierarchy.py`、`test_ple_stream_group.py`|同一トレースの比較、短間隔発行と依存テスト|
|`software/os_rust/src/drivers/ple.rs`、`software/os_rust/src/kernel/syscall.rs`|SYS_PLE 4～7、所有権、初期化・実行・範囲検査付き読戻し・統計|
|`user_rtl/spiking_neural_network/build_pscos.py`、`pscos.rs`、`resident.rs`、`test_resident.py`|常駐オプション、照合、時間と性能カウンタの取得、トレース再生|
|`README.md`、`board/PSC-ChronoFabric_TANG138K/README.md`、`hardware/rtl/soc/soc_tang138k_top/README.md`、`docs/ae350-ple-hierarchy/`|測定条件、レジスタ、比較と再実行方法|
|`hardware/rtl/tang138k/user_logic/USER_LOGIC.v`、同 top の `PSC_ONE_138K_Chip.v`|HDMI 向け RGBZ アクセラレータと機能署名の切替|
|`hardware/rtl/tang138k/timing/PSC_ONE_tang138k_sdc.sdc`、`board/PSC-ChronoFabric_TANG138K/sdc/PSC_ONE_tang138k_sdc.sdc`|既定構成で存在しないページ同期器の 2 端子を別行に分離|
|`hardware/rtl/soc/cpu_v1/src/PSC_ONE_RV32_core.v`、`hardware/rtl/accelerator/ple/tb/{sdram_test,stream_timing}.sv`、`hardware/sim/testbench/snn_line_tb.sv`、`user_rtl/spiking_neural_network/profile_tang138k.py`|追加ポート接続と変更前 RTL との比較|
|`hardware/sim/Makefile.tang138k.psc_fpga`、`hardware/sim/makefiles/Makefile.tang138k.cpu`、`hardware/sim/python_tool/{build_ae350_diag,test_ae350_nn}.py`|クロック指定、RGBZ 試験と診断コード|
|`software/os_rust/{Makefile,README.md,src/board/tang138k/timer_measure.rs,tools/coremark_smoke.py}`|CPU 周波数の指定、ビルド依存、時間換算と検査|
|`hardware/sim/makefiles/Makefile.cpu`、同 `Makefile.nextpnr.{cpu,npu,chip,cache,cache.io}`|シミュレーションの依存関係と Yosys 探索|
|`hardware/sim/coremark_psc/runtime.c`、`hardware/sim/cocotb_tb/coremark/{coremark_test,coremark_cpucore_test}.py`、ローカルの `hardware/sim/tests/v1_branch_predict/run_coremark.py`|OS トラップ対応と参照パス修正|

ローカル成果物は `report/snn-ae350-XJarx51L/` 以下。変更前 RTL は `base/`、ビルド記録は `*.log`、Gowin の結果は `pnr/`、800 MHz 常駐版は `firmware800/`、比較用の従来版は `paired/{80,800}/PSCBOOT/` に置いた。SNNCPU、SNNPLE、KERNEL.MEM、USER.MEM と追加診断用の NNDIAG2、CNTPLE、ALUPLE を生成。COUNTER、ALU、NNPLE、NNDIAG は既存の実機用バイナリをそのまま再検証した。CPU_legacy、CPU_V2、CPU 側 DDR3 ブリッジ、MMIO ブリッジは変更していない。SDC のクロック周期は維持した。周波数切替と Makefile の検証は[実装結果](implementation.md)と[テスト一覧](makefiles.md)を参照。
