# Tang Mega 138K の回路別性能

2026年12月21日、`93a75270` に 8 バンク版の変更を含む作業ツリーで再測定した。Tang 138K のチップ RTL を Verilator 5.050 で実行した。**一般 SV は有効 1 PE と 8 PE を比較できた 22 条件中 19 条件で高速化し、速度比の中央値は 1.84 倍**。残る 3 条件は同じ時間だった。実機の測定値や FPGA の最大動作周波数を示すものではない。

[一般 SV の測定 CSV](ple-regression-20261221/sv.csv) · [連続推論などの追加測定](ple-regression-20261221/extra.csv) · [SNN のステップ別 CSV](ple-regression-20261221/snn.csv) · [Ising 全展開](ple-regression-20261221/cooling.csv) · [Ising タイル](ple-regression-20261221/tiles.csv) · [前回の SV 分類](tang138k-sources.csv)

## 評価対象

一般 SV 24 ケース、追加 9 ケース、SD 系 2 ケースをそれぞれ有効 1・8 PE で実行した。全 70 条件中、63 条件で 65,668 tick、142,248 出力語が参照値と一致した。除算未対応が 2 条件、容量超過が 5 条件あり、これらに所要時間は付けていない。SNN の連続更新、Ising、キャッシュの比較は別集計。

[前回の一般 SV](tang138k-snn-profile/after-sv.csv) と [前回の SNN](tang138k-snn-profile/after-snn.csv) は並列化前の記録。キャッシュだけを変えた比較には [同じ入力列での 44 条件](tang138k-ple-cache-banks.md) を使う。実行コマンドと CPU_V1 の測定記録は [回帰試験の一覧](ple-regression-20261221/README.md) にまとめた。

## AE350バスモデルでの測定範囲

- [チップトップ](../hardware/rtl/tang138k/top/PSC_ONE_138K_Chip.v)のAE350側の分岐をVerilator 5.050で実行した。PLEは80 MHz、物理8 PE、命令1,024行、状態各面512ワード、専用キャッシュ64 KiB（8 バンク）。通常のSV実行命令を使い、タイルDMAは無効。比較時も物理構成を維持し、命令のスケジュールと有効PE数を1または8に設定した。
- AE350のEXTS AHBを50 MHzのバスモデルで駆動し、MMIOブリッジ、PLE、キャッシュ、AXI、DDR3コントローラを通した。DDR3は機能モデル。CPUの命令実行、OS、GPIOの外部待ち時間、実機のメモリ遅延は含まない。AE350のコア設定800 MHzをPLEの動作周波数に使っていない。
- 1 tickは元のSVの状態を1回更新して全出力を得る処理。組み合わせ回路では入力1組の評価。入力のMMIO書き込み開始から実行、全出力の読み出し、完了状態の確認までのシミュレーション時間を集計した。各tickを直列に処理し、命令転送と初期化は別計測とした。速度比は1 PEの平均時間を8 PEの平均時間で割った値。
- 22種類のSVに規模変更と全画素有効の2条件を加えた。計48条件中45条件で、ウォームアップを含む**47,236 tick、74,664出力語**がIcarus Verilogで実行した元のSVと一致した。8 PEだけでは23条件、24,130 tick、39,380出力語。未対応の3条件は集計から外した。

## 回路ごとの定常性能

時間はµs/tick。稼働率は測定時間のうちPLEのbusyカウンタが進んだ時間の割合で、メモリ待ちも含む。演算器の利用率とは異なる。

