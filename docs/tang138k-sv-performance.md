# TANG138KでのSystemVerilog処理性能

2026年12月19日。TANG138KのAE350側バスから8 PEのPLEを動かすRTLシミュレーションで、**1 PEと比較できた22条件のうち19条件が高速化し、速度比の中央値は1.85倍**だった。入力と結果の転送を含め、`counter.sv` は約12.4万tick/秒、`image_processor.sv` は約7,937 tick/秒となった。

[全条件のCSV](tang138k-sv-performance.csv)には起動準備、初回、定常時の最小・平均・最大時間、PLEの稼働クロック、命令取得クロック、AXIの転送回数を収録した。

## PSC_RV32を使ったcocotbでの応答時間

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

## AE350バスモデルでの測定範囲

- [チップトップ](../hardware/rtl/tang138k/top/PSC_ONE_138K_Chip.v)のAE350側の分岐をVerilator 5.050で実行した。PLEは80 MHz、物理8 PE、命令1,024行、状態各面512ワード、専用キャッシュ64 KiB。通常のSV実行命令を使い、タイルDMAは無効。比較時も物理構成を維持し、命令のスケジュールと有効PE数を1または8に設定した。
- AE350のEXTS AHBを50 MHzのバスモデルで駆動し、MMIOブリッジ、PLE、キャッシュ、AXI、DDR3コントローラを通した。DDR3は機能モデル。CPUの命令実行、OS、GPIOの外部待ち時間、実機のメモリ遅延は含まない。AE350のコア設定800 MHzをPLEの動作周波数に使っていない。
- 1 tickは元のSVの状態を1回更新して全出力を得る処理。組み合わせ回路では入力1組の評価。入力のMMIO書き込み開始から実行、全出力の読み出し、完了状態の確認までのシミュレーション時間を集計した。各tickを直列に処理し、命令転送と初期化は別計測とした。速度比は1 PEの平均時間を8 PEの平均時間で割った値。
- 22種類のSVに規模変更と全画素有効の2条件を加えた。計48条件中45条件で、ウォームアップを含む**47,236 tick、74,664出力語**がIcarus Verilogで実行した元のSVと一致した。8 PEだけでは23条件、24,130 tick、39,380出力語。未対応の3条件は集計から外した。

## 回路ごとの定常性能

時間はµs/tick。稼働率は測定時間のうちPLEのbusyカウンタが進んだ時間の割合で、メモリ待ちも含む。演算器の利用率とは異なる。

| SV・条件 | 方式 | 1 PE | 8 PE | 8 PEのtick/秒 | 速度比 | 8 PE稼働率 |
|---|---|---:|---:|---:|---:|---:|
| counter | VLIW | 9.929 | 8.082 | 123,739 | 1.23倍 | 80.6% |
| alu | VLIW | 70.000 | 23.908 | 41,827 | 2.93倍 | 92.8% |
| benchmark | VECTOR | 2.760 | 2.760 | 362,319 | 1.00倍 | 49.8% |
| comb | VLIW | 22.206 | 12.635 | 79,142 | 1.76倍 | 89.0% |
| edge_detector | VLIW | 11.905 | 8.362 | 119,591 | 1.42倍 | 81.3% |
| fsm | VLIW | 15.057 | 9.303 | 107,489 | 1.62倍 | 83.2% |
| half_add | VLIW | 10.069 | 7.320 | 136,612 | 1.38倍 | 80.9% |
| image_processor | VLIW | 571.190 | 125.996 | 7,937 | 4.53倍 | 97.0% |
| logic_gate | VLIW | 13.222 | 7.320 | 136,612 | 1.81倍 | 80.9% |
| lut4 | VLIW | 4.100 | 4.100 | 243,902 | 1.00倍 | 65.9% |
| lut5 | VLIW | 4.100 | 4.100 | 243,902 | 1.00倍 | 65.9% |
| muldiv_pipe | 除算未対応 | — | — | — | — | — |
| mux | VLIW | 25.508 | 19.586 | 51,056 | 1.30倍 | 92.9% |
| parallel_counter | VLIW | 53.427 | 16.295 | 61,368 | 3.28倍 | 91.5% |
| random_logic | VLIW | 500.723 | 123.412 | 8,103 | 4.06倍 | 98.6% |
| sequence_fsm | VLIW | 239.351 | 65.185 | 15,341 | 3.67倍 | 97.9% |
| shift_register | VLIW | 11.687 | 9.004 | 111,062 | 1.30倍 | 82.6% |
| neural_network | VLIW | 49.922 | 25.771 | 38,803 | 1.94倍 | 85.4% |
| stream_signature | VECTOR | 88.820 | 46.820 | 21,358 | 1.90倍 | 97.0% |
| sha256 | VLIW | 713.671 | 194.050 | 5,153 | 3.68倍 | 98.3% |
| benchmark（880段） | VECTOR | 150.920 | 78.733 | 12,701 | 1.92倍 | 98.2% |
| image_processor（全画素有効） | VLIW | 571.190 | 125.996 | 7,937 | 4.53倍 | 97.0% |
| motor_control_soc | VLIW | 707.033 | 163.940 | 6,100 | 4.31倍 | 96.5% |
| neural_network_large | VLIW | 容量超過 | 666.266 | 1,501 | — | 99.4% |

