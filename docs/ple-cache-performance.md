# PLE キャッシュ容量別の性能評価

CPU_V1・1 PE の RTL シミュレーションで、20 回路・200 条件の 210,890 tick、271,850 出力語が Icarus Verilog の参照結果と一致しました。前回と同じ 160 条件の測定値を再現し、I/D キャッシュを 8/4 KiB に揃えた共有 D-Cache 経由の 40 条件を追加しました。

同容量の共有 D-Cache 経由に比べ、PLE 専用 8 KiB は PLE で実行した 19 回路中 17 回路を短縮し、クロック削減率の中央値は 12.5% でした。lut4 と lut5 はそれぞれ約 2.5%、2.6% 増加しました。

## 回路ごとの結果

単位は平均 CPU クロック/tick です。表の I-Cache は 8 KiB、D-Cache は 4 KiB です。RV32IM は CPU 単独、共有 D-Cache は PLE のアクセスを CPU の D-Cache 経由にした構成です。

| 回路 | RV32IM | 共有 D-Cache | PLE 8 KiB | PLE 16 KiB | PLE 64 KiB | PLE 実行方式 |
| --- | ---: | ---: | ---: | ---: | ---: | --- |
| `alu` | 144.18 | 2,130.04 | 1,871.97 | 1,871.97 | 1,871.97 | VLIW |
| `benchmark` | 129.42 | 281.50 | 251.58 | 251.58 | 251.58 | VECTOR |
| `comb` | 96.58 | 828.51 | 771.49 | 771.49 | 771.49 | VLIW |
| `counter` | 108.49 | 534.87 | 454.52 | 454.52 | 454.52 | VLIW |
| `edge_detector` | 115.70 | 623.18 | 504.49 | 504.49 | 504.49 | VLIW |
| `fsm` | 111.54 | 661.96 | 579.52 | 579.52 | 579.52 | VLIW |
| `half_add` | 89.49 | 500.90 | 497.58 | 497.58 | 497.58 | VLIW |
| `image_processor` | 4,563.33 | 18,353.99 | 13,642.68 | 12,721.68 | 12,721.68 | VLIW |
| `logic_gate` | 92.58 | 573.90 | 562.58 | 562.58 | 562.58 | VLIW |
| `lut4` | 91.58 | 346.70 | 355.49 | 355.49 | 355.49 | VLIW |
| `lut5` | 79.58 | 340.70 | 349.49 | 349.49 | 349.49 | VLIW |
| `muldiv_pipe` | 486.91 | 486.91 | 486.91 | 486.91 | 486.91 | RV32IM |
| `mux` | 91.49 | 901.75 | 837.49 | 837.49 | 837.49 | VLIW |
| `parallel_counter` | 242.44 | 1,889.78 | 1,495.58 | 1,495.58 | 1,495.58 | VLIW |
| `random_logic` | 1,958.91 | 14,835.24 | 12,185.97 | 11,305.97 | 11,305.97 | VLIW |
| `sequence_fsm` | 826.02 | 6,884.42 | 5,584.53 | 5,584.53 | 5,584.53 | VLIW |
| `shift_register` | 99.49 | 574.51 | 507.58 | 507.58 | 507.58 | VLIW |
| `neural_network` | 273.78 | 2,823.63 | 2,201.80 | 2,201.80 | 2,201.80 | VLIW |
| `stream_signature` | 33,004.70 | 3,029.94 | 1,529.58 | 1,529.58 | 1,529.58 | VECTOR |
| `sha256` | 2,684.34 | 21,290.28 | 17,976.87 | 16,541.87 | 16,541.87 | VLIW |

8 KiB から 16 KiB に増やすと、image_processor は 6.8%、random_logic は 7.2%、sha256 は 8.0% 短縮しました。16 KiB と 64 KiB は全 20 回路で同じクロック数でした。muldiv_pipe は RV32IM にフォールバックしました。 [全 200 条件の CSV](ple-cache-performance-sv.csv)

## 4 軸モーター制御

| RV32IM | 共有 D-Cache | PLE 8 KiB | PLE 16 KiB | PLE 64 KiB |
| ---: | ---: | ---: | ---: | ---: |
| 2,840.27 | 23,072.67 | 18,668.50 | 16,792.50 | 16,792.50 |

512 tick の全出力を照合し、先頭 256 tick を除いた平均を示しています。8 KiB は同容量の共有 D-Cache 経由より 19.1% 短縮しました。CSR `0x7f0` による書き戻し後に、状態と初期値が SDRAM に反映されたことも確認しました。 [4 軸モーター制御の CSV](ple-cache-performance-motor.csv)

## 測定条件

- Verilator 5.050 の CPU_V1・1 PE RTL シミュレーション。Icarus Verilog 12.0 で参照出力を作成しました。
- 入力設定から出力取得までを計測しました。初回の命令転送と出力ログは集計から外しました。各回路のウォームアップと集計 tick 数は CSV に記録しています。
- 共有 D-Cache／I 4 KiB・D 1 KiB の行も、前回との比較用に CSV に収録しています。
- RV32I と PSC_SDCard の専用テストベンチでは、Icarus Verilog と Verilator でそれぞれチェックサム `7a6da564` と `e941da72` が一致しました。

## 配置配線と実機測定の範囲

Tang Nano 20K の SD ブート版は 1 PE・I-Cache 8 KiB・D-Cache 4 KiB・PLE キャッシュ 8 KiB です。2026-12-17 に作業中の Gowin プロジェクトのピン制約を使って配置配線し、Logic 17,097 / 20,736、BSRAM 43 / 46、CPU の Fmax 60.739 MHz を確認しました。60 MHz の制約に対してセットアップ違反とホールド違反はともに 0 件でした。前回のピン自動割り当てを使った測定では、同じリソース使用数で Fmax は 60.363 MHz でした。

Gowin プロジェクトは自身の `src/` を参照します。今回使った `PSC-ChronoFabric.gprj` には専用 `ple_cache.sv` を登録し、プロジェクト内の SoC を 1 PE・PLE キャッシュ 8 KiB に更新しました。`board/PSC-ChronoFabric/gar/v0.8` は 2 PE の旧プロジェクトのアーカイブです。配置配線では `sys_clk_d` が汎用配線を使うという Gowin の警告が出ました。現行構成の実機性能は未測定です。 [Tang Nano 20K 向けの RTL](../hardware/rtl/tang20k/top/PSC_ONE_Chip.v)

## 再実行

この測定に使用した評価スクリプトがあるワークスペースで、リポジトリ直下から実行します。`tools` は再測定用のスクリプトを保存したディレクトリです。

```sh
tools=tmp/ple-perf-recheck.p6pzXy
work=$(mktemp -d "$PWD/tmp/ple-cache-bench.XXXXXX")
for size in 0 8 16 64; do
    CACHE_PE=1 python3 -B "$tools/suite.py" "$work/suite-$size" "13-12-$size"
done
CACHE_PE=1 CACHE_AXES=4 python3 -B "$tools/measure.py" "$work/motor" \
    12-10-0 13-12-0 13-12-8 13-12-16 13-12-64
```
