# Tang Mega 138K の NNPLE 再現性調査

最新の実機診断とタイミングの判定は[12月21日の作業記録](tang138k-ple-debug-20261221.md)を参照。12月20日版のFPGAイメージはTEMP異常を確認した旧版。

2026-12-20、調査開始時のリビジョン a5ff3055。実機への書き込みとキャッシュの性能調整は行っていない。合格には同一のFPGAイメージと同一のNNPLE.ELFを使い、I-Cacheの各設定で複数回、無効tickを含む全64 tickの4出力が原始SVと一致することが必要。

## 観測した差

提示されたI-Cache有効時の2回で、最初に確認できる差はtick 4。原始SVの `out_valid, score0, score1, class1` は `1, 41, 65492, 0`。16ビット符号付きで +41 と −44。対応するtick 1の入力は `rst=0, in_valid=1, x0=28, x1=187`（x1は−69）。有効信号とデータは別の経路で更新される。

| tick | SVのscore0, score1 | 実機1 | 実機2 |
|---:|---:|---:|---:|
|4|41, 65492|65106, 517|65361, 262|
|13|15, 20|65309, 260|65284, 275|
|15|65524, 65497|65129, 532|8, 117|
|17|5, 65530|65309, 288|65284, 275|
|21|65361, 65412|65197, 586|65203, 592|
|33|68, 65429|65174, 543|74, 107|
|47|145, 13|122, 65271|30, 211|
|57|65520, 65511|65284, 275|65510, 49|
|60|20, 65309|65418, 383|35, 230|

9件とも両実行のスコアが原始SVから外れている。実機のほかの55 tickおよびclass1の全ログ、PE内部の初発時点、実際に使用されたFPGA・SDイメージのハッシュは不明。平均417321.73と418277.91 clk/tickは提供値。速度差だけでは原因を判別できない。

## 配置配線後の診断

Gowin V1.9.12.03、GW5AST-LV138PG484AC1/I0 rev B。AE350 800 MHz設定、AHB 50 MHz、DDRユーザークロックとPLE 80 MHz、DDR PHY 320 MHz。Gowinの `clk_x1` の解析周期は12.500 ns。CPUハードマクロ内部の800 MHz動作のタイミングはこの表で検証できない。

現行の隣接Gowinプロジェクトと同じソース、設定、ピンで再配置配線した。元の `.bin`、再生成した `.bin`、MMIOのCDC制約だけを変更して再生成した `.bin` のSHA-256はいずれも `6f2446937b05a9669c9a76095c6bca914b75f701abc8b9b6e84361945619f096`。過去資料の80.235 MHzは別の配置配線結果。v0.9.3からv0.9.4にかけてSPI Flash 6端子の固定、CPUピン設定、RTLと配置配線条件に差がある。単一要因に帰属させられない。単体配布のCSTもv0.9.4の端子に揃えた。

| 構成 | clk_x1 Fmax MHz | clk_x1 setup / hold 端点 | 全体 setup / hold 端点 |
|---|---:|---:|---:|
| 現行配置を再生成 | 72.079 | 449 / 0 | 518 / 101 |
| MMIO CDC制約を反映 | 72.079 | 449 / 0 | 461 / 64 |
| map_option 4、初回配置 | 79.695 | 6 / 0 | 19 / 2 |
| IRQ同期、上記配置を再利用 | 80.000 | 0 / 0 | 13 / 0 |
| 同配置、clk_x1に0.200 nsの不確かさを加算 | 80.043 | 0 / 0 | 13 / 0 |
| v0.9.4展開＋リポジトリの変更から再生成 | 80.043 | 0 / 0 | 13 / 0 |

最終候補は `-map_option 4` でLUT5/6を使う設定に変更し、既存の配置3・配線0、分散RAM有効、最大ファンアウト20、Route_Maxfan 80を維持した。配置を保存してIRQ変更後に `-inc_place` で再利用した。SDCでclk_x1間のsetup要求を0.200 ns厳しくし、実際のレポートでもtUnc −0.200 nsを確認した。合成資源はLogic 50,003 → 68,067、Register 30,289 → 30,071、BSRAM 89 → 89。PLEの演算RTLと実クロックは変更していない。配置配線をやり直すと経路も結果も変わるため、2回の結果だけから余裕の増減を一般化できない。