| SV・条件 | 方式 | 1 PE | 8 PE | 8 PEのtick/秒 | 速度比 | 8 PE稼働率 |
|---|---|---:|---:|---:|---:|---:|
| counter | VLIW | 9.454 | 7.727 | 129,421 | 1.22倍 | 79.8% |
| alu | VLIW | 65.405 | 20.987 | 47,648 | 3.12倍 | 91.8% |
| benchmark | VECTOR | 2.760 | 2.760 | 362,319 | 1.00倍 | 49.8% |
| comb | VLIW | 20.872 | 11.870 | 84,249 | 1.76倍 | 88.3% |
| edge_detector | VLIW | 11.407 | 7.843 | 127,505 | 1.45倍 | 80.0% |
| fsm | VLIW | 14.192 | 8.902 | 112,331 | 1.59倍 | 82.3% |
| half_add | VLIW | 9.568 | 6.980 | 143,266 | 1.37倍 | 80.1% |
| image_processor | VLIW | 525.948 | 88.329 | 11,321 | 5.95倍 | 95.7% |
| logic_gate | VLIW | 12.544 | 7.033 | 142,180 | 1.78倍 | 80.2% |
| lut4 | VLIW | 4.020 | 4.020 | 248,756 | 1.00倍 | 65.3% |
| lut5 | VLIW | 4.020 | 4.020 | 248,756 | 1.00倍 | 65.3% |
| muldiv_pipe | 除算未対応 | — | — | — | — | — |
| mux | VLIW | 23.773 | 18.344 | 54,513 | 1.30倍 | 92.4% |
| parallel_counter | VLIW | 50.221 | 15.327 | 65,245 | 3.28倍 | 90.9% |
| random_logic | VLIW | 455.557 | 96.915 | 10,318 | 4.70倍 | 98.2% |
| sequence_fsm | VLIW | 216.333 | 51.626 | 19,370 | 4.19倍 | 97.3% |
| shift_register | VLIW | 11.157 | 8.604 | 116,231 | 1.30倍 | 81.8% |
| neural_network | VLIW | 47.004 | 24.316 | 41,126 | 1.93倍 | 84.6% |
| stream_signature | VECTOR | 88.820 | 46.820 | 21,358 | 1.90倍 | 97.0% |
| sha256 | VLIW | 653.989 | 139.583 | 7,164 | 4.69倍 | 97.7% |
| benchmark_880 | VECTOR | 150.920 | 78.733 | 12,685 | 1.92倍 | 98.2% |
| image_processor_full | VLIW | 525.948 | 88.329 | 11,321 | 5.95倍 | 95.7% |
| motor_control_soc | VLIW | 646.325 | 113.823 | 8,786 | 5.68倍 | 94.9% |
| neural_network_large | VLIW | 容量超過 | 372.405 | 2,685 | — | 99.0% |

## 結果の読み方

- 4 軸モーター制御は 646.325 → 113.823 µs/tick（5.68 倍）。画像処理は 456 → 62 命令行となり、525.948 → 88.329 µs/tick（5.95 倍）。全画素有効かつパイプライン充填後は約 45,285 画素/秒に相当する。
- 1 段の benchmark、lut4、lut5 は 1 PE と 8 PE で同じ処理時間だった。880 段の benchmark は 1.92 倍。counter の 8 PE は初期化 77.14 µs、初回 17.30 µs、定常平均 7.727 µs だった。
- 1 PE の大型ネットは容量超過。muldiv_pipe は両構成とも除算命令が使えない。これら 3 条件は速度比の集計から除外した。一般 SV の CSV にはウォームアップ前の初回、定常時の最短・平均・最長、命令取得クロック、AXI 転送数も収録した。

## 入力と検証方法

標準はシード473で1,024 tickを生成し、先頭64 tickを計時集計から外した。counterはenを常に1とした。image_processorの全画素有効条件はenと全レーンのin_validを常に1とした。sequence_fsmは既存の正常・エラーフレーム列1,657 tick、motor_control_socは既存の4軸用ポート変換と入力列の先頭1,024 tickを使い、最初の256 tickを除外した。sha256は既知入力に対する標準ライブラリと元のSVの結果も照合し、969 tickのうち初期89 tickを除いた10ブロック分を計時した。表の値は1 tickあたりで、メッセージ全体の時間は入力長に依存する。

## 全結合ニューラルネットと追加回路

標準入力には無効 tick もある。推論性能は `in_valid=1` を続けた別試験で求めた。各 1,024 tick の全 4 出力が元の SV と一致し、計時した 960 tick はすべて `out_valid=1`。8 PE の小型 **2 → 4 → 2** は **41,126 推論/秒**、大型 **2 → 16 → 64 → 16 → 2** は **2,685 推論/秒**。入力から結果までのパイプライン遅延は各 1、3 tick。大型は既定の `SUM_GROUP=4` で 258 命令行。別の入力列で、元の大型 SV の 3 構成（1・2・4）の出力と内部状態も Python モデルに対して 1,024 tick 照合した。

