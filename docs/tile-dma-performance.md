# SDRAM PLEの自律タイル実行

256×256イジングモデルの1スイープは、CPU_V1 RTLシミュレーションの8 PE構成で **15,918,762クロック**。提示された従来PLEの66,860,999クロックに対して **4.20倍**、CPUタイル方式の81,284,767クロックに対して **5.11倍**。同一ビルドで再測定した比較値に対してはそれぞれ **4.12倍、5.14倍**だった。1 GHzを仮定すると62.82スイープ／秒に相当する。 [イジング測定CSV](tile-dma-ising.csv)

## ハードウェアとランタイム

- CPU_V1のSDRAM PLEにオプションのタイルDMAを接続した。DMAは行・列のタイル原点を行優先で巡回し、既存のPLEキャッシュを経由して入力値をPORT領域に置く。既存のVLIWエントリを実行した後、OUTS領域から結果を取得して指定先に書き込む。CPUの起動と完了確認は位相ごとに1回。8 PEでは既存のSNN用命令再利用RAMの先頭128行を共用できる。
- 1次元は行数1で指定する。1回の実行は同じ行数・列数・行ストライドを持つ最大4領域を使う。領域と符号付き行・列オフセットを入力ポートごとに指定する。範囲内の別タイルはHaloとして通常どおり読み、配列の外はポートごとの定数に置き換える。入力には定数を直接指定でき、通常のMMIOで設定済みの入力ポートも使える。
- 出力記述子が書き込み先と集計先を選ぶ。端数タイルの範囲外要素では書き込みも集計も省略する。書き込み先に指定しないワードは元の値を保持する。ダブルバッファでは領域の組み合わせを入れ替える。インプレース実行では、各入力が別タイルの更新対象と重なる配置をRustが拒否する。
- 2本の独立したアキュムレータでSUM、XOR、AND、OR、MIN、MAXを実行できる。各アキュムレータに演算、符号、1～32ビットの幅、初期値を指定する。出力ごとに入力語の有効幅を指定し、符号付き演算ではその幅から符号拡張する。SUMは指定幅で折り返す。
- `TileDma::attach` で既存のSV2Rust命令列を一度ロードする。`configure` で領域、タイル寸法、ポート記述子、境界条件、集計を設定し、`execute` で全タイルの終了と集計値を取得する。SDRAM PLE、専用キャッシュ、`PLE_TILE_DMA=1` が必要。CPU管理型の `TilePle` と従来のSNNストリーミングAPIも使用できる。 [DMA RTL](../hardware/rtl/accelerator/ple/src/ple_sdram.sv) · [Rust API](../SV2Rust/ple/runtime/tile_dma.rs)

### メモリ所有権とエラー

DMA用SDRAMは `PLE_RAM_BASE + 0x20000` 以上、`PLE_RAM_BASE + 0xe0000` 未満。既定の基底では `0x0014_0000..0x0020_0000`。ソフトウェアは使う範囲をアロケータや他のDMAから予約する。この窓には従来SNNの常駐バッファも含まれるため、両方を使う場合は領域と所有者を管理する。

CPUで初期化・変更した後は `publish_cpu_writes` でキャッシュを同期する。実行終了時点で全書き込みがPLE専用キャッシュに反映され、次のPLE位相から参照できる。CPUへ所有権を戻す際は `acquire_cpu` でPLEの書き戻しとCPUのキャッシュ無効化の両方を待つ。状態をCPUへ回収するときは、同期が終わってからCPUで参照する。

Rustは領域全体のストライドと終端を検査し、重複領域やタイルをまたぐ依存を拒否する。RTLはアクセスごとに座標、拡張幅で計算したアドレス、開始・終了境界を検査する。エラー時は処理を打ち切り、完了レジスタに理由を残す。既に反映された書き込みは保持される。二重バッファでは失敗した出力領域を再初期化してから再実行できる。インプレースでは元状態から再開する場合にチェックポイントが必要になる。SDRAM応答が返らない場合のハードウェアタイムアウトは未実装。

### 設定レジスタ

MMIO基底は `0x1000_b000`、表はバイトオフセット。レジスタとSDRAMデータは32ビットワード。ビット範囲は上位から下位の順。

