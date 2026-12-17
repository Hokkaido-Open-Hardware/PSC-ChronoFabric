# SV2Rust の CPU・実行 PE 幅の自動選択

同じ回路と入力列で CPU 単体と複数の実行 PE 幅を CPU_V1 RTL 上で測り、Icarus Verilog の参照出力と一致した候補の中から、SV2Rust が平均クロック数の最小値を選ぶ。**24 構成の有効な 306 条件がすべて参照と一致した。** 同値では少ない実行 PE 幅を選ぶ。CPU 単体は 0 PE として扱う。命令・状態容量を超える候補と未対応命令を使う候補は集計対象から外した。

以下の表は、AUTO 導入時に測定した 24 構成の記録。小型ニューラルネットの最適化後の数値、大型版の CPU 単体・1/2/4/8 PE の比較、PSC-OS 上の数値は、[ニューラルネット性能レポート](neural-network-performance.md)に掲載した。

搭載 PE 数と実行 PE 数を分け、SDRAM 版 PLE の幅レジスタで実行幅を設定する。VLIW の命令行は搭載数に合わせ、未使用スロットには NOP を入れる。VECTOR は実行幅に合わせて状態の処理グループを進める。AUTO は変換時に回路単位で一つの方式を選び、生成したコードを毎 tick 同じ方式で実行する。測定プロファイルは展開済み回路と対象のハードウェア設定に結び付けている。 [使用した計測プロファイル](../SV2Rust/ple/results/auto-sdram.json)

## 搭載構成ごとに AUTO が選んだ方式

単位は平均 CPU クロック/tick。I/D キャッシュは全構成で 8/4 KiB。1 PE 搭載は Tang Nano 20K と同じ専用 8 KiB。2・4・8 PE 搭載は専用 64 KiB のシミュレーション構成。通常回路は 512 tick の先頭 64 tick を除いて平均し、`sequence_fsm` は 1,657 tick の同じウォームアップを使った。モーター制御は Phase 4B の入力列の先頭 512 tick を与え、最初の 256 tick を集計から除いた。起動時の命令転送はすべての構成で集計区間外。

| SV 回路 | 1 PE 搭載・8 KiB | 2 PE 搭載・64 KiB | 4 PE 搭載・64 KiB | 8 PE 搭載・64 KiB |
|---|---:|---:|---:|---:|
| `alu` | CPU 141.91 | CPU 141.91 | CPU 141.91 | CPU 141.91 |
| `benchmark` | CPU 129.47 | CPU 129.47 | CPU 129.47 | CPU 129.47 |
| `comb` | CPU 96.62 | CPU 96.62 | CPU 96.62 | CPU 96.62 |
| `counter` | CPU 108.54 | CPU 108.54 | CPU 108.54 | CPU 108.54 |
| `edge_detector` | CPU 115.75 | CPU 115.75 | CPU 115.75 | CPU 115.75 |
| `fsm` | CPU 111.61 | CPU 111.61 | CPU 111.61 | CPU 111.61 |
| `half_add` | CPU 89.54 | CPU 89.54 | CPU 89.54 | CPU 89.54 |
| `image_processor` | CPU 4,462.63 | 2 PE 2,683.61 | 4 PE 1,654.61 | 8 PE 1,079.61 |
| `logic_gate` | CPU 92.62 | CPU 92.62 | CPU 92.62 | CPU 92.62 |
| `lut4` | CPU 91.62 | CPU 91.62 | CPU 91.62 | CPU 91.62 |
| `lut5` | CPU 79.62 | CPU 79.62 | CPU 79.62 | CPU 79.62 |
| `muldiv_pipe` | CPU 487.08 | CPU 487.08 | CPU 487.08 | CPU 487.08 |
| `mux` | CPU 91.54 | CPU 91.54 | CPU 91.54 | CPU 91.54 |
| `neural_network` | CPU 273.87 | CPU 273.87 | CPU 273.87 | CPU 273.87 |
| `parallel_counter` | CPU 243.19 | CPU 243.19 | CPU 243.19 | CPU 243.19 |
| `random_logic` | CPU 1,958.85 | CPU 1,958.85 | 4 PE 1,437.71 | 8 PE 1,079.71 |
| `sequence_fsm` | CPU 826.02 | CPU 826.02 | 4 PE 780.53 | 8 PE 664.53 |
| `sha256` | CPU 2,680.87 | CPU 2,680.87 | 4 PE 2,059.86 | 8 PE 1,507.86 |
| `shift_register` | CPU 99.54 | CPU 99.54 | CPU 99.54 | CPU 99.54 |
| `stream_signature` | 1 PE 1,529.62 | 2 PE 667.62 | 4 PE 539.62 | 8 PE 475.62 |
| モーター 4 軸 | CPU 2,775.96 | CPU 2,775.96 | 4 PE 2,323.15 | 8 PE 1,563.15 |
| モーター 8 軸 | CPU 6,911.49 | CPU 6,911.49 | 4 PE 4,518.87 | 8 PE 2,983.87 |
| モーター 16 軸 | CPU 19,530.49 | CPU 19,530.49 | 4 PE 8,787.08 | 8 PE 5,822.08 |
| モーター 32 軸 | CPU 37,597.73 | CPU 37,597.73 | CPU 37,597.73 | 8 PE 11,503.16 |