[追加測定 CSV](ple-regression-20261221/extra.csv) の時間は µs/tick。全 18 条件中 16 条件で 16,384 tick、57,344 出力語が一致した。各 1,024 tick 中先頭 64 tick を除いた。

| SV・条件 | 方式 | 1 PE | 8 PE | 8 PEのtick/秒 | 速度比 | 8 PE稼働率 |
|---|---|---:|---:|---:|---:|---:|
| neural_network_full | VLIW | 47.004 | 24.316 | 41,126 | 1.93倍 | 84.6% |
| neural_network_large_full | VLIW | 容量超過 | 372.405 | 2,685 | — | 99.0% |
| snn_dma_tile | VLIW | 819.827 | 134.313 | 7,445 | 6.10倍 | 93.9% |
| tile_life | VLIW | 17.203 | 11.733 | 85,227 | 1.47倍 | 73.6% |
| wide_arithmetic | VLIW | 194.849 | 56.206 | 17,792 | 3.47倍 | 95.4% |
| uart | VLIW | 203.459 | 39.517 | 25,306 | 5.15倍 | 96.5% |
| spi | VLIW | 139.094 | 33.847 | 29,545 | 4.11倍 | 95.9% |
| fifo | VLIW | 261.551 | 47.479 | 21,062 | 5.51倍 | 94.6% |
| cpu | VLIW | 容量超過 | 1167.612 | 856 | — | 99.6% |

`snn_dma_tile` は 32 ニューロンの組み合わせ回路を通常の MMIO で評価し、8 出力語を照合した。自律 DMA は無効。`tile_life` と `wide_arithmetic` は SV2Rust の評価回路。uart・spi・fifo・cpu は [practical](../SV2Rust/practical/) の観測ポート付き回路と既存入力列を使用した。spi は分周設定 4・2 の試験で、SD カードの初期化やセクタ読み出しを含まない。cpu は CPU_V1 を含む回路の 1 tick を PLE で模擬した時間であり、下記の CPU_V1 が Rust を実行する応答時間とは測定対象が異なる。

## スパイキングニューラルネットワーク

32 ニューロンの LIF タイルを 8 PE で実行し、全ニューロンの更新を 1 ステップとした。ゼロ初期状態から入力（強度、マスク）を (180, 0x81)、(90, 0x55)、(110, 0x12) とし、8 タイル並列が使える設定 `0x5d` で初回を含む 3 ステップを平均した。命令ロードと初期状態転送、検証用の最終読み戻しは除外した。

| ニューロン数 | 平均 ms/ステップ | 更新 Hz |
|---:|---:|---:|
| 1,024 | 0.732 | 1,366.78 |
| 8,192 | 2.241 | 446.22 |
| 32,768 | 7.357 | 135.93 |
| 65,536 | 14.170 | 70.57 |
| 100,000 | 21.730 | 46.02 |

10 万ニューロンの初期化は 5.302 ms。毎回全状態を回収する別試験は、各ステップの `update_us` と `readback_us` の合計を平均して **24.357 ms/ステップ**。発火 5% が集中する場合の更新は、8 タイル並列で 21.604 ms、ゼロタイル省略を有効にすると 24.203 ms。省略判定で 8 タイル並列が無効になり、分散時の省略設定では 209.009 ms かかった。合計 21 条件、35 ステップ、延べ 2,622,560 状態を照合した。

## Ising 焼きなまし

[元の行列回路](../user_rtl/ising_anneal_matrix/ising_anneal_matrix.sv)を全展開し、[既存の冷却試験](../SV2Rust/ple/benchmark/ising.py)と同じ入力を使った。Icarus の全 8 出力を独立した Python モデルと照合し、PLE の全 8 出力を Icarus と比較した。既定の混合結合に続き、PRNG 状態を引き継いで結合・外場を設定し直した。4×4 と 8×8 の再設定は強磁性、1×1 と 3×5 は外場と結合符号を変えた試験。

[冷却試験 CSV](ple-regression-20261221/cooling.csv) の平均は片色を更新する有効 tick のみで、2 tick が 1 スイープ。完了時間は開始から最終更新までで、途中の一時停止を含む。命令転送、リセット、結合の書き込み、完了後のスピン読み出しは除く。

