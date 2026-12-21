# PLE 8 PEのRTLシミュレーション性能

[Tang Mega 138K の再評価](tang138k-sv-performance.md)では、一般 SV、全結合ネット、SNN、Ising を DDR3 版で測定した。以下は過去の測定記録。現行の CPU_V1・SDRAM 版は [2026 年 12 月 21 日の再測定](ple-regression-20261221/README.md) を参照。

CPU_V1とSDRAM PLEの8 PE構成をVerilator 5.050で測定した。イジングの256×256は自律DMAで **15,918,762クロック／スイープ**。同じ測定のCPU管理型PLE比 **4.12倍**、CPU_V1単体比 **5.14倍**だった。10万ニューロンのSNNでは、既存ラインストリーミングが **2,732,657クロック／ステップ**、汎用自律DMAが **4,151,261クロック／ステップ**だった。

README掲載のコマンドと回路別評価を再実行した結果には、全結合ニューラルネットの構成別の測定を含む。 [README掲載SystemVerilogの再実行](readme-sv-regression.md)

イジング・組み合わせ回路・ニューラルネット・モーター制御のシミュレーションは、Iキャッシュ8 KiB、Dキャッシュ4 KiB、PLE専用キャッシュ64 KiBのCPU_V1とAXI RAMモデルを使用した。SNNはCPU_V1のTang Nano用SoCシミュレーションでPLE 8 PEと専用キャッシュ64 KiBを使用した。各表のCPU_V1単体はCPUで計算した条件。測定値はCPUクロック数で、換算を示す箇所ではCPUを1 GHzと仮定した。

## イジングモデル

4×4タイルを用い、更新とエネルギー・スピン数の集計を含む1スイープのCPUクロック数を測定した。位相Aの全タイルを完了してから位相Bを開始した。全21条件で、各位相を含む全状態ワード、エネルギー、スピン数が独立参照モデルと一致した。状態ワードはスピンとPRNGを含む。4×4から64×64までは元のSystemVerilogもIcarusで照合した。 [測定CSV](../report/ple8_simulation/ising.csv)

| サイズ | CPU_V1単体 | CPU管理型 8 PE | 自律DMA 8 PE | CPU管理型比 |
| --- | ---: | ---: | ---: | ---: |
| 4×4 | 23,493 | 19,084 | 114,831 | 0.17倍 |
| 8×8 | 82,601 | 65,823 | 112,949 | 0.58倍 |
| 16×16 | 317,579 | 254,234 | 159,751 | 1.59倍 |
| 32×32 | 1,266,373 | 1,015,147 | 338,011 | 3.00倍 |
| 64×64 | 5,096,285 | 4,074,650 | 1,090,218 | 3.74倍 |
| 128×128 | 20,396,729 | 16,296,638 | 4,005,213 | 4.07倍 |
| 256×256 | 81,853,572 | 65,556,178 | 15,918,762 | 4.12倍 |

256×256でCPUからの起動は8,192回から2回に減った。イジングの性能目標に使った従来PLE 66,860,999クロックとCPUタイル方式81,284,767クロックに対しては、それぞれ4.20倍と5.11倍。4×4と8×8では記述子の設定時間の割合が大きく、CPU管理型が短かった。

| 256×256の指標 | CPU管理型 8 PE | 自律DMA 8 PE |
| --- | ---: | ---: |
| CPU管理クロック | 54,029,932 | 85,995 |
| CPUからのPLE起動回数 | 8,192 | 2 |
| PLE MMIO転送量 | 1,212,416 B | 1,728 B |
| SDRAM総転送量 | 4,048,224 B | 1,001,152 B |
| PLEキャッシュヒット率 | 99.9998% | 99.9153% |
| PLEキャッシュのバンク競合クロック | 2,301,950 | 3,112,820 |
| PE演算稼働率 | 1.0091% | 5.3391% |

CPU管理クロックは総クロックからPLE稼働区間を引いた値。SDRAM総転送はAXI上の有効データ、バンク競合はPLE専用キャッシュ内の競合待ちを数えた。演算稼働率は算術・論理演算スロット数を総クロックとPE数の積で割った値。

## SNN

10万ニューロンのLIFリングに同じ外部入力を3ステップ与えた平均CPUクロック数。全結果回収には全ニューロン状態の読み出しと、チェックサム・発火数の集計を含む。ラインストリーミングと自律DMAの両方で、各ステップに書き込んだ全ニューロン状態を比較した。 [ステップ別CSV](../report/ple8_simulation/snn.csv)

| 処理方式 | 更新のみ | 全結果回収・集計込み | 起動回数／ステップ（更新のみ） |
| --- | ---: | ---: | ---: |
| CPU_V1単体 | 7,738,071 | 10,773,744 | 0 |
| CPU管理型 8 PE | 5,340,048 | 5,322,548 | 3,125 |
| 既存ラインストリーミング 8 PE | 2,732,657 | 5,181,532 | 1 |
| 自律DMA 8 PE | 4,151,261 | 6,593,021 | 2 |

