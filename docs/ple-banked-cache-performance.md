# CPU 単体と PLE 1・2・4・8 PE の性能比較

2026-12-17。単位は平均 CPU クロック/tick。全構成で CPU_V1 の I-Cache 8 KiB、D-Cache 4 KiB と同じ AXI メモリモデルを使った。元の SystemVerilog を Icarus Verilog で実行し、CPU_V1 と PLE は Verilator で実行した。入力設定から出力取得までを集計し、初回の命令転送と出力ログは集計区間の外に置いた。

## CPU 単体と PE 数の比較

同一入力の 512 tick のうち、先頭 256 tick を除いた平均。64 KiB はキャッシュ全体の容量。PE 数を増やすと同じ容量を複数バンクに分ける。

| 軸数 | CPU 単体（RV32IM） | **1 PE・8 KiB** | **1 PE・64 KiB** | 2 PE・64 KiB | 4 PE・64 KiB | 8 PE・64 KiB |
|---:|---:|---:|---:|---:|---:|---:|
| 4 | **2,840.27** | **18,668.50** | **16,792.50** | 3,808.50 | 2,312.50 | **1,552.50** |
| 8 | 6,798.78 | 容量超過 | 容量超過 | 7,527.72 | 4,518.72 | **2,983.72** |
| 16 | 19,593.41 | 容量超過 | 容量超過 | 容量超過 | 8,758.23 | **5,793.23** |
| 32 | 37,200.09 | 容量超過 | 容量超過 | 容量超過 | 容量超過 | **11,508.45** |

Tang Nano 20K の 1 PE・8 KiB 構成では、4 軸の CPU 単体が 6.57 倍高速だった。SDRAM 版の命令容量は 1,024 行。1 PE は 4 軸に 596 行、8 軸に 1,192 行を使う。2 PE の 16 軸は 1,134 行、4 PE の 32 軸は 1,132 行を使う。CPU 単体の 512 tick の値は既存の比較記録から採った。 [CPU 単体の CSV](ple-cache-performance-8pe-motor.csv) · [命令行数](../report/20261214_Motor_Control_Scaling.csv)

## 8 PE の変更前後と Phase 4B

同一入力の 4,096 tick のうち、先頭 256 tick を除いた 3,840 tick の平均。変更前後の SDRAM 版は PLE キャッシュ 64 KiB。

| 軸数 | CPU 単体（RV32IM） | 8 PE 変更前 | 8 PE 変更後 | CPU 単体比の高速化 | Phase 4B 内部 RAM・8 PE |
|---:|---:|---:|---:|---:|---:|
| 4 | 2,829.95 | 6,691.55 | **1,554.05** | **1.82 倍** | 199 |
| 8 | 6,791.05 | 13,518.41 | **2,983.41** | **2.28 倍** | 345 |
| 16 | 19,541.22 | 27,304.19 | **5,793.69** | **3.37 倍** | 694 |
| 32 | 37,140.94 | 52,924.24 | **11,505.24** | **3.23 倍** | 1,589 |

棒はバンク化前、折れ線はバンク化後の SDRAM 版 8 PE。

```mermaid
---
config:
  xyChart:
    width: 600
    height: 430
---
xychart-beta
    title "SDRAM 版 8 PE のバンク化前後"
    x-axis "モーター軸数" ["4", "8", "16", "32"]
    y-axis "平均 CPU クロック/tick" 0 --> 60000
    bar [6691.55, 13518.41, 27304.19, 52924.24]
    line [1554.05, 2983.41, 5793.69, 11505.24]
```