| 行列 | 有効 PE | 結合 | スイープ数 | 平均 µs/半スイープ | 完了 ms | 初期 / 最良 / 最終エネルギー |
|---|---:|---|---:|---:|---:|---:|
| 4×4 | 8 | 既定 | 512 | 548.612 | 567.267 | -2 / -20 / -20 |
| 4×4 | 8 | 強磁性 | 512 | 548.608 | 567.263 | -2 / -24 / -24 |
| 3×5 | 8 | 既定 | 32 | 527.974 | 35.375 | -4 / -16 / -16 |
| 3×5 | 8 | 再設定 | 32 | 528.018 | 35.375 | 0 / -20 / -20 |
| 1×1 | 8 | 既定 | 8 | 73.679 | 1.400 | 0 / 0 / 0 |
| 1×1 | 8 | 再設定 | 8 | 73.672 | 1.400 | -1 / -1 / -1 |
| 1×1 | 1 | 既定 | 8 | 275.646 | 5.237 | 0 / 0 / 0 |
| 1×1 | 1 | 再設定 | 8 | 275.664 | 5.238 | -1 / -1 / -1 |

4×4 の 8 PE は 376 命令行、初期化 2.883 ms。全 2,122 tick が一致し、混合結合の有効区間は **911.39 スイープ/秒**、512 スイープ完了時に基底エネルギー **−20** を得た。強磁性は **−24**。1 PE の 3×5・4×4 と、両 PE 設定の 8×8 は容量を超えた。8×8 の混合結合で得た −84 は参照計算のみの値で、基底値 −88 より 4 高い。

### Ising のタイル実行

[タイル回路](../user_rtl/ising_anneal_matrix/tile_site.sv)を 8 個並べ、4×4 タイルの片色 8 サイトを一度に更新した。通常の tick と出力評価を使う今回の命令列は 97 行。SDRAM 版で使う出力評価専用の 96 行とは起動手順が異なる。混合結合の最初の 1 スイープを測定し、位相 A の全タイルの後に位相 B を実行した。**下表は事前に用意した入力を MMIO で渡し、PLE を起動して全出力を回収する時間の合計**。初回を含む。命令転送、ホストによる近傍の収集、次の入力生成、エネルギーとスピン数の集計は含まない。SDRAM 版の自律 DMA や全展開の完了時間と直接比較できない。

| 行列 | 起動回数 | 照合サイト数 | MMIO と PLE の合計 ms |
|---|---:|---:|---:|
| 4×4 | 2 | 16 | 0.286 |
| 8×8 | 8 | 64 | 1.106 |
| 16×16 | 32 | 256 | 4.389 |
| 32×32 | 128 | 1,024 | 17.520 |
| 64×64 | 512 | 4,096 | 70.044 |
| 128×128 | 2,048 | 16,384 | 280.139 |
| 256×256 | 8,192 | 65,536 | 1,120.520 |

全サイズで各サイトの更新後のスピン・PRNG・結合・外場を Python モデルと照合した。64×64 までは元の行列 SV と Python の全状態も照合した。128×128 と 256×256 は今回 Python 参照のみ。[位相別の CSV](ple-regression-20261221/tiles.csv)

## SD カードと SPI

[SD 系の測定 CSV](ple-regression-20261221/sd.csv)。SV2Rust の直接入力ではプリプロセッサ指令を受け付けないため、既存の [practical の変換処理](../SV2Rust/practical/design.py)と sv2v を使用した。元の `user_rtl/PSC_SDCard/` のソースを変更せず、Icarus の出力と照合した。

| 回路 | 1 PE µs/tick | 8 PE µs/tick | 結果 |
|---|---:|---:|---|
| PSC_SDCard_SPI | 105.671 | 27.176 | 各 1,024 tick、5 出力一致 |
| PSC_SDCard | 容量超過 | 容量超過 | コントローラ全体は実行不可 |

SPI は既定の高速側分周値 12 を選び、200 tick 間隔で 5 バイトを送受信した。先頭 64 tick を除いた平均で、1 tick は仮想回路の 1 クロック。表の値に SD カードの初期化や読み出しは含まない。

## PLE の対象外になった回路

