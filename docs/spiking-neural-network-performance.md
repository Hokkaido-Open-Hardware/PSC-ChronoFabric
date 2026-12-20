# 10 万ニューロンのスパイキングニューラルネット性能

[Tang Mega 138K の DDR3 版](tang138k-sv-performance.md#スパイキングニューラルネットワーク)は 10 万ニューロンで平均 **21.712 ms/ステップ**、毎回全状態を回収すると **24.339 ms**。以下は CPU_V1 と SDRAM 版の記録。

現在の常駐実行では、更新区間が平均 2,732,657 CPU クロック／ステップになった。以下は CPU がタイルごとに状態を入出力する構成の測定。 [常駐ストリーミングの結果と測定区間](snn-streaming-performance.md)

CPU_V1 と SDRAM 版 PLE 8 PE を使い、10 万ニューロンを **平均 5,322,548 CPU クロック／ステップ**で更新した。改良前の 8 PE より **57.2% 短縮**し、今回の CPU_V1 単体に対して **2.02 倍**の処理速度だった。

## 回路と CPU 側の処理

回路は、前のステップの発火を隣へ伝える LIF（Leaky Integrate-and-Fire）リング。膜電位 7 ビットと発火 1 ビットをニューロンごとに 1 バイトで保持し、10 万個の状態に SDRAM を 100,000 B 使う。1 回の PLE 起動は 32 ニューロン分で、1 ステップは 3,125 回の起動に相当する。 [クロック付き参照 SV](../user_rtl/spiking_neural_network/spiking_neural_network.sv) · [PLE タイルの SV](../user_rtl/spiking_neural_network/spiking_neural_network_ple.sv)

CPU は前のタイルの出力を回収し、次のタイルを起動してから、前のタイルの状態保存とチェックサム・発火数の集計を行う。タイル境界とリングの折り返しでは更新前の発火を渡す。PLE の命令ロードは通常の MMIO を使用する。 [CPU 側のスケジュール](../user_rtl/spiking_neural_network/pipeline.rs)

## 測定結果

各行は 10 万ニューロンを 3 ステップ実行した平均。1 GHz は CPU クロック数を時間に換算するための仮定。

| 構成 | CPU クロック／ステップ | 1 GHz 換算 |
| --- | ---: | ---: |
| 改良前の CPU_V1 単体 | 13,959,240 | 13.96 ms |
| 改良前の PLE 8 PE | 12,444,350 | 12.44 ms |
| 改良後の CPU_V1 単体 | 10,773,744 | 10.77 ms |
| 改良後の PLE 8 PE・直列（同一ファームウェア比較） | 8,588,994 | 8.59 ms |
| 改良後の PLE 8 PE・パイプライン（同一ファームウェア比較） | 5,333,101 | 5.33 ms |
| 改良後の PLE 8 PE・パイプライン（既定） | **5,322,548** | **5.32 ms** |

直列とパイプラインを同じファームウェアにリンクし、ROM 上の選択用ワードだけを切り替えた比較では **37.9% 短縮**した。既定のパイプラインでは PLE の稼働が全体の約 **87%** を占め、その内訳で最も大きいのはオペランド取得の平均約 183 万クロック／ステップだった。

## 検証と適用範囲

- `PSC_ONE_Chip_sim` を Verilator 5.050 で実行した。CPU_V1 の I-Cache は 8 KiB、D-Cache は 4 KiB、PLE 専用キャッシュは 64 KiB。測定区間には入力の準備・転送、タイルの実行、状態の読み書き、チェックサムと発火数の集計を含む。ブート、PLE 命令の初回転送、計測後の出力は区間外。
- 参照 SV と生成 Rust の出力が、独立した Python モデルと 900,009 クロックにわたって一致した。チップシミュレーションでは、10 万ニューロンの各ステップのチェックサムと発火数、および 1・32・45 ニューロンの境界条件を照合した。SV2Rust 回帰と PLE 回帰 7 件も通過した。
- 汎用の SV_FILE 実行経路で別の 21 回路を測定した。2 PE・8 PE の各構成で CPU 単体と PLE 指定を比較した計 84 条件すべてで、SNN 向け変更の前後のファームウェアと各 tick のクロック数が一致した。SNN の計測値は、起動と回収を分けて処理を重ねる専用ホストで得られた値。
- FPGA 実機と PSC-OS 上での SNN 性能は未測定。評価対象は LIF リングの状態更新で、学習機能は未実装。

## 再実行

リポジトリのルートで実行する。Python 3、Yosys、Icarus Verilog、Verilator、GNU Make、C++ コンパイラ、Rust の `riscv32im-unknown-none-elf` ターゲット、`riscv64-unknown-elf` の Binutils が必要。

```sh
mkdir -p tmp
work=$(mktemp -d "$PWD/tmp/snn-cpu-pipeline.XXXXXX")
python3 -B -u user_rtl/spiking_neural_network/evaluate_ple.py --work "$work/default"
python3 -B -u user_rtl/spiking_neural_network/evaluate_ple.py --work "$work/compare" --compare-pipeline
python3 -B -u user_rtl/spiking_neural_network/evaluate_ple.py --work "$work/tail" --compare-pipeline --neurons 45 --sweeps 8
```

各実行のディレクトリに `results.csv`、`profile.csv`、構成別の `cpu.log` を出力する。
