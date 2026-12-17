"""Differential simulation, compiler rejection cases and GPIO sampling tests."""
import random
import subprocess
import tempfile
from pathlib import Path
from gpio import adapter
from sv2rust import compile_model
import json

HERE = Path(__file__).resolve().parent
RTL = HERE.parent/'user_rtl'


def execute(args, work, **kwargs):
    return subprocess.run(args, cwd=work, text=True, check=True, **kwargs)


def compare(work, source, top, params, *, example=None):
    model = compile_model(source, top, params)
    rust = model.rust()
    if example:
        assert rust == (HERE/'generated'/f'{example}.rs').read_text(), f'stale {example}.rs'
    (work/'circuit.rs').write_text(rust)
    execute(['rustc', '--crate-type=rlib', 'circuit.rs'], work)
    rng = random.Random(473)
    ports = list(model.inputs.items())
    vectors = []
    for i in range(360):
        values = []
        for name, bits in ports:
            width = len(bits)
            val = rng.getrandbits(width)
            if name == 'rst':
                val = int(i in (0, 340))
            elif name == 'en':
                val = int(i < 300 or val)
            elif name == 'op':
                val = i % 16
            elif name == 'b' and i % 3:
                val = [0, 1, 7, 31, 32, 63, 64, 255][(i//3) % 8]
            values.append(val)
        vectors.append(values)
    (work/'vectors').write_text('\n'.join(' '.join(f'{v:x}' for v in row) for row in vectors))
    clock = model.clock
    names = ', '.join(n for n, _ in ports)
    outputs = ', '.join(model.outputs)
    fmt = ' '.join('%h' for _ in ports)
    display = '$display("V '+ ' '.join('%h' for _ in model.outputs)+'", '+outputs+');'
    decl = [f'reg [{len(b)-1}:0] {n};' for n, b in ports]
    decl += [f'wire [{len(b)-1}:0] {n};' for n, b in model.outputs.items()]
    parameters = '#('+', '.join(f'.{k}({v})' for k,v in params.items())+')' if params else ''
    tb = ['module tb;', *decl, f'reg {clock} = 0;' if clock else '',
          f'{top} {parameters} dut(.*);', 'integer fd, i;', 'initial begin',
          'fd = $fopen("vectors", "r");', f'for(i=0;i<{len(vectors)};i=i+1) begin',
          f'if ($fscanf(fd,"{fmt}",{names}) != {len(ports)}) $fatal;',
          '#1;', 'if (i != 0) '+display, f'{clock}=1; #1;' if clock else '', display,
          f'{clock}=0; #1;' if clock else '', 'end', 'end', 'endmodule']
    (work/'tb.sv').write_text('\n'.join(tb))
    execute(['iverilog', '-g2012', '-s', 'tb', '-o', 'sim', source, 'tb.sv'], work)
    trace = execute(['vvp', 'sim'], work, capture_output=True).stdout
    reference = [[int(v, 16) for v in line.split()[1:]] for line in trace.splitlines() if line.startswith('V ')]
    fields = ', '.join(f'p_{n}: u64::from_str_radix(it.next().unwrap(),16).unwrap() as _' for n,_ in ports)
    output = ', '.join('out.p_'+n for n in model.outputs)
    show = 'println!("'+' '.join('{}' for _ in model.outputs)+'", '+output+');'
    (work/'main.rs').write_text('use circuit::*; fn main() { let mut c = Circuit::default(); c.reset();'
        'for (i,line) in include_str!("vectors").lines().enumerate() {let mut it=line.split_whitespace();'
        'c.set_inputs(Inputs{'+fields+'}); if i>0 {let out=c.eval_comb();'+show+'} '
        'c.tick(); let out=c.get_outputs();'+show+'}}')
    execute(['rustc', '--edition=2021', 'main.rs', '--extern', 'circuit=libcircuit.rlib'], work)
    trace = execute(['./main'], work, capture_output=True).stdout
    observed = [list(map(int, line.split())) for line in trace.splitlines()]
    assert len(reference) == len(observed) == 2*len(vectors)-1
    for i, (a,b) in enumerate(zip(reference, observed)):
        assert a == b, (top, params, i, a, b)
    print(f'PASS {top} {params}: {len(reference)} snapshots')


def main(work):
    for name in ('counter', 'edge_detector', 'shift_register', 'logic_gate', 'alu', 'fsm', 'benchmark'):
        cases = [{'WIDTH': w} for w in (8,16,32)] if name == 'counter' else [{}]
        if name == 'benchmark':
            cases.append({'LANES': 9})
        for params in cases:
            example = name
            if name == 'counter' and params['WIDTH'] != 8:
                example += str(params['WIDTH'])
            compare(work, RTL/name/(name+'.sv'), name, params,
                    example=None if 'LANES' in params else example)
    (work/'signed.sv').write_text("""module mixed(input signed [6:0] a, input signed [4:0] b,
        output signed [39:0] product, sum, quotient, remainder, shifted,
        output [6:0] inverted, logical_right, output [1:0] cmp, output [6:0] selected);
        assign product=a*b; assign sum=a+b;
        assign quotient=b==0 ? 0 : a/b; assign remainder=b==0 ? 0 : a%b;
        assign logical_right=a >> b; assign shifted=a >>> b; assign inverted=~a;
        assign cmp={a < b, a < $unsigned(b)};
        assign selected={a[1:0],b}; endmodule""")
    compare(work, work/'signed.sv', 'mixed', {})
    (work/'case.sv').write_text("""module cases(input [1:0] op, input [7:0] a, b,
        output reg [7:0] y); always_comb case (op)
        0: y=a; 1: y=b; 2: y=a|b; 3: y=a&b; endcase endmodule""")
    compare(work, work/'case.sv', 'cases', {})
    (work/'functions.sv').write_text("""module functions(input [7:0] a,b, output [8:0] y);
        function [8:0] widen;
            input [7:0] x;
            widen = {1'b0, x};
        endfunction
        function automatic [8:0] add_pair(input [7:0] x, input [7:0] z);
            return widen(x) + widen(z);
        endfunction
        assign y = add_pair(a,b) ^ add_pair(b,8'd1);
        endmodule""")
    compare(work, work/'functions.sv', 'functions', {})
    for name in ('sequence_fsm', 'muldiv_pipe'):
        compare(work, RTL/name/(name+'.sv'), name, {})
    # An asynchronous reset changes observable Q before the next rising edge.
    (work/'async.sv').write_text('module async_pair(input clk, rst, input [7:0] d, '
        'output reg [7:0] a,b); always @(posedge clk or posedge rst) '
        "if (rst) begin a<=8'h5a; b<=0; end else begin a<=d; b<=a; end endmodule")
    compare(work, work/'async.sv', 'async_pair', {})
    (work/'indexed.sv').write_text('''module indexed(input clk, rst, we, input [1:0] addr,
        input [3:0] data, output wire [3:0] current, output reg [3:0] latched);
        reg [7:0] words [0:3];
        reg [3:0] valid;
        assign current = valid[addr] ? words[addr][3:0] : 4'd0;
        always @(posedge clk) begin
            if (rst) begin
                valid <= 0;
                latched <= 0;
            end else begin
                latched <= current;
                if (we) begin
                    words[addr][3:0] <= data;
                    valid <= valid | (4'b0001 << addr);
                end
            end
        end
    endmodule''')
    compare(work, work/'indexed.sv', 'indexed', {})
    bad = ['// synthesis translate_off\ninitial q=0;\n// synthesis translate_on\n',
           'function f(input x); #1 f=x; endfunction assign q=d;',
           'function f(input x); if(x) return x; return 0; endfunction assign q=f(d);',
           'function f(output x); x=1; f=0; endfunction assign q=d;',
           'assign q = 1.7;', 'always @(negedge c) q <= d;', 'always @(posedge c or posedge d) q <= 0;',
           'always_comb if (c) q = d;', 'initial q = 1;', 'assign #1 q = d;',
           'assign q = unknown;', "assign q = 1'bx;", 'always @(posedge c) $display("hi");',
           'reg t; always @(posedge c) t <= d; always @(posedge d) q <= t;']
    for logic in bad:
        (work/'bad.sv').write_text(f'module bad(input c,d, output reg q); {logic} endmodule')
        try:
            compile_model(work/'bad.sv', 'bad', {}).rust()
        except ValueError:
            continue
        raise AssertionError('unexpectedly accepted '+logic)
    model = compile_model(RTL/'counter/counter.sv', 'counter', {})
    (work/'circuit.rs').write_text(model.rust())
    execute(['rustc', '--crate-type=rlib', 'circuit.rs'], work)
    cfg = json.loads((HERE/'counter_gpio.json').read_text())
    (work/'gpio.rs').write_text(adapter(model, cfg))
    (work/'main.rs').write_text('mod gpio; fn main(){let mut g=gpio::Gpio::default();'
        'for (pins,out) in [(2,0),(3,0),(4,0),(5,256),(5,256),(4,256),(5,512)]'
        '{assert_eq!(g.sample(pins),out);}}')
    execute(['rustc', '--edition=2021', 'main.rs', '--extern', 'circuit=libcircuit.rlib'], work)
    execute(['./main'], work)
    print(f'PASS {len(bad)} rejection cases and GPIO edge sampling')


if __name__ == '__main__':
    with tempfile.TemporaryDirectory() as tmp:
        main(Path(tmp))
