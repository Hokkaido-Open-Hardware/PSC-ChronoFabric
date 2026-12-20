# 既存SystemVerilog回路の性能再評価

[Tang Mega 138K の再評価](tang138k-sv-performance.md)では、一般 SV、全結合ネット、SNN、Ising を DDR3 版で測定した。以下は別構成での過去の測定記録。

当時の `user_rtl/` の34件を確認し、29件の回路ファイルを再評価した。残る5件は照合や計測に使うテストベンチ。CPU_V1とPLEの値はRTLシミュレーションのクロック数。専用RTLの2回路ではIcarusとVerilatorによるシミュレーションのホスト実行時間を測った。

8 PEに絞った再測定結果は[PLE 8 PEのRTLシミュレーション性能](ple8-simulation-performance.md)を参照。

## SNN

10万ニューロンのLIFリングを同じ外部入力で3ステップ実行した平均CPUクロック数。PLEは8 PE。全結果回収では膜電位・発火状態の読み戻し、チェックサムと発火数の集計を含む。初期化とVLIW命令ロードは計測区間外。

| 実行方式 | 更新のみ | 全結果回収・集計込み | 起動回数／ステップ（更新のみ） |
| --- | ---: | ---: | ---: |
| CPU_V1 | 7,738,071 | 10,773,744 | 0 |
| CPU管理型PLE | 5,340,048 | 5,322,548 | 3,125 |
| 既存のラインストリーミング | 2,732,657 | 5,181,532 | 1 |
| 汎用自律タイルDMA | 4,151,261 | 6,593,021 | 2 |

汎用DMAは既存のLIF演算SVを呼び出し、4ニューロンを詰めた32ビットワードを8個ずつ処理する。外周の折り返しに必要な発火ビットは、更新だけを測る場合に1ワードのDMA実行で取得する。全結果回収では、最後のワードを読み戻す際に取得する。各ステップで全ニューロンを照合し、1,069ニューロンの端数タイルでも一致した。ラインストリーミングは256ビットの一括転送と命令先読みを使い、この負荷で最短だった。 [元のSNN RTL](../user_rtl/spiking_neural_network/spiking_neural_network.sv) · [SNN測定CSV](../report/sv_reevaluation/snn.csv) · [既存のLIF演算RTL](../user_rtl/spiking_neural_network/spiking_neural_network_ple.sv) · [汎用DMAベンチマーク](../user_rtl/spiking_neural_network/evaluate_stream.py)

## 組み合わせ回路の自律DMA

2×4タイルで全要素を更新し、出力先への保存と32ビットSUMを計測に含めた。16×16、64×64、128×128の全サイズで、CPU単体、CPU管理型と自律型の各1・2・4・8 PEを実行した。7回路の189条件で全出力と集計値がIcarusと一致した。以下は128×128におけるCPUクロック数。 [全サイズ・PE数の測定CSV](../report/sv_reevaluation/tile-dma.csv)

| 回路 | CPU_V1 | CPU管理型8 PE | 自律DMA 1 PE | 自律DMA 2 PE | 自律DMA 4 PE | 自律DMA 8 PE | 8 PE管理型比 |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| `alu.sv` | 8,946,948 | 7,993,962 | 23,419,734 | 4,691,033 | 3,077,546 | 1,879,060 | 4.25倍 |
| `comb.sv` | 6,519,686 | 4,726,421 | 7,265,420 | 1,550,127 | 1,078,227 | 782,530 | 6.04倍 |
| `logic_gate.sv` | 6,384,822 | 4,558,447 | 4,558,739 | 1,128,654 | 872,470 | 665,564 | 6.85倍 |
| `half_add.sv` | 6,521,202 | 4,998,787 | 3,599,195 | 944,947 | 739,989 | 598,613 | 8.35倍 |
| `lut4.sv` | 6,013,375 | 4,852,907 | 1,803,053 | 619,303 | 546,484 | 502,450 | 9.66倍 |
| `lut5.sv` | 5,994,484 | 4,830,549 | 1,801,137 | 621,985 | 544,567 | 500,533 | 9.65倍 |
| `mux.sv` | 6,031,398 | 5,365,893 | 8,980,246 | 1,876,991 | 1,245,187 | 835,008 | 6.43倍 |

## 通常のSV実行経路

平均CPUクロック／tick。CPU_V1とPLEに同じ入力を与え、出力を照合した。17回路は通常1,024 tickから先頭64 tickを除いて集計し、`sequence_fsm.sv` は既定の1,657 tickの入力列を使った。ニューラルネットと署名回路は専用キャッシュ構成、SHA-256は共有データキャッシュ構成で測定した。SHA-256の1ブロックは88 tick。 [17回路の全68条件](../report/sv_reevaluation/general.csv) · [ニューラルネットと署名](../report/sv_reevaluation/network-and-signature.csv) · [SHA-256](../report/sv_reevaluation/sha256.csv)

