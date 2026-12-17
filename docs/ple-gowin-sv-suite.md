# Gowin RTL 反映後の SystemVerilog 回帰試験

ストリーミング対応 RTL を反映した後の Tang Nano 20K 向け 1 PE 作業コピーでは、Fmax **60.202 MHz**で配置配線が完了した。通常の SV 実行経路は 21 回路・84 条件で変更前後の各 tick のクロック数が一致した。以下は、それ以前に実施した回帰試験の記録。 [ストリーミング対応後の回帰と資源評価](snn-streaming-performance.md)

2026-12-17。Gowin プロジェクト本体の `src/` に PLE キャッシュ、SDRAM PLE、CPU_V1 の RTL 3 ファイルをコピーした。コピー後にリポジトリ側と SHA-256 が一致することを確認し、同じ RTL で試験した。更新前のファイルは [作業ディレクトリ](../tmp/gowin-sv-suite.YSFGar/backup) に保存した。

| コピーしたファイル | Gowin プロジェクト内のパス |
|---|---|
| [ple_cache.sv](../hardware/rtl/accelerator/ple/src/ple_cache.sv) | `src/accelerator/ple/src/ple_cache.sv` |
| [ple_sdram.sv](../hardware/rtl/accelerator/ple/src/ple_sdram.sv) | `src/accelerator/ple/src/ple_sdram.sv` |
| [PSC_ONE_RV32_core.v](../hardware/rtl/soc/cpu_v1/src/PSC_ONE_RV32_core.v) | `src/soc/cpu_v1/PSC_ONE_RV32_core.v` |

`user_rtl/` の全 26 個の `.sv` を、SV_FILE 対応の 20 回路、モーター制御 1 回路、RV32I と PSC_SDCard の専用試験 2 件で確認した。専用試験のテストベンチとサブモジュールもこの 26 個に含む。

## SV_FILE 対応の 20 回路

**20 回路・120 条件、計 126,534 tick の 163,110 出力語が Icarus Verilog の参照結果と一致した。** 表の単位は平均 CPU クロック/tick。CPU 単体は RV32IM。表の I-Cache は 8 KiB、D-Cache は 4 KiB。1 PE・8 KiB が Tang Nano 20K の設定で、8 PE・64 KiB は RTL シミュレーション構成。入力設定から出力取得までを集計し、起動時の命令転送とログ出力を集計区間の外に置いた。先頭 64 tick を除外し、SHA-256 は先頭 120 tick を除外した。共有 D-Cache の 40 条件も CSV に収録した。 [全 120 条件の CSV](ple-gowin-sv-results-20261217.csv)

| SV_FILE | 照合 tick/条件 | CPU 単体 | **1 PE・8 KiB** | 8 PE・64 KiB | CPU 単体 ÷ 8 PE | PLE 実行方式 | 結果 |
|---|---:|---:|---:|---:|---:|---|---|
| `alu` | 1,024 | 144.18 | 1,871.97 | 355.97 | 0.41 倍 | VLIW | 一致 |
| `benchmark` | 1,024 | 129.42 | 251.58 | 155.58 | 0.83 倍 | VECTOR | 一致 |
| `comb` | 1,024 | 96.58 | 771.49 | 253.58 | 0.38 倍 | VLIW | 一致 |
| `counter` | 1,024 | 108.49 | 454.52 | 212.47 | 0.51 倍 | VLIW | 一致 |
| `edge_detector` | 1,024 | 115.70 | 504.49 | 208.58 | 0.55 倍 | VLIW | 一致 |
| `fsm` | 1,024 | 111.54 | 579.52 | 223.47 | 0.50 倍 | VLIW | 一致 |
| `half_add` | 1,024 | 89.49 | 497.58 | 209.58 | 0.43 倍 | VLIW | 一致 |
| `image_processor` | 1,024 | 4,563.33 | 13,642.68 | 1,066.68 | 4.28 倍 | VLIW | 一致 |
| `logic_gate` | 1,024 | 92.58 | 562.58 | 205.58 | 0.45 倍 | VLIW | 一致 |
| `lut4` | 1,024 | 91.58 | 355.49 | 197.49 | 0.46 倍 | VLIW | 一致 |
| `lut5` | 1,024 | 79.58 | 349.49 | 182.49 | 0.44 倍 | VLIW | 一致 |
| `muldiv_pipe` | 1,024 | 486.91 | 486.91 | 486.91 | 1.00 倍 | RV32IM にフォールバック | 一致 |
| `mux` | 1,024 | 91.49 | 837.49 | 321.58 | 0.28 倍 | VLIW | 一致 |
| `neural_network` | 1,024 | 273.77 | 2,201.80 | 495.77 | 0.55 倍 | VLIW | 一致 |
| `parallel_counter` | 1,024 | 242.44 | 1,495.58 | 282.58 | 0.86 倍 | VLIW | 一致 |
| `random_logic` | 1,024 | 1,958.91 | 12,185.97 | 1,095.97 | 1.79 倍 | VLIW | 一致 |
| `sequence_fsm` | 1,657 | 826.02 | 5,584.53 | 664.53 | 1.24 倍 | VLIW | 一致 |
| `sha256` | 1,000 | 2,684.34 | 17,976.87 | 1,507.87 | 1.78 倍 | VLIW | 一致 |
| `shift_register` | 1,024 | 99.49 | 507.58 | 224.52 | 0.44 倍 | VLIW | 一致 |
| `stream_signature` | 1,024 | 33,004.70 | 1,529.58 | 475.58 | 69.40 倍 | VECTOR | 一致 |

