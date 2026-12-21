# 2026-12-21 作業記録　Tang Mega 138K のPLE演算不一致

対象はPSC-ChronoFabric、AE350 800 MHz設定、AHB 50 MHz、PLEとDDRユーザー側80 MHz、PSC-OS Rust S-mode。直近の診断はI-CacheとD-Cacheを有効にした状態で実施した。開始時のリビジョンは `a5ff3055`。詳細な[調査記録と再実行手順](tang138k-nnple-repro.md)も参照。

## 結論

**旧FPGAのTEMP[101]でbit 14の読出し異常を実測した。** 該当番号の割当てを除いた診断用NNALTは、実機で64 tickの全256出力語が原始SystemVerilogと一致した。通常のNNPLEを合格とするには、修正後のFPGAと通常のELFでの再測定が必要。

初期の9件の実行間変動、タイミング対策後の安定した34件の不一致、今回のTEMP読出し異常は別々の観測として扱った。最初の変動原因や、どの物理セル・配線で誤ったかは確定していない。

## 同期RAM版の合成と配置配線

**通常データ経路は80 MHzに合格。** `47e01fa5` からの追加作業で、8 PE、64 KiBキャッシュ、TEMPの同期SDPB 8個を維持して `.fs` と `.bin` を生成した。実機は未接続で、書き込みも実施していない。リセット解除とHDMIの違反が残るため、実機評価用の候補として扱う。

Gowin V1.9.12.03、GW5AST-LV138PG484AC1/I0 rev B。map 4、配置3、配線0、最大ファンアウト20、route_maxfan 80。ピン割当て、SDC、クロック、`clk_x1` のsetup不確かさ0.200 nsは変更していない。以下は配置配線後のSTAで、全体setupにはrecoveryの端点も含む。

| 試行 | clk_x1 MHz | clk_x1 setup / hold | 全体 setup / hold | 判定 |
|---|---:|---:|---:|---|
| g20 タイミング優先 | 70.091 | 613 / 0 | 627 / 0 | setup未達 |
| a20 面積優先 | 80.157 | 0 / 0 | 12 / 64 | SPI Flashのhold違反。配置のみ使用 |
| far 初段配置を再利用 | 79.847 | 4 / 0 | 16 / 0 | setup最悪−0.024 ns |
| pin5 初段配置を再利用 | **80.006** | **0 / 0** | **12 / 0** | 通常データ経路合格 |

- 共有の `ple_sdram.sv` に `STREAM_BATCH` への遷移・復帰と同時に更新する1ビットの実行信号を追加した。`PSC_AE350_PLE.sv` ではMMIOペイロードの取込み条件からエンジンのready判定を分離した。`ae350_bus_tb.sv` で実行信号と状態の一致、受理時の要求保持を検査する。命令形式、演算、待ちサイクル、CPUとOSは変更していない。
- `hardware/rtl/tang138k/timing/` の `build.tcl` で合成を明示してから配置配線する。面積優先への切替で配置配線後のLogic使用数はg20の70,724から61,118に減少した。最終構成のRegisterは29,980、BSRAMは97。初段でSPI Flashの `spi_in_r_1_s0` から受信シフトレジスタに−0.793 nsのhold違反があった。最終段では初段の `.p` を再利用し、CSTでこの入力レジスタを `R[36:40]C[140:144]` に配置指定した。基板配布用のCSTも同一。新たなタイミング例外は加えていない。
- 最悪の通常setupは `phase_0_s0/Q → arg_b_157_s0/CE` で **+0.001 ns**、holdは **+0.165 ns**。0.200 nsの不確かさを含めた後の追加余裕は小さい。変更後は必ず再判定する。全体setupの12端点は `reset_pipe` 9端点とHDMI OSER10の3端点で、recovery最悪−5.055 ns。HDMI走査バッファの最小パルス幅は−1.348 ns。FlashとLCDの推定クロック（TA1132）、sys_clk_dとFlashの汎用配線（PR1014）も要確認。全チップのSTA合格やAE350内部の動作周波数を保証する結果ではない。
- `rebuild.sh` は両段でプロジェクトに登録された現行RTLを反映し、旧版の共有PLEが混入しないようにした。`check_data.py` でSDPB 8個とsetup不確かさを追加検査し、パルス幅違反の保留対象も既知の走査バッファに限定した。周波数不足、SPIのhold違反、不確かさの欠落、分散RAMへの置換、未知のrecovery・パルス幅違反を拒否することを確認した。