自律DMAの更新はCPU管理型比 **1.29倍**。既存ストリーミングは自律DMAに対して **1.52倍**だった。既存経路は256ビット単位で転送し、命令先読みも使う。汎用DMAの更新のみの測定には、次ステップのリング境界に使う1ワードの取得を含む。CPU管理型の集計込みファームウェアでは、一部の集計を次のタイルの実行と重ねている。

## ほかのSV回路の自律DMA

128×128の配列を2×4タイルで実行したCPUクロック数。出力先への書き込みとSUM集計を含む。16×16、64×64も含めた8回路・3実行方式の72条件で、Icarusと全出力および集計値を照合した。 [全サイズのCSV](../report/ple8_simulation/tiles.csv)

| 回路 | CPU_V1単体 | CPU管理型 8 PE | 自律DMA 8 PE | CPU管理型比 |
| --- | ---: | ---: | ---: | ---: |
| `alu.sv` | 8,946,948 | 7,993,962 | 1,879,060 | 4.25倍 |
| `comb.sv` | 6,519,686 | 4,726,421 | 782,530 | 6.04倍 |
| `logic_gate.sv` | 6,384,822 | 4,558,447 | 665,564 | 6.85倍 |
| `half_add.sv` | 6,521,202 | 4,998,787 | 598,613 | 8.35倍 |
| `lut4.sv` | 6,013,375 | 4,852,907 | 502,450 | 9.66倍 |
| `lut5.sv` | 5,994,484 | 4,830,549 | 500,533 | 9.65倍 |
| `mux.sv` | 6,031,398 | 5,365,893 | 835,008 | 6.43倍 |
| `tile_life.sv` | 15,418,131 | 12,650,335 | 1,121,289 | 11.28倍 |

## 通常のSV実行

下表はCPUクロック／tick。主要17回路とSHA-256は共有Dキャッシュのテストベンチで計測し、CPU_V1単体とPLE 8 PEで出力を照合した。ニューラルネットと署名回路は専用PLEキャッシュのテストベンチを使用した。 [通常17回路のCSV](../report/ple8_simulation/general.csv) · [SHA-256のCSV](../report/ple8_simulation/sha256.csv) · [ニューラルネットと署名のJSON](../report/ple8_simulation/specialized.json)

| 回路 | CPU_V1単体 | PLE 8 PE | PLE指定時の経路 |
| --- | ---: | ---: | --- |
| `alu.sv` | 118.33 | 1,444.58 | VLIW |
| `benchmark.sv` | 116.25 | 208.55 | VECTOR |
| `comb.sv` | 86.50 | 709.50 | VLIW |
| `counter.sv` | 97.25 | 438.55 | VLIW |
| `edge_detector.sv` | 98.25 | 453.55 | VLIW |
| `fsm.sv` | 98.54 | 519.55 | VLIW |
| `half_add.sv` | 79.25 | 445.50 | VLIW |
| `image_processor.sv` | 4,354.72 | 9,268.85 | VLIW |
| `logic_gate.sv` | 82.50 | 470.50 | VLIW |
| `lut4.sv` | 77.50 | 291.50 | VLIW |
| `lut5.sv` | 69.50 | 276.50 | VLIW |
| `muldiv_pipe.sv` | 449.16 | 449.16 | CPUへフォールバック |
| `mux.sv` | 77.25 | 981.50 | VLIW |
| `parallel_counter.sv` | 208.88 | 1,057.55 | VLIW |
| `random_logic.sv` | 1,938.50 | 7,903.34 | VLIW |
| `sequence_fsm.sv` | 721.88 | 4,163.11 | VLIW |
| `shift_register.sv` | 88.25 | 486.55 | VLIW |
| `neural_network.sv` | 212.74 | 474.80 | VLIW |
| `neural_network_large.sv` | 23,155.86 | 4,037.80 | VLIW |
| `stream_signature.sv` | 33,004.70 | 475.58 | VECTOR |
| `sha256.sv` | 2,500.14 | 11,836.34 | VLIW |

## モーター制御

4,096 tickで全出力を照合し、ウォームアップ256 tickを除いた平均CPUクロック／tick。 [測定JSON](../report/ple8_simulation/motor.json)

| 軸数 | CPU_V1単体 | PLE 8 PE | CPU比 |
| ---: | ---: | ---: | ---: |
| 4 | 2,811.29 | 1,552.09 | 1.81倍 |
| 8 | 6,904.37 | 2,983.42 | 2.31倍 |
| 16 | 19,411.83 | 5,818.74 | 3.34倍 |
| 32 | 37,659.12 | 11,511.72 | 3.27倍 |

## 画像処理とストリーム署名の追加評価

CPU_V1とSDRAM PLE 8 PE、I/Dキャッシュ8/4 KiB、PLE専用キャッシュ64 KiBで測定した。各構成は1,024 tickの全出力をIcarusで照合し、先頭64 tickを除く960 tickで平均を取った。入力設定・回路更新・出力取得を計測区間に含め、命令の初回ロードを区間外に置いた。 [追加測定CSV](../report/ple8_simulation/other-sv-variants.csv)