| オフセット | 設定・読み出し |
| --- | --- |
| `0xb8` | 機能ID `0x54494c31` |
| `0xbc` | PLEのSDRAM基底 |
| `0xc0` | 配列の行数[31:16]、列数[15:0] |
| `0xc4` | タイルの行数[31:16]、列数[15:0] |
| `0xc8` | 行ストライド[15:0]。単位はワード |
| `0xcc` | 入力記述子数[6:0]、出力記述子数[13:7]、命令再利用[14] |
| `0xd0`、`0xd4`、`0xd8` | 領域番号[1:0]、開始、終端。開始・終端はSDRAM基底からのバイトオフセット。終端は領域に含まない |
| `0xdc` | 0を書いて記述子の投入位置を先頭に戻す |
| `0xe0` | ポート[5:0]、領域[7:6]、種別[9:8]、集計先[11:10]、書き込み有効[12]、集計入力幅−1[17:13] |
| `0xe4` | 1記述子の符号付き行オフセット[31:16]、列オフセット[15:0] |
| `0xe8` | 境界値または定数。記述子を確定して次の位置へ進む |
| `0xec` | アキュムレータ0[8:0]、1[17:9]。各9ビットは演算[2:0]、幅−1[7:3]、符号付き[8] |
| `0xf0`、`0xf4` | 書き込みで初期値、読み出しで集計値 |
| `0xf8` | 実行するVLIWエントリのPCを書いて開始 |
| `0xfc` | 完了まで待つ読み出し。0は完了、8は設定エラー、9は領域外、10は未出力ポート、11は命令エラー |

記述子は入力、出力の順に投入する。種別0は配列入力、1は定数、2は既存入力ポート、3は出力。集計先0は無効、1はアキュムレータ0、2はアキュムレータ1。演算0は無効、1はSUM、2はXOR、3はAND、4はOR、5はMIN、6はMAX。

## イジングモデル

イジングのSVから、結合符号、近傍寄与、反転、PRNG、エネルギー差、スピン数の差を計算するVLIW命令列を生成した。温度制御はRustで維持した。位相Aの全タイル終了後に位相Bを開始し、Bは更新済みのAを読む。両位相の集計値を加算して各時点のエネルギーとスピン数を得る。固定条件のスイープに加え、奇数寸法、端数タイル、冷却完了、停止後の設定変更と再開も照合した。 [SVカーネル](../user_rtl/ising_anneal_matrix/tile_site.sv)

### CPU_V1 RTLシミュレーションのクロック／スイープ

| サイズ | CPU | 管理1 PE | 管理2 PE | 管理4 PE | 管理8 PE | DMA 1 PE | DMA 2 PE | DMA 4 PE | DMA 8 PE |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| 4×4 | 23,493 | 55,798 | 24,423 | 20,877 | 19,084 | 154,763 | 121,723 | 117,709 | 114,831 |
| 8×8 | 82,601 | 208,429 | 87,224 | 73,040 | 65,823 | 296,283 | 141,144 | 126,486 | 112,949 |
| 16×16 | 317,579 | 819,291 | 339,883 | 283,147 | 254,234 | 904,144 | 265,148 | 207,412 | 159,751 |
| 32×32 | 1,266,373 | 3,271,421 | 1,357,788 | 1,130,844 | 1,015,147 | 3,277,080 | 735,919 | 501,465 | 338,011 |
| 64×64 | 5,096,285 | 13,107,563 | 5,445,259 | 4,537,483 | 4,074,650 | 12,792,748 | 2,631,417 | 1,716,139 | 1,090,218 |
| 128×128 | 20,396,729 | 52,430,528 | 21,779,119 | 18,148,015 | 16,296,638 | 50,674,170 | 10,180,308 | 6,542,243 | 4,005,213 |
| 256×256 | 81,853,572 | 210,099,258 | 87,486,147 | 72,961,731 | 65,556,178 | 202,677,256 | 40,588,859 | 26,042,471 | **15,918,762** |

4×4、8×8では記述子検証とMMIOによる設定の比率が大きく、管理型8 PEが速かった。256×256の1 PEでは単一バンクの命令タグと命令本体の競合が残り、DMAの改善は管理型1 PE比1.04倍だった。DMA版の命令行数は1／2／4／8 PEで872／437／227／129行。