32 軸の 8 PE では、変更前の SDRAM 版よりクロック数が 78.26% 減少した。Phase 4B の内部 RAM 版と比べると 7.24 倍のクロック数を要する。変更前の RTL で内部 RAM 版を再測定したところ、1,606 クロック/tick で、PLE の稼働は Phase 4B と同じ 590 クロックだった。変更後の 32 軸で CPU クロックを 1 GHz と仮定した更新率は約 86.9 kHz。 [Phase 4B の条件](evaluation.md#ple-vliw)

| 32 軸・8 PE の SDRAM 版内訳 | 変更前 | 変更後 |
|---|---:|---:|
| 命令と形式タグの取得 | 19,791 | 1,756 |
| オペランドと状態の読み出し・結果の書き込み | 28,135 | 4,850 |
| デコード・演算・完了処理など | 2,184 | 2,184 |
| PLE 稼働の合計 | 50,110 | 8,790 |
| CPU 側の付帯処理 | 2,814.24 | 2,715.24 |

各アドレスを一つのバンクに割り当て、異なるバンクへのアクセスは並列に処理する。VLIW の全スロットが入力を読み終えてから結果を書き込む。命令とデータが同じキャッシュ位置を使う頻度を下げるため、アドレスのタグをインデックスにも反映した。32 軸・64 KiB の集計区間では、PLE 稼働中の AXI ライン読み出しが平均 320 回/tick から 0 回になった。 [キャッシュ RTL](../hardware/rtl/accelerator/ple/src/ple_cache.sv) · [VLIW 実行 RTL](../hardware/rtl/accelerator/ple/src/ple_sdram.sv) · [CPU_V1 の接続](../hardware/rtl/soc/cpu_v1/src/PSC_ONE_RV32_core.v)

## 8 PE のキャッシュ容量

512 tick のうち先頭 256 tick を除いた平均。

| 軸数 | CPU 単体 | PLE 8 KiB | PLE 16 KiB | PLE 64 KiB |
|---:|---:|---:|---:|---:|
| 4 | 2,840.27 | 2,770.50 | 1,938.00 | 1,552.50 |
| 8 | 6,798.78 | 6,825.72 | 4,051.72 | 2,983.72 |
| 16 | 19,593.41 | 17,624.23 | 11,170.23 | 5,793.23 |
| 32 | 37,200.09 | 33,060.95 | 30,754.45 | 11,508.45 |

```mermaid
---
config:
  xyChart:
    width: 600
    height: 430
---
xychart-beta
    title "32 軸モーター制御・8 PE の専用キャッシュ容量比較"
    x-axis ["CPU 単体", "8 KiB", "16 KiB", "64 KiB"]
    y-axis "平均 CPU クロック/tick" 0 --> 40000
    bar [37200.09, 33060.95, 30754.45, 11508.45]
```

880 段連鎖の VECTOR は全 33 tick の出力が一致した。先頭のリセットを除く平均は CPU 単体 99,105 クロック/tick、8 PE・64 KiB は 656 クロック/tick。変更前の同構成は 1,763 クロック/tick。 [変更前の VECTOR 測定](ple-cache-performance-8pe.md#880-段連鎖)

## Tang Nano 20K と機能検証

| 構成 | Logic | BSRAM | CPU Fmax（静的タイミング解析） | Setup / Hold 違反 |
|---|---:|---:|---:|---:|
| SD ブート版・1 PE・8 KiB | 17,432 / 20,736 | 43 / 46 | 60.172 MHz | 0 / 0 |

Gowin の 60 MHz 制約で合成と配置配線が完了した。Tang Nano 20K は従来の 1 PE・単一ポートキャッシュを使用する。8 PE の配置配線と、両構成の実機性能は未測定。

- 8 PE・64 KiB の全 4 軸数で、4,096 tick の全出力と全論理状態が Icarus Verilog と一致した。32 軸では 188,416 出力語と 1,048,576 状態語を照合した。
- 512 tick の評価でも 2・4・8 PE の全出力・全論理状態が一致した。1 PE では全出力と、CSR 書き戻し後の状態・初期値を照合した。4,096 tick の SDRAM 変更前と CPU 単体の比較では全出力を照合し、32 軸・8 PE の変更前は全論理状態も別途照合した。
- 新しいバンク化キャッシュの単体試験は 2・4・8 PE、既存の共有 D-Cache 経由の SDRAM 試験は 1・2・4・8 PE × 1-way・2-way の全条件が通過した。 [新規試験](../hardware/rtl/accelerator/ple/tb/banked_cache.sv) · [既存試験](../hardware/rtl/accelerator/ple/tb/sdram_test.sv)

## 再実行

測定スクリプトを保存したワークスペースのリポジトリ直下で実行する。各行の引数は PE 数、照合 tick 数、PLE キャッシュ KiB、軸数の順。

```sh
work=$(mktemp -d "$PWD/tmp/ple-banked-bench.XXXXXX")
cp tmp/ple-per-pe.wZekOH/bench.py "$work/bench.py"
python3 -B "$work/bench.py" 8 4096 64 4 8 16 32
python3 -B "$work/bench.py" 1 512 8 4
python3 -B "$work/bench.py" 1 512 64 4
python3 -B "$work/bench.py" 2 512 64 4 8
python3 -B "$work/bench.py" 4 512 64 4 8 16
for size in 8 16 64; do
    python3 -B "$work/bench.py" 8 512 "$size" 4 8 16 32
done
```

```sh
work=$(mktemp -d "$PWD/tmp/ple-banked-test.XXXXXX")
ple=hardware/rtl/accelerator/ple
for pe in 2 4 8; do
    iverilog -g2012 -s banked_cache -Pbanked_cache.PE_COUNT="$pe" \
        -o "$work/banked-$pe" "$ple/src/ple_cache.sv" "$ple/tb/banked_cache.sv"
    vvp "$work/banked-$pe"
done
```
