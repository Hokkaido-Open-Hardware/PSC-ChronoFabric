# Tang138K の AE350 接続

[Tang 138K の回路別性能と再実行手順](../../../../docs/tang138k-sv-performance.md)に、EXTS のバスモデルと 8 PE を使った一般 SV、連続推論、SNN、Ising の測定結果を掲載した。2026 年 12 月 21 日の再測定では、8 バンク構成の大型ネット連続入力は平均 372.405 µs/tick、10 万ニューロンの SNN 更新は平均 21.730 ms/ステップだった。AE350 の命令実行と OS は計時に含まない。

合成トップは `PSC_ONE_138K_Chip`。実機では `RiscV_AE350_SOC_Top` を使用し、SPI Flashから命令を読み出す。AE350用PLLのロックとDDR3の初期化完了後にリセットを解除する。CPU_V1用のBoot ROMによるDDR3へのコピーは実機では行わない。

[参照デモの構成](https://github.com/phoenix367/tang-mega-138K-Pro-demo/blob/95ba44ae596de0530310d3fcf7fd242c1584565b/doc/01-architecture.md)に合わせ、AE350 IPの命令メモリをSPI Flash、データメモリをCustomizedに設定する。Extended AHB Slave、Extended AHB Master、UART2、RTC、外部割り込みを有効にする。EXTMはアイドル固定。PSCのDMA、HDMI、RGBZは既存のDDR3 AXIポートを使用する。

| 実機の信号 | 設定 | 接続 |
|---|---:|---|
| CORE_CLK | 800 MHz | AE350専用PLLのCLKOUT1。既定は分周1、比較用80 MHzは分周10 |
| AHB_CLK、APB_CLK | 各50 MHz | 同PLLのCLKOUT2、CLKOUT3 |
| RTC_CLK | 10 MHz | 同PLLのCLKOUT4 |
| DDR_CLK、PLE、PSC周辺回路 | 80 MHz | DDR3 IPのclk_out |
| DDR3 memory_clk | 320 MHz | PSC-ONE_TANG138Kのメモリ用PLL |

検証したGowinプロジェクトは `PSC-ChronoFabric_TANG138K`、タイミング制約は `src/PSC_ONE_tang138k_sdc.sdc`。対象デバイスはGW5AST-LV138PG484AC1/I0。SPI FlashとJTAGのピンは実ボードに合わせて別途割り当てが必要。

## アドレスと転送

- DDR_Hの有効範囲は既存の24ビット窓に合わせて `0x00000000–0x00FFFFFF`。各AHB転送を1または2ワードのAXI INCRに変換する。自然境界の8、16、32、64ビット転送に対応し、非整列・範囲外はAHB ERRORを返す。部分書き込みはポート0の単一ワード転送でDDR3のバイトマスクを使う。
- EXTSは `0xE8000000–0xE800FFFF` の32ビット整列アクセスをPSCの `0x10000000–0x1000FFFF` に変換する。PLE以外の未応答は256周辺クロックでエラーにする。例としてLEDは `0xE8004000`、RGBZは `0xE800A000`（`PSC_ENABLE_HDMI_USER_LOGIC` 未定義時は開始を無視し、署名と状態は 0）。タイマーとPSC UARTはEXT_INTのbit 0と1を使う。
- PSC DMAは `0xE8005000` から順に開始（bit 0）、ワード数、転送元、転送先、状態（bit 1がbusy、bit 0がdone）。転送元・先はDDR3窓内に収まる4バイト整列のバイトアドレスを指定する。DMAとCPUのキャッシュ整合性はソフトウェアで管理する。
- CPU_V1の専用命令はAE350には含まれない。CPU_V1向けのELFやSDイメージをそのままAE350の起動イメージとしては使用できない。

## AE350からのPLE制御

FPGA側の `PSC_AE350_PLE` が既存の `ple_sdram` と8個の `ple_pe` を接続する。制御にはEXTS、メモリ転送には実機で空いているブート用AXI ch2を使用する。CPU_V1シミュレーションでは従来どおりCPU側のPLEとブート経路を使う。

EXTSのベースは `0xE800B000`。下表のオフセットはバイト単位で、32ビット整列アクセスを使用する。先頭256バイトは既存のPLEレジスタで、タイルDMAは無効。PLEアクセスは初回のキャッシュ初期化やDDR3応答、実行完了を待つ場合があり、汎用MMIOのタイムアウトは適用しない。

| オフセット | 用途 |
|---|---|
| `+0x00`、`+0x08` | 識別子 `0x504C4531`、PE数 8 |
| `+0x0C` | 書き込みで実行器と割り込み設定をリセット。キャッシュ書き戻しは別操作 |
| `+0x10`、`+0x48` | 状態のbit 0が実行中、bit 1がエラー。エラー番号は後者 |
| `+0x14` | 開始PCを書いて実行 |
| `+0x18`、`+0x1C` | 入力番号、入力データ |
| `+0x20`、`+0x24` | 出力番号、出力データ |
| `+0x28`、`+0x2C` | コードの32ビット語位置（bit 31でVLIW指定）、命令の下位・上位の順に書き込み |
| `+0x38` | tick数 |
| `+0xA4`、`+0xB4` | ストリーム実行開始、完了まで待つ状態読み出し |
| `+0x100` | bit 0は完了保留（1を書いて解除）、bit 1は割り込み許可、bit 2は実行要求の完了待ち（読み出し専用） |
| `+0x104` | 書き込みで実行終了を待ち、全キャッシュ行の書き戻しと無効化が完了してから応答 |

`+0x100` に2を書いて割り込みを有効にすると、実行キューが空になった時点で `EXT_INT[2]` がアサートされる。完了時はエラーの有無も確認し、3を書いて許可を維持したまま解除する。実行完了だけではDDR3への書き戻しは保証されない。

DDR3の `0x00120000–0x0017FFFF` はPLE用に予約する。先頭128 KiBにコード・状態・入出力、続く128 KiBずつにストリームの2面を配置する。既定64 KiBの専用キャッシュは32バイト行を8ビートのAXI INCRで転送する。全行上書き時は既存内容の読み出しを省く。同一語のPE要求をまとめ、同じ行にある異なる語は最大8語まで並列に処理する。行をまたぐ要求は順に処理する。例外として、8 PEのVLIW一時領域（0x00132800–0x001329FF）は初回に16行を取り込み、8バンクを共有32ビットポートで1語ずつパイプライン処理する。この領域へのスカラーアクセスや `+0x104` のフラッシュの前に16行をキャッシュへ戻す。

CPUやDMAと自動で整合性を取らないため、所有権を渡す前に上記の書き戻しを行い、CPU側も必要に応じてキャッシュを清掃・無効化する。ストリームの命令を入れ替える場合はPLEのコード書き込みレジスタを使用し、命令リプレイも無効化する。

## 評価用 L1 と L2

[構成ごとの性能とビルド手順](../../../../docs/ae350-ple-hierarchy/README.md)。`PLE_L1_ROWS` は既定 0、128、256、512 行。旧構成でもストリーム専用の命令再生は利用できる。`PLE_CACHE_KIB` は既定 64、128、256 KiB。以下の拡張は L1 が有効、または L2 が 64 KiB より大きい場合に使用する。ストリーム窓には 8 PE とタイル DMA 無効が必要。

|EXTS オフセット|意味|
|---|---|
|+0x3C、+0x40、+0x60、+0x6C、+0x70|busy、算術レーン数の累積、フェッチ、完了行数、メモリ待ち|
|+0xB8|読み出しで 0x534E4E31。書込みで状態窓の 16 bit ワード番号を設定|
|+0xBC|0x140000 起点の状態データ。読み書き後に自動加算|
|+0xC0、+0xC4、+0xC8|命令行の再利用、通常ロード、算術発行クロック数|
|+0x108、+0x10C|L2 の初回検索ヒット、ミス。再試行を除外|
|+0x110、+0x114|DDR3 読出し、書戻しのライン数。各 32 B|
|+0x118|未応答のレーンを残す L2 RESPONSE のクロック数|
|+0x11C、+0x120|拡張統計レジスタを除く host_valid クロック数、受理数|
|+0x124|上位 16 bit が L1 行数、下位 16 bit が L2 KiB|

+0x108〜+0x124 は読取り専用。カウンタは 32 bit、+0x0C でクリアされる。測定は区間前後の差を取る。+0x11C は完了待ち中の実行と重なる。CPU・CDC を含む経過時間は CPU の rdcycle で測る。

## ストリームの8タイル並列実行

8 PEで命令再利用と入力のローカル参照を有効にし、ゼロタイル省略を無効にした場合、10タイル以上なら先頭の通常実行中に依存関係を検査する。PCが128未満に収まり、前のタイルが書いた一時値を必要としない場合、8タイルを1組として各PEが1タイルを担当する。既定構成では各VLIW行内の読み出しを終えてから結果を書き込む。L1 有効時には行の先頭で確定した TEMP の世代を使って旧値を維持する。末尾の1〜8タイルは通常経路で処理する。命令形式・MMIOの変更はない。[SNN測定結果](../../../../docs/tang138k-snn-bottleneck.md)

## 検証

リポジトリのルートで以下を実行する。最初のテストではAE350のバスモデルから実機用RTLを駆動し、DDR3、MMIO、DMA、8 PEのVLIW実行、割り込み、キャッシュの追い出し、ストリーム転送と書き戻しを確認する。2件目は同じバステストに加えて、SV2Rustが生成した8 PE用の命令をEXTSでロードし、リセットとイネーブルの切り替えを含む32 tickの結果を `user_rtl/counter/counter.sv` と比較する。3件目は1・2・4・8バンクとTEMPの試験。後の2件ではCPU_V1を既定800 MHz（FPGA_SIM_CLK_MHZ=80 で80 MHz）相当で駆動し、元のSystemVerilogと比較する。CPU_V1シミュレーションではDDR3モデルと周辺回路も共通クロックで動作するため、実機のメモリ待ち時間の評価には使えない。

```sh
make -C hardware/sim -f makefiles/Makefile.tang138k.cpu simulate_AE350_BUS TEST_BUILD_ROOT=../../tmp
make -C hardware/sim -f makefiles/Makefile.tang138k.cpu simulate_AE350_COUNTER TEST_BUILD_ROOT=../../tmp
make -C hardware/sim -f makefiles/Makefile.tang138k.cpu simulate_AE350_CACHE TEST_BUILD_ROOT=../../tmp
make -C hardware/sim -f Makefile.tang138k.psc_fpga simulate_FPGA SV_FILE=counter
make -C hardware/sim -f Makefile.tang138k.psc_fpga simulate_FPGA SV_FILE=counter ENABLE_PLE=0
```

### Gowin合成の確認

検証用コピーでの手順と設定は[再実行手順](../../../../docs/tang138k-snn-bottleneck.md#9-再実行手順)を参照。反映済みのプロジェクトでは次のTclを使用できる。

```tcl
open_project /home/haruhiko/Program/Gowin/PSC-ChronoFabric_TANG138K/PSC-ChronoFabric_TANG138K.gprj
run syn
run pnr
```

2026-12-20の旧配置配線結果はLogic 49,999、レジスタ30,289、BSRAM 89。PLEを含む `clk_x1` は80 MHz制約でFMAX 80.235 MHz、同一クロック内のセットアップ・ホールド違反はともに0件。デバイス全体にはセットアップ70件、ホールド100件の違反が残る。実機動作は未確認。

過去の記録として、2026-12-19の旧構成の合成結果はチップ全体で42,368 LUT、20,139レジスタ、77 BSRAM。PLEを含むDDRユーザークロックの設定は80.078 MHzで、合成時の推定上限は38.482 MHz、最悪スラックは−13.499 ns。最長経路はPLEの命令リプレイRAMから `retired` カウンタまで。HDMI側も150 MHz設定に対して推定105.206 MHz。当時はいずれも合成段階でタイミング未達だった。


### 8 バンク版の配置配線

`bash hardware/rtl/tang138k/timing/rebuild.sh --fresh` で新規配置する。[前回の配置配線記録](../../../../docs/tang138k-ple-cache-banks.md)では `clk_x1` の Fmax は 80.096 MHz、80 MHz での setup 余裕は +0.015 ns、hold 余裕は +0.145 ns。チップ全体では recovery 12 件と HDMI の最小パルス幅に違反が残る。[L1/L2 版の配置配線判定](../../../../docs/ae350-ple-hierarchy/implementation.md)も参照。

### 旧版の NNPLE 実機比較用ビルド

リポジトリ直下で `bash hardware/rtl/tang138k/timing/rebuild.sh` を実行する。並列化前の同期TEMP RAM版はGowin V1.9.12.03の面積優先、map 4、配置3、配線0、最大ファンアウト20を使う。初段の出力は配置専用。最終段のSTAとログを確認する。GUIの既存出力やGAR内のイメージは更新されない。

[再現性調査と再ビルド手順](../../../../docs/tang138k-nnple-repro.md)を参照。v0.9.4のSPI Flashピン配置を維持し、割り込みをAPBクロックで同期した。12月20日版で初回配置を再利用した結果は、80 MHzの `clk_x1` でsetup / holdとも0件、全体ではリセット解除13端点とHDMIのパルス幅違反が残る。この旧版は実機NNPLEでTEMP異常を確認済み。同期RAMへの変更と再検証の状況は[12月21日の作業記録](../../../../docs/tang138k-ple-debug-20261221.md)を参照。