採用候補の最悪setupは `phase_2_s7/Q → grouped.unit/line_22_s0`、到着15.308 ns、要求15.315 ns、差 +0.007 ns。MMIO往路 +6.621 ns、復路 +22.130 ns。実機用Gowinプロジェクトのコピーと、v0.9.4の展開先にリポジトリのRTLと制約を反映した構成で `.bin` のSHA-256が `92d7031e3d76ea6bac1315a8b2421fc737a14b54d030f458a5f67e1737ab49a2` に一致した。いずれも同じ初回配置を使用した。

**今回の判定では、リセット解除のrecovery違反を保留し、STAにはそのまま残した。** 採用候補の全体setup集計13件は、recoveryのうちreset_pipeの10端点（−4.297 ns）とHDMIの3端点（−2.724 ns）に対応する。通常のsetup/hold経路で負のslackは報告されなかった。HDMI走査バッファの最小パルス幅にも−1.348 nsが残る。リセット解除の順序変更は別コピーで試し、機能試験を通過したが、再配置でPLEのタイミングが悪化したため反映していない。HDMIで試した追加のmax_delayはGowinの例外レポートに対象経路が表示されず、制約の成立も未確認。この変更案とリセット関連の例外指定は採用していない。

- `hardware/rtl/accelerator/ple/src/ple_sdram.sv` の調査開始時74、718–720、901、917–922行。最悪の同一クロック経路は `u_soc/u_ple/u_engine/phase_4_s18/Q → code_low_16_s0/CE`。到着16.901 ns、要求15.528 ns、slack −1.373 ns。経路終端の配線だけで3.967 ns。命令の下位32ビットを保持する許可信号であり、失敗すればアップロードした命令が変わり得る。ほかに `host_addr_6 → phase_3` −1.359 ns、`packet_29 → offset_q_2` −1.322 ns。STAはタイミング保証がないことを示す。実機でどの命令やビットが壊れたかは特定できていない。
- `hardware/rtl/soc/soc_tang138k_top/PSC_AE350_MMIO.v` 29–67、76–111行。IDLE/DONEでHSELとHTRANS[1]を受理し、次のDATAでHWDATAを確保。HREADYを下げてWAIT_ACKを保持し、エラー時はERRORとDONEの2段階でHRESPを返す。要求・応答はトグルを2段同期し、往復中は送信データを保持する。PLEは応答までvalidを保持し、`PSC_AE350_PLE.sv` 33–51行で受理とackを分離する。
- 追加したSDCは同期器初段Dだけを除外し、対応するデータは片道ごとに宛先1周期（12.5、20 ns）で制約した。保持中のバスに限定して非同期holdを除外し、同一クロックのセットアップは維持。Gowinの例外レポートで往路 +5.927 ns、復路 +21.541 ns。レポートにはクロックスキューも含む。調査開始時の `PSC_ONE_138K_SOC.v` 492–495、559行でUART・タイマIRQがクロックを直接またいでいた。初回配置ではタイマ −0.845 ns、UART −0.058 nsのhold違反。修正後492–505、569行ではGP_INTの宛先APB_CLKでPLE、UART、タイマの保留レベルをそれぞれ2段同期する。IRQビット番号は維持し、UARTとタイマは同期分だけ観測が遅れる。先頭段Dだけを例外にして後段を解析した。タイマを保留したままUARTに0xa5を送り、読出しとIRQ個別クリアを確認した。
- CDC制約後、全体とclk_x1のsetup件数差12はrecoveryの異なる終点数と一致する。`PSC_ONE_138K_SOC.v` 385–390行のPLLロック由来のreset_pipe（9端点、最悪−4.579 ns）と `hardware/rtl/tang138k/hdmi/dvi_tx_tmds_phy.v` 14–36行のOSER10リセット（3端点、最悪−2.690 ns）。64件のholdはAE350 SPI Flash IPのspi_in_rからrx_shift_regへの経路。TA1132でFLASH_SPI_CLKとLCD分周クロックの自動推定、PR1014でsys_clk_dとFlash入力の汎用配線を警告。HDMIのパルス幅も要確認。これらを一括して除外していない。

## 固定条件と機能検証