### 256×256、8 PEでの段階比較

| 実行方式 | 総クロック | CPU管理クロック | 起動／スイープ | MMIOバイト | SDRAM総バイト | PLEのSDRAMバイト | PLEキャッシュヒット率 | バンク競合クロック | PE演算稼働率 |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| CPU管理型 | 65,556,178 | 54,029,932 | 8,192 | 1,212,416 | 4,048,224 | 320 | 99.9998% | 2,301,950 | 1.0091% |
| DMA、CPU集計 | 38,475,788 | 21,072,268 | 2 | 1,344 | 2,819,776 | 1,764,672 | 99.8558% | 3,112,820 | 2.2090% |
| DMA、PLE集計 | 18,275,947 | 85,995 | 2 | 1,728 | 1,655,648 | 1,651,136 | 99.8565% | 3,112,820 | 4.6505% |
| DMA、PLE集計・命令再利用 | **15,918,762** | **85,995** | **2** | **1,728** | **1,001,152** | 996,640 | 99.9153% | 3,112,820 | 5.3391% |

管理型からDMAとCPU集計へ切り替えて41.3%短縮し、集計をPLEへ移してさらに52.5%短縮、命令再利用でさらに12.9%短縮した。8,192タイルの物理実行数は同じ。PLE側へ状態転送が移ったため、PLEのSDRAM転送は増えた一方で、SDRAM総転送は75.3%減った。

CPU_V1のAXI RAMテストベンチでIキャッシュ8 KiB、Dキャッシュ4 KiB、PLEキャッシュ64 KiB。全方式で書き戻しと同じエネルギー・スピン数の集計を計測区間に含めた。初回命令ロードと検証専用の全状態回収を計測区間の外に置き、CPUで集計する方式の同期と読み戻しは計測区間に含めた。位相別に全状態を照合するため、DMAの各位相終了後に検証用のキャッシュ同期を行った。

CPU管理クロックは総クロックからPLE busy区間またはCPU生成カーネル区間を引いた値。MMIO量はPLEの要求に対する32ビットデータ量。SDRAM総量はAXIの有効データビート数、PLE分は専用キャッシュが完了した32バイトのライン転送数から算出した。バンク競合は、別リクエストと同じバンクを要求したヒットが優先度で保留されたクロックを数えた。PE演算稼働率は算術・論理実行スロット数を総クロックとPE数の積で割った値。 [全構成・カウンタ](tile-dma-ising.csv)

## 他のSystemVerilog回路

`alu.sv`、`comb.sv`、`logic_gate.sv` と、上下左右を読むセル・オートマトン `tile_life.sv` を2×4タイルで実行した。16×16、64×64、128×128の3サイズを、CPU_V1および管理型・自律型各1／2／4／8 PEで測定した。4回路×3サイズ×9方式の108条件で全出力ワードと集計がIcarusと一致した。3ワードの行パディングを設け、各方式で保持を確認した。同じSV出力をSDRAMに保存し、32ビットSUMを集計する区間を測定した。命令ロード、初期化、照合用の読み戻しは計測区間の外。 [追加SV測定CSV](tile-dma-workloads.csv)

| 128×128 | CPU_V1 | 管理型8 PE | 自律型1 PE | 自律型2 PE | 自律型4 PE | 自律型8 PE | CPU比 | 管理型8 PE比 |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| `alu.sv` | 8,946,948 | 7,993,962 | 23,419,734 | 4,691,033 | 3,077,546 | 1,879,060 | 4.76× | 4.25× |
| `comb.sv` | 6,519,686 | 4,726,421 | 7,265,420 | 1,550,127 | 1,078,227 | 782,530 | 8.33× | 6.04× |
| `logic_gate.sv` | 6,384,822 | 4,558,447 | 4,558,739 | 1,128,654 | 872,470 | 665,564 | 9.59× | 6.85× |
| `tile_life.sv` | 15,418,131 | 12,650,335 | 6,431,187 | 1,751,221 | 1,361,789 | 1,121,289 | 13.75× | 11.28× |

