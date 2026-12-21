# README掲載SystemVerilogの再実行

[Tang Mega 138K の再評価](tang138k-sv-performance.md)では、一般 SV、全結合ネット、SNN、Ising を DDR3 版で測定した。以下は過去の測定記録。現行の CPU_V1・SDRAM 版は [2026 年 12 月 21 日の再測定](ple-regression-20261221/README.md) を参照。

2026-12-17の作業ツリー（基点 `ddd4f498`）で、ルートREADMEの実行例と、READMEが参照する回路別性能評価を再実行した。一般回路ではIcarusの元のSystemVerilogと、CPU_V1単体およびPLE指定時の全出力を照合した。SDRAM版の専用キャッシュを使う測定では、CPUのI/Dキャッシュは8/4 KiB、PLE専用キャッシュは64 KiB。Phase 4Bは内部メモリ版を用いた。以下の性能値はCPUクロック数。ホスト上のシミュレータ実行時間はホスト計測CSVに掲載した。

## 全結合ニューラルネットワーク

小型版 `neural_network.sv` は4,096 tick、大型版 `neural_network_large.sv` は各構成1,024 tickをCPU_V1単体と8 PEで実行した。最初の64 tickを平均から除いた。計測区間は入力設定・回路更新・出力取得を含み、初回の命令ロードは区間外。大型版では3種類の `SUM_GROUP` について、元のSystemVerilogの全出力と全内部論理状態を独立したPythonの内積モデルとも1,024 tick照合した。隠れ層の活性値96個とvalid状態も一致した。 [独立照合スクリプト](../user_rtl/neural_network/check_large.py)

| 構成 | CPU_V1 クロック/tick | PLE 8 PE クロック/tick | CPU_V1比 |
| --- | ---: | ---: | ---: |
| 小型 2 → 4 → 2 | 211.94 | 474.76 | 0.45倍 |
| 大型 2 → 16 → 64 → 16 → 2・`SUM_GROUP=1` | 25,984.94 | 6,050.80 | 4.29倍 |
| 大型・`SUM_GROUP=2` | 24,554.58 | 4,980.80 | 4.93倍 |
| 大型・`SUM_GROUP=4`（既定値） | 23,155.86 | 4,037.80 | 5.73倍 |