以下の CPU_V1 および単体試験は過去の記録。今回の PLE 性能には含めない。

- `muldiv_pipe` は Tang 138K 用 cocotb の CPU_V1 で Rust を実行した。CPU は評価用に 1 GHz、周辺は 80 MHz。64 tick が元の SV と一致した。外部トリガから GPIO 書き込み完了まで、初回込みで平均 **0.3982 µs**、最短 0.2375 µs、最長 2.4625 µs。トリガの最小間隔は 20 µs。[全 tick の記録](tang138k-muldiv-latency.csv)
- `user_rtl/RV32I/RV32I.sv` は `initial` で変換を拒否された。`PSC_SDCard.sv` は前述の容量超過。各 `benchmark_tb.sv` を Icarus と Verilator で実行し、[RV32I](../report/20261213_RV32I_benchmark.md) は 100 万クロックで `7a6da564`、[SD カードと SPI](../report/20261213_PSC_SDCard_benchmark.md) は 1,326,854 クロックで `e941da72` と両者が一致した。単体試験の結果であり、RV32I と SD カード制御回路全体の Tang 138K での実行時間は未測定。

## 再実行

リポジトリ直下で実行する。Python、Yosys、Icarus Verilog、Verilator、sv2v、Rust、RISC-V GNU ツールチェーンを使う。Gowin の合成やボードへの書き込みは不要。

```bash
mkdir -p tmp
work=$(mktemp -d "$PWD/tmp/tang138k-sv.XXXXXXXX")
export TMPDIR="$work" CCACHE_DIR="$work/ccache"
bench=SV2Rust/ple/benchmark
python3 -B "$bench/tang138k.py" --work "$work/sv" --csv "$work/sv.csv" --jobs 8
exe=$(sed -n 's/^BENCH_EXE=//p' "$work/sv/build.log")
python3 -B "$bench/tang138k.py" --work "$work/extra" --csv "$work/extra.csv" --jobs 8 --exe "$exe" --extra
python3 -B "$bench/tang138k.py" --work "$work/sd" --csv "$work/sd.csv" --exe "$exe" --cases PSC_SDCard_SPI PSC_SDCard
python3 -B user_rtl/neural_network/check_large.py "$work/large"
python3 -B user_rtl/spiking_neural_network/evaluate_tang138k.py --work "$work/snn" --exe "$exe" --jobs 8
python3 -B "$bench/tang138k_ising.py" --work "$work/ising" --exe "$exe" --jobs 6
cmp "$work/sv.csv" docs/ple-regression-20261221/sv.csv
cmp "$work/snn/results.csv" docs/ple-regression-20261221/snn.csv
cmp "$work/extra.csv" docs/ple-regression-20261221/extra.csv
cmp "$work/sd.csv" docs/ple-regression-20261221/sd.csv
cmp "$work/ising/cooling.csv" docs/ple-regression-20261221/cooling.csv
cmp "$work/ising/tiles.csv" docs/ple-regression-20261221/tiles.csv
```

