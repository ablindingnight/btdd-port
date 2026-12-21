"""m6_lift.py: structured 6502-to-C lifter for M6 routines (with liveness, peephole fusion, and CFG structuring).

  python tools/m6/m6_lift.py BANK:ADDR [--test] [--write] [--print]
  python tools/m6/m6_lift.py --all-remaining [--jobs 8] [--write] [--only BANK:ADDR,...]

Generates readable, exact C matching the M6 API (tools/m6/m6_api.h):
  - Uses RAM names from m6_test.ram_names() (zero raw addresses for named RAM).
  - Runs backward liveness over A/X/Y/C/Z/N/V to eliminate dead flag computations (flag_noise == 0).
  - Fuses compare+branch, test+branch, CLC+ADC, SEC+SBC, and dead-register load+store idioms.
  - Structures forward skips, if/else diamonds, early returns/tail-calls, and do-while loops to minimize gotos.
  - Handles mid-instruction branch targets (e.g. BIT-skip) and balanced or dynamic PHA/PLA/PHP/PLP stacks.
  - Verifies every routine against the 6502 reference harness (m6_test.run_test) before writing to private/m6/.
"""
import argparse
import concurrent.futures as cf
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, os.path.join(REPO, 'tools'))
sys.path.insert(0, HERE)
from m6502 import BRANCHES, decode  # noqa: E402
import m6_lint  # noqa: E402
import m6_pick  # noqa: E402
import m6_prompt  # noqa: E402
import m6_test  # noqa: E402

ALL_REGS = frozenset('axycznv')
FLAGS = frozenset('cznv')
INV_BRANCH = {
    'beq': 'bne', 'bne': 'beq',
    'bcc': 'bcs', 'bcs': 'bcc',
    'bmi': 'bpl', 'bpl': 'bmi',
    'bvc': 'bvs', 'bvs': 'bvc',
}


# ---- RAM symbol map ----

_RAM_MAP = None


def _ram_map():
    global _RAM_MAP
    if _RAM_MAP is None:
        exact = {}
        spans = []
        for name, addr, size, kind, naming in m6_test.ram_names():
            if addr >= 0x800:
                continue
            exact.setdefault(addr, name)
            if size > 1:
                spans.append((addr, addr + size - 1, name))
        spans.sort(key=lambda s: (s[1] - s[0], s[0]))
        _RAM_MAP = (exact, spans)
    return _RAM_MAP


def sym_addr(addr):
    """Express a RAM address < $0800 using its #defined RAM name when available."""
    a = addr & 0x7FF
    exact, spans = _ram_map()
    if a in exact:
        return exact[a]
    for lo, hi, name in spans:
        if lo < a <= hi:
            return '%s + %d' % (name, a - lo)
    return '0x%02X' % a if a < 0x100 else '0x%04X' % a


def sym_base_addr(addr):
    """Base symbol for indexed RAM addressing (e.g. absx/absy/zpx/zpy)."""
    return sym_addr(addr)


# ---- Instruction decoding (including mid-instruction branch targets) ----

def decode_cfg_insns(mem, r):
    """Decode all reachable instructions in [r['start'], r['end']], including mid-instruction branch targets."""
    start, end = r['start'], r['end']
    ins_map = {}
    work = [start]
    while work:
        a = work.pop()
        while start <= a <= end and a not in ins_map:
            d = decode(mem, a)
            if d is None:
                break
            ins_map[a] = d
            m, mode, n, v = d
            if m in ('rts', 'rti', 'brk'):
                break
            if m == 'jmp':
                if mode == 'abs' and start <= v <= end and v not in ins_map:
                    work.append(v)
                break
            if m in BRANCHES and start <= v <= end and v not in ins_map:
                work.append(v)
            a += n
    return sorted(ins_map.items())


# ---- Liveness analysis ----

def insn_rw(d, is_farcall=False):
    """Return (reads, writes) over 'axycznv' for one decoded instruction."""
    m, mode, n, v = d
    if m == 'jsr':
        return set(ALL_REGS), set(ALL_REGS)
    if m in ('jmp', 'rts'):
        return set(), set()
    reads, writes = m6_prompt._uses(m, mode)
    # Fix subtle cases in _uses:
    if m in ('asl', 'lsr', 'rol', 'ror'):
        if mode == 'acc':
            reads.add('a')
            writes.add('a')
        if m in ('rol', 'ror'):
            reads.add('c')
    elif m in ('inx', 'dex'):
        reads.add('x')
        writes.add('x')
    elif m in ('iny', 'dey'):
        reads.add('y')
        writes.add('y')
    elif m == 'tax':
        reads.add('a')
        writes.add('x')
    elif m == 'tay':
        reads.add('a')
        writes.add('y')
    elif m == 'txa':
        reads.add('x')
        writes.add('a')
    elif m == 'tya':
        reads.add('y')
        writes.add('a')
    elif m == 'tsx':
        writes.add('x')
    elif m == 'pha':
        reads.add('a')
    elif m == 'pla':
        writes.update(('a', 'z', 'n'))
    elif m == 'php':
        reads.update(('c', 'z', 'n', 'v'))
    elif m == 'plp':
        writes.update(('c', 'z', 'n', 'v'))
    elif m in ('clc', 'sec'):
        writes.add('c')
    elif m == 'clv':
        writes.add('v')
    return reads, writes


_SUMMARY_CACHE = {}


def bank_summaries(bank):
    """Interprocedural (reads, writes) over 'axycznv' for every routine start in `bank`."""
    if bank in _SUMMARY_CACHE:
        return _SUMMARY_CACHE[bank]
    mem = m6_prompt.rom_bank(bank)
    routs = [r for r in m6_pick.routines() if r['bank'] == bank]
    by_start = {r['start']: r for r in routs}
    decoded = {}
    for r in routs:
        ok, _, _, _ = m6_pick.classify(mem, r)
        if ok:
            decoded[r['start']] = decode_cfg_insns(mem, r)
    # Initial conservative/optimistic estimates:
    # Start optimistic for fixed-point least-fixpoint? No: to be 100% sound with cycles, iterate reads & writes
    # from empty upward (monotone union) for known calls, and ALL_REGS for unknown/far/ind exits!
    reads = {s: set() for s in by_start}
    writes = {s: set() for s in by_start}
    for s in by_start:
        if s not in decoded:
            reads[s] = set(ALL_REGS)
            writes[s] = set(ALL_REGS)

    def insn_call_rw(m, mode, v, r):
        if m == 'jsr':
            if v == m6_pick.FARCALL or v not in by_start:
                return set(ALL_REGS), set(ALL_REGS)
            return reads[v], writes[v]
        return None

    for _ in range(12):
        changed = False
        for s, ins_list in decoded.items():
            r = by_start[s]
            start, end = r['start'], r['end']
            addrs = {a for a, _ in ins_list}
            # Compute writes (union of all instructions & callees)
            w_all = set()
            succ = {}
            ex_rd = {}
            rw = {}
            for a, d in ins_list:
                m, mode, n, v = d
                nxt = a + n
                su = []
                er = set()
                if m == 'jsr':
                    crd, cwr = insn_call_rw(m, mode, v, r)
                    rw[a] = (crd, set())
                    w_all |= cwr
                    if start <= nxt <= end and nxt in addrs:
                        su.append(nxt)
                    else:
                        er |= reads.get(nxt, ALL_REGS)
                        w_all |= writes.get(nxt, ALL_REGS)
                elif m == 'rts':
                    rw[a] = (set(), set())
                elif m == 'jmp':
                    rw[a] = (set(), set())
                    if mode == 'abs' and start <= v <= end and v in addrs:
                        su.append(v)
                    else:
                        er |= reads.get(v, ALL_REGS) if mode == 'abs' else ALL_REGS
                        w_all |= writes.get(v, ALL_REGS) if mode == 'abs' else ALL_REGS
                elif m in BRANCHES:
                    rd, wr = insn_rw(d)
                    rw[a] = (rd, wr)
                    w_all |= wr
                    if start <= v <= end and v in addrs:
                        su.append(v)
                    else:
                        er |= reads.get(v, ALL_REGS)
                        w_all |= writes.get(v, ALL_REGS)
                    if start <= nxt <= end and nxt in addrs:
                        su.append(nxt)
                    else:
                        er |= reads.get(nxt, ALL_REGS)
                        w_all |= writes.get(nxt, ALL_REGS)
                else:
                    rd, wr = insn_rw(d)
                    rw[a] = (rd, wr)
                    w_all |= wr
                    if start <= nxt <= end and nxt in addrs:
                        su.append(nxt)
                    else:
                        er |= reads.get(nxt, ALL_REGS)
                        w_all |= writes.get(nxt, ALL_REGS)
                succ[a] = su
                ex_rd[a] = er
            # Backward liveness for entry reads
            lin = {a: set() for a, _ in ins_list}
            lch = True
            while lch:
                lch = False
                for a, _ in reversed(ins_list):
                    lo = set(ex_rd[a])
                    for t in succ[a]:
                        lo |= lin[t]
                    rd, wr = rw[a]
                    li = rd | (lo - wr)
                    if li != lin[a]:
                        lin[a] = li
                        lch = True
            new_r = lin[start]
            if new_r != reads[s] or w_all != writes[s]:
                reads[s] = new_r
                writes[s] = w_all
                changed = True
        if not changed:
            break
    # Also record exact entry-live reads for alt entry points inside routines
    for (eb, ea) in m6_pick.entries():
        if eb != bank or ea in reads:
            continue
        for s, ins_list in decoded.items():
            r = by_start[s]
            if r['start'] < ea <= r['end'] and any(a == ea for a, _ in ins_list):
                reads[ea] = set(ALL_REGS)  # conservative if mid-routine; writes = containing routine's writes
                writes[ea] = set(writes[s])
                break
    _SUMMARY_CACHE[bank] = (reads, writes)
    return reads, writes


