"""Lower word-level Yosys DAGs to PLE v1, then allocate physical temporaries."""
from collections import Counter
from pathlib import Path
import sys
from sv2rust import Model
from .words import lower_words
from v1_accel import AcceleratedModel, recurrence

OPS = ('mov and or xor not andn orn xnor add sub shl shr sshr rol ror eq ne lt ltu '
       'mux select lut4 extract insert add8 sub8 add16 sub16 rol8 rol16 pack unpack '
       'chain parity imm ld st out end vector pair mul16 ldnext').split()
OP = {name:i for i,name in enumerate(OPS)}
RUNTIME = Path(__file__).resolve().parents[1]/'runtime/mmio.rs'

class CapacityError(ValueError):
    pass

def encode(op, width=32, dest=0, args=(), imm=0):
    bits = OP[op]<<58 | (width-1)<<53 | dest<<47 | (imm & 0xffffffff)
    for index,shift in zip(args,(41,35,29)):
        bits |= index<<shift
    return bits

class Graph:
    def __init__(self, model):
        self.m=model
        self.packed=model.packed_adds
        self.ops=[]
        self.cache={}
        self.values={f'self.inputs.p_{n}':-(i+1) for i,n in enumerate(model.inputs)}
        self.states={f'self.{n}':i for i,n in enumerate(model.regs)}

    def emit(self,op,args=(),width=32,imm=0,dest=0):
        if not 1<=width<=32:
            raise CapacityError('word width exceeds 32')
        key=(op,tuple(args),width,imm,dest)
        effect=op in ('st','out','end')
        if not effect and key in self.cache:
            return self.cache[key]
        index=len(self.ops)
        self.ops.append(key)
        self.cache[key]=index
        return index

    def const(self,n):
        return self.emit('imm',imm=n)

    def signal(self,bits):
        if len(bits)>32:
            raise CapacityError('operand exceeds 32 bits')
        parts=[]
        i=0
        while i<len(bits):
            start=i
            if isinstance(bits[i],str):
                val=0
                while i<len(bits) and isinstance(bits[i],str):
                    if bits[i] not in ('0','1'):
                        raise CapacityError('undefined bit')
                    val |= int(bits[i])<<i
                    i+=1
                if val:
                    parts.append(self.const(val))
                continue
            name,offset,width=self.m.driver(bits[i])
            i+=1
            while i<len(bits) and self.m.drivers.get(bits[i])==(name,offset+i-start,width):
                i+=1
            if name not in self.values:
                self.values[name]=self.emit('ld',imm=self.states[name])
            v=self.values[name]
            if offset:
                v=self.emit('shr',(v,self.const(offset)),i-start)
            elif i-start<width:
                v=self.emit('mov',(v,),i-start)
            if start:
                v=self.emit('shl',(v,self.const(start)))
            parts.append(v)
        if not parts:
            return self.const(0)
        v=parts[0]
        for part in parts[1:]:
            v=self.emit('or',(v,part))
        return v

    def cell(self,cell):
        op=cell['type'][1:]
        p=cell['connections']
        w=len(p['Y'])
        pair=self.packed.get(tuple(p['Y']))
        if pair:
            left,right,offset=pair
            regs=[]
            for name in (left,right):
                if name not in self.values:
                    self.values[name]=self.emit('ld',imm=self.states[name])
                regs.append(self.values[name])
            summed=self.emit('add16',regs)
            return self.emit('shr',(summed,self.const(offset)),16) if offset else self.emit('mov',(summed,),16)
        if op in ('mux','pmux'):
            default=p['A']
            if 'full_case' in cell['attributes']:
                default=['0' if x=='x' else x for x in default]
            v=self.signal(default)
            for i,bit in enumerate(p['S']):
                v=self.emit('mux',(v,self.signal(p['B'][i*w:(i+1)*w]),self.signal([bit])),w)
            return v
        def signed(k):
            return int(cell['parameters'].get(k+'_SIGNED','0'),2)
        def operand(k):
            v=self.signal(p[k])
            if signed(k) and len(p[k])<32:
                shift=self.const(32-len(p[k]))
                return self.emit('sshr',(self.emit('shl',(v,shift)),shift))
            return v
        a=operand('A')
        b=operand('B') if 'B' in p else None
        if op=='mul' and len(p['A'])<=16 and len(p['B'])<=16:
            return self.emit('mul16',(a,b),w)
        if op in ('and','or','xor','xnor','eq','ne','sub','add','shl','sshl','shr','sshr','shift','shiftx'):
            if op in ('shr','shift','shiftx','sshr') and signed('A') and op!='sshr':
                a=self.emit('mov',(a,),len(p['A']) if op=='shiftx' else max(w,len(p['A'])))
            opcode={'shiftx':'shr','shift':'shr','sshl':'shl','sshr':'sshr' if signed('A') else 'shr'}.get(op,op)
            right=self.emit(opcode,(a,b),w)
            if op in ('shift','shiftx') and signed('B'):
                zero=self.const(0)
                left=self.emit('shl',(a,self.emit('sub',(zero,b))),w)
                return self.emit('mux',(right,left,self.emit('lt',(b,zero))),w)
            return right
        if op in ('lt','le','gt','ge'):
            if op in ('gt','le'):
                a,b=b,a
            v=self.emit('lt' if signed('A') else 'ltu',(a,b))
            return self.emit('eq',(v,self.const(0)),w) if op in ('le','ge') else v
        if op in ('not','pos','neg'):
            if op=='neg':
                return self.emit('sub',(self.const(0),a),w)
            return self.emit('not' if op=='not' else 'mov',(a,),w)
        if op in ('logic_not','reduce_or','reduce_bool','reduce_and','reduce_xor','reduce_xnor'):
            raw=self.signal(p['A'])
            if op.startswith('reduce_x'):
                v=self.emit('parity',(raw,))
                return self.emit('eq',(v,self.const(0))) if op.endswith('xnor') else v
            if op=='reduce_and':
                return self.emit('eq',(raw,self.const((1<<len(p['A']))-1)))
            return self.emit('eq' if op=='logic_not' else 'ne',(raw,self.const(0)))
        if op in ('logic_and','logic_or'):
            zero=self.const(0)
            return self.emit(op[6:],(self.emit('ne',(a,zero)),self.emit('ne',(b,zero))),w)
        raise CapacityError('unsupported PE operation '+op)

    def lower(self,mode):
        m=self.m
        targets=(m.outputs.values() if mode=='eval' else
                 [d for q,d in m.regs.values()] if mode=='tick' else [])
        needed=set()
        def mark(bits):
            needed.update(m.driver(b)[0] for b in bits if isinstance(b,int))
        for bits in targets:
            mark(bits)
        for n in reversed(m.order):
            if n in needed:
                for k,v in m.cells[n]['connections'].items():
                    if k!='Y':
                        mark(v)
        for layer in m.layers:
            for n in layer:
                if n in needed:
                    self.values[n]=self.cell(m.cells[n])
        if mode=='eval':
            for i,bits in enumerate(m.outputs.values()):
                self.emit('out',(self.signal(bits),),dest=i)
        else:
            resets={reg:(rst,pol,val) for (rst,pol),regs in m.async_resets.items() for reg,val in regs.items()}
            for i,(n,(q,d)) in enumerate(m.regs.items()):
                v=self.signal(d if mode=='tick' else q)
                if n in resets:
                    rst,pol,val=resets[n]
                    cond=self.signal(m.inputs[rst])
                    other=self.const(val)
                    arms=(v,other) if pol else (other,v)
                    v=self.emit('mux',(*arms,cond),len(q))
                self.emit('st',(v,),imm=i)
        self.emit('end',imm={'tick':1,'async':2,'eval':0}[mode])
        return self.allocate()

    def allocate(self):
        free=list(range(47,-1,-1))
        slots={}
        code=[]
        # Schedule from each observable sink. A completed D can be stored
        # immediately because all LDs read the old bank throughout the tick.
        order=[]
        marked=set()
        def visit(i):
            if i<0 or i in marked:
                return
            marked.add(i)
            for a in self.ops[i][1]:
                visit(a)
            order.append(i)
        for i,(op,*_) in enumerate(self.ops):
            if op in ('st','out','end'):
                visit(i)
        # Spill live values to unused rows of the next-state bank. Ordinary LD
        # continues to see the old Q, including during asynchronous reset code.
        uses=Counter(a for i in order for a in self.ops[i][1] if a>=0)
        spilled={}
        recycled=[]
        next_row=len(self.m.regs)
        future={}
        for pos,i in enumerate(order):
            for a in self.ops[i][1]:
                future.setdefault(a,[]).append(pos)
        def take_slot(protected):
            nonlocal next_row
            if not free:
                victim=max((a for a in slots if a not in protected),
                           key=lambda a:future[a][-1])
                if victim not in spilled:
                    if recycled:
                        row=recycled.pop()
                    else:
                        row=next_row
                        next_row+=1
                    spilled[victim]=row
                    code.append(encode('st',args=(slots[victim],),imm=row))
                free.append(slots.pop(victim))
            return free.pop()
        for positions in future.values():
            positions.reverse()
        for i in order:
            op,args,w,imm,dest=self.ops[i]
            for a in args:
                if a>=0 and a not in slots:
                    slots[a]=take_slot(args)
                    code.append(encode('ldnext',dest=slots[a],imm=spilled[a]))
            regs=[48+(-a-1) if a<0 else slots[a] for a in args]
            for a in args:
                future[a].pop()
                if a>=0:
                    uses[a]-=1
                    if not uses[a]:
                        free.append(slots.pop(a))
                        if a in spilled:
                            recycled.append(spilled.pop(a))
            if op not in ('st','out','end'):
                dest=slots[i]=take_slot(())
            code.append(encode(op,w,dest,regs,imm))
            if i in slots and not uses[i]:
                free.append(slots.pop(i))
        self.m.ram_words=max(self.m.ram_words,next_row)
        return pair_issue(code)

