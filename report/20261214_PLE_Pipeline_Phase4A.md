# Phase 4A　PLE命令フェッチのパイプライン化

画像処理の4PEではCPU_V1のRTLシミュレーションで **1,843 → 711 clocks/tick**。旧PLE比2.59倍、RV32IM比3.80倍。PLE内部は1,704から572、CPU付帯処理は139。4画素/tickで1 GHz換算5.626 Mpixel/s。理想値707との差はtickと出力評価の2コマンドに各2クロックの充填があるため。論理合成・配置配線は未実施でFmax未測定。

## 命令の流れ

従来は同じPCで同期コードRAM読出し、同期状態RAM読出し、実行を順に行い、実行後にPCを更新した。今回の構成ではFで次のPCを発行し、Pの命令から状態RAMの読出し行を決める。Eで同期読出し結果と命令が揃う。

```text
fetch_pc → F 同期code → [pre_pc, pre_insn, pre_valid]
                             ↓
                       P 状態RAM読出し → [pc, insn, exec_valid, q_a/b/seed]
                                                ↓
                       temps / bypass → E 演算、書込、OUT、END
                             ↑             │
                             └─────────────┘
                       hold / flush → F・Pの更新制御

時計       1 2 3 4 5 6
旧 I0      F P E
旧 I1            F P E
新 I0      F P E
新 I1        F P E
新 I2          F P E
新 END           F P E
```

- Eの書込エッジ後に次命令がオペランドを消費する。直前のスカラー、IMM、LD、LD_NEXT、MUL16の宛先と一致する一時レジスタには幅調整後の値を転送する。PAIRは両書込先の更新後に後続が読む。1PEのPAIRは2回のEを使う。全生産者が次のEまでに完了するためレジスタRAW待ちは構造上0で、専用スコアボードは不要。
- STは次バンクに書き、LDは旧バンクを読む。同一アドレスのLD_NEXTがSTまたはVECTOR最終グループと競合すると、書込みを確定しF/Pを保持、Eを1サイクル空けて再読出しする。ホストの状態アクセスは既存のバスが完了まで保持する。
- VECTORは次グループの行を同期読出ししながら現在のグループを処理する。最終グループで後続のPを再開する。ENDをPで認識すると後続フェッチを抑え、Eで先行書込み確定後に指定に従いバンクを公開する。異常終了とENDでvalidを破棄し、リセットではキューとカウンターも消去する。

## ベンチマーク

[測定CSV](20261214_PLE_Pipeline_Phase4A.csv)の単位はCPU_V1クロック。1 tickは評価回路の1立上り。CPUのtick_beginからtick_endまでに入出力、起動、待ち、結果取得を含む。コード転送、入力生成、トレース表示を除外。画像は既定4レーン、seed 473、4モード巡回、先頭256 tickを除く3,840 tickを全レーン有効で測定。ほかはPhase 3と同じ4,096 tickから初回リセットを除いた4,095 tick。RV32Iはpractical/cpu.svの命令ROM付きCPU。連鎖は88、176、440、880段。CPU_V1とPLEは共通クロック。MHzは1000÷平均クロックの仮想tick周波数。

画像は旧RTLも再実行。他8回路の旧PLEは[Phase 3実測](20261214_PSC_Logic_Engine_Benchmark.csv)を使用。RV32IMと新PLEは再測定。平均クロックをPE数順に示す。

|回路|RV32IM|旧 1 / 2 / 4 / 8 PE|新 1 / 2 / 4 / 8 PE|新4PEのRV32IM比|新4PEの旧4PE比|
|---|---:|---:|---:|---:|---:|
|画像|2,703.05|1875 / 1843 / 1843 / 1843|743 / 711 / 711 / 711|3.80倍|2.59倍|
|UART|737.17|613 / 608 / 608 / 608|267 / 262 / 262 / 262|2.81倍|2.32倍|
|SPI|459.51|440 / 435 / 435 / 435|198 / 193 / 193 / 193|2.38倍|2.25倍|
|FIFO|638.23|828 / 822 / 822 / 822|366 / 360 / 360 / 360|1.77倍|2.28倍|
|RV32I|19,283.72|17570 / 17181 / 17181 / 17181|6262 / 5873 / 5873 / 5873|3.28倍|2.93倍|
|10,016|3,399.00|96 / 74 / 68 / 58|94 / 72 / 68 / 56|49.99倍|1.00倍|
|約20,000|7,673.00|144 / 100 / 78 / 67|142 / 98 / 78 / 65|98.37倍|1.00倍|
|約50,000|23,386.00|269 / 159 / 104 / 77|267 / 157 / 102 / 75|229.27倍|1.02倍|
|100,304|45,305.00|489 / 269 / 159 / 104|487 / 267 / 157 / 102|288.57倍|1.01倍|

## カウンターとストール

