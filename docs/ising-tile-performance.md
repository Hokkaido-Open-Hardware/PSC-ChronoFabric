# イジングモデルのタイル実行

Tang Mega 138K の 8 PE では 256×256 の最初の 1 スイープで、MMIO 転送と PLE の処理が合計 **1,114.125 ms**。入力は事前に計算し、ホストの近傍収集と集計を含めていない。[7 サイズの測定条件](tang138k-sv-performance.md#ising-のタイル実行) · [位相別 CSV](tang138k-ising-tiles.csv)

## CPU_V1 と SDRAM 版の測定

イジング行列を4×4のタイルに分け、CPU_V1またはSDRAM PLEで実行する。状態の初期化、端数処理、位相の同期、温度更新と集計はRustが担当する。各タイルでグローバル座標の偶奇を使い、位相Aの全タイルを確定してから位相Bを始める。各半スイープの更新対象だけがPRNGを1回進める。CPU_V1、CPU_legacy、CPU_V2、PLEの各ハードウェアRTLは作業前と一致する。[状態と位相の実装](../user_rtl/ising_anneal_matrix/tile.rs) · [参照RTL](../user_rtl/ising_anneal_matrix/ising_anneal_matrix.sv)

各素子の状態を32ビット1ワードにパックする。スピンはビット0、PRNGはビット1–16、東・南の結合符号はビット17–18、局所磁場はビット19–20に置く。北・西の結合は共有辺を持つ隣接素子のワードから取得する。反対色の状態だけを読むため、同じ位相内でタイルの結果を書き戻せる。外周の存在しない結合は寄与0、端数タイルで余ったカーネル出力は書き戻さない。

SV2Rustの入力モジュールには1素子分の組み合わせ演算を記述し、旧状態、4近傍と受理確率をポートに出す。コンパイラはこのモジュールを8要素分複製し、受理確率の入力を共有する。行列サイズ、初期値、結合係数、境界値はRust側で状態や入力データとして扱う。4×4のタイルでは各色8素子を1回で計算する。PLEには最初に1回だけロードし、毎スイープ2回×タイル数の起動で同じエントリを再利用する。4方向のHaloはCPUで収集し、どのPE数でも既存のVLIWエントリとMMIO入出力を使う。[カーネル入力](../user_rtl/ising_anneal_matrix/tile_site.sv) · [コンパイラと汎用ランタイムの使い方](../SV2Rust/README.md#タイルカーネル)

## 命令メモリ

数値はVLIW命令行数。タイル方式の列は行列サイズにかかわらず一定。全展開の行数はコンパイラの診断用に上限を広げて算出した。RTLシミュレーションで実行した命令列はすべて現行の上限1,024行以内。

| 構成 | 全展開 4×4 | 全展開 8×8 | 全展開 16×16 | タイル方式 | タイル命令本体 |
| --- | ---: | ---: | ---: | ---: | ---: |
| PLE 1 PE | 2,842 | 11,375 | 46,428 | 674 | 5,392 B |
| PLE 2 PE | 1,424 | 5,690 | 23,456 | 338 | 5,408 B |
| PLE 4 PE | 715 | 2,864 | 12,062 | 171 | 5,472 B |
| PLE 8 PE | 376 | 1,451 | 6,800 | 96 | 6,144 B |

命令本体は1行につき8 B×PE数。SDRAM PLEは本体に加えて1行につき4 Bの命令タグを保持する。8 PEのタイル方式はこのタグを含め6,528 B。8 PEの全展開に対して、行数は4×4で74.5%、8×8で93.4%、16×16で98.6%減る。命令行の診断は下記のベンチマークと同じ `SWEEPS_PER_TEMP=1` を使用した。

## 測定条件

- 既存CPU_V1とSDRAM PLEを、Verilator 5.050のAXI RAMテストベンチで実行した。Iキャッシュは8 KiB、Dキャッシュは4 KiB、PLE専用キャッシュは全構成で64 KiB。1 PEは単一バンク、2／4／8 PEは既存の複数バンク構成を使用した。Rust 1.97.1の `riscv32im-unknown-none-elf`、最適化レベル3、ファームウェアのリンクにfat LTOを使用した。
- 各サイズで既定の混合結合を使い、リセットと開始後の位相A・Bを1スイープとして測定した。測定には、Halo・入力の取得、更新処理、書き戻し、エネルギーとスピン数の集計を含む。初回のコード転送、開始と全状態の検証ログは計測窓外。
- キャッシュヒット率は測定窓内のヒット件数を全要求件数で割った値。CPU側の管理クロックは、CPUタイル方式では生成カーネルの呼び出し区間を、PLE方式ではPLEがbusyだった区間を総クロックから差し引いた値で、集計、タイル制御およびMMIOデータ搬送を含む。
- Haloバイト数は色更新で隣のタイルから参照した32ビット状態ワードの合計。PLE入出力バイト数は各起動で転送する18入力ワードと8出力ワードの合計。いずれも論理ペイロードの量を表す。60 MHzおよび1 GHzの値は、CPUクロックを仮定してシミュレーションのクロック数から換算した。

## 性能結果

現行ツリーの再測定では、256×256 の CPU 管理型 PLE 8 PE は **65,556,178**、自律 DMA 8 PE は **15,918,762 CPU クロック／スイープ**だった。同じ実験の CPU タイル方式は **81,853,572**。4×4から256×256までの7サイズと端数タイルを再実行し、毎位相の全状態と集計を照合した。 [再測定表と測定条件](ple8-simulation-performance.md#イジングモデル) · [元のSystemVerilogを使った128×128の照合](../report/ple8_simulation/readme-rerun/ising-ref128.csv)

各値はCPU_V1 RTLシミュレーションでのクロック／スイープ。

| 行列 | CPU 従来 | CPU タイル | PLE 1 PE | PLE 2 PE | PLE 4 PE | PLE 8 PE |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| 4×4 | 49,590 | 23,961 | 56,077 | 25,072 | 21,526 | 19,733 |
| 8×8 | 308,449 | 81,758 | 209,794 | 89,366 | 75,182 | 67,965 |
| 16×16 | 1,403,237 | 314,582 | 823,351 | 346,461 | 289,725 | 260,812 |
| 32×32 | ― | 1,256,112 | 3,285,904 | 1,381,500 | 1,154,556 | 1,038,859 |
| 64×64 | ― | 5,056,757 | 13,162,123 | 5,529,973 | 4,622,197 | 4,159,364 |
| 128×128 | ― | 20,244,204 | 52,644,058 | 22,107,976 | 18,476,872 | 16,625,495 |
| 256×256 | ― | 81,284,767 | 210,946,436 | 88,790,968 | 74,266,552 | 66,860,999 |

従来方式は16×16まで測定できた。32×32と64×64は生成Rustのコンパイルがそれぞれ180秒・120秒の制限に達した。128×128以上の従来方式は未測定。16×16でCPUタイル方式は従来方式の4.46倍、PLE 8 PEは5.38倍の速度だった。[全38構成の実測と未測定行](ising-tile-measurements.csv)

CPUタイル方式と全PLE構成は、今回の状態領域256 KiBを使い切る256×256（65,536素子）まで評価できた。256×256の4×4タイルは4,096個で、PLEは8,192回起動する。1スイープあたりのHalo参照は258,048 B、PLEの入出力ペイロードは851,968 B。カーネル用の追加状態バンクは全PE構成で0ワードだった。

| 256×256 | クロック／素子 | 管理・集計クロック／スイープ | PLEキャッシュヒット率 | スイープ／秒 60 MHz | スイープ／秒 1 GHz |
| --- | ---: | ---: | ---: | ---: | ---: |
| CPU タイル | 1,240.31 | 49,674,144 | ― | 0.738 | 12.302 |
| PLE 1 PE | 3,218.79 | 57,459,043 | 94.8867% | 0.284 | 4.741 |
| PLE 2 PE | 1,354.84 | 55,334,761 | 100.0000% | 0.676 | 11.262 |
| PLE 4 PE | 1,133.22 | 55,334,761 | 99.9999% | 0.808 | 13.465 |
| PLE 8 PE | 1,020.22 | 55,334,761 | 99.9998% | 0.897 | 14.956 |

256×256ではPLE 8 PEがCPUタイル方式の1.216倍だった。全クロックの82.8%はCPU側の管理・集計で、8 PEのキャッシュヒット率は99.9998%だった。1 PEでは命令本体と64 KiB離れた命令タグが単一バンクの同じインデックスに入り、繰り返しの再取得が発生する。CPUのIキャッシュ・Dキャッシュのヒット率と、各サイズの状態領域、起動回数、転送量はCSVに記録した。[測定CSV](ising-tile-measurements.csv) · [PLEキャッシュのアドレス割当](../hardware/rtl/accelerator/ple/src/ple_cache.sv)

## 照合と回帰試験

- 独立Pythonモデルは辺リストから符号付きハミルトニアンを計算し、メトロポリス受理確率を数式から得る。参照SystemVerilogは元のモジュールをそのままIcarus Verilogで動かした。両モデルの全スピン、全PRNG、エネルギー、スピン数、温度、位相、スイープ数、busyとdoneを各スナップショットで照合した。タイル版では結合と局所磁場を含めた状態ワード全体を比較した。
- 性能測定ではCPUタイル方式と全PLE構成が256×256までの7サイズすべてで、リセット後、開始後、最初の位相A後と位相B後の状態がPythonと一致した。元のSystemVerilogとの直接照合は128×128まで完了した。256×256はIcarus Verilogのコンパイルが540秒の上限に達した。
- 1×1、3×5、4×4、5×7、8×8では、温度ごとに1スイープの設定で冷却完了、途中停止、再開、再スタート、設定変更、動作中の設定拒否を検証した。CPU従来方式、CPUタイル方式、PLE 1／2／4／8 PEで、各構成あたり計623スナップショットが一致した。
- 1×9と5×7を3×3タイルで処理し、CPUタイル方式とPLE 8 PEでそれぞれ73、151スナップショットが一致した。1×9を1×4タイルで処理した温度ごと2スイープの試験では、CPUタイル方式とPLE 1 PEの105スナップショットが一致した。RTL既定値の温度ごと64スイープでも4×4の2,124スナップショットと5×7の2,181スナップショットがCPUタイル方式とPLE 8 PEで一致した。
- Rustランタイムの3試験、SV2Rust機能回帰と拒否14件・GPIO検査、PLE回帰8件が合格。SNNはIcarusとRustの900,009エッジの照合に加え、CPU_V1＋PLEの128ニューロンのパイロット3件、および100,000ニューロンのストリーミング8構成を検証した。

## 変更ファイル

| 対象 | ファイル |
| --- | --- |
| SV2Rustコンパイラ | [sv2rust.py](../SV2Rust/sv2rust.py)、[ple/compiler/tile.py](../SV2Rust/ple/compiler/tile.py)、[ple/compiler/backend.py](../SV2Rust/ple/compiler/backend.py) |
| Rustランタイム | [ple/runtime/tile.rs](../SV2Rust/ple/runtime/tile.rs)、[ple/runtime/tile_ple.rs](../SV2Rust/ple/runtime/tile_ple.rs)、[ple/runtime/mmio.rs](../SV2Rust/ple/runtime/mmio.rs) |
| イジングモデルのタイル実行 | [tile.rs](../user_rtl/ising_anneal_matrix/tile.rs)、[tile_site.sv](../user_rtl/ising_anneal_matrix/tile_site.sv) |
| ベンチマークと検証 | [benchmark.py](../SV2Rust/benchmark.py)、[ple/benchmark/tune.py](../SV2Rust/ple/benchmark/tune.py)、[ple/benchmark/ising.py](../SV2Rust/ple/benchmark/ising.py)、[tile_ising.py](../SV2Rust/ple/benchmark/tile_ising.py)、[tile_firmware.rs](../SV2Rust/ple/benchmark/tile_firmware.rs)、[tile_profile.svh](../SV2Rust/ple/benchmark/tile_profile.svh)、[tile_test.rs](../SV2Rust/ple/runtime/tile_test.rs)、[ple/test_regression.py](../SV2Rust/ple/test_regression.py) |
| ドキュメント | [SV2Rust/README.md](../SV2Rust/README.md)、この報告書、[集計CSV](ising-tile-measurements.csv) |

## 再実行

リポジトリ直下から実行する。Python 3、Yosys、Icarus Verilog、Verilator、RV32IM Rustターゲット、RISC-V binutilsを使用する。`--work` に生成Rust、ファームウェア、照合トレース、集計CSVを出力する。

```sh
work=$(mktemp -d "$PWD/tmp/ising-tile.XXXXXX")
python3 -B SV2Rust/ple/benchmark/tile_ising.py --work "$work/perf" --sizes 4 8 16 32 64 128
python3 -B SV2Rust/ple/benchmark/tile_ising.py --work "$work/large" \
  --sim-dir "$work/perf/sim" --sizes 256 --modes cpu-tile ple1 ple2 ple4 ple8 --timeout 900
python3 -B SV2Rust/ple/benchmark/tile_ising.py --work "$work/odd" \
  --sim-dir "$work/perf/sim" --sizes 1x1 3x5 5x7 4 8 --verify
python3 -B SV2Rust/ple/benchmark/tile_ising.py --work "$work/dwell64" \
  --sim-dir "$work/perf/sim" --sizes 4 5x7 --verify --dwell 64 --modes cpu-tile ple8 --timeout 600
python3 -B SV2Rust/ple/benchmark/tile_ising.py --work "$work/odd-tile" \
  --sim-dir "$work/perf/sim" --sizes 1x9 5x7 --tile 3x3 --verify --modes cpu-tile ple8
python3 -B SV2Rust/ple/benchmark/tile_ising.py --work "$work/line" \
  --sim-dir "$work/perf/sim" --sizes 1x9 --tile 1x4 --verify --dwell 2 --modes cpu-tile ple1
python3 -B SV2Rust/ple/benchmark/tile_ising.py --work "$work/ref128" \
  --sim-dir "$work/perf/sim" --sizes 128 --sv-max 16384 --modes ple8 --timeout 900
python3 -B SV2Rust/ple/benchmark/tile_ising.py --work "$work/baseline64" \
  --sim-dir "$work/perf/sim" --sizes 64 --baseline-max 4096 --modes conventional --timeout 120
rustc --edition=2021 --test SV2Rust/ple/runtime/tile_test.rs -o "$work/tile-test"
"$work/tile-test"
TMPDIR="$work" python3 -B SV2Rust/test.py
TMPDIR="$work" python3 -B SV2Rust/ple/test_regression.py -v
python3 -B user_rtl/spiking_neural_network/evaluate.py --work "$work/snn-sv" --check-only
python3 -B user_rtl/spiking_neural_network/evaluate_stream.py --work "$work/snn-stream" \
  --group memory --sweeps 1
```

全展開の命令行数は次の診断で再計算できる。

```sh
TMPDIR="$work" PYTHONPATH=SV2Rust/ple/benchmark python3 -B - <<'PY'
from pathlib import Path
from tempfile import TemporaryDirectory
from ising import SOURCE, TOP
from tune import PleModel, elaborate

for side in (4, 8, 16):
    with TemporaryDirectory() as work:
        params = dict(ROWS=side, COLS=side, SWEEPS_PER_TEMP=1)
        module = elaborate(SOURCE, TOP, params, Path(work))
    for pe in (1, 2, 4, 8):
        model = PleModel(module, code_depth=65536, state_depth=65536, lanes=pe)
        assert model.lanes == pe and not model.fallback
        print(side, pe, len(model.code) // pe)
PY
```
