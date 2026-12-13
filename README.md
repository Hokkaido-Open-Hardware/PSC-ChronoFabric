# PSC-FPGA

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

## RV32I RTLの測定例

[user_rtl/RV32I](user_rtl/RV32I/)には小規模RV32Iコアと測定用プログラム、テストベンチがあります。Icarus VerilogとVerilatorを同じ入力で比較した結果は[日付付きレポート](report/20261213_RV32I_benchmark.md)に保存しています。測定条件と、Rust変換器で未対応のメモリ構文もレポートに記載しています。

## 開発と検証

リポジトリルートでSV2Rustの回帰検証と既存カウンターベンチマークを実行できます。

```sh
python3 SV2Rust/test.py
python3 SV2Rust/benchmark.py --build /tmp/psc-fpga-benchmark
```

実用RTLのホスト比較には、Linux上のYosys、Icarus Verilog、Verilator、Rust toolchain、sv2vとRISC-V GNU toolchainが必要です。具体的な依存ツールとコマンドは各ディレクトリのガイドを参照してください。