_UNWIND_CACHE = {}


def unwind_callee(bank, addr):
    """If (bank, addr) is a small caller-unwinding guard (pha==0 with adjacent pla; pla), return (r, ins_list)."""
    key = (bank, addr)
    if key in _UNWIND_CACHE:
        return _UNWIND_CACHE[key]
    res = None
    for r in m6_pick.routines():
        if r['bank'] == bank and r['start'] == addr and (r['end'] - r['start'] + 1) <= 96:
            mem = m6_prompt.rom_bank(bank)
            ins = decode_cfg_insns(mem, r)
            ms = [d[0] for _, d in ins]
            if ms.count('pha') == 0 and any(ms[k] == 'pla' and ms[k + 1] == 'pla' for k in range(len(ms) - 1)):
                res = (r, ins)
            break
    _UNWIND_CACHE[key] = res
    return res


def compute_liveness(ins_list, r, outs, call_reads=None, call_writes=None):
    """Compute (live_in, live_out) dicts keyed by instruction address."""
    start, end = r['start'], r['end']
    addrs = {a for a, _ in ins_list}
    succ = {}
    exit_live = {}
    out_set = set(outs)
    cr = call_reads or {}
    cw = call_writes or {}
    rw = {}
    for a, d in ins_list:
        m, mode, n, v = d
        nxt = a + n
        s = []
        ex = set()
        if m == 'jsr':
            rw[a] = (set(cr.get(v, ALL_REGS)), set())
            if start <= nxt <= end and nxt in addrs:
                s.append(nxt)
            else:
                ex = set(cr.get(nxt, ALL_REGS)) | out_set
        elif m == 'rts':
            rw[a] = (set(), set())
            ex = set(out_set)
        elif m == 'jmp':
            rw[a] = (set(), set())
            if mode == 'abs' and start <= v <= end and v in addrs:
                s.append(v)
            else:
                ex = (set(cr.get(v, ALL_REGS)) | out_set) if mode == 'abs' else set(ALL_REGS)
        elif m in BRANCHES:
            rw[a] = insn_rw(d)
            if start <= v <= end and v in addrs:
                s.append(v)
            else:
                ex |= set(cr.get(v, ALL_REGS)) | out_set
            if start <= nxt <= end and nxt in addrs:
                s.append(nxt)
            else:
                ex |= set(cr.get(nxt, ALL_REGS)) | out_set
        else:
            rw[a] = insn_rw(d)
            if start <= nxt <= end and nxt in addrs:
                s.append(nxt)
            else:
                ex = set(cr.get(nxt, ALL_REGS)) | out_set
        succ[a] = s
        exit_live[a] = ex

    live_in = {a: set() for a, _ in ins_list}
    live_out = {a: set(exit_live[a]) for a, _ in ins_list}
    changed = True
    while changed:
        changed = False
        for a, _ in reversed(ins_list):
            lo = set(exit_live[a])
            for s in succ[a]:
                lo |= live_in[s]
            rd, wr = rw[a]
            li = rd | (lo - wr)
            if lo != live_out[a] or li != live_in[a]:
                live_out[a] = lo
                live_in[a] = li
                changed = True
    return live_in, live_out


# ---- Addressing helpers ----

def is_always_ram(mode, v):
    if mode in ('zp', 'zpx', 'zpy'):
        return True
    if mode == 'abs' and v < 0x2000:
        return True
    if mode in ('absx', 'absy') and v + 0xFF < 0x2000:
        return True
    return False


def ram_lval(mode, v):
    if mode == 'zp':
        return 'RAM(%s)' % sym_addr(v)
    if mode == 'zpx':
        return 'RAM((uint8_t)(%s + x))' % sym_addr(v)
    if mode == 'zpy':
        return 'RAM((uint8_t)(%s + y))' % sym_addr(v)
    if mode == 'abs':
        return 'RAM(%s)' % sym_addr(v)
    if mode == 'absx':
        return 'RAM(%s + x)' % sym_base_addr(v)
    if mode == 'absy':
        return 'RAM(%s + y)' % sym_base_addr(v)
    raise ValueError(mode)


def addr_expr(mode, v):
    """Return (setup_stmts, expr_str, is_ram_lval) for reading/writing operand."""
    if mode == 'imm':
        return [], '0x%02X' % v, False
    if is_always_ram(mode, v):
        return [], ram_lval(mode, v), True
    if mode == 'abs':
        return [], '0x%04X' % v, False
    if mode == 'absx':
        return [], '(uint16_t)(0x%04X + x)' % v, False
    if mode == 'absy':
        return [], '(uint16_t)(0x%04X + y)' % v, False
    if mode == 'indx':
        s = ('ea = (uint16_t)(RAM((uint8_t)(%s + x)) | '
             '((uint16_t)RAM((uint8_t)(%s + x + 1)) << 8));' % (sym_addr(v), sym_addr(v)))
        return [s], 'ea', False
    if mode == 'indy':
        lo = sym_addr(v)
        hi = sym_addr((v + 1) & 0xFF)
        s = 'ea = (uint16_t)((RAM(%s) | ((uint16_t)RAM(%s) << 8)) + y);' % (lo, hi)
        return [s], 'ea', False
    raise ValueError(mode)


def read_op(mode, v):
    """Return (setup_stmts, value_expr, uses_ea)."""
    if mode == 'imm':
        return [], '0x%02X' % v, False
    setup, expr, is_ram = addr_expr(mode, v)
    if is_ram:
        return setup, expr, False
    # 6502 indexed reads perform a dummy read on page boundary cross
    dummy = []
    if mode == 'absx' and v >= 0x2000:
        dummy.append('if (((0x%02X + x) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0x%04X | ((0x%02X + x) & 0xFF)));' % (
            v & 0xFF, v & 0xFF00, v & 0xFF))
    elif mode == 'absy' and v >= 0x2000:
        dummy.append('if (((0x%02X + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0x%04X | ((0x%02X + y) & 0xFF)));' % (
            v & 0xFF, v & 0xFF00, v & 0xFF))
    elif mode == 'indy':
        hi = sym_addr((v + 1) & 0xFF)
        dummy.append('if ((ea >> 8) != RAM(%s)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(%s) << 8) | (ea & 0xFF)));' % (
            hi, hi))
    return setup + dummy, 'bus_read(m, %s)' % expr, bool(setup)


def write_op(mode, v, val_expr):
    """Return (stmts, uses_ea)."""
    setup, expr, is_ram = addr_expr(mode, v)
    if is_ram:
        return setup + ['%s = %s;' % (expr, val_expr)], False
    # 6502 indexed stores (STA abs,X / abs,Y / (zp),Y) always perform a dummy read before the write
    dummy = []
    if mode == 'absx':
        dummy.append('(void)bus_read(m, (uint16_t)(0x%04X | ((0x%02X + x) & 0xFF)));' % (v & 0xFF00, v & 0xFF))
    elif mode == 'absy':
        dummy.append('(void)bus_read(m, (uint16_t)(0x%04X | ((0x%02X + y) & 0xFF)));' % (v & 0xFF00, v & 0xFF))
    elif mode == 'indy':
        hi = sym_addr((v + 1) & 0xFF)
        dummy.append('(void)bus_read(m, (uint16_t)(((uint16_t)RAM(%s) << 8) | (ea & 0xFF)));' % hi)
    return setup + dummy + ['bus_write(m, %s, %s);' % (expr, val_expr)], bool(setup)


# ---- Statement IR for structuring ----
# Each IR node is one of:
#   ('label', name)
#   ('stmt', line_str)
#   ('goto', label_name)
#   ('if_goto', cond_str, label_name)
#   ('return', [sync_lines...])
#   ('tail', [sync_lines...], call_str)
#   ('if', cond_str, body_nodes, else_nodes_or_None)
#   ('dowhile', body_nodes, cond_str)