- `user_rtl/neural_network/neural_network_large.sv` 5、21–33、44–47、97、120–139行、SUM_GROUP=4。重みとバイアスは定数。入力は `SV2Rust/simulate.py` 66–79行のseed 473。tick 0のみ同期リセット。NNCPUとNNBOARDは同一バイナリ。NNCPUとNNPLEをこのSVと入力から再生成し、調査時のSDステージングの各ELFとバイト一致。NNPLEのSHA-256は `4e07428af3116767252a23b5ee4699298970e46b972591344b41c63c7031a55c`。
- `software/os_rust/src/drivers/ple.rs` 38–54、62–95、170–219行。volatileアクセス。状態各512語を2バンク、seed、入力64語、TEMP 128語、出力64語を初期化。命令全領域の一括消去は行わず、使用する258行×8スロットを再転送する。起動PC 0と評価PC 252をキューに入れ、16番地のbusy、queued、dma_busyの論理和が消えてから出力を読む。エラーも確認する。全FFや未使用領域を物理的に消去した証明はない。
- `software/os_rust/src/kernel/kernel_elf.rs` 62–105行と `kernel.rs` 55–58行はロード後にfence rw,rwとfence.iを実行する。PLEの個別アクセスに明示的なI/O fenceはない。`kernel_process.rs` 106–109行ではMMIOをSv32で同一アドレスのR/Wにマップ。AE350の実際のPMAやI/O順序保証は未測定。実機読戻しで順序に問題がある場合にPMAとfenceを切り分ける。
- `software/os_rust/src/board/tang138k/memory.ld` 15–22行で0x00120000–0x0017ffffを予約。`PSC_AE350_DDR.v` 42–110行ではアラインメント、64ビット転送の分割、AXI応答を処理。PLEのch2は32バイト境界、32ビット×8ビート。別経路の `hardware/rtl/soc/axi/PSC_RV32_CacheAXI.v` 292–329行にはBRESP/RRESPのエラーをPLEに伝える処理がなく、診断ベンチで応答・ビート数・LAST・完了時の残り転送を検査した。
- Aは原始SVをIcarusで実行し、VerilatorのAE350バスモデルから同じインストール・起動・読出しを行った。通常2回と、間隔を変え別領域のDDR_H読み書きを競合させた2回で1024出力語すべて一致。各ペアはFPGAリセットなし。競合条件では100状態語×64 tick×2回も原始SVの対応ビットと一致。通常条件は各回ともインストールを除き6985ライン読出し、1201ライン書込み。検出器の負試験でtick 4の期待値を1ビット変え、同tickのコマンド11、0xe800b024で停止を確認。
- B/Cの実機は接続できず未実施。補助試験でUnicorn 2.1.4からI-Cache設定の異なる2カーネルを起動し、各3 ELFを各2回実行した。NNPLEのFAT32読込全体とエントリ時のロード領域41890バイトをELFと比較。各設定で2回分のMMIO 13452操作が一致。ポーリングは即完了のモデルで、出力はAの読出しを再生した。12回のUART出力はすべてSVと一致したが、キャッシュや実機の配線遅延は模擬していない。

## 同期RAM版の再ビルド

Gowin V1.9.12.03を使う。リポジトリ直下から次を実行すると `tmp/` 以下に独立したプロジェクトができる。既存のGUIプロジェクトとGARには書き込まない。

```bash
bash hardware/rtl/tang138k/timing/rebuild.sh
```

初段は配置作成専用。両段ともv0.9.4のプロジェクトに現行RTLを反映し、0.200 nsのsetup不確かさを維持する。最終段でSPI Flashの入力レジスタを配置指定する。結果は出力先の `final/PSC-ChronoFabric_TANG138K/impl/pnr/` で確認する。スクリプトはTEMPのSDPB 8個と通常データ経路のSTAを検査する。保留したrecoveryと最小パルス幅も含めて[作業記録](tang138k-ple-debug-20261221.md)を参照。

引数に初段の `.p` を指定すると配置作成を省略できる。`--archive-seed` は旧配置との比較用で、初段だけ旧RTL・旧制約を使う。12月20日の試行結果は `report/nnple-tang138k-20261220/timing/results.csv` に保存した。旧版の再現には当時のソースと設定が必要。

## 機能テストの再実行

