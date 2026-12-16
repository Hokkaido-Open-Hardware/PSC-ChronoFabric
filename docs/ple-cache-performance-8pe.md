# 8 PE の PLE キャッシュ性能

CPU_V1 の RTL 上で、1 基の PLE に 8 PE を使い、専用キャッシュ 8・16・64 KiB を比較した。通常のチップシミュレーションでも 8 PE・64 KiB が選択され、`counter` の 32 tick の全出力が Icarus Verilog と一致した。 [1 PE の比較結果](ple-cache-performance.md)

以下の単位は平均 CPU クロック/tick。I-Cache は 8 KiB、D-Cache は 4 KiB に揃えた。RV32IM は CPU 単独、共有 D-Cache は PLE が CPU と同じ D-Cache を経由する構成を指す。

## 回路ごとの結果

| 回路 | RV32IM | 共有 D-Cache | PLE 8 KiB | PLE 16 KiB | PLE 64 KiB | PLE 実行方式 |
| --- | ---: | ---: | ---: | ---: | ---: | --- |
| `alu` | 144.18 | 1,501.77 | 1,180.97 | 1,180.97 | 1,180.97 | VLIW |
| `benchmark` | 129.42 | 257.79 | 229.58 | 229.58 | 229.58 | VECTOR |
| `comb` | 96.58 | 741.08 | 671.58 | 671.58 | 671.58 | VLIW |
| `counter` | 108.49 | 540.10 | 452.47 | 452.47 | 452.47 | VLIW |
| `edge_detector` | 115.70 | 596.23 | 453.58 | 453.58 | 453.58 | VLIW |
| `fsm` | 111.54 | 621.45 | 514.47 | 514.47 | 514.47 | VLIW |
| `half_add` | 89.49 | 475.75 | 458.58 | 458.58 | 458.58 | VLIW |
| `image_processor` | 4,563.33 | 11,360.03 | 5,730.68 | 5,125.68 | 5,125.68 | VLIW |
| `logic_gate` | 92.58 | 499.75 | 465.58 | 465.58 | 465.58 | VLIW |
| `lut4` | 91.58 | 334.06 | 329.49 | 329.49 | 329.49 | VLIW |
| `lut5` | 79.58 | 319.06 | 314.49 | 314.49 | 314.49 | VLIW |
| `muldiv_pipe` | 486.91 | 486.91 | 486.91 | 486.91 | 486.91 | RV32IM |
| `mux` | 91.49 | 1,034.01 | 988.58 | 988.58 | 988.58 | VLIW |
| `parallel_counter` | 242.44 | 1,195.42 | 891.58 | 891.58 | 891.58 | VLIW |
| `random_logic` | 1,958.91 | 9,785.58 | 6,133.97 | 5,363.97 | 5,363.97 | VLIW |
| `sequence_fsm` | 826.02 | 4,595.22 | 3,155.53 | 2,935.53 | 2,935.53 | VLIW |
| `shift_register` | 99.49 | 585.50 | 498.52 | 498.52 | 498.52 | VLIW |
| `neural_network` | 273.77 | 2,004.03 | 1,394.78 | 1,394.78 | 1,394.78 | VLIW |
| `stream_signature` | 33,004.70 | 2,140.85 | 1,145.58 | 1,145.58 | 1,145.58 | VECTOR |
| `sha256` | 2,684.34 | 14,940.41 | 8,467.87 | 7,752.87 | 7,752.87 | VLIW |

20 回路の 200 条件で、合計 210,890 tick の 271,850 出力語が一致した。PLE 専用 8 KiB は、共有 D-Cache に比べて PLE で実行した 19 回路すべてを短縮し、削減率の中央値は 17.2% だった。`muldiv_pipe` は RV32IM にフォールバックした。 [全 200 条件の CSV](ple-cache-performance-8pe-sv.csv)

8 KiB から 16 KiB に増やすと `image_processor` は 10.6%、`random_logic` は 12.6%、`sequence_fsm` は 7.0%、`sha256` は 8.4% 短縮した。全 20 回路で 16 KiB と 64 KiB の測定値が一致した。

## 880 段連鎖

