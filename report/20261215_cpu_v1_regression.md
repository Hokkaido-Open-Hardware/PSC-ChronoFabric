# CPU_V1 回帰試験（2026-12-15）

対象はトラップ後の命令フェッチと命令MMU応答の修正を含む CPU_V1。比較用には、同じ環境で PSC_RV32_FetchUnit.sv だけを修正前の HEAD に戻した作業用コピーを使用した。Verilator 5.050、cocotb 2.0.1、RISC-V GCC 14.2.0。ソース修正は行わず、テストログと生成物は tmp/psc_fpga/cpu_v1_regression/ に保存した。

| 試験 | 結果 |
|---|---|
| RISC-V公式 RV32I/M | 49/49 合格 |
| CPU基本命令・プログラム | 29/29 合格。CSR、ecall、sret、MMU、整数演算、分岐、メモリ、FFTを含む |
| PULPプログラム | 2/2 合格。cocotb のCPUコア試験 |
| 音声プログラム | 5/5 合格。再ビルドした同じ5プログラムをVerilatorのネイティブドライバで実行し、PIOの終了マーカーと期待値を照合 |
| Sv32コア | 権限・例外と誤経路フェッチの破棄 2/2 合格 |
| Sv32 MMU・TLB | 6/6 合格 |
| Sv32フェッチ | CPU_V1 のバースト有無それぞれ6ケース合格 |
| 分岐 | 5設定とデュアルFIFO試験に合格 |
| ロード・ストア | 通常、ロード／ストア例外、各アラインメント例外の5設定に合格 |
| 実コアのアラインメント例外 | 68ケース合格 |
| PULP切替、符号付きバイト演算 | 合格 |
| Sv32ロード・ストアの通常ケース | 修正前後ともシミュレーション時刻335 nsで同じ unexpected trap |
| CV DOTUP単体 | 修正前後とも予約命令エンコーディング 0x902091fb のアサーションで失敗 |
| CoreMark | Cファームウェアの machine_restart 未定義でリンク停止。スコア未取得 |

分岐テストは各設定で1,256命令をコミットした。修正前後のクロック数は全5設定で一致した。待ちなしで10,374サイクル、待ちありの4シードでは22,329／23,186／25,677／26,080サイクル。Verilator上のコアサイクルであり、実機の動作周波数の測定値ではない。

Gowinの PSC-ChronoFabric.gprj が参照するソースとリポジトリの修正版は同じ SHA-256。修正版の保存後にネットリストとビットストリームが生成された。ユーザーから修正版での実機動作が正常との報告あり。

## 再実行

リポジトリルートで以下を実行する。初回の ccache の書き込み先エラーは作業用ディレクトリを設定して解消した。古いRTL相対パスを持つ分岐・LSUランナーは作業用コピーのパスだけを現行ツリーに合わせた。

```bash
d="$PWD/tmp/psc_fpga/cpu_v1_regression"
export CCACHE_DIR="$d/ccache"
for suite in basic pulp voice; do
  make -C "$d/sim" -f Makefile.cpu.core simulate_CPU_CORE CPU_VERSION=v1 SIM_FAST=1 TEST_PROGRAM_LIST="$suite" TEST_BUILD_ROOT="$d/$suite"
done
python3 hardware/sim/tests/sv32/run_core.py --cpu v1 --build "$d/sv32_core"
python3 hardware/sim/tests/sv32/run.py --cpu v1 --build "$d/sv32_mmu"
python3 "$d/sim/tests/v1_branch_predict/run.py" --build "$d/branch-retry"
python3 "$d/sim/tests/v1_word_pipeline/run_traps.py" --build "$d/traps-retry"
python3 "$d/sim/tests/v1_word_pipeline/run.py" --sv32 --build "$d/lsu_sv32-retry"
```

反映先は /home/haruhiko/Program/PSC_RV32I/PSC-ONE/hardware/rtl/soc/cpu_v1/src/PSC_RV32_FetchUnit.sv。上書き後、PSC_FPGA側の修正版とバイト単位で一致することを確認した。

音声のネイティブ実行は、メモリ応答を待ちなしにした別モデル。終了値は順に 0x1212、0x1213、0x1214、0x1215、0x1216。実行サイクル数は順に 255,133、33,992、252,785、4,734,588、8,859,514。再実行は作業ディレクトリの voice-native/ で、各テストの .mem と期待値を以下のように渡す。

```bash
cd tmp/psc_fpga/cpu_v1_regression/voice-native
obj_dir/VPSC_RV32_core mem/audio_feature_test1.mem 0x1212
obj_dir/VPSC_RV32_core mem/audio_nn_test1.mem 0x1213
obj_dir/VPSC_RV32_core mem/voice_test1.mem 0x1214
obj_dir/VPSC_RV32_core mem/voice_test2.mem 0x1215
obj_dir/VPSC_RV32_core mem/voice_test3.mem 0x1216
```

RISC-V公式の再実行は `make -C "$d/sim" -f Makefile.riscv.sim simulate_RISCV_TESTS CPU_VERSION=v1 SIM_FAST=1 RISCV_RUN_DIR="$d/riscv-run"`。結果は riscv.log。
