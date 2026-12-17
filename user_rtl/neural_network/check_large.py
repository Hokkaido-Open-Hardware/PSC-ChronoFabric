"""Check the integer inference, pipeline and every state against a Python model."""
import argparse
from pathlib import Path
import random
import subprocess

LAYERS = (2, 16, 64, 16, 2)
SHIFTS = (0, 2, 3)
MASK = (1 << 32) - 1


def weight(layer, neuron, tap):
    bits = (0x9e3779b9 * (layer + 1) ^ 0x85ebca6b * (neuron + 1) ^
            0xc2b2ae35 * (tap + 1)) & MASK
    bits = ((bits ^ (bits >> 16)) * 0x7feb352d) & MASK
    bits = ((bits ^ (bits >> 15)) * 0x846ca68b) & MASK
    return -1 if bits & (1 << 31) else 1


def pack(fields):
    result = 0
    for value, width in fields:
        result = (result << width) | (value & ((1 << width) - 1))
    return result


def expected_rows(count):
    rng = random.Random(473)
    weights = [[[weight(layer, n, t) for t in range(inputs)] for n in range(outputs)]
               for layer, (inputs, outputs) in enumerate(zip(LAYERS, LAYERS[1:]))]
    states = [[0] * width for width in LAYERS[1:-1]]
    valid = [False] * 3
    for tick in range(count):
        a = (-128, -1, 0, 1, 127)[tick % 5] if tick < 25 else rng.randrange(-128, 128)
        b = (-128, -1, 0, 1, 127)[tick // 5] if tick < 25 else rng.randrange(-128, 128)
        reset = tick % 137 == 0
        enabled = tick < 25 or rng.randrange(4) != 0
        output_valid = valid[-1] and not reset
        layers = []
        for layer, (matrix, inputs) in enumerate(zip(weights, [[a, b], *states])):
            results = []
            for neuron, row in enumerate(matrix):
                total = sum(coefficient * value for coefficient, value in zip(row, inputs))
                total += (17 * neuron + 11 * layer) % 61 - 30
                if layer < 3:
                    total = min(255, max(0, total >> SHIFTS[layer]))
                results.append(total)
            layers.append(results)
        states = [[0] * width for width in LAYERS[1:-1]] if reset else layers[:3]
        valid = [False] * 3 if reset else [enabled, *valid[:2]]
        score0, score1 = layers[3] if output_valid else (0, 0)
        yield pack([(a, 8), (b, 8), (reset, 1), (enabled, 1), (output_valid, 1),
                    (score0, 16), (score1, 16), (score1 > score0, 1),
                    *((bit, 1) for bit in reversed(valid)),
                    *((cell, 8) for layer in states for cell in reversed(layer))])


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('work', type=Path)
    parser.add_argument('--ticks', type=int, default=1024)
    args = parser.parse_args()
    if args.ticks < 32:
        parser.error('at least 32 ticks required')
    work = args.work.resolve()
    work.mkdir(parents=True)
    (work / 'vectors.hex').write_text(''.join(f'{row:0206x}\n' for row in expected_rows(args.ticks)))
    testbench = f"""module testbench;
        bit clk;
        reg [822:0] vectors [0:{args.ticks-1}];
        reg [822:0] sample;
        wire signed [7:0] x0 = sample[822:815];
        wire signed [7:0] x1 = sample[814:807];
        wire rst = sample[806], in_valid = sample[805];
        int tick;
        for (genvar i = 0; i < 3; i++) begin : configuration
            localparam integer GROUP = 1 << i;
            wire out_valid, class1;
            wire signed [15:0] score0, score1;
            neural_network_large #(.SUM_GROUP(GROUP)) dut(.*);
            always @(posedge clk) begin
                #1;
                if ({{out_valid, score0, score1, class1, dut.valid,
                      dut.hidden1, dut.hidden2, dut.hidden3}} !== sample[804:0])
                    $fatal(1, "group=%0d tick=%0d", GROUP, tick);
            end
        end
        initial begin
            $readmemh("vectors.hex", vectors);
            for (tick = 0; tick < {args.ticks}; tick++) begin
                clk = 0;
                sample = vectors[tick];
                #2 clk = 1;
                #2;
            end
            $display("PASS %0d ticks, all outputs and logical state, groups 1/2/4", tick);
            $finish;
        end
endmodule
"""
    (work / 'testbench.sv').write_text(testbench)
    source = Path(__file__).with_name('neural_network_large.sv').resolve()
    subprocess.run(['iverilog', '-g2012', '-s', 'testbench', '-o', 'ref', source, 'testbench.sv'],
                   cwd=work, check=True)
    subprocess.run(['vvp', 'ref'], cwd=work, check=True)


if __name__ == '__main__':
    main()
