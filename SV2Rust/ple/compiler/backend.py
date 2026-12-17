"""Lower word-level Yosys DAGs to PLE v1, then allocate physical temporaries."""
from collections import Counter
from pathlib import Path
import sys
from sv2rust import Model
from .schedule import schedule, Pressure, NOP
from .words import lower_words
from v1_accel import AcceleratedModel, recurrence

OPS = ('mov and or xor not andn orn xnor add sub shl shr sshr rol ror eq ne lt ltu '
       'mux select lut4 extract insert add8 sub8 add16 sub16 rol8 rol16 pack unpack '
       'chain parity imm ld st out end vector pair mul16 ldnext inport').split()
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
        if not model.lanes:
            for i,n in enumerate(model.inputs):
                if i>=16:
                    self.values[f'self.inputs.p_{n}']=self.emit('inport',imm=i)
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
            # Repeated high bits are sign extension. Keep the result
            # masked to this slice before concatenating further pieces.
            if self.m.lanes and i+1<len(bits) and bits[i-1]==bits[i]==bits[i+1]:
                shift=self.const(32-(i-start))
                v=self.emit('shl',(v,shift))
                while i<len(bits) and bits[i]==bits[i-1]:
                    i+=1
                v=self.emit('sshr',(v,shift),i-start)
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
            def truth(value,key):
                if self.m.lanes and len(p[key])==1 and not signed(key):
                    return value
                return self.emit('ne',(value,zero))
            return self.emit(op[6:],(truth(a,'A'),truth(b,'B')),w)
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
        for i,(op,*_) in enumerate(self.ops):
            if op not in ('st','out','end'):
                continue
            stack=[(i,False)]
            while stack:
                node,leaving=stack.pop()
                if leaving:
                    order.append(node)
                elif node>=0 and node not in marked:
                    marked.add(node)
                    # Leave after visiting each operand in its original order.
                    stack.append((node,True))
                    stack.extend((arg,False) for arg in reversed(self.ops[node][1]))
        if self.m.lanes:
            assert self.ops[order[-1]][0]=='end'
            active = self.m.active_lanes
            for window in (256,64,32):
                try:
                    words,height,peak,spills,high=schedule(
                        self.ops,order[:-1],active,OP,window,len(self.m.regs))
                    self.m.spills+=spills
                    self.m.ram_words=max(self.m.ram_words,high)
                    self.m.critical_path+=height
                    self.m.peak_regs=max(self.m.peak_regs,peak)
                    words += [encode('end',imm=self.ops[order[-1]][3])] + [NOP]*(active-1)
                    padding = [NOP]*(self.m.lanes-active)
                    return [word for row in range(0, len(words), active)
                            for word in words[row:row+active] + padding]
                except Pressure:
                    continue
            raise Pressure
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
                    self.m.spills+=1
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
    def __init__(self,module,code_depth=512,state_depth=512,lanes=0,*,active_lanes=None,eval_only=False):
        if lanes not in (0,1,2,4,8):
            raise ValueError("invalid issue width")
        if active_lanes is not None and (active_lanes not in (1,2,4,8) or active_lanes > lanes):
            raise ValueError("active PE count must be 1, 2, 4, or 8 and fit the target PLE")
        self.lanes=lanes
        self.hardware_lanes=lanes
        self.active_lanes=lanes if active_lanes is None else active_lanes
        self.critical_path=self.peak_regs=self.spills=0
        self.scalar_reason=""
        self.original_module=module
        has_memory=any(c['type']=='$mem_v2' for c in module['cells'].values())
        super().__init__(module if has_memory else lower_words(module))
        self.ram_words=len(self.regs)
        self.fallback=''
        self.code=[]
        self.seeds=[]
        self.async_pc=None
        if has_memory:
            self.fallback='indexed RTL memories require RV32IM'
            print('PLE -> RV32IM: '+self.fallback,file=sys.stderr)
            return
        try:
            if any(len(bits)>32 for bits in (*self.inputs.values(),*self.outputs.values())):
                raise CapacityError('port exceeds 32 bits')
            match=recurrence(self)
            if match:
                self.lanes=0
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
                if max(len(self.inputs),len(self.outputs))>64:
                    raise CapacityError('more than 64 ports')
                if not eval_only:
                    self.code=Graph(self).lower('tick')
                self.eval_pc=len(self.code)//(self.lanes or 1)
                self.code+=Graph(self).lower('eval')
                if self.async_resets:
                    self.async_pc=len(self.code)//(self.lanes or 1)
                    self.code+=Graph(self).lower('async')
            if len(self.code)>code_depth*(self.lanes or 1) or (self.words if self.seeds else self.ram_words)>state_depth:
                raise CapacityError('program/state capacity exceeded')
        except Pressure:
            self.__init__(module,code_depth,state_depth,eval_only=eval_only)
            self.scalar_reason='register pressure'
        except CapacityError as exc:
            if self.lanes:
                self.__init__(module,code_depth,state_depth,eval_only=eval_only)
                self.scalar_reason=str(exc)
                return
            self.fallback=str(exc)
            self.code=[]
            print('PLE -> RV32IM: '+self.fallback,file=sys.stderr)

    def capacity_guard(self):
        if self.lanes:
            state_guard = f' && read(88)>={self.ram_words}' if self.ram_words else ''
            return (f'assert!(read(132)==1 && read(8)=={self.lanes} && '
                    f'read(84)>={len(self.code)//self.lanes}{state_guard});')
        extra=any(word>>58 in (OP['ldnext'],OP['mul16']) for word in self.code)
        words=max(self.words,self.ram_words) if not self.seeds else self.words
        if extra or len(self.code)>512 or words>512:
            return f'assert!(read(84)>={len(self.code)} && read(88)>={words} && read(92)&1==1);'
        return ''

    def output_state_rows(self):
        state_rows = {tuple(q): i for i, (q, _) in enumerate(self.regs.values())}
        rows = [state_rows.get(tuple(bits)) for bits in self.outputs.values()]
        return rows if self.lanes and rows and all(row is not None for row in rows) else []

    def pscos_rust(self):
        rows = self.output_state_rows()
        eval_pc = 'PLE_NO_ENTRY' if rows or self.eval_pc is None else str(self.eval_pc)
        async_pc = 'PLE_NO_ENTRY' if self.async_pc is None else str(self.async_pc)
        reset = ' || '.join(f'v.p_{rst} & 1 == {pol}' for rst, pol in self.async_resets) or 'false'
        values = ', '.join(f'v.p_{n} & {2**len(self.inputs[n])-1}' for n in self.input_order)
        outputs = ', '.join(f'p_{n}: output[{i}] & {2**len(bits)-1}'
                            for i, (n, bits) in enumerate(self.outputs.items()))
        lines = [*self.port_declarations(), '#[allow(dead_code)] mod syscall;', 'use syscall::*;',
                 RUNTIME.with_name('pscos.rs').read_text(),
                 f'static CODE: [u64; {len(self.code)}] = {self.code};',
                 f'static SEEDS: [u32; {len(self.seeds)}] = {self.seeds};',
                 f'static ROWS: [u16; {len(rows)}] = {rows};',
                 'pub struct Circuit { _private: core::marker::PhantomData<*mut ()> }',
                 'impl Circuit {',
                 'pub fn open() -> Result<Self, i32> {',
                 '    let program = PleProgram {',
                 f'        hardware_lanes: {self.hardware_lanes}, active_lanes: {self.active_lanes},',
                 f'        wide: {int(bool(self.lanes))}, code: CODE.as_ptr() as u32,',
                 '        code_slots: CODE.len() as u32,',
                 '        seeds: SEEDS.as_ptr() as u32, seed_words: SEEDS.len() as u32,',
                 f'        input_words: {len(self.input_order)}, output_words: {len(self.outputs)},',
                 '        output_state_rows: if ROWS.is_empty() { 0 } else { ROWS.as_ptr() as u32 },',
                 f'        eval_pc: {eval_pc}, async_pc: {async_pc},',
                 '    };',
                 '    ple_call(PLE_INSTALL, &program as *const PleProgram as u32, 0)?;',
                 '    Ok(Self { _private: core::marker::PhantomData })',
                 '}',
                 'pub fn step(&mut self, v: Inputs) -> Result<Outputs, i32> {',
                 f'    let input: [u32; {len(self.input_order)}] = [{values}];',
                 f'    let mut output = [0u32; {len(self.outputs)}];',
                 f'    let command = if {reset} {{ PLE_STEP_WITH_RESET }} else {{ PLE_STEP }};',
                 '    ple_call(command, input.as_ptr() as u32, output.as_mut_ptr() as u32)?;',
                 f'    Ok(Outputs {{ {outputs} }})',
                 '}',
                 '}']
        return '\n'.join(lines) + '\n'

    def rust(self):
        if self.fallback:
            return Model(self.original_module).rust()+'\nimpl Circuit { pub unsafe fn attach() -> Self { Self::default() } }\n'
        guard = self.capacity_guard()
        configure = ''
        if self.active_lanes < self.hardware_lanes:
            guard += f'assert!(read(140)==1 && read(8)=={self.hardware_lanes});'
            configure = f'write(136,{self.active_lanes}); assert!(read(136)=={self.active_lanes});'
        lines=[*self.port_declarations(),RUNTIME.read_text(),
               f'const CODE:[u64;{len(self.code)}]={self.code};',
               f'const SEEDS:[u32;{len(self.seeds)}]={self.seeds};',
               'pub struct Circuit { _private: core::marker::PhantomData<*mut ()> }','impl Circuit {',
               '/// Caller must exclusively own the PLE MMIO device until this handle is dropped.',
               'pub unsafe fn attach() -> Self { let mut s=Self{_private:core::marker::PhantomData}; s.reset(); s }',
               f'pub fn reset(&mut self) {{ {guard} install(&CODE,{self.words},&SEEDS,{str(bool(self.lanes)).lower()}); {configure} self.set_inputs(Inputs::default()); }}',
               'pub fn set_inputs(&mut self, v:Inputs) {write(24,0);']
        for n in self.input_order:
            lines.append(f'write(28,v.p_{n} & {2**len(self.inputs[n])-1});')
        if self.async_pc is not None:
            condition=' || '.join(f'v.p_{rst} & 1 == {pol}' for rst,pol in self.async_resets)
            lines.append(f'if {condition} {{write(20,{self.async_pc});}}')
        lines+=['}','pub fn tick(&mut self) { write(20,0); }']
        output_rows = self.output_state_rows()
        if self.eval_pc is not None and not output_rows:
            lines += ['/// Start evaluation with the current inputs.',
                      '/// Read the outputs before starting another evaluation or changing inputs.',
                      '#[inline(always)]',
                      f'pub fn start_eval(&mut self) {{ write(20,{self.eval_pc}); }}',
                      '/// Wait for the evaluation to complete and collect its outputs.',
                      '#[inline(always)]', 'pub fn read_eval_outputs(&self)->Outputs {']
        else:
            lines.append('pub fn eval_comb(&self)->Outputs {')
        if output_rows:
            # State MMIO waits for the tick to commit and reads the current bank.
            for (name, bits), row in zip(self.outputs.items(), output_rows):
                lines.append(f'write(48,{row}); let p_{name}=read(52) & {2**len(bits)-1};')
        else:
            for i,n in enumerate(self.outputs):
                if len(self.outputs)>1:
                    lines.append(f'write(32,{i});')
                lines.append(f'let p_{n}=read(36);')
        fields=', '.join('p_'+n for n in self.outputs)
        # The result reads normally wait for execution. Check the sticky
        # status once afterward, including any fault from a state MMIO read.
        lines+=['check_completion();',f'Outputs {{ {fields} }} }}']
        if self.eval_pc is not None and not output_rows:
            lines.append(f'pub fn eval_comb(&self)->Outputs {{ write(20,{self.eval_pc}); self.read_eval_outputs() }}')
        lines+=['pub fn get_outputs(&self)->Outputs {self.eval_comb()}',
                'pub fn finish(&mut self) { check_completion(); }','}']
        return '\n'.join(lines)+'\n'