小型版ではCPU_V1単体が2.24倍速く、大型版の既定構成では8 PEで処理時間が82.6%減った。READMEのチップ全体の実行例でも、大型版のAUTOが8 PEを選び、GPIO経由の全64 tick出力が参照と一致した。CPU_V1単体での同じ64 tickも一致した。 [再測定JSON](../report/ple8_simulation/readme-rerun/dedicated.json) · [READMEのコマンド](../README.md#systemverilog回路をcpu_v1で実行する)

## 回路別の再実行結果

`user_rtl` 配下のSystemVerilog 35本（回路30本とテストベンチ5本）を再実行に使用した。汎用DMAではベンチマーク用の `tile_life.sv` も評価した。

| 試験 | 参照照合・結果 |
| --- | --- |
| READMEのカウンター実行 | CPU_V1＋PLE 8 PEのチップで、GPIO経由の32 tickすべてが参照と一致。READMEの1 PE向けRustソース生成も完了。 |
| SV2RustガイドのALU実行 | CPU_V1＋PLE 8 PEのチップで、GPIO経由の64 tickすべてが参照と一致。 |
| READMEのSD・ELF生成 | カウンターのFAT32イメージはカーネル・ユーザー・ELFの全ファイルで読戻し一致。カウンターとALUのRISC-V ELFを生成。 |
| 通常実行の17回路 | CPU_V1単体とPLE指定の34条件が合格。`muldiv_pipe.sv` のPLE指定はCPUにフォールバック。 [再測定CSV](../report/ple8_simulation/readme-rerun/general.csv) |
| `sha256.sv` | 7件のメッセージダイジェストと1,000 tickのハンドシェイクを照合。CPU_V1単体と8 PEの両方が合格。 [再測定CSV](../report/ple8_simulation/readme-rerun/sha256.csv) |
| `image_processor.sv`・`stream_signature.sv` | 画像1/2/4/8レーンと署名64/256/512/880/1,024段の再測定。元の8レーンの64ビットポートはCPUで評価し、32ビット分割ラッパーでも同じ出力を確認した。 [測定条件と表](ple8-simulation-performance.md#画像処理とストリーム署名の追加評価) |
| 外部GPIOの期限試験 | CPU_V1単体のカウンターは2,006 nsで全32 tick一致、2,005 nsで期限超過を検出。画像処理は46,093 nsで全8 tick一致、45,702 nsで期限超過を検出。 [試験条件](evaluation.md#gpio-試験の再実行) |
| イジング焼きなましの一括展開 | 1×1・3×5・4×4・8×8をIcarusと独立ハミルトニアンモデルで照合。4×4の既定結合、片色の更新はCPU_V1単体25,510.07、PLE 8 PE 6,071.47クロック。8×8のPLEは命令・状態容量の制約で実行候補外。 [測定の定義](ising-anneal-performance.md) |
| イジングのタイル実行 | 4×4から256×256までの7サイズ、3×5と5×7をCPU_V1単体・CPU管理型8 PE・自律DMA 8 PEで再実行。256×256は順に81,853,572、65,556,178、15,918,762クロック／スイープ。全状態、スピン、PRNG、エネルギーを照合し、128×128は元のSystemVerilogでも照合。 [再測定CSV](../report/ple8_simulation/readme-rerun/ising.csv) · [128×128のRTL照合結果](../report/ple8_simulation/readme-rerun/ising-ref128.csv) |
| 汎用タイルDMA | `alu`、`comb`、`logic_gate`、`half_add`、`lut4`、`lut5`、`mux`、`tile_life` の8回路で、3サイズ・3方式の全72条件がIcarusの全出力およびSUM集計と一致。 [再測定CSV](../report/ple8_simulation/readme-rerun/tiles.csv) |
| SNN | 10万ニューロン3ステップの更新は、既存ラインストリーミングが平均2,732,657、自律DMAが4,151,261クロック／ステップ。全回収・集計込みはCPU単体10,773,744、CPU管理型8 PE 5,322,548、ライン5,181,532、自律DMA 6,593,021クロック／ステップ。1,069ニューロンの端数タイルも合格。 [CPUと管理型PLE](../report/ple8_simulation/readme-rerun/snn-baseline.csv) · [ライン実行](../report/ple8_simulation/readme-rerun/snn-memory.csv) · [自律DMA](../report/ple8_simulation/readme-rerun/snn-tile-dma.csv) |
| Phase 4B モーター制御 | 4/8/16/32軸でCPU_V1と内部メモリ版8 PEを実行し、各4,096 tickの全出力と全論理状態が一致。32軸は18,987.60から1,606.00クロック/tickへ短縮し、11.82倍。 [比較の計測区間](evaluation.md#vliw-reproduction) |
| SDRAM版モーター制御 | 4/8/16/32軸でCPU_V1単体と8 PEの全出力が一致。32軸の8 PEは11,511.72クロック/tick。 [再測定JSON](../report/ple8_simulation/readme-rerun/dedicated.json) |
| RV32I・SDカード専用RTL | IcarusとVerilatorでチェックサムが一致。RV32Iは100万クロックで `7a6da564`。SDカードは1,326,854クロックで `e941da72`、LBA 0の128ワードを照合。 [RV32Iの手順](../report/20261213_RV32I_benchmark.md) · [SDカードの手順](../report/20261213_PSC_SDCard_benchmark.md) |
| 実用RTLのホスト試験 | UART・SPI・FIFO・CPU_V1・CPU_V1＋RAM＋UARTの各8,195時点でIcarus、Verilator、生成Rustの観測値が一致。 [ホスト計測CSV](../report/ple8_simulation/readme-rerun/practical.csv) |

一般17回路、SHA-256、汎用タイルDMAでは、再測定CSVが前回の8 PE測定とバイト単位で一致した。画像処理とストリーム署名では、構成ごとの測定値が一致した。Phase 4Bの32軸は、過去の測定値1,589から今回1,606クロック/tickへ1.07%増えた。PLE内部は590クロックで、差の17クロックはCPU側の付帯処理で発生した。

SV2Rustの17構成と未対応構文の拒否14件、PLE回帰8件、Rustタイル3件、8 PEバンクキャッシュ、VLIW命令試験、8 PE自律DMAのリダクション・範囲外検出・復帰試験が合格した。今回の変更は測定データとレポート。CPU_legacyとCPU_V2のRTL差分は0件。FPGA合成と実機測定は対象外とした。

## PSC-OS 上のELF実行

標準シェルを含むSDイメージのSoC試験は、`USER.MEM` のロード中にホスト実行時間の上限900秒に達した。CPU_V1とPLE 8 PEの同じSoCモデルで、ユーザーイメージを小型Uモードランチャーに切り替え、同じカーネルのELFローダーを使って再実行した。カウンター・ALU・大型ネットのCPU版とPLE版はすべて正常終了し、全192 tickの出力が、先にIcarusと照合したチップシミュレーションの出力と一致した。 [標準シェルのUARTログ](../report/ple8_simulation/readme-rerun/os-stock-uart.txt) · [ランチャーでのUARTログ](../report/ple8_simulation/readme-rerun/os-compact-uart.txt) · [実行結果一覧](../report/ple8_simulation/readme-rerun/test-status.csv)

| ELF | 参照と一致したtick | 平均CPUクロック/tick |
| --- | ---: | ---: |
| カウンター | 32 | 177.00 |
| ALU | 32 | 489.25 |
| 大型ニューラルネット CPU_V1単体 | 64 | 47,354.45 |
| 大型ニューラルネット PLE 8 PE | 64 | 13,661.16 |

大型版のPSC-OS上での処理速度はCPU比 **3.47倍**。入力・出力とPLEシステムコールを計測区間に含み、SDからの読込と初期化は区間外。 [測定JSON](../report/ple8_simulation/readme-rerun/os-compact-results.json)

## 再実行

リポジトリ直下から実行する。チップシミュレーションのC++コンパイルキャッシュを作業ディレクトリ内に置くと、サンドボックス内でもビルドできる。

```sh
work=$(mktemp -d "$PWD/tmp/readme-sv.XXXXXX")
export TMPDIR="$work" CCACHE_DIR="$work/chip-ccache"
make -C hardware/sim -f Makefile.psc_fpga simulate_FPGA CPU_VERSION=v1 SV_FILE=counter
make -C hardware/sim -f Makefile.psc_fpga simulate_FPGA CPU_VERSION=v1 \
  SV_FILE=neural_network_large SV_BACKEND=auto TICKS=64
make -C hardware/sim -f Makefile.psc_fpga simulate_FPGA CPU_VERSION=v1 \
  SV_FILE=neural_network_large ENABLE_PLE=0 TICKS=64
make -C hardware/sim -f Makefile.psc_fpga simulate_FPGA CPU_VERSION=v1 \
  SV_FILE=../../user_rtl/alu/alu.sv TICKS=64
python3 -B SV2Rust/sv2rust.py user_rtl/counter/counter.sv --top counter \
  --mode PLE --ple-lanes 1 --ple-code-depth 1024 -o "$work/counter-1pe.rs"
make -C hardware/sim -f Makefile.psc_fpga sd_FPGA \
  SV_FILE=counter APP_NAME=hogehoge CPU_CLOCK_HZ=60000000
make -C hardware/sim -f Makefile.psc_fpga elf_FPGA \
  SV_FILE=alu APP_NAME=ALU CPU_CLOCK_HZ=60000000 TICKS=32 ENABLE_PLE=0
python3 -B user_rtl/neural_network/check_large.py "$work/neural-golden"
python3 -B SV2Rust/ple/benchmark/tune.py neural_network --target 8:64 \
  --work "$work/neural-small" --output "$work/neural-small.json" --ticks 4096 --warmup 64
for group in 1 2 4; do
  set --
  if [ "$group" -ne 4 ]; then set -- -P "SUM_GROUP=$group"; fi
  python3 -B SV2Rust/ple/benchmark/tune.py neural_network_large --target 8:64 \
    --work "$work/neural-$group" --output "$work/neural-$group.json" --ticks 1024 --warmup 64 "$@"
done
python3 -B SV2Rust/test.py
python3 -B SV2Rust/ple/test_regression.py -v
```

一般回路、SNN、イジング、汎用DMA、SDRAM版モーターの再実行方法は8 PE性能レポートに掲載した。 [再実行コマンド](ple8-simulation-performance.md#再実行)