8 PEでは4回路すべてでCPUによる起動が2,048回から1回へ減った。セル・オートマトンの効果が最も大きく、全セルの5入力をCPUが収集する経路をDMAへ移せた。1 PEのALUと`comb.sv`は同条件のCPU_V1より遅かった。 [追加SVファームウェア](../SV2Rust/ple/benchmark/tile_workload_firmware.rs)

追加の再評価では、既存の組み合わせ回路7本と10万ニューロンのSNNでも汎用DMAを測定した。通常のCPU_V1・PLE経路および専用RTLの結果と合わせて掲載した。 [全既存SVの再評価](sv-reevaluation.md)

## Tang Nano 20Kの合成・配置配線

Gowin V1.9.12.03、GW2AR-LV18QN88C8/I7、1 PE、PLE専用キャッシュ8 KiBで単体タイミングラッパーを比較した。クロック制約は60 MHz。DMAリダクションの回路差は `TILE_REDUCE` の合成設定で測った。8 PEで利用した命令再利用RAMは既存SNNと共用する。 [FPGA測定CSV](tile-dma-area.csv)

| 1 PE単体構成 | Logic | LUT | FF | BSRAM | 配置配線後のFmax |
| --- | ---: | ---: | ---: | ---: | ---: |
| 従来PLE | 5,327 | 4,836 | 1,893 | 6 | 60.045 MHz |
| DMA | 6,046 | 5,176 | 2,211 | 9 | 56.980 MHz |
| DMA＋リダクション | 6,743 | 5,838 | 2,357 | 9 | 57.120 MHz |

DMAの追加で340 LUT、318 FF、3 BSRAMが増えた。リダクションの追加で662 LUT、146 FFが増えた。DMA有効時の単体ラッパーは配置配線が完了し、60 MHzの制約には達しなかった。