## 8 PE 搭載時の全候補

単位は平均 CPU クロック/tick。PE 列の幅は実際に処理に参加する数。**同じ 8 PE 搭載 RTL** で幅を切り替えた。表中の「—」は、命令容量超過または PLE に未対応の除算による候補なし。

| SV 回路 | CPU 単体 | 実行 1 PE | 実行 2 PE | 実行 4 PE | 実行 8 PE | AUTO |
|---|---:|---:|---:|---:|---:|---|
| `alu` | 141.91 | 819.71 | 512.71 | 363.79 | 356.71 | CPU |
| `benchmark` | 129.47 | 157.54 | 157.54 | 157.54 | 155.62 | CPU |
| `comb` | 96.62 | 354.62 | 277.62 | 253.62 | 253.62 | CPU |
| `counter` | 108.54 | 234.50 | 212.50 | 212.50 | 212.50 | CPU |
| `edge_detector` | 115.75 | 243.55 | 210.55 | 210.55 | 208.62 | CPU |
| `fsm` | 111.61 | 278.50 | 234.50 | 223.50 | 223.50 | CPU |
| `half_add` | 89.54 | 231.62 | 209.62 | 209.62 | 209.62 | CPU |
| `image_processor` | 4,462.63 | 5,278.61 | 2,806.61 | 1,643.61 | 1,079.61 | 8 PE |
| `logic_gate` | 92.62 | 261.62 | 224.62 | 206.62 | 205.62 | CPU |
| `lut4` | 91.62 | 197.54 | 197.54 | 197.54 | 197.54 | CPU |
| `lut5` | 79.62 | 182.54 | 182.54 | 182.54 | 182.54 | CPU |
| `muldiv_pipe` | 487.08 | — | — | — | — | CPU |
| `mux` | 91.54 | 387.62 | 321.62 | 321.62 | 321.62 | CPU |
| `neural_network` | 273.87 | 1,012.86 | 661.87 | 511.87 | 495.87 | CPU |
| `parallel_counter` | 243.19 | 654.62 | 429.62 | 318.62 | 282.62 | CPU |
| `random_logic` | 1,958.85 | 4,810.79 | 2,558.79 | 1,424.79 | 1,079.71 | 8 PE |
| `sequence_fsm` | 826.02 | 2,320.53 | 1,280.53 | 775.53 | 664.53 | 8 PE |
| `sha256` | 2,680.87 | 6,813.86 | 3,571.86 | 2,064.86 | 1,507.86 | 8 PE |
| `shift_register` | 99.54 | 246.55 | 224.55 | 224.55 | 224.55 | CPU |
| `stream_signature` | 33,056.96 | 920.54 | 664.54 | 536.54 | 475.62 | 8 PE |
| モーター 4 軸 | 2,775.96 | 7,113.65 | 3,859.65 | 2,308.65 | 1,563.15 | 8 PE |
| モーター 8 軸 | 6,911.49 | — | 7,647.87 | 4,477.87 | 2,983.87 | 8 PE |
| モーター 16 軸 | 19,530.49 | — | — | 8,631.93 | 5,822.08 | 8 PE |
| モーター 32 軸 | 37,597.73 | — | — | — | 11,503.16 | 8 PE |

8 PE 搭載時、通常の 20 回路のうち CPU 単体が 15 回路、8 PE が 5 回路で最速だった。モーター制御は 4・8・16・32 軸すべてで 8 PE が最速だった。Tang Nano 20K の 1 PE 構成では、通常回路で PLE を選んだのは `stream_signature` の 1 回路。モーター制御の全軸数では CPU 単体を選んだ。

```mermaid
---
config:
  themeCSS: "max-width: 530px !important;"
---
pie showData
    title AUTO の選択内訳（20 回路）
    "CPU 単体" : 15
    "PLE 8 PE" : 5
```

### SV 回路ごとのクロック/tick

8 PE・64 KiB 搭載時に AUTO が選んだ候補の測定値を示す。横軸の上限はグラフごとに異なる。

```mermaid
---
config:
  xyChart:
    width: 600
    height: 430
---
xychart-beta horizontal
    title "CPU 単体を選んだ通常回路"
    x-axis ["alu", "benchmark", "comb", "counter", "edge_detector", "fsm", "half_add", "logic_gate", "lut4", "lut5", "muldiv_pipe", "mux", "neural_network", "parallel_counter", "shift_register"]
    y-axis "平均 CPU クロック/tick" 0 --> 500
    bar [141.91, 129.47, 96.62, 108.54, 115.75, 111.61, 89.54, 92.62, 91.62, 79.62, 487.08, 91.54, 273.87, 243.19, 99.54]
```

