# SV2Rust

[Tang Mega 138K の測定と再実行手順](../docs/tang138k-sv-performance.md)では、AE350 側のバスモデルから DDR3 版 PLE を駆動する。一般 SV は `ple/benchmark/tang138k.py`、連続推論などは同じスクリプトの `--extra`、Ising は `ple/benchmark/tang138k_ising.py` を使う。CPU_V1 と SDRAM 版の AUTO プロファイルはこの測定には使わない。

[2026 年 12 月 21 日の CPU_V1 と SDRAM 版の再測定](../docs/ple-regression-20261221/README.md)に、以下の Ising と SNN の集計元を掲載した。

## SNN の実機計測

Tang Mega 138K で `PLE_READ_CYCLES` に対応する KERNEL.MEM を起動し、`fabric_run SNNCPU.ELF` と `fabric_run SNNPLE.ELF` を順に実行する。各 ELF は同じ入力列を使い、10 万ニューロンを更新する 1 sweep を 1 tick として 8 tick を計測する。

- CPU 演算は入力設定後の `tick` と組み合わせ出力の取得を CPU の cycle（既定 800 MHz、比較用は 80 MHz）で測る。PLE 演算は `ple_sdram` の `+0x3C` にある busy カウンタ（80 MHz）を使い、命令取得・メモリ待ちを含む。周波数の異なるビルドの比較には Average Fmax と Neuron updates/s を使う。
- E2E は両方とも CPU サイクルで、入力準備から次状態の取得まで。PLE では SYS_PLE、MMIO 入出力、完了待ちを含む。busy カウンタの読み出しは区間外。CPU の内側の計時コストは含む。
- 通常版は各タイルを 8 sweep 進めてから次のタイルに移る。同じ sweep の 3,125 区間の合計から最小・平均・最大を求める。初期化、リング折返しの事前計算、UART、発火数の集計、正解照合は除外する。全 20 万語と折返し状態の PASS 判定は従来通り。
- [常駐版](../docs/ae350-ple-hierarchy/README.md) は 1 sweep ずつ二面の状態を切り替える。
- 平均周波数は `カウンタ周波数 × 8 ÷ 合計クロック`。毎秒更新数は平均周波数の 10 万倍。実機値は実行時の表示を参照。[ビルド方法](../docs/ple-regression-20261221/README.md)

## 既存環境と実装方針

既存の [V1コア](../hardware/rtl/soc/cpu_v1/src/PSC_RV32_core.sv) はRV32Iと整数乗除算に対応する。[CPU単体シミュレータ](../hardware/sim/makefiles/Makefile.cpu.core) はV1を選択でき、[CoreMarkのコア単体テスト](../hardware/sim/cocotb_tb/coremark/coremark_cpucore_test.py) は命令バーストとデータポートにメモリを接続する。[Rust OSのボード設定](../software/os_rust/src/board/psc_one/board.mk) と同じ `riscv32im-unknown-none-elf` を採用した。性能測定ではV1本体とコミット信号を直接使用し、ベアメタルの小さいファームウェアをRAMにロードする。

| 段階 | 採用した方法と理由 |
| --- | --- |
| パラメータ展開・型解決 | YosysのSVフロントエンドと `proc -norom` を使用する。独自パーサーで文脈依存の幅・符号や代入優先順位を再実装する負担を避け、JSONのワード演算セルとDFFを利用できる。 |
| コード生成 | Python標準ライブラリでJSONを読み、組み合わせ依存関係をトポロジカル順に並べる。連続したビットを同じ整数のスライスとしてまとめ、各メソッドの出力に必要な演算だけを出力する。 |
| 検証 | Icarus Verilogで元のSVを実行し、Rustと同じ入力のもとで立ち上がり前後の出力を比較する。性能評価ではRV32の実行出力も元RTLと比較する。 |

## 変換とAPI

Python 3.9以降、YosysとRustが必要。以下のコマンドはリポジトリのルートから実行する。

```sh
python3 SV2Rust/sv2rust.py user_rtl/counter/counter.sv --top counter -P WIDTH=16 -o /tmp/circuit.rs
rustc --crate-type=rlib --target=riscv32im-unknown-none-elf -O /tmp/circuit.rs -o /tmp/libcircuit.rlib
```

