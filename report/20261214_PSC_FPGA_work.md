# PSC-FPGA 作業メモ（2026-12-14）

## CPU_V1とRust版PSC-OS

- PLEのMMIOベースを `PLE_BASE = 32'h1000_B000` とし、SoC、CPU_V1、[キャッシュ側のI/O判定](../hardware/rtl/soc/cache/src/cache_dma_controller_io.sv)で共有した。下位8ビットがレジスタのオフセットになる。
- [Makefile.psc_fpga](../hardware/sim/Makefile.psc_fpga) と [simulate.py](../SV2Rust/simulate.py) でSV2Rust変換、CPU_V1のVerilator実行、Icarusによる元RTLとの出力照合を行う。PSC-OS用にはELF単体とFAT32イメージを生成できる。
- Rust版PSC-OSの [シェル](../software/os_rust/src/shell/shell.rs) に `run_psc_fpga NAME` を追加した。SD上の `NAME.ELF` を実行する。アプリ名は英数字、ハイフン、アンダースコアの1〜8文字、ELFは32 KiB以内。[実行例](../README.md#systemverilog回路をcpu_v1で実行する)を参照。

## Tang Nano 20Kの試作

リポジトリ外の `/home/haruhiko/Program/Gowin/PSC-FPGA` にCPU_V1とSDブート用のRTLを取り込んだ。以下はGW2AR-LV18QN88C8/I7向けSoC全体の値。NPU、LPU、PSC_I2SRX、PSC_PFEを除外し、2・4 PEの試作ではPSC_RV32_I2Cも除外した。

| PE | 命令行数 | 結果 |
| ---: | ---: | --- |
| 1 | 512 | 配置配線後 Logic 17,420 / 20,736、BSRAM 45 / 46 |
| 2 | 512 | 合成でLogic 73,824 / 20,736、RP0006 |
| 4 | 512 | 合成でDFF 17,622 / 15,915、RP0001 |
| 4 | 256 | 合成でLogic 123,186 / 20,736、RP0006 |

1 PE版の配置配線後のcpu_clk Fmaxは48.611 MHz、81 MHz制約に対する最悪セットアップスラックは−8.226 ns。実機未確認。4 PEの2試行は停止した工程と指標が異なるため、行数削減によるLogicの増減は比較できない。[1 PEの詳細と再現手順](20261214_PLE_1PE_Tang20K.md)を参照。

## なぜ2 PEでLogicが急増するのか

[ple.sv](../hardware/rtl/accelerator/ple/src/ple.sv) はPE数によってレジスタファイルの実装を切り替える。規模増加の主因と考えられるのは、複数PEで同時に読み書きするための回路である。

- 1 PEの `single_port` は一時レジスタと入力を256×32 bitの同期RAMにまとめ、同じ内容を3面に複製する。各面から1オペランドずつ読み、書き込みは同じ値を全ての面に送る。合成時のPLE全体は4,140 LUT、9 BSRAM、32 SSRAMだった。
- 複数PEの `multi_read` は各PEが同時に3オペランドを読む。2 PEでは6本、4 PEでは12本の読み出し経路があり、それぞれが一時レジスタ128語または入力64語から32 bitを選ぶ。さらに各経路で他のPEを含めた直前の書き戻し先を比較し、該当すれば最新値を選ぶ。
- `multi_port` は同一クロックで複数の異なる番地に書き込める。一時レジスタだけで128×32 = 4,096 bit、出力も64×32 = 2,048 bitある。1 PEのように全RAMへ同じ値を書くだけでは実現できず、書き込み先の判定やデータ選択が増える。
- 2 PEの合成エラーの内訳は70,827 LUT、2,307 ALU、115 SSRAM。容量超過で合成が停止したため、読み書き回路単独のLUT数は未確定。73,824はSoC全体のLogic数であり、PE単体の数値ではない。

## 512行と8軸制御

[Phase 4Bの測定CSV](20261214_PLE_VLIW_Phase4B.csv) で、8軸かつVLIWの `code_rows` を比較した。シミュレーションの命令領域は16,384行。1行は64 bit × PE数で、形式タグは別に保持する。

| PE | 必要行数 | 512行に収まるか |
| ---: | ---: | --- |
| 1 | 1,192 | 不可 |
| 2 | 598 | 不可 |
| 4 | 301 | 可 |
| 8 | 156 | 可 |

4 PEで8軸を再コンパイルすると301行ではVLIWを生成でき、300行と256行ではCPU実行にフォールバックした。現状のコンパイラは容量不足時にスカラー形式も試すが、指定行数に収まるまで命令を再配置する仕組みはない。

## 2 PEの4バンク版を追加試作

SoCで `PLE_PE_COUNT=2`、`PLE_BANKED_RF=1` を指定する。Gowin向けには合成時のソースを `/home/haruhiko/Program/Gowin/PSC-FPGA/2PE/` に保存した。このコピーではple.svのBANKED_RFを直接1に設定している。

一時レジスタ、入力、出力を64語×32 bitの4バンクに分割した。読み出し要求があるときは最低1クロックを使う。同一番地の値は共有し、同じバンクの異なる番地は次のクロックで再試行する。全入力の確定後に書き戻し、書き込み先のバンクが重なれば1クロック追加する。コンパイラの割り当ては変更していない。

GowinのAutoとAreaはともに20,113 LUT、2,249 ALU、243 SSRAM、合計23,820 LogicでRP0006。従来の2 PE版より67.7%減少したが上限を3,084超過。配置配線とFmax解析には進めなかった。

比較テストは並列版406クロック、4バンク版1,214クロック（読み出し655、書き込み再試行153）。このテスト固有の値で、CPU_V1の性能測定ではない。一時レジスタ128語、出力64語と指定の状態書き込みを確認した。CPU_V1 MMIOの加算テスト、UART・SPI・FIFO各8,195時点の照合も通過した。

```sh
mkdir -p tmp
p=hardware/rtl/accelerator/ple
iverilog -g2012 -s banked -o tmp/ple-banked "$p"/src/*.sv "$p"/tb/banked.sv
vvp tmp/ple-banked
python3 -B SV2Rust/ple/tests/waves.py --pe 2 --banked
```

## 残る設計課題

1. シミュレーション8 PE、FPGA 2 PEを目標とする。4バンク版でもさらに規模削減が必要。
2. 命令をSDRAMに置いてAXI経由で先読みし、状態は内部BSRAMに残す案を検討した。2 PEの512行分はタグを除き8 KiB。命令容量を拡張できる一方、レジスタファイルの同時アクセスは別途対処が必要。CPUとの帯域競合と転送待ちは未評価。

## PLEの検証

1 PE向け同期RAM化の前後でランダム比較（11,522サイクル、1,464命令）が一致した。演算器4,352件、CPU_V1のMMIO、1・2・4・8 PEでのUART、SPI、FIFOの波形照合も通過した。以下はリポジトリルートでの回帰テスト。性能比較の再実行方法は[Phase 4B](20261214_PLE_VLIW_Phase4B.md)を参照。

```sh
python3 -B SV2Rust/ple/tests/pe.py
python3 -B SV2Rust/ple/tests/mmio.py
for p in 1 2 4 8; do
    python3 -B SV2Rust/ple/tests/waves.py --pe "$p"
done
```

## PLEのSDRAM版

開発元の `hardware/rtl` でCPU_V1の `PSC_ENABLE_PLE` 有効時に `PSC_ONE_SOC.PLE_SDRAM=1` を既定とした。0で従来版に戻る。Gowin側のプロジェクトは変更していない。実装は [ple_sdram.sv](../hardware/rtl/accelerator/ple/src/ple_sdram.sv)、[PSC_ONE_SOC.v](../hardware/rtl/soc/soc_top/PSC_ONE_SOC.v)、[PSC_ONE_RV32_core.v](../hardware/rtl/soc/cpu_v1/src/PSC_ONE_RV32_core.v)、[cache_dma_controller_io.sv](../hardware/rtl/soc/cache/src/cache_dma_controller_io.sv) に分かれる。

Rust版のビルド済みELFのLOAD範囲はbootromが0x00000000〜0x0000116F、bootloader_fat32が0x00100000〜0x0010BB9F。既存のSynap用データ・結果領域の開始位置は0x00020000と0x00030000。以下の41 KiBをPLE用に使用する。OS側で他用途のアクセスを禁止する機構は追加していない。

| 物理アドレス | 用途 |
| --- | --- |
| 0x00080000〜0x00087FFF | 命令512行、1行は64 bit × PE数、最大8 PE分を確保 |
| 0x00088000〜0x000887FF | スカラー／VLIW形式タグ、1行1語 |
| 0x00088800〜0x00088FFF | 状態A |
| 0x00089000〜0x000897FF | 状態B |
| 0x00089800〜0x00089FFF | VECTOR初期値 |
| 0x0008A000〜0x0008A1FF | 一時レジスタ128語 |
| 0x0008A200〜0x0008A2FF | 入力64語 |
| 0x0008A300〜0x0008A3FF | 出力64語 |

PLE本体はCPU_V1の `PSC_ONE_RV32_core` 内に配置した。キャッシュからPLEへの制御には `ple_valid`、`ple_rw`、`ple_addr`、`ple_wdata`、`ple_ready`、`ple_rdata` を使う。キャッシュはバイトアドレス全体を応答まで保持し、PLE側で下位8 bitをレジスタ選択に使う。通常の外部MMIOとは分離している。内部メモリ版も同じ制御ポートに接続する。

SDRAM版では逆方向の `ple_mem_*` を使い、CPUのMMIO要求を保留したままPLEが同じキャッシュに32 bit単位で要求を出せる。ライトバック方式なので書き込みは追い出し・書き戻し時にSDRAMに反映される。キャッシュクリア時にもPLE範囲の変更済みラインを退避する。パケット、演算途中の値、制御レジスタは回路内に残る。命令実行のクロック数は内部メモリ版と異なる。命令の先読みやコンパイラ変更は実施していない。

[テスト](../hardware/rtl/accelerator/ple/tb/sdram_test.sv) は実キャッシュと外部メモリのライン応答モデルを使用。1・2・4・8 PEと1-way・2-wayの全8構成で、状態切替、VECTOR、PAIR、VLIW、キュー、異常番地、キャッシュ退避を確認した。別途CPU_V1と2 PE版を接続したVerilatorテストでRustのMMIO加算結果33件が一致した。SDカード起動、実機、合成、Fmax、性能ベンチマークは未確認。

リポジトリルートでの再実行手順は以下の通り。

```sh
mkdir -p tmp/ple-sdram
p=hardware/rtl/accelerator/ple
c=hardware/rtl/soc/cache/src
for n in 1 2 4 8; do
    for w in 0 1; do
        iverilog -g2012 -DPSC_ENABLE_PLE -s sdram_test \
            -Psdram_test.PE_COUNT=$n -Psdram_test.WAYS=$w -o tmp/ple-sdram/sim \
            "$p"/src/*.sv "$c"/cache_dma_controller_io.sv "$c"/dm_cache*.v "$p"/tb/sdram_test.sv &&
        vvp tmp/ple-sdram/sim || exit 1
    done
done
python3 hardware/rtl/soc/cache/tests/run_cache_io_regression.py --build tmp/ple-sdram/reg
```
