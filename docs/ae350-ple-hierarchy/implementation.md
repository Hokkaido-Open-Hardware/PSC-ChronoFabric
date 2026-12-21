# AE350 周波数の比較と FPGA 実装結果

[PLE 60 MHz・DDR3 400/100 MHz の別プロジェクトと検証手順](split.md)も参照。以下は共通クロック構成の記録。

**比較終了時の設定は AE350 800 MHz、PLE 80 MHz、AHB/APB 50 MHz**。Gowin 実プロジェクトは `/home/haruhiko/Program/Gowin/PSC-ChronoFabric_TANG138K`。ローカルの検証用ファイルはリポジトリ直下の `report/snn-ae350-XJarx51L/` にある。ボードと SD カードへの書込みは行っていない。

[性能](performance.md) ・ [80/800 MHz 試験](clocks.csv) ・ [全配置結果](timing.csv) ・ [Makefile 試験](makefiles.md) ・ [再実行と変更ファイル](reproduce.md) ・ [Fabric 80 MHz の追加検証](fabric80.md)

## 選定

- **通常実行と SNN を兼ねる RTL 候補**は 8 PE、各 PE の命令 64 bit × 256 行（2 KiB、全体 16 KiB）、共有 L2 256 KiB、8 バンク。L1 は同一 PC、共通の行 valid で動く。データには TEMP と局所 RAM を再利用する。L2 は 32 bit × 8 語で 1 ライン。2 面計 200,000 B のリングとコード先頭を保持できた。
- **SNN 専用**なら 128 行でも 256 行と同じ 754,064.5 busy clk/sweep。通常 NNPLE の 258 行は 128 行に収まらず、256 行で大きく改善し、512 行が最速。容量を決める際は、配置配線後の実現性も考慮する。
- **CPU 周波数だけの比較用**には、従来の同一 8 PE、64 KiB、8 バンク、タイル実行を選んだ。事前に保存した 800 MHz プロジェクトと、そこから CLKOUT1 だけを変えた 80 MHz 版で比較する。評価版の常駐 ELF と組み合わせない。

## 80 MHz と 800 MHz の比較

