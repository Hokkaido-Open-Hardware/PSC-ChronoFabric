# hardware/sim の Makefile 検証

追跡中の Makefile.* 全 35 本で下記のターゲットを実行。選んだ試験のうち 31 本はすべて合格、1 本は一部失敗、1 本はリンク失敗、2 本はタイムアウト。ビットストリームの書込み、実カードの更新、clean、全オプションの組合せは対象外。RV64 は既存の専用テストのみで、AE350 や CPU_V1 からコアを切り替える変更は行っていない。

各行は hardware/sim で `make -f <ファイル> <ターゲット>` として実行する。複数のターゲットは別々に起動する。Rust のみ rust/ に移動する。干渉を避けるため、複数のシミュレーションは tmp/ 以下に置いた独立コピーで実行した。実プロジェクトの合成は[別表](implementation.md)。合格は当該ターゲットの範囲に限る。

|ファイル|ターゲットと引数|結果（同順）|
|---|---|---|
|Makefile.psc_fpga|`simulate_FPGA SV_FILE=counter`<br>`elf_FPGA SV_FILE=counter APP_NAME=COUNTER`|合格<br>合格|
|Makefile.tang138k.psc_fpga|`simulate_FPGA SV_FILE=counter`<br>`elf_FPGA SV_FILE=counter APP_NAME=COUNTER`|合格<br>合格|
|makefiles/Makefile.axi|`simulate_32bit_to_128bit_axi_bridge`<br>`simulate_PSC_RV32_CacheAXI`|合格<br>合格|
|makefiles/Makefile.cache|`simulate_ICACHE`<br>`simulate_IDCACHE`<br>`simulate_CACHE`|合格<br>合格<br>合格|
|makefiles/Makefile.coremark|`run_core_native CPU_VERSION=v1 ITERATIONS=1200`|合格|
|makefiles/Makefile.cpu|`simulate_PSC_ONE_TESTS CPU_VERSION=v1 TEST_PROGRAM_LIST=basic`|合格|
|makefiles/Makefile.cpu.core|`simulate_CPU_CORE CPU_VERSION=v1 TEST_PROGRAM_LIST=basic`|合格|
|makefiles/Makefile.cpu.mmu|`simulate_MMU`|合格|
|makefiles/Makefile.cpu.rv64.core|`lint_RV64_ALL`<br>`simulate_RV64_CORE`|失敗<br>合格|
|makefiles/Makefile.cpu.rv64.mmu|`simulate_MMU`|合格|
|makefiles/Makefile.mmio|`sim_mmio_all`|合格|
|makefiles/Makefile.mmio.i2c|`simulate_I2C`|合格|
|makefiles/Makefile.mmio.lcd|`simulate_PSC_LCD`|合格|
|makefiles/Makefile.mmio.mic|`simulate_PSC_MIC`|合格|
|makefiles/Makefile.mmio.sd|`simulate_PSC_SD`|合格|
|makefiles/Makefile.nextpnr.cache|`synth`|合格|
|makefiles/Makefile.nextpnr.cache.io|`synth`|合格|
|makefiles/Makefile.nextpnr.chip|`synth`|合格|
|makefiles/Makefile.nextpnr.cpu|`synth`|合格|
|makefiles/Makefile.nextpnr.npu|`synth`|合格|
|makefiles/Makefile.npu|`yosys_SA_2x2`<br>`simulate_all`|合格<br>合格|
|makefiles/Makefile.pfe|`simulate_PSC_PFE`|合格|
|makefiles/Makefile.pscos|`simulate_PSCOS SIM_USER=minimal SIM_FAST=1 PSC_UART_GUI=0 PSC_OS_STOP_AFTER_BOOT=1 PSC_UART_INTERACTIVE=0 PSC_UART_AUTO_PROMPT=0`|合格|
|makefiles/Makefile.pscos.robot|`simulate_ROBOT PSC_UART_GUI=0 PSC_ROBOT_AUTOTEST=1 PSC_UART_AUTO_PROMPT=1 SIM_FAST=1`|失敗|
|makefiles/Makefile.pscos.rust|`smoke_sd CPU_VERSION=v1`|時間切れ|
|makefiles/Makefile.pscos.rust.rv64|`smoke_sd`|時間切れ|
|makefiles/Makefile.riscv|`all TEST_GROUPS=rv32ui`|合格|
|makefiles/Makefile.riscv.sim|`simulate_CPU_CORE CPU_VERSION=v1 TEST_PROGRAM_LIST=single`|合格|
|makefiles/Makefile.sdcard|`test`|合格|
|makefiles/Makefile.sdram|`simulate_SDRAM`|合格|
|makefiles/Makefile.tang138k.cpu|`simulate_AE350_COUNTER`<br>`simulate_AE350_CACHE`<br>`simulate_AE350_BUS`<br>`simulate_RGBZ`|合格<br>合格<br>合格<br>合格|
|makefiles/Makefile.tang138k.nextpnr.chip|`synth`|合格|
|makefiles/Makefile.tang138k.nextpnr.ple|`test-alu`<br>`synth`|合格<br>合格|
|makefiles/Makefile.yosys|`yosys_cpu`<br>`yosys_npu`<br>`yosys_check`|合格<br>合格<br>合格|
|rust/Makefile.rust|`all`|合格|

