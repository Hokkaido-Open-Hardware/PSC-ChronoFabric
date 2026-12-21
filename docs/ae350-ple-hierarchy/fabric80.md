# 8 PE の Fabric 80 MHz 検証

AE350 の CORE_CLK は 800 MHz、EXTS は 50 MHz。評価対象は Fabric の `clk_x1` で、周期 12.500 ns、setup uncertainty 0.200 ns を維持する。8 PE、命令 L1 は各 256 行、L2 は共有 256 KiB、8 バンク、256 bit/ライン。RGBZ を無効にし、独立した HDMI 表示の有無を比較した。実機への書込み、実機性能の再測定は行っていない。

[各試行の配置配線結果](fabric80.csv) ・ [実プロジェクトの元の結果](implementation.md)

## どの Fmax を使うか

1. Yosys 0.71+243 の `synth_gowin -family gw5a -nowidelut` で LUT、FF、BSRAM、論理段数とファンアウトを比較する。論理段数の集計は同一クロックの FF 間に限り、RAM や IP の内部遅延、配線遅延を含まない。ALU のキャリー段数は別に集計する。
2. nextpnr-himbaechel の `place` で、同一の seed 1 と GW5AST-138C のデータベースで配置後、配線前の見積もりを比較する。PLE 単体の入出力はシフトレジスタとパリティで観測する。CPU や DDR PHY は含まない。ツール間の比率を固定して周波数を換算することはできない。
3. 最終判定は Gowin EDA V1.9.12.03、GW5AST-LV138PG484AC1/I0 Rev B の全チップ配線後 STA を使う。Fmax に加え、setup、hold、reset の recovery/removal、最小パルス幅を確認する。ビットストリームが出力されてもタイミングの合格は保証されない。

同じ基準 PLE で、Yosys のマップ結果は LUT 40,997、FF 18,083、BSRAM 167、MULTALU27X18 0。Gowin の HDMI なし基準構成 `off` の u_ple 合成結果は LUT 53,847、レジスタ 17,581、BSRAM 167、MULTALU27X18 16。乗算器の推論や LUT の数え方が異なる。チップ全体ではさらに DDR3、AE350 接続、周辺機器と配線資源を共用する。

## 実際の最遅経路

|Gowin 試行|表示|clk_x1 Fmax (MHz)|setup WNS (ns)|最遅経路|FF 出力 (ns)|セル (ns)|配線 (ns)|配線比率|
|---|---|---:|---:|---|---:|---:|---:|---:|
|timing|あり|70.444|−1.696|code_addr → window_line CE|0.344|2.002|11.338|82.85%|
|control|あり|69.802|−1.826|packet → errors_q SET|0.344|2.058|11.383|82.58%|
|off|なし|68.245|−2.153|host_addr → stream_options CE|0.344|1.755|12.139|85.26%|

配線比率の分母は最悪の setup パスのデータ到着遅延。クロック配線は含まない。例えば off の到着遅延は 14.238 ns。スキュー +0.065 ns、セットアップ 0.280 ns、uncertainty 0.200 ns を加味した余裕は 12.500 + 0.065 − 14.238 − 0.280 − 0.200 = −2.153 ns。論理段数と同時に、広いデータバスの書込み許可、制御信号と受け側レジスタの距離を見る必要がある。

CSV の `period` は CPU の CLKOUT1 周期 (ns)、`fmax` は Fabric の MHz。`Setup_x1_bad` は clk_x1 内の個数、`Setup_bad` は recovery を含むチップ全体の個数。`STA` はレポート生成済みを表す。PR0004 は配線失敗で Fmax を採用しない。offseed は SPI 入力 FF の固定前の配置作成用で実機評価対象外。全試行のローカル記録は `report/ae350-fabric80/<試行名>/impl/pnr/*_tr_content.html` の Setup Analysis、Path 1 と、同じ試行の `impl/gwsynthesis/*_syn_rsc.xml` を参照。

## 再実行

リポジトリ直下で実行する。Yosys の容量引数を省略すると従来の 8 PE、L1 なし、L2 64 KiB を使う。GW5A 対応の Yosys が必要。既定の 0.52 で GW5A ライブラリを読み込めない場合は同じ Makefile の build-yosys を使う。

```sh
make -C hardware/sim -f makefiles/Makefile.tang138k.nextpnr.ple test-alu
make -C hardware/sim -f makefiles/Makefile.tang138k.nextpnr.ple place \
  PLE_PES=8 PLE_L1_ROWS=256 PLE_L2_KIB=256 FREQ=80 \
  NEXTPNR_FLAGS='--router router1 --seed 1' BUILD_DIR=../../tmp/ple-8-256-256
make -C hardware/sim -f makefiles/Makefile.tang138k.nextpnr.chip synth \
  PLE_PES=8 PLE_L1_ROWS=256 PLE_L2_KIB=256 BUILD_DIR=../../tmp/chip-8-256-256
PSC_DISABLE_HDMI=1 AE350_CORE_MHZ=800 PLE_PES=8 PLE_L1_ROWS=256 PLE_L2_KIB=256 \
  bash hardware/rtl/tang138k/timing/rebuild.sh --fresh
```

