# PSC-ChronoFabric の評価結果

| 評価 | 実行環境 |
| --- | --- |
| [Tang Mega 138K の回路別性能](tang138k-sv-performance.md) | DDR3 版 8 PE。一般 SV、連続推論、10 万ニューロンの SNN、Ising の冷却とタイル測定。[全 158 本の分類](tang138k-sources.csv) |
| [Tang138KのSNN性能低下の原因とRTL改善](tang138k-snn-bottleneck.md) | 旧版と現行版のPLE・キャッシュを交差比較。実行波形、AXIとDDR3の待ち時間、低遅延メモリでの検証、改善前後の性能と配置配線 |
| [改善前のTang138Kの一般SVとスパイキングニューラルネットワーク](tang138k-sv-snn-performance.md) | 80 MHzのPLEとAHBバスモデル。一般SVの1・8 PE比較、10万ニューロンの全状態照合と発火分布別の性能、CPU_V1での除算回路の応答時間 |
| [README掲載SVの再実行](readme-sv-regression.md) | CPU_V1・PLE 8 PEのRTLシミュレーション。チップ実行例、全結合ニューラルネット、SNN、イジング、汎用DMA、モーター、一般回路 |
| [10 万ニューロンの SNN のストリーミング実行](snn-streaming-performance.md) | `PSC_ONE_Chip_sim` の CPU_V1・SDRAM 版 PLE 8 PE。状態常駐、発火率別の性能、他の 21 回路の回帰、Gowin の資源評価 |
| [SNN の従来のタイル処理](spiking-neural-network-performance.md) | `PSC_ONE_Chip_sim` の CPU_V1・SDRAM 版 PLE 8 PE。CPU がタイルごとに状態を転送する構成 |
| [Phase 4B の VLIW 性能](#ple-vliw) | CPU_V1 と内部メモリ版 PLE の RTL シミュレーション |
| [Tang Nano 20K の合成・配置配線](#tang-nano-20k) | Gowin EDA の資源集計と静的タイミング解析 |
| [外部クロックと GPIO の検証](#gpio-counter) | CPU_V1 を搭載したチップの RTL シミュレーション |
| [Rust 版 PSC-OS の FAT32 一覧表示](#fat32-ls) | Tang Nano 20K の実機 |
| [CPU_V1 上での回路ごとの性能](../SV2Rust/results/benchmark.md) | CPU_V1 単体の RTL シミュレーション |
| [ホスト上でのシミュレータ比較](../SV2Rust/practical/README.md) | Icarus Verilog、Verilator、生成 Rust のホスト実行 |

<a name="ple-vliw"></a>

## Phase 4B の VLIW 性能

現行ツリーでは CPU_V1 単体と内部メモリ版の PLE 8 PE を再測定した。各構成とも 4,096 tick の全出力と全論理状態が Icarus Verilog と一致した。平均は先頭 256 tick を除いた 3,840 tick の CPU クロック数。 [再測定 JSON](../report/ple8_simulation/readme-rerun/phase4b.json)

| 軸数 | RV32IM | VLIW 8 PE | CPU 比 |
| ---: | ---: | ---: | ---: |
| 4 | 1,766.02 | 240 | 7.36 倍 |
| 8 | 4,040.59 | 401 | 10.08 倍 |
| 16 | 9,919.17 | 768 | 12.92 倍 |
| 32 | 18,987.60 | 1,606 | 11.82 倍 |

32 軸の PLE 稼働は 590 クロック、CPU 側の付帯処理は 1,016 クロックだった。

### 2026-12-14 の測定

2026-12-14 の測定では、同じモーター制御回路を RV32IM と 1・2・4・8 PE の VLIW で実行した。軸数ごとに同じ入力列を与え、元の SystemVerilog を実行した Icarus Verilog と、4,096 tick の全出力および全論理状態を照合した。すべて一致した。先頭の 256 tick は初期化や過電流などを含むため、性能の集計には残る 3,840 tick を使った。測定区間には CPU が入力を渡して出力を受け取る処理が含まれる。起動時の命令転送は集計から外した。 [評価対象の RTL](../user_rtl/motor_control/motor_control_soc.sv)

| 軸数 | RV32IM | VLIW 1 PE | VLIW 2 PE | VLIW 4 PE | VLIW 8 PE |
| ---: | ---: | ---: | ---: | ---: | ---: |
| 4 | 1,766.02 | 712 | 417 | 271 | 199 |
| 8 | 4,040.59 | 1,382 | 787 | 490 | 345 |
| 16 | 9,919.17 | 2,652 | 1,521 | 962 | 694 |
| 32 | 18,987.60 | 5,454 | 3,230 | 2,135 | 1,589 |

棒は CPU 単体（RV32IM）、折れ線は内部メモリ版の VLIW 8 PE。

```mermaid
---
config:
  xyChart:
    width: 600
    height: 430
---
xychart-beta
    title "Phase 4B のモーター軸数別の処理時間"
    x-axis "モーター軸数" ["4", "8", "16", "32"]
    y-axis "平均 CPU クロック/tick" 0 --> 20000
    bar [1766.02, 4040.59, 9919.17, 18987.60]
    line [199, 345, 694, 1589]
```

単位は平均 CPU クロック/tick。32 軸・8 PE では最大 8 演算を同時に実行し、PE の算術・論理演算の平均稼働率は 78.24% だった。1,589 クロックのうち PLE の稼働が 590 クロック、CPU 側の付帯処理が 999 クロックで、RV32IM に対して 11.95 倍の処理量だった。1 GHz を仮定した全軸同時更新の換算値は約 629.3 kHz。8 PE 版の実機周波数と更新性能は未測定。

<a name="vliw-format"></a>

### 命令形式と発行タイミング

- 1 スロットは 64 ビット。1・2・4・8 PE の命令幅は 64・128・256・512 ビットで、命令行の形式タグは別に保持する。未使用のスロットには NOP を入れる。
- コンパイラはデータ依存関係と状態 RAM のバンク割り当てから、演算を発行する命令行とスロットを決める。PLE では F（命令取得）、P（オペランドの準備）、E（演算・書き戻し）の 3 段で処理する。
- 同じ状態 RAM バンクへの要求が重なった場合は P 段で分割する。演算結果は全グループがそろってから書き戻し、後続の命令は転送経路から結果を受け取れる。通常の状態読み出しは更新前の面を参照し、tick の END で次状態の面を公開する。

[スケジューラ](../SV2Rust/ple/compiler/schedule.py) · [PLE の RTL](../hardware/rtl/accelerator/ple/src/ple.sv)

<a name="vliw-reproduction"></a>

### 再測定と命令の検証

リポジトリのルートで実行する。最初のコマンドは Phase 4B の測定と参照照合を実行し、各構成の `result.json` を生成する。記録済みの比較値を使う CSV 集計は別工程。測定には [SV2Rust のツールチェーン](../SV2Rust/README.md) と sv2v が必要。

```sh
mkdir -p tmp
work=$(mktemp -d "$PWD/tmp/phase4b.XXXXXX")
PYTHONPATH=SV2Rust/ple/benchmark:SV2Rust python3 -B - "$work/measure" <<'PY'
from pathlib import Path
import sys

from phase4b import measure

measure(Path(sys.argv[1]))
PY
```

同一バンクへのアクセス調停、書き戻しの結果転送、状態面の切り替えは、以下の命令単体試験でも確認できる。 [試験の RTL](../SV2Rust/ple/benchmark/vliw.sv)

```sh
mkdir -p tmp
iverilog -g2012 -s vliw -o tmp/ple-vliw \
    hardware/rtl/accelerator/ple/src/*.sv SV2Rust/ple/benchmark/vliw.sv
vvp tmp/ple-vliw
```

<a name="tang-nano-20k"></a>

## Tang Nano 20K の合成・配置配線

| 評価構成 | CPU クロック制約 | 静的タイミング解析の Fmax | 結果 |
| --- | ---: | ---: | --- |
| SDRAM 版 2 PE・命令取得とシフタの高速化後（2026-12-17） | 60 MHz | 60.267 MHz | `cpu_clk` のセットアップ・ホールド違反はいずれも 0 件 |
| SDRAM 版 2 PE（2026-12-15） | 60 MHz | 60.264 MHz | `cpu_clk` のセットアップ・ホールド違反はいずれも 0 件 |
| 内部メモリ版 1 PE（2026-12-14） | 81 MHz | 48.611 MHz | 最悪セットアップスラック −8.226 ns |

旧 1 PE 版は CPU_V1 と SD ブートを含み、命令と状態の深さは各 512、NPU・LPU・I2S 受信・PFE を除外した構成。配置配線後の使用量は Logic 17,420 / 20,736、BSRAM 45 / 46。旧内部メモリ版の 2 PE 試作（512 命令行）は合成時に SoC 全体の Logic が 73,824 / 20,736 となり、容量上限を超えた。各行の Fmax は EDA の解析値で、どちらも PLE 実機性能は未測定。

<a name="ple-sdram"></a>

### SDRAM 版の構成と検証

SoC の `PLE_PE_COUNT` は PLE 1 基あたりの PE 数。SoC の既定は 8 PE。Tang Nano 20K 向けトップは合成時に 1 PE、cocotb 用ビルド（`COCOTB_SIM`）で 8 PE を既定とする。RTL は 1・2・4・8 PE に対応する。`PLE_SDRAM=1` では命令、状態の 2 面、一時レジスタ、入出力データをキャッシュ経由で SDRAM に置く。命令は **1,024 行**、状態は **各面 512 ワード**。1 行に PE 数分の 64 ビットスロットがあり、8 PE の命令本体は 64 KiB。ローカルRAM版の既定は 512 命令行。 [SoC の設定](../hardware/rtl/soc/soc_top/PSC_ONE_SOC.v) · [SDRAM 版の RTL](../hardware/rtl/accelerator/ple/src/ple_sdram.sv)

Tang Nano 20K 向けトップの既定容量は I-Cache 8 KiB、D-Cache 4 KiB、PLE 専用キャッシュ 8 KiB。`COCOTB_SIM` では PLE 専用キャッシュの既定容量を 64 KiB にして、8 PE でバンクに分ける。異なるバンクの PE 要求は並列処理し、同じバンクの要求は調停する。PLE の専用ラインポートは既存の AXI ブリッジを CPU の I/D キャッシュと共有し、CSR `0x7f0` の `cpu_cache_wb` で PLE キャッシュと D-Cache を順に書き戻す。 [ボードトップ](../hardware/rtl/tang20k/top/PSC_ONE_Chip.v) · [バンク化キャッシュの評価](ple-banked-cache-performance.md) · [PSC-OS Rust のキャッシュ保守](../software/os_rust/src/drivers/cache.rs)

実行 PE 幅は、搭載数以内の 1・2・4・8 PE から指定できる。VLIW の命令行は搭載数に合わせ、使わないスロットを NOP で埋める。SV2Rust の AUTO は、対象の測定プロファイルから回路ごとの実行方式を変換時に選ぶ。 [CPU・実行 PE 幅の比較](sv2rust-auto-performance.md) · [以前のキャッシュ容量別の測定（1 PE）](ple-cache-performance.md) · [以前のキャッシュ容量別の測定（8 PE）](ple-cache-performance-8pe.md)

```mermaid
flowchart LR
    CPU[CPU_V1] -->|32-bit MMIO| PLE[PLE 1・2・4・8 PE]
    PLE --> Cache[PLE 専用キャッシュ]
    CPU --> CPUCache[CPU 命令・データキャッシュ]
    Cache --> AXI[AXI ブリッジ]
    CPUCache --> AXI
    AXI --> SDRAM["SDRAM<br/>命令 1,024 行・形式タグ 1,024 語<br/>現状態・次状態・初期値 各 512 語<br/>一時値・入力・出力"]
```

PLE 専用領域は `0x0012_0000` から `0x0013_2bff` までの 75 KiB。Rust 版 PSC-OS の TFLite アリーナとモデル格納領域の間に確保している。キャッシュ消去時はこの全域の汚れたラインを書き戻す。 [PLE 専用キャッシュの RTL](../hardware/rtl/accelerator/ple/src/ple_cache.sv) · [Rust 版 PSC-OS のメモリ配置](../software/os_rust/src/board/psc_one/memory.ld)

実キャッシュと外部メモリの応答モデルを使った RTL 試験では、1・2・4・8 PE と 1-way・2-way の全 8 構成で、状態面の切り替え、VECTOR・PAIR・VLIW、異常番地の扱い、キャッシュの書き戻しを検証する。命令行 511 から 512 をまたぐ実行、最終行 1,023、範囲外の 1,024 も検査する。 [SDRAM 版の試験](../hardware/rtl/accelerator/ple/tb/sdram_test.sv)

命令の読み出しでは1本の32バイトキャッシュラインから最大4スロットを取り込む。8 PEのVLIW行は最大2回のライン読み出しで取得し、形式タグの取得は1回。隣接する状態ワードを使うVECTORでも、現在状態と初期値をグループ単位で取り込む。命令が参照するオペランドだけを読み、PLEによるストアで無効化するレジスタキャッシュは書き込み先のラインに限る。 [SDRAM 版のRTL](../hardware/rtl/accelerator/ple/src/ple_sdram.sv) · [共有キャッシュ](../hardware/rtl/soc/cache/src/cache_dma_controller_io.sv)

SDRAM 版のシフト系命令は、シフタの入力整列とシフト本体の間をレジスタで区切る。シフト系演算を発行するたびに 1 クロックを加え、入力選択から演算結果までの組み合わせ経路を短くする。各 PE の `MUL16` は両入力の下位 16 ビットから 32 ビットの積を求める。 [PE の演算器](../hardware/rtl/accelerator/ple/src/ple_pe.sv)

2026-12-17 に SDRAM 8 PE の共有 D-Cache 構成で行った RTL 最適化前後の比較では、880 段 VECTOR は 5,817 から 3,171 クロック/tick、32 軸 VLIW は平均 129,326 から 89,754 クロック/tick に短縮した。32 軸 VLIW の命令行数は 586 行で、同じ SDRAM 構成の RV32IM は平均 31,124 クロック/tick だった。I/D キャッシュを 8/4 KiB に揃えた PLE 専用キャッシュの評価では、880 段 VECTOR は 8・16・64 KiB のいずれでも 1,763 クロック/tick だった。FPGA 実機の更新周波数は未測定。 [880 段連鎖のキャッシュ容量別結果](ple-cache-performance-8pe.md#880-段連鎖)

<a name="gpio-counter"></a>

## 外部クロックと GPIO の検証

2026-12-15 のチップ RTL シミュレーションでは、CPU_V1 を 100 MHz で動かした。SoC は外部の `PLE_CLK` を同期し、立ち上がりを数える。CPU 上の Rust プログラムはそのカウントを待って仮想回路を 1 tick 進め、結果を GPIO に書く。カウンターの入力はファームウェア内の固定列で、初回に同期リセットし、全 32 tick で `en=1` とした。

`PLE_CLK` の周期が 20 µs のとき、GPIO の出力は 0 から 31 まで順に変化し、元の SystemVerilog の 32 出力と一致した。立ち上がりから GPIO 更新までのシミュレーション上の遅延は 0.50～1.27 µs だった。 [チップのテストベンチ](../hardware/sim/cocotb_tb/cpu/sv2rust_chip.py)

| 回路 | 試した周期 | 換算周波数 | 判定 |
| --- | ---: | ---: | --- |
| 8 ビットカウンター | 2,006 ns | 498.504 kHz | 32 tick の全出力が一致し、期限内 |
| 8 ビットカウンター | 2,005 ns | 498.753 kHz | 2 回目の立ち上がりまでに初回の GPIO 出力を観測できず |
| 4 レーン画像処理 | 46,093 ns | 21.696 kHz | 8 tick の全出力が一致し、期限内 |
| 4 レーン画像処理 | 45,702 ns | 21.881 kHz | tick 1 で出力期限を超過 |

画像処理はシード 473 の入力列で初回を同期リセットとし、`out_valid` と全 4 レーンの `rgb_out` を照合した。期限判定には初回のリセット出力も含めた。表は所定の入力列と開始位相での試験結果。実機での最大更新周波数は未測定。

<a name="gpio-reproduction"></a>

### GPIO 試験の再実行

リポジトリのルートで実行する。計測時と同じ CPU 単独の構成にするため `ENABLE_PLE=0` を指定する。期限超過を再現するには、カウンターの周期を `2005`、画像処理の周期を `45702` に変更する。

```sh
make -C hardware/sim -f Makefile.psc_fpga simulate_FPGA SV_FILE=counter \
    ENABLE_PLE=0 TICKS=32 PLE_CLK_PERIOD_NS=2006
make -C hardware/sim -f Makefile.psc_fpga simulate_FPGA SV_FILE=image_processor \
    ENABLE_PLE=0 TICKS=8 PLE_CLK_PERIOD_NS=46093
```

チップの波形は `hardware/sim/wave/PSC_ONE_Chip_test.fst` に出力される。GTKWave で `PSC_ONE_Chip_sim` の `PLE_CLK` と `PLE_GPIO` を表示すると、外部クロックと結果出力の時刻を確認できる。 [Makefile の使い方](../hardware/sim/Makefile.psc_fpga)

<a name="fat32-ls"></a>

## Rust 版 PSC-OS の FAT32 一覧表示

2026-12-15 に Tang Nano 20K 実機で、試験版 `test_1.8.2` の `fat32_ls` が正常動作したと報告された。Rust 版 PSC-OS のシェルでこのコマンドを実行すると、SD カードの FAT32 ボリュームのファイル一覧が表示される。 [Rust 版 PSC-OS のビルドと起動](../software/os_rust/README.md) · [シェルの実装](../software/os_rust/src/shell/shell.rs)
