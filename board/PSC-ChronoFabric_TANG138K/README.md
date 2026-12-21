# PSC-ChronoFabric for Tang Mega 138K Pro

Tang Mega 138K Pro の AE350 ハードマクロで PSC-OS を動かし、FPGA 上の PLE（8 PE）で演算を実行する構成です。このフォルダには、Gowin IDE のプロジェクトアーカイブと、ボード用のピン・タイミング制約を収録しています。

<p align="center">
  <a href="../../docs/images/TangMega138K.jpg">
    <img src="../../docs/images/TangMega138K.jpg" width="720" alt="Tang Mega 138K Pro の実機。中央にヒートシンク、上部に外付けの PMOD LED 基板、下部に GPIO UART の配線が見える">
  </a>
</p>

## ボード構成

| 項目 | 設定 |
| --- | --- |
| FPGA | Gowin `GW5AST-LV138PG484AC1/I0`、Rev. B |
| 合成トップ | [`PSC_ONE_138K_Chip`](../../hardware/rtl/tang138k/top/PSC_ONE_138K_Chip.v) |
| AE350 | コア 800 MHz（比較用 80 MHz）、AHB / APB 各 50 MHz |
| FPGA Fabric | PLE 60 MHz、DDR3 ユーザー側 100 MHz（従来は共通 80 MHz） |
| PLE | 8 PE、従来版 64 KiB、評価版 L1 256 行・L2 256 KiB |
| 起動 | SPI Flash のブートローダーから SD カード上の PSC-OS を DDR3 にロード |

**注意**　旧 80 MHz 共通クロックの L1/L2 評価版は合成・配置配線済みですが、Fabric は Fmax 51.024 MHz、WNS −7.098 ns で 80 MHz 制約を満たしていません。書き込まないでください。[配置配線結果と CPU クロック比較手順](../../docs/ae350-ple-hierarchy/implementation.md)に比較用の従来版と対応するソフトウェアを記載しています。

