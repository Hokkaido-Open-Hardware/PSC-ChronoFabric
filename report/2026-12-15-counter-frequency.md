# 8ビット counter の PLE_CLK 限界周波数

CPU_V1 の PSC_ONE_Chip_sim を 100 MHz で動かし、外部 PLE_CLK の周期を整数 ns で変更した。初回に同期リセット、全32周期で en=1 とした。既存の Verilator チップモデル、counter ファームウェア、cocotb の GPIO 締切判定を使用し、成功時は GPIO 出力32個を元の SystemVerilog の参照ログと照合した。

| PLE_CLK 周期 | 周波数 | 結果 |
|---:|---:|---|
| 2,006 ns | 0.498504 MHz | 32周期すべて合格。GPIO は 0 から 31 まで順に一致 |
| 2,005 ns | 0.498753 MHz | 2回目の立ち上がりで、初回の GPIO 書き込みの観測が締切超過 |

判定には初回のリセット値 0 の書き込みも含む。テストベンチは GPIO の書き込み応答後、メインクロックの立ち下がりで出力を採取する。この結果は既定の開始位相と32周期の入力列に対する RTL シミュレーション値。実機の最大周波数と、リセット後の定常動作だけの限界は未測定。

## 再実行

リポジトリ直下で実行する。2本目は締切超過で失敗する。

```sh
make -C hardware/sim -f Makefile.psc_fpga simulate_FPGA SV_FILE=counter TICKS=32 PLE_CLK_PERIOD_NS=2006
make -C hardware/sim -f Makefile.psc_fpga simulate_FPGA SV_FILE=counter TICKS=32 PLE_CLK_PERIOD_NS=2005
```