| 回路 | CPU_V1 | PLE 2 PE | PLE 8 PE | 8 PEの実行経路 |
| --- | ---: | ---: | ---: | --- |
| `alu.sv` | 118.33 | 1,492.58 | 1,444.58 | VLIW |
| `benchmark.sv` | 116.25 | 212.55 | 208.55 | VECTOR |
| `comb.sv` | 86.50 | 583.25 | 709.50 | VLIW |
| `counter.sv` | 97.25 | 353.31 | 438.55 | VLIW |
| `edge_detector.sv` | 98.25 | 368.31 | 453.55 | VLIW |
| `fsm.sv` | 98.54 | 444.55 | 519.55 | VLIW |
| `half_add.sv` | 79.25 | 350.25 | 445.50 | VLIW |
| `image_processor.sv` | 4,354.72 | 11,561.64 | 9,268.85 | VLIW |
| `logic_gate.sv` | 82.50 | 419.50 | 470.50 | VLIW |
| `lut4.sv` | 77.50 | 259.50 | 291.50 | VLIW |
| `lut5.sv` | 69.50 | 244.50 | 276.50 | VLIW |
| `muldiv_pipe.sv` | 449.16 | 449.16 | 449.16 | CPUへフォールバック |
| `mux.sv` | 77.25 | 699.50 | 981.50 | VLIW |
| `parallel_counter.sv` | 208.88 | 1,165.55 | 1,057.55 | VLIW |
| `random_logic.sv` | 1,938.50 | 9,298.83 | 7,903.34 | VLIW |
| `sequence_fsm.sv` | 721.88 | 4,662.79 | 4,163.11 | VLIW |
| `shift_register.sv` | 88.25 | 380.31 | 486.55 | VLIW |
| `neural_network.sv` | 212.74 | 508.80 | 474.80 | VLIW |
| `neural_network_large.sv` | 23,155.86 | 10,915.80 | 4,037.80 | VLIW |
| `stream_signature.sv` | 33,004.70 | 667.58 | 475.58 | VECTOR |
| `sha256.sv` | 2,500.14 | 13,837.89 | 11,836.34 | VLIW |

## モーター制御

`motor_control_soc.sv` を各軸数で4,096 tick実行し、全出力を照合した。先頭256 tickを除いた平均CPUクロック／tick。「—」のPE構成は命令・状態メモリ容量を超えた。 [モーター制御の測定値](../report/sv_reevaluation/motor.json)

| 軸数 | CPU_V1 | PLE 2 PE | PLE 4 PE | PLE 8 PE |
| ---: | ---: | ---: | ---: | ---: |
| 4 | 2,811.29 | 3,807.09 | 2,312.09 | 1,552.09 |
| 8 | 6,904.37 | 7,523.42 | 4,518.42 | 2,983.42 |
| 16 | 19,411.83 | — | 8,783.74 | 5,818.74 |
| 32 | 37,659.12 | — | — | 11,511.72 |

## イジング

`ising_anneal_matrix.sv` を参照に使い、`tile_site.sv` の更新カーネルをCPU管理型と自律型で実行した。位相A・Bの更新とエネルギー・スピン数の集計を含むCPUクロック／スイープ。7サイズ・9方式の全状態を照合した。 [全PE構成の測定CSV](../report/sv_reevaluation/ising.csv)

| 配列 | CPU_V1 | CPU管理型8 PE | 自律DMA 8 PE |
| --- | ---: | ---: | ---: |
| 4×4 | 23,493 | 19,084 | 114,831 |
| 8×8 | 82,601 | 65,823 | 112,949 |
| 16×16 | 317,579 | 254,234 | 159,751 |
| 32×32 | 1,266,373 | 1,015,147 | 338,011 |
| 64×64 | 5,096,285 | 4,074,650 | 1,090,218 |
| 128×128 | 20,396,729 | 16,296,638 | 4,005,213 |
| 256×256 | 81,853,572 | 65,556,178 | 15,918,762 |

## RV32IとSDカードの専用RTL

`RV32I.sv` は試験用命令列を100万クロック実行した。`PSC_SDCard.sv` と `PSC_SDCard_SPI.sv` は同じハーネスでカードの初期化とLBA 0の読み出しを実行した。両シミュレータでチェックサムが一致した。実行時間はビルドを除くホスト実測値で、他の測定と並行した1回の値。 [専用RTLの測定CSV](../report/sv_reevaluation/standalone.csv) · [RV32Iの手順](../report/20261213_RV32I_benchmark.md) · [SDカードの手順](../report/20261213_PSC_SDCard_benchmark.md)