def invert_cond(cond):
    """Cleanly invert simple C comparison expressions for structured if-blocks."""
    c = cond.strip()
    if c.startswith('!(') and c.endswith(')'):
        inner = c[2:-1]
        # verify outer parens match
        depth = 0
        ok = True
        for i, ch in enumerate(inner):
            if ch == '(':
                depth += 1
            elif ch == ')':
                depth -= 1
                if depth < 0:
                    ok = False
                    break
        if ok and depth == 0:
            return inner
    # Top-level binary operator inversion
    for op, inv in ((' == ', ' != '), (' != ', ' == '), (' >= ', ' < '), (' < ', ' >= '),
                    (' <= ', ' > '), (' > ', ' <= ')):
        # find op at paren depth 0
        depth = 0
        for i in range(len(c) - len(op) + 1):
            ch = c[i]
            if ch == '(':
                depth += 1
            elif ch == ')':
                depth -= 1
            elif depth == 0 and c[i:i + len(op)] == op:
                # make sure no && or || at depth 0
                if '&&' not in c and '||' not in c:
                    return c[:i] + inv + c[i + len(op):]
    if c.startswith('!') and ' ' not in c:
        return c[1:]
    if ' ' not in c and not c.startswith('('):
        return '!' + c
    return '!(%s)' % c


def branch_cond(br):
    return {
        'beq': 'z', 'bne': '!z',
        'bcs': 'c', 'bcc': '!c',
        'bmi': 'n', 'bpl': '!n',
        'bvs': 'v', 'bvc': '!v',
    }[br]


def cmp_branch_cond(reg, val, br):
    return {
        'beq': '%s == %s' % (reg, val),
        'bne': '%s != %s' % (reg, val),
        'bcs': '%s >= %s' % (reg, val),
        'bcc': '%s < %s' % (reg, val),
        'bmi': '(int8_t)(%s - %s) < 0' % (reg, val),
        'bpl': '(int8_t)(%s - %s) >= 0' % (reg, val),
    }[br]


def zn_branch_cond(expr, br):
    return {
        'beq': '%s == 0' % expr,
        'bne': '%s != 0' % expr,
        'bmi': '(%s & 0x80) != 0' % expr,
        'bpl': '(%s & 0x80) == 0' % expr,
    }[br]


def bit_branch_cond(val_expr, br):
    return {
        'beq': '(a & %s) == 0' % val_expr,
        'bne': '(a & %s) != 0' % val_expr,
        'bmi': '(%s & 0x80) != 0' % val_expr,
        'bpl': '(%s & 0x80) == 0' % val_expr,
        'bvs': '(%s & 0x40) != 0' % val_expr,
        'bvc': '(%s & 0x40) == 0' % val_expr,
    }[br]


# ---- Structuring pass ----

def collect_goto_targets(nodes):
    counts = {}
    def walk(ns):
        for nd in ns:
            k = nd[0]
            if k in ('goto', 'if_goto'):
                tgt = nd[1] if k == 'goto' else nd[2]
                counts[tgt] = counts.get(tgt, 0) + 1
            elif k == 'if':
                walk(nd[2])
                if nd[3]:
                    walk(nd[3])
            elif k == 'dowhile':
                walk(nd[1])
    walk(nodes)
    return counts


def collect_labels(nodes):
    labs = set()
    def walk(ns):
        for nd in ns:
            if nd[0] == 'label':
                labs.add(nd[1])
            elif nd[0] == 'if':
                walk(nd[2])
                if nd[3]:
                    walk(nd[3])
            elif nd[0] == 'dowhile':
                walk(nd[1])
    walk(nodes)
    return labs


def is_terminating(node):
    return node[0] in ('goto', 'return', 'tail')


def structure_ir(nodes, is_root=True):
    """Iteratively fold flat IR into structured if / if-else / do-while / early-return blocks."""
    changed = True
    while changed:
        changed = False
        # 1. Remove unused labels (top-level only so inner folds never drop externally-referenced labels)
        if is_root:
            refs = collect_goto_targets(nodes)
            new_nodes = [nd for nd in nodes if not (nd[0] == 'label' and refs.get(nd[1], 0) == 0)]
            if len(new_nodes) != len(nodes):
                nodes = new_nodes
                changed = True

        # 2. Fold `if_goto cond L` where L immediately leads to `return` or `tail`
        label_pos = {nd[1]: i for i, nd in enumerate(nodes) if nd[0] == 'label'}
        out = []
        for i, nd in enumerate(nodes):
            if nd[0] == 'if_goto' and nd[2] in label_pos:
                j = label_pos[nd[2]]
                if j + 1 < len(nodes) and nodes[j + 1][0] in ('return', 'tail'):
                    out.append(('if', nd[1], [nodes[j + 1]], None))
                    changed = True
                    continue
            out.append(nd)
        if changed:
            nodes = out
            continue

        # 3. Fold `goto L` immediately before `label L`
        out = []
        i = 0
        while i < len(nodes):
            if nodes[i][0] == 'goto' and i + 1 < len(nodes) and nodes[i + 1][0] == 'label' and nodes[i][1] == nodes[i + 1][1]:
                changed = True
                i += 1
                continue
            out.append(nodes[i])
            i += 1
        if changed:
            nodes = out
            continue

        # 4. Fold innermost `do { ... } while (cond);` backward loop
        label_pos = {nd[1]: i for i, nd in enumerate(nodes) if nd[0] == 'label'}
        refs = collect_goto_targets(nodes)
        folded = False
        for i, nd in enumerate(nodes):
            if nd[0] == 'if_goto' and nd[2] in label_pos and label_pos[nd[2]] < i:
                top = label_pos[nd[2]]
                body = nodes[top + 1:i]
                # Check no external goto jumps into body's internal labels
                body_labs = collect_labels(body)
                ext_nodes = nodes[:top] + nodes[i + 1:]
                ext_refs = collect_goto_targets(ext_nodes)
                if not any(l in ext_refs for l in body_labs):
                    # Also ensure no goto inside body jumps to top if we drop label? Keep label if still referenced!
                    keep_lbl = [nodes[top]] if refs.get(nd[2], 0) > 1 else []
                    loop_body = structure_ir(body, is_root=False)
                    nodes = nodes[:top] + keep_lbl + [('dowhile', loop_body, nd[1])] + nodes[i + 1:]
                    folded = True
                    changed = True
                    break
        if folded:
            continue

        # 5. Fold `if/else` diamond: `if_goto cond L_else; <then>; goto L_end; label L_else; <else>; label L_end`
        label_pos = {nd[1]: i for i, nd in enumerate(nodes) if nd[0] == 'label'}
        refs = collect_goto_targets(nodes)
        for i, nd in enumerate(nodes):
            if nd[0] != 'if_goto' or nd[2] not in label_pos:
                continue
            j = label_pos[nd[2]]
            if j <= i + 1:
                continue
            # Check for if-else
            if nodes[j - 1][0] == 'goto' and nodes[j - 1][1] in label_pos:
                end_lbl = nodes[j - 1][1]
                k = label_pos[end_lbl]
                if k > j and refs.get(nd[2], 0) == 1:
                    then_body = nodes[i + 1:j - 1]
                    else_body = nodes[j + 1:k]
                    then_labs = collect_labels(then_body)
                    else_labs = collect_labels(else_body)
                    ext_refs = collect_goto_targets(nodes[:i] + nodes[k + 1:])
                    then_refs = collect_goto_targets(then_body)
                    else_refs = collect_goto_targets(else_body)
                    cross = (any(l in ext_refs or l in else_refs for l in then_labs) or
                             any(l in ext_refs or l in then_refs for l in else_labs))
                    if not cross:
                        keep_end = [nodes[k]] if refs.get(end_lbl, 0) > 1 else []
                        t_s = structure_ir(then_body, is_root=False)
                        e_s = structure_ir(else_body, is_root=False)
                        nodes = nodes[:i] + [('if', invert_cond(nd[1]), t_s, e_s)] + keep_end + nodes[k + 1:]
                        folded = True
                        changed = True
                        break
            # Check for forward if-skip: `if_goto cond L_end; <body>; label L_end`
            body = nodes[i + 1:j]
            inner_labs = collect_labels(body)
            ext_refs = collect_goto_targets(nodes[:i] + nodes[j + 1:])
            if not any(l in ext_refs for l in inner_labs):
                keep_end = [nodes[j]] if refs.get(nd[2], 0) > 1 else []
                b_s = structure_ir(body, is_root=False)
                nodes = nodes[:i] + [('if', invert_cond(nd[1]), b_s, None)] + keep_end + nodes[j + 1:]
                folded = True
                changed = True
                break
        if folded:
            continue
    return nodes


# ---- Main lifter ----