**分離構成**　[PLE 60 MHz・DDR3 400/100 MHz の別ビルド](../../docs/ae350-ple-hierarchy/split.md)では、AE350 800 MHz、8 PE、L1 256 行、L2 256 KiB を維持し、HDMI なしで配線後 Fmax 60.730 / 100.335 MHz を確認しました。[SNN の実機測定結果](../../README.md#tang-mega-138k-の-snn-実機測定)では、10 万ニューロンの常駐更新が 79.50 Hz、全状態の回収込みで 41.93 Hz でした。旧 80 MHz 版とは PLL、DDR3 IP、制約、SNNPLE.ELF の換算設定が異なります。

## PLE の性能（2026 年 12 月 21 日の RTL シミュレーション）

現行の 8 バンク版を PLE 80 MHz、EXTS 50 MHz、DDR3 機能モデルで駆動しました。入出力と完了確認を含み、初期化、AE350 の命令実行、OS の時間を除きます。実機の処理時間は未測定です。

| 8 PE での処理 | 平均時間 |
| --- | ---: |
| 大型全結合ネットの連続推論（先頭 64 tick を除く 960 tick） | 372.405 µs/tick |
| SNN 10 万ニューロンの更新（3 ステップ） | 21.730 ms/ステップ |
| Ising 4×4 混合結合（有効 1,024 tick） | 548.612 µs/半スイープ |

[回路別性能と再実行手順](../../docs/tang138k-sv-performance.md) · [NNPLE のキャッシュ比較用トレース](../../docs/tang138k-ple-cache-banks.md)

[L1・共有 L2 の評価版](../../docs/ae350-ple-hierarchy/README.md) は、8 PE と 256 KiB の L2 に SNN の状態を保持します。8 sweep 平均で更新 9.431 ms、全状態の読戻し込み 14.782 ms でした。これは RTL バス試験です。上表は従来の 64 KiB 構成です。評価版には対応する FPGA 回路、KERNEL.MEM と SNNPLE.ELF が必要です。

## どのプロジェクトを使うか

**8 バンク版の PLE キャッシュを使う場合は、リポジトリの現行 RTL からビルドしてください。** このフォルダの v0.9.3～v0.9.5 のアーカイブには、並列化前のキャッシュが入っています。

| ファイル | 用途 |
| --- | --- |
| [v0.9.5](gar/v0.9.5/PSC-ChronoFabric_TANG138K.gar) | Gowin IDE で当時の構成を開くためのアーカイブ。下記の単体配布用 CST・SDC と同じ制約を収録 |
| [v0.9.4](gar/v0.9.4/PSC-ChronoFabric_TANG138K.gar) | 現行のビルドスクリプトがプロジェクトとベンダー IP の展開に使用 |
| [v0.9.3](gar/v0.9.3/PSC-ChronoFabric_TANG138K.gar) | 旧構成の参照用 |
| [CST](cst/PSC_ONE_tang138k_cst.cst) | FPGA のピン配置、I/O 規格、配置制約 |
| [SDC](sdc/PSC_ONE_tang138k_sdc.sdc) | クロック周期、クロック間の制約、セットアップの不確かさ |

v0.9.5 の `INCREMENTAL_PLACE_ONLY` には作成環境の `base.p` への絶対パスが残っています。別の環境で新規配置する場合は、Gowin IDE で増分配置を無効にしてください。

## 現行 RTL から FPGA イメージを生成する

評価に使用したツールは Gowin IDE V1.9.12.03 です。リポジトリ直下で次のコマンドを実行します。

```bash
bash hardware/rtl/tang138k/timing/rebuild.sh --fresh
```

[ビルドスクリプト](../../hardware/rtl/tang138k/timing/rebuild.sh) は `tmp/` に独立したプロジェクトを作り、現行 RTL と制約を反映して新規配置します。既存の IDE プロジェクトと配布用 GAR は変更しません。

生成に成功すると、開始時に表示される作業ディレクトリの `final/PSC-ChronoFabric_TANG138K/impl/pnr/` に `PSC-ChronoFabric_TANG138K.fs`、`.bin`、タイミングレポートが出力されます。作業ディレクトリを削除する前に必要な成果物を保存してください。

> 8 バンク版の配置配線では `clk_x1` の 80 MHz 制約を満たしましたが、リセット解除の recovery と HDMI の最小パルス幅に違反が残っています。実機評価の前に、使用するビルドのタイミングレポートを確認してください。[配置配線結果と検証範囲](../../docs/tang138k-ple-cache-banks.md)

## UART connection

The onboard BL616 UART appears to be unavailable in this configuration. For serial communication, connect a USB-to-UART adapter with 3.3 V logic levels to the GPIO pins above the PCIe connector. The [board constraint file](cst/PSC_ONE_tang138k_cst.cst) defines the FPGA pin assignments.

| Board signal | FPGA pin | USB-to-UART adapter pin |
| --- | --- | --- |
| `gpio_uart_tx` (output) | A13 | RX |
| `gpio_uart_rx` (input) | B15 | TX |
| GND | — | GND |

## PSC-OS の起動確認

1. [ファームウェアの手順](../../firmware/README.md)に沿って、AE350 用の SPI Flash ブートローダーを準備します。
2. リポジトリ直下で `make -C software/os_rust tang138k` を実行し、`software/os_rust/build/tang138k/` の `KERNEL.MEM` と `USER.MEM` を FAT32 形式の SD カードのルートにコピーします。
3. PSC GPIO UART（TX は A13、RX は B15）に接続した端末を **115200 bps、8N1、フロー制御なし**で開きます。SD カードを挿入してリセットし、`PSC_OS>` が表示されることを確認します。

[AE350 と周辺回路の接続](../../hardware/rtl/soc/soc_tang138k_top/README.md) · [PSC-OS のビルドと使い方](../../software/os_rust/README.md) · [プロジェクト概要](../../README.md)