[一般 SV](../SV2Rust/ple/benchmark/tang138k.py) は `--cases counter alu` のように対象を限定できる。[Ising](../SV2Rust/ple/benchmark/tang138k_ising.py) と [SNN](../user_rtl/spiking_neural_network/evaluate_tang138k.py) も同じチップモデルで実行する。除算回路には [CPU_V1 の再実行手順](tang138k-sv-snn-performance.md#照合と再実行) の末尾を使う。後続の CPU_V1 試験は以前の別条件での測定記録。

## 参考記録　CPU_V1 800 MHz と内蔵 PLE の応答時間

TANG138K用のcocotbでCPU_V1にSV2Rustのファームウェアを実行させた。実行中のクロック入力でCPU_V1が**800 MHz（1,250 ps）**、内蔵PLEとclk_x1が**80 MHz（12,500 ps）**であることを確認した。CPU_V1の命令・データキャッシュはCPU側、PLE・AXI・DDR3機能モデル・周辺回路は80 MHz側で動作する。この構成ではPLEがCPUのDキャッシュを共有する。AE350側の64 KiB専用キャッシュとは構成が異なる。

| 回路 | 一致したtick数 | 平均応答時間 | 最短 | 最長 |
|---|---:|---:|---:|---:|
| counter.sv | 32 | 11.230 µs | 11.050 µs | 12.113 µs |
| alu.sv | 16 | 37.969 µs | 36.656 µs | 48.013 µs |

[各tickの波形計測値](tang138k-cocotb-latency.csv)。FST波形のトップ入力PLE_CLKの立ち上がりから、対応する出力のu_chip.u_soc.mmio_wready_ple_gpioの立ち上がりまでを測定した。初回を含む。PLE_CLKは1 tick分の外部トリガであり、内部の80 MHzクロックとは異なる。トリガ間隔の下限は20 µsで、前の結果が遅いときは完了を待つ。この表はファームウェアによる入力処理・結果出力を含む応答時間で、連続処理時の最大更新周波数を示すものではない。

### クロックと回帰試験の再実行

`clock_RISCV` はCOCOTB_SIMのときだけチップの外部入力になる。合成時は内部PLLのae350_coreをSoCのclock_RISCVに接続する。通常のCPUテストではadd_test1、dma_test1、pio_test1、fencei_test1が合格した。SVの出力は全tickでIcarusの結果と一致した。

```bash
cd hardware/sim
make -f Makefile.tang138k.psc_fpga simulate_FPGA CPU_VERSION=v1 SV_FILE=counter TICKS=32
make -f Makefile.tang138k.psc_fpga simulate_FPGA CPU_VERSION=v1 SV_FILE=alu TICKS=16
make -f makefiles/Makefile.tang138k.cpu simulate_PSC_ONE_TESTS CPU_VERSION=v1 SIM_FAST=1 RUN_CYCLES=200000 \
  'PSCONE_TESTS=add_test1:RV32_chip_test:./mem/add_test1.mem:0xff00ff0b dma_test1:RV32_chip_test:./mem/dma_test1.mem:0x00000000 pio_test1:RV32_chip_test:./mem/pio_test1.mem:0x00000022 fencei_test1:RV32_chip_test:./mem/fencei_test1.mem:0xabcd5678'
```

各SV実行で `wave/PSC_ONE_138K_Chip_test.fst` が更新される。波形を比較する場合は次の実行前に保存する。

## 以前の評価・クロック分離に使用した変更ファイル

- [SV2Rust/ple/benchmark/tang138k.py](../SV2Rust/ple/benchmark/tang138k.py)
- [hardware/rtl/soc/cpu_v1/src/PSC_ONE_RV32_core.v](../hardware/rtl/soc/cpu_v1/src/PSC_ONE_RV32_core.v)
- [hardware/rtl/soc/soc_tang138k_top/PSC_ONE_138K_SOC.v](../hardware/rtl/soc/soc_tang138k_top/PSC_ONE_138K_SOC.v)
- [hardware/rtl/tang138k/top/PSC_ONE_138K_Chip.v](../hardware/rtl/tang138k/top/PSC_ONE_138K_Chip.v)
- [hardware/rtl/tang138k/top/PSC_ONE_138K_Chip_sim.v](../hardware/rtl/tang138k/top/PSC_ONE_138K_Chip_sim.v)
- [hardware/sim/Makefile.tang138k.psc_fpga](../hardware/sim/Makefile.tang138k.psc_fpga)
- [hardware/sim/cocotb_tb/cpu/RV32_chip_test.py](../hardware/sim/cocotb_tb/cpu/RV32_chip_test.py)
- [hardware/sim/cocotb_tb/cpu/sv2rust_chip.py](../hardware/sim/cocotb_tb/cpu/sv2rust_chip.py)
- [hardware/sim/cocotb_tb/cpu/tang138k_clocks.py](../hardware/sim/cocotb_tb/cpu/tang138k_clocks.py)
- [hardware/sim/makefiles/Makefile.tang138k.cpu](../hardware/sim/makefiles/Makefile.tang138k.cpu)
- [hardware/sim/testbench/ae350_bus_tb.sv](../hardware/sim/testbench/ae350_bus_tb.sv)
- [hardware/sim/testbench/ae350_sv_bench.svh](../hardware/sim/testbench/ae350_sv_bench.svh)
- [hardware/sim/testbench/tang138k_cdc.sv](../hardware/sim/testbench/tang138k_cdc.sv)
