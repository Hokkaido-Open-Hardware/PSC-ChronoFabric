# 8ビット image_processor のチップ上クロック測定

CPU_V1 の `PSC_ONE_Chip_sim` 上で `LANES=4` の `image_processor` を実行し、CPUが各 `PLE_CLK` 周期内に出力を書き終える周期を調べた。各 tick の `out_valid` と4レーン分の `rgb_out` を元の SystemVerilog の参照モデルと照合した。入力は `SV2Rust/simulate.py` の固定シード473による8 tickで、初回 tick は同期リセット。メインクロックは100 MHz。

| PLE_CLK 周期 | 周波数 | 結果 |
|---:|---:|---|
| 46,093 ns | 0.021696 MHz | 8 tickすべて合格 |
| 45,702 ns | 0.021881 MHz | tick 1 の出力期限を超過 |

この入力列とシミュレーション条件では、合格を確認した最高周波数は約 **0.0217 MHz（21.7 kHz）**。判定は tick ごとの全出力を対象とする。実機の最大周波数ではなく、8 tickのシミュレーションで確認した値。

## 再実行

```sh
TICKS=8 PLE_CLK_PERIOD_NS=46093 make -C hardware/sim -f Makefile.psc_fpga simulate_FPGA SV_FILE=image_processor
TICKS=8 PLE_CLK_PERIOD_NS=45702 make -C hardware/sim -f Makefile.psc_fpga simulate_FPGA SV_FILE=image_processor
```