```mermaid
---
config:
  xyChart:
    width: 600
    height: 430
---
xychart-beta horizontal
    title "8 PE を選んだ通常回路"
    x-axis ["image_processor", "random_logic", "sequence_fsm", "sha256", "stream_signature"]
    y-axis "平均 CPU クロック/tick" 0 --> 1600
    bar [1079.61, 1079.71, 664.53, 1507.86, 475.62]
```

```mermaid
---
config:
  xyChart:
    width: 600
    height: 430
---
xychart-beta horizontal
    title "モーター制御（全構成で実行 8 PE）"
    x-axis ["モーター 4 軸", "モーター 8 軸", "モーター 16 軸", "モーター 32 軸"]
    y-axis "平均 CPU クロック/tick" 0 --> 12000
    bar [1563.15, 2983.87, 5822.08, 11503.16]
```

## 機能検証

| 試験 | 結果 |
|---|---|
| 全 24 構成の CPU・PLE 比較 | 306 条件すべてで Icarus Verilog と全出力一致 |
| AUTO の生成コード | 24 回路 × 4 搭載構成の全 96 件で、選択した Rust コードが照合済み候補と一致 |
| チップ全体・8 PE 搭載 | AUTO が生成した 20 回路 × 32 tick の全 832 GPIO 出力語が一致 |
| SDRAM PLE 単体 | 1・2・4・8 PE × 1-way・2-way の 8 条件で合格。実行幅ごとの VECTOR の状態、設定の範囲、無効スロット、リセット復帰を検査 |
| SV2Rust コンパイラ・MMIO | 7 件合格。プロファイル由来の 2/8 PE 生成、同値での幅選択、対象不一致時の CPU 選択を含む |
| RV32I 専用ベンチ | Icarus と Verilator のチェックサムが一致（`7a6da564`） |
| PSC_SDCard・SPI 専用ベンチ | Icarus と Verilator のチェックサムが一致（`e941da72`） |

`user_rtl/` の 26 個の `.sv` を、通常回路 20、モーター制御、RV32I と PSC_SDCard の専用ベンチで網羅した。RV32I と PSC_SDCard は専用ベンチで検証し、SV2Rust の自動選択には含めていない。実機性能は未測定。

Tang Nano 20K の 1 PE・8 KiB 構成は、変更後 RTL の作業コピーで合成・配置配線・ビットストリーム生成が完了した。Logic は 16,983 / 20,736、BSRAM は 43 / 46、CPU の静的タイミング解析値は 60.082 MHz。60 MHz 制約でセットアップ・ホールド違反はともに 0 件。8 PE の評価は RTL シミュレーションで行った。 [配置配線の資源集計](../tmp/sv2rust-auto.SBcPnj/PSC-ChronoFabric/impl/pnr/PSC-ChronoFabric.rpt.txt)

### PSC-OS（Rust）の ELF

PSC-OS Rust の RV32 版では、`elf_FPGA` と `sd_FPGA` が CPU 単体またはカーネルの PLE システムコールを使う ELF を生成できる。U モードの ELF はプログラムのロードと tick ごとの入出力をカーネルへ依頼する。カーネルは ELF 終了時に PLE を解放し、次のプログラムを入れる前に状態を初期化する。 [生成方法](../SV2Rust/README.md#psc-osrustのsdカードから実行する)

改修前の 1 PE シミュレーションでは、`counter` の CPU 版が全 32 出力と 10,000 tick の計測を通過した。当時の PLE 版 ELF は MMIO `0x1000b000` を直接読んだため U モードでページフォルトとなり、ELF ローダーが `Err(-11)` を返した。改修前の `stream_signature` の CPU 版 ELF は 32 tick で 55,548 バイトあり、当時の 32 KiB 上限を超えた。 [改修前の UART ログ](../tmp/sv2rust-pscos-auto.kBc6dJ/minimal/run/uart.log)

## 再実行

```sh
work=$(mktemp -d "$PWD/tmp/sv2rust-auto.XXXXXX")
python3 -B SV2Rust/ple/benchmark/tune.py --work "$work/matrix" --output "$work/profile.json" \
    --target 1:8 --target 2:64 --target 4:64 --target 8:64 --ticks 512 \
    --motor-axes 4 --motor-axes 8 --motor-axes 16 --motor-axes 32 \
    alu benchmark comb counter edge_detector fsm half_add image_processor logic_gate \
    lut4 lut5 muldiv_pipe mux neural_network parallel_counter random_logic sequence_fsm \
    sha256 shift_register stream_signature

make -C hardware/sim -f Makefile.psc_fpga simulate_FPGA SV_BACKEND=auto SV_FILE=image_processor
python3 -B SV2Rust/ple/test_regression.py -v
```

[SDRAM PLE 単体試験の再実行](../tmp/ple-1024-validation/再実行.md#命令形式とメモリ境界)