現行周辺回路を含むTang Nano 20K SoCの作業コピーでは、従来構成が21,594 Logic、DMA・リダクション付きが23,102 Logicで、どちらもデバイスの上限20,736 Logicを超えた。SoCのFmaxと実機性能は未計測。当時の Tang Mega 138K の評価は途中で停止した。後日の [Tang 138K の Ising 評価](tang138k-sv-performance.md#ising-のタイル実行)では自律 DMA を無効にし、MMIO と PLE の処理時間を測定した。

## 検証と回帰

- イジングの性能測定は77条件で、リセット、開始、位相A後、位相B後の全スピン、PRNG、結合・局所磁場を含む状態ワード、エネルギー、スピン数、スケジュール状態が独立Pythonモデルと一致した。4×4から128×128までは元のSystemVerilogもIcarusで照合した。256×256の参照はPythonモデルを使用した。
- 1×1、1×9、3×5、5×7、8×8で冷却・再起動と端数タイルを検証し、4種類のPE構成で合計2,408スナップショットが一致した。セル・オートマトンの別試験では、1次元と2次元の二重バッファ、行パディング、6種の集計の符号付き・なし、範囲外、未出力ポート、異常後の再実行を全PE構成で確認した。
- SV2Rust機能・拒否試験、PLE回帰8件、Rustタイル試験3件が合格した。既存17回路はCPU_V1／PLE 2・8 PEの68条件でIcarusと照合した。既存SNNは最大900,009エッジのSV・Rust照合と、100,000ニューロンのCPU_V1＋PLEストリーミング8構成が合格した。CPU_legacyとCPU_V2のRTLに差分はない。

## 再実行

リポジトリのルートで実行する。CPU_V1の測定はVerilator 5.050、Yosys 0.52、Icarus Verilog、Rust 1.97.1の `riscv32im-unknown-none-elf` ターゲット、RISC-V binutilsを使用した。

```sh
work=$(mktemp -d "$PWD/tmp/tile-dma.XXXXXX")
python3 -B SV2Rust/ple/benchmark/tile_ising.py --work "$work/ising" \
  --modes cpu-tile ple1 ple2 ple4 ple8 dma1 dma2 dma4 dma8 dma8-cpu-reduce dma8-no-replay \
  --jobs 12 --timeout 1000 --max-cycles 1000000000
python3 -B SV2Rust/ple/benchmark/tile_ising.py --work "$work/ising-odd" --sim-dir "$work/ising/sim" \
  --modes dma1 dma2 dma4 dma8 --verify --sizes 1x1 1x9 3x5 5x7 8
python3 -B SV2Rust/ple/benchmark/tile_ising.py --work "$work/ising-sv128" --sim-dir "$work/ising/sim" \
  --modes dma8 --sizes 128 --sv-max 16384 --timeout 900
python3 -B SV2Rust/ple/benchmark/tile_workloads.py --work "$work/workloads" --sim-dir "$work/ising/sim"
python3 -B SV2Rust/ple/benchmark/tile_dma_check.py --work "$work/dma-check" --sim-dir "$work/ising/sim"
python3 -B SV2Rust/ple/benchmark/tile_area.py --work "$work/gowin"
TMPDIR="$work" python3 -B SV2Rust/test.py
TMPDIR="$work" python3 -B SV2Rust/ple/test_regression.py -v
rustc --edition=2021 --test SV2Rust/ple/runtime/tile_test.rs -o "$work/tile-test"
"$work/tile-test"
python3 -B report/ple_sv_file/measure.py --work "$work/general" --csv "$work/general.csv"
python3 -B user_rtl/spiking_neural_network/evaluate.py --work "$work/snn-sv" --check-only
python3 -B user_rtl/spiking_neural_network/evaluate_stream.py --work "$work/snn-stream" --group memory --sweeps 1
```

## 変更ファイル

| 対象 | ファイル |
| --- | --- |
| SDRAM PLEとキャッシュ | [ple_sdram.sv](../hardware/rtl/accelerator/ple/src/ple_sdram.sv)、[ple_cache.sv](../hardware/rtl/accelerator/ple/src/ple_cache.sv)、[stream_timing.sv](../hardware/rtl/accelerator/ple/tb/stream_timing.sv) |
| CPU_V1とボード設定 | [PSC_ONE_RV32_core.v](../hardware/rtl/soc/cpu_v1/src/PSC_ONE_RV32_core.v)、[PSC_ONE_SOC.v](../hardware/rtl/soc/soc_top/PSC_ONE_SOC.v)、[PSC_ONE_Chip.v](../hardware/rtl/tang20k/top/PSC_ONE_Chip.v)、[PSC_ONE_138K_Chip.v](../hardware/rtl/tang138k/top/PSC_ONE_138K_Chip.v) |
| SV2Rust・Rust | [sv2rust.py](../SV2Rust/sv2rust.py)、[tile_dma.rs](../SV2Rust/ple/runtime/tile_dma.rs)、[イジングの位相管理](../user_rtl/ising_anneal_matrix/tile.rs)、[イジングのワークアイテム](../user_rtl/ising_anneal_matrix/tile_site.sv) |
| イジングと共通測定 | [tile_ising.py](../SV2Rust/ple/benchmark/tile_ising.py)、[tile_firmware.rs](../SV2Rust/ple/benchmark/tile_firmware.rs)、[tile_profile.svh](../SV2Rust/ple/benchmark/tile_profile.svh)、[cache_tb.sv](../SV2Rust/ple/benchmark/cache_tb.sv)、[tune.py](../SV2Rust/ple/benchmark/tune.py) |
| 異種回路とFPGA評価 | [tile_life.sv](../SV2Rust/ple/benchmark/tile_life.sv)、[tile_dma_check.py](../SV2Rust/ple/benchmark/tile_dma_check.py)、[tile_dma_test.rs](../SV2Rust/ple/benchmark/tile_dma_test.rs)、[tile_workloads.py](../SV2Rust/ple/benchmark/tile_workloads.py)、[tile_workload_firmware.rs](../SV2Rust/ple/benchmark/tile_workload_firmware.rs)、[tile_area.py](../SV2Rust/ple/benchmark/tile_area.py) |
| ドキュメントと測定結果 | [README.md](../README.md)、[SV2Rust README](../SV2Rust/README.md)、本報告、[イジングCSV](tile-dma-ising.csv)、[追加SV CSV](tile-dma-workloads.csv)、[FPGA CSV](tile-dma-area.csv) |
