# PLE 回帰試験と性能再測定　2026 年 12 月 21 日

基点 `93a75270` に 8 バンク版を含む作業ツリーで実行。性能表は RTL シミュレーション値。実機の速度、配置配線は今回再測定していない。

## AE350 と DDR3

[回路別性能と再実行手順](../tang138k-sv-performance.md) では EXTS 50 MHz、Fabric 80 MHz、物理 8 PE の有効 1・8 PE を比較した。[一般 SV](sv.csv) 45/48、[追加](extra.csv) 16/18、[SD 系](sd.csv) 2/4 が一致。除算未対応 2 条件と容量超過 5 条件は未実行。[SNN](snn.csv) は 35 ステップ、[Ising](cooling.csv) は全展開可能な条件、[タイル](tiles.csv) は 7 サイズを照合した。

[キャッシュ比較](../tang138k-ple-cache-banks.md) は物理 1・2・4・8 PE の全 44 条件と 1,584 tick の記録が前回と一致した。バス、割り込み、キャッシュ、TEMP、ストリーム、NN の再実行試験も合格。

## CPU_V1 と SDRAM

CPU クロック数を記録。1 GHz への換算値は仮定。一般・モーター・NN は 8 PE 搭載、PLE キャッシュ 64 KiB。過去の SDRAM 版より時間のかかるケースがある。AE350 用キャッシュの効果は上の同一トレース比較で評価する。

| 試験 | 計測・照合条件 |
|---|---|
| [一般](general.csv) | 17 回路 × 2、除算の PLE 指定は CPU にフォールバック |
| [モーター](motor.json) | 4・8・16・32 軸、4,096 tick 中先頭 256 を除外 |
| [大型 NN](network.json)・[小型 NN](small.json) | 1,024・4,096 tick 中先頭 64 を除外。JSON の 0 は CPU、他は有効 PE 数。容量を超える幅は除外 |
| [SNN 転送](snn-memory.csv)・[DMA](snn-dma.csv)・[従来処理](snn-baseline.csv)・[回収なし](snn-kernel-baseline.csv) | 10 万ニューロン × 3 ステップの CPU クロック平均。DMA 対応の同一モデルを使用 |
| [Ising](ising-v1.txt)・[タイル](tiles-v1.csv)・[DMA 検証](dma-verify.csv) | 全展開は有効半スイープ、タイルは 7 サイズ × 3 方式、DMA 検証は 5 サイズ × 4 幅 |
| [汎用タイル](workloads.csv) | 8 回路 × 3 サイズ × 3 方式。初回は計測信号がないモデルで集計失敗。計測対応モデルで全 72 条件合格 |
| [Phase 4B](phase4b.json) | 内部メモリ版。32 軸の 8 PE は 1,606 クロックで前回と一致 |

PE 参照試験のクロック端子と MMIO テストの install 引数を現行の呼び出しに合わせて再実行した。比較値の変更はない。PE・パイプライン・競合・SDRAM キャッシュ・DMA・UART/SPI/FIFO の照合は合格。中断した長時間試験は再実行し、完了した記録を採用した。

## 再実行

リポジトリ直下で実行する。AE350 の全測定は上の回路別手順、内部メモリ版は [Phase 4B の手順](../evaluation.md#vliw-reproduction) を参照。

```bash
mkdir -p tmp
w=$(mktemp -d "$PWD/tmp/ple-check.XXXXXXXX")
export TMPDIR="$w" CCACHE_DIR="$w/ccache"
b=SV2Rust/ple/benchmark
python3 -B SV2Rust/ple/test_regression.py
make -C hardware/sim -f makefiles/Makefile.tang138k.cpu simulate_AE350_BUS simulate_AE350_COUNTER simulate_AE350_CACHE build_AE350_SV TEST_BUILD_ROOT="$w" > "$w/build.log"
exe=$(sed -n 's/^BENCH_EXE=//p' "$w/build.log")
python3 -B hardware/sim/python_tool/ae350_cache_bench.py --work "$w/matrix" --jobs 3
python3 -B "$b/tune.py" neural_network_large stream_signature --target 8:64 --work "$w/network" --output "$w/network.json"
python3 -B "$b/tune.py" neural_network --ticks 4096 --target 8:64 --work "$w/small" --output "$w/small.json"
python3 -B "$b/tune.py" --motor-axes 4 --motor-axes 8 --motor-axes 16 --motor-axes 32 --ticks 4096 --warmup 256 --target 8:64 --work "$w/motor" --output "$w/motor.json"
python3 -B "$b/ising.py" --work "$w/ising"
python3 -B "$b/tile_ising.py" --work "$w/tiles" --modes cpu-tile ple8 dma8 --sizes 4 8 16 32 64 128 256 --timeout 2400
python3 -B "$b/tile_ising.py" --work "$w/verify" --verify --modes dma1 dma2 dma4 dma8 --sizes 1x1 1x9 3x5 5x7 8 --timeout 1200
python3 -B "$b/tile_workloads.py" --work "$w/workloads" --sim-dir "$w/tiles/sim" --sv alu comb logic_gate half_add lut4 lut5 mux tile_life --modes cpu ple8 dma8 --timeout 1200
sn=user_rtl/spiking_neural_network
python3 -B "$sn/evaluate_stream.py" --work "$w/dma" --group tile-dma
for group in memory baseline kernel-baseline; do
  python3 -B "$sn/evaluate_stream.py" --work "$w/$group" --sim "$w/dma/sim/obj/Vchip_tb" --group "$group"
done
```

## 実機計測用 ELF

同じシェルで以下を実行する。新しい KERNEL.MEM は PLE セッションの所有者にのみ busy カウンタの読み出しを許可する。USER.MEM は変更不要。起動モデルで両 ELF の全 20 万語、結果表示、終了コードを検証した。モデルの CPU サイクルとテスト用の busy カウンタ値は性能表に使用していない。[実機の実行手順と計測区間](../../SV2Rust/README.md#snn-の実機計測)

```bash
make -C software/os_rust BOARD=tang138k BUILD="$w/kernel" CARGO_TARGET_DIR="$w/os-target" "$w/kernel/KERNEL.MEM"
python3 -B "$sn/build_pscos.py" --work "$w/apps" --exe "$exe"
rustc --edition=2021 --test SV2Rust/bench/timing.rs -o "$w/timing"
"$w/timing"
```
