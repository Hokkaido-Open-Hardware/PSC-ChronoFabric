# 2026-12-21 作業記録　Tang Mega 138K のPLE演算不一致

対象はPSC-ChronoFabric、AE350 800 MHz設定、AHB 50 MHz、PLEとDDRユーザー側80 MHz、PSC-OS Rust S-mode。直近の診断はI-CacheとD-Cacheを有効にした状態で実施した。開始時のリビジョンは `a5ff3055`。詳細な[調査記録と再実行手順](tang138k-nnple-repro.md)も参照。

## 結論

**旧FPGAのTEMP[101]でbit 14の読出し異常を実測した。** 該当番号の割当てを除いた診断用NNALTは、実機で64 tickの全256出力語が原始SystemVerilogと一致した。通常のNNPLEを合格とするには、修正後のFPGAと通常のELFでの再測定が必要。

初期の9件の実行間変動、タイミング対策後の安定した34件の不一致、今回のTEMP読出し異常は別々の観測として扱った。最初の変動原因や、どの物理セル・配線で誤ったかは確定していない。

## 配置配線と書き込み可否

**実機用の新しい .fs は未完成。** 同期RAM版で配線できた10件の全候補が80 MHzを下回った。リセット解除の保留を適用しても通常データ経路に違反が残る。周波数、0.200 nsのsetup不確かさ、CDC制約は変更していない。旧版での実機確認には当面 `fabric_run NNALT.ELF` が使える。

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

GUIのmap 1では最初にネットリスト不足で停止。合成から再実行して247本未配線（PR0004）。最良のfan16でも、PLE内部のphaseからPEへの経路が−2.451 ns、HDMIのデータ経路が−2.469 ns。実装全体の配置に依存し、TEMP読出しだけを調整しても解決を保証できない。次はPLEのphase配布とPE、DDR制御部の相対配置を検討する。クロックや制約を緩めた候補は採用していない。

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