## 結果の読み方

- **画像処理**では有効8 PEで命令が456行から62行に減り、平均571.19 µsから126.00 µsへ短縮した。1 tickあたりのPLE側AXI読み出しも176回から16回に減った。4画素を毎回入力した条件では、パイプライン充填後に約31,747画素/秒に相当する。
- **モーター制御**では4軸の同時更新が163.94 µs、約6,100更新/秒。これは合成したテスト用データパスでの値で、実モーターの制御周期を保証するものではない。
- **小規模回路**のbenchmark（1段）、lut4、lut5は1 PEと8 PEが同じ処理時間だった。benchmarkを880段にすると1.92倍に向上した。counterでは初期化に77.14 µs、定常時は8.08 µsを要した。短い処理を繰り返す場合は命令を再利用する効果が大きい。
- **制限**として、muldiv_pipeは除算命令に対応していない。neural_network_largeは1 PEのコンパイルで容量制限を超え、8 PEでは258命令行で実行できた。CPUへのフォールバックは測定に含めていない。専用の分割・ストリーミング手順が必要なSNN、イジング、RV32I本体、SDカードなどはこの表の対象外。

## 入力と検証方法

標準はシード473で1,024 tickを生成し、先頭64 tickを計時集計から外した。counterはenを常に1とした。image_processorの全画素有効条件はenと全レーンのin_validを常に1とした。sequence_fsmは既存の正常・エラーフレーム列1,657 tick、motor_control_socは既存の4軸用ポート変換と入力列の先頭1,024 tickを使い、最初の256 tickを除外した。sha256は既知入力に対する標準ライブラリと元のSVの結果も照合し、969 tickのうち初期89 tickを除いた10ブロック分を計時した。表の値は1 tickあたりで、メッセージ全体の時間は入力長に依存する。

## 再実行

リポジトリ直下で実行する。作業用ディレクトリには入力、期待値、各tickのログ、集計CSVを保存する。

```bash
mkdir -p tmp
work=$(mktemp -d "$PWD/tmp/tang138k-sv.XXXXXX")
python3 -B SV2Rust/ple/benchmark/tang138k.py --work "$work" --csv "$work/results.csv" --jobs 8
```

[測定スクリプト](../SV2Rust/ple/benchmark/tang138k.py)に `--cases counter alu` を追加すると対象を絞れる。[バスモデル](../hardware/sim/testbench/ae350_bus_tb.sv)と[計時・照合処理](../hardware/sim/testbench/ae350_sv_bench.svh)を用いる。実機での連続運転は未測定。Gowin配置配線後のclk_x1は80.535 MHzだったが、別クロック間を含めたタイミング違反が残っている。

## 評価・クロック分離に使用した変更ファイル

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