リポジトリ直下で実行する。12月20日に実機比較で使用した旧ファイルは `report/nnple-tang138k-20261220/FPGA/PSC-ChronoFabric_TANG138K.fs`。ローカルの `report/nnple-tang138k-20261220/` に入力・期待値、実測として提供された9件、ログ、SD用比較イメージ、配置配線のレポートを保存した。検証時のELFを別途指定してもよい。--elfオプションで検査する範囲はVLIW命令列。ファイル全体の識別にはSHA-256を使う。

```bash
set -eu
mkdir -p tmp
work=$(realpath "$(mktemp -d tmp/nncheck.XXXXXX)")
R=report/nnple-tang138k-20261220
make -C hardware/sim -f makefiles/Makefile.tang138k.cpu build_AE350_SV TEST_BUILD_ROOT="$work" >"$work/build.log"
exe=$(sed -n 's/^BENCH_EXE=//p' "$work/build.log")
test -x "$exe"
python3 -B hardware/sim/python_tool/test_ae350_nn.py --work "$work/check" --exe "$exe" --elf "$R/ic_on/NNPLE.ELF"
python3 -B hardware/sim/python_tool/test_ple_stream_group.py --work "$work/group" --exe "$exe"
make -C hardware/sim -f makefiles/Makefile.tang138k.cpu simulate_AE350_BUS simulate_AE350_COUNTER TEST_BUILD_ROOT="$work"
(
  cd hardware/rtl/tang138k/ddr3_sdram_controller
  iverilog -g2012 -s wide_axi_tb -o "$work/ddr" tests/wide_axi_tb.sv ddr3_controller_if.sv ddr3_axi_controller.v ../../model/DDR3_SDRAM_model/ddr3_app_model.sv
  vvp "$work/ddr"
)
```

実機では同一の配置配線済みイメージ、同一Flash、同一SDを使用する。比較用の `ic_off` と `ic_on` はKERNEL.MEMの0x0020046cの1命令だけが異なる。D-Cacheを無効にし、起動ログのmcache_ctlを記録する。各条件で `fabric_run nnple` を再起動せず2回以上続けて実行し、1実行ずつUARTを保存する。NNCPU、NNBOARDも同条件で比較する。UARTの各ファイルはtick 0–63を1回ずつ含む必要がある。

```bash
python3 -B hardware/sim/python_tool/test_ae350_nn.py --work "$work/uart" --uart B1.log B2.log C1.log C2.log
```

差が残った場合は、FPGAイメージとELFを照合してから、tick 1の入力書込み、命令下位と上位の対、`reg_ready`、`busy || queued`、tick 1–4の状態、出力読出しを順に比較する。プローブ追加でも再配置されるので、計測用イメージのSTAも保存する。実機の全出力が揃うまで合格は保留する。


補助試験の再実行にはUnicorn 2.1.4と `firmware/build/ae350_fw.bin` が必要。保存した比較イメージとRTLログを使用する。

```bash
R=report/nnple-tang138k-20261220
(cd "$R" && sha256sum -c SHA256SUMS)
for ic in off on; do python3 -B "$R/unicorn/replay.py" "$ic"; done
```

## 12月21日追試　検証版FPGAの実機出力を再現した故障モデル

使用したFPGAイメージはユーザー確認の `report/nnple-tang138k-20261220/FPGA/PSC-ChronoFabric_TANG138K.fs`。SHA-256 は `2e2ea0771b9b471d5d16b775c29b84e6fb08f890441d25372fe86380153f34bd`。PC上のファイルを照合した。隣接Gowinプロジェクトは12月21日にRTL 2本とSDCを同期済み。合成対象47本とCST・SDCは一致。GUI側の Map_Option=1 と impl/pnr の旧生成物は保持した。80.043 MHzの再現には前述の配置と map_option 4 が必要。

### 実測とシミュレーション