### 追加作業の機能検証

- TEMPの通常・故障注入・競合試験、AE350 BUSとCOUNTER、ストリーム6条件、PLE回帰8件が合格。1、2、4、8 PEの共有エンジンはVerilator lintを完了した。
- EXTSバスモデルで通常とDDR競合を各64 tick×2回実行した。通常NNPLEの全4出力、競合時の内部100語も原始SVと一致。通常のPLE busy平均は **30,125.51クロック/tick**（インストールを除く128サンプル）。変更直前の同期RAM版と同じ。実機の経過時間は未計測。
- 層別診断、TEMP全128語の通常・反転、CNTPLE、ALUPLEを各2回照合した。SNNはRTLとRustの900,009エッジ、PLEの折返しと代表タイルの16 tick×2回が一致した。
- 合成後のPLE部分の機能モデルでNNPLEの内部状態、CNTPLE、ALUPLE、TEMP 4条件とSNNPLEの計8件が一致した。モデルはAXIの代わりにラインメモリを接続し、合成で統合された外部制御端子をテスト用に駆動する。実DDR、CPUハードマクロ、配線遅延は対象外。

### 成果物と再ビルド

ローカルの `report/tang138k-closure-20261221/` 直下に評価用の `PSC-ChronoFabric_TANG138K.fs` と `.bin` を保存。`results.csv` と `trials/` に不採用案を含む結果、`final/` にSTA、`rtl/` と `gate/` に照合結果を保存した。配線できなかった2案と `-inc_pnr` でGowinが異常終了した1案も記録した。隣接するGUIプロジェクト、配布GARとSDカードは更新していない。

```bash
R=report/tang138k-closure-20261221
(cd "$R" && sha256sum -c SHA256SUMS)
python3 -B hardware/rtl/tang138k/timing/check_data.py "$R"/final/*_tr_content.html
bash hardware/rtl/tang138k/timing/rebuild.sh
```

引数なしで初段から再ビルドし、同じSTA結果を確認した。保存した `.fs` のSHA-256は `d4623012cb03700389ec50639f761f2f2b654f1e097bffb40e5945c2e0a79e78`。再生成した `.fs` との差は24行目の生成日時のみ。`.bin` は2回とも `7fc179ad086152862a9aa624f42c5140ea64d2efbb366052f55130de0914ff58` に一致した。

