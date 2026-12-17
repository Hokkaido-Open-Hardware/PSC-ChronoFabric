"""Verified word-level patterns on elaborated IR. Unmatched circuits use scalar lowering."""
from sv2rust import Model

# Rust invocations use registers only. pure permits LLVM to eliminate duplicate operations.
ENCODINGS = {
    'rol16': (0x0b, 0, 0), 'add16': (0x0b, 1, 0), 'chain16': (0x0b, 2, 0),
    'lut4': (0x0b, 3, 0), 'bext': (0x33, 5, 0x24),
}


def intrinsic(name):
    op, f3, f7 = ENCODINGS[name]
    unary = name == 'rol16'
    arg = '' if unary else ', b: u32'
    rs2 = 'x0' if unary else '{b}'
    operand = '' if unary else ', b = in(reg) b'
    return f'''#[inline(always)]
fn {name}(a: u32{arg}) -> u32 {{
    let result;
    unsafe {{ core::arch::asm!(".insn r {op}, {f3}, {f7}, {{d}}, {{a}}, {rs2}",
        d = lateout(reg) result, a = in(reg) a{operand}, options(pure, nomem, nostack)); }}
    result
}}
'''


def recurrence(m):
    """Match an entire feed-forward chain with a common reset and observable XOR.
    Keys are exact bit vectors. No signal names, parameter values or source paths are assumed.
    """
    if m.memories or m.async_resets or len(m.inputs)!=2 or len(m.outputs)!=1 or not m.regs:
        return
    ports = {len(bits): (name,tuple(bits)) for name,bits in m.inputs.items()}
    if set(ports)!={1,16}:
        return
    rst, select = ports[1]
    stimulus, head = ports[16]
    cells = {tuple(c['connections']['Y']): c for c in m.cells.values()}
    def pins(bits, op):
        c=cells.get(tuple(bits))
        return c['connections'] if c and c['type']==op else None
    links = {}
    for q,d in m.regs.values():
        mux=pins(d,'$mux')
        if len(q)!=16 or not mux or tuple(mux['S'])!=select or any(x not in ('0','1') for x in mux['B']):
            return
        add=pins(mux['A'],'$add')
        if not add:
            return
        rot=q[-1:]+q[:-1]
        if add['A']==rot:
            feed=add['B']
        elif add['B']==rot:
            feed=add['A']
        else:
            return
        if tuple(feed) in links:
            return
        links[tuple(feed)] = (tuple(q),int(''.join(reversed(mux['B'])),2))
    initial=[]
    leaves=set()
    while head in links:
        head,val=links.pop(head)
        leaves.add(head)
        initial.append(val)
    if links:
        return
    output,bits=next(iter(m.outputs.items()))
    pending=[tuple(bits)]
    # Only a tree with each Q consumed exactly once meets this reduction rule.
    seen=set()
    while pending:
        bits=pending.pop()
        if bits in seen:
            return
        seen.add(bits)
        if bits in leaves:
            leaves.remove(bits)
        else:
            xor=pins(bits,'$xor')
            if not xor or any(len(x)!=16 for x in xor.values()):
                return
            pending.extend((tuple(xor['A']),tuple(xor['B'])))
    if not leaves:
        return rst,stimulus,output,initial


