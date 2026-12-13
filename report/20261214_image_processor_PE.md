# image_processor.sv PE性能評価

`user_rtl/image_processor/image_processor.sv` の既定値 `LANES=4` を対象に、CPU_V1上のRV32IM実行とPLEの1・2・4・8 PE構成を測定した。RTLの外部入出力を4レーン別の測定ポートへ接続し、全方式に同じ入力系列を与えた。

## 測定結果

| 実行方式 | 平均クロック/tick | 最小 / 最大クロック/tick | PLE実行クロック/tick | 最大同時稼働PE | 1 GHz換算処理量 |
|---|---:|---:|---:|---:|---:|
| CPU_V1 RV32IM | 2,703.05 | 2,572 / 2,777 | — | — | 1.480 Mpixel/s |
| PLE 1PE | 1,875 | 1,875 / 1,875 | 1,736 | 1 | 2.133 Mpixel/s |
| PLE 2PE | 1,843 | 1,843 / 1,843 | 1,704 | 2 | 2.170 Mpixel/s |
| PLE 4PE | 1,843 | 1,843 / 1,843 | 1,704 | 2 | 2.170 Mpixel/s |
| PLE 8PE | 1,843 | 1,843 / 1,843 | 1,704 | 2 | 2.170 Mpixel/s |

2PEはRV32IMに対して平均tick時間を約31.8%短縮した。4PEと8PEでは最大同時稼働PE数が2で、2PE構成を超える処理時間短縮はなかった。

## 条件と検証

- 4,096 tickを実行し、先頭256 tickを除いた3,840 tickを性能集計した。
- 4レーンのRGB入力を系列生成し、valid、threshold、gain、modeも同じ系列から設定した。
- 全4,096 tickについて5出力を元SystemVerilog RTLのシミュレーション結果と照合した。
- 1 GHz換算処理量は、4 pixel/tickと平均クロック数から算出した仮想値であり、実機動作周波数ではない。
- PLEの命令コードは568語で、測定時のコードRAM深度は1,024語。

詳細な測定値は[CSV](20261214_image_processor_PE.csv)を参照。再測定はリポジトリルートから次のコマンドで行う。

```sh
python3 -B SV2Rust/ple/benchmark/image_processor.py report/20261214_image_processor_PE.csv
```

測定スクリプトは `SV2Rust/ple/benchmark/image_processor.py`。