生成物は依存クレート、ヒープ、浮動小数点を使わない。外部入出力は `Inputs` と `Outputs` にポート名の `p_` 接頭辞付きフィールドとして公開する。符号付きポートもビット列で受け渡す。

```rust
use circuit::{Circuit, Inputs};

let mut circuit = Circuit::default();
circuit.reset();
circuit.set_inputs(Inputs { p_rst: 0, p_en: 1 });
assert_eq!(circuit.eval_comb().p_count, 0);
circuit.tick();
assert_eq!(circuit.get_outputs().p_count, 1);
```

- `reset()` はシミュレータの初期状態としてレジスタ、入力、メモリをゼロにする。RTL自身が定める同期リセット値を得るには、対応する入力をアサートして `tick()` を実行する。
- `set_inputs()` は各値をポート幅に切り詰める。入力は次の呼び出しまで保持される。
- `eval_comb()` と `get_outputs()` は現在の入力と状態から出力スナップショットを返す。
- `tick()` はクロックの立ち上がり1回に相当する。全D入力を旧状態からローカル変数に計算してから全Qを更新する。純粋な組み合わせ回路では状態更新は空になる。

## 対応範囲

標準CLIは1ファイル1モジュール、単一の立ち上がり入力クロック、2値回路を対象とする。直接入力からの非同期リセット（定数へのリセット）は、入力設定時と立ち上がり時に反映する。宣言、parameter/localparam、assign、always_comb、always_ff、always @(posedge clk)、if/else、case、ノンブロッキング代入、算術・比較・論理・ビット演算、シフト、選択、連結に対応する。ベンチマークのgenerate-forはYosysで定数展開する。

ポート、スカラー演算の幅は1〜64ビット。内部の広いパック済みレジスタとマルチプレクサは独立したワードに分割する。32ビットまではu32、それ以上はu64を使う。符号拡張後に比較・算術右シフトを行い、演算結果をSVの幅に切り詰める。加減乗算はラップする。シフト量がワード幅以上の場合はゼロまたは符号ビットで埋める。

CPU向けの生成では、0番地から始まる初期値指定のないメモリを整数配列として保持する。各メモリは1〜64ビット幅で、組み合わせ読み出し1ポートと立ち上がり書き込み1ポートに対応する。読み出しをレジスタで受ける同期読み出しでは、同じエッジで書き込む前の値をサンプルする。書き込みはビット単位でマスクできる。範囲外の読み出しは0を返し、範囲外の書き込みは無視する。メモリを使う回路では `Circuit::new()` を `const` コンストラクターとして利用できる。PLE指定時はCPUにフォールバックする。 [10万ニューロンの状態RAMを使う例](../user_rtl/spiking_neural_network/spiking_neural_network.sv)

モジュール内の組み合わせ関数 `function` と `function automatic` はYosysで展開する。入力引数、ローカル変数、関数からの別関数呼び出し、関数名への代入、末尾の単一の `return 式;` に対応する。全経路で戻り値を定義すること。途中のreturn、明示的なstatic、void、output・inout・ref引数は未対応。使用例は [CRC-8受信回路](../user_rtl/sequence_fsm/sequence_fsm.sv) を参照。

合成可能な2値入力と定義済みの出力が比較対象になる。電源投入時のX伝播、Z、範囲外の動的選択に伴うX、ゼロ除算時のXは再現しない。ランタイムのゼロ除算・剰余は0を返す。明示的なX/Zリテラル、遅延、シミュレーション用タスク、派生信号による非同期リセット、ラッチ、複数クロック、未対応セルは変換エラーになる。組み合わせループと未駆動・多重駆動はYosysの `check -assert` と依存関係検査で診断する。

## タイルカーネル

`--tile-replicas N` は、旧状態・近傍・係数を入力ポート、次状態を出力ポートで受け渡す組み合わせモジュールから、再利用できるカーネルを生成する。`--tile-shared-input PORT` で複数の処理要素が共有する入力を指定する。各ポートは32ビット以下、複製後の入出力はそれぞれ64ワード以下。同一ファイル内の組み合わせサブモジュールは展開してから複製する。

