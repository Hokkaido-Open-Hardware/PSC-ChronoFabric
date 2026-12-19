# Tang138K の AE350 接続

合成トップは `PSC_ONE_138K_Chip`。実機では `RiscV_AE350_SOC_Top` を使用し、SPI Flashから命令を読み出す。AE350用PLLのロックとDDR3の初期化完了後にリセットを解除する。CPU_V1用のBoot ROMによるDDR3へのコピーは実機では行わない。

[参照デモの構成](https://github.com/phoenix367/tang-mega-138K-Pro-demo/blob/95ba44ae596de0530310d3fcf7fd242c1584565b/doc/01-architecture.md)に合わせ、AE350 IPの命令メモリをSPI Flash、データメモリをCustomizedに設定する。Extended AHB Slave、Extended AHB Master、UART2、RTC、外部割り込みを有効にする。EXTMはアイドル固定。PSCのDMA、HDMI、RGBZは既存のDDR3 AXIポートを使用する。

| 実機の信号 | 設定 | 接続 |
|---|---:|---|
| CORE_CLK | 800 MHz | AE350専用PLLのCLKOUT1 |
| AHB_CLK、APB_CLK | 各50 MHz | 同PLLのCLKOUT2、CLKOUT3 |
| RTC_CLK | 10 MHz | 同PLLのCLKOUT4 |
| DDR_CLK、PLE、PSC周辺回路 | 80.078125 MHz | DDR3 IPのclk_out |
| DDR3 memory_clk | 320.3125 MHz | PSC-ONE_TANG138Kのメモリ用PLL |

DDR3のIP、メモリ用PLL、`PSC_ONE_tang138k_80MHz_sdc.sdc` は `PSC-ONE_TANG138K` の設定を用いる。対象デバイスはGW5AST-LV138PG484AC1/I0。SPI FlashとJTAGのピンは実ボードに合わせて別途割り当てが必要。

## アドレスと転送

- DDR_Hの有効範囲は既存の24ビット窓に合わせて `0x00000000–0x00FFFFFF`。各AHB転送を1または2ワードのAXI INCRに変換する。自然境界の8、16、32、64ビット転送に対応し、非整列・範囲外はAHB ERRORを返す。部分書き込みはポート0の単一ワード転送でDDR3のバイトマスクを使う。
- EXTSは `0xE8000000–0xE800FFFF` の32ビット整列アクセスをPSCの `0x10000000–0x1000FFFF` に変換する。PLE以外の未応答は256周辺クロックでエラーにする。例としてLEDは `0xE8004000`、RGBZは `0xE800A000`。タイマーとPSC UARTはEXT_INTのbit 0と1を使う。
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

DDR3の `0x00120000–0x0017FFFF` はPLE用に予約する。先頭128 KiBにコード・状態・入出力、続く128 KiBずつにストリームの2面を配置する。専用64 KiBキャッシュは32バイト行を8ビートのAXI INCRで転送する。同じ行へのPE要求はまとめ、異なる行は順に処理する。CPUやDMAと自動で整合性を取らないため、所有権を渡す前に上記の書き戻しを行い、CPU側も必要に応じてキャッシュを清掃・無効化する。ストリームの命令を入れ替える場合はPLEのコード書き込みレジスタを使用し、命令リプレイも無効化する。

## 検証

リポジトリのルートで以下を実行する。最初のテストではAE350のバスモデルから実機用RTLを駆動し、DDR3、MMIO、DMA、8 PEのVLIW実行、割り込み、キャッシュの追い出し、ストリーム転送と書き戻しを確認する。2件目は同じバステストに加えて、SV2Rustが生成した8 PE用の命令をEXTSでロードし、リセットとイネーブルの切り替えを含む32 tickの結果を `user_rtl/counter/counter.sv` と比較する。後の2件ではCPU_V1を800 MHz相当で駆動し、元のSystemVerilogと比較する。CPU_V1シミュレーションではDDR3モデルと周辺回路も共通クロックで動作するため、実機のメモリ待ち時間の評価には使えない。

```sh
make -C hardware/sim -f makefiles/Makefile.tang138k.cpu simulate_AE350_BUS TEST_BUILD_ROOT=../../tmp
make -C hardware/sim -f makefiles/Makefile.tang138k.cpu simulate_AE350_COUNTER TEST_BUILD_ROOT=../../tmp
make -C hardware/sim -f Makefile.tang138k.psc_fpga simulate_FPGA SV_FILE=counter
make -C hardware/sim -f Makefile.tang138k.psc_fpga simulate_FPGA SV_FILE=counter ENABLE_PLE=0
```

### Gowin合成の確認

GowinのTclコンソールで次の2行を実行する。プロジェクトを別の場所に置いた場合はパスを読み替える。

```tcl
open_project /home/haruhiko/Program/Gowin/PSC-ChronoFabric_TANG138K/PSC-ChronoFabric_TANG138K.gprj
run syn
```

2026-12-19の合成結果はチップ全体で42,368 LUT、20,139レジスタ、77 BSRAM。PLEを含むDDRユーザークロックの設定は80.078 MHzで、合成時の推定上限は38.482 MHz、最悪スラックは−13.499 ns。最長経路はPLEの命令リプレイRAMから `retired` カウンタまで。HDMI側も150 MHz設定に対して推定105.206 MHz。いずれもタイミング未達で、配置配線後の値と実機動作は未確認。