MMIOオフセットは十進バイト。64はPE_ACTIVE_COUNT、96から128まで4刻みでFETCH_CYCLES、EXEC_CYCLES、ISSUED_INSTRUCTIONS、RETIRED_INSTRUCTIONS、PIPELINE_STALL_CYCLES、RAW_STALL_CYCLES、MEMORY_STALL_CYCLES、VECTOR_BUSY_CYCLES、PIPELINE_FLUSH_COUNT。32ビット累積値を測定区間の差分からtick平均に換算。fetchは受理したコード読出し、execは有効な実行クロック、issuedはP→E転送、retiredは最終実行完了、flushはENDまたは異常終了の回数。リセットで全値をクリア。activeは有効PE数の累計。稼働率は各PEの有効クロック÷busy、IPCは発行語数÷busy。PAIRとVECTORは各1語。code_wordsは初期化用も含む格納語数。

stallsは発行を止めた追加のVECTORグループ、1PEのPAIR後半分の追加時間、RAM競合、レジスタRAW待ちの合計。原因別は相互排他。vectorは初回も含むためvector_holdと重複。充填、旧方式の逐次準備、CPU側待ちは含めない。pct_busyとpct_stallsの分母はそれぞれbusyとstalls、分母0は0と表示。旧方式の各計数は実測発行語数・busy・稼働率から復元。旧execはbusy−2×発行語数、追加実行はexec−発行語数。旧構成のパイプラインflushは0。

画像4PEのIPCは568/572＝0.993。ストール0で通常命令のIIは1。PEごとの有効演算は378、32、0、0回。1PEにはPAIRの追加32クロックがある。現行の汎用命令は最大2並列で、次段階では独立演算の配置とCPU側の入出力転送を優先して評価したい。連鎖ではVECTORのグループ間隔が既に1であり、短縮できるのは主に命令準備時間。CPU側待ちの変化で内部短縮がE2Eに表れない場合もある。

## 検証と再現

画像を含む全対象で元RTLと全出力・全論理状態語を比較。各PE構成で4,098 tick、初回以降の立上り前後を含む8,195観測点。画像は80語、実用CPUは245語。pipeline.svはLD直後の連続依存、STとVECTOR直後の再読出し、END直前のST、実行中リセットを検査。contention.svでホスト状態読出しの待ちは1/2/4/8PE順に20/12/8/6クロック。

全14回路×4構成の状態照合に合格。対象の連鎖16構成でVECTORの最大グループ開始間隔は1。manual、PE単体4,352ベクトル、CPU_V1 MMIO、wavesの12構成、pipelineとcontentionの各4構成に合格。定常測定中のRAM衝突は0。専用試験では各PE構成で2回の衝突を検出し、各1クロック待った。

別途実行した `python3 -B SV2Rust/test.py` は stale counter.rs で停止。変更前のc652a193でも再現した。既存の生成例9件すべてが現行コンパイラ出力と異なる。一時コピーで9件を再生成すると差分試験、拒否11件、GPIO試験が通った。リポジトリの生成例の不一致は未解決。

変更ファイルは hardware/rtl/accelerator/ple/src/ple.sv と SV2Rust/ple/benchmark/ 配下の sim.py、profile.svh、phase3_state.py、image_processor.py、phase4_image.py、phase4_csv.py、pipeline.sv、本報告と同名CSV。CPU各版、PE演算器、バス、評価対象RTLの変更なし。

リポジトリルートで新規作業先を指定する。旧RTLは読み取り専用のgit showで取り出す。CSV出力は既存ファイルの上書きを拒否する。

```bash
set -e
w=tmp/phase4-replay
b=SV2Rust/ple/benchmark
rtl=hardware/rtl/accelerator/ple
mkdir -p "$w/old"
for f in ple.sv ple_bus.sv ple_pe.sv; do
  git show "c652a193a1f68769bb27632111b789c7c3c48650:$rtl/src/$f" > "$w/old/$f"
done
python3 -B "$b/phase3.py" "$w/new"
python3 -B "$b/phase4_image.py" "$w" "$w/old"
python3 -B "$b/phase3_state.py" "$w/new"
python3 -B "$b/phase3_state.py" "$w/new" --case image --case wide_arithmetic
python3 -B "$b/phase4_csv.py" "$w" "$w/phase4.csv"
iverilog -g2012 -s manual -o "$w/manual" "$rtl"/src/*.sv "$rtl"/tb/manual.sv
vvp "$w/manual"
python3 -B SV2Rust/ple/tests/pe.py
python3 -B SV2Rust/ple/tests/mmio.py
for p in 1 2 4 8; do
  python3 -B SV2Rust/ple/tests/waves.py --pe "$p"
  for top in pipeline contention; do
    iverilog -g2012 -s "$top" -P"$top".PE_COUNT="$p" -o "$w/check" "$rtl"/src/*.sv "$b/$top.sv"
    vvp "$w/check"
  done
done
```
