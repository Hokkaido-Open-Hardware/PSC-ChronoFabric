# PSC-FPGA (PSC-ChronoFabric)

PSC-FPGAは、カスタムRISC-Vプロセッサを中心としたFPGA向けSoCと、その上で動作するソフトウェアを開発するプロジェクトです。主要な開発対象はCPU_V1です。RTL、SoC周辺回路、OS、Rust実行環境、RTLからRustへの変換器を同じリポジトリで管理しています。

## プロジェクトの構成

| ディレクトリ | 内容 |
| --- | --- |
| [hardware](hardware/README.md) | CPU、SoC、メモリ管理、周辺回路、FPGA向け設計、RTLシミュレーション環境 |
| [software](software/README.md) | PSC-OS、アプリケーション、MicroPython、ソフトウェアテスト |
| [software/os_rust](software/os_rust/) | PSC-ONE向けRust OS、ボード設定、Rustアプリケーション環境 |
| [SV2Rust](SV2Rust/README.md) | SystemVerilog回路を`no_std` Rustへ変換するツール、GPIOアダプター、検証・性能評価 |
| [user_rtl](user_rtl/) | カウンター、ALU、FSM、シフトレジスターなどの回路例とベンチマーク用RTL |
| [report](report/) | 日付付きの測定・検証レポート |

## CPUとSoC

CPU_V1はPSC-ONEの主要なCPUコアです。RV32Iを基礎とし、整数乗算・除算、CSR、例外・割り込み、Sv32仮想メモリなどを扱います。SoCには命令・データメモリ経路、キャッシュ、UART、SDカード、ディスプレイなどの周辺回路とアクセラレータが含まれます。詳細は[ハードウェア概要](hardware/README.md)と[CPU_V1のRTL](hardware/rtl/soc/cpu_v1/)を参照してください。

ソフトウェア側にはPSC-OS、Rust OS、ブートコード、ELFアプリケーション、MicroPython環境があります。ビルド方法と各機能の説明は[ソフトウェア概要](software/README.md)から辿れます。

## SV2Rust

SV2Rustは対応する単一クロックのSystemVerilog回路を解析し、状態更新と組み合わせ出力を計算するRustライブラリを生成します。生成コードは`no_std`で、ヒープや外部クレートを必要としません。現在の構文対応範囲、API、既知の制約、再現手順は[SV2Rustガイド](SV2Rust/README.md)に記載しています。

既存のカウンターベンチマークに加え、UART TX/RX、SPI、同期FIFO、CPU_V1、CPU_V1＋RAM＋UARTを使ったホスト測定を用意しています。対象RTL、照合方法、性能結果は[実用RTLベンチマーク](SV2Rust/practical/README.md)にあります。[CPU_V1のスカラー回路測定](SV2Rust/results/benchmark.md)も参照できます。

## SystemVerilog回路をCPU_V1で実行する

[Makefile.psc_fpga](hardware/sim/Makefile.psc_fpga) から、変換したRustの検証とPSC-OS用のアプリ生成を行えます。以下はカウンターの例です。

```sh
cd hardware/sim
make -f Makefile.psc_fpga simulate_FPGA SV_FILE=counter
make -f Makefile.psc_fpga sd_FPGA SV_FILE=counter APP_NAME=hogehoge
```

- `simulate_FPGA` はCPU_V1のRTL上でRustを実行し、元のSystemVerilogと各tickの全出力を比較します。既定は32 tickで、`TICKS=64` などで変更できます。
- `sd_FPGA` はRust版PSC-OSとアプリを含むSDイメージを生成・検証します。ELFだけを生成する場合は `elf_FPGA` を使います。
- `SV_FILE` にはファイルパス、または `user_rtl/*/` 内で一意なファイル名を拡張子なしで指定できます。`TOP` でトップモジュールを指定できます。

上の例では、リポジトリ直下の `tmp/psc_fpga/sd/HOGEHOGE/` にある `KERNEL.MEM`、`USER.MEM`、`HOGEHOGE.ELF` をMBR形式のFAT32パーティションのルートにコピーします。SDカードからRust版PSC-OSを起動し、シェルで次を実行します。

```text
PSC_OS> run_psc_fpga hogehoge
```

この手順ではCPU_V1がRustから生成したELFを実行します。PLEのPE数はこのコマンドでは指定しません。必要なツールとSDカードの準備は[SV2Rustガイド](SV2Rust/README.md)を参照してください。

## PLEとTang Nano 20Kの実装状況

[PLEのRTL](hardware/rtl/accelerator/ple/src/) はCPU_V1からMMIO（`0x1000_B000`〜`0x1000_B0FF`）で制御します。既定は1 PE、命令512行、状態は各面512語です。[VLIWのRTLシミュレーション](report/20261214_PLE_VLIW_Phase4B.md)では命令領域を16,384行に拡張し、1・2・4・8 PEを比較しました。

開発元のCPU_V1 SoCでは `PSC_ENABLE_PLE` を定義すると、既定で[SDRAM版](hardware/rtl/accelerator/ple/src/ple_sdram.sv)を使います。`hardware/sim/Makefile.cpu` では `CPU_VERSION=v1 ENABLE_PLE=1` を指定します。命令・形式タグ・状態・初期値・一時レジスタ・入出力はCPUのデータキャッシュ経由で `0x0008_0000`〜`0x0008_A3FF` に配置します。[メモリ配置とテスト手順](report/20261214_PSC_FPGA_work.md#pleのsdram版)を参照してください。

以下は2026年12月14日にGowin EDAで測定した、従来の内部メモリ版SoC全体の結果です。

| 構成 | 到達工程 | Logic | BSRAM | cpu_clk Fmax |
| --- | --- | ---: | ---: | ---: |
| 1 PE、命令512行 | 配置配線完了 | 17,420 / 20,736 | 45 / 46 | 48.611 MHz |
| 2 PE、従来の並列版、命令512行 | 合成で容量超過 | 73,824 / 20,736 | — | — |
| 2 PE、4バンク版、命令512行 | 合成で容量超過 | 23,820 / 20,736 | — | — |

**1 PE版も目標の81 MHzに対してタイミング未達です。** Fmaxは配置配線後の静的タイミング解析値で、実機動作は未確認です。2 PEの試作版ではレジスタの読み書きを4バンクに分け、競合時に再試行します。シミュレーション8 PEとFPGA 2 PEの自動切り替えは未実装です。SDRAM版のFPGA合成は未実施です。

[1 PE版の合成・配置配線結果](report/20261214_PLE_1PE_Tang20K.md)と[作業メモ・複数PEの規模分析](report/20261214_PSC_FPGA_work.md)に構成差と検証手順をまとめています。

## RV32I RTLの測定例

[user_rtl/RV32I](user_rtl/RV32I/)には小規模RV32Iコアと測定用プログラム、テストベンチがあります。Icarus VerilogとVerilatorを同じ入力で比較した結果は[日付付きレポート](report/20261213_RV32I_benchmark.md)に保存しています。測定条件と、Rust変換器で未対応のメモリ構文もレポートに記載しています。

## 開発と検証

リポジトリルートでSV2Rustの回帰検証と既存カウンターベンチマークを実行できます。

```sh
python3 SV2Rust/test.py
python3 SV2Rust/benchmark.py --build /tmp/psc-fpga-benchmark
```

実用RTLのホスト比較には、Linux上のYosys、Icarus Verilog、Verilator、Rust toolchain、sv2vとRISC-V GNU toolchainが必要です。具体的な依存ツールとコマンドは各ディレクトリのガイドを参照してください。
