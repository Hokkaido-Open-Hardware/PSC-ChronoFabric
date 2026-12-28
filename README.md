# PSC-ChronoFabric

[日本語版](README_JP.md)

## 1. Project overview

**PSC-ChronoFabric runs virtual models of logic circuits that would normally be implemented as dedicated hardware on an FPGA.** A counter, for example, increments each time it receives a pulse. A program can reproduce that behavior by computing the next count from the current count and the input.

CPU_V1, a RISC-V processor, performs these calculations. A dedicated accelerator, the **PSC Logic Engine (PLE)**, uses a **very long instruction word (VLIW)** format. The PLE RTL supports 1, 2, 4, or 8 processing elements (PEs). The SD boot configuration for the Tang Nano 20K uses **one PLE containing one PE**. Earlier diagrams and documents use the project's former name, PSC-FPGA.

[![Phase 4B architecture. A RISC-V CPU controls the PLE, and up to eight processing elements compute the circuit's next state.](docs/PSC-FPGA.png)](docs/PSC-FPGA.png)

The current SDRAM version of the PLE has **1,024 instruction rows and two state banks of 512 words each**. Each row has one 64-bit slot per physical PE. The Tang Nano 20K defaults to an **8 KiB instruction cache, a 4 KiB data cache, and an 8 KiB private PLE cache**. The 8-PE chip simulation splits a 64 KiB private PLE cache into one bank per PE. The PLE and CPU caches access SDRAM through a shared AXI bridge. [Board-level RTL](hardware/rtl/tang20k/top/PSC_ONE_Chip.v) · [SDRAM configuration](docs/evaluation.md#ple-sdram)

In a chip-level RTL simulation of the DDR3 version for the Tang Mega 138K, 8 PEs with a 64 KiB private cache achieved **about 2,685 inferences per second on the large fully connected network, 21.730 ms per step on a spiking neural network (SNN) with 100,000 neurons, and 567.267 ms for 512 sweeps of a 4×4 Ising annealer**. [Performance and timing boundaries by circuit](docs/tang138k-sv-performance.md)

On [Tang Mega 138K hardware with L1 and shared L2 caches](#snn-hardware-measurements-on-the-tang-mega-138k), the state of all 100,000 neurons remained in L2. With the PLE at 60 MHz, we measured **79.50 Hz with the state kept in L2 and 41.93 Hz including full readback**.

### ASIC evaluation with ASAP7

We routed each block for 1 GHz and analyzed the extracted layout. **All four PLE configurations met 1 GHz. Every block, including the CPU, missed 1.5 GHz.** Fmax is the highest frequency tested that met both setup and hold constraints. Power estimates use 500 MHz, which all blocks met.

| Block | Fmax (MHz) | Core area (mm²) | Power at 500 MHz (mW) |
|---|---:|---:|---:|
| PSC-RV32IM | 951.47 | 0.01198100 | 7.549 |
| PLE 1 PE | 1,025.22 | 0.00407056 | 2.894 |
| PLE 2 PE | 1,174.54 | 0.00610132 | 4.323 |
| PLE 4 PE | 1,177.72 | 0.01033370 | 7.219 |
| PLE 8 PE | 1,139.73 | 0.01890930 | 12.696 |

ASAP7 is a predictive research PDK. These block estimates exclude external memory and caches. [Conditions, timing sweep and layouts](ASIC/README.md)

### FABulous FPGA fabric on ASAP7

The routed fabrics include configuration storage and control, switch matrices, programmable wiring, internal I/O and termination tiles. All three sizes finished with zero detailed-routing DRC violations.

| LUT4s | Core area (mm²) | LUT4s/mm² |
|---:|---:|---:|
| 128 | 0.0379517 | 3,373 |
| 512 | 0.126860 | 4,036 |
| 2,048 | 0.460823 | 4,444 |

The separate CPU and 8-PE cores sum to 0.0308903 mm². At the largest fabric's density this corresponds to the area of about 137 LUT4s. This estimate excludes integration overhead and implies no functional equivalence. User design Fmax and workload power remain unmeasured. [Fabric results, assumptions and GDSII](ASIC/README.md#fabulous-fpga)

## 2. Motivation and goals

Device control depends on both the result a circuit produces for a given input and when that result becomes available. For example, if a controller samples a sensor at regular intervals, it must finish processing each sample before the next one arrives.

This project reproduces a circuit's behavior one update at a time and measures how fast it can run while meeting its deadlines. We are exploring how often we can handle design changes by recompiling and running a program, avoiding a new FPGA placement and routing run for each change.

## 3. How ChronoFabric works

1. The compiler translates a circuit written in SystemVerilog, a hardware description language, into a CPU program or PLE instructions.
2. For the PLE, the compiler analyzes dependencies and groups independent operations into a single VLIW instruction. For example, it can compute the next values of separate counters in parallel. At runtime, the CPU supplies the inputs and each PE executes the operation assigned to its slot.
3. Once all calculations are complete, the circuit applies the new values together. For example, if a counter holds 7, every calculation in that update uses 7. The counter advances to 8 when the update takes effect.

SV2Rust's AUTO mode selects CPU-only execution or the PLE and its active PE count **at compile time**. It uses a measurement profile that matches the elaborated circuit and target hardware. The generated code uses the same execution mode for every tick. If no measurements match, AUTO selects CPU-only execution. [Comparison tables and profiling instructions](docs/sv2rust-auto-performance.md)

We call one such update **one tick**. The operating frequency of a virtual logic circuit is the number of ticks it processes per second. At 1 kHz, the circuit processes one tick every millisecond.

[![Chip-level RTL simulation waveform. The counter value on the GPIO bus increases by one with each rising edge of the external PLE_CLK signal.](docs/PLE_counter.png)](docs/PLE_counter.png)

The waveform shows a chip-level RTL simulation of an 8-bit counter running on the PLE. Each rising edge of the external clock `PLE_CLK` triggers one tick. The updated count appears on `PLE_GPIO[31:0]`. The bus trace shows 0, 1, 2, …, while the individual bit traces below it show the least significant bit, `PLE_GPIO[0]`, toggling on every update. Click the image to view it at full size. [Run the simulation](#verify-a-systemverilog-counter-on-cpu_v1)

## 4. Comparison with conventional FPGAs

| Platform | How it works | What determines scale and speed |
| --- | --- | --- |
| General-purpose CPU | A program directs a fixed set of execution units and memory resources. | More instructions or memory accesses per operation increase execution time. |
| Conventional FPGA | Configurable logic and routing implement the circuit on the chip. Independent parts run concurrently. | Larger circuits use more logic and routing resources. Signal propagation delays along the paths are among the factors that determine operating frequency. |
| PSC-ChronoFabric | The CPU and PLE on the FPGA compute the behavior of the target circuit. Each VLIW instruction specifies the work for all PEs. | On a given platform, the sustainable update rate generally falls as computation and data transfers per tick increase. |

Running independent operations in parallel on the PLE can shorten a tick. The gain depends on how much work can run in parallel and how long it takes to transfer data between the CPU and PLE.

## 5. Key features

- **Verify circuit behavior tick by tick.** Feed identical inputs to the original SystemVerilog design and the compiled program, then compare their outputs at every tick.
- **Estimate the sustainable update rate.** Circuit programs running under the Rust version of PSC-OS count CPU cycles to measure the processing time for each tick. The report includes both the average and the slowest tick observed.
- **Monitor deadlines.** Set a target frequency and track the number of missed deadlines and the largest overrun, including any delay in starting a tick. Real-time operation here means completing each update within the required period.

## 6. Performance and hardware results

<a name="tang-mega-138k-の-snn-実機測定"></a>

### SNN hardware measurements on the Tang Mega 138K

Under the Rust version of PSC-OS, we compared `SNNCPU.ELF` on the Andes AE350 (**800 MHz CPU**) with `SNNPLE.ELF` on 8 PEs (**60 MHz PLE fabric**). Each PE has a 256-row instruction L1 cache. The shared 256 KiB L2 cache has 8 banks and 256-bit lines. One sweep updates each of the 100,000 neurons once. We measured 8 sweeps per implementation.

#### Hardware timing report

| Metric | SNNCPU (800 MHz) | SNNPLE (60 MHz) |
|---|---:|---:|
| Mean compute cycles (measured) | 2,481,250.38 CPU cycles/sweep | 754,064.50 PLE busy cycles/sweep |
| Compute time (derived) | 3.102 ms/sweep | 12.568 ms/sweep |
| Compute-only update rate | 322.42 Hz | 79.57 Hz |
| Update rate with state in L2, including launch and completion | — | 79.50 Hz |
| End-to-end (E2E) update rate, including full readback for the PLE | 238.49 Hz | 41.93 Hz |
| E2E neuron updates per second | 23,849,338 | 4,192,898 |
| Mismatched output words | 0 / 200,000 | 0 / 200,000 |

We calculated compute time by dividing the mean cycle count measured on hardware by the corresponding clock frequency. The update rate is the reciprocal of the mean duration of each measured interval. An update rate of 1 Hz corresponds to one sweep per second. We used the 60 MHz PLE busy counter for PLE computation and the 800 MHz CPU cycle counter for updates with state in L2 and for E2E timing. The measurements exclude initialization, UART output, and result verification.

For the CPU version, E2E time is the sum of all per-tile processing times for one sweep, including input and output. [CPU timing code](user_rtl/spiking_neural_network/pscos.rs)

For the PLE, an **update with state in L2** covers input setup, launch, and receipt of the completion response while the state stays in L2. **E2E** also includes reading the state of all 100,000 neurons back to the CPU after every sweep. [Timing code for the L2-resident version](user_rtl/spiking_neural_network/resident.rs)

- **Execution speed.** The CPU-only implementation was **4.05×** as fast for computation and **5.69×** as fast end to end.
- **Updates per cycle.** The PLE completed **3.29×** as many updates per cycle as the CPU and used **69.6% fewer** compute cycles per sweep. The CPU finished sooner in elapsed time because its clock period was shorter.
- **Comparison across PLE hardware configurations.** E2E throughput increased from **2.14 Hz** for the initial tile-by-tile implementation to **41.93 Hz**, a gain of about **19.6×**. The configurations differ in cache organization, parallel tile execution, state residency, and clock frequency.

#### Cache measurements and comparison with RTL simulation

| PLE hardware counter | Result |
|---|---:|
| Instruction L1 hit rate (first sweep / steady state) | 80% / 100% |
| Shared L2 hit rate | 100% |
| DDR3 reads / writes by the PLE (total over 8 sweeps) | 0 / 0 |

Keeping the state of all 100,000 neurons in the shared L2 let the PLE complete 8 consecutive sweeps after initialization without accessing DDR3. These counts exclude DDR3 accesses by the CPU and OS.

The [RTL simulation of the same 60 MHz configuration](docs/ae350-ple-hierarchy/split.md) and the FPGA hardware produced exactly the same mean compute count of **754,064.50 busy cycles/sweep**. E2E throughput including full readback was 48.55 Hz in the RTL bus test and 41.93 Hz on hardware. The RTL bus test excludes AE350 instruction execution and OS processing time.

### General SystemVerilog designs, neural networks, and Ising on the Tang Mega 138K

On December 21, 2026, we retested the 8-bank RTL for the Tang 138K using an **80 MHz PLE, a 50 MHz AHB bus model on the AE350 side, and a functional DDR3 model**. Timing includes input, output, and completion checks. It excludes initialization, AE350 instruction execution, and OS overhead. The following results come from simulation. Hardware performance for this 80 MHz configuration has yet to be measured.

| Workload | Result with 8 active PEs | Work measured |
|---|---:|---|
| Counter | 7.727 µs/tick | Increment on every tick |
| Image processing | 88.329 µs/tick | About 45,285 pixels/s with 4 valid pixels per tick |
| Motor control | 113.823 µs/tick | Simultaneous update of 4 axes, 5.68× the speed of 1 PE |
| Small network, 2 → 4 → 2 | 24.316 µs/tick | About 41,126 inferences/s with continuous input |
| Large network, 2 → 16 → 64 → 16 → 2 | 372.405 µs/tick | About 2,685 inferences/s with continuous input |
| SNN with 100,000 neurons | 21.730 ms/step | 24.357 ms with full state readback at every step |
| 4×4 Ising model with mixed couplings | 548.612 µs/half-sweep | 567.267 ms for 512 sweeps including start and pause operations |

- For general SystemVerilog designs, **45 of 48 configurations** matched the original designs across all 74,664 output words. Of the 22 cases with a 1-PE baseline, 19 ran faster, with a median speedup of **1.84×**. The large network exceeded capacity on 1 PE. The division circuit required unsupported instructions on both 1 and 8 PEs.
- The **Ising** results matched for all 2,122 ticks of the 4×4 model. The mixed-coupling and ferromagnetic cases reached ground-state energies of −20 and −24, respectively. Fully unrolling the 8×8 model exceeded capacity. In a separate tiled run of the first sweep of a 256×256 model, MMIO transfers and PLE execution took **1,120.520 ms** in total. This excludes gathering neighboring values and aggregating results on the host.
- All outputs matched in 16 of 18 additional test configurations. The large network and the CPU model exceeded capacity on 1 PE. For the SD card interface, the standalone SPI circuit took **27.176 µs/tick** on 8 PEs. The full controller exceeded capacity on both 1 and 8 PEs.

[Performance and measurement procedures for all designs](docs/tang138k-sv-performance.md) · [Regression tests and measurement CSV files](docs/ple-regression-20261221/README.md)

In the [AE350 configuration with L1 and state in shared L2](docs/ae350-ple-hierarchy/README.md), updates of 100,000 neurons averaged 9.431 ms per sweep over 8 sweeps including launch and completion, or 14.782 ms including full state readback. These figures come from an RTL bus test with the PLE at 80 MHz. We have yet to measure this configuration on hardware. The Tang 138K CPU defaults to 800 MHz. See the [80 MHz comparison and place-and-route assessment](docs/ae350-ple-hierarchy/implementation.md).

The [timing report for the initial tiled versions of SNNCPU.ELF and SNNPLE.ELF](SV2Rust/README.md#snn-の実機計測) covers per-tile processing and transfers in a separate test from the streaming benchmark above.

#### Parallel cache access and parallel SNN tile execution

With the same 8-PE NNPLE configuration, parallel cache access reduced the mean time from **380.607 to 372.968 µs/tick (1.0205× speedup)**. This average covers the entire 64-tick MMIO trace. The continuous inference figures in the table above keep the input valid throughout and exclude the first 64 of 1,024 ticks. [Comparison of 4 circuits across 44 configurations](docs/tang138k-ple-cache-banks.md)

For the 100,000-neuron SNN, we ran the same inputs for 3 steps under different runtime settings in the current RTL. With `0x5d`, the PLE reuses instructions and each PE handles one tile of 32 neurons.

| Stream settings | Mean PLE busy cycles/step | Input setup through completion response |
|---|---:|---:|
| `plain` (`0x00`) | 32,126,130 | 401.582 ms |
| `combined` (`0x5d`) | 1,737,978 | 21.730 ms |

The update rate increased by **18.48×**. This measures the combined effect of changing several streaming features at once. It does not isolate the contribution of the cache. Excluding initialization, the update rate was **46.02 Hz**. Across 21 cases with different network sizes and firing distributions, all 2,622,560 state values matched the reference. [Per-step SNN measurements](docs/ple-regression-20261221/snn.csv)

The [place-and-route report for the 8-bank version](docs/tang138k-ple-cache-banks.md) gives an Fmax of 80.096 MHz for `clk_x1`, with zero setup or hold violations under the 80 MHz constraint. The full chip still has timing violations involving reset deassertion and HDMI pulse width. This evaluation reran only the RTL simulation.

### CPU_V1 and SDRAM performance

We repeated the following simulations on December 21, 2026. The [measurements and reproduction instructions](docs/ple-regression-20261221/README.md) list the conditions for each test.

- **CPU and PLE comparison with SDRAM.** We reran the tests on a system with 8 physical PEs. All 34 configurations across 17 general-purpose circuits (CPU-only and PLE selected for each) matched the reference outputs. One division case fell back to the CPU. CPU-only execution was faster for each of the other 16 circuits. For 32-axis motor control, the time fell from **37,659.12 CPU cycles/tick** on the CPU alone to **33,006.72 CPU cycles/tick** with 8 PEs. [Results of the rerun](docs/ple-regression-20261221/README.md) · [AUTO evaluation with 1, 2, 4, and 8 physical PEs](docs/sv2rust-auto-performance.md)
- **Fully connected neural networks.** The large **2 → 16 → 64 → 16 → 2** network took **23,155.86 CPU cycles/tick** on the CPU alone and **13,455.80 CPU cycles/tick** with 8 PEs, a **1.72×** speedup. The small **2 → 4 → 2** network ran faster on the CPU alone at **211.94 CPU cycles/tick**, compared with **1,142.76 CPU cycles/tick** on 8 PEs. All outputs matched the original SystemVerilog in every configuration. [Results by configuration and under PSC-OS](docs/neural-network-performance.md)
- **SNN with SDRAM.** We measured 3 steps of a 100,000-neuron network on 8 PEs. For updates alone, line streaming averaged **8,761,438 CPU cycles/step** and general-purpose autonomous DMA averaged **10,484,373 CPU cycles/step**. Line streaming reduced the number of launches **from 3,125 to 1** and took **11,211,148 cycles/step** including full readback and aggregation. [Updates with and without full readback](docs/ple-regression-20261221/README.md) · [SNN test conditions](docs/snn-streaming-performance.md)
- **2D Ising annealer.** We evaluated the default 4×4 model with mixed couplings in a CPU_V1 RTL simulation. The CPU alone averaged **25,510.068 CPU cycles/half-sweep** and 8 PEs averaged **19,790.475 cycles/half-sweep (1.29× speedup)**. Outputs matched the Icarus reference for all 4,624 CPU-only ticks and all 2,122 ticks on 8 PEs. [Performance by matrix size, solution quality, and reproduction instructions](docs/ising-anneal-performance.md)
- **General-purpose tiled execution.** With autonomous DMA and 8 PEs, updating the 256×256 Ising model and aggregating the results took **41,697,078 CPU cycles/sweep**. This was **2.26×** as fast as the CPU-managed 8-PE configuration and **1.96×** as fast as CPU_V1 alone in the same test. [Tiled execution results](#ising-performance-with-general-purpose-tiled-execution)
- **Hardware tests.** CPU_V1 runs at **60 MHz** on the Tang Nano 20K. An arithmetic logic unit (ALU) completed a 32-tick run under the Rust version of PSC-OS. The mean processing time of **703.28 CPU cycles/tick** corresponds to an update rate of **85.31 kHz**. The `fat32_ls` command, which lists files on the SD card, was also reported to work in release `test_1.8.2`. [Hardware log for `fabric_run`](#fabric_run-hardware-log-under-psc-os) · [Tang Nano 20K clock settings](hardware/rtl/tang20k/top/PSC_ONE_Chip.v) · [FAT32 directory listing on hardware](docs/evaluation.md#fat32-ls)
- **Tang Nano 20K with 1 PE.** After placement and routing in Gowin EDA, the CPU achieved an Fmax of **60.151 MHz**, with zero setup or hold violations under the 60 MHz constraint. [Place-and-route results](#tang-nano-20k-place-and-route-results)

### MNIST performance on the Tang Nano 20K in RTL simulation

We ran the PSC-RV32IM (CPU_V1) and the PLE with 8 PEs at 60 MHz using the existing shared AXI bus, SDRAM controller, and GW2AR SDRAM model. On the first image in the MNIST test set, **the 8-PE version ran 1.169× as fast as native Rust**. Both versions recognized the digit 7 and produced identical INT32 scores for all 10 classes.

| Configuration | Image input cycles | Inference cycles | Total cycles | Total time (ms) | Images/s | Speedup vs. native |
|---|---:|---:|---:|---:|---:|---:|
| PSC-RV32IM / SDRAM / Native Rust | 7,616 | 1,730,695 | 1,738,311 | 28.971850 | 34.52 | 1.000 |
| PSC-RV32IM / SDRAM / PLE with 8 PEs | 7,634 | 1,479,717 | 1,487,351 | 24.789183 | 40.34 | 1.169 |

The 8-PE version skips zero inputs. The CPU transfers data to shared SDRAM for the PLE to process. The measurements include transfer preparation, cache synchronization, and result collection by the CPU. The PLE was busy for 58.91% of the run and used 2.76% of its arithmetic slots while busy. This test did not measure hardware performance or assess whether the 8-PE design fits on the device. [MNIST test conditions, wait times, and reproduction instructions](user_rtl/MNIST/README.md#tang-nano-20k--sdram)

## 7. Potential applications

The following applications are candidates once testing confirms that the circuit can complete each update within the required period.

- **Low-speed digital circuits** that count pulses or toggle signals at fixed intervals.
- **Device control** prototypes that sample sensors periodically and change behavior according to equipment state.
- **Large logic circuits with low update rates**, such as large neural networks. One example is inference on inputs that arrive at regular intervals. The practical model size depends on whether reading the weights and performing the computation can both finish before the next input arrives.
- **Circuit design education and verification** through experiments that trace how outputs change with each input and test whether the circuit can sustain the required update rate.

## 8. Development status

In the Rust version of PSC-OS, `fabric_run` supports both CPU-only ELF binaries and ELF binaries that access the PLE through kernel system calls. The kernel manages PLE MMIO and execution state. Frequency measurements and deadline monitoring use an input sequence fixed at build time. We verified the path that synchronizes GPIO output to an external clock in a chip simulation using a counter. [Timing measurement manual](docs/manual/manual.md) · [GPIO verification results](docs/evaluation.md#gpio-counter)

The Tang Nano 20K hardware configuration uses CPU_V1, an SDRAM-backed PLE with 1 PE, and an 8 KiB private PLE cache. The `cpu_cache_wb` bit in CSR `0x7f0` triggers writeback of the PLE cache followed by the data cache. Operation and update performance of the current PLE configuration have yet to be measured on hardware. [Private PLE cache RTL](hardware/rtl/accelerator/ple/src/ple_cache.sv) · [Cache maintenance in the Rust version of PSC-OS](software/os_rust/src/drivers/cache.rs)

## Technical details

### One circuit tick in the Phase 4B architecture

The diagram shows the 8-PE version of Phase 4B with internal memory. [Architecture diagram in the overview](#1-project-overview) · [Original image (3072 × 2048)](docs/PSC-FPGA.png) · [CPU_V1 RTL](hardware/rtl/soc/cpu_v1/) · [PLE RTL](hardware/rtl/accelerator/ple/src/)

1. **Upper left — CPU_V1 supplies the inputs.** The CPU writes inputs to the PLE through 32-bit memory-mapped I/O (MMIO) and starts execution.
2. **Center left — The PLE issues VLIW instructions to the PEs.** The three stages are instruction fetch (F), operand preparation (P), and execution and writeback (E). In the 8-PE configuration shown, the instruction slots correspond to PEs 0 through 7.
3. **Lower left — The PLE commits all state updates together.** The PLE reads the current state from State RAM A and writes the next state to State RAM B. It swaps the roles of A and B once all calculations finish, so every calculation within a tick sees the same pre-update state.

### VLIW instruction format and scheduling

The compiler assigns each operation to an instruction row and slot at compile time, accounting for data dependencies and state RAM bank assignments. Each slot is 64 bits wide. Excluding format tags, instruction widths for 1, 2, 4, and 8 PEs are 64, 128, 256, and 512 bits, respectively. The internal-memory version forwards results to subsequent operations and splits requests that contend for the same bank. [VLIW scheduler](SV2Rust/ple/compiler/schedule.py) · [Instruction issue timing with internal memory](docs/evaluation.md#vliw-format) · [SDRAM RTL](hardware/rtl/accelerator/ple/src/ple_sdram.sv)

Each PE supports addition, subtraction, logical operations, shifts, and `MUL16`, which multiplies the low 16 bits of each input to produce a 32-bit result. In the large-network benchmark, the compiler expanded the ±1 weights into additions and subtractions. The 8-PE instruction stream contained zero `MUL16` instructions. [PE arithmetic RTL](hardware/rtl/accelerator/ple/src/ple_pe.sv#L99) · [Large network RTL](user_rtl/neural_network/neural_network_large.sv)

<a name="測定結果"></a>

### Measurement results

#### Ising performance with general-purpose tiled execution

These measurements use CPU_V1 and SDRAM. General-purpose tile DMA is disabled in the DDR3 version for the Tang 138K. [Tang 138K tile measurements](docs/tang138k-sv-performance.md#ising-のタイル実行)

The benchmark uses 4×4 tiles and updates all tiles in phase A before starting phase B. Timing includes computing the total energy and counting spins. The table gives CPU cycles for the first sweep with mixed couplings.

| Matrix size | CPU only (tiled) | CPU-managed PLE, 8 PEs | Autonomous DMA, 8 PEs |
|---|---:|---:|---:|
| 4×4 | 23,493 | 26,152 | 122,237 |
| 8×8 | 82,601 | 94,011 | 139,193 |
| 16×16 | 317,579 | 367,022 | 261,426 |
| 32×32 | 1,266,373 | 1,466,335 | 741,603 |
| 64×64 | 5,096,285 | 5,879,438 | 2,701,874 |
| 128×128 | 20,396,729 | 23,515,826 | 10,449,897 |
| 256×256 | 81,853,572 | 94,432,966 | 41,697,078 |

At 256×256, autonomous DMA ran **1.96×** as fast as the CPU alone and **2.26×** as fast as the CPU-managed PLE. The CPU alone was fastest at 4×4 and 8×8. All 21 configurations matched the Python reference model. We also checked the original SystemVerilog for sizes through 64×64. [Rerun data (CSV)](docs/ple-regression-20261221/tiles-v1.csv) · [Verification with 1, 2, 4, and 8 PEs, including partial tiles](docs/ple-regression-20261221/dma-verify.csv) · [Earlier comparisons by PE count](docs/ising-tile-performance.md)

#### Phase 4B performance with internal memory

We retested the Phase 4B 32-axis configuration with the current source tree. The CPU alone (RV32IM) took **18,987.60 cycles/tick**. The PLE with 8 PEs and internal memory took **1,606 cycles/tick**, an **11.82×** speedup. Of those 1,606 cycles, the PLE used 590 internally and CPU overhead accounted for 1,016. For each configuration with 4, 8, 16, or 32 axes, the outputs and logic state matched the original SystemVerilog for all 4,096 ticks. [Rerun results by axis count](docs/evaluation.md#ple-vliw) · [Reproduction instructions](docs/evaluation.md#vliw-reproduction)

```mermaid
---
config:
  xyChart:
    width: 600
    height: 430
---
xychart-beta
    title "Phase 4B with internal memory — 32-axis motor control"
    x-axis ["CPU only", "8 PEs"]
    y-axis "Mean CPU cycles per tick" 0 --> 20000
    bar [18987.60, 1606]
```

Assuming a 1 GHz clock for the execution platform, 1,606 cycles/tick corresponds to an update rate of about 622.7 kHz. [CPU_V1 standalone performance, synthesized resource usage, and memory footprint](SV2Rust/results/benchmark.md)

#### Tang Nano 20K place-and-route results

- **Current SD boot build (1 PE, 8 KiB private cache).** The design used 17,664 of 20,736 logic units and 43 of 46 BSRAM blocks. Fmax was 60.151 MHz. The earlier SDRAM configuration with 8 PEs and 64 KiB exceeded the capacity of this device, so Section 6 uses RTL simulation results for that comparison. [Earlier 8-PE synthesis results](docs/snn-streaming-gowin.csv)
- **SD boot build after adding support for selectable execution width (1 PE, 8 KiB private PLE cache).** Static timing analysis of the Gowin working copy reported a CPU Fmax of **60.082 MHz** against a **60.000 MHz** constraint, with zero setup or hold violations. An earlier cache-size comparison reported **60.739 MHz**. [Evaluation with selectable execution width](docs/sv2rust-auto-performance.md#機能検証) · [Cache-size comparison](docs/ple-cache-performance.md#配置配線と実機測定の範囲)
- We retain the results for the 2-PE SDRAM version and the earlier 1-PE internal-memory version as records of previous configurations. [Earlier place-and-route results](docs/evaluation.md#tang-nano-20k)

#### Frequency and deadline verification

- **Rust execution under PSC-OS.** The runtime uses the CPU_V1 `cycle` and `cycleh` counters to measure the interval from input acquisition through output retrieval. The `--bench` option measures 10,000 ticks. The `--auto` option sets the target frequency (Safe Fmax) to 80% of the reciprocal of the longest observed processing time. Use `--freq` to specify a target and `--monitor` to run continuously and count deadline misses. This path uses an input sequence fixed at build time. Deadline checks include any delay in starting a tick, so check the missed-deadline count even if the processing-time check reports PASS. [Measurement boundaries and how to read the report](docs/manual/manual.md#6-レポートの読み方)
- **Chip-level RTL simulation.** With the CPU at 100 MHz, we tested whether the CPU alone could finish writing each result to GPIO within one period of the simulated external clock `PLE_CLK`. For the specified input sequences, the 8-bit counter produced matching outputs for 32 ticks at about 498.5 kHz and the 4-lane image processor did so for 8 ticks at about 21.7 kHz. Both met their deadlines. [Counter and image processor test results](docs/evaluation.md#gpio-counter) · [Reproduction instructions](docs/evaluation.md#gpio-reproduction)

#### fabric_run hardware log under PSC-OS

This log shows `fabric_run ALU.ELF` running under the Rust version of PSC-OS on the Tang Nano 20K's CPU_V1 at 60 MHz. The CPU executes the compiled arithmetic logic unit and displays the output `p_y` for each tick. The reported `Average Fmax` is derived from the mean processing time over the 32 measured ticks. Determining the maximum rate the hardware can sustain at a fixed period requires a separate test with a specified target frequency.

<details>
<summary>Output and timing report for 32 ticks</summary>

```text
PSC_OS> fabric_run ALU.ELF
fabric_run: loading ALU.ELF
tick 0: Outputs { p_y: 2916670178 }
tick 1: Outputs { p_y: 0 }
tick 2: Outputs { p_y: 0 }
tick 3: Outputs { p_y: 0 }
tick 4: Outputs { p_y: 0 }
tick 5: Outputs { p_y: 1517745161 }
tick 6: Outputs { p_y: 1 }
tick 7: Outputs { p_y: 0 }
tick 8: Outputs { p_y: 0 }
tick 9: Outputs { p_y: 0 }
tick 10: Outputs { p_y: 1614538279 }
tick 11: Outputs { p_y: 0 }
tick 12: Outputs { p_y: 0 }
tick 13: Outputs { p_y: 0 }
tick 14: Outputs { p_y: 0 }
tick 15: Outputs { p_y: 1584497618 }
tick 16: Outputs { p_y: 0 }
tick 17: Outputs { p_y: 0 }
tick 18: Outputs { p_y: 4294967295 }
tick 19: Outputs { p_y: 0 }
tick 20: Outputs { p_y: 0 }
tick 21: Outputs { p_y: 0 }
tick 22: Outputs { p_y: 0 }
tick 23: Outputs { p_y: 0 }
tick 24: Outputs { p_y: 0 }
tick 25: Outputs { p_y: 1 }
tick 26: Outputs { p_y: 0 }
tick 27: Outputs { p_y: 0 }
tick 28: Outputs { p_y: 1395803511 }
tick 29: Outputs { p_y: 771130155 }
tick 30: Outputs { p_y: 1 }
tick 31: Outputs { p_y: 0 }
==================================================
PSC-FPGA Virtual Logic Timing Report
==================================================
System Clock       : 60.00 MHz
Execution Mode     : Rust (E2E)
Measured Ticks     : 32
Counter read pair  : 20 clk (included)
--- Execution Cycles ---
Min Cycles         : 530 clk/tick
Avg Cycles         : 703.28 clk/tick
Max Cycles         : 998 clk/tick
--- Virtual Clock Frequency ---
Peak Fmax          : 113.21 kHz
Average Fmax       : 85.31 kHz
Worst Fmax         : 60.12 kHz
Safe Fmax          : 48.10 kHz
Safety Margin      : 20 %
Observed virtual timing only. No WCET or physical FPGA Fmax guarantee.
==================================================
fabric_run: exit 0
```

</details>

### Getting started

#### Tang Mega 138K chip simulation

From the repository root, benchmark the general SystemVerilog designs and reuse the same executable for the Ising and SNN benchmarks. [Instructions for continuous inference, additional circuits, and CSV verification](docs/tang138k-sv-performance.md#再実行)

```sh
mkdir -p tmp
work=$(mktemp -d "$PWD/tmp/tang138k.XXXXXXXX")
python3 -B SV2Rust/ple/benchmark/tang138k.py --work "$work/sv" --csv "$work/sv.csv" --jobs 8
exe=$(sed -n 's/^BENCH_EXE=//p' "$work/sv/build.log")
python3 -B SV2Rust/ple/benchmark/tang138k_ising.py --work "$work/ising" --exe "$exe"
python3 -B user_rtl/spiking_neural_network/evaluate_tang138k.py --work "$work/snn" --exe "$exe" --jobs 8
```

<a name="systemverilog回路をcpu_v1で実行する"></a>

#### Verify a SystemVerilog counter on CPU_V1

[SV2Rust](SV2Rust/README.md) translates single-clock SystemVerilog circuits into `no_std` Rust for CPU_V1 and instructions for the PLE.

Install the [required tools](SV2Rust/README.md), then run these commands from the repository root.

```sh
cd hardware/sim
make -f Makefile.psc_fpga simulate_FPGA SV_FILE=counter
make -f Makefile.psc_fpga simulate_FPGA SV_FILE=neural_network_large SV_BACKEND=auto TICKS=64
```

The chip-level RTL simulation compares every output of the original circuit with the program running on CPU_V1 at each tick. The default is 32 ticks. Add `TICKS=64` to compare 64 ticks.

By default, `simulate_FPGA` runs a chip simulation with 8 PEs and a 64 KiB PLE cache. Set `SV_BACKEND=auto` to select CPU-only execution or the active PE count automatically. Set `ENABLE_PLE=0` to force CPU-only execution. The FPGA build for the Tang Nano 20K uses 1 PE and an 8 KiB PLE cache. To generate Rust source for the 1-PE MMIO interface, specify the PE count and instruction depth from the repository root. [Compiler options](SV2Rust/README.md#hardwaresim-から-cpu_v1-と-ple-で実行する) · [Tang Nano 20K RTL](hardware/rtl/tang20k/top/PSC_ONE_Chip.v)

```sh
mkdir -p tmp
python3 -B SV2Rust/sv2rust.py user_rtl/counter/counter.sv --top counter \
    --mode PLE --ple-lanes 1 --ple-code-depth 1024 -o tmp/counter-1pe.rs
```

To run other simulations from `hardware/sim`, specify the makefile, for example `make -f makefiles/Makefile.cpu`. To run the existing cleanup target, use `make -f makefiles/Makefile clean`.

<details>
<summary>Boot the Rust version of PSC-OS from an SD card and run the application</summary>

From the same `hardware/sim` directory, build and verify an SD card image containing the OS and application.

```sh
make -f Makefile.psc_fpga sd_FPGA SV_FILE=counter APP_NAME=hogehoge CPU_CLOCK_HZ=60000000
```

Copy `KERNEL.MEM`, `USER.MEM`, and `HOGEHOGE.ELF` from `tmp/psc_fpga/sd/HOGEHOGE/` under the repository root to the root of the FAT32 partition on an MBR-partitioned SD card. After booting, run this command in the PSC-OS shell.

```text
PSC_OS> fabric_run hogehoge
```

Use `elf_FPGA` to generate only the ELF binary. Both `sd_FPGA` and `elf_FPGA` default to `SV_BACKEND=auto` and target the 1-PE Tang Nano 20K configuration. Set `SV_BACKEND=ple` to request PLE execution or `SV_PLE_TARGET=sim` to target the 8-PE simulation. For the large network, AUTO selects CPU-only execution on the board. PLE binaries and ELF files larger than 32 KiB require matching `KERNEL.MEM` and `USER.MEM` files from the Rust version of PSC-OS. [PSC-OS build instructions](SV2Rust/README.md#psc-osrustのsdカードから実行する)

Set `CPU_CLOCK_HZ` to match the CPU clock of the configuration programmed into the FPGA. The Tang Nano 20K RTL defaults to 60 MHz.

To try the ALU from the hardware log, run the following command in the same directory. Copy the generated `ALU.ELF` to the root of the SD card and run `fabric_run ALU.ELF` under PSC-OS.

```sh
make -f Makefile.psc_fpga elf_FPGA SV_FILE=alu APP_NAME=ALU CPU_CLOCK_HZ=60000000 TICKS=32 ENABLE_PLE=0
```

</details>

### Source code and verification resources

| Topic | Resources |
| --- | --- |
| CPU, memory, and peripherals | [CPU_V1](hardware/rtl/soc/cpu_v1/README.md) · [SDRAM-backed PLE](docs/evaluation.md#ple-sdram) |
| Building the OS and running applications | [PSC-OS in Rust](software/os_rust/README.md) · [PSC-OS in C](software/os/README.md) |
| Supported designs and verification methods | [Example circuits](user_rtl/) · [SV2Rust guide](SV2Rust/README.md) |
| Tang Mega 138K performance by circuit | [General SystemVerilog, fully connected networks, SNN, and Ising](docs/tang138k-sv-performance.md) · [SNN performance before and after optimization](docs/tang138k-snn-bottleneck.md) |
| Performance of CPU_V1, the SDRAM version, and other configurations | [Automatic CPU and PE selection](docs/sv2rust-auto-performance.md) · [Fully connected neural networks](docs/neural-network-performance.md) · [Earlier SDRAM SNN implementation](docs/snn-streaming-performance.md) · [Ising annealing](docs/ising-anneal-performance.md) · [Tiled Ising execution](docs/ising-tile-performance.md) · [Autonomous tile DMA and a four-circuit comparison](docs/tile-dma-performance.md) · [Banked cache](docs/ple-banked-cache-performance.md) · [Evaluation summary](docs/evaluation.md) · [Host-side comparisons](SV2Rust/practical/README.md) |
| Reproducing the SystemVerilog tests in this README | [8-PE PLE results, measurements, and commands](docs/ple-regression-20261221/README.md) |
