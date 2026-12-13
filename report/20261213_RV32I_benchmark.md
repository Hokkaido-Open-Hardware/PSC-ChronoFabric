# RV32I SystemVerilog ベンチマーク

## 測定結果

| シミュレータ | クロック数 | 実行時間 | 速度 | 最大RSS | チェックサム |
| --- | ---: | ---: | ---: | ---: | --- |
| Icarus Verilog 12.0 | 1,000,000 | 24.85 s | 40,242 cycles/sec | 7,784 KiB | `7a6da564` |
| Verilator 5.050 | 1,000,000 | 0.13 s | 約7,692,308 cycles/sec | 3,960 KiB | `7a6da564` |

1クロックはclockの立ち上がり1回。両シミュレータで同じSystemVerilog、同じ命令イメージ、同じクロック数を使用し、全クロックのPC・命令・ALU出力を混合したチェックサムが一致した。波形出力なし。時間はシミュレーションのみを計測し、コンパイルと初期化を含めない。RSSはGNU timeの最大値。実行時間は短いため、複数回中央値ではなく1回の測定値であり、ホスト負荷による変動を含む。

## RTLの変更

`RV32I.sv`をSystemVerilogの`logic`、`always_ff`、`automatic`関数に変更した。非ブロッキング代入の`#1`遅延を外し、クロック端で状態を更新するRTLにした。これによりIcarusとVerilatorで同じクロック端の観測ができる。リセットはPCだけに作用し、レジスタファイルとメモリは初期化しない元の動作を維持する。テストベンチは起動時にPCのリセット遷移を明示する。

この測定はIcarusとVerilatorの比較である。SV2Rustは`$readmemh`による配列初期化と可変アドレスの配列読み書きをまだ扱えないため、Rust測定値は取得していない。

## 再実行

リポジトリルートから実行する。必要なツールはIcarus、Verilator、GNU time、RV32向けGNU assembler/objcopy。

```sh
riscv64-unknown-elf-gcc -march=rv32i -mabi=ilp32 -nostdlib \
  -Wl,-Ttext=0,--no-relax user_rtl/RV32I/benchmark.s -o /tmp/rv32i.elf
riscv64-unknown-elf-objcopy -O binary -j .text /tmp/rv32i.elf /tmp/rv32i.bin
python3 -c 'from pathlib import Path; b=Path("/tmp/rv32i.bin").read_bytes(); Path("user_rtl/RV32I/test.hex").write_text("".join(f"{x:02x}\\n" for x in b.ljust(4096,b"\\0")))'
iverilog -g2012 -s tb -o /tmp/rv32i-sim user_rtl/RV32I/RV32I.sv user_rtl/RV32I/benchmark_tb.sv
(cd user_rtl/RV32I && /usr/bin/time -f 'elapsed=%e rss_kib=%M' vvp /tmp/rv32i-sim)
CCACHE_DISABLE=1 verilator --binary --timing -Wno-fatal -O3 -CFLAGS -O3 \
  --top-module tb --Mdir /tmp/rv32i-obj user_rtl/RV32I/RV32I.sv user_rtl/RV32I/benchmark_tb.sv
(cd user_rtl/RV32I && /usr/bin/time -f 'elapsed=%e rss_kib=%M' /tmp/rv32i-obj/Vtb)
```

テストベンチは実行時の作業ディレクトリから`test.hex`を読み込む。生成した入力イメージは再実行後、不要であれば削除する。
