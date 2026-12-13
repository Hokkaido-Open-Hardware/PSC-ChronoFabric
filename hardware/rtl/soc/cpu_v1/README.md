# PSC-RV32 FPGA V2 命令仕様

V1の整数レジスタファイル（x0〜x31）、命令フェッチ、ISSUE/EX、EX/MEM、MEM/WB、コミット、例外、メモリインターフェースを使用する。V2の差分は同名の [Decoder](src/Decoder.sv) と [Execute](src/Execute.sv)。既存のCPU用Makefileからは `CPU_VERSION=fpga_v2` で選択する。従来の `CPU_VERSION=v2` は別系統の実験コアを指す。

## エンコーディングと動作

全命令が32ビットR形式。`[31:25]=funct7`、`[24:20]=rs2`、`[19:15]=rs1`、`[14:12]=funct3`、`[11:7]=rd`、`[6:0]=opcode`。以下ではA=rs1、B=rs2、L/Hは下位/上位16ビット、rol1は16ビット内の左1ビット回転、+は各16ビットレーン内の加算を表す。

| 命令 | opcode | funct7 | funct3 | rdの32ビット値 |
| --- | ---: | ---: | ---: | --- |
| ROL16X2.1 | 0x0b | 0 | 0 | {rol1(A.H), rol1(A.L)}。rs2フィールドはx0固定 |
| ADD16X2 | 0x0b | 0 | 1 | {A.H + B.H, A.L + B.L} |
| ROLADD16.CHAIN | 0x0b | 0 | 2 | {rol1(A.H) + A.L, rol1(A.L) + B.H} |
| LUT4 | 0x0b | 0 | 3 | A[B[3:0]] をゼロ拡張 |
| BEXT（LUT5） | 0x33 | 0x24 | 5 | A[B[4:0]] をゼロ拡張。RV32 Zbsのレジスタ形式bextと同じ |

最初の4命令はcustom-0を使用する。上記以外のcustom-0エンコードは不正命令となる。BEXTだけを追加したため、ツールチェーンにはZbs全体を有効と宣言しない。LUT5はBEXTと同じ演算なのでこの標準エンコードに割り当てた。真理値表のbit 0が全入力0の出力に対応する。

EXの組み合わせ回路で演算し、EXレイテンシは1クロック。独立した命令のEXスループットは1命令/クロックである。ロード待ち、RAW依存、フェッチ待ちを含むプログラム上の実行時間は別途測定する。回転は固定配線で実装し、融合命令の加算深さは16ビット。上位レーンに下位レーンのキャリーを渡さない。読み出し元と書き込み先のレジスタの重なりは通常のR形式と同じ扱いとなる。

## 検証

[命令テストベンチ](instruction_tb.sv) はデコードからEXの結果までを毎クロック検査する。各命令について境界値の直積64組と疑似ランダム256組、計1,600組を照合する。さらに予約エンコード9件の例外と書き込み禁止を検査する。フルコアでは生成コードの実行を元のSVと比較し、既存のRV32I/M命令も回帰テストする。

```sh
python3 SV2Rust/phase2/instructions.py --build /tmp/psc-phase2/unit
python3 SV2Rust/phase2/isa.py --build /tmp/psc-phase2/regression
```