def pair_issue(code):
    """Two independent register instructions in one fetch (RAW/WAW excluded)."""
    packed=[]
    def fields(x):
        return (x>>58,(x>>53)&31,(x>>47)&63,(x>>41)&63,(x>>35)&63)
    def half(op,w,d,a,b):
        return op<<23 | w<<18 | d<<12 | a<<6 | b
    i=0
    while i<len(code):
        u=fields(code[i])
        if i+1<len(code):
            v=fields(code[i+1])
            if max(u[0],v[0])<=18 and u[2] not in v[2:]:
                packed.append(OP['pair']<<58 | half(*u)<<29 | half(*v))
                i+=2
                continue
        packed.append(code[i])
        i+=1
    return packed

class PleModel(Model):
    def __init__(self,module,code_depth=512,state_depth=512):
        self.original_module=module
        super().__init__(lower_words(module))
        self.ram_words=len(self.regs)
        self.fallback=''
        self.code=[]
        self.seeds=[]
        self.async_pc=None
        try:
            if any(len(bits)>32 for bits in (*self.inputs.values(),*self.outputs.values())):
                raise CapacityError('port exceeds 32 bits')
            match=recurrence(self)
            if match:
                rst,stim,out,initial=match
                self.input_order=[stim,rst]
                self.seeds=[a|(b<<16) for a,b in zip(initial[::2],initial[1::2]+[0])]
                self.words=len(self.seeds)
                imm=self.words|(1<<16)|((len(initial)%2)<<24)
                self.code=[encode('vector',args=(OP['chain'],),imm=imm),encode('end',imm=1)]
                self.eval_pc=None
            else:
                self.packed_adds=AcceleratedModel.find_packed_adds(self)
                self.words=len(self.regs)
                self.input_order=list(self.inputs)
                if max(len(self.inputs),len(self.outputs))>16:
                    raise CapacityError('more than 16 ports')
                self.code=Graph(self).lower('tick')
                self.eval_pc=len(self.code)
                self.code+=Graph(self).lower('eval')
                if self.async_resets:
                    self.async_pc=len(self.code)
                    self.code+=Graph(self).lower('async')
            if len(self.code)>code_depth or (self.words if self.seeds else self.ram_words)>state_depth:
                raise CapacityError('program/state capacity exceeded')
        except CapacityError as exc:
            self.fallback=str(exc)
            self.code=[]
            print('PLE -> RV32IM: '+self.fallback,file=sys.stderr)

    def capacity_guard(self):
        extra=any(word>>58 in (OP['ldnext'],OP['mul16']) for word in self.code)
        words=max(self.words,self.ram_words) if not self.seeds else self.words
        if extra or len(self.code)>512 or words>512:
            return f'assert!(read(84)>={len(self.code)} && read(88)>={words} && read(92)&1==1);'
        return ''

    def rust(self):
        if self.fallback:
            return Model(self.original_module).rust()+'\nimpl Circuit { pub unsafe fn attach() -> Self { Self::default() } }\n'
        lines=[*self.port_declarations(),RUNTIME.read_text(),
               f'const CODE:[u64;{len(self.code)}]={self.code};',
               f'const SEEDS:[u32;{len(self.seeds)}]={self.seeds};',
               'pub struct Circuit { _private: core::marker::PhantomData<*mut ()> }','impl Circuit {',
               '/// Caller must exclusively own the PLE MMIO device until this handle is dropped.',
               'pub unsafe fn attach() -> Self { let mut s=Self{_private:core::marker::PhantomData}; s.reset(); s }',
               f'pub fn reset(&mut self) {{ {self.capacity_guard()} install(&CODE,{self.words},&SEEDS); self.set_inputs(Inputs::default()); }}',
               'pub fn set_inputs(&mut self, v:Inputs) {write(24,0);']
        for n in self.input_order:
            lines.append(f'write(28,v.p_{n} & {2**len(self.inputs[n])-1});')
        if self.async_pc is not None:
            condition=' || '.join(f'v.p_{rst} & 1 == {pol}' for rst,pol in self.async_resets)
            lines.append(f'if {condition} {{write(20,{self.async_pc});}}')
        lines+=['}','pub fn tick(&mut self) { write(20,0); }','pub fn eval_comb(&self)->Outputs {']
        if self.eval_pc is not None:
            lines.append(f'write(20,{self.eval_pc});')
        for i,n in enumerate(self.outputs):
            if len(self.outputs)>1:
                lines.append(f'write(32,{i});')
            lines.append(f'let p_{n}=read(36);')
        fields=', '.join('p_'+n for n in self.outputs)
        lines+=[f'Outputs {{ {fields} }} }}','pub fn get_outputs(&self)->Outputs {self.eval_comb()}',
                'pub fn finish(&mut self) {while read(16)&1!=0 {core::hint::spin_loop();}}','}']
        return '\n'.join(lines)+'\n'