## 切り分け

- 指定コマンドは最初に Verilator の PINMISSING で停止。CPU_V1 のラッパーで `invalidate_l1` を 0 に接続した。再実行で 8 PE と元の counter.sv が全 32 tick 一致。Tang 138K でも 800 / 80 MHz の両方で 32 tick 一致。
- `Makefile.yosys` の 3 ターゲットと NPU 単体は Yosys 0.52 で合格。20K 用の nextpnr 5 本は存在しない ./yosys/build/yosys を固定指定して失敗していた。指定済みの YOSYS を優先し、ローカルビルド、../../tmp/yosys-tang138k/yosys、PATH の順に探すよう変更。GW5A では 0.52 の cells_xtra_gw5a.v が構文エラーになる。隔離環境から既存ビルド 0.71+243 を参照して 7 本の synth が合格。138K では 256 行・256 KiB の PLE 単体とチップ全体でも再試験した。nextpnr の配置配線結果は含まない。
- CPU_V1 の基本試験は最初 lpu_test1 だけが 0xdead0003。専用テストで必要な LPU を有効にした一時コピーを使い、NPU 試験とシミュレータのビルド先を分離した。修正後は 55/55 合格。
- CoreMark の OS トラップとベンチ用ランタイムの不整合、旧モジュール名と旧 Makefile パスを修正。動作確認用の run_core 1 反復は最小 10 秒判定により失敗した。この判定を維持し、既存の run_core_native 1,200 反復を実行。Correct operation validated、測定 1,489,682,498 cycles、テスト内の 100 MHz 換算で 14.896 秒。これは CPU_V1 のゼロ待ちメモリ試験で、AE350 の実機スコアには使わない。
- SD のホスト試験は ptrace 下で LeakSanitizer が停止。隔離先で同じ make test をサンドボックス外で再実行し、FAT32、KERNEL.MEM と USER.MEM の照合まで合格。実 SD は使用していない。
- RV64 の lint_RV64_ALL は、単体コアの lint 通過後、既存の SoC ラッパーで未接続 15 件、幅拡張 19 件がエラー扱い。単体の命令実行試験と MMU 試験は合格。RV64 RTL は変更していない。
- ロボットの初回は隔離コピーの oofatfs が不足。追加後、フルシェルの末尾 0x004f3780 が保護領域の開始 0x004df000 を超え、リンクに失敗した。隔離環境で -Oz とセクション回収を試した場合も末尾は 0x004eec60。スタック保護と OS のメモリ配置は維持した。
- Rust 版の RV32 と RV64 はそれぞれ SD イメージ生成と RTL 起動を確認。各 1,200 秒の壁時計上限までにプロンプトを確認できず、両方とも判定保留。ハードウェアのサイクル上限まで実行した結果ではない。別途実施した AE350 の起動モデル試験とは判定を分ける。
- ログと終了コードは report/snn-ae350-XJarx51L/make/ に保存。ログ中の初回失敗と再試験を区別すること。テスト中の旧設定は 800 MHz、クロック比較用は 80 MHz、最終設定は 800 MHz。HDMI 向け USER_LOGIC 無効化後は EXTS、RGBZ、counter、常駐 SNN と通常 PLE の回帰を再実行した。
