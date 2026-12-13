"""List scheduling over live Graph nodes, before assigning physical names."""
from collections import Counter

NOP = 63 << 58


class Pressure(Exception):
    pass


def schedule(ops, order, lanes, codes, window, state_words):
    # DFS postorder is topological and groups nearby consumers. Prefer
    # longest remaining paths within a bounded region to limit live ranges.
    dependencies = {i: {v for v in ops[i][1] if v >= 0} for i in order}
    successors = {i: [] for i in order}
    for i in order:
        for v in dependencies[i]:
            successors[v].append(i)
    height = {}
    for i in reversed(order):
        height[i] = 1 + max((height[n] for n in successors[i]), default=0)
    rank = {v: n for n, v in enumerate(order)}
    ready = {i for i in order if not dependencies[i]}
    remaining = Counter(v for i in order for v in ops[i][1] if v >= 0)
    slots = {}
    free = list(reversed(range(128)))
    program = []
    peak = spills = 0
    saved = {}
    reuse = []
    high = state_words

    def reserve(protected):
        nonlocal spills, high
        if not free:
            if window != 32:
                raise Pressure
            # Evict a non-source with a distant next consumer. Spills use
            # unpublished rows only, with one memory request per packet.
            victim = max((v for v in slots if v not in protected),
                         key=lambda v: min(rank[n] for n in successors[v] if n in pending))
            if victim not in saved:
                if not reuse:
                    reuse.append(high)
                    high += 1
                saved[victim] = reuse.pop()
                program.extend([codes['st']<<58 | slots[victim]<<38 | saved[victim]]+[NOP]*(lanes-1))
                spills += 1
            free.append(slots.pop(victim))
        return free.pop()

    pending = set(order)
    while ready:
        banks = set()
        group = []
        for i in sorted(ready, key=lambda i: (rank[i] // window, -height[i], rank[i])):
            op, _, _, addr, _ = ops[i]
            if op in ('ld', 'st'):
                bank = addr % lanes
                if bank in banks:
                    continue
                banks.add(bank)
            group.append(i)
            if len(group) == lanes:
                break
        # All reads precede writes, including last-use register recycling.
        protected = {v for i in group for v in ops[i][1] if v >= 0}
        for v in sorted(protected):
            if v not in slots:
                slots[v] = reserve(protected)
                program.extend([codes['ldnext']<<58 | slots[v]<<46 | saved[v]]+[NOP]*(lanes-1))
        peak = max(peak,len(slots))
        sources = [[127-v if v < 0 else slots[v] for v in ops[i][1]] for i in group]
        for i in group:
            for v in ops[i][1]:
                if v >= 0:
                    remaining[v] -= 1
                    if not remaining[v]:
                        free.append(slots.pop(v))
                        if v in saved:
                            reuse.append(saved.pop(v))
        packet = []
        pending.difference_update(group)
        protected.update(group)
        for i, args in zip(group, sources):
            op, _, width, imm, dest = ops[i]
            if op not in ('st', 'out'):
                dest = slots[i] = reserve(protected)
            word = codes[op]<<58 | (width-1)<<53 | dest<<46 | (imm & 0xffffffff)
            for arg, shift in zip(args, (38, 30, 22)):
                word |= arg<<shift
            packet.append(word)
            ready.remove(i)
            for n in successors[i]:
                dependencies[n].remove(i)
                if not dependencies[n]:
                    ready.add(n)
        program.extend(packet)
        program.extend([NOP]*(lanes-len(group)))
        peak = max(peak, len(slots))
    assert len(program) >= len(order) and not slots and not pending
    return program, max(height.values(), default=0), peak, spills, high