```sh
work=$(mktemp -d "$PWD/tmp/sv2rust-tile.XXXXXX")
python3 -B SV2Rust/sv2rust.py user_rtl/ising_anneal_matrix/tile_site.sv --top tile_site \
  --tile-replicas 8 --tile-shared-input threshold_1_to_4 --tile-shared-input threshold_5 \
  --mode PLE --ple-lanes 8 -o "$work/circuit.rs"
```

入力配列は共有ポートをオプション指定順に並べ、その後に各複製の固有入力をモジュールの宣言順に置く。出力も複製順・宣言順になる。`INPUT_PORTS` と `OUTPUT_PORTS` で配列の並びを確認できる。CPU向けは `--mode RV32IM` で `evaluate` を生成する。PLE向けは `TilePle::attach` で命令列を一度ロードし、必要なタイル数だけ `evaluate` を呼ぶ。サイズと境界、初期値、位相間の同期はホストが管理する。

`Layout::line` と `Layout::new` で1次元・2次元の領域とタイル寸法を設定できる。`Grid` は行優先の状態を保持し、`load` と `store` でタイルを転送し、`read` でタイル相対座標のHaloを取得する。`phase` は色分け更新などの独立した書き込みに使う。`phase_to` は前の全状態を読むステンシル向けに別の出力領域を書き換える。両メソッドとも全タイルの処理完了後に戻る。`reduce` でSUM、XOR、MIN、MAXなどを集計する。[Rustランタイム](ple/runtime/tile.rs) · [PLEドライバー](ple/runtime/tile_ple.rs) · [イジングモデルの照合・性能結果](../docs/ising-tile-performance.md)

SDRAM PLEと専用キャッシュを `PLE_TILE_DMA=1` で構成した場合、同じ命令列を `TileDma::attach` でロードできる。`Plan` に配列、行ストライド、タイル、Halo参照、出力先、リダクションを設定し、`execute` で全タイルの完了を待つ。CPUによる領域の初期化と回収にはキャッシュ同期APIを使用する。 [DMA用Rustランタイム](ple/runtime/tile_dma.rs) · [レジスタ仕様と複数SV回路の性能](../docs/tile-dma-performance.md)

## GPIOシミュレーション

GPIOアダプターは32ビットのピン状態を受ける。`clock` は外部クロックのピン番号、各ポート値は最下位ビットのピン番号で、上位ビットは続くピンを使用する。全入出力を指定し、ピンの重複や範囲超過はエラーにする。[8ビットカウンターの設定例](counter_gpio.json)

```sh
python3 SV2Rust/sv2rust.py user_rtl/counter/counter.sv --top counter -o /tmp/circuit.rs
python3 SV2Rust/gpio.py user_rtl/counter/counter.sv --top counter --config SV2Rust/counter_gpio.json -o /tmp/gpio.rs
```

生成した回路を `circuit` クレート、アダプターを呼び出し側の `mod gpio` として使用する。`Gpio::default()` で生成したインスタンスは、初期クロックレベルをLowとして前回のレベルを保持する。`sample(pins)` は立ち上がりで入力を取得し、1 tick実行して出力ピンの値を返す。他のサンプルでは直前の出力を返す。実ピンのポーリングはPhase 1の測定には含めていない。

## 性能と照合結果

CPU_V1 と SDRAM 版 PLE 8 PE で、README に掲載したチップ実行例と回路別の評価を再実行した。全結合ニューラルネットの小型版・大型版、一般回路、SNN、イジング、モーター制御の照合条件と測定値を掲載している。 [README掲載SystemVerilogの再実行](../docs/readme-sv-regression.md)

