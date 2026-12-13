# Phase 2 の再現手順

ルートディレクトリで以下を実行する。Phase 1の `results/` と生成例を保持し、Phase 2の集計はこのディレクトリの `results/` に書く。

```sh
python3 SV2Rust/test.py
python3 SV2Rust/phase2/instructions.py --build /tmp/psc-phase2/unit
python3 SV2Rust/phase2/isa.py --build /tmp/psc-phase2/regression
python3 SV2Rust/phase2/run.py --build /tmp/psc-phase2
python3 SV2Rust/phase2/timing.py --build /tmp/psc-phase2/timing
```

### コード生成

```sh
python3 SV2Rust/sv2rust.py user_rtl/benchmark/benchmark.sv --top benchmark -P LANES=88 --mode RV32_V1_ACCEL -o /tmp/circuit.rs
rustc --crate-type=rlib --target=riscv32im-unknown-none-elf -O /tmp/circuit.rs -o /tmp/libcircuit.rlib
```

既定の `--mode RV32IM` はV1互換。専用命令モードは `--stage D` が既定。LLVMへの追加機能指定は不要で、レジスタだけを使用するpure/nomemのインラインアセンブリを生成する。

| 測定名 | CPU | コード生成 |
| --- | --- | --- |
| RV32IM | CPU_V1 | Phase 1と同じスカラーコード |
| PACK | CPU_V1 | 16ビット状態を2個ずつパックし、旧状態を保存しながら順次更新。整数命令のみ |
| A | CPU_V1 | スカラー配置のまま、ビット連結で表現された16ビット左1回転を専用命令に置換 |
| PA | CPU_V1 | PACKと同じ配置で回転だけを命令化。BのSIMD加算と効果を切り分ける対照 |
| B | CPU_V1 | パックした回転と2レーン加算。対応する32ビット入力の上下半分の独立加算も置換 |
| C | CPU_V1 | Bに加え、16/32ビット真理値表の範囲内インデックスによる1ビット選択をLUT4/BEXTに置換 |
| D | CPU_V1 | Cに加え、回転・隣接レーン選択・加算の組み合わせをROLADD16.CHAINに融合 |

全設定で同じCPU_V1のRTLを使用する。RV32IMの平均クロック数を基準に各生成設定の速度比を計算する。保存済みの性能表の `V1` はスカラー生成を表す。

変換器はYosysのデータフローを調べる。回転は同じ16ビット値の各ビットが1位置循環していること、独立加算は2つの32ビット値の対応する半分を加えることを検査する。状態のストリーミング更新では、共通同期リセット、各D入力の回転加算、前段の旧Qへの接続、全Qがちょうど1回現れるXOR出力を検証する。パラメータ名、モジュール名、ファイル名には依存しない。奇数段の未使用半分はゼロにし、同期リセット値はRTLの定数を使用する。全段を処理した時点のXORをキャッシュして出力する。条件に合わない回路は通常の状態同時更新とスカラー演算を使う。一般の論理式のLUT分解は行わず、入力の収集に追加命令を要する回路はワード演算のままとする。

### 計測値の読み方

- [全構成の性能](results/performance.md) と [CSV](results/performance.csv) は元SVのIcarus出力とCPU出力を33回比較した後、リセットを除く32回を集計する。命令数はコミット数。推定Hzは1 GHz÷平均クロック数、目標判定は最大クロック数で行う。入力設定、状態更新、出力取得、呼び戻しを含み、刺激生成とログ書き込みは除外する。Phase 1と同じ1 MiB RAM、起動コード、最適化レベル、ターゲット、計測PCを使う。
- gatesはFFを除く汎用マッピング後のセル数、LUT4は独立した4入力LUTマッピングのセル数。state_Bは回路レジスタ用の領域。circuit_Bは入力とキャッシュを含むRV32上の構造体サイズ。image_Bは起動コードを含むロードイメージ。スタックはサイズに含めない。
- [コミットとストール](results/profile.md)、[命令別内訳](results/opcodes.md)、[頻出3命令列](results/patterns.md) はリセット後の最初の定常tickを各クロックで観測した値。PCをその実行イメージのobjdumpと照合する。issue_stallは有効なID/ISSUE命令を発行できなかったクロック数、rawはその段の依存待ち、memory_waitはEX/MEMがロード・ストア完了を待ったクロック数。これらは重複し得る。commit_interval_cyclesはある命令のコミットから次のコミット（末尾では計測窓の終端）までの経過をその命令に割り当てた総和で、パイプラインにおける単独命令のレイテンシとは区別する。頻出列は重複するスライド窓で数える。
- ビルド先の各ケースには元RTL用テストベンチ、各モードの生成Rust、RV32 ELF、実行トレースが残る。重点2構成のV1には `disassembly.txt` とサイクル別の `profile.log` も残る。
- [CPUの配置配線結果](results/cpu.md) はTang Nano 20K用の既存タイミングラッパーを含む。sv2v→Yosys synth_gowin→nextpnr-himbaechel、Tang Nano 20KのCST・81 MHz制約・seed 1でCPU_V1を配置配線する。LUT1〜4とALUプリミティブを別に数える。Fmaxは配置配線からの静的推定で、実機クロックの測定値ではない。