最後のコマンドは現行 RTL の別プロジェクトを作る。標準は HDMI 表示あり。`PSC_DISABLE_HDMI=1` で TMDS ピン、HDMI PLL、表示読出しと送信を除き、映像 AXI マスターを停止する。隔離したコピーの CST から TMDS、SDC から表示回路専用の制約だけを外す。`PSC_ENABLE_HDMI_USER_LOGIC` との同時指定はできない。テスト用の別 RTL は標準ビルドに混ぜない。

## 同一の PLE での比較

|RTL|Yosys LUT|FF|BSRAM|最大 FF ファンアウト|最長 LUT 等の段数|nextpnr 配置推定 MHz|Gowin 表示なし配線後 MHz|
|---|---:|---:|---:|---:|---:|---:|---:|
|基準 current / off|40,997|18,083|167|1,531|10|56.52|68.245|
|offgather|41,546|17,477|167|1,530|10|59.19|61.174|
|offcluster|41,504|17,481|167|717|10|60.19|未実施|
|offpair|41,105|18,089|167|717|10|51.22|未実施|
|offstrobe|41,188|18,155|167|717|8|51.30|58.784|

基準のハーネスを直接 256 行、256 KiB にした場合と、Makefile からパラメータを渡した場合は段数レポートがバイト一致し、周波数推定も一致した。nextpnr は `--no-route --seed 1` で表示された Max frequency を記載した。全候補でキャリー最長は 37 段。Yosys の段数は遅延ではない。基準 → offgather では配置推定が +2.67 MHz、実チップ指定の配線後が −7.071 MHz と逆方向になった。1 seed の比較だけで Gowin の順位は決められない。Yosys の chip synth も同じ容量で実行し、最大 FF ファンアウトは 1,534 で group_run が対象だった。IP はブラックボックスである。

- offcfg はストリーム設定書込みの許可信号をメモリ窓の判定から分離し、応答データの FF 許可を簡略化した。HDMI なしで 69.403 MHz、setup −1.908 ns、チップ全体の hold −0.096 ns。最遅経路は host_addr から read_result だった。
- offgather は offcfg に回転・乗算器変更と 256 bit 出力のシフト許可の先行登録などを加えた。offcluster はさらに ALU 入力のモードを 2 PE ごとに分配した。
- offpair は基準からモード分配、シフト許可、Flush デコードの登録を試した。offstrobe は offcfg を基にこれらの制御を適用し、演算結果の取込み許可を ALU_SELECT で作り、通常レジスタと追加統計の応答を分けた。onstrobe は同じ PLE で表示あり。候補はローカルの `report/ae350-fabric80/<試行名>-rtl/` に差分ファイルとして保持した。

## 機能確認

HDMI あり、なし、RGBZ 有効の EXTS 試験、表示なしのカウンタ試験に合格した。表示なしでは映像用 AXI マスターの出力が停止していることを検査した。新しいハーネスは既定設定の合成と 256 行・256 KiB の合成、64 opcode × 4,096 入力の PE 比較、範囲外の L1 設定の拒否を確認した。

offstrobe と onstrobe では CNTPLE 32、ALUPLE 32、NNPLE 64、SNNPLE 16 tick の SAMPLE 値が旧版の同一入力と一致。初期化区間を除外した。HDMI なしの基準では NNPLE の初期化が 400 ns 短かった。常駐 SNN の 100,000 ニューロン × 8 sweep は全計数 CSV が基準と一致し、平均 754,064.5 busy clk/sweep。これは RTL シミュレーション値である。さらに offstrobe で 1・2・4・8 バンク、TEMP、Flush、NNPLE の 64 tick × 2、NNDIAG 系列、1,024 ニューロンの疎入力 4 条件を検査した。試験記録は `report/ae350-fabric80/test-offstrobe/` にある。

変更対象は `hardware/rtl/tang138k/top/PSC_ONE_138K_Chip{,_sim}.v`、`hardware/rtl/tang138k/timing/{rebuild.sh,tang138k_ple_timing.sv}`、`hardware/sim/testbench/ae350_bus_tb.sv`、`hardware/sim/makefiles/tang138k.nextpnr.mk` と本資料。CPU クロック、AE350 の MMIO・DDR3 ブリッジ、PSC-OS の仕様は変更していない。