PSC-RV32 V1上で32段（3,632ゲート、512 FF）は983クロック/tick、33段（3,746ゲート、528 FF）は1,007クロック/tickだった。1 GHz仮定でそれぞれ1.0173 MHzと0.9930 MHzに相当する。ホスト比較の8,628時点、V1の6構成198出力が元のRTLと一致した。[全構成の性能・合成規模・メモリ使用量](../README.md#測定結果)

### 2次元 Ising 焼きなまし回路

CPU_V1 の RTL シミュレーションで、`ising_anneal_matrix` の既定の 4×4・混合結合は、CPU 単体の平均 **25,510.068 クロック／半スイープ**から、PLE 8 PE で **19,790.475 クロック／半スイープ**になった。1 スイープは片色ずつ更新する 2 tick で、処理速度は **1.29 倍**だった。CPU 単体は 4 行列サイズの全 4,624 tick、PLE 8 PE は 4×4 の全 2,122 tick で Icarus の全出力と一致した。

既定の 8×8 は CPU 単体で平均 **154,511.814 クロック／半スイープ**だった。8 PE 版は **1,450 命令行**を必要とし、現行 RTL の上限 1,024 行を超えた。 [評価対象 RTL](../user_rtl/ising_anneal_matrix/ising_anneal_matrix.sv) · [測定条件・解の品質・再実行手順](../docs/ising-anneal-performance.md)

## 再現と測定条件

検証時の環境はYosys 0.52（ABC同梱）、Icarus Verilog 12.0、Verilator 5.050、rustc 1.97.1、GNU RISC-V binutils。VerilatorのビルドにC++コンパイラとmakeが必要。ターゲットの有無は `rustup target list --installed` で確認できる。

```sh
python3 SV2Rust/test.py
python3 SV2Rust/benchmark.py --build /tmp/psc-fpga-phase1
```

比較テストは固定シードの360ベクトルで13構成を検証する。初回の同期リセット以前を除き、各構成719時点で照合する。8ビットカウンターの桁あふれ、FSMの遷移、幅の異なる符号付き演算、シフト境界、caseの全分岐、GPIOの立ち上がり保持、未対応入力の拒否を含む。

性能評価は16ビットの各段に状態を保持し、ローテートした旧状態に前段の旧状態を加算する。全段のXORを外部出力に接続し、合成後に各規模で `FF == 16 × LANES` を確認する。

| 結果の列 | 定義 |
| --- | --- |
| target / lanes | 目標ゲート規模と展開した段数 |
| gates | Yosys `synth` のABC汎用セルマッピング後、FFを除いた組み合わせセルの個数。XORや複合ゲートも各1個と数え、同期リセット付きFFはFFに含める。 |
| LUT4 / FF | 同じRTLの独立した `synth -lut 4` による4入力以下のLUT数と、汎用マッピングでの1ビットFF数。LUTマッピングは規模の算出に使用する。 |
| state_B / circuit_B | この16ビット回路の内部レジスタを保持するバイト数（1段1 u32）と、RV32側の `size_of::<Circuit>()` による入力込みの常駐バイト数。スタックは対象外。 |
| image_B | スタートアップ、計測呼び出し、刺激生成を含むロード可能なファームウェアイメージのバイト数 |
| inst_avg / cycles_min, avg, max | 1 tick当たりのコミット済み命令数の平均とCPUクロック数の最小・平均・最大 |
| virtual_Hz | 仮定したCPU周波数1,000,000,000 Hzを平均CPUクロック数で割り、整数Hzに丸めた推定値 |

RV32IMファームウェアを最適化レベル3、fat LTOでビルドする。V1コアの命令・データポートに1 MiBの共有RAMを接続し、命令バーストは連続8ワード、データは要求後の次の立ち上がりで応答する。OS、実GPIO、外部キャッシュ、SDRAMの待ち時間は含まない。1 GHzは換算用の仮定である。

計測窓は `step` 呼び出しのJALがコミットした時点から、戻り先の命令がコミットする直前まで。入力設定・状態更新・出力取得と呼び戻しを含み、刺激生成とログ書き込みは窓外に置く。同期リセット1回を除く32 tickを集計する。目標4規模と1 MHz境界の追加2構成で、それぞれ33個のRV32出力をIcarusの元RTLと照合してから[CSV](results/benchmark.csv)と[Markdown](results/benchmark.md)を更新する。指定したビルド先の各規模のディレクトリには生成Rust、ELF、RAMイメージ、各tickのクロック・命令数と出力を記録した `trace.log` が残る。

## 実用RTLのホストベンチマーク

UART、SPI、同期FIFO、CPU_V1、CPU_V1＋RAM＋UARTについて、Icarus、Verilator、生成Rustのrelease／nativeビルドを同じ入力で比較する。使用するRTL、クロックごとの照合条件、ホスト実測値、再実行方法は[実用RTLの測定報告](practical/README.md)にまとめた。

## hardware/sim から CPU_V1 と PLE で実行する

Python 3.9以降、Yosys、Icarus Verilog、Verilator、C++ビルド環境、
Rust の `riscv32im-unknown-none-elf` ターゲット、`riscv64-unknown-elf-objcopy` を使用する。

```sh
cd hardware/sim
make -f Makefile.psc_fpga simulate_FPGA SV_FILE=counter
make -f Makefile.psc_fpga simulate_FPGA SV_FILE=../../user_rtl/alu/alu.sv TICKS=64
```

`SV_FILE=hogehoge` はカレントディレクトリの `hogehoge.sv` や
`user_rtl/*/hogehoge.sv`（一意の場合）を検索する。パスも指定できる。
SV2Rust が対応する単一モジュールを対象とし、モジュール名は自動検出する。
必要なら `TOP=モジュール名` で指定できる。

既定は32 tick。最初の tick だけ `rst` / `reset` を1、`rst_n` / `reset_n` を0にする。
その他のデータ入力には固定シード473の疑似乱数を与える。
`simulate_FPGA` は SoC の `PLE_SDRAM` に合わせて命令行数を選ぶ。SDRAM 版は 1,024 行、ローカルRAM版の既定は 512 行。`sv2rust.py` を直接使って SDRAM 版向けに生成する場合は、`--mode PLE --ple-lanes 8 --ple-code-depth 1024` のように実機構成の PE 数と命令行数を指定する。 [SDRAM 版のメモリ配置](../docs/evaluation.md#ple-sdram)

`simulate_FPGA` のテスト ROM は既定で4096ワード（16 KiB）。生成したファームウェアがこれを超えた場合は、ROM をそのイメージに必要な容量まで広げる。
チップの RTL シミュレーションで生成した Rust を実行し、各 tick の立ち上がり後
（組み合わせ回路では入力反映後）の全出力を Icarus の元 RTL と比較する。
シミュレーションでは `PLE_GPIO` を 32 ビット幅で接続する。
既定の機能照合では、`PLE_CLK` の立ち上がりを 20,000 ns 以上離し、
各 tick の全出力を受け取ってから次の立ち上がりを与える。
`PLE_CLK_PERIOD_NS=20000` のように周期を指定すると、固定周期で出力の締切も検証する。
既定の `ENABLE_PLE=1` では、[SoC の `PLE_PE_COUNT`](../hardware/rtl/soc/soc_top/PSC_ONE_SOC.v#L56)
に合わせて全 PE を使う PLE 変換を試みる。チップシミュレーションの既定は 8 PE、PLE 専用キャッシュは合計 64 KiB。`ENABLE_PLE=0` を指定すると CPU_V1 単独で実行する。選択結果は `SV2Rust backend` に表示する。
`SV_BACKEND=auto` は、対象構成で測定済みの RV32IM と実行 PE 幅の中から、平均 CPU クロック/tick が最小の方式を変換時に選ぶ。8 PE 搭載時は CPU 単体と 1・2・4・8 PE 幅が候補。回路とハードウェア設定に一致する測定値がない場合や、CPU 単体より速く実行できる PLE 候補がない場合は RV32IM を生成する。

```sh
make -C hardware/sim -f Makefile.psc_fpga simulate_FPGA SV_BACKEND=auto SV_FILE=counter
make -C hardware/sim -f Makefile.psc_fpga simulate_FPGA SV_BACKEND=auto SV_FILE=neural_network_large TICKS=64
python3 -B SV2Rust/sv2rust.py user_rtl/sha256/sha256.sv --top sha256 \
    --mode AUTO --ple-lanes 8 --ple-cache-kib 64 -o sha256.rs
```

`--ple-lanes` は搭載 PE 数を表す。実行 PE 幅は自動で選ぶほか、SDRAM 版向けの `--mode PLE --ple-active-lanes` で指定できる。指定の幅が搭載数より少ない場合は、幅設定に対応する SDRAM 版 RTL を使う。独自の計測プロファイルは `SV_PROFILE` または `--profile` で指定する。 [全回路の測定表とプロファイル作成手順](../docs/sv2rust-auto-performance.md)

不一致や X/Z はエラーになる。`tmp/psc_fpga/designs/<モジュール名>/` に
生成コード `circuit.rs`、入力 `vectors.rs`、実行イメージ `fw.mem` を出力する。
`circuit.rs` を `hardware/sim/sv-model/<モジュール名>.rs` にコピーする。
`fw.mem` を `hardware/sim/sv-bin/<モジュール名>.mem` にコピーし、シミュレータは
コピー先のイメージをブート ROM にロードする。`trace.log` と `reference.log` は
`tmp/psc_fpga/designs/<モジュール名>/` に保存する。同名回路の再実行で各出力を上書きする。

### スパイキングニューラルネットの PLE 実行

8 バンクの SDRAM 版 PLE 8 PE では、ベアメタルの `Stream` API で、SV2Rust が生成した通常の VLIW タイルを連続実行できる。SNN では 32 ニューロン分のタイルを 3,125 個まとめて起動し、PLE 側の SDRAM で現状態と次状態を分けて保持する。10 万ニューロンの RTL シミュレーションでは、更新のみが平均 **8,761,438 CPU クロック／ステップ**、全状態を CPU で回収・集計する場合が **11,211,148 クロック／ステップ**だった。 [Rust API](ple/runtime/stream.rs) · [測定条件と再実行手順](../docs/snn-streaming-performance.md)

今回の再測定で従来の SNN ホストは `start_eval()` と `read_eval_outputs()` の間で前のタイルを保存・集計し、平均 **16,350,600 CPU クロック／ステップ**だった。汎用の `get_outputs()` は評価結果を回収してから戻る。過去の試験では、既存 21 回路の CPU 単体・PLE 指定を 2 PE・8 PE 構成で再評価した全 84 条件で、変更前後のファームウェアと各 tick のクロック数が一致した。 [従来のタイル処理](../docs/spiking-neural-network-performance.md) · [21 回路の比較 CSV](../docs/snn-streaming-sv-regression.csv)

## PSC-OS（Rust）のSDカードから実行する

CPU_V1 用の [Rust版PSC-OSのビルド環境](../software/os_rust/README.md) を用意し、
`hardware/sim` で次を実行する。

```sh
make -f Makefile.psc_fpga sd_FPGA SV_FILE=counter APP_NAME=hogehoge
```

`SV_FILE=hogehoge` のモジュール名が `hogehoge` なら `APP_NAME` は省略できる。
アプリ名は英数字、`_`、`-` の1〜8文字。長いモジュール名には短い `APP_NAME` を指定する。
出力先はリポジトリ直下の `tmp/psc_fpga/sd/HOGEHOGE/`。
MBRパーティション付きのFAT32 SDカードのルートへ、同じビルドの
`KERNEL.MEM`、`USER.MEM`、`HOGEHOGE.ELF` をコピーする。
同じ内容の `sdcard.img` とシミュレータ用 `sdcard.hex` も生成する。
ビルド時にはイメージの読み戻しと、Rust版OSのFAT32リーダー・ELF検証処理を実行する。

起動後のシェルで次を入力する。

```text
PSC_OS> fabric_run hogehoge
```

大文字小文字を区別せず、末尾の `.ELF` は省略可能。
アプリはホストで変換・コンパイルした RV32IM のユーザー ELF で、
`simulate_FPGA` と同じ入力列を使い、各tickの出力をUARTに表示してシェルへ戻る。
入力はビルド時に固定される。実機GPIOの読み書きは行わない。
既定は 32 tick。PSC-OS Rust の RV32 版では ELF ファイルは 48 KiB まで、ロード領域は 16 ページ、ELF のスタックは 16 KiB。

CPU_V1 の `elf_FPGA` と `sd_FPGA` は既定の `SV_BACKEND=auto` で CPU 単体または PLE を選ぶ。既定の対象は Tang Nano 20K の 1 PE で、`SV_PLE_TARGET=sim` は 8 PE のチップシミュレーション向け。AUTO は対象に一致する CPU_V1 RTL ベンチマークのプロファイルを使い、未計測の回路では CPU 単体を選ぶ。`ENABLE_PLE=0` または `SV_BACKEND=cpu` で CPU 単体を強制し、`SV_BACKEND=ple` で PLE を指定できる。PLE を明示した回路が対象の命令・状態容量を超えると生成時にエラーになる。

PLE 版 ELF は U モードからインストールと各 tick を PSC-OS のシステムコールで依頼する。MMIO はカーネルが管理する。PLE 版と 32 KiB を超える ELF を実行するには対応する Rust 版の `KERNEL.MEM` と `USER.MEM` が必要。

このコマンドを含むOSへ更新済みなら、アプリだけを追加・更新できる。

```sh
make -f Makefile.psc_fpga elf_FPGA SV_FILE=counter APP_NAME=hogehoge TICKS=64
make -f Makefile.psc_fpga elf_FPGA SV_FILE=counter APP_NAME=ctple TICKS=64 SV_BACKEND=ple
```

この場合は出力先の `HOGEHOGE.ELF` だけをSDカードにコピーする。
`elf_FPGA` は既存のSDイメージを更新しない。

### 仮想回路のタイミング測定（CPU_V1）

測定には、ユーザーモードから読み出せる `cycle` / `cycleh` を備えた
CPU_V1、対応する Rust カーネルとシェル、新しく生成した ELF が必要。
従来の ELF もオプションなしで実行できるが、レポートは出ない。
シェルは ELF ヘッダーの EI_PAD にある `PSCTIM1` を確認してからオプションを渡す。
`SYS_ELF_RUN` の a2 と a4 が ELF の開始時に a0（フラグ）と a1（Hz）になる。

ELF 生成時の周波数は Tang 20K トップの `CLK_FREQ`（MHz）を既定にする。
PLL の実出力やシミュレーション設定が異なる場合は、ビルド時に
`CPU_CLOCK_HZ` を実際の値に合わせる。自動計測は行わない。
例えば 10 ns 周期の RTL モデルでは次のように指定する。

```sh
make -C hardware/sim -f Makefile.psc_fpga sd_FPGA SV_FILE=counter CPU_CLOCK_HZ=100000000
```

| PSC-OS コマンド | 動作 |
|---|---|
| `fabric_run counter` | 従来の各出力を表示し、最後に集計 |
| `fabric_run counter --bench` | 入力列を循環して 10,000 tick を測定し、終了 |
| `fabric_run counter --freq 100000` | 100 kHz を目標に入力列を一巡。指定範囲は 1 Hz から CPU クロックまでの整数 |
| `fabric_run counter --auto` | 10,000 tick 測定後、回路と入力位置を初期化して Safe Fmax の整数 Hz 切り捨て値で一巡 |
| `fabric_run counter --monitor` | 自動測定後に連続実行。`--freq 100000` などを併用すると事前測定を省略 |

連続監視は q または Ctrl-C で停止し、結果をまとめて表示する。
受信確認は 256 tick ごと（256 Hz 未満では毎 tick）。周期指定時は各 tick の UART 出力を抑制する。
入力列を繰り返すときは列に含まれるリセット信号も繰り返す。

測定区間は入力ベクトル取得から状態更新と出力値の取り出しまで。
PLE 版 ELF では tick ごとのシステムコール、PLE の実行完了待ち、入出力の受け渡しがこの区間に含まれる。
ELF のロードと PLE 命令の初期転送は測定区間外。入力は ELF に埋め込んだ固定列から取得する。
割り込みとカウンタ読み出しコストを含む。起動時に 16 組の連続読み出しの最小差を表示する。
統計処理、周期待ち、UART 表示は E2E の外に置く。
周期の端数は累積して待ち時間を補正し、遅れた場合は完了時点から再同期する。
違反は開始遅延と実行時間の和が整数クロック予算を超えた場合に記録し、最大超過の tick を 1 始まりで示す。
判定は E2E 最大値から算出するため、判定が PASS でも開始遅延による違反は起こり得る。

Safe Fmax は観測した最遅 tick の周波数から 20% を差し引いた値（`bench/timing.rs` の `MARGIN`）。
未観測の最悪時間や配置配線後の物理 Fmax を保証しない。ホストでの計算・引数テストはリポジトリ直下から実行する。 [PSC-OS 上での CPU・PLE の比較](../docs/neural-network-performance.md#pscos-elf)

```sh
mkdir -p tmp
rustc --edition 2021 --test SV2Rust/bench/timing_test.rs -o tmp/timing_test
tmp/timing_test --nocapture
```

CPU_V1 の CSR 桁上がりテストでは、命令コミット停止中のカウントと既存モニターの読み出しも確認する。

```sh
iverilog -g2012 -s cycle_tb -o tmp/cycle_tb hardware/rtl/soc/cpu_v1/src/Csr.sv SV2Rust/bench/cycle_tb.sv
vvp tmp/cycle_tb
```
