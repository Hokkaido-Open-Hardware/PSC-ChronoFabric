# PSC-ChronoFabric 操作マニュアル

対象は Tang Nano 20K、CPU_V1（RV32IM）、Rust 版 PSC-OS。例では [8 ビットカウンター](../../user_rtl/counter/counter.sv) を Rust に変換し、SD カードから実行する。シェルの例を除き、コマンドはリポジトリ直下で実行する。

## 1. シミュレーション

### 1.1 回路の機能比較

実機や SD カードを使わずに、カウンターの出力を 32 tick 分比較する。開発環境の準備は第 2 章を参照する。

```sh
make -C hardware/sim -f Makefile.psc_fpga simulate_FPGA CPU_VERSION=v1 SV_FILE=counter TICKS=32
```

Icarus で元の SystemVerilog を動かし、Verilator 上の CPU_V1 から SoC の PE 数に合わせて生成した命令を PLE で実行する。既定の 8 PE 構成ですべての出力が一致すると `PASS: PLE (8 PE, VLIW) == SystemVerilog (32 ticks)` と表示される。`SV_BACKEND=auto` は CPU 単体または PLE の実行幅を測定プロファイルから選び、`ENABLE_PLE=0` は CPU_V1 単独を強制する。ログは `tmp/psc_fpga/designs/counter/reference.log` と `trace.log`。同名モジュールの作業ファイルは再実行時に更新される。

既定の機能照合では `PLE_CLK` の立ち上がりを 20,000 ns 以上離し、各 tick の出力を待つ。`PLE_CLK_PERIOD_NS` を指定すると固定周期で実行し、次の立ち上がりまでの出力を検査する。

### 1.2 OS の SD 起動と UART 操作

起動だけの検査には次を使う。プロンプトが出ると終了する。

```sh
make -C hardware/sim -f makefiles/Makefile.pscos.rust smoke_sd CPU_VERSION=v1
```

回路を含むカードで対話する場合は、作業場所を分けて OS を準備し、回路入りの HEX を配置してから `run_rust` を呼ぶ。通常の `simulate_SD_PSCOS` は準備段階で SD イメージを作り直す。以下は 10 ns 周期のモデル用で、実機用の COUNTER を上書きしないよう SIMCNT という名前を使う。

```sh
RUN="$PWD/tmp/psc_os_timing_sim"
make -C hardware/sim -f makefiles/Makefile.pscos.rust prepare_rust CPU_VERSION=v1 RUST_RUN_DIR="$RUN"
make -C hardware/sim -f Makefile.psc_fpga sd_FPGA SV_FILE=counter APP_NAME=SIMCNT CPU_CLOCK_HZ=100000000 ENABLE_PLE=0
cp tmp/psc_fpga/sd/SIMCNT/sdcard.hex "$RUN/sdcard/sdcard.hex"
make -C hardware/sim -f makefiles/Makefile.pscos.rust run_rust CPU_VERSION=v1 RUST_RUN_DIR="$RUN" \
    CLK_PERIOD_NS=10 PSC_UART_GUI=0 PSC_UART_INTERACTIVE=1 PSC_UART_AUTO_PROMPT=0
```

プロンプトで `fabric_run simcnt --bench` を実行する。UART ログは `$RUN/log_uart/uart.log`。SD の読み込みには時間がかかる。起動端末の Ctrl-C はシミュレータを終了させる場合があるため、監視の停止には q を使う。

