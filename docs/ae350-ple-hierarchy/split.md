# AE350 800 MHz、PLE 60 MHz、DDR3 400 MHz

**HDMI なしで目標達成**。8 PE、L1 256 行、L2 256 KiB。配線後 Fmax は PLE 60.730 MHz、DDR3 ユーザー側 100.335 MHz。[実装結果](#gowin-配置配線)と[保存ファイル](#保存した実機検証候補)を参照。[SNN の実機測定結果](../../README.md#tang-mega-138k-の-snn-実機測定)では 754,064.50 busy clk/sweep で RTL と一致し、全状態の回収込みで 41.93 Hz を記録した。

## クロックと転送

```text
50 MHz → AE350 PLL ──┬─ CORE 800 MHz
                    ├─ EXTS / APB 50 MHz
                    └─ 80 MHz → PLL ×15 ─┬─ /12 → DDR 参照 100 MHz
                                         ├─ /20 → PLE 60 MHz
                                         └─ /3  → DDR 400 MHz → PHY /4 → clk_x1 100 MHz

EXTS 50 → 既存 MMIO CDC → バス 100 → MMIO CDC → PLE 60 → L1・L2
                                ↑                          │
DDR3 ← コントローラ ← AXI 100 ← CacheAXI ← ライン CDC ←─────┘
APB 50 ← 既存の 2 段同期器 ← PLE 完了 IRQ
```

8 PE、命令 L1 は各 256 行、共有 L2 は 256 KiB、8 バンク、1 ライン 256 bit。CPU の PLL と CPU 用 DDR ブリッジは維持した。ボードトップで `PSC_PLE_60_DDR_400` を選択すると、Gowin_PLL の CLKOUT1 を PLE 専用に用いる。センサ用 PLE_CLK 入力とは独立。100 MHz 側にはタイマー、UART、SD、LCD、I2S、DMA、AE350 DDR_H、AXI、表示用読出しを残し、CLK_FREQ を 100 にする。DDR の参照クロックと PHY の出力は同じ周波数でも別ネットである。

`PSC_AE350_PLE_cdc` は要求・応答のトグルを各 2 FF で同期する。送信側でデータを登録し、相手が同期後に一括で取り込む。最初の同期 FF の D 入力だけを非同期扱いとし、データには受信側の 1 周期分の最大遅延を指定する。同期 FF 間もタイミング解析対象。PHY 分周器と PLL 出力の位相一致を前提にしない。両側とも DDR 初期化と PLL ロックを待ち、リセットの解除を各ドメインで同期する。

|経路|要求|応答|受理規則|
|---|---|---|---|
|100 → 60 MHz|書込みフラグ・9 bit オフセット・32 bit データ|32 bit|MMIO valid を ready まで維持し、応答を消費するエッジで再発行しない|
|60 → 100 MHz|書込みフラグ・32 bit アドレス・256 bit ライン|256 bit|CacheAXI に 1 クロックだけ valid を出し、アドレスとデータは応答まで保持する|

各経路で未完了要求は 1 件。両方向を独立させたため、MMIO の完了待ち中にも L2 の補充・dirty 書戻しが進む。AXI は 32 bit × 8 beat、INCR のまま。60 MHz 側で L1・L2・TEMP の処理、busy 計数、命令フェッチ、各種キャッシュ統計を行う。MMIO カウンタは PLE 端点のクロックを数え、CPU 側の CDC 往復全体を含まない。

## RTL シミュレーション

Verilator の EXTS バスモデルと DDR3 機能モデルを使用。AE350 の命令実行、OS、実メモリの物理的なタイミングは含まない。同じトレースと演算結果を使い、初期化を除き、最初の tick を含む。旧構成は PLE とバスがともに 80 MHz。詳細は [CSV](split.csv) に記録した。

|テスト|tick 数|平均 busy clk/tick、両構成共通|旧 µs/tick|新 µs/tick|
|---|---:|---:|---:|---:|
|CNTPLE|32|227.781|4.673|6.494|
|ALUPLE|32|716.750|11.279|15.450|
|タイル版 SNNPLE|16|5,440.500|76.478|103.240|
|NNPLE|64|16,191.750|206.425|275.796|

常駐 SNN は 100,000 ニューロン × 8 sweep。データ転送を含む値は初期設置を除き、起動、完了待ち、全状態読み戻しを含む。

|平均値|旧 80 / 80 MHz|新 60 / 100 MHz|
|---|---:|---:|
|busy clk/sweep|754,064.5|754,064.5|
|メモリ待ち条件 clk/sweep|64,032.5|64,032.5|
|busy ms/sweep|9.42581|12.56774|
|起動から完了応答 ms|9.43064|12.57490|
|全状態読戻し ms|5.35162|8.02268|
|合計 ms/sweep|14.78226|20.59758|
|全状態読戻し込み Hz|67.65|48.55|
|更新数/秒|6,764,865|4,854,939|

HDMI の有無で常駐 SNN の 8 sweep の全計数値は一致。上の 4 トレースは HDMI ありの値。HDMI なしでは NNPLE の最初の tick のみ 20 ns 長く、平均は表と同じ丸め値だった。

どちらも測定中の DDR 補充・書戻しは 0 回。キャッシュに収まるため、DDR の高速化による短縮は見られない。busy の増加は同一サイクル数を 60 MHz で実行した結果。全状態の 25,000 語の読戻しは平均 214.06 ns/語から 320.91 ns/語に増加した。差には追加 CDC と各クロック周期の変化を含む。CPU 版 E2E 238.37 Hz は過去の実機値であり、新構成での実機比較は上記 README を参照。

CDC 単体は相対位相 8 通り、各 1,024 MMIO と 1,024 ラインの同時試験。応答待ち 0～16 サイクル、途中リセット、全データの照合、重複検出を含む。チップ試験では 1 µs の立上り数を検査。COUNTER 相当の 32 tick、タイマー・UART・PLE 割り込み、DDR_H、DMA、flush、dirty eviction、NNPLE の出力・状態、NNDIAG 系のトレース、グループ実行、常駐 SNN を照合した。機能シミュレーションではメタステーブルの発生確率や DDR 信号品質は評価できない。

## Gowin 配置配線

Gowin EDA V1.9.12.03、GW5AST-LV138PG484AC1/I0 Rev B。CPU 1.250 ns、PLE 16.666 ns（丸めにより制約 60.002 MHz）、DDR3 PHY 2.500 ns、ユーザー側 10.000 ns。PLE とユーザー側の setup uncertainty は各 0.200 ns。表の周波数は配線後 STA の Fmax、余裕は各ドメイン内の最小 setup slack。[集計 CSV](split-sta.csv) にリカバリ、リムーバル、最小パルス幅も記録した。

|HDMI|合成目標|PLE MHz / ns|DDR ユーザー MHz / ns|Logic|LUT|FF|BSRAM|判定|
|---|---|---:|---:|---:|---:|---:|---:|---|
|なし|timing|60.730 / +0.200|100.335 / +0.033|76,367|73,862|33,026|185|合格|
|なし|area|54.634 / −1.638|86.147 / −1.608|67,569|65,059|32,703|185|setup 違反 250 件|
|あり|timing|55.502 / −1.351|88.009 / −1.362|77,791|74,853|33,361|193|setup 系 314 件、最小パルス幅 −0.846 ns|
|あり|area|—|—|69,069|66,130|33,033|193|PR0004、224 本未配線|

HDMI あり・timing は recovery も −1.475 ns。面積優先の HDMI なし試行は STA 出力後に旧シェルスクリプトが異常終了したため、保存したレポートに対して判定を再実行し、未達を確認した。

**HDMI なし・timing** の Logic は 76,367/138,240（Gowin 表示 56%）、BSRAM は 185/340。解析対象 110,499 端点、setup / hold 違反は各 0 件。最小 hold は PLE +0.169 ns、ユーザー側 +0.184 ns。全体の recovery +4.099 ns、removal +0.341 ns、最小パルス幅の余裕 +2.099 ns。リセット・パルス幅の違反を許容する旧ビルドの判定例外は分離構成には適用しない。

- PLE 最長は `u_soc/u_ple/u_engine/packet_369_s0/Q` → `errors_q_5_s0/SET`。100 MHz 側は DDR PHY の data_lane_gen[0] 内 `dqts_r_s0/Q` → data_lane_gen[3] 内 `oserdes_gen[5].u_oser8_mem/TX0`。余裕は 33 ps。再配置時は必ず再判定する。
- 両クロックは PRIMARY 配線。合成後に PLL の分周値、両 CDC の同期 FF とクロック、TEMP の SDPB 8 個を照合。データレジスタは MMIO 42/32 bit、ライン 276/256 bit。ラインアドレスの固定ビットが合成で除去された。setup 上位 600 経路に新しい CDC のデータ束は含まれず、個別の実配線遅延は未取得。トグル同期の成立はプロトコル、データ保持、SDC、位相を変えたシミュレーションで確認した。
- TA1132（FLASH_SPI_CLK、LCD 分周クロック）、PR1014（sys_clk_d、Flash SPI 入力の汎用配線）が残る。STA 合格は制約の対象範囲に限る。DDR3 の実機校正、信号品質、SPI 起動、LCD は未確認。

## 保存した実機検証候補

リポジトリ内のローカル保存先は `report/ae350-ple60-ddr400/`。後日、Gowin の作業プロジェクトにも HDMI なしの timing 版と同じソース・制約・設定・保存済み成果物を反映した。

- `pnr/headless-timing/PSC-ChronoFabric_TANG138K.gprj` が独立した FPGA プロジェクト。RTL、PLL、DDR3 IP、CST、SDC を同梱。ビルド設定は同じディレクトリの `build.tcl` を使用する。GUI の初期設定で再合成したときの配置は保証しない。
- `pnr/headless-timing/impl/pnr/PSC-ChronoFabric_TANG138K.fs` の SHA-256 は `2e4f726f91339c0750c48184a30a724db876a84bedc602decd6c091700440b79`。同じ場所に .bin、.rpt.txt、_tr_content.html がある。失敗した試行の .fs は使用しない。
- `PSCBOOT/` は 800 MHz 用の常駐対応 KERNEL.MEM、USER.MEM と ELF 9 本。うち SNNCPU、SNNPLE は今回再ビルド。SNNPLE の busy は 60 MHz、E2E は CPU 800 MHz で換算する。旧版の 80 MHz 用 SNNPLE は使用しない。

Unicorn 2.1.4 で PSC-OS を起動し、FAT32 から 9 本の ELF を読み込んで実行した。HDMI なしの RTL ログと参照出力を使用した MMIO 再生照合は 341,749 件一致、全アプリ exit 0、SNN は CPU、PLE ともに不一致 0/200,000 語。SNNPLE の表示も 754,064.50 clk/tick、79.57 Hz を確認した。再生試験の CPU サイクルは性能評価には使わない。ローカル記録は `verify-replay.log`。依存パッケージを用意した環境で `python3 -B report/ae350-ple60-ddr400/replay.py 256` で再実行できる。

### 実機での確認手順

1. `pnr/headless-timing/` で `sha256sum -c SHA256SUMS` を実行。保存先の直下で `sha256sum -c PSCBOOT.sha256` を実行。SPI、LCD の警告を点検し、元のボード用ファイルと SD を退避する。
2. [ボード説明](../../board/PSC-ChronoFabric_TANG138K/README.md)に従い GPIO UART を 3.3 V、115200 bps で接続する。検証用 SD に PSCBOOT の .MEM と .ELF を揃え、最初は FPGA の SRAM に一時ロードする。HDMI 出力はない。
3. DDR 初期化完了と PSC_OS 起動、UART、SD、タイマーを確認。`coremark` の CRC と外部時計での経過時間を確認する。CPU 設定表示は周波数の実測値ではない。
4. `fabric_run COUNTER.ELF`、ALU、CNTPLE、ALUPLE、NNPLE、NNDIAG、NNDIAG2 を実行して参照値と終了コードを確認する。SNNCPU と SNNPLE は 8 sweep、各 100,000 更新で不一致 0、PASS を確認。busy、全状態読戻し込み E2E、外部時計の実時間を別々に記録する。

## 再実行

既定の 80 MHz 構成は維持した。以下をリポジトリ直下で実行する。ローカル検証記録は `report/ae350-ple60-ddr400/` 以下。

```bash
mkdir -p tmp
work=$(mktemp -d "$PWD/tmp/ple60.XXXXXXXX")
sim=hardware/sim
snn=user_rtl/spiking_neural_network
bench=(make -C "$sim" -f makefiles/Makefile.tang138k.cpu PSC_PLE_60_DDR_400=1 TEST_BUILD_ROOT="$work")
"${bench[@]}" simulate_AE350_PLE_CDC simulate_AE350_COUNTER
"${bench[@]}" build_AE350_SV 'AE350_BENCH_FLAGS=-DPSC_DISABLE_HDMI -DAE350_HIERARCHY -DAE350_CACHE_PROFILE' > "$work/build.log"
exe=$(sed -n 's/^BENCH_EXE=//p' "$work/build.log")
python3 -B "$snn/build_pscos.py" --exe "$exe" --work "$work/apps" --resident --cpu-mhz 800 --ple-mhz 60
python3 -B "$snn/test_resident.py" --exe "$exe" --installed "$work/apps/SNNPLE.txt" --work "$work/ring"
python3 -B "$sim/python_tool/test_ple_stream_group.py" --exe "$exe" --work "$work/groups"
python3 -B "$sim/python_tool/build_ae350_diag.py" --exe "$exe" --elf report/ae350-ple60-ddr400/PSCBOOT/NNPLE.ELF --work "$work/diag"
bash hardware/rtl/tang138k/timing/rebuild.sh --split-headless-timing
```

`--split-headless` では HDMI 表示を除外する。HDMI 表示付きは `--split` を使う。各オプションに `-timing` を付けると合成目標を timing に切り替える。Gowin EDA 1.9.12.03 で IP 生成 Tcl が異常終了したため、既に生成済みの 138B 用 400 MHz DDR3 IP を使用した。既定の参照先は `../Gowin/PSC-ONE_TANG138K/src/ddr3_memory_interface`。別の環境では `DDR400_IP_DIR` で指定する。元の IPC と MEMORY_CLK 以外が一致することを検査し、暗号化された IP 本体を含めて隔離プロジェクトへコピーする。PLL はアーカイブ由来の設定・モジュール・ロック初期化係数を変更する。

## 変更箇所

- `hardware/rtl/tang138k/top/PSC_ONE_138K_Chip.v`、`hardware/rtl/soc/soc_tang138k_top/PSC_ONE_138K_SOC.v`、`PSC_AE350_PLE.sv` にクロック選択と CDC を追加。ボードトップと同じディレクトリの `PSC_ONE_138K_Chip_sim.v` も HDMI なしに対応。
- `hardware/rtl/tang138k/timing/{rebuild.sh,prepare_split.py,check_data.py}` と `hardware/sim/python_tool/report_gowin_timing.py` で IP・制約の生成と PLL、同期器、3 クロックの判定を行う。Yosys 用の `hardware/rtl/tang138k/timing/tang138k_ple_timing.sv` と `hardware/sim/makefiles/tang138k.nextpnr.mk` も容量指定に対応。
- `hardware/sim/makefiles/Makefile.tang138k.cpu`、`hardware/sim/testbench/ae350_{bus_tb.sv,ple_cdc_tb.sv,sv_bench.svh,cache_profile.svh,hierarchy_profile.svh}` に試験と計数クロックの選択を追加。
- `user_rtl/spiking_neural_network/{build_pscos.py,pscos.rs,resident.rs}` で PLE busy の換算を選択する。SNNPLE.ELF の生成時は 60 MHz を明示し、CPU 時間の換算は 800 MHz を維持する。
- `docs/ae350-ple-hierarchy/` の README、実装記録、分離構成の本資料・CSV、旧 80 MHz 試行の記録と `board/PSC-ChronoFabric_TANG138K/README.md` に比較結果を記載。
