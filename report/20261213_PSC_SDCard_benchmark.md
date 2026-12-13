# PSC_SDCard SystemVerilog ベンチマーク

## 測定結果

| シミュレータ | 実行クロック | 実行時間 | 速度 | 最大RSS | 結果 |
| --- | ---: | ---: | ---: | ---: | --- |
| Icarus Verilog 12.0 | 1,326,854 | 28.47 s | 約46,600 cycles/sec | 2,629,104 KiB | `e941da72` |
| Verilator 5.050 | 1,326,854 | 0.35 s | 約3,791,000 cycles/sec | 69,752 KiB | `e941da72` |

同一のPSC_SDCard、SPIエンジン、SPIカードモデル、テストベンチ、疎なカードイメージを使用しました。カード初期化の後、LBA 0を読み出して128ワードすべてを検査します。先頭2ワードはイメージのバイト列と照合し、残りはゼロを確認します。両シミュレータでチェックサム、クロック数、SCKエッジ数、カードコマンド数、読み出しコマンド数が一致しました。

経過時間はシミュレーション起動から終了までのGNU time実測で、RTLコンパイルを含みません。RSSはプロセス最大値です。1回測定のため複数回の中央値ではありません。Verilatorは-O3、波形なしでビルドし、ビルド時間は7.84秒でした。Icarusのコンパイル時間は測定していません。

## 測定条件と範囲

対象の[PSC_SDCard.sv](../user_rtl/PSC_SDCard/PSC_SDCard.sv)と[PSC_SDCard_SPI.sv](../user_rtl/PSC_SDCard/PSC_SDCard_SPI.sv)は、SoC内の既存RTLとバイト単位で一致しています。SDカードモデルは既存の`sdcard_spi_model`、ラッパーは`sim_PSC_SDCard`を使用しました。モデルの既定容量131,072セクタを保持し、テスト用イメージは先頭8バイトだけを指定した疎なファイルです。Icarusではモデル配列のため約2.63 GiBのRSSを要しました。Verilatorは約68 MiBでした。

本測定は実SDカードのアクセス時間ではなく、RTLとシミュレーション用カードモデルの処理性能です。Rust値は取得していません。PSC_SDCardには可変アドレスの配列、タスク、`$readmemh`があり、現行SV2Rust変換器の対象外です。

## 再実行

リポジトリルートから実行します。`user_rtl/PSC_SDCard/benchmark_sdcard.hex`はテスト用の疎なイメージです。

```sh
iverilog -g2012 -s tb -o /tmp/sdcard-icarus \
  user_rtl/PSC_SDCard/PSC_SDCard.sv \
  user_rtl/PSC_SDCard/PSC_SDCard_SPI.sv \
  hardware/rtl/soc/mmio/PSC_SDCARD/src/sim_PSC_SDCard.v \
  hardware/rtl/model/SDCARD_model/sdcard_spi_model.v \
  user_rtl/PSC_SDCard/benchmark_tb.sv
(cd user_rtl/PSC_SDCard && /usr/bin/time -f 'elapsed=%e rss_kib=%M' vvp /tmp/sdcard-icarus)

CCACHE_DISABLE=1 verilator --binary --timing -Wno-fatal -O3 -CFLAGS -O3 \
  --top-module tb --Mdir /tmp/sdcard-verilator \
  user_rtl/PSC_SDCard/PSC_SDCard.sv \
  user_rtl/PSC_SDCard/PSC_SDCard_SPI.sv \
  hardware/rtl/soc/mmio/PSC_SDCARD/src/sim_PSC_SDCard.v \
  hardware/rtl/model/SDCARD_model/sdcard_spi_model.v \
  user_rtl/PSC_SDCard/benchmark_tb.sv
(cd user_rtl/PSC_SDCard && /usr/bin/time -f 'elapsed=%e rss_kib=%M' /tmp/sdcard-verilator/Vtb)
```