def packed(header, match, stage):
    rst,stim,out,init = match
    words = [a | (b<<16) for a,b in zip(init[::2],init[1::2]+[0])]
    n=len(words)
    reset=0
    for a in init:
        reset ^= a
    mutable = 'mut ' if n > 1 else ''
    lines=[header, f'pub struct Circuit {{ inputs: Inputs, q: [u32; {n}], result: u32 }}',
           'impl Default for Circuit { fn default() -> Self { Self { inputs: Inputs::default(),',
           f'    q: [0; {n}], result: 0 }} }} }}','impl Circuit {',
           '    pub fn reset(&mut self) { *self = Self::default(); }',
           f'    pub fn set_inputs(&mut self, v: Inputs) {{ self.inputs = Inputs {{ p_{rst}: v.p_{rst} & 1, p_{stim}: v.p_{stim} & 65535 }}; }}',
           f'    pub fn eval_comb(&self) -> Outputs {{ Outputs {{ p_{out}: self.result }} }}',
           '    pub fn get_outputs(&self) -> Outputs { self.eval_comb() }',
           '    pub fn finish(&mut self) {}',
           '    pub fn tick(&mut self) {', f'        if self.inputs.p_{rst} != 0 {{',
           '            self.q = ['+', '.join(map(str,words))+'];',
           f'            self.result = {reset}; return;', '        }',
           f'        let {mutable}prev = self.inputs.p_{stim} << 16;', '        let mut reduction = 0u32;']
    used=set()
    for i in range(n):
        lines.append(f'        let old = self.q[{i}];')
        if stage=='D':
            lines.append('        let next = chain16(old, prev);')
            used.add('chain16')
        else:
            lines.append('        let feed = (old << 16) | (prev >> 16);')
            if stage!='PACK':
                lines.append('        let rotated = rol16(old);')
                used.add('rol16')
            else:
                lines.append('        let rotated = ((old << 1) & 0xfffefffe) | ((old >> 15) & 0x10001);')
            if stage in ('B','C'):
                lines.append('        let next = add16(rotated, feed);')
                used.add('add16')
            else:
                lines.append('        let next = ((rotated.wrapping_add(feed)) & 65535) | ((rotated & 0xffff0000).wrapping_add(feed & 0xffff0000));')
        if i==n-1 and len(init)%2:
            lines.append('        let next = next & 65535;')
        lines += [f'        self.q[{i}] = next;', '        reduction ^= next;']
        if i+1<n:
            lines.append('        prev = old;')
    lines += ['        self.result = (reduction ^ (reduction >> 16)) & 65535;', '    }','}']
    return '\n'.join(lines)+'\n'+''.join(intrinsic(k) for k in sorted(used))


class AcceleratedModel(Model):
    def __init__(self, module, stage):
        super().__init__(module)
        self.stage=stage
        self.used=set()
        self.state_bytes=sum(4 if len(q)<=32 else 8 for q,_ in self.regs.values())
        self.state_bytes+=sum(size*int(storage[1:])//8 for size,storage,_ in self.memories.values())

        self.pairs = self.find_packed_adds() if stage in ('B','C','D') else {}

    def find_packed_adds(self):
        # Pair ready-made halves of 32-bit words. LLVM can merge the two
        # uses of a pure ADD16X2 without changing their IR dependencies.
        groups = {}
        for cell in self.cells.values():
            pins = cell['connections']
            if cell['type'] != '$add' or any(len(bits) != 16 for bits in pins.values()):
                continue
            lanes = []
            for key in ('A','B'):
                bits = pins[key]
                if any(not isinstance(b,int) for b in bits):
                    break
                name, offset, width = self.driver(bits[0])
                if width != 32 or offset not in (0,16):
                    break
                if any(self.driver(b) != (name,offset+i,32) for i,b in enumerate(bits)):
                    break
                lanes.append((name,offset))
            if len(lanes)==2 and lanes[0][1]==lanes[1][1]:
                names=tuple(sorted(n for n,_ in lanes))
                groups.setdefault(names,{}).setdefault(lanes[0][1],[]).append(tuple(pins['Y']))
        result = {}
        for names, halves in groups.items():
            if len(halves)==2:
                for offset, outputs in halves.items():
                    for y in outputs:
                        result[y] = (*names,offset)
        return result

    def signal(self,bits,ty=None):
        if self.stage!='PACK' and len(bits)==16 and all(isinstance(b,int) for b in bits):
            name,index,width=self.driver(bits[0])
            if width==16 and index==15 and all(self.driver(b)==(name,i,16) for i,b in enumerate(bits[1:])):
                self.used.add('rol16')
                return f'((rol16({name}) & 65535) as {ty or "u32"})'
        return super().signal(bits,ty)

    def expression(self,cell):
        p=cell['connections']
        pair=self.pairs.get(tuple(p['Y']))
        if pair:
            a,b,shift=pair
            self.used.add('add16')
            return f'((add16({a}, {b}) >> {shift}) & 65535)'
        if self.stage in ('C','D') and cell['type']=='$shiftx' and len(p['Y'])==1:
            # A bounded unsigned index guarantees an in-range SV bit-select.
            a,b=len(p['A']),len(p['B'])
            if (a,b) in ((16,4),(32,5)) and not int(cell['parameters']['B_SIGNED'],2):
                name='lut4' if a==16 else 'bext'
                self.used.add(name)
                return f'{name}({self.signal(p["A"])}, {self.signal(p["B"])})'
        return super().expression(cell)

    def rust(self):
        base=super().rust()
        match=recurrence(self)
        if match and self.stage!='A':
            self.state_bytes=4*((len(match[3])+1)//2)
            return packed('\n'.join(self.port_declarations())+'\n',match,self.stage)
        return base+''.join(intrinsic(n) for n in sorted(self.used))