| 回路 | シミュレータ | 実行クロック | ホスト実行時間 | チェックサム |
| --- | --- | ---: | ---: | --- |
| `RV32I.sv` | Icarus | 1,000,000 | 63.90秒 | `7a6da564` |
| `RV32I.sv` | Verilator | 1,000,000 | 0.37秒 | `7a6da564` |
| `PSC_SDCard.sv`・`PSC_SDCard_SPI.sv` | Icarus | 1,326,854 | 73.76秒 | `e941da72` |
| `PSC_SDCard.sv`・`PSC_SDCard_SPI.sv` | Verilator | 1,326,854 | 0.98秒 | `e941da72` |

## ファイルの網羅性

回路ファイル29件は上記の表で扱った。残り5件のテストベンチも今回の測定と照合に使用した。

| テストベンチ | 今回の用途 |
| --- | --- |
| `RV32I/benchmark_tb.sv` | PC・命令・ALU出力のチェックサム |
| `PSC_SDCard/benchmark_tb.sv` | カード初期化、セクタ読み出し、全128ワードの照合 |
| `spiking_neural_network/check.sv` | SNNの元のRTLとRustの照合 |
| `spiking_neural_network/check_seed.sv` | 1,069ニューロンの初期状態を指定した照合 |
| `spiking_neural_network/chip_tb.sv` | CPU_V1上でSNN性能を計測し、ストリーミング出力を照合 |

SV2Rustの機能・拒否試験とPLE回帰8件も通過した。CPU_legacyとCPU_V2のRTLの差分は0件。Tang Nano 20KのGowinプロジェクトには最新版RTL5本と依存・設定を反映した。プロジェクトのPLE有効、NPU無効、および自律DMAを無効にした既定のトップ設定で、反映内容と同一の作業コピーの合成が完了した。使用量は17,097 / 20,736 Logic。

## 再実行

```sh
work=$(mktemp -d "$PWD/tmp/sv-reeval.XXXXXX")
python3 -B report/ple_sv_file/measure.py --work "$work/general" --csv "$work/general.csv"
python3 -B report/ple_sv_file/sha256_benchmark.py --work "$work/sha" --csv "$work/sha.csv"
python3 -B SV2Rust/ple/benchmark/tune.py neural_network neural_network_large stream_signature   --target 1:8 --target 2:64 --target 4:64 --target 8:64   --work "$work/networks" --output "$work/networks.json" --ticks 1024 --warmup 64
python3 -B SV2Rust/ple/benchmark/tune.py --motor-axes 4 --motor-axes 8 --motor-axes 16 --motor-axes 32   --target 2:64 --target 4:64 --target 8:64   --work "$work/motor" --output "$work/motor.json" --ticks 4096 --warmup 256
python3 -B SV2Rust/ple/benchmark/tile_workloads.py --work "$work/tile"   --sv alu comb logic_gate half_add lut4 lut5 mux
python3 -B SV2Rust/ple/benchmark/tile_ising.py --work "$work/ising" --timeout 1000 --max-cycles 1000000000   --modes cpu-tile ple1 ple2 ple4 ple8 dma1 dma2 dma4 dma8
python3 -B user_rtl/spiking_neural_network/evaluate_stream.py --work "$work/snn-baseline" --group baseline
sim="$work/snn-baseline/sim/obj/Vchip_tb"
python3 -B user_rtl/spiking_neural_network/evaluate_stream.py --work "$work/snn-update" --sim "$sim" --group kernel-baseline
python3 -B user_rtl/spiking_neural_network/evaluate_stream.py --work "$work/snn-stream" --sim "$sim" --group memory
python3 -B user_rtl/spiking_neural_network/evaluate_stream.py --work "$work/snn-dma" --group tile-dma
python3 -B user_rtl/spiking_neural_network/evaluate_stream.py --work "$work/snn-dma-tail"   --sim "$work/snn-dma/sim/obj/Vchip_tb" --group tile-dma --neurons 1069
python3 -B user_rtl/spiking_neural_network/evaluate_stream.py --work "$work/snn-pilot"   --sim "$sim" --group pilot --neurons 1069 --sweeps 1
```

## 今回の追加・変更

| 対象 | ファイル |
| --- | --- |
| SNNの自律DMAベンチマーク | [DMA用SVポート接続](../user_rtl/spiking_neural_network/dma_tile.sv)、[ベアメタル実行](../user_rtl/spiking_neural_network/benchmark_stream.rs)、[測定スクリプト](../user_rtl/spiking_neural_network/evaluate_stream.py) |
| SNNのシミュレーション | [SoCシミュレーションのDMA設定](../hardware/rtl/tang20k/top/PSC_ONE_Chip_sim.v)、[ビルドと起動](../user_rtl/spiking_neural_network/evaluate.py)、[書き込みデータの全照合](../user_rtl/spiking_neural_network/chip_tb.sv) |
| 追加の組み合わせ回路 | [tile_workloads.py](../SV2Rust/ple/benchmark/tile_workloads.py) |
| 結果 | 本報告、[生の測定データ](../report/sv_reevaluation) |