- SD上のNNPLE.ELF、kernel.mem、user.memは更新前に `ic_on` とバイト一致。提供された最新2回のログは64 tickの全4出力が相互に一致。平均416282.30、417953.00 clk/tick。原始SVと比較するとout_validは全一致、無効30件は全出力一致、有効34件すべてで両スコアが異なり、class1は14件異なる。tick 4が最初で、期待値 (1,41,65492,0)、実測 (1,513,65046,0)。初回の9件の変動原因は別途未確定。
- 2つの8ビット入力を原始SVで全65,536通り検査。符号付きscore0は−224〜153、score1は−312〜45。実機の有効時のscore0は499〜630で、別の入力に置き換えるだけでは出ない。COUNTERとALUは両方32/32一致（提供平均2000.47、4958.41 clk/tick）。SD上の両ELFはCPU版を再生成したものと一致。
- map_option 4で再合成したPLE部分をVerilatorで確認した。64 tick × 4出力と100状態語は全一致。合成後のネットリストのうちLUT・FFは簡易機能モデル、メモリプリミティブにはGowinモデルを使用。GSR解除後を想定、外部メモリは簡易応答。実配線遅延、ハードCPU、実DDR3の検証は含まない。
- 命令列の簡易モデルでTEMP各語の各ビットを0/1に固定して探索した。通常モデルは全出力が原始SVに一致。TEMPの128×32×2通りのうち、101番のbit 14を1に固定すると実機の有効34件をすべて再現。実際のチップ上でそのセルが故障しているかは未確認。

### RTLへの故障注入と対照試験

`hardware/rtl/soc/soc_tang138k_top/PSC_AE350_PLE.sv` 221行のoperand読出しに、作業用コピー内でのみ `index==101` のとき `| 32'h4000` を追加した。101はbank 5、row 12。233–238行のwordsから出るbank_data[174]に対応する。元のVLIWで最初の該当書込みはPC 21 lane 3のLD state[22]、最初の使用はPC 22 lane 5のADDの第2オペランド。tick 0ではリセットで状態差が隠れる。

| 検証 | 一致した参照 | 結果 |
|---|---|---|
| NNPLE、通常RTL | 原始SV | 2回とも64/64 |
| NNPLE、故障注入RTL | 最新の実機ログ | 2回とも64/64 |
| NNPLE、故障注入RTL、内部100語も読出し | 最新の実機ログの4出力 | 2回とも64/64 |
| NNALT、通常RTLと同じ故障注入RTL | 原始SV | 各2回とも64/64 |

NNALTは診断用に別コピーのレジスタ割当てからTEMP[101]を除外した。元のSV、入力、8レーンは同じ。命令列は2064から2080スロット、評価開始PCは252から254へ変わる。これだけでは物理故障を確定できない。

注入時の最初の状態差はtick 1。hidden1 row 83が66→255、hidden2 row 18が3→0、hidden3 row 4が3→0。計6400語のうちscore 68、hidden1 76、hidden2 2194、hidden3 712語が異なり、validは一致。実機で同じ差が出るかを確認する。旧NNDIAGのTEMP試験値は101番のbit 14が元々1で検出できない。NNDIAG2は反転パターンも書き、同じ故障で `TEMP idx=101 ref=02e22bab got=02e26bab` を検出。状態読出しはOSの上限64語のため再インストールして2巡し、評価PCを省く。通常の4出力比較は元と同じPC列で独立に行う。起動中のMMIOはPSC-OSのSYS_PLE経由。

実機で同じ差を確認したら、同じ.fsを再書込みし、電源再投入でも維持されるか確認する。再現する場合はTEMPの該当RAM16SDP4の書込み許可・書込みデータ・読出しデータ・operandを確認する。TEMPの分散RAM推論を外した比較ビルドで再度STAと全tick比較を実施する。TEMP[101]の予約や読出し値のマスクを恒久修正にはしない。

### 追試イメージと再現手順

`report/nnple-tang138k-20261221/` のnnple.csvは同一の最新2回分を1列組に転記。injected以下に注入試験、sd以下にELFとI/D有効カーネルを保存。12月20日の比較用イメージはそのまま残した。