def lift_routine(bank, addr, extra_outs=''):
    """Lift routine (bank, addr) to a C function string `void routine(M6 *m) { ... }`."""
    r, _, mem, outs = m6_prompt.routine_meta(bank, addr)
    ok, kind, targets, why = m6_pick.classify(mem, r)
    if not ok:
        raise ValueError('routine not classifiable: %s' % why)
    ins_list = decode_cfg_insns(mem, r)
    ins_idx = {a: idx for idx, (a, _) in enumerate(ins_list)}
    start, end = r['start'], r['end']
    # Check if this routine performs any AxROM bank switch write (>= $4020): if so, subsequent JSR targets run
    # in another bank, so never assume current-bank summaries for JSRs in bank-switching routines.
    switches_bank = any(
        d[0] in ('sta', 'stx', 'sty') and d[1] in ('abs', 'absx', 'absy', 'indx', 'indy') and
        (d[1] in ('indx', 'indy') or (d[3] is not None and d[3] >= 0x4020))
        for _, d in ins_list
    )
    if switches_bank:
        call_reads, call_writes = {}, {}
    else:
        call_reads, call_writes = bank_summaries(bank)
    # Sync all modified A/X/Y on RTS too (no lint penalty, prevents latent caller bugs)
    written_any = set()
    for _, dd in ins_list:
        if dd[0] == 'jsr':
            written_any |= call_writes.get(dd[3], ALL_REGS)
        else:
            _, wr = insn_rw(dd)
            written_any |= wr
    rts_outs = set(outs) | set(extra_outs) | (written_any & {'a', 'x', 'y'})
    live_in, live_out = compute_liveness(ins_list, r, rts_outs, call_reads, call_writes)

    # Identify all internal branch/jump targets
    internal_targets = set()
    for a, (m, mode, n, v) in ins_list:
        if (m == 'jmp' and mode == 'abs') or m in BRANCHES:
            if start <= v <= end and v in ins_idx:
                internal_targets.add(v)

    # Target name & kind lookup for external calls/jumps
    target_names = {ta: nm for nm, ta, how in targets if how in ('call', 'tail', 'alt', 'unknown')}
    target_hows = {ta: how for nm, ta, how in targets if how in ('call', 'tail', 'alt', 'unknown')}

    def ext_name(ta):
        return target_names.get(ta, m6_pick.target_name(bank, ta))

    # Track whether any JSR in this routine calls an unwind guard (so written_any includes ALL_REGS)
    if not switches_bank and any(d[0] == 'jsr' and unwind_callee(bank, d[3]) for _, d in ins_list):
        written_any = set(ALL_REGS)

    # Track which local vars are actually referenced
    used_regs = set()
    used_flags = set()
    need_ea = False
    need_tmp = False
    need_sum = False
    need_stk = False

    def use_reg(ch):
        used_regs.add(ch)

    def use_flag(ch):
        used_flags.add(ch)

    def sync_to_m(reg_set, only_written=False):
        parts = []
        for ch in 'axy':
            if ch in reg_set and (not only_written or ch in written_any):
                use_reg(ch)
                parts.append('m->%s = %s;' % (ch, ch))
        for ch in 'cznv':
            if ch in reg_set and (not only_written or ch in written_any):
                use_flag(ch)
                parts.append('m->%s = %s;' % (ch, ch))
        return [' '.join(parts)] if parts else []

    def reload_from_m(reg_set):
        parts = []
        for ch in 'axy':
            if ch in reg_set:
                use_reg(ch)
                parts.append('%s = m->%s;' % (ch, ch))
        for ch in 'cznv':
            if ch in reg_set:
                use_flag(ch)
                parts.append('%s = m->%s;' % (ch, ch))
        return [' '.join(parts)] if parts else []

    def emit_zn(expr, lo):
        out = []
        if 'z' in lo:
            use_flag('z')
            out.append('z = (%s == 0);' % expr)
        if 'n' in lo:
            use_flag('n')
            out.append('n = (%s >> 7) & 1;' % expr)
        return out

    def emit_exit_target(ta):
        if ta == m6_pick.FARCALL:
            use_reg('x')
            use_reg('y')
            sync = sync_to_m(set('acznv'), only_written=True)
            return ('tail', sync, 'far_call(m, y, x);')
        how = target_hows.get(ta)
        nm = ext_name(ta)
        # For tail-jumps to alt/unknown entries without passing C, use jump_to() so stack level stays at entry_s
        if how in ('alt', 'unknown') and not m6_test.private_file(nm, bank):
            sync = sync_to_m(ALL_REGS, only_written=True)
            return ('tail', sync, 'jump_to(m, 0x%04X);' % ta)
        need = call_reads.get(ta, ALL_REGS) | rts_outs
        sync = sync_to_m(need, only_written=True)
        return ('tail', sync, '%s(m);' % nm)

    nodes = []
    i = 0
    while i < len(ins_list):
        a, d = ins_list[i]
        m, mode, n, v = d
        lo = live_out[a]

        if a in internal_targets:
            nodes.append(('label', 'L_%04X' % a))

        # Check next instruction for straight-line peephole fusions
        has_next = (i + 1 < len(ins_list) and ins_list[i + 1][0] == a + n and (a + n) not in internal_targets)
        nxt_a, nxt_d = ins_list[i + 1] if has_next else (None, None)

        # Peephole 1: LDA/LDX/LDY #imm or RAM -> STA/STX/STY when reg & flags dead after store
        if has_next and m in ('lda', 'ldx', 'ldy'):
            reg = m[2]
            st_op = 'st' + reg
            nm, nmode, nn, nv = nxt_d
            if nm == st_op and reg not in live_out[nxt_a] and 'z' not in live_out[nxt_a] and 'n' not in live_out[nxt_a]:
                if mode == 'imm' or is_always_ram(mode, v):
                    r_setup, r_expr, r_ea = read_op(mode, v)
                    if mode in ('zpx', 'absx', 'indx'):
                        use_reg('x')
                    if mode in ('zpy', 'absy', 'indy'):
                        use_reg('y')
                    if nmode in ('zpx', 'absx', 'indx'):
                        use_reg('x')
                    if nmode in ('zpy', 'absy', 'indy'):
                        use_reg('y')
                    w_stmts, w_ea = write_op(nmode, nv, r_expr)
                    need_ea = need_ea or r_ea or w_ea
                    for s in r_setup + w_stmts:
                        nodes.append(('stmt', s))
                    i += 2
                    continue

        # Peephole 2: CMP/CPX/CPY + conditional branch (when flags dead after branch)
        if has_next and m in ('cmp', 'cpx', 'cpy'):
            nm, nmode, nn, nv = nxt_d
            if nm in ('beq', 'bne', 'bcc', 'bcs', 'bmi', 'bpl') and not (live_out[nxt_a] & {'c', 'z', 'n'}):
                reg = 'a' if m == 'cmp' else m[2]
                use_reg(reg)
                if mode in ('zpx', 'absx', 'indx'):
                    use_reg('x')
                if mode in ('zpy', 'absy', 'indy'):
                    use_reg('y')
                r_setup, r_expr, r_ea = read_op(mode, v)
                need_ea = need_ea or r_ea
                for s in r_setup:
                    nodes.append(('stmt', s))
                # If r_expr is a bus_read, save to tmp so it's evaluated cleanly once
                if 'bus_read' in r_expr:
                    need_tmp = True
                    nodes.append(('stmt', 'tmp = %s;' % r_expr))
                    r_expr = 'tmp'
                cond = cmp_branch_cond(reg, r_expr, nm)
                if start <= nv <= end and nv in ins_idx:
                    nodes.append(('if_goto', cond, 'L_%04X' % nv))
                else:
                    nodes.append(('if', cond, [emit_exit_target(nv)], None))
                # Check if fallthrough exits routine
                if nxt_a + nn > end or (nxt_a + nn) not in ins_idx:
                    nodes.append(emit_exit_target(nxt_a + nn))
                i += 2
                continue

        # Peephole 3: BIT + conditional branch (when flags dead after branch)
        if has_next and m == 'bit':
            nm, nmode, nn, nv = nxt_d
            if nm in ('beq', 'bne', 'bmi', 'bpl', 'bvs', 'bvc') and not (live_out[nxt_a] & {'z', 'n', 'v'}):
                if nm in ('beq', 'bne'):
                    use_reg('a')
                r_setup, r_expr, r_ea = read_op(mode, v)
                need_ea = need_ea or r_ea
                for s in r_setup:
                    nodes.append(('stmt', s))
                if 'bus_read' in r_expr:
                    need_tmp = True
                    nodes.append(('stmt', 'tmp = %s;' % r_expr))
                    r_expr = 'tmp'
                cond = bit_branch_cond(r_expr, nm)
                if start <= nv <= end and nv in ins_idx:
                    nodes.append(('if_goto', cond, 'L_%04X' % nv))
                else:
                    nodes.append(('if', cond, [emit_exit_target(nv)], None))
                if nxt_a + nn > end or (nxt_a + nn) not in ins_idx:
                    nodes.append(emit_exit_target(nxt_a + nn))
                i += 2
                continue

        # Peephole 4: CLC; ADC or SEC; SBC straight-line fusion
        if has_next and ((m == 'clc' and nxt_d[0] == 'adc') or (m == 'sec' and nxt_d[0] == 'sbc')):
            is_add = (m == 'clc')
            nm, nmode, nn, nv = nxt_d
            nlo = live_out[nxt_a]
            use_reg('a')
            if nmode in ('zpx', 'absx', 'indx'):
                use_reg('x')
            if nmode in ('zpy', 'absy', 'indy'):
                use_reg('y')
            r_setup, r_expr, r_ea = read_op(nmode, nv)
            need_ea = need_ea or r_ea
            for s in r_setup:
                nodes.append(('stmt', s))
            if 'c' not in nlo and 'v' not in nlo:
                op_ch = '+' if is_add else '-'
                nodes.append(('stmt', 'a = (uint8_t)(a %s %s);' % (op_ch, r_expr)))
                for s in emit_zn('a', nlo):
                    nodes.append(('stmt', s))
            else:
                need_tmp = True
                need_sum = True
                nodes.append(('stmt', 'tmp = %s;' % r_expr))
                if is_add:
                    nodes.append(('stmt', 'sum = (unsigned)a + tmp;'))
                    if 'v' in nlo:
                        use_flag('v')
                        nodes.append(('stmt', 'v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;'))
                    if 'c' in nlo:
                        use_flag('c')
                        nodes.append(('stmt', 'c = (sum > 0xFF);'))
                else:
                    nodes.append(('stmt', 'sum = (unsigned)a - tmp;'))
                    if 'v' in nlo:
                        use_flag('v')
                        nodes.append(('stmt', 'v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;'))
                    if 'c' in nlo:
                        use_flag('c')
                        nodes.append(('stmt', 'c = (sum < 0x100);'))
                nodes.append(('stmt', 'a = (uint8_t)sum;'))
                for s in emit_zn('a', nlo):
                    nodes.append(('stmt', s))
            if nxt_a + nn > end or (nxt_a + nn) not in ins_idx:
                nodes.append(emit_exit_target(nxt_a + nn))
            i += 2
            continue

        # Peephole 5: LDA/LDX/LDY/AND/ORA/EOR/INX/INY/DEX/DEY + BEQ/BNE/BMI/BPL (when z/n dead after branch)
        if has_next and m in ('lda', 'ldx', 'ldy', 'and', 'ora', 'eor', 'inx', 'iny', 'dex', 'dey'):
            nm, nmode, nn, nv = nxt_d
            if nm in ('beq', 'bne', 'bmi', 'bpl') and not (live_out[nxt_a] & {'z', 'n'}):
                if mode in ('zpx', 'absx', 'indx'):
                    use_reg('x')
                if mode in ('zpy', 'absy', 'indy'):
                    use_reg('y')
                if m in ('lda', 'ldx', 'ldy'):
                    reg = m[2]
                    r_setup, r_expr, r_ea = read_op(mode, v)
                    need_ea = need_ea or r_ea
                    for s in r_setup:
                        nodes.append(('stmt', s))
                    if reg not in live_out[nxt_a] and 'bus_read' not in r_expr:
                        test_expr = r_expr
                    else:
                        use_reg(reg)
                        nodes.append(('stmt', '%s = %s;' % (reg, r_expr)))
                        test_expr = reg
                elif m in ('and', 'ora', 'eor'):
                    use_reg('a')
                    r_setup, r_expr, r_ea = read_op(mode, v)
                    need_ea = need_ea or r_ea
                    for s in r_setup:
                        nodes.append(('stmt', s))
                    op_ch = {'and': '&', 'ora': '|', 'eor': '^'}[m]
                    if 'a' not in live_out[nxt_a] and 'bus_read' not in r_expr:
                        test_expr = '(uint8_t)(a %s %s)' % (op_ch, r_expr)
                    else:
                        nodes.append(('stmt', 'a %s= %s;' % (op_ch, r_expr)))
                        test_expr = 'a'
                else:
                    reg = m[2]
                    use_reg(reg)
                    op = '++' if m.startswith('in') else '--'
                    nodes.append(('stmt', '%s%s;' % (reg, op)))
                    test_expr = reg
                cond = zn_branch_cond(test_expr, nm)
                if start <= nv <= end and nv in ins_idx:
                    nodes.append(('if_goto', cond, 'L_%04X' % nv))
                else:
                    nodes.append(('if', cond, [emit_exit_target(nv)], None))
                if nxt_a + nn > end or (nxt_a + nn) not in ins_idx:
                    nodes.append(emit_exit_target(nxt_a + nn))
                i += 2
                continue

        # Standard single-instruction lifting
        if mode in ('zpx', 'absx', 'indx'):
            use_reg('x')
        if mode in ('zpy', 'absy', 'indy'):
            use_reg('y')

        if m in ('lda', 'ldx', 'ldy'):
            reg = m[2]
            r_setup, r_expr, r_ea = read_op(mode, v)
            need_ea = need_ea or r_ea
            for s in r_setup:
                nodes.append(('stmt', s))
            if reg in lo or (lo & {'z', 'n'}):
                use_reg(reg)
                nodes.append(('stmt', '%s = %s;' % (reg, r_expr)))
                for s in emit_zn(reg, lo):
                    nodes.append(('stmt', s))
            elif 'bus_read' in r_expr:
                nodes.append(('stmt', '(void)%s;' % r_expr))

        elif m in ('sta', 'stx', 'sty'):
            reg = m[2]
            use_reg(reg)
            w_stmts, w_ea = write_op(mode, v, reg)
            need_ea = need_ea or w_ea
            for s in w_stmts:
                nodes.append(('stmt', s))

        elif m in ('tax', 'tay', 'txa', 'tya'):
            src_r, dst_r = m[1], m[2]
            use_reg(src_r)
            use_reg(dst_r)
            nodes.append(('stmt', '%s = %s;' % (dst_r, src_r)))
            for s in emit_zn(dst_r, lo):
                nodes.append(('stmt', s))

        elif m in ('inx', 'iny', 'dex', 'dey'):
            reg = m[2]
            use_reg(reg)
            nodes.append(('stmt', '%s%s;' % (reg, '++' if m.startswith('in') else '--')))
            for s in emit_zn(reg, lo):
                nodes.append(('stmt', s))

        elif m in ('inc', 'dec'):
            delta = '+' if m == 'inc' else '-'
            setup, expr, is_ram = addr_expr(mode, v)
            need_ea = need_ea or bool(setup)
            for s in setup:
                nodes.append(('stmt', s))
            if is_ram:
                if not (lo & {'z', 'n'}):
                    nodes.append(('stmt', '%s%s;' % (expr, '++' if m == 'inc' else '--')))
                else:
                    need_tmp = True
                    nodes.append(('stmt', 'tmp = (uint8_t)(%s %s 1);' % (expr, delta)))
                    nodes.append(('stmt', '%s = tmp;' % expr))
                    for s in emit_zn('tmp', lo):
                        nodes.append(('stmt', s))
            else:
                need_tmp = True
                nodes.append(('stmt', 'tmp = bus_read(m, %s);' % expr))
                nodes.append(('stmt', 'bus_write(m, %s, tmp);' % expr))
                nodes.append(('stmt', 'tmp = (uint8_t)(tmp %s 1);' % delta))
                nodes.append(('stmt', 'bus_write(m, %s, tmp);' % expr))
                for s in emit_zn('tmp', lo):
                    nodes.append(('stmt', s))

        elif m in ('and', 'ora', 'eor'):
            use_reg('a')
            r_setup, r_expr, r_ea = read_op(mode, v)
            need_ea = need_ea or r_ea
            for s in r_setup:
                nodes.append(('stmt', s))
            op_ch = {'and': '&', 'ora': '|', 'eor': '^'}[m]
            nodes.append(('stmt', 'a %s= %s;' % (op_ch, r_expr)))
            for s in emit_zn('a', lo):
                nodes.append(('stmt', s))

        elif m in ('adc', 'sbc'):
            use_reg('a')
            use_flag('c')
            r_setup, r_expr, r_ea = read_op(mode, v)
            need_ea = need_ea or r_ea
            for s in r_setup:
                nodes.append(('stmt', s))
            need_tmp = True
            need_sum = True
            nodes.append(('stmt', 'tmp = %s;' % r_expr))
            if m == 'adc':
                nodes.append(('stmt', 'sum = (unsigned)a + tmp + c;'))
                if 'v' in lo:
                    use_flag('v')
                    nodes.append(('stmt', 'v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;'))
                if 'c' in lo:
                    nodes.append(('stmt', 'c = (sum > 0xFF);'))
            else:
                nodes.append(('stmt', 'sum = (unsigned)a - tmp - (unsigned)(1 - c);'))
                if 'v' in lo:
                    use_flag('v')
                    nodes.append(('stmt', 'v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;'))
                if 'c' in lo:
                    nodes.append(('stmt', 'c = (sum < 0x100);'))
            nodes.append(('stmt', 'a = (uint8_t)sum;'))
            for s in emit_zn('a', lo):
                nodes.append(('stmt', s))

        elif m in ('cmp', 'cpx', 'cpy'):
            reg = 'a' if m == 'cmp' else m[2]
            use_reg(reg)
            r_setup, r_expr, r_ea = read_op(mode, v)
            need_ea = need_ea or r_ea
            for s in r_setup:
                nodes.append(('stmt', s))
            need_tmp = True
            nodes.append(('stmt', 'tmp = %s;' % r_expr))
            if 'c' in lo:
                use_flag('c')
                nodes.append(('stmt', 'c = (%s >= tmp);' % reg))
            if 'z' in lo:
                use_flag('z')
                nodes.append(('stmt', 'z = (%s == tmp);' % reg))
            if 'n' in lo:
                use_flag('n')
                nodes.append(('stmt', 'n = (((uint8_t)(%s - tmp)) >> 7) & 1;' % reg))

        elif m == 'bit':
            r_setup, r_expr, r_ea = read_op(mode, v)
            need_ea = need_ea or r_ea
            for s in r_setup:
                nodes.append(('stmt', s))
            need_tmp = True
            nodes.append(('stmt', 'tmp = %s;' % r_expr))
            if 'z' in lo:
                use_reg('a')
                use_flag('z')
                nodes.append(('stmt', 'z = ((a & tmp) == 0);'))
            if 'n' in lo:
                use_flag('n')
                nodes.append(('stmt', 'n = (tmp >> 7) & 1;'))
            if 'v' in lo:
                use_flag('v')
                nodes.append(('stmt', 'v = (tmp >> 6) & 1;'))

        elif m in ('asl', 'lsr', 'rol', 'ror'):
            if mode == 'acc':
                use_reg('a')
                if m in ('rol', 'ror'):
                    use_flag('c')
                if 'c' in lo or m in ('rol', 'ror'):
                    need_tmp = True
                    if m == 'asl':
                        nodes.append(('stmt', 'c = (a >> 7) & 1;'))
                        use_flag('c')
                        nodes.append(('stmt', 'a = (uint8_t)(a << 1);'))
                    elif m == 'lsr':
                        nodes.append(('stmt', 'c = a & 1;'))
                        use_flag('c')
                        nodes.append(('stmt', 'a >>= 1;'))
                    elif m == 'rol':
                        nodes.append(('stmt', 'tmp = (uint8_t)((a << 1) | c);'))
                        if 'c' in lo:
                            nodes.append(('stmt', 'c = (a >> 7) & 1;'))
                        nodes.append(('stmt', 'a = tmp;'))
                    else:
                        nodes.append(('stmt', 'tmp = (uint8_t)((a >> 1) | (c << 7));'))
                        if 'c' in lo:
                            nodes.append(('stmt', 'c = a & 1;'))
                        nodes.append(('stmt', 'a = tmp;'))
                else:
                    nodes.append(('stmt', 'a = (uint8_t)(a << 1);' if m == 'asl' else 'a >>= 1;'))
                for s in emit_zn('a', lo):
                    nodes.append(('stmt', s))
            else:
                setup, expr, is_ram = addr_expr(mode, v)
                need_ea = need_ea or bool(setup)
                for s in setup:
                    nodes.append(('stmt', s))
                need_tmp = True
                if is_ram:
                    nodes.append(('stmt', 'tmp = %s;' % expr))
                else:
                    nodes.append(('stmt', 'tmp = bus_read(m, %s);' % expr))
                    nodes.append(('stmt', 'bus_write(m, %s, tmp);' % expr))
                if m in ('rol', 'ror'):
                    use_flag('c')
                    need_sum = True
                    if m == 'rol':
                        nodes.append(('stmt', 'sum = ((unsigned)tmp << 1) | c;'))
                        if 'c' in lo:
                            nodes.append(('stmt', 'c = (tmp >> 7) & 1;'))
                        nodes.append(('stmt', 'tmp = (uint8_t)sum;'))
                    else:
                        nodes.append(('stmt', 'sum = (tmp >> 1) | ((unsigned)c << 7);'))
                        if 'c' in lo:
                            nodes.append(('stmt', 'c = tmp & 1;'))
                        nodes.append(('stmt', 'tmp = (uint8_t)sum;'))
                elif m == 'asl':
                    if 'c' in lo:
                        use_flag('c')
                        nodes.append(('stmt', 'c = (tmp >> 7) & 1;'))
                    nodes.append(('stmt', 'tmp = (uint8_t)(tmp << 1);'))
                else:
                    if 'c' in lo:
                        use_flag('c')
                        nodes.append(('stmt', 'c = tmp & 1;'))
                    nodes.append(('stmt', 'tmp >>= 1;'))
                if is_ram:
                    nodes.append(('stmt', '%s = tmp;' % expr))
                else:
                    nodes.append(('stmt', 'bus_write(m, %s, tmp);' % expr))
                for s in emit_zn('tmp', lo):
                    nodes.append(('stmt', s))

        elif m == 'clc':
            if 'c' in lo:
                use_flag('c')
                nodes.append(('stmt', 'c = 0;'))
        elif m == 'sec':
            if 'c' in lo:
                use_flag('c')
                nodes.append(('stmt', 'c = 1;'))
        elif m == 'clv':
            if 'v' in lo:
                use_flag('v')
                nodes.append(('stmt', 'v = 0;'))
        elif m in ('cli', 'sei', 'cld', 'sed', 'nop'):
            pass

        elif m == 'pha':
            use_reg('a')
            need_stk = True
            nodes.append(('stmt', 'stk[sp++] = a;'))
        elif m == 'pla':
            use_reg('a')
            need_stk = True
            nodes.append(('stmt', 'a = stk[--sp];'))
            for s in emit_zn('a', lo):
                nodes.append(('stmt', s))
        elif m == 'php':
            for fch in 'cznv':
                use_flag(fch)
            need_stk = True
            nodes.append(('stmt', 'stk[sp++] = (uint8_t)(0x30 | (c ? 1 : 0) | (z ? 2 : 0) | (v ? 0x40 : 0) | (n ? 0x80 : 0));'))
        elif m == 'plp':
            need_stk = True
            need_tmp = True
            nodes.append(('stmt', 'tmp = stk[--sp];'))
            if 'c' in lo:
                use_flag('c')
                nodes.append(('stmt', 'c = tmp & 1;'))
            if 'z' in lo:
                use_flag('z')
                nodes.append(('stmt', 'z = (tmp >> 1) & 1;'))
            if 'v' in lo:
                use_flag('v')
                nodes.append(('stmt', 'v = (tmp >> 6) & 1;'))
            if 'n' in lo:
                use_flag('n')
                nodes.append(('stmt', 'n = (tmp >> 7) & 1;'))

        elif m == 'jsr':
            uw = None if switches_bank else unwind_callee(bank, v)
            if v == m6_pick.FARCALL:
                use_reg('x')
                use_reg('y')
                for s in sync_to_m(set('acznv'), only_written=True):
                    nodes.append(('stmt', s))
                nodes.append(('stmt', 'far_call(m, y, x);'))
                for s in reload_from_m(lo):
                    nodes.append(('stmt', s))
            elif uw is not None:
                # Inline caller-unwinding guard (pla; pla; jmp/rts) directly so caller abort works natively in C
                cr, c_ins = uw
                c_start, c_end = cr['start'], cr['end']
                c_addrs = {ca for ca, _ in c_ins}
                c_tgts = set()
                for ca, (cm, cmode, cn, cv) in c_ins:
                    if ((cm == 'jmp' and cmode == 'abs') or cm in BRANCHES) and c_start <= cv <= c_end and cv in c_addrs:
                        c_tgts.add(cv)
                lbl_after = 'L_AFTER_%04X' % a
                ci = 0
                while ci < len(c_ins):
                    ca, (cm, cmode, cn, cv) = c_ins[ci]
                    if ca in c_tgts:
                        nodes.append(('label', 'L_IN_%04X_%04X' % (a, ca)))
                    if cmode in ('zpx', 'absx', 'indx'):
                        use_reg('x')
                    if cmode in ('zpy', 'absy', 'indy'):
                        use_reg('y')
                    # Detect `pla; pla; jmp dest` or `pla; pla; rts` (unwind caller!)
                    if cm == 'pla' and ci + 2 < len(c_ins) and c_ins[ci + 1][1][0] == 'pla':
                        nm3, nmode3, nn3, nv3 = c_ins[ci + 2][1]
                        if nm3 == 'jmp' and nmode3 == 'abs':
                            nodes.append(emit_exit_target(nv3))
                            ci += 3
                            continue
                        if nm3 == 'rts':
                            nodes.append(('return', sync_to_m(rts_outs, only_written=True)))
                            ci += 3
                            continue
                    if cm in ('lda', 'ldx', 'ldy'):
                        reg = cm[2]
                        use_reg(reg)
                        r_setup, r_expr, r_ea = read_op(cmode, cv)
                        need_ea = need_ea or r_ea
                        for s in r_setup:
                            nodes.append(('stmt', s))
                        nodes.append(('stmt', '%s = %s;' % (reg, r_expr)))
                        for s in emit_zn(reg, {'z', 'n'}):
                            nodes.append(('stmt', s))
                    elif cm in ('sta', 'stx', 'sty'):
                        reg = cm[2]
                        use_reg(reg)
                        w_stmts, w_ea = write_op(cmode, cv, reg)
                        need_ea = need_ea or w_ea
                        for s in w_stmts:
                            nodes.append(('stmt', s))
                    elif cm in ('cmp', 'cpx', 'cpy'):
                        reg = 'a' if cm == 'cmp' else cm[2]
                        use_reg(reg)
                        r_setup, r_expr, r_ea = read_op(cmode, cv)
                        need_ea = need_ea or r_ea
                        for s in r_setup:
                            nodes.append(('stmt', s))
                        need_tmp = True
                        use_flag('c')
                        use_flag('z')
                        use_flag('n')
                        nodes.append(('stmt', 'tmp = %s;' % r_expr))
                        nodes.append(('stmt', 'c = (%s >= tmp); z = (%s == tmp); n = (((uint8_t)(%s - tmp)) >> 7) & 1;' % (reg, reg, reg)))
                    elif cm == 'clc':
                        use_flag('c')
                        nodes.append(('stmt', 'c = 0;'))
                    elif cm == 'sec':
                        use_flag('c')
                        nodes.append(('stmt', 'c = 1;'))
                    elif cm == 'adc':
                        use_reg('a')
                        use_flag('c')
                        r_setup, r_expr, r_ea = read_op(cmode, cv)
                        need_ea = need_ea or r_ea
                        for s in r_setup:
                            nodes.append(('stmt', s))
                        need_tmp = True
                        need_sum = True
                        use_flag('v')
                        nodes.append(('stmt', 'tmp = %s; sum = (unsigned)a + tmp + c;' % r_expr))
                        nodes.append(('stmt', 'v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0; c = (sum > 0xFF); a = (uint8_t)sum;'))
                        for s in emit_zn('a', {'z', 'n'}):
                            nodes.append(('stmt', s))
                    elif cm == 'jsr':
                        for s in sync_to_m(ALL_REGS, only_written=True):
                            nodes.append(('stmt', s))
                        nodes.append(('stmt', '%s(m);' % m6_pick.target_name(bank, cv)))
                        for s in reload_from_m(ALL_REGS):
                            nodes.append(('stmt', s))
                    elif cm in BRANCHES:
                        fch = {'beq': 'z', 'bne': 'z', 'bcs': 'c', 'bcc': 'c', 'bmi': 'n', 'bpl': 'n', 'bvs': 'v', 'bvc': 'v'}[cm]
                        use_flag(fch)
                        cond = branch_cond(cm)
                        if c_start <= cv <= c_end and cv in c_addrs:
                            nodes.append(('if_goto', cond, 'L_IN_%04X_%04X' % (a, cv)))
                        else:
                            # Branch out of unwind helper (normal non-unwind exit back to caller after dest RTS)
                            nodes.append(('if', cond, [
                                ('stmt', s) for s in sync_to_m(ALL_REGS, only_written=True)
                            ] + [
                                ('stmt', '%s(m);' % m6_pick.target_name(bank, cv))
                            ] + [
                                ('stmt', s) for s in reload_from_m(lo)
                            ] + [('goto', lbl_after)], None))
                    elif cm == 'jmp' and cmode == 'abs':
                        if c_start <= cv <= c_end and cv in c_addrs:
                            nodes.append(('goto', 'L_IN_%04X_%04X' % (a, cv)))
                        else:
                            for s in sync_to_m(ALL_REGS, only_written=True):
                                nodes.append(('stmt', s))
                            nodes.append(('stmt', '%s(m);' % m6_pick.target_name(bank, cv)))
                            for s in reload_from_m(lo):
                                nodes.append(('stmt', s))
                            nodes.append(('goto', lbl_after))
                    elif cm == 'rts':
                        nodes.append(('goto', lbl_after))
                    else:
                        raise ValueError('unsupported unwind-inline opcode %s at $%04X' % (cm, ca))
                    ci += 1
                nodes.append(('label', lbl_after))
            else:
                crd = call_reads.get(v, ALL_REGS)
                cwr = call_writes.get(v, ALL_REGS)
                for s in sync_to_m(crd | (lo & cwr), only_written=True):
                    nodes.append(('stmt', s))
                nodes.append(('stmt', '%s(m);' % ext_name(v)))
                for s in reload_from_m(lo & cwr):
                    nodes.append(('stmt', s))

        elif m == 'jmp':
            if mode == 'abs':
                if start <= v <= end and v in ins_idx:
                    nodes.append(('goto', 'L_%04X' % v))
                else:
                    nodes.append(emit_exit_target(v))
            else:
                # jmp (ind) with 6502 page-wrap bug
                hi_addr = (v & 0xFF00) | ((v + 1) & 0x00FF)
                need_ea = True
                if v < 0x2000 and hi_addr < 0x2000:
                    nodes.append(('stmt', 'ea = (uint16_t)(RAM(%s) | ((uint16_t)RAM(%s) << 8));' % (
                        sym_addr(v), sym_addr(hi_addr))))
                else:
                    nodes.append(('stmt', 'ea = (uint16_t)(bus_read(m, 0x%04X) | ((uint16_t)bus_read(m, 0x%04X) << 8));' % (
                        v, hi_addr)))
                nodes.append(('tail', sync_to_m(ALL_REGS, only_written=True), 'jump_to(m, ea);'))

        elif m in BRANCHES:
            fch = {'beq': 'z', 'bne': 'z', 'bcs': 'c', 'bcc': 'c', 'bmi': 'n', 'bpl': 'n', 'bvs': 'v', 'bvc': 'v'}[m]
            use_flag(fch)
            cond = branch_cond(m)
            if start <= v <= end and v in ins_idx:
                nodes.append(('if_goto', cond, 'L_%04X' % v))
            else:
                nodes.append(('if', cond, [emit_exit_target(v)], None))

        elif m == 'rts':
            nodes.append(('return', sync_to_m(rts_outs, only_written=True)))

        else:
            raise ValueError('unsupported opcode %s at $%04X' % (m, a))

        # Handle fallthrough past routine end or non-contiguous jump
        if m not in ('rts', 'jmp'):
            nxt = a + n
            if nxt > end or nxt not in ins_idx:
                nodes.append(emit_exit_target(nxt))
            elif i + 1 < len(ins_list) and ins_list[i + 1][0] != nxt:
                nodes.append(('goto', 'L_%04X' % nxt))

        i += 1

    # Structure the IR cleanly!
    nodes = structure_ir(nodes)

    # Render declarations + structured body
    entry_live = live_in[start]
    decls = []
    reg_inits = []
    for ch in 'axy':
        if ch in used_regs:
            if ch in entry_live:
                reg_inits.append('%s = m->%s' % (ch, ch))
            else:
                reg_inits.append(ch)
    for ch in 'cznv':
        if ch in used_flags:
            if ch in entry_live:
                reg_inits.append('%s = m->%s' % (ch, ch))
            else:
                reg_inits.append('%s = 0' % ch)
    if need_tmp:
        reg_inits.append('tmp')
    if reg_inits:
        decls.append('    uint8_t %s;' % ', '.join(reg_inits))
    if need_ea:
        decls.append('    uint16_t ea;')
    if need_sum:
        decls.append('    unsigned sum;')
    if need_stk:
        decls.append('    uint8_t stk[16];')
        decls.append('    int sp = 0;')

    # Strip trailing redundant `return;` if at end of function and no sync lines
    lines = ['void routine(M6 *m)', '{'] + decls

    def render(ns, indent, at_end=False):
        for idx, nd in enumerate(ns):
            is_last = at_end and (idx == len(ns) - 1)
            pad = '    ' * indent
            k = nd[0]
            if k == 'label':
                lines.append('%s:' % nd[1])
            elif k == 'stmt':
                lines.append('%s%s' % (pad, nd[1]))
            elif k == 'goto':
                lines.append('%sgoto %s;' % (pad, nd[1]))
            elif k == 'if_goto':
                lines.append('%sif (%s)' % (pad, nd[1]))
                lines.append('%s    goto %s;' % (pad, nd[2]))
            elif k == 'return':
                for s in nd[1]:
                    lines.append('%s%s' % (pad, s))
                if not is_last:
                    lines.append('%sreturn;' % pad)
            elif k == 'tail':
                for s in nd[1]:
                    lines.append('%s%s' % (pad, s))
                lines.append('%s%s' % (pad, nd[2]))
                if not is_last:
                    lines.append('%sreturn;' % pad)
            elif k == 'if':
                cond, body, else_body = nd[1], nd[2], nd[3]
                if not body and not else_body:
                    continue
                if len(body) == 1 and else_body is None and body[0][0] in ('stmt', 'goto') and body[0][0] != 'label':
                    lines.append('%sif (%s)' % (pad, cond))
                    render(body, indent + 1)
                elif len(body) == 1 and else_body is None and body[0][0] == 'return' and not body[0][1]:
                    lines.append('%sif (%s)' % (pad, cond))
                    lines.append('%s    return;' % pad)
                else:
                    lines.append('%sif (%s) {' % (pad, cond))
                    render(body, indent + 1)
                    if else_body is not None:
                        lines.append('%s} else {' % pad)
                        render(else_body, indent + 1)
                    lines.append('%s}' % pad)
            elif k == 'dowhile':
                lines.append('%sdo {' % pad)
                render(nd[1], indent + 1)
                lines.append('%s} while (%s);' % (pad, nd[2]))

    render(nodes, 1, at_end=True)
    lines.append('}')
    return '\n'.join(lines) + '\n', r, outs


