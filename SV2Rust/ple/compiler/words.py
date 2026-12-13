"""Split word-crossing Yosys cells without changing port or flip-flop bit identities."""
from itertools import count


def lower_words(module):
    cells = {}
    numbers = (b for c in module['cells'].values() for bits in c['connections'].values()
               for b in bits if isinstance(b,int))
    public_bits = (b for obj in module['ports'].values() for b in obj['bits'] if isinstance(b,int))
    fresh = count(max(max(numbers,default=0),max(public_bits,default=0))+1)

    def emit(op, a, b=None, width=32, target=None):
        y = target if target is not None else [next(fresh) for _ in range(width)]
        ports = {'A':a, 'Y':y}
        if b is not None:
            ports['B']=b
        cells[f'ple_word_{len(cells)}']={'type':'$'+op,'connections':ports,
                                         'attributes':{},'parameters':{}}
        return y

    def extend(bits, width, signed):
        return (bits+[bits[-1] if signed else '0']*width)[:width]

    for name,cell in module['cells'].items():
        op=cell['type']
        pins=cell['connections']
        params=cell['parameters']
        y=pins.get('Y',pins.get('Q',[]))
        w=len(y)
        if op in ('$dff','$adff','$mux','$pmux') and w>32:
            for i in range(0,w,32):
                part=dict(pins)
                length=min(32,w-i)
                for key in ('Q','D','Y','A'):
                    if key in pins:
                        part[key]=pins[key][i:i+length]
                if 'B' in pins:
                    part['B']=[bit for j in range(0,len(pins['B']),w)
                               for bit in pins['B'][j+i:j+i+length]]
                settings=dict(params)
                if 'ARST_VALUE' in params:
                    val=int(params['ARST_VALUE'],2)>>i
                    settings['ARST_VALUE']=format(val%2**length,'b')
                cells[f'{name}:{i}']=dict(cell,connections=part,parameters=settings)
            continue
        if op!='$mul' and (op not in ('$add','$sub','$ge','$lt','$gt','$le','$eq','$ne')
                            or max(map(len,pins.values()))<=32):
            cells[name]=cell
            continue
        compare=op in ('$ge','$lt','$gt','$le','$eq','$ne')
        width=max(len(pins['A']),len(pins['B'])) if compare else w
        width=(width+15)//16*16
        signed=all(int(params.get(k+'_SIGNED','0'),2) for k in ('A','B'))
        a,b=[extend(pins[k],width,signed) for k in ('A','B')]
        if compare:
            # Bias the sign bit, then compare unsigned chunks from low to high.
            if signed:
                a[-1:]=emit('not',a[-1:],width=1)
                b[-1:]=emit('not',b[-1:],width=1)
            eq,lt=['1'],['0']
            for i in range(0,width,16):
                x,z=a[i:i+16],b[i:i+16]
                same=emit('eq',x,z,1)
                lt=emit('or',emit('lt',x,z,1),emit('and',same,lt,1),1)
                eq=emit('and',same,eq,1)
            if op in ('$gt','$le'):
                lt=emit('or',lt,eq,1)
            value=eq if op in ('$eq','$ne') else lt
            if op in ('$ne','$ge','$gt') and len(y)>1:
                value=emit('not',value,width=1)
                emit('pos',value,target=y)
            else:
                emit('not' if op in ('$ne','$ge','$gt') else 'pos',value,target=y)
            continue
        carry=['1'] if op=='$sub' else ['0']
        limbs=[]
        if op=='$mul':
            # Each 16-bit column sums the low/high halves of unsigned products.
            columns=[[] for _ in range(width//16)]
            for i in range(len(columns)):
                for j in range(len(columns)-i):
                    x,z=a[16*i:16*i+16],b[16*j:16*j+16]
                    if all(v=='0' for v in x) or all(v=='0' for v in z):
                        continue
                    product=emit('mul',x,z)
                    columns[i+j].append(product[:16])
                    if i+j+1<len(columns):
                        columns[i+j+1].append(product[16:])
        else:
            columns=[]
            for i in range(0,width,16):
                chunk=b[i:i+16]
                columns.append([a[i:i+16],emit('not',chunk,width=16) if op=='$sub' else chunk])
        for column in columns:
            total=carry
            for term in column:
                total=emit('add',total,term)
            total=extend(total,32,False)
            limbs.extend(total[:16])
            carry=total[16:]
        for i in range(0,w,32):
            emit('pos',limbs[i:min(i+32,w)],target=y[i:i+32])
    return dict(module,cells=cells)