Tang138K用 `software/os_rust/src/board/tang138k/start.rs` 51–55行で両キャッシュを有効化。Flash側はロード中両方無効。起動時の確認箇所は `mcache_ctl before S-mode` でIC_EN=1、DC_EN=1。上位ビットが0なら0x00000003。[Gowin MUG1029 表6-3](https://www.gowinsemi.com/upload/database_doc/2688/document/67dd35b63d214.pdf#page=52)と[同27.16節](https://www.gowinsemi.com/upload/database_doc/2688/document/67dd35b63d214.pdf#page=314)参照。DMAバッファのキャッシュ保守は追加していない。AE350の現行経路はCPUコピーで、命令ロード同期は同一hartのfence.iを使用。Unicorn 2.1.4でコールド・ウォーム起動とELFロードを確認し、6種類のELFを各2回実行、MMIO 186840操作を照合。CSRとMMIO読出しはモデルで、実機キャッシュ属性や性能は未確認。

```bash
R=report/nnple-tang138k-20261221
w=$(mktemp -d "$PWD/tmp/ple-debug.XXXXXXXX")
make -C software/os_rust smoke-tang138k
make -C hardware/sim -f makefiles/Makefile.tang138k.cpu build_AE350_SV TEST_BUILD_ROOT="$w" >"$w/build.log"
exe=$(sed -n 's/^BENCH_EXE=//p' "$w/build.log")
python3 -B hardware/sim/python_tool/build_ae350_diag.py --work "$w/diag" --elf "$R/sd/NNPLE.ELF" --exe "$exe"
python3 -B "$R/inject.py" "$w/inject"
python3 -B "$R/alternate.py" "$w/alt"
"$exe" "+trace=$w/alt/NNALT.txt" +runs=2 +audit
"$w"/inject/psc-ae350-*/Vae350_bus_tb "+trace=$w/alt/NNALT.txt" +runs=2 +audit
python3 -B "$R/replay.py"
python3 -B "$R/replay_fault.py"
```

実機では上記.fsで `fabric_run NNDIAG2.ELF`、`fabric_run NNALT.ELF`、`fabric_run NNPLE.ELF` を各2回。I/D有効の追試は、初期のI-Cacheオン・オフ比較と別条件として扱う。

## 12月21日最終追試　TEMPのブロックRAM化

### 実機で得られた情報

I/D有効で提供されたNNDIAGの結果を、実機ログ受領前に作った故障モデルと照合した。公開された6件の値、スコア差34 tick、層別の不一致数がすべて一致した。暫定原因は、旧TEMPのbank 5、row 12から出るbit 14が1として消費される現象。FPGA内部信号の直接測定は未実施で、RAMセル、書込み、配線、読出し回路のどこで変化したかは区別できない。元のRTL機能シミュレーションはこの誤りを自然には生じない。

| 内部行 | 実機での最初の差 | 正常SV | 実機と故障モデル |
|---|---:|---:|---:|
| hidden1 83 / 85 | 1 | 66 / 88 | 255 / 255 |
| hidden2 18 / 21 | 1 | 3 / 6 | 0 / 255 |
| hidden3 4 / 6 | 1 | 3 / 0 | 0 / 255 |

`[0,64)` のエラー数はscore、hidden1、hidden2、hidden3、validの順で `[68,0,1649,712,0]`、`[64,100)` は `[0,76,545,0,0]`。この64はSYS_PLE一呼び出しの最大出力数。NNの状態転送は9ビットの行番号を使用し、これらの読出しは2回の独立したインストールに分けている。通常のNNPLEはこの分割読出しを使わず同じスコア差を生じる。NNDIAGのTEMP試験値は `0xfd1dd454` でbit 14が1のため異常を見逃す。追加版で0も試す。

### PE命令ログ

以下は原始SVと出力が一致した修正後のRTLと、旧RTLの作業コピーに故障注入したシミュレーションの比較。PCとlaneは0始まり。`hardware/sim/testbench/ae350_sv_bench.svh` の `+trace_nn` でEXEC時の入力・結果を記録した。PEの選択条件は `hardware/rtl/accelerator/ple/src/ple_pe.sv` のflags、select_mask、selectedおよびop=16/19、飽和仕様は `user_rtl/neural_network/neural_network_large.sv` 35–40行。

| tick / PC / lane | 演算 | 正常 | 故障注入 |
|---|---|---|---|
| 0 / 22 / 5 | TEMP[100] + TEMP[101] | 0 + 0 | 0 + 16384 |
| 1 / 232 / 6 | TEMP[101] != 0 | 0 | 1 |
| 1 / 233 / 0 | 条件が非ゼロなら255を選択 | 66 | 255 |
| 1 / 233 / 7 | 同上 | 88 | 255 |
| 1 / 236 / 0、237 / 0 | ST row 83、85 | 66、88 | 255、255 |

最初のADDと後半のMUXは同じ物理TEMP番号を別の用途に再利用している。row 83では8ビット値66がMUX入力まで正しく計算され、条件だけが `0x4000` になる。row 85は同様に値88が正しく、ゼロ比較の結果だけが変わる。符号拡張、算術シフト、飽和定数、重みを変更する根拠は得られなかった。出力の初発はパイプラインの有効化後のtick 4。

### 修正と検証

- `hardware/rtl/soc/soc_tang138k_top/PSC_AE350_PLE.sv` 193–250行で8バンクのTEMPを同期読出しに変更した。新たなレーンタグとバンク番号をデータと揃えて返す。キャッシュへの返却開始時に先頭行を読み、受理されたときだけ次行に進む。命令、アドレス、PE演算、状態RAM、OSの完了待ち条件は維持した。合成後の当該モジュールはSDPB 8個、RAM16SDP4 0個。効果は実機で要確認。
- `hardware/sim/testbench/ae350_temp101_tb.sv` は通常時と読出し誤り注入時のADD、比較、MUX、全128語の反転パターンとストール下の保存・再読出しを検証。既存の `ae350_temp_tb.sv` で混在アクセス、同時競合、スカラアクセス、フラッシュも合格した。
- EXTSバスモデルで元NNPLE命令を各2回、通常とDDR競合ありで実行し、全64 tickの4出力と診断時の内部100語が原始SVと一致。合成後のPLE部分の機能シミュレーションも64 tick一致。CPUのハードマクロと配線遅延の動作はモデル外。通常試験のPLE busy平均は旧29345.28から新30125.51クロック/tickへ増加。これはシミュレーションでのPLE内部カウンタ値。新しいビットストリームのAE350実測値は未取得。
- CPU版とPLE版はI/D有効カーネルのUnicorn起動モデルで比較。実物のカーネルとELFをロードし、MMIOの読出し値はRTLで照合済みの値を供給、ポーリングは即完了とした。NNCPU、NNPLE、NNALTは各64 tick×2、COUNTER、CNTPLE、ALU、ALUPLEは各32 tick×2一致。NNDIAGとNNDIAG2も各2回全項目ゼロ。新規のキャッシュ共有は導入していない。実機におけるキャッシュ内データの一貫性の証明は含まない。
- SNNCPUとSNNPLEは既存の `spiking_neural_network_ple.sv` の32ニューロンタイルで同じ10万ニューロンを8ステップ更新する。入力は `user_rtl/spiking_neural_network/evaluate.py` のSWEEPS、初期値は全ゼロ。クロック版SVの全900009エッジとRustを同じ期待値で照合。小さいELFメモリに収めるため、タイルごとに8ステップを処理して各ステップの更新前の末尾発火を次のタイルに渡す。前の発火の影響は1ステップで隣の1ニューロンまでのため、先頭タイルの折返し用ビットは最後の32ニューロンだけを事前に8ステップ評価して生成できる。この条件では期待値が32ニューロンごとに反復することをビルド時に全件確認して格納し、実行時は全3125タイルを計算・照合する。起動モデルで各20万語一致、発火数は25000、12500、25000、0、50000、50000、0、0。SNNは正しさを検査する無指定速度のELF。速度計測用のアプリではない。

### 再実行

```bash
F=report/ple-temp-20261221
t=hardware/rtl/soc/soc_tang138k_top
mkdir -p tmp
w=$(mktemp -d "$PWD/tmp/ple-check.XXXXXXXX")
export CCACHE_DIR="$w/ccache"
iverilog -g2012 -s ae350_temp101_tb -o "$w/mini" hardware/sim/testbench/ae350_temp101_tb.sv "$t/PSC_AE350_PLE.sv" hardware/rtl/accelerator/ple/src/ple_pe.sv
vvp "$w/mini"
vvp "$w/mini" +fault
iverilog -g2012 -s ae350_temp_tb -o "$w/oldtest" hardware/sim/testbench/ae350_temp_tb.sv "$t"/PSC_AE350_PLE{,_cache}.sv
vvp "$w/oldtest"
make -C hardware/sim -f makefiles/Makefile.tang138k.cpu simulate_AE350_BUS simulate_AE350_COUNTER build_AE350_SV TEST_BUILD_ROOT="$w" >"$w/build.log"
exe=$(sed -n 's/^BENCH_EXE=//p' "$w/build.log")
python3 -B SV2Rust/ple/test_regression.py
python3 -B hardware/sim/python_tool/test_ple_stream_group.py --work "$w/group" --exe "$exe"
python3 -B hardware/sim/python_tool/test_ae350_nn.py --work "$w/nn" --exe "$exe" --elf "$F/sd/NNPLE.ELF"
python3 -B hardware/sim/python_tool/build_ae350_diag.py --work "$w/diag" --elf "$F/sd/NNPLE.ELF" --exe "$exe"
python3 -B user_rtl/spiking_neural_network/build_pscos.py --work "$w/snn" --exe "$exe"
python3 -B "$F/inject.py" "$w/old-injected"
make -C software/os_rust smoke-tang138k
python3 -B "$F/replay.py"
```

旧RTLへの故障注入は、変更前のソースを保存した `report/ple-temp-20261221/inject.py` を使う。旧レポートのinject.pyは変更前のツリー専用。

### 実機追試　NNDIAG2・NNALT・SNNPLE

提供された旧検証版でのログを `report/ple-temp-20261221/` の `board-nndiag2.log`、`board-nnalt.csv`、`board-snnple.log` に転記した。修正後のブロックRAM版はまだ測定していない。

- NNDIAG2で通常パターンの全128語と反転パターンの先頭64語が一致。反転パターン後半のうち、TEMP[101]だけが `02e22bab` → `02e26bab`。XORは `00004000`。この読み戻しでbit 14が0から1に変化したことを実機で確認した。診断は即値命令の書込みから出力命令、MMIO読出しまでを含む。物理メモリのセルだけを直接測定したものではない。
- 出力は34/64 tick不一致。表示された内部の10例と最初の2出力はbit 14を常に1にした注入モデルと一致した。一方、今回は `[68,0,1628,712,0]` と `[0,72,522,0,0]`。先の実機NNDIAGおよび注入時よりhidden1が4語、hidden2が合計44語少ない。繰り返しの全アクセスで固定されているとは断定できない。
- NNALTの提供ログ1回は64 tickの4出力すべてが原始SVに一致した。実機平均382294.81 clk/tick（800 MHz設定、I/D有効、64 tick）。SNNPLEの提供ログ1回は20万語の誤り0、発火数も8ステップとも一致。SNNCPUの実機測定は未実施。
- `uses.py` はELFに含まれるVLIW命令を照合する。共通の起動時クリアを除く演算プログラム内で、NNPLEではTEMP[101]を読むオペランド30個、書く命令18個。NNALTはどちらも0個、SNNPLEの最大TEMPは50。故障注入RTLでもSNNの事前計算と代表タイルの計16入力が2回一致した。NNALTは割当てに伴い命令配置も変わるため、単独での原因確定には使わない。

### 実機での合否確認

合成したFPGA候補は通常データ経路のSTAを確認してから使用する。起動ログで `IC_EN=1 DC_EN=1` を確認する。下記の前半4コマンドは再起動を挟まず2回ずつ実行し、UARTをまとめて保存する。NNALTは比較用。NNPLEの合格判定には使わない。

```text
fabric_run NNDIAG2.ELF
fabric_run NNDIAG.ELF
fabric_run NNCPU.ELF
fabric_run NNPLE.ELF

fabric_run COUNTER.ELF
fabric_run CNTPLE.ELF
fabric_run ALU.ELF
fabric_run ALUPLE.ELF
fabric_run SNNCPU.ELF
fabric_run SNNPLE.ELF
```

```bash
F=report/ple-temp-20261221
python3 "$F/signature.py"
python3 "$F/uses.py"
python3 "$F/check_uart.py" --acceptance uart.log
```

`check_uart.py` は `fabric_run: loading` から `fabric_run: exit` までの各実行を抽出し、NNの無効tickを含む各出力を `rtl/golden.csv` と比較する。NNDIAGとNNDIAG2は全項目ゼロ、NNCPUとNNPLEは各64 tickの完全一致が必要。COUNTER、ALU、SNNを含めた場合もチェックする。比較器は起動モデルのログを使い、正常系とtick 4の1ビット誤りを検証した。