def lift_and_test(bank, addr, write=False, fuzz=2000, extra_outs=''):
    code, r, outs = lift_routine(bank, addr, extra_outs=extra_outs)
    test_outs = ','.join(ch for ch in 'axycznv' if ch in (set(outs) | set(extra_outs)))
    work = os.path.join(m6_test.M6, 'work', 'lift', 'b%d_%04x' % (bank, addr))
    os.makedirs(work, exist_ok=True)
    cand = os.path.join(work, 'lifted.c')
    with open(cand, 'w', encoding='utf-8', newline='\n') as f:
        f.write(code)
    has_corpus = bool(m6_test.corpus_files(bank, addr))
    rc, msg = m6_test.run_test(bank, addr, cand, test_outs or '-', work=work, fuzz=fuzz,
                               callees=r.get('callees'), random_only=not has_corpus)
    if rc == 0 and not has_corpus:
        msg = 'RANDOM-ONLY (no corpus anywhere) ' + msg
    sc = m6_lint.score(cand, outs)
    insns = len(decode_cfg_insns(m6_prompt.rom_bank(bank), r))
    lscore = m6_lint.total(sc, insns)
    if rc == 0 and write:
        os.makedirs(m6_test.PRIVATE, exist_ok=True)
        out = m6_test.private_file(r['name'], bank, for_write=True)
        with open(out, 'w', encoding='utf-8', newline='\n') as f:
            f.write('/* %s: bank %d $%04X-$%04X. Private decompile (M6): passed the differential test, %s. '
                    'Never commit or ship. */\n' % (r['name'], bank, r['start'], r['end'], msg))
            f.write(code)
    return rc, msg, lscore, r, code


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('routine', nargs='?', help='BANK:ADDR, e.g. 0:8624')
    ap.add_argument('--all-remaining', action='store_true', help='lift and test every remaining classifiable routine')
    ap.add_argument('--simplify-above', type=float, help='re-lift passing routines with lint >= N; replace only if pass & lint drops by >= 2.0')
    ap.add_argument('--only', help='comma-separated BANK:ADDR list')
    ap.add_argument('--test', action='store_true', help='run differential test')
    ap.add_argument('--write', action='store_true', help='write passing C to private/m6/')
    ap.add_argument('--print', dest='do_print', action='store_true', help='print lifted C')
    ap.add_argument('--extra-outs', default='', help='additional output regs/flags to sync and verify (e.g. axyc)')
    ap.add_argument('--fuzz', type=int, default=2000)
    ap.add_argument('--jobs', type=int, default=min(8, os.cpu_count() or 4))
    a = ap.parse_args()

    if a.routine:
        b, ad = a.routine.split(':')
        bank, addr = int(b), int(ad, 16)
        if a.test or a.write:
            rc, msg, lscore, r, code = lift_and_test(bank, addr, write=a.write, fuzz=a.fuzz, extra_outs=a.extra_outs)
            if a.do_print:
                print(code)
            print('b%d:%04X %-24s rc=%d lint=%.1f  %s' % (bank, addr, r['name'], rc, lscore, msg.splitlines()[0]))
            sys.exit(rc)
        code, r, outs = lift_routine(bank, addr, extra_outs=a.extra_outs)
        print(code)
        return

    if a.simplify_above is not None:
        m6_test.ram_lines()
        m6_test.historical_ram_names()
        m6_test._base_objs()
        m6_prompt.rom_bank(0)
        _ram_map()
        for b in range(8):
            bank_summaries(b)
        info = m6_lint.routine_info()
        targets = []
        for fn in sorted(os.listdir(m6_test.PRIVATE)):
            if not fn.endswith('.c'):
                continue
            p = os.path.join(m6_test.PRIVATE, fn)
            key = m6_test._header_key(p)
            if not key or key not in info:
                continue
            name, bank, addr, insns, mem = info[key]
            outs, _ = m6_prompt.caller_outputs(bank, addr, mem)
            old_sc = m6_lint.total(m6_lint.score(p, outs), insns)
            if old_sc >= a.simplify_above:
                targets.append((old_sc, bank, addr, name, p))
        targets.sort(reverse=True)
        print('Checking %d passing routine(s) with lint >= %.1f...' % (len(targets), a.simplify_above), flush=True)

        def simp_worker(item):
            old_sc, bank, addr, name, p = item
            try:
                code, r, outs = lift_routine(bank, addr)
                work = os.path.join(m6_test.M6, 'work', 'lift_simp', 'b%d_%04x' % (bank, addr))
                os.makedirs(work, exist_ok=True)
                cand = os.path.join(work, 'lifted.c')
                with open(cand, 'w', encoding='utf-8', newline='\n') as f:
                    f.write(code)
                insns = len(decode_cfg_insns(m6_prompt.rom_bank(bank), r))
                new_sc = m6_lint.total(m6_lint.score(cand, outs), insns)
                if new_sc > old_sc - 2.0:
                    return item, 'skip', new_sc, ''
                has_corpus = bool(m6_test.corpus_files(bank, addr))
                rc, msg = m6_test.run_test(bank, addr, cand, outs or '-', work=work, fuzz=a.fuzz,
                                           callees=r.get('callees'), random_only=not has_corpus)
                if rc != 0:
                    return item, 'fail', new_sc, msg.splitlines()[0][:80]
                if not has_corpus:
                    msg = 'RANDOM-ONLY (no corpus anywhere) ' + msg
                if a.write:
                    with open(p, 'w', encoding='utf-8', newline='\n') as f:
                        f.write('/* %s: bank %d $%04X-$%04X. Private decompile (M6): passed the differential test, %s. '
                                'Simplified, lint %.1f -> %.1f. Never commit or ship. */\n' % (
                                    r['name'], bank, r['start'], r['end'], msg, old_sc, new_sc))
                        f.write(code)
                return item, 'improved', new_sc, msg.splitlines()[0][:80]
            except Exception as e:
                return item, 'err', old_sc, repr(e)[:80]

        improved = skipped = failed = 0
        saved_pts = 0.0
        with cf.ThreadPoolExecutor(max_workers=a.jobs) as ex:
            futs = [ex.submit(simp_worker, it) for it in targets]
            for fut in cf.as_completed(futs):
                (old_sc, bank, addr, name, _), st, new_sc, msg = fut.result()
                if st == 'improved':
                    improved += 1
                    saved_pts += (old_sc - new_sc)
                    print('  IMPROVED b%d:%04X %-32s lint %5.1f -> %5.1f' % (bank, addr, name, old_sc, new_sc), flush=True)
                elif st == 'skip':
                    skipped += 1
                else:
                    failed += 1
        print('\nSimplify summary: %d improved (-%.1f total lint pts), %d skipped (already cleaner), %d failed' % (
            improved, saved_pts, skipped, failed), flush=True)
        return

    if a.all_remaining or a.only:
        passing = m6_test.passing_keys()
        if a.only:
            targets = []
            for tok in a.only.split(','):
                b, ad = tok.split(':')
                targets.append((int(b), int(ad, 16)))
        else:
            targets = []
            for r in m6_pick.routines():
                if (r['bank'], r['start']) in passing:
                    continue
                ok, kind, _, _ = m6_pick.classify(m6_prompt.rom_bank(r['bank']), r)
                if ok:
                    targets.append((r['bank'], r['start']))
        m6_test.ram_lines()
        m6_test._base_objs()
        m6_prompt.rom_bank(0)
        _ram_map()
        passed = failed = 0
        scores = []
        fail_rows = []
        print('Lifting and testing %d routine(s) with %d worker(s)...' % (len(targets), a.jobs), flush=True)

        def worker(ba):
            try:
                return ba, lift_and_test(ba[0], ba[1], write=a.write, fuzz=a.fuzz, extra_outs=a.extra_outs)
            except Exception as e:
                return ba, (2, 'EXC: %r' % e, 0.0, {'name': '?'}, '')

        with cf.ThreadPoolExecutor(max_workers=a.jobs) as ex:
            futs = [ex.submit(worker, ba) for ba in targets]
            for fut in cf.as_completed(futs):
                (bank, addr), (rc, msg, lscore, r, _) = fut.result()
                first_line = msg.splitlines()[0][:100] if msg else str(rc)
                if rc == 0:
                    passed += 1
                    scores.append(lscore)
                    print('  PASS b%d:%04X %-28s lint=%4.1f  %s' % (bank, addr, r['name'], lscore, first_line), flush=True)
                else:
                    failed += 1
                    fail_rows.append((bank, addr, r['name'], rc, first_line))
                    print('  FAIL b%d:%04X %-28s rc=%d       %s' % (bank, addr, r['name'], rc, first_line), flush=True)

        mean_l = sum(scores) / len(scores) if scores else 0.0
        print('\nSummary: %d passed (mean lint %.1f), %d failed out of %d; total private/m6 passing: %d' % (
            passed, mean_l, failed, len(targets), len(m6_test.passing_keys())), flush=True)
        sys.exit(0 if failed == 0 else 1)

    ap.print_help()


if __name__ == '__main__':
    main()