### 画像処理

`image_processor.sv` は全レーンに連続して有効画素を入力し、4つの処理モードを順に切り替えた。計測区間の各tickで全レーンの出力が有効であることも照合した。

| レーンとポート構成 | CPU_V1 クロック／tick | PLE 8 PE クロック／tick | PLE 8 PE クロック／画素 | CPU比 |
| --- | ---: | ---: | ---: | ---: |
| 1 | 900.64 | 449.68 | 449.68 | 2.00倍 |
| 2 | 2,073.92 | 671.68 | 335.84 | 3.09倍 |
| 4 | 4,660.68 | 1,068.68 | 267.17 | 4.36倍 |
| 8・元の64ビットポート | 10,072.06 | — | — | — |
| 8・32ビット分割 | 10,070.63 | 1,949.60 | 243.70 | 5.17倍 |

現行のPLEバックエンドのポート幅上限は32ビット。8レーンでは、画素入出力を各32ビットの2ポートに分けたラッパーで、元の8レーンRTLと1,024 tickすべての出力が一致した。同じラッパーで比較したCPU比は5.17倍。PLEの1画素当たりは4レーンの267.17クロックから8レーンの243.70クロックへ短縮した。

### ストリーム署名

`stream_signature.sv` は段数を変え、同じ測定手順で署名出力を照合した。

| 段数 | CPU_V1 クロック／tick | PLE 8 PE クロック／tick | CPU比 |
| ---: | ---: | ---: | ---: |
| 64 | 5,506.61 | 195.58 | 28.15倍 |
| 256 | 23,845.28 | 315.58 | 75.56倍 |
| 512 | 43,262.32 | 475.58 | 90.97倍 |
| 880 | 102,753.64 | 705.58 | 145.63倍 |
| 1024 | 127,637.73 | 792.49 | 161.06倍 |

上の段数比較ではパラメータを各構成で明示した。512段では、段数を明示した場合と通常SV実行の表で使った既定値の場合で入力列と参照出力が一致し、生成されたCPU向けRustコードのハッシュが異なることを確認した。比較表ではそれぞれの実行条件の測定値を掲載している。

[追加ベンチマーク](../SV2Rust/ple/benchmark/other_sv_variants.py)を使って再実行できる。

```sh
work=$(mktemp -d "$PWD/tmp/ple8-variants.XXXXXX")
python3 -B SV2Rust/ple/benchmark/other_sv_variants.py --work "$work/measure"
```

## 再実行

リポジトリのルートで実行する。Verilator 5.050、Yosys 0.52、Icarus Verilog、Rust 1.97.1の `riscv32im-unknown-none-elf` ターゲット、RISC-V binutilsを使用した。CPU_legacyとCPU_V2のRTL差分は0件。

```sh
work=$(mktemp -d "$PWD/tmp/sim-8pe.XXXXXX")
python3 -B SV2Rust/ple/benchmark/tile_ising.py --work "$work/ising"   --sizes 4 8 16 32 64 128 256 --modes cpu-tile ple8 dma8 --jobs 8 --timeout 900
python3 -B SV2Rust/ple/benchmark/tile_workloads.py --work "$work/tiles" --sim-dir "$work/ising/sim"   --sv alu comb logic_gate half_add lut4 lut5 mux tile_life --modes cpu ple8 dma8
python3 -B user_rtl/spiking_neural_network/evaluate_stream.py --work "$work/snn-dma" --group tile-dma
sim="$work/snn-dma/sim/obj/Vchip_tb"
python3 -B user_rtl/spiking_neural_network/evaluate_stream.py --work "$work/snn-line" --sim "$sim" --group memory
python3 -B user_rtl/spiking_neural_network/evaluate_stream.py --work "$work/snn-kernel" --sim "$sim" --group kernel-baseline
python3 -B user_rtl/spiking_neural_network/evaluate_stream.py --work "$work/snn-readback" --sim "$sim" --group baseline
PYTHONPATH="$PWD/report/ple_sv_file" python3 -B -c 'import measure; measure.CONFIGURATIONS=(8,); measure.main()'   --work "$work/general" --csv "$work/general.csv"
python3 -B SV2Rust/ple/benchmark/tune.py neural_network neural_network_large stream_signature   --target 8:64 --work "$work/network" --output "$work/network.json" --ticks 1024 --warmup 64
python3 -B SV2Rust/ple/benchmark/tune.py --motor-axes 4 --motor-axes 8 --motor-axes 16 --motor-axes 32   --target 8:64 --work "$work/motor" --output "$work/motor.json" --ticks 4096 --warmup 256
```

SHA-256は[専用ベンチマーク](../report/ple_sv_file/sha256_benchmark.py)の基準入力と比較処理を使い、通常17回路の8 PEシミュレータで実行した。既存ファイル全体の再評価は[既存SystemVerilog回路の性能再評価](sv-reevaluation.md)に掲載した。
