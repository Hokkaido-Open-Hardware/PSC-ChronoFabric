# PSC-ChronoFabric ファームウェア（Tang Mega 138K Pro）

Tang Mega 138K Pro の AE350 で SPI Flash から起動し、SD カードの FAT32 ルートにある `KERNEL.MEM` を DDR3 に読み込んで実行します。起動処理の本体は [src/bootloader_fat32.rs](src/bootloader_fat32.rs) の `bootloader_main()` です。

[phoenix367 の参照デモ](https://github.com/phoenix367/tang-mega-138K-Pro-demo/tree/main/src/firmware) に合わせて、ボード依存部を `src/bsp/` に、DDR3 で実行するサンプルを `payload/` に分けています。対象の FPGA 構成は [Tang138K の AE350 接続](../hardware/rtl/soc/soc_tang138k_top/README.md) を参照してください。

**付属のペイロードは UART 出力と LED 点灯を行う M モードの動作確認用です。** CPU_V1 用の PSC-OS イメージには専用命令やメモリマップの違いがあり、そのまま AE350 では実行できません。PSC-OS を起動するには、下記の Tang 138K 専用の 2 ファイルを使用します。

## ビルド

以下はリポジトリのルートから実行します。GNU Make 4.3 以降、Rust 1.88 以降、RISC-V GNU binutils、Python 3、Bash が必要です。

```sh
rustup target add riscv32im-unknown-none-elf
make -C firmware
make -C firmware payload
make -C firmware check
```

| コマンド | 出力または動作 |
| --- | --- |
| `make -C firmware` | `firmware/build/ae350_fw.bin` と解析用の `.elf`、`.lst`、`.map` |
| `make -C firmware/payload` | `firmware/payload/build/KERNEL.MEM`、`payload.elf`、`payload.bin` |
| `make -C firmware check` | 両方のビルド、ホスト上の FAT32・SD テスト、書き込みコマンドの表示 |
| `make -C firmware smoke` | 上記に加えて Flash 読み出しからペイロードへの制御移行までを検証 |
| `make -C firmware clean` | ファームウェアとペイロードの各 `build/` を削除 |

ツールの既定値は `RUSTC=rustc` と `CROSS=riscv64-unknown-elf-` です。両方の Makefile が `rustc` を直接呼び出します。共有コードと変換ツールを使うため、リポジトリ内の相対配置を維持してください。

## SD カードの準備

**PSC-OS を起動する場合**は、リポジトリ直下で `make -C software/os_rust tang138k` を実行します。次の 2 ファイルを FAT32 カードのルートに同名でコピーします。

- `software/os_rust/build/tang138k/KERNEL.MEM`
- `software/os_rust/build/tang138k/USER.MEM`

GPIO UART 版の Flash ローダーは共通です。端末を開いてリセットすると、カーネルが `USER.MEM` を読み込み、シェルに `PSC_OS>` が表示されます。Tang 20K 用のファイルは別の `software/os_rust/build/tang20k/` に生成されます。[ボード別ビルドと検証手順](../software/os_rust/README.md#tang-board-sd-images)も参照してください。

**DDR3 の動作確認サンプルを起動する場合**は、次の手順を使用します。

1. 512 バイトセクタの FAT32 カードを用意します。先頭セクタが FAT32 の BPB である形式と、MBR の第 1 パーティションが FAT32 の形式に対応します。
2. `firmware/payload/build/KERNEL.MEM` をカードのルートへ同名でコピーします。サンプルには `USER.MEM` は不要です。
3. カードを安全に取り外し、ボードに挿入してからリセットします。

独自のペイロードは先頭命令を `0x00200000` に置き、M モードでスタックなどを初期化してください。`KERNEL.MEM` は 32 ビットのリトルエンディアンのワードを 8 桁の十六進数で表したテキストです。復号後の上限は 2 MiB です。ELF のヘッダーやアドレス指定行は読み込めません。バイナリからの変換には以下を使えます。

```sh
python3 software/os_rust/tools/bin_to_mem.py path/to/payload.bin KERNEL.MEM
```

## UART の接続

ローダーと付属の `KERNEL.MEM` は、どちらも **PSC GPIO UART の A13 だけ**にログを出力します。PCIe コネクタ上側の GPIO に 3.3 V ロジックの USB–UART 変換器を接続し、リセット前に端末を **115200 bps、8N1、フロー制御なし** で開いてください。

| ボード信号 | [FPGA ピン](../board/PSC-ChronoFabric_TANG138K/cst/PSC_ONE_tang138k_cst.cst) | USB–UART 変換器 |
| --- | --- | --- |
| `gpio_uart_tx`（出力） | A13 | RX |
| `gpio_uart_rx`（入力） | B15 | TX |
| GND | — | GND |

AE350 内蔵 UART2（U15/V14）は起動ログに使用しません。旧版から移行するときは、Flash のローダーと SD のサンプルを両方更新してください。ローダーは SD 初期化の前に最初の行を送ります。

## SPI Flash と実機起動

[ボードの設定](src/bsp/config/board.rs) と [リンカスクリプト](src/bsp/sag/ae350-xip.ld) は以下の配置を前提とします。

| 領域 | アドレス | 用途 |
| --- | --- | --- |
| SPI Flash 内のオフセット | `0x600000` から 2 MiB | `ae350_fw.bin` の格納先 |
| AE350 の XIP アドレス | `0x80000000` | リセット直後の命令、コード、定数 |
| DDR3 | `0x00010000–0x0001FFFF` | ローダーのデータ、BSS、スタック |
| DDR3 | `0x00120000–0x0017FFFF` | PLE 予約領域 |
| DDR3 | `0x00200000–0x003FFFFF` | ペイロードの配置範囲 |
| EXTS | `0xE8004000`、`0xE8006000` | LED、PSC SD コントローラ |
| PSC GPIO UART（EXTS） | `0xE8000000`、`0xE8000004`、`0xE8000008` | TX、RX、状態。通信速度は FPGA 側で設定 |

`PSC_ONE_138K_Chip` に対応する FPGA 構成を事前に用意します。AE350 IP の SPI 起動設定、SPI Flash・JTAG のピン、Flash 容量、既存の FPGA 構成データとの重複を実機側で確認してください。DDR3 初期化完了後に AE350 のリセットが解除される想定です。

```sh
./firmware/flash_fw.sh
```

引数なしでは Gowin Programmer のコマンドを表示するだけです。既定値は `GOWIN_PATH=/opt/gowin`、`DEVICE=GW5AST-138B`、`FW=firmware/build/ae350_fw.bin` です。**実際に外部 Flash を更新する操作は `./firmware/flash_fw.sh --program` です。** 対象機器と書き込み範囲を確認し、必要なデータを退避した場合に限り実行してください。通常のビルドとテストは実機に書き込みません。

## 起動の流れとログ

1. [start.rs](src/bsp/ae350/start.rs) が割り込みと L1 キャッシュを無効化し、スタック、データ、BSS を初期化します。[main.rs](src/main.rs) が LED0 を点灯し、[PSC GPIO UART](src/bsp/lib/uart.rs) から起動ログを送信します。
2. [bootloader_fat32.rs](src/bootloader_fat32.rs) が SD を初期化します。セクタごとに FIFO から 128 ワードを読み、CRC16 を照合します。不一致の場合は同じセクタを合計 3 回まで試します。
3. [boot_fat32.rs](src/boot_fat32.rs) がルートディレクトリと FAT チェーンをたどり、`KERNEL.MEM` を DDR3 に展開します。空のファイル、不正な文字、途中で切れたワード、領域超過はエラーです。
4. ローダーは `fence` と `fence.i` を実行し、`a0 = a1 = 0` で `0x00200000` にジャンプします。必要な場合、`USER.MEM` はジャンプ先で読み込みます。

サンプルで期待する UART 出力の抜粋です。最後の行はペイロードが出力します。

```text
PSC-ChronoFabric / Tang Mega 138K / AE350
mcache_ctl before clear=0x00000000 IC_EN=0 DC_EN=0
mcache_ctl after clear=0x00000000 IC_EN=0 DC_EN=0
bootloader FAT32 start
USER.MEM deferred to kernel
JUMP TO 00200000
PSC-ChronoFabric: SD payload running in DDR3
```

成功後、サンプルは LED の点灯位置を順に変えます。`SD INIT TIMEOUT` や `SD READ TIMEOUT` は SD の応答待ち、`CRC FAILED` は 3 回連続の CRC 不一致を示します。読み込みに失敗するとローダーは LED に `0x3F` を書き、panic メッセージを出して停止します。CRC16 は転送エラーの検出用です。信頼できるイメージを使用してください。

### AE350 の L1 キャッシュ診断

上の CSR 値は表示例です。SPI Flash の診断版ローダーはコールドブート時に M モードで `mcache_ctl`（CSR `0x7CA`）を読みます。`before clear` と `after clear` は、既存の `csrci 0x7ca, 3` の直前と直後の値です。スタックと RAM の準備後、SD 初期化前に両方を出力します。SD 上の OS の更新だけでは診断は追加されません。

[Gowin MUG1029 表 6-1〜6-3](https://www.gowinsemi.com/upload/database_doc/2688/document/67dd35b63d214.pdf#page=51) では I/D は各 32 KiB で、bit 0 が IC_EN、bit 1 が DC_EN、初期値はいずれも 0 です。上位ビットが立っていても、下位 2 ビットが 0 なら両方とも無効です。

**PSC-OS への移行**　ローダーは DDR3 に実行コードを展開する間、両キャッシュを無効に保ちます。展開後に `fence iorw, iorw` と `fence.i` を実行して M モードで `0x00200000` にジャンプします。Tang 138K 版 PSC-OS の [enter_supervisor](../software/os_rust/src/board/tang138k/start.rs) は `csrsi 0x7ca, 3` で I-Cache と D-Cache を有効にします。`fence.i` の後に CSR を読み戻し、`mret` の直前に次のように表示します。

```text
mcache_ctl before S-mode=0x00000003 IC_EN=1 DC_EN=1
PSC-OS Rust / Tang Mega 138K / AE350 S-mode
```

この表示は SD 上の `KERNEL.MEM` が出力します。シェルの `exit` による再起動でも表示されます。先頭のローダーの `after clear` が両方 0 でも正常です。LED サンプルは S モードに移行しません。

**DDR3 属性**　[DDR ブリッジ](../hardware/rtl/soc/soc_tang138k_top/PSC_AE350_DDR.v) の有効範囲は `0x00000000–0x00FFFFFF` です。PMP はここに RWX、EXTS の `0xE8000000–0xE800FFFF` に RW を許可します。ローダーとカーネルに PMA の明示設定はなく、[Sv32 のマッピング](../software/os_rust/src/kernel/kernel_process.rs) にもキャッシュ属性の指定はありません。[PMP の権限と PMA のキャッシュ可否](https://docs.riscv.org/reference/isa/v20240411/priv/machine.html) は別の情報です。これらの設定と UART の値だけでは、AE350 内部の領域別のキャッシュ可否は確定できません。

**PLE と DMA**　[予約 DDR3](../software/os_rust/src/board/tang138k/memory.ld) の `0x00120000–0x0017FFFF` は通常のプロセス領域から除外しています。[SYS_PLE](../software/os_rust/src/drivers/ple.rs) はカーネルが EXTS の `0xE800B000` 経由で命令と入出力を転送します。PLE はユーザーバッファを直接読み書きしません。CPU と PLE の専用キャッシュ間に自動の整合機構はありません。直接共有する場合は [PLE 側の書き戻しと無効化](../hardware/rtl/soc/soc_tang138k_top/README.md#ae350からのple制御)（`+0x104`）と CPU 側の同期が別々に必要です。[AE350 のキャッシュ保守関数](../software/os_rust/src/drivers/cache.rs) は現在 `fence iorw, iorw` のみで、D-Cache の書き戻しや無効化は行いません。

## シミュレーションの再実行と検証範囲

`smoke` には Icarus Verilog（`iverilog`、`vvp`）、Verilator 5、C++ コンパイラ、Python の Unicorn が必要です。Python の仮想環境を使う例です。

```sh
python3 -m venv tmp/ae350-venv
. tmp/ae350-venv/bin/activate
python3 -m pip install unicorn==2.1.4
make -C firmware smoke
```

[smoke.py](sim/smoke.py) はビルド済みの Flash イメージと、サンプルを収めた FAT32 イメージを使用します。通常起動、先頭セクタの CRC 不一致 2 回後の復帰、3 回不一致時のジャンプ禁止を検査します。異常系ではソフトウェアに返す CRC フィールドの 1 ビットを反転します。

| 区間 | 実際に検証する内容 |
| --- | --- |
| SPI Flash | [テスト用 SPI マスター](sim/spi_read_tb.sv) が [W25Q64 モデル](../hardware/rtl/model/SPI_FLASH_MODEL/W25Q64.sv) に READ（`0x03`）を発行し、MISO から受けた 4 KiB ごとのデータをバイナリと照合します。 |
| 命令実行 | Unicorn RV32 が読み出したページを XIP アドレスに配置して実行します。[CSR のモデル](sim/ae350_cache.py) でクリア前後の値を与え、UART の各ビット表示と上位ビットの保持を検査します。 |
| SD 読み出し | [sd_tb.sv](sim/sd_tb.sv) が EXTS アクセスを発行し、`PSC_AE350_MMIO`、`PSC_SDCard`、`PSC_SDCard_SPI` と SD カードモデルを動かします。SPI バイパスを禁止し、SCK の遷移とカードの読み出し回数を確認します。 |
| GPIO UART | EXTS 経由で [PSC_RV32IS_UART](../hardware/rtl/soc/mmio/UART/PSC_RV32IS_UART.v) を駆動します。TX 波形を 115200 bps、8N1 で復号し、全バイトを送信レジスタへの書き込みと比較します。テストベンチ内で TX を RX に接続し、最初の受信バイトと受信フラグを検査します。 |
| 制御移行 | エミュレータ上の DDR3 領域と元のペイロードを比較し、起動ログと LED への書き込みを確認します。 |

**AE350 本体と内蔵 XIP コントローラの動作モデルは使用していません。** リセットからの実際の命令フェッチ、Flash のコマンド選択とタイミング、キャッシュ、DDR3 の物理動作、ボードの配線と変換器での受信は実機での確認が必要です。この試験の実行時間から実機の起動時間は算出できません。

## PSC-OS との共有範囲

[software/os_rust/src/boot/mod.rs](../software/os_rust/src/boot/mod.rs) は `boot_fat32.rs` と `bootloader_fat32.rs` をこのディレクトリから読み込みます。ロゴ描画の `boot_logo.rs`、MBIOS、従来のローダー、OS 起動用エントリは OS 側にあります。CPU_V1 向けの既存の C 版 Boot ROM と SD ローダーのビルド経路は維持しています。