`benchmark.sv` の `LANES=880` を 8 PE の VECTOR 命令で実行した。各条件で Icarus Verilog の出力と 33 tick すべてが一致した。初回のリセット tick を除いた 32 tick の平均を示す。

| 回路 | RV32IM | 共有 D-Cache | PLE 8 KiB | PLE 16 KiB | PLE 64 KiB |
| --- | ---: | ---: | ---: | ---: | ---: |
| 880 段連鎖 | 99,105.00 | 3,362.88 | 1,763.00 | 1,763.00 | 1,763.00 |

PLE 専用 8 KiB は共有 D-Cache 比で 47.6% クロック数を減らした。RV32IM 比の処理量は 56.21 倍だった。 [880 段連鎖の CSV](ple-cache-performance-8pe-vector-880.csv)

## モーター制御

| 軸数 | RV32IM | 共有 D-Cache | PLE 8 KiB | PLE 16 KiB | PLE 64 KiB |
| ---: | ---: | ---: | ---: | ---: | ---: |
| 4 | 2,840.27 | 13,208.28 | 7,240.00 | 6,690.00 | 6,690.00 |
| 8 | 6,798.78 | 28,192.41 | 15,254.72 | 13,518.72 | 13,518.72 |
| 16 | 19,593.41 | 55,661.70 | 34,386.73 | 29,138.73 | 27,303.73 |
| 32 | 37,200.09 | 110,431.91 | 69,677.45 | 65,190.95 | 52,927.45 |

40 条件の各 512 tick で全出力が一致した。先頭 256 tick を除いた平均を示す。PLE の 20 条件では、CSR `0x7f0` で書き戻した状態値と初期値を SDRAM から読み戻して照合した。 [全 40 条件の CSV](ple-cache-performance-8pe-motor.csv)

32 軸では、64 KiB が共有 D-Cache 経由より 52.1%、16 KiB より 18.8% クロック数を削減した。現行の SDRAM 版では、4・8・16・32 軸のいずれでも RV32IM が最少クロックだった。Phase 4B の 1,589 クロック/tick はローカル RAM 版の 32 軸・8 PE の測定で、今回の計測には現行のキャッシュと AXI メモリモデルを使った。 [Phase 4B の測定](evaluation.md#phase-4b-の-vliw-性能) · [Phase 4B のテストベンチ](../SV2Rust/bench/v1_tb.sv)

## 測定条件と再実行

- Verilator 5.050 で CPU_V1 の RTL を実行し、Icarus Verilog 12.0 で生成した参照出力と照合した。入力設定から出力取得までを計測し、起動時の命令転送と出力ログを集計から外した。回路ごとのウォームアップと集計 tick 数は CSV に記録した。
- CSV に I-Cache 4 KiB・D-Cache 1 KiB の共有構成も収録した。チップの cocotb 実行は機能照合に用い、表のクロック数は AXI メモリモデルを使う性能評価用テストベンチで測定した。
- Tang Nano 20K の合成設定は 1 PE・PLE キャッシュ 8 KiB。8 PE の配置配線と実機性能は未測定。 [Tang Nano 20K 向けの RTL](../hardware/rtl/tang20k/top/PSC_ONE_Chip.v) · [1 PE 版の配置配線結果](ple-cache-performance.md#配置配線と実機測定の範囲)

リポジトリ直下でチップシミュレーションを実行する。

```sh
make -C hardware/sim -f Makefile.psc_fpga simulate_FPGA SV_FILE=counter
```

キャッシュ容量別の計測は、評価スクリプトを保存したワークスペースで再実行できる。

```sh
tools=tmp/ple-perf-recheck.p6pzXy
work=$(mktemp -d "$PWD/tmp/ple-cache-bench.XXXXXX")
for size in 0 8 16 64; do
    CACHE_PE=8 python3 -B "$tools/suite.py" "$work/suite-$size" "13-12-$size"
done
CACHE_PE=8 CACHE_AXES=4,8,16,32 CACHE_TICKS=512 \
    python3 -B "$tools/measure.py" "$work/motor" \
    12-10-0 13-12-0 13-12-8 13-12-16 13-12-64
CACHE_PE=8 python3 -B "$tools/vector_880.py" "$work/vector-880"
```