Gowin [MUG1031 §4.1 表4-1](https://www.gowinsemi.com/upload/database_doc/2725/document_ja/69811021aaeed.pdf#page=19) はコア最大 800 MHz、DDR、AHB/APB とコアを非同期、AHB と APB を同期 1:1 とする。50 MHz 入力、VCO 800 MHz、OUT1 分周 1 と 10 を使用した。比較用の 2 プロジェクトで src の差分は `gowin_pll_ae350.ipc` 61・68 行、`.mod` 47 行、`gowin_pll_ae350_mod.v` 94 行。STA の CLKOUT1 が 1.250 ns と 12.500 ns になったことを確認した。最終設定の 3 ファイルは変更前とバイト一致。

`PSC_ONE_138K_Chip.v` 254–259 行と `PSC_ONE_138K_SOC.v` 587–590 行で、コアは OUT1、AHB/APB は OUT2/3、DDR は clk_x1。CPU を 80 MHz にしても EXTS は 50 MHz で MMIO の CDC は残る。SDC 13 行にある clk_x1 の制約は 12.500 ns。CPU だけの変更で Fabric の制約が緩むことはない。

|常駐 SNN 8 PE、256 行 / 256 KiB|起動・完了までの CPU clk|全状態読戻し CPU clk|転送込み ms|Hz|
|---|---:|---:|---:|---:|
|バスモデル 800 MHz|7,544,512|4,281,296|14.78226|67.65|
|バスモデル 80 MHz|754,451.375|428,130|14.78227|67.65|
|CPU_V1 起動 800 MHz|7,545,282|4,281,328|14.78326|67.64|
|CPU_V1 起動 80 MHz|755,362.375|428,132|14.79368|67.60|

各 8 sweep 平均。busy はすべて 754,064.5 PLE clk。バスモデルは AHB から独立に CPU の立上りを数えているため、計測端点に最大 1 CPU clk 未満の量子化差がある。通常 28 構成 × 4 回路を再実行し、[80 MHz 集計](summary80.csv) と [800 MHz 集計](summary.csv) で全 112 組の busy、経過 ns、補充、書戻し、ミス、算術件数が一致した。モデルの要求発行間隔は AHB で決まる。CPU_V1 実命令試験も CPU が行うのは 18 操作の起動・待機部分だけで、約 10.4 µs の差から実機のソフトウェア費用は求められない。AE350 ハードマクロ内の命令実行 RTL は含まない。

利用者の CPU 実機 E2E は 800 MHz で 238.37 Hz。仮に必要 CPU clk が一定なら 80 MHz で 23.84 Hz。DDR 待ちの CPU clk 換算が変化するため、これは単純比例の仮定値である。実機で CPU 周波数だけを変えた測定は未実施。

## HDMI と USER_LOGIC

`hardware/rtl/tang138k/user_logic/USER_LOGIC.v` 62–131 行の `PSC_ENABLE_HDMI_USER_LOGIC` は既定で未定義。RGBZ 変換とその AXI マスターの両方を除外し、全出力を定数化した。トップの `RGBZ_ACTIVE` で MMIO 機能署名とダブルバッファを連動させる。0xE800A000、0xE800A004 は 0 を返し、開始書込みは無視される。独立した HDMI PLL、映像タイミング、ページ 0 からの表示読出し、TMDS は残る。

80 MHz でこの変更を最初に合成したとき、消えた page_request_sync と page_ack_sync の D 端子を参照した旧 SDC 29 行で Gowin TA2003 が発生した。既定の SDC ではこの 2 端子だけをコメントへ分けた。ライン同期 2 端子、バス CDC、周期、setup uncertainty 0.200 ns は維持した。再度有効にするときは上記マクロをプロジェクト全体で定義し、ダブルバッファ使用時は SDC の対応する page 同期器用の行も有効にする。

`simulate_RGBZ` は明示的にマクロを定義し、2,073,600 画素、書込み 32,400、読出し 28,800 を検証。マクロ有無の両方で EXTS 試験を行い、無効時の開始書込み後も AXI VALID が立たないことを確認。80 MHz の全状態転送試験は無効化前後で 8 sweep の計数 CSV が一致した。

## 配置配線

Gowin IDE 1.9.12.03、GW5AST-LV138PG484AC1/I0 rev B。回路全体の Logic、LUT、FF、BSRAM を集計。Fmax は clk_x1、余裕は ns。Logic の分母は 138,240、BSRAM は 340。Setup と Hold はデータの最小余裕を示し、負値が WNS。回復時間と最小パルス幅は別判定。`check_data.py` は既知のリセットと HDMI 違反を個別に扱うため、データ経路の合格のみで全体合格にはできない。

|構成|CPU MHz|Logic|使用率|LUT|FF|BSRAM|Fmax MHz|Setup|Hold|.fs|
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---|
|従来 8 PE 0/64|800|67,347|48.72%|64,703|30,721|97|80.096|+0.015|+0.145|生成|
|従来 8 PE 0/64|80|67,347|48.72%|64,703|30,721|97|80.096|+0.015|+0.145|生成|
|中間版 1 PE 128/256|800|23,424|16.94%|21,628|18,981|162|80.469|+0.073|-0.557|生成|
|中間版 2 PE 128/256|800|28,265|20.45%|26,288|20,188|164|82.594|+0.067|+0.126|生成|
|中間版 4 PE 128/256|800|36,242|26.22%|34,030|22,512|168|80.240|+0.038|+0.124|生成|
|中間版 8 PE 128/256|800|67,792|49.04%|64,765|31,194|195|—|—|—|未配線|
|8 PE 128/256 RGBZ 有効|800|69,988|50.63%|66,870|32,675|195|46.894|-8.825|+0.126|生成|
|8 PE 256/256 RGBZ 有効|800|70,696|51.14%|67,577|32,814|195|75.952|-0.666|+0.167|生成|
|8 PE 256/256 RGBZ 有効|80|70,696|51.14%|67,577|32,814|195|75.952|-0.666|+0.167|生成|
|**最終 8 PE 256/256 RGBZ 無効**|800|69,395|50.20%|66,452|31,781|193|51.024|-7.098|+0.144|生成|

数値の組は L1 行数 / L2 KiB。中間版は TEMP の発行間隔短縮と状態窓の最終変更前。1～4 PE は通常タイル実行に使えるが、現行の常駐 SNN は 8 PE 専用。中間版の結果を最終版の 1～4 PE の Fmax としては使えない。タイミング CSV の pnr1～8 はさらに初期の試作、opt は短間隔発行、readout は状態窓、pipe は段分割後、lite は L2 縮小、inc80 と place80 は配置条件違い。空欄は未配線。データ経路を通過した従来版でもリセット解除 12 端点と HDMI パルス幅が未達。

### 最終プロジェクトの判定

**AE350 の 800 MHz 設定を復元した。Fabric は 80 MHz 制約未達。生成した .fs を実機に書き込まないこと。**

- ビルドログは `final800-gowin.log`。Gowin は NL0002 で u_user_logic の除去を報告。合成ネットリストに RGBZ 変換器と専用 AXI マスターの実体なし。TEMP は 8 個の SDPB。RGBZ 有効時と比べ、Logic は 1,301、LUT は 1,125、FF は 1,033、BSRAM は 2 個減った。
- 保存した配置配線結果は `pnr/final800/impl/pnr/PSC-ChronoFabric_TANG138K_tr_content.html`。生成クロック表の AE350 PLL OUT0/1/2/3 は 80/800/50/50 MHz。OUT1 周期は 1.250 ns。これは設定と STA の確認で、実機周波数の測定ではない。
- `clk_x1` 内の setup 違反は 1,979 件、デバイス全体の setup 集計は 2,013 件、hold は 0 件。最悪は `u_soc/u_ple/host_addr_1_s0/Q` → `u_soc/u_ple/u_engine/error_0_s1/D`、WNS −7.098 ns。setup 一覧の先頭 600 経路中 575 は phase レジスタ起点。リセット回復時間の最小余裕は −5.538 ns、HDMI の最小パルス幅は −1.348 ns。TA1132 では FLASH_SPI_CLK と LCD 分周出力にも警告がある。
- RGBZ 有効時は CPU 80/800 MHz ともに Fmax 75.952 MHz、clk_x1 内 222 件の setup 違反。無効化後に配置が変わり、最悪経路も変わった。CPU 周波数だけを原因とする根拠はない。次は PLE のホストアドレス判定と phase から各 PE へのイネーブル配線を優先して調べる。周波数制約は緩和していない。
- 最終 800 MHz の 28 構成 × 4 回路、4,032 tick の比較は全件一致。常駐 SNN は 8 sweep 合格。PSC-OS の CoreMark は模擬カウンタで正常、停止、短時間、CRC 不一致の各ケースを確認した。


## 生成物の識別と実機確認手順

ローカル保存先は `report/snn-ae350-XJarx51L/`。GUI の変更前は `gui-before-800/`、800 MHz 復帰後のソース照合は `800-source-check.log`。リポジトリのトップ既定値は 8 PE、0 行、64 KiB を維持した。Gowin 実プロジェクトにコピーしたトップだけを 256 行、256 KiB に設定した。ビルドは同プロジェクト直下で `QT_QPA_PLATFORM=minimal /opt/gowin/IDE/bin/gw_sh build_fresh.tcl` を使用した。GUI での再実行は既存の impl を更新するため、別ディレクトリでの[再現手順](reproduce.md)も用意した。

|用途|組合せ|検証範囲|
|---|---|---|
|CPU 周波数だけの比較|各 `paired/{80,800}/` の .fs と同じ階層の PSCBOOT/|従来版、各 803,334 件の MMIO 再生照合。リセットとパルス幅に違反あり|
|L1/L2 評価用|最終版の RTL と `firmware800/` の .MEM 2 本および .ELF 9 本|常駐版、341,749 件の MMIO 再生照合。kernel.bin はテスト用|
|旧評価版|pnr/ 内の中間構成|結果の比較専用。通常版と常駐版の組合せを混ぜない|

以下はタイミング違反を解消し、再検証した後の手順。今回のファイルを実機に書き込む段階には達していない。

1. `sha256sum -c SHA256SUMS` で保存版を確認。再ビルド品は別途ハッシュを採取し、STA で CORE_CLK 1.250 ns（比較時は 12.500 ns）、clk_x1 12.500 ns を確認。未配線、データ、リセット、パルス幅、未定義クロックをすべて点検する。
2. 既存の SD と FPGA イメージを退避。検証済みの同一構成の .fs と KERNEL.MEM、USER.MEM、ELF を揃え、PSCBOOT のファイルを照合。3.3 V UART の接続は[ボード説明](../../board/PSC-ChronoFabric_TANG138K/README.md)を参照。
3. 一時的な SRAM 起動で UART の PSC_OS プロンプトを確認。`coremark` の configured 周波数、両方の CRC、外部時計と cycle の対応を確認する。周波数表示だけでは PLL 実測にならない。
4. `fabric_run COUNTER.ELF`、`fabric_run ALU.ELF`、`fabric_run NNPLE.ELF`、`fabric_run NNDIAG.ELF` を実行し、参照出力と exit 0 を確認する。
5. `fabric_run SNNCPU.ELF` と `fabric_run SNNPLE.ELF` を同じ条件で繰り返す。8 sweep、各 100,000 更新、両方とも 200,000 語の不一致ゼロと PASS が必要。CPU cycles は CPU 周波数、busy は 80 MHz で換算し、実経過時間と比較する。UART 出力と正解照合は計測に含めない。