8 PE は 5 回路で CPU 単体より高速だった。最高は `stream_signature` の 69.40 倍。1 PE が CPU 単体を上回ったのは `stream_signature` の 1 回路で、21.58 倍だった。`muldiv_pipe` は PLE が除算を扱えないため、1 PE と 8 PE の両設定で RV32IM にフォールバックした。SHA-256 は 1,000 tick の出力照合に加え、ハッシュの参照値を Python の `hashlib` で検証した。

チップ全体の cocotb シミュレーションでも、SDRAM モデルと GPIO を通して 20 回路 × 32 tick の全 832 出力語が一致した。チップシミュレーションの既定は 8 PE・64 KiB。 `muldiv_pipe` はここでも RV32IM にフォールバックした。 [GPIO 照合の回路別結果](../tmp/gowin-sv-suite.YSFGar/chip-tests/chip.csv)

## モーター制御と専用テスト

モーター制御は 4,096 tick のうち先頭 256 tick を除いた平均 CPU クロック/tick。1 PE は 4 軸の全出力と、CSR で書き戻した状態・初期値が一致した。8 PE は全 4 構成で全出力・全論理状態が一致した。CPU 単体の 4 軸は今回の再測定値で、8・16・32 軸は前回の同条件の値を掲載した。 [前回の比較と測定条件](ple-banked-cache-performance.md#8-pe-の変更前後と-phase-4b)

| 軸数 | CPU 単体 | **1 PE・8 KiB** | 8 PE・64 KiB | 8 PE 照合出力語 | 8 PE 照合状態語 |
|---:|---:|---:|---:|---:|---:|
| 4 | 2,829.95 | **18,685.05** | 1,554.05 | 24,576 | 131,072 |
| 8 | 6,791.05 | 容量超過 | 2,983.41 | 49,152 | 262,144 |
| 16 | 19,541.22 | 容量超過 | 5,793.69 | 94,208 | 524,288 |
| 32 | 37,140.94 | 容量超過 | 11,505.24 | 188,416 | 1,048,576 |

1 PE の命令容量は 1,024 行。4 軸は 596 行、8 軸は 1,192 行を使う。

| 専用試験 | 照合結果 | 備考 |
|---|---|---|
| RV32I | 一致 | Icarus と Verilator で 1,000,000 クロック、チェックサム `7a6da564` |
| PSC_SDCard | 一致 | Icarus と Verilator で 1,326,854 クロック、チェックサム `e941da72`。SPI サブモジュールを含む |
| 880 段連鎖 | 8 条件すべて一致 | 共有 D-Cache と専用 8・16・64 KiB で、CPU 単体と 8 PE の出力を各 33 tick 照合。64 KiB の 8 PE は 656 クロック/tick、CPU 単体は 99,105 クロック/tick |
| PLE RTL 単体 | 22 条件合格 | 共有 D-Cache とバンク化キャッシュ、状態・命令境界、競合、VLIW、パイプライン、書き戻し |
| 符号付き広幅演算 | 4 条件合格 | 1・2・4・8 PE の内部 RAM 版で、各 8,195 の出力・状態スナップショットが一致 |
| UART・SPI・FIFO・CPU・system | 5 条件合格 | 各 8,195 スナップショットを元の RTL と照合し、Icarus、Verilator、生成 Rust のチェックサムが一致 |
| SV2Rust と PLE ランタイム | 合格 | 16 条件の出力照合、未対応構文の拒否 14 条件、GPIO エッジ検査、PLE コンパイラ・エラー処理 6 件 |

Tang Nano 20K の 1 PE・8 KiB は、コピーした RTL と SHA-256 が一致する作業コピーで合成・配置配線済み。CPU Fmax は 60.172 MHz、60 MHz 制約のセットアップ・ホールド違反は 0 件。基板上の動作と 8 PE の配置配線は未測定。 [配置配線結果](ple-banked-cache-performance.md#tang-nano-20k-と機能検証)

## 再実行

リポジトリ直下で、既存の評価スクリプトを保存したワークスペースから実行する。CPU_V1 の RTL ベンチは Verilator 5.050、参照と単体試験は Icarus Verilog 12.0 を使用した。

```sh
work=$(mktemp -d "$PWD/tmp/gowin-sv-suite.XXXXXX")
tools=tmp/ple-perf-recheck.p6pzXy
tests=tmp/gowin-sv-suite.YSFGar
CACHE_PE=1 python3 -B "$tools/suite.py" "$work/one-pe" 13-12-8
CACHE_PE=8 python3 -B "$tools/suite.py" "$work/eight-pe" 13-12-64
CACHE_PE=1 CACHE_AXES=4 CACHE_TICKS=4096 \
    python3 -B "$tools/measure.py" "$work/one-pe-motor" 13-12-8
cp "$tests/bench.py" "$tests/native_sv.sh" "$tests/chip_suite.py" "$work/"
python3 -B "$work/bench.py" 8 4096 64 4 8 16 32
bash "$work/native_sv.sh"
CACHE_PE=8 python3 -B "$tools/vector_880.py" "$work/vector-880"
python3 -B "$work/chip_suite.py"
TMPDIR="$work" python3 -B SV2Rust/test.py
python3 -B SV2Rust/ple/test_regression.py -v
python3 -B SV2Rust/ple/benchmark/phase3_state.py "$work/wide-arithmetic" \
    --vliw --case wide_arithmetic
python3 -B SV2Rust/practical/run.py --cycles 4096 --repeats 1 --output "$work/practical.csv"
```

[PLE RTL 単体試験の再実行](ple-banked-cache-performance.md#再実行) · [共有 D-Cache の試験](../tmp/ple-1024-validation/再実行.md#命令形式とメモリ境界)