上記の OS 起動例では CPU 単体の ELF を使う。PLE 版の検証結果と対応する SD イメージの生成方法は、[PSC-OS の CPU・PLE 比較](../neural-network-performance.md#pscos-elf)を参照する。

## 2. 開発環境とコンパイル

Linux 上で GNU Make、Python 3、Yosys、Icarus Verilog、Verilator、cocotb、C++ コンパイラ、Rust/Cargo、Clang、LLVM、RISC-V GCC/binutils、ripgrep を用意する。OS は Picolibc の RV32I/ILP32 ライブラリを使う。Cargo はオフラインでビルドする。詳しくは [OS のビルド条件](../../software/os_rust/README.md#build) を参照する。

```sh
export PATH="$HOME/.cargo/bin:$PATH"
rustup target add riscv32im-unknown-none-elf
rustup target list --installed
command -v yosys iverilog vvp verilator cocotb-config riscv64-unknown-elf-objcopy
make -C software/os_rust BOARD=psc_one CPU_VERSION=v1 verify
```

### 回路だけ追加・更新する

OS と FPGA がタイミング測定に対応済みなら、次のように ELF だけを作れる。

```sh
make -C hardware/sim -f Makefile.psc_fpga elf_FPGA SV_FILE=alu APP_NAME=ALU TICKS=32
make -C hardware/sim -f Makefile.psc_fpga elf_FPGA SV_FILE=edge_detector APP_NAME=EDGE_DET
```

| 指定 | 意味 |
|---|---|
| `SV_FILE` | `user_rtl/*/` 内の一意なファイル名。パス指定時は `hardware/sim` からの相対パスまたは絶対パス |
| `TOP` | トップモジュール名。省略時は最初の module 宣言から検出 |
| `APP_NAME` | FAT 短縮名の本体。英数字、下線、ハイフンの 1〜8 文字。省略時はモジュール名。出力は大文字 |
| `TICKS` | ELF に埋め込む入力列の長さ。既定は 32。ベンチ測定回数は別に 10,000 tick |
| `CPU_CLOCK_HZ` | ELF が周波数計算と周期制御に使う CPU クロック。単位は Hz |
| `SV_BACKEND` | `elf_FPGA` と `sd_FPGA` の既定は `auto`。CPU 単体の指定は `cpu`、PLE の指定は `ple` |
| `SV_PLE_TARGET` | 既定の `board` は Tang Nano 20K の 1 PE。`sim` は PLE 対応の 8 PE チップシミュレーション向け |
| `ENABLE_PLE=0` | CPU 単体を強制 |

**クロック設定を確認する。** 既定値は [Tang 20K トップ](../../hardware/rtl/tang20k/top/PSC_ONE_Chip.v) の `CLK_FREQ` から取得し、現行 RTL では 60 MHz。PLL やシミュレーションの設定を変えた場合は、実際の CPU クロックを `CPU_CLOCK_HZ` に指定して回路 ELF を再生成する。設定は `tmp/psc_fpga/designs/<モジュール名>/clock.rs` とレポートの System Clock で確認できる。

### 出力先

| 回路 | APP_NAME の例 | 通常の ELF 出力先 |
|---|---|---|
| counter | COUNTER | `tmp/psc_fpga/sd/COUNTER/COUNTER.ELF` |
| alu | ALU | `tmp/psc_fpga/sd/ALU/ALU.ELF` |
| edge_detector | EDGE_DET | `tmp/psc_fpga/sd/EDGE_DET/EDGE_DET.ELF` |
| fsm | FSM | `tmp/psc_fpga/sd/FSM/FSM.ELF` |
| logic_gate | LOGIC_GA | `tmp/psc_fpga/sd/LOGIC_GA/LOGIC_GA.ELF` |
| shift_register | SHIFT_RE | `tmp/psc_fpga/sd/SHIFT_RE/SHIFT_RE.ELF` |

過去の 80 MHz 検証で使った生成先は `tmp/timing/sd/<APP_NAME>/`。`tmp/` はローカルの生成先で、別の環境では上記の手順で作り直す。

## 3. SD カードの構成

```text
SD ルート/
├── KERNEL.MEM
├── USER.MEM
├── COUNTER.ELF
├── ALU.ELF
└── EDGE_DET.ELF
```

- `KERNEL.MEM` と `USER.MEM` は同じビルドの組を使う。ブートローダーがカーネルを読み、カーネルがシェルを読み込む。`USER.MEM deferred to kernel` は正常なログ。
- 各 ELF はルートに並べる。実機で複数の回路を使う場合は必要な ELF を追加する。`sd_FPGA` が生成するイメージは指定した回路 1 個を含む。`elf_FPGA` は既存のイメージを更新しない。
- `bootrom.mem` と `bootloader_fat32.mem` は FPGA 側の ROM 用。`kernel.elf`、`user.elf`、`fw.mem`、Rust ソースは SD へのコピー不要。
- `sdcard.img` は FAT32 ディスク全体のイメージ。`sdcard.hex` は RTL モデルの読み込み用。どちらも実機のルートへ通常ファイルとして置く必要はない。

## 4. 実機での起動手順

1. CPU_V1 のビットストリームに、今回の [cycle / cycleh 対応 CSR](../../hardware/rtl/soc/cpu_v1/src/Csr.sv) と SD 起動用 ROM が入っていることを確認する。RTL 更新後は FPGA の再合成、配置配線、書き込みが必要。
2. 次のコマンドで元の RTL と生成コードを比較し、OS とアプリをビルドする。

```sh
make -C hardware/sim -f Makefile.psc_fpga simulate_FPGA SV_FILE=counter TICKS=32 CPU_VERSION=v1
make -C hardware/sim -f Makefile.psc_fpga sd_FPGA SV_FILE=counter APP_NAME=COUNTER TICKS=32
```

3. `tmp/psc_fpga/sd/COUNTER/` にある **KERNEL.MEM、USER.MEM、COUNTER.ELF** を MBR パーティション付き FAT32 の SD カードのルートへコピーする。
4. SD カードを挿して起動し、実機 UART を 115200 bps に設定する。シェルで次を入力する。

```text
PSC_OS> fat32_ls
PSC_OS> fabric_run counter
PSC_OS> fabric_run counter --bench
```

通常実行では最初の出力が 0、以降は 1 ずつ増える。既定の 32 tick では最後が 31 になる。測定だけ行う場合は `--bench` を使う。

## 5. PSC-OS のコマンド

回路名は必須。大文字小文字は区別せず、末尾の `.ELF` は省略できる。シェルの入力枠は 64 バイトで、空白またはタブで最大 8 トークンに分ける。

| コマンド | 用途 |
|---|---|
| `help`、`hello` | コマンド一覧、UART 応答の確認 |
| `fat32_info`、`fat32_ls` | FAT32 の情報、ルートのファイル一覧 |
| `run COUNTER.ELF` | 汎用 ELF の起動。タイミングオプションは渡さない |
| `fabric_run counter` | 入力列を 1 周し、各 tick の出力と最終レポートを表示 |
| `fabric_run counter --bench` | 入力列を繰り返し、10,000 tick の測定だけ実施 |
| `fabric_run counter --freq 100000` | 100 kHz を目標に 1 周。Hz 単位の正整数を指定する |
| `fabric_run counter --auto` | 事前測定後に初期状態へ戻し、Safe Fmax を目標に 1 周 |
| `fabric_run counter --monitor` | 自動測定後、連続監視。q または Ctrl-C で停止して集計を表示 |
| `fabric_run counter --freq 10000 --monitor` | 事前測定を省略し、10 kHz を目標に連続監視 |
| `exit`、`quit`、`q` | シェルで入力すると OS が再起動する。連続監視中の q は監視だけを終了する |

`--bench` は単独で使う。`--auto` と `--freq` は同時に指定できない。`--freq` の上限は CPU クロック。周期指定時には UART に毎 tick 出力しない。監視中は 256 tick ごと、256 Hz 未満では毎 tick 停止入力を確認する。

`fabric_run --auto` の自動設定は実行時の**目標周波数**に対して行う。CPU 単体か PLE か、実行 PE 数をいくつにするかは、ELF 生成時の `SV_BACKEND` が決める。

### --auto の処理

1. 新しい回路で 10,000 tick を実行し、最大実行クロック数を求める。
2. CPU クロックを最大実行クロック数で割り、さらに 0.8 を掛ける。整数 Hz に切り捨てて目標周波数とする。
3. 回路を作り直し、入力列の先頭から実行する。測定用と通常実行用にそれぞれレポートが出る。
4. 実行後に Timing Status と Deadline Miss Count の両方を確認する。違反があれば `--freq` で周波数を下げ、同じ入力で再確認する。

自動設定は開始時の 1 回。実行中の負荷変動には追従しない。例えば 100 MHz で最大 500 clk なら 160 kHz を指定して実行する。未観測の入力、割り込み、キャッシュミス、集計処理によって違反する可能性がある。

## 6. レポートの読み方

以下は CPU_V1 の RTL シミュレーションで得た値。100 MHz、counter、32 個の入力を循環、`--bench` を使用した。検証用テストベンチでカーネルとシェルを RAM に事前配置し、ELF は PSC-OS が SD からロードした。実機の測定値や配置配線後の Fmax とは区別する。

```text
PSC-FPGA Virtual Logic Timing Report
System Clock       : 100.00 MHz
Execution Mode     : Rust (E2E)
Measured Ticks     : 10000
Counter read pair  : 20 clk (included)
Min Cycles         : 131 clk/tick
Avg Cycles         : 173.68 clk/tick
Max Cycles         : 443 clk/tick
Peak Fmax          : 763.36 kHz
Average Fmax       : 575.76 kHz
Worst Fmax         : 225.73 kHz
Safe Fmax          : 180.59 kHz
Safety Margin      : 20 %
```

測定区間は入力取得から状態更新と出力取得まで。PLE 版ではシステムコールと PLE の実行完了待ちを含む。ELF ロード、PLE 命令の初期転送、回路初期化、周期待ち、統計集計、UART 出力は区間外。CPU_V1 のユーザー用 CSR を上位、下位、上位の順に読み、上位が変わったらやり直す。起動時に連続した読み出しの差を 16 回調べ、最小値を表示する。測定値からは差し引かない。

| 項目 | 算出方法 |
|---|---|
| Peak / Average / Worst Fmax | CPU 周波数を最小、平均、最大の各 clk/tick で割る。平均には総クロック数と測定数を使う |
| Safe Fmax | Worst Fmax × 0.80。マージンは [timing.rs](../../SV2Rust/bench/timing.rs) の `MARGIN` |
| Cycle Budget | CPU 周波数 ÷ 目標周波数の整数部。周期待ちでは端数を累積して補正 |
| Cycle Slack | Cycle Budget − Max Cycles |
| Clock Margin | Safe Fmax − 目標周波数 |
| Utilization | Max Cycles ÷ Cycle Budget × 100 |
| Deadline Miss Count | 開始遅延と実行時間の合計が予算を超えた tick 数 |
| Maximum Overrun Cycles | 最大の超過クロック数。警告欄の Tick は 1 始まり |
| Deadline Miss Rate | 違反 tick 数 ÷ 総 tick 数 × 100 |

**PASS** は目標が Safe Fmax 以下、**WARNING** は Safe Fmax 超かつ Worst Fmax 以下、**FAIL** は Worst Fmax 超。表示用の丸め前に判定する。`fabric_run: exit 0` はアプリの正常終了を示す。タイミングの合否は別に確認する。

### 同じモデルでの期限検証

| 実行条件 | E2E 判定 | 期限超過 | 最大超過 |
|---|---|---|---|
| `--freq 10000000` | FAIL | 32 / 32 | 1,014 clk |
| `--auto`（目標 180.59 kHz） | PASS | 26 / 32 | 358 clk |
| `--freq 10000 --monitor`（q で停止） | PASS | 1 / 256 | 81,138 clk |

自動設定時は予算 553 clk に対して実行時間が最大 440 clk でも、開始の遅れを含めると 26 回超過した。10 kHz 監視では最初の 128 件を集計した直後の 129 tick 目に 90,890 clk の開始遅延を観測した。実行時間は 248 clk だった。連続運転では集計境界をまたぐ長さで試験し、許容できる遅延と照合する。

## 7. 回路設計と性能評価の注意点

- 標準変換は 1 ファイル 1 モジュール、単一立ち上がりクロック、2 値の合成可能な回路が対象。入出力は 1〜64 ビット。複数クロック、ラッチ、遅延、X/Z 依存の動作、組み合わせループは避ける。詳細は [変換の対応範囲](../../SV2Rust/README.md#対応範囲) を参照する。
- 順序回路のノンブロッキング代入は旧状態から全更新値を計算して一括反映する。生成 Rust を手で逐次代入に変えると動作が変わる。変更後は元 RTL と tick 単位で比較する。
- 回路の初期値はゼロ。同期リセット値を得るにはリセットを有効にして 1 tick 進める。標準入力列は先頭で `rst` / `reset` を 1、`rst_n` / `reset_n` を 0 にする。counter の en は常に 1。他の一般データ入力は固定シード 473 の疑似乱数。入力列の周回時にはリセットも再出現する。32 tick 列で 10,000 tick 測っても 10,000 種類の入力を網羅しない。
- SD 用 ELF は固定入力列を使う。実 GPIO と外部クロック同期の試験にはチップシミュレーションの `simulate_FPGA` を使う。ELF のレポートは CPU から見た処理時間を表示し、生成時の `SV2Rust backend` に実行方式が出る。
- 周期指定時は最大 128 tick の結果を 2 KiB の作業領域に保存して集計する。処理が遅れたら完了時点から再同期する。集計や UART 受信確認の遅れは次の開始遅延に現れる。E2E が PASS でも違反件数がゼロとは限らない。
- PSC-OS Rust の RV32 版では ELF は 48 KiB 以下、ロード領域は 16 ページ、スタックは 16 KiB。大きな回路や入力列では生成サイズを確認する。入力列を短くすると測定条件が変わるため、比較時には長さとクロック設定を記録する。

## 8. トラブルシューティング

| 症状 | 確認箇所 |
|---|---|
| ELF を開けない | `fat32_ls` でルート直下の名前と拡張子を確認。長いモジュール名には短い APP_NAME を指定 |
| レポートが出ない、Timing options require a rebuilt SV2Rust ELF | 旧 ELF は従来動作のみ。新しい OS と ELF を同じソースから作り直す |
| Timing unavailable | CPU_V1 の cycle / cycleh、目標 Hz、事前測定の Safe Fmax が 1 Hz 以上かを確認 |
| PSC-OS PLE error -1 | PLE 対応の Rust カーネルを使い、ELF 生成時の搭載 PE 数と実行先を照合する |
| command line too long | 旧版の入力は 31 バイトまで。今回の KERNEL.MEM と USER.MEM に更新 |
| 期待した周波数と違う | System Clock と実際の PLL または SIM 周期を照合し、CPU_CLOCK_HZ を指定して ELF を再生成 |
| SIM で出力が一致しない | 同じ入力列の reference.log と trace.log を調べ、リセット極性、ビット幅、符号、X/Z、外部クロック周期を確認 |

ホスト計算テストと CSR 桁上がりテストは [SV2Rust のテスト手順](../../SV2Rust/README.md#仮想回路のタイミング測定cpu_v1) から再実行できる。