初段のイメージは書き込まない。保存した初段配置を使う場合は、最後のコマンドに `"$R"/seed/*.p` を追加する。機能と速度は[RTL再実行手順](tang138k-nnple-repro.md#再実行)の `build_pscos.py` まで実行し、次のコマンドで集計する。`build` には再ビルドで表示されたディレクトリを指定する。

```bash
awk '/^SAMPLE/ && $2>=0 {n++; total+=$4} END {printf "%d %.2f\n", n, total/n}' "$w/nn/normal.log"
bash "$R/gate/run.sh" "$w/gate" "$build"/final/*/impl/gwsynthesis/*.vg
```

### 実機ログの追試とGowinプロジェクトへの反映

提供された通常の `NNPLE.ELF` の実機ログ1回分は終了コード0。原始SVの期待値と有効34 tick・無効30 tickの4出力すべてが一致した（256/256語）。tick 4も `(1, 41, 65492, 0)` で一致。800 MHz設定のRust E2E実測は最小369,104、平均388,363.63、最大431,420 clk/tick。平均は約485.45 µs/tick、仮想クロック約2.06 kHz。ログからは書き込んだイメージのハッシュとキャッシュ設定を特定できない。複数回の実行とTEMP反転診断は引き続き未確認。

```bash
python3 -B report/ple-temp-20261221/check_uart.py report/tang138k-closure-20261221/board/nnple-01.log
```

独立ビルド後、隣接するGowinプロジェクトの `src/` に `ple_sdram.sv`、`PSC_AE350_PLE.sv`、`PSC_ONE_tang138k_cst.cst` をコピーした。登録された入力49本を現行ソース・制約とv0.9.4のベンダーIPに照合し、全件一致。コピー前の3本はプロジェクト内の `backup/before-closure-20261221.fI6XlQzJ/` に保存した。GUIはタイミング優先・map 1・初段配置の再利用なしのまま。GUIの `impl/pnr/` にある旧イメージは更新していない。上記の80.006 MHzを再現するには `rebuild.sh` を使う。

## 追加作業前の配置配線結果

初回調査では、同期RAM版で配線できた10件の全候補が80 MHzを下回った。リセット解除の保留を適用しても通常データ経路に違反が残る。周波数、0.200 nsのsetup不確かさ、CDC制約は変更していない。旧版での実機確認には当面 `fabric_run NNALT.ELF` が使える。

Gowin V1.9.12.03、GW5AST-LV138PG484AC1/I0 rev B。下表は配置配線後の結果。設定はmap 4。再利用ありの配置は12月20日の `timing/base.p`。全体の違反数にはリセット解除も含む。

| 試行 | 配置 / 配線 | 最大ファンアウト | 配置再利用 | clk_x1 MHz | clk_x1 setup / hold | 全体 setup / hold |
|---|---|---:|---|---:|---:|---:|
| fan16 | 3 / 0 | 16 | なし | 66.883 | 1051 / 0 | 1076 / 46 |
| fresh | 3 / 0 | 20 | なし | 64.371 | 2312 / 0 | 2325 / 24 |
| route2 | 3 / 2 | 20 | なし | 63.802 | 2447 / 0 | 2460 / 39 |
| fresh2 | 2 / 0 | 20 | なし | 62.501 | 2405 / 0 | 2426 / 0 |
| place0 | 0 / 0 | 20 | なし | 60.290 | 3151 / 0 | 3193 / 64 |
| fresh4 | 4 / 0 | 20 | なし | 58.043 | 2233 / 0 | 2248 / 64 |
| fresh1 | 1 / 0 | 20 | なし | 57.022 | 1721 / 0 | 1767 / 64 |
| base2 | 3 / 2 | 20 | あり | 46.881 | 2374 / 0 | 2389 / 0 |
| ram | 3 / 0 | 20 | あり | 40.338 | 2966 / 0 | 2979 / 0 |
| fan28 | 3 / 0 | 28 | なし | 39.578 | 8028 / 0 | 8033 / 0 |

GUIのmap 1では最初にネットリスト不足で停止。合成から再実行して247本未配線（PR0004）。最良のfan16でも、PLE内部のphaseからPEへの経路が−2.451 ns、HDMIのデータ経路が−2.469 ns。実装全体の配置に依存し、TEMP読出しだけを調整しても解決を保証できない。この結果からPLEのphase配布とPE、DDR制御部の相対配置を検討した。クロックや制約を緩めた候補は採用していない。

詳細はローカルの `report/ple-temp-20261221/timing/results.csv` と試行別ディレクトリに保存した。fan16の圧縮ファイルは記録用で、実機には書き込まない。タイミングを再確認する場合は以下を使う。後者は未達のため非ゼロで終了する。

```bash
F=report/ple-temp-20261221
python3 hardware/sim/python_tool/report_gowin_timing.py "$F"/timing/fan16/*_tr_content.html clk_x1
python3 hardware/rtl/tang138k/timing/check_data.py "$F"/timing/fan16/*_tr_content.html
```

## 実機での切り分け

| 試験 | 観測 |
|---|---|
| 12月20日版FPGA、通常のNNPLEを2回 | 2回の出力は一致。有効34件で両スコア、14件でclass1がSVと異なる。out_validは64件一致 |
| NNDIAG | 初発はtick 1のhidden1 row 83と85。期待66と88に対して両方255 |
| NNDIAG2 | 出力34/64不一致。通常と反転の計256語のうち、反転時のTEMP[101]だけが `0x02e22bab` → `0x02e26bab` |
| NNALT | 入力、重み、8レーンを維持。実機1回、64/64 tick全出力一致。平均382294.81 clk/tick |
| SNNPLE | 実機1回、10万ニューロン×8ステップ。20万語の差は0。発火数は25000、12500、25000、0、50000、50000、0、0 |

旧RTLの作業コピーに `TEMP[101] | 0x4000` を読出し時だけ注入した。通常NNPLEの全出力が旧実機の64 tickと一致し、NNDIAGの層別エラー件数も再現した。通常パターンは `0xfd1dd454` でbit 14が元々1だったため、最初のTEMP診断は異常を見逃した。

| [score, h1, h2, h3, valid] | rows 0–63 | rows 64–99 |
|---|---|---|
| NNDIAG実機および固定故障モデル | [68, 0, 1649, 712, 0] | [0, 76, 545, 0, 0] |
| NNDIAG2実機 | [68, 0, 1628, 712, 0] | [0, 72, 522, 0, 0] |

NNDIAG2の表示した内部10例と最初の2出力はモデルと一致したが、hidden1は4語、hidden2は合計44語少ない。全アクセスで常に1になるという仮説には限界がある。64行の区切りは診断のSYS_PLE出力上限による。通常実行のスコア差はこの分割を使わない場合にも発生する。

## 最初に異なる演算と修正

- 旧 `hardware/rtl/soc/soc_tang138k_top/PSC_AE350_PLE.sv` 221、233–238行がTEMPの非同期読出し。101番はbank 5、row 12、bit 14は `bank_data[174]`。変更前のソースはローカルレポートの `before.sv` に保存した。
- 故障注入時、tick 0のPC 21 lane 3がstate[22]を一時格納した後、PC 22 lane 5のADDの第2入力が0から16384に変わる。リセット中のためこの差は外に出ない。tick 1のPC 233 lane 0と7では正しい66と88が選択器に届くが、条件が非ゼロとなり上限値255を選ぶ。比較・選択は `hardware/rtl/accelerator/ple/src/ple_pe.sv` 117、126–128、171行。外部で最初にずれるtick 4は期待 `(1,41,65492,0)`、実機 `(1,513,65046,0)`。
- 修正版 `PSC_AE350_PLE.sv` 193–250行ではTEMPを8個の同期ブロックRAMに変更。レーンとバンクを読出しデータに合わせ、書戻しは受理時だけ次行へ進めた。アドレス、演算、命令形式、BUSY完了条件を維持した。固定待ちやTEMP番号の予約は加えていない。
- 共通クリア後のプログラムでNNPLEは101番を30か所で読み18か所で書く。NNALTは読書きとも0か所。SNNPLEの最大TEMP番号は50。NNALTの命令配置も変わることから、原因の判断には反転パターン試験も使った。

## 修正候補の検証

| 対象 | 結果 |
|---|---|
| 最小RTLテストと既存TEMPテスト | 通常、故障注入、全128語の反転、ストール、フラッシュ、競合に合格 |
| EXTSバスモデル | NNPLEを通常とDDR競合条件で各2回。全64 tickの全4出力、競合時の内部100語もSVと一致 |
| 合成後のPLE部分 | map 4の機能モデルで64 tickと内部状態が一致。配線遅延と実DDRはモデル外 |
| 回帰 | AE350 BUS、COUNTER、DDR AXI、ストリーム6条件、PLE回帰8/8合格。8 PEで6回路各1024 tick一致。1 PEでは4回路一致、大規模NNの2回路は命令容量超過 |
| OS・ELF起動モデル | NNCPU、NNPLE、NNALTは各64 tick×2一致。NNDIAGとNNDIAG2は各2回全項目0。COUNTER、CNTPLE、ALU、ALUPLEは各32 tick×2一致 |
| 未確認 | 修正版での実機、I-Cache無効・有効別の繰返し、実機のキャッシュ属性、実DDR3競合、起動ごとの物理状態 |

UnicornでのMMIO応答は検証済みのRTLログを再生し、ポーリングは即時完了とした。実機でのキャッシュ整合性は証明できない。PLE専用領域はOSから予約され、入力と結果はSYS_PLE経由。NNの通常試験でPLE内部のbusyは平均29345.28から30125.51クロック/tickへ増えた。AE350側の実測クロックとは異なる。

## SNNの速度

実機のSNNPLEログには時間がない。バスモデルのインストール、折返し用8回、代表タイルの8回を計測し、代表タイル分だけ3125倍した。旧RTLの故障注入モデルで約3.316秒/8ステップ、平均414 ms/ステップ、約2.41ステップ/秒（約24.1万ニューロン更新/秒）。同期RAM版のモデルで約3.402秒/8ステップ。どちらもCPUのシステムコール、比較処理やUARTの時間は含まない外挿値。

実機計測用の `report/ple-temp-20261221/measure/SNNTIME.ELF` はPCに保存した。PSCBOOT上のSNNPLEとSNNCPUは変更していない。計測版の実行コマンドは `fabric_run SNNTIME.ELF`。AE350の64ビットサイクルカウンタを800 MHzで換算する。インストール後の折返し処理、SYS_PLE、全タイル演算、比較と発火数集計を含み、結果表示は除く。起動モデルで全20万語、803334件のMMIOと速度換算式を確認した。

## 変更ファイルと成果物

| ファイルまたはディレクトリ | 作業 |
|---|---|
| `hardware/rtl/soc/soc_tang138k_top/{PSC_AE350_PLE.sv,PSC_ONE_138K_SOC.v,README.md}` | TEMP読出しと返却制御。前段の調査でUART・タイマ割込みも2段同期 |
| `hardware/rtl/tang138k/timing/{build.tcl,rebuild.sh,check_data.py,PSC_ONE_tang138k_cst.cst,PSC_ONE_tang138k_sdc.sdc}` | 独立ビルド、配置設定、STAの合否確認。リセット解除は報告に残す |
| `board/PSC-ChronoFabric_TANG138K/{cst,sdc}/` | 同じCST・SDC |
| `hardware/sim/testbench/{ae350_temp101_tb.sv,ae350_bus_tb.sv,ae350_sv_bench.svh}` | 最小再現、AHB・AXI検査、複数回実行とPEトレース |
| `hardware/sim/python_tool/{test_ae350_nn.py,build_ae350_diag.py,ae350_nn_diag.rs}` | 原始SV照合、反転TEMP試験、診断ELF |
| `user_rtl/spiking_neural_network/{build_pscos.py,pscos.rs}` | SNNCPU・SNNPLEと計測版SNNTIME |
| `software/os_rust/src/{board/tang138k/start.rs,drivers/cache.rs,kernel/kernel.rs}`、`software/os_rust/tools/{ae350_boot.py,verify_images.py}` | 前段の調査でI/D有効化と起動検証を更新 |
| `software/os_rust/README.md`、`firmware/README.md`、`docs/tang138k-nnple-repro.md`、本書 | 起動条件、追試、再実行手順 |

隣接する `/home/haruhiko/Program/Gowin/PSC-ChronoFabric_TANG138K/src` はRTLと制約を反映した。GUIの既存の出力ファイルは以前のビルドのまま。変更前の実機ログ、出力CSV、診断・通常ELF、MEM、合成、配置配線、検証用スクリプトはローカルの `report/ple-temp-20261221/` に整理した。PSCBOOTの対象13ファイルは同期後にハッシュ照合した。追加の計測版だけはPCにある。

## 再現と実機合格条件

リポジトリ直下で次を実行する。最小テスト、RTL回帰とELF再生成は[再実行手順](tang138k-nnple-repro.md#再実行)を参照。

```bash
F=report/ple-temp-20261221
(cd "$F" && sha256sum -c SHA256SUMS)
python3 "$F/uses.py"
python3 "$F/signature.py"
python3 "$F/measure/estimate.py"
python3 "$F/replay.py" --timed
```

実機での合格にはSTAを確認した同一FPGAイメージで `fabric_run NNDIAG2.ELF`、`fabric_run NNDIAG.ELF`、`fabric_run NNCPU.ELF`、`fabric_run NNPLE.ELF` を各2回以上実行する。全項目ゼロ、無効tickを含む全出力一致が必要。まとめて保存したUARTログを `python3 "$F/check_uart.py" --acceptance uart.log` で検査する。併せてCOUNTER、CNTPLE、ALU、ALUPLE、SNNCPU、SNNPLEを実行する。最初のI-Cache比較はD-Cache無効で別途行い、条件を混ぜない。
