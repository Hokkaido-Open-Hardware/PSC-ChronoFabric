# UART・SPI・FIFO 論理シミュレーション再測定

測定日: 2026-12-13

## 条件

- RTL: UART (`PSC_RV32IS_UART.v`)、SPI (`PSC_SDCard_SPI.sv`)、FIFO (`Fetch_Fifo.sv`)
- 各ケース 262,144 クロック、3回測定の実行時間中央値
- Icarus Verilog、Verilator `-O3`、Rust `--release`、Rust `--release` + `-C target-cpu=native`
- 波形・デバッグ出力なし。出力のチェックサムを計算し、処理が消去されないようにした
- 性能測定の前に、4実装のクロック単位のトレースを照合。さらに元RTLをVerilatorで実行したトレースとも照合
- シミュレーション実行時間にビルド・変換時間は含めない。メモリはシミュレータ実行中の最大RSS

## 性能結果

| 回路 | 実装 | 実行時間 (s) | Mcycles/s | Verilator比 | 最大RSS (KiB) |
|---|---|---:|---:|---:|---:|
| UART | Icarus | 0.506786 | 0.517 | 0.017x | 7,968 |
| UART | Verilator | 0.008627 | 30.387 | 1.000x | 4,196 |
| UART | Rust release | 0.004710 | 55.662 | 1.832x | 2,044 |
| UART | Rust native | 0.004559 | 57.501 | 1.892x | 2,112 |
| SPI | Icarus | 0.386869 | 0.678 | 0.028x | 8,036 |
| SPI | Verilator | 0.010726 | 24.439 | 1.000x | 4,232 |
| SPI | Rust release | 0.003411 | 76.852 | 3.145x | 2,236 |
| SPI | Rust native | 0.003246 | 80.761 | 3.305x | 2,240 |
| FIFO | Icarus | 0.845120 | 0.310 | 0.012x | 7,960 |
| FIFO | Verilator | 0.009902 | 26.473 | 1.000x | 4,232 |
| FIFO | Rust release | 0.005337 | 49.114 | 1.855x | 2,048 |
| FIFO | Rust native | 0.006748 | 38.847 | 1.467x | 2,240 |

## ビルド・変換時間とコードサイズ

時間は各実装の3回のビルド中央値。`sv2v`時間はフロントエンド変換時間、Rust変換時間はRTLフロントエンドとSV2Rustコード生成を合わせた値。

| 回路 | 実装 | ビルド (s) | RTL→Rust変換 (s) | 生成コード/実行ファイル (bytes) |
|---|---|---:|---:|---:|
| UART | Icarus | 0.0326 | — | 15,082 |
| UART | Verilator | 3.2460 | — | 34,708 |
| UART | Rust release | 0.2105 | 0.1150 | 8,760 |
| UART | Rust native | 0.2213 | 0.1150 | 8,760 |
| SPI | Icarus | 0.0319 | — | 12,289 |
| SPI | Verilator | 3.3389 | — | 31,391 |
| SPI | Rust release | 0.2080 | 0.1027 | 5,948 |
| SPI | Rust native | 0.2196 | 0.1027 | 5,948 |
| FIFO | Icarus | 0.0330 | — | 18,782 |
| FIFO | Verilator | 3.3712 | — | 43,560 |
| FIFO | Rust release | 0.2238 | 0.1454 | 10,451 |
| FIFO | Rust native | 0.2146 | 0.1454 | 10,451 |

## 正当性と制約

UART、SPI、FIFOの各ケースで、Icarus・Verilator・Rust・Rust native間の8,195スナップショットが一致し、各回路の意味検査も通過した。元のSystemVerilogをVerilatorで実行した結果も一致した。FIFOではYosysがメモリをレジスタのリストに置換する警告が出た。

この比較はホストPC上での論理シミュレーションであり、CPU_V1上での生成Rust実行性能を示すものではない。メモリ値は最大RSSで、ビルド時のメモリ使用量ではない。`target-cpu=native`はUARTとSPIをわずかに高速化した一方、FIFOでは今回の測定で遅くなった。ベンチマークは小規模かつ固定刺激であり、幅広いRTLや実機ワークロードの性能を代表するものではない。

## 再実行

```bash
python3 SV2Rust/practical/run.py \
  --case uart --case spi --case fifo \
  --cycles 262144 --repeats 3 \
  --output report/20261213_UART_SPI_FIFO.csv
```

生データ: [20261213_UART_SPI_FIFO.csv](20261213_UART_SPI_FIFO.csv)
