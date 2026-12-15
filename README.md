# PSC-FPGA（PSC-ChronoFabric）

PSC-FPGA は、RISC-V プロセッサ **CPU_V1** と、論理回路の動作を並列に計算する **PSC Logic Engine（PLE）** を組み合わせた FPGA 向け SoC です。

[![PSC-FPGA Phase 4B の構成図。CPU_V1 が MMIO で PLE を制御し、最大8基の演算器が次の状態を計算する。右側に対応演算、状態更新の手順、RTL シミュレーション結果を示す。](docs/PSC-FPGA.png)](docs/PSC-FPGA.png)

[構成図の原画像を開く（3072 × 2048）](docs/PSC-FPGA.png) · [CPU_V1 の RTL](hardware/rtl/soc/cpu_v1/) · [PLE の RTL](hardware/rtl/accelerator/ple/src/) · [Phase 4B の評価レポート](report/20261214_PLE_VLIW_Phase4B.md)

## 図で追う、回路の 1 tick

**1 tick は、対象回路が入力と現在の状態から次の状態を計算し、更新を終えるまでの 1 ステップです。** 図の右下にある `clk/tick` は、この処理に必要なクロック数を表します。

1. **左上｜CPU_V1 が入力を渡す**<br>
   CPU_V1 は 32 ビットのメモリマップド I/O（MMIO）を通じて PLE に入力を書き込み、実行を指示します。
2. **左中央｜複数の演算器が並列に計算する**<br>
   コンパイラは同時に実行できる演算を 1 行の VLIW 命令にまとめます。PLE は命令の取得（F）、オペランドの準備（P）、演算と書き戻し（E）の 3 段階で処理します。図の PE 0〜7 がそれぞれの演算を担当します。
3. **左下｜状態をまとめて更新する**<br>
   現在の状態を State RAM A から読み、次の状態を State RAM B に書きます。すべての計算が終わったところで A と B の役割を入れ替えるため、同じ tick の途中で新旧の状態が混ざりません。

## 右下の性能表の読み方

図の数値は **CPU_V1 と PLE の RTL シミュレーション結果** です。たとえば 32 軸モーター制御では、CPU 単独で約 18,988 クロックかかる 1 tick を、8 PE 構成では **1,589 クロック（11.95 倍の高速化）** で処理しました。

このうち PLE 内部の演算に 590 クロック、CPU 側の付帯処理に 999 クロックを使っています。4,096 tick にわたり、全出力と全論理状態の一致を確認しています。[1・2・4・8 PE の比較と再現手順](report/20261214_PLE_VLIW_Phase4B.md)も参照できます。

**Tang Nano 20K での実装状況**<br>
図は最大 8 PE の評価構成を示しています。Tang Nano 20K では、内部メモリ版の 1 PE 構成で配置配線まで完了しました。静的タイミング解析の Fmax は 48.611 MHz で、目標の 81 MHz には届いていません。実機動作は未確認です。

[1 PE 版の配置配線結果](report/20261214_PLE_1PE_Tang20K.md) · [2 PE 版の容量と SDRAM 版の設計](report/20261214_PSC_FPGA_work.md) · [SDRAM 版の RTL](hardware/rtl/accelerator/ple/src/ple_sdram.sv)

## 手元で試す

### SystemVerilog のカウンターを CPU_V1 で動かす

[SV2Rust](SV2Rust/README.md) は単一クロックの SystemVerilog 回路を `no_std` Rust に変換します。次の例では CPU_V1 が変換後のプログラムを実行します。図の PLE は使いません。

[必要なツール](SV2Rust/README.md)を準備し、リポジトリ直下から実行します。

```sh
cd hardware/sim
make -f Makefile.psc_fpga simulate_FPGA SV_FILE=counter
```

CPU_V1 の RTL シミュレーションで、元の回路と変換後のプログラムの全出力を 1 tick ごとに比較します。既定は 32 tick です。`TICKS=64` を追加すると 64 tick まで比較できます。

<details>
<summary>SD カードから Rust 版 PSC-OS を起動して実行する</summary>

同じ `hardware/sim` ディレクトリで、OS とアプリを含む SD イメージを生成・検証します。

```sh
make -f Makefile.psc_fpga sd_FPGA SV_FILE=counter APP_NAME=hogehoge
```

リポジトリ直下の `tmp/psc_fpga/sd/HOGEHOGE/` から `KERNEL.MEM`、`USER.MEM`、`HOGEHOGE.ELF` を MBR 形式の SD カードの FAT32 パーティション直下にコピーします。起動後、PSC-OS のシェルで実行します。

```text
PSC_OS> run_psc_fpga hogehoge
```

ELF だけを生成する場合は [Makefile.psc_fpga](hardware/sim/Makefile.psc_fpga) の `elf_FPGA` を使います。

</details>

## ソースコードと検証資料

| 調べたいこと | 参照先 |
| --- | --- |
| CPU、メモリ、周辺回路の構成 | [ハードウェア概要](hardware/README.md) |
| OS のビルドとアプリの実行 | [ソフトウェア概要](software/README.md) · [Rust 版 PSC-OS](software/os_rust/) |
| 変換できる回路と検証方法 | [回路例](user_rtl/) · [SV2Rust ガイド](SV2Rust/README.md) |
| 回路ごとの性能 | [CPU_V1 での測定](SV2Rust/results/benchmark.md) · [ホスト上での比較](SV2Rust/practical/README.md) · [測定レポート一覧](report/) |
