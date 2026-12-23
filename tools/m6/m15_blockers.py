"""Analyze root-cause blockers keeping compiled M15 C routines out of GAMEPLAY_SAFE.

Usage:
  python tools/m6/m15_blockers.py [--top 30]
"""
import argparse, os, re, sys
from collections import defaultdict

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import m6_test, m6_pick, m15_export_game as exp


def analyze():
    rom_prg = open(m6_test.ROM, 'rb').read()[16:]
    passing = m6_test.passing_keys()
    all_routs = m6_pick.routines()
    entries = m6_pick.entries()
    ram_syms = {nm for nm, _ in exp.collect_ram_defines()}

    shell_dir = os.path.join(m6_test.PRIVATE, 'shell')
    shell_by_key = {}
    bank_extra_defs = {b: set() for b in range(8)}
    if os.path.isdir(shell_dir):
        for fn in sorted(os.listdir(shell_dir)):
            if not fn.endswith('.c'):
                continue
            stxt = open(os.path.join(shell_dir, fn), encoding='utf-8', errors='replace').read()
            m_sh = re.match(r'/\*\s*M15_SHELL:\s*bank\s+(\d+)\s+(?:(?:LIVE|GAMEPLAY)\s+)?([$\s0-9A-Fa-f]*)\*/', stxt)
            if m_sh:
                sb = int(m_sh.group(1))
                for sa in re.findall(r'\$([0-9A-Fa-f]{4})', m_sh.group(2)):
                    shell_by_key[(sb, int(sa, 16))] = fn
                for sd in re.findall(r'^\s*void\s+(b%d_[A-Za-z_]\w*)\s*\(\s*M6\s*\*' % sb, stxt, re.M):
                    m_ex = re.match(r'^b%d_(?:e|sub|loc|code)_([0-9a-fA-F]{4})$' % sb, sd)
                    if m_ex:
                        bank_extra_defs[sb].add(int(m_ex.group(1), 16))

    bank_a2c = {}
    bank_nm2a = {}
    rout_by_key = {}
    for bank in range(8):
        a2c, nm2a = {}, {}
        for r in all_routs:
            if r['bank'] != bank:
                continue
            rout_by_key[(bank, r['start'])] = r
            nm2a[r['name']] = r['start']
            if (bank, r['start']) in passing:
                p = m6_test.private_file(r['name'], bank, start=r['start'])
                if p and os.path.isfile(p):
                    a2c[r['start']] = (r['name'], p)
        for (b, a), nm in entries.items():
            if b == bank:
                nm2a.setdefault(nm, a)
        bank_a2c[bank] = a2c
        bank_nm2a[bank] = nm2a

    # Compute local reasons and deps for each compiled routine
    reasons = {}
    deps = {}
    for bank in range(8):
        a2c = bank_a2c[bank]
        nm2a = bank_nm2a[bank]
        for addr, (rname, p) in a2c.items():
            key = (bank, addr)
            if key in shell_by_key:
                reasons[key] = []
                deps[key] = []
                continue
            txt = re.sub(r'//[^\n]*|/\*.*?\*/', ' ', open(p, encoding='utf-8', errors='replace').read(), flags=re.S)
            rs = []
            ds = []
            if exp.polls_ppustatus(txt):
                rs.append('polls_2002')
            is_fixed_loop = (bank == 0 and addr == 0x8609)
            has_var_loop = (not is_fixed_loop) and bool(re.search(r'\b(while|for|do)\b', txt))
            if has_var_loop and 'm15_delay_cycles(' not in txt:
                rs.append('uninstrumented_loop')
            for fn_jt, arg_jt in re.findall(r'\b(jump_to|m6_call)\s*\(\s*m\s*,\s*([^)]+)\)', txt):
                arg_jt = arg_jt.strip()
                if fn_jt == 'jump_to' and re.match(r'^0x[0-9a-fA-F]+$', arg_jt):
                    ta = int(arg_jt, 16)
                    if ta >= 0x8000 and rom_prg[bank * 0x8000 + (ta - 0x8000)] == 0x60:
                        continue
                    if ta in a2c or (bank, ta) in shell_by_key:
                        rs.append(f'const_jt_to_C(0x{ta:04X})')
                        ds.append((bank, ta))
                    elif ta in bank_extra_defs[bank]:
                        continue
                    else:
                        rs.append(f'const_jt_mid_or_noC(0x{ta:04X})')
                else:
                    rs.append(f'{fn_jt}({arg_jt})')
            for hw in ('0x2000', '0x2001', '0x2002', '0x2003', '0x2004', '0x2005', '0x2006', '0x2007',
                       '0x4014', '0x4011', '0x4016', '0x4017', '0xFFB', '0xFFC'):
                if hw in txt:
                    rs.append(f'hw({hw})')
            if 'far_call' in txt:
                for mf in re.finditer(r'\bfar_call\s*\(\s*m\s*,\s*([^,)]+)\s*,\s*([^)]+)\)', txt):
                    b_arg, s_arg = mf.group(1).strip(), mf.group(2).strip()
                    b_val = s_val = None
                    if re.match(r'^(?:0x[0-9a-fA-F]+|\d+)$', b_arg):
                        b_val = int(b_arg, 0)
                    elif re.match(r'^(?:m->)?[A-Za-z_]\w*$', b_arg):
                        m_as = list(re.finditer(r'\b%s\s*=\s*(0x[0-9a-fA-F]+|\d+)\s*;' % re.escape(b_arg), txt[:mf.start()]))
                        if m_as:
                            b_val = int(m_as[-1].group(1), 0)
                    if re.match(r'^(?:0x[0-9a-fA-F]+|\d+)$', s_arg):
                        s_val = int(s_arg, 0)
                    elif re.match(r'^(?:m->)?[A-Za-z_]\w*$', s_arg):
                        m_as = list(re.finditer(r'\b%s\s*=\s*(0x[0-9a-fA-F]+|\d+)\s*;' % re.escape(s_arg), txt[:mf.start()]))
                        if m_as:
                            s_val = int(m_as[-1].group(1), 0)
                    if b_val is None or s_val is None or b_val >= 0x18 or s_val >= 0x80:
                        rs.append(f'dyn_far_call({b_arg},{s_arg})')
                    else:
                        tb, ta = b_val & 7, 0x8000 | s_val
                        if ta not in bank_a2c[tb] and (tb, ta) not in shell_by_key:
                            rs.append(f'far_call_noC(b{tb}:${ta:04X})')
                        else:
                            ds.append((tb, ta))
            decls = exp.find_local_decls(txt)
            for nm in re.findall(r'\b([A-Za-z_]\w*)\s*\(\s*m\s*\)', txt):
                if nm in exp.RESERVED or nm in ram_syms or nm in decls:
                    continue
                ta = nm2a.get(nm)
                if ta is None:
                    ms = re.match(r'^(?:code|sub|loc|unk|unknown|e)_([0-9a-fA-F]{4})$', nm)
                    if ms:
                        ta = int(ms.group(1), 16)
                if ta is not None and ta >= 0x8000 and rom_prg[bank * 0x8000 + (ta - 0x8000)] == 0x60:
                    continue
                if ta is not None and ta in bank_extra_defs[bank]:
                    continue
                if ta is None or (ta not in a2c and (bank, ta) not in shell_by_key):
                    rs.append(f'missing_callee({nm}/0x{ta:04X})' if ta else f'missing_callee({nm})')
                else:
                    ds.append((bank, ta))
            reasons[key] = sorted(set(rs))
            deps[key] = sorted(set(ds))

    # Count how many routines each blocker transitively blocks
    blocker_impact = defaultdict(list)
    def root_blockers(k, seen=None):
        if seen is None:
            seen = set()
        if k in seen:
            return set()
        seen.add(k)
        out = set()
        for r in reasons.get(k, []):
            out.add((k, r))
        for d in deps.get(k, []):
            out |= root_blockers(d, seen)
        return out

    # Summary by blocker category
    cat_counts = defaultdict(int)
    sole_unlock = defaultdict(int)
    leaf_counts = defaultdict(int)
    for k in reasons:
        rbs = root_blockers(k)
        if not rbs:
            continue
        cats = {r.split('(')[0] for _, r in rbs}
        for c in cats:
            cat_counts[c] += 1
        if len(cats) == 1:
            sole_unlock[next(iter(cats))] += 1
        for bk, br in rbs:
            leaf_counts[(bk, br)] += 1

    print('=== BLOCKER CATEGORIES (routines blocked / solely blocked by category) ===')
    for c, n in sorted(cat_counts.items(), key=lambda x: -x[1]):
        print(f'  {c:26s} blocks {n:4d} routines  (sole blocker for {sole_unlock[c]:4d})')

    print('\n=== TOP 35 LEAF BLOCKERS (fixing 1 item unblocks N routines) ===')
    for (bk, br), n in sorted(leaf_counts.items(), key=lambda x: -x[1])[:35]:
        rn = rout_by_key[bk]['name'] if bk in rout_by_key else '?'
        print(f'  unblocks {n:3d}  b{bk[0]}:${bk[1]:04X} {rn:36s} <- {br}')

    print('\n=== SPECIFIC HOTSPOT ROOT BLOCKERS ===')
    for k in [(0,0x8688),(5,0xB856),(0,0xB5E0),(0,0xB7CF),(0,0xAA2B),(0,0xB9D4),(4,0xB78A),(0,0xA9CB),(0,0xABBA),(0,0xD282),(0,0xB8F8),(0,0x8B5F),(0,0x8E2D),(0,0xE576),(0,0xAD6F),(0,0xB976)]:
        rbs = sorted(root_blockers(k))
        rn = rout_by_key[k]['name'] if k in rout_by_key else '?'
        desc = ', '.join(f'b{bk[0]}:${bk[1]:04X}:{br}' for bk, br in rbs[:6])
        if len(rbs) > 6:
            desc += f' (+{len(rbs)-6} more)'
        print(f'  b{k[0]}:${k[1]:04X} {rn:34s} [{len(rbs)}]: {desc}')

if __name__ == '__main__':
    analyze()
