"""m6_split.py: long routines in pieces. Private pipeline (the prompts hold the routine's asm; passing C goes to
private/m6/, gitignored).

A routine that is too long for one answer (--min-insns instructions or more, or one whose earlier tries hit the token
cap) is cut at instruction boundaries into pieces of at most --piece instructions, preferring branch targets and the
instruction after an RTS/JMP. The pieces are plain C statement blocks joined by labels (C labels are function-wide:
a branch into the middle of another piece is `goto L_XXXX;` to an entry label that piece writes). The model
translates one piece at a time (registers and flags live in m at every piece exit and entry label), m6_split
stitches

    void routine(M6 *m) { uint8_t stk[32]; int sp = 0;  L_8123: { piece 1 }  L_8140: { piece 2 } ... }

and the whole routine goes through the usual differential test. On a failure, up to --repairs rounds re-ask the
pieces that store to the first differing RAM byte (else the last piece and the largest one) with the failing entry
state, every difference and the stitched C.

  python tools/m6/m6_split.py --only 6:82d1            one routine
  python tools/m6/m6_split.py --routines 8 [--shard i/n] the big or capped routines without passing C
  python tools/m6/m6_split.py --list-only              print the candidates
"""
import argparse
import json
import os
import re
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import m6_prompt  # noqa: E402
import m6_run  # noqa: E402
import m6_test  # noqa: E402
from m6502 import decode, BRANCHES  # noqa: E402

STORES = ('sta', 'stx', 'sty', 'inc', 'dec', 'asl', 'lsr', 'rol', 'ror')

PIECE_SYSTEM = m6_prompt.SYSTEM.replace(
    '- Write exactly one function `void routine(M6 *m)` in one ```c fenced block. No main, no other functions\n'
    '  except small static helpers if they make it clearer. Do not include headers: the API below is already '
    'included.',
    '- The routine is long, so it is translated in pieces. Translate ONLY the piece the task names, as plain C\n'
    '  statements in one ```c fenced block: no function header, no helpers, no headers.').replace(
    'Answer with exactly one ```c block that starts with `void routine(M6 *m)`.',
    'Answer with exactly one ```c block holding the piece\'s statements.')


def instructions(bank, r):
    raw = open(m6_test.ROM, 'rb').read()[16:]
    mem = raw[bank * 0x8000:(bank + 1) * 0x8000]
    ins, a = [], r['start']
    while a <= r['end']:
        d = decode(mem, a)
        if d is None:
            break
        ins.append((a, d))
        a += d[2]
    return ins, mem


def plan(ins, start, end, piece=40):
    """Piece start addresses: a piece ends after at most `piece` instructions, at the last branch target or
    instruction after RTS/JMP in its second half if there is one."""
    addrs = [a for a, _ in ins]
    targets = {d[3] for a, d in ins if (d[0] in BRANCHES or d[0] == 'jmp') and d[1] != 'ind' and start <= d[3] <= end}
    natural = set(targets) | {addrs[i + 1] for i, (a, d) in enumerate(ins[:-1]) if d[0] in ('rts', 'jmp', 'rti')}
    cuts, last = [addrs[0]], 0
    for i, a in enumerate(addrs):
        if i - last >= piece:  # too long: cut at the last natural point in the second half, else here
            back = [j for j in range(last + piece // 2, i + 1) if addrs[j] in natural]
            j = back[-1] if back else i
            cuts.append(addrs[j])
            last = j
    return sorted(set(cuts))


def entries(ins, cuts, start, end):
    """piece index -> sorted addresses inside it (not its start) that branches in other pieces jump to. C labels
    are function-wide, so those pieces write `L_XXXX:` there and the others `goto L_XXXX;` (cutting at every such
    target instead left many one-instruction pieces, each a whole model request)."""
    def owner(x):
        return max(i for i, c in enumerate(cuts) if c <= x)
    out = {}
    for a, d in ins:
        if (d[0] in BRANCHES or d[0] == 'jmp') and d[1] != 'ind' and start <= d[3] <= end:
            k = owner(d[3])
            if k != owner(a) and d[3] != cuts[k]:
                out.setdefault(k, set()).add(d[3])
    return {k: sorted(v) for k, v in out.items()}


def pieces_of(ins, cuts):
    out = []
    for i, c in enumerate(cuts):
        nxt = cuts[i + 1] if i + 1 < len(cuts) else None
        out.append([(a, d) for a, d in ins if a >= c and (nxt is None or a < nxt)])
    return out


FMT = {'imp': '', 'acc': ' a', 'imm': ' #$%02X', 'zp': ' $%02X', 'zpx': ' $%02X,x', 'zpy': ' $%02X,y',
       'abs': ' $%04X', 'absx': ' $%04X,x', 'absy': ' $%04X,y', 'ind': ' ($%04X)', 'indx': ' ($%02X,x)',
       'indy': ' ($%02X),y', 'rel': ' $%04X'}


def disasm(piece):
    return '\n'.join('$%04X  %s%s' % (a, m, (FMT[mode] % v) if '%' in FMT[mode] else FMT[mode])
                     for a, (m, mode, n, v) in piece)


def mech_slice(mech, lo, hi):
    """The mechanical C lines of instructions lo..hi (its 'LXXXX:' label lines start each instruction)."""
    out, on = [], False
    for line in mech.splitlines():
        m = re.match(r'^L([0-9A-F]{4}):', line)
        if m:
            on = lo <= int(m.group(1), 16) <= hi
        if on:
            out.append(line)
    return '\n'.join(out)


def piece_prompt(base, r, pieces, cuts, k, mech, outs, ents=None):
    p = pieces[k]
    lo, hi = p[0][0], p[-1][0]
    ents = ents or {}
    user = re.sub(r'The same code translated mechanically.*?```c\n.*?```\n*', '', base[1]['content'], flags=re.S)
    user = user.replace('Write `void routine(M6 *m)` now.', '').rstrip()
    others = ', '.join('L_%04X' % x for x in sorted(
        [c for c in cuts if c != cuts[k]] + [e for j, es in ents.items() if j != k for e in es])) or 'none'
    mine = ents.get(k, [])
    entry_rule = ('- Other pieces jump into this one at %s: write that label (`L_XXXX:`) right before the code of '
                  'that instruction. Code arriving there from another piece has the registers and flags only in m, '
                  'so right after such a label read them from m (and make sure m holds them when your own code '
                  'reaches it too).\n' % ', '.join('$%04X (L_%04X)' % (e, e) for e in mine)) if mine else ''
    nxt = 'L_%04X' % cuts[k + 1] if k + 1 < len(cuts) else None
    last = p[-1][1][0]
    tail = ('After its last instruction the code runs on into the next piece (%s): just end your statements there.'
            % nxt) if nxt and last not in ('rts', 'jmp', 'rti') else (
        'Its last instruction leaves the piece (RTS: `return;`, a JMP into another piece: its goto, other exits '
        'as described above).')
    parts = [user,
             'This routine is too long for one answer, so it is split into %d pieces that are translated '
             'separately and joined in order inside `void routine(M6 *m)`. Piece %d of %d is $%04X-$%04X (%d '
             'instructions):\n```\n%s\n```' % (len(pieces), k + 1, len(pieces), lo, hi, len(p), disasm(p)),
             'Its mechanical translation (exact semantics, labels LXXXX are instruction addresses):\n```c\n%s\n```'
             % mech_slice(mech, lo, hi),
             ('Rules for the piece:\n'
             '- Write only this piece\'s statements. Labels in the other pieces: %s. A branch or JMP to one of '
             'those addresses is `goto L_XXXX;` (exactly that name). Branches inside the piece: loops or your own '
             'labels named L_XXXX after the target address. Do not write the label of this piece\'s own start.\n'
             % others)
             + entry_rule +
             '- Registers and flags pass between pieces in m: at every exit of the piece (the end, each goto to '
             'another piece, each return or tail call) m->a, m->x, m->y, m->c, m->z, m->n and m->v must hold exactly '
             'what the 6502 registers and flags hold there. Locals do not survive into other pieces.\n'
             '- PHA/PHP push with `stk[sp++] = value;`, PLA/PLP pull with `value = stk[--sp];` (stk and sp are '
             'declared for you and shared by all pieces).\n'
             '- %s' % tail]
    if k == len(pieces) - 1 or any(d[0] == 'rts' for a, d in p):
        parts.append('At the routine\'s returns the outputs the test compares are: %s.' %
                     (', '.join('m->' + o for o in outs) if outs else 'none (registers are not compared)'))
    parts.append('Write the statements of piece %d ($%04X-$%04X) now.' % (k + 1, lo, hi))
    return [{'role': 'system', 'content': PIECE_SYSTEM}, {'role': 'user', 'content': '\n\n'.join(parts)}]


def extract_piece(text):
    text = re.sub(r'<think>.*?</think>', '', text, flags=re.S)
    if '</think>' in text:
        text = text.split('</think>')[-1]
    blocks = [b for b in re.findall(r'```[cC]?\s*\n(.*?)```', text, flags=re.S) if b.strip() and '...' not in b]
    if not blocks:
        return None
    b = blocks[-1].strip()
    m = re.match(r'^\s*void\s+routine\s*\([^)]*\)\s*\{(.*)\}\s*$', b, flags=re.S)  # wrapped anyway: take the body
    if m:
        b = m.group(1).strip()
    b = re.sub(r'^\s*uint8_t\s+stk\s*\[[^\]]*\]\s*;\s*int\s+sp\s*=\s*0\s*;\s*', '', b)  # re-declared: drop it
    return b + '\n'


def stitch(cuts, frags):
    body = '\n'.join(frags)
    used = set(re.findall(r'\bgoto\s+L_([0-9A-Fa-f]{4})\s*;', body))
    out = ['void routine(M6 *m)', '{', '    uint8_t stk[32];', '    int sp = 0;', '    (void)stk; (void)sp;']
    for i, (c, f) in enumerate(zip(cuts, frags)):
        if i > 0 or '%04X' % c in {u.upper() for u in used}:
            out.append('L_%04X:;' % c)
        out.append('    {')
        out.extend('        ' + l if l.strip() else '' for l in f.rstrip().splitlines())
        out.append('    }')
    out.append('}')
    return '\n'.join(out) + '\n'


def suspects(pieces, msg, n=2):
    """Pieces most likely behind a failure: the ones storing to the first differing RAM byte (direct, indexed
    from a base at most $FF below it, or through a pointer), else the last piece and the largest one."""
    m = re.search(r'RAM \$([0-9A-F]{4}) expected', msg)
    out = []
    if m:
        bad = int(m.group(1), 16)
        for k, p in enumerate(pieces):
            for a, (mn, mode, _, v) in p:
                if mn in STORES and v is not None and mode not in ('imp', 'acc', 'imm', 'rel') and (
                        v == bad or (mode in ('zpx', 'zpy', 'absx', 'absy') and v <= bad <= v + 0xFF) or
                        mode in ('indx', 'indy')):
                    out.append(k)
                    break
    if not out:
        for k in (len(pieces) - 1, max(range(len(pieces)), key=lambda i: len(pieces[i]))):
            if k not in out:
                out.append(k)
    return out[:n]


def solve(bank, addr, piece=40, repairs=2):
    base, outs, r = m6_prompt.build(bank, addr)
    ins, mem = instructions(bank, r)
    cuts = plan(ins, r['start'], r['end'], piece)
    pieces = pieces_of(ins, cuts)
    ents = entries(ins, cuts, r['start'], r['end'])
    mech = m6_prompt.mechanical_c(bank, r['start'], r['end'], mem)
    work = os.path.join(m6_test.M6, 'work', 'split_b%d_%04x' % (bank, addr))
    os.makedirs(work, exist_ok=True)
    print('%s (bank %d $%04X): %d instructions in %d pieces' % (r['name'], bank, addr, len(ins), len(pieces)))
    frags = [None] * len(pieces)
    total = {'prompt': 0, 'completion': 0, 'seconds': 0.0}
    feedback = {}
    todo = list(range(len(pieces)))
    for rnd in range(repairs + 1):
        for k in todo:
            msgs = piece_prompt(base, r, pieces, cuts, k, mech, outs, ents)
            if k in feedback:
                msgs[1]['content'] += feedback[k]
            frag = None
            for attempt in range(2):  # an answer without a usable block: once more
                content, reasoning, usage, timings, secs = m6_run.ask(msgs, m6_run.TEMPS[min(rnd, 2)], True,
                                                                      rnd > 0)
                total['prompt'] += usage.get('prompt_tokens', 0)
                total['completion'] += usage.get('completion_tokens', 0)
                total['seconds'] += secs
                frag = extract_piece(content) or extract_piece(reasoning)
                if frag:
                    break
            frags[k] = frag or '/* piece %d: no answer */\nreturn;\n' % (k + 1)
            print('  round %d piece %d/%d ($%04X, %d insns): %s (%.0f s)' % (
                rnd + 1, k + 1, len(pieces), cuts[k], len(pieces[k]), 'ok' if frag else 'NO ANSWER', secs))
        code = stitch(cuts, frags)
        cand = os.path.join(work, 'round%d.c' % (rnd + 1))
        with open(cand, 'w', newline='\n') as f:
            f.write(code)
        rc, msg = m6_test.run_test(bank, addr, cand, outs or '-', work=work, show=m6_prompt.ram_reads(bank, addr),
                                   callees=r.get('callees'))
        result = {0: 'pass', 1: 'mismatch', 3: 'compile'}.get(rc, 'setup')
        m6_run.log({'time': time.strftime('%Y-%m-%d %H:%M:%S'), 'routine': r['name'], 'bank': bank,
                    'addr': '%04X' % addr, 'try': rnd + 1, 'split': len(pieces), 'pieces_asked': len(todo),
                    'prompt_tokens': total['prompt'], 'completion_tokens': total['completion'],
                    'seconds': round(total['seconds'], 1), 'outputs': outs, 'thinking': True, 'tag': m6_run.TAG,
                    'kind': r.get('kind'), 'result': result, 'message': msg[:1200]})
        print('  round %d: %s  %s' % (rnd + 1, result, msg.splitlines()[0][:160] if msg else ''))
        if result == 'pass':
            os.makedirs(m6_run.PRIVATE, exist_ok=True)
            out = m6_test.private_file(r['name'], bank, for_write=True)
            with open(out, 'w', newline='\n') as f:
                f.write('/* %s: bank %d $%04X-$%04X. Private decompile (M6): passed the differential test, %s. '
                        'Never commit or ship. */\n' % (r['name'], bank, r['start'], r['end'], msg))
                f.write(code)
            return True, rnd + 1, total
        if result == 'setup':
            return False, rnd + 1, total
        if result == 'compile':  # the compiler names the line: re-ask every piece the error could be in
            todo = suspects(pieces, '', len(pieces))
        else:
            todo = suspects(pieces, msg)
        head, _, detail = msg.partition('\nDETAIL ')
        for k in todo:
            feedback[k] = ('\n\nThe pieces were joined and the whole routine failed the differential test:\n%s\n%s'
                           'The joined C:\n```c\n%s```\nYour previous statements for this piece:\n```c\n%s```\nIf the '
                           'bug is in this piece, fix it (check each instruction against the listing, and the '
                           'registers and flags in m at every exit); write the piece\'s complete statements again.'
                           % (head, ('What the original did on that entry state compared with this C: %s\n'
                                     % detail.strip()) if detail else '', code, frags[k]))
    return False, repairs + 1, total


def capped():
    """Routine names whose tries hit the token cap (finish_reason length, or result cap) in runs.jsonl."""
    out = set()
    if os.path.isfile(m6_run.LOG):
        for line in open(m6_run.LOG, encoding='utf-8'):
            try:
                e = json.loads(line)
            except ValueError:
                continue
            if e.get('result') == 'cap' or e.get('finish_reason') == 'length':
                out.add((e.get('bank'), e.get('routine')))
    return out


def candidates(min_insns=120, max_size=1024):
    """[(r, insns, why)] without passing C, supported kind, with a corpus: big ones and capped ones."""
    pick = m6_prompt.m6_pick
    raw = open(m6_test.ROM, 'rb').read()[16:]
    passing = m6_test.passing_keys()
    cap = capped()
    dirs = m6_test.corpus_dirs()
    out = []
    for r in pick.routines():
        if (r['bank'], r['start']) in passing or r['end'] - r['start'] + 1 > max_size:
            continue
        mem = raw[r['bank'] * 0x8000:(r['bank'] + 1) * 0x8000]
        ok, kind, targets, why = pick.classify(mem, r)
        if not ok or not m6_test.corpus_files(r['bank'], r['start'], dirs):
            continue
        n = len(instructions(r['bank'], r)[0])
        big, cp = n >= min_insns, (r['bank'], r['name']) in cap
        if (big or cp) and n >= 20:
            out.append((r, n, 'big' if big else 'capped'))
    out.sort(key=lambda x: x[1])
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--only')
    ap.add_argument('--routines', type=int, default=4)
    ap.add_argument('--piece', type=int, default=40, help='most instructions per piece')
    ap.add_argument('--repairs', type=int, default=2)
    ap.add_argument('--min-insns', type=int, default=120)
    ap.add_argument('--shard', default='0/1')
    ap.add_argument('--max-series', type=int, default=0, help='skip routines with more than N split series')
    ap.add_argument('--list-only', action='store_true')
    a = ap.parse_args()
    if a.only:
        todo = [(int(x.split(':')[0]), int(x.split(':')[1], 16)) for x in a.only.split(',')]
    else:
        si, sn = (int(x) for x in a.shard.split('/'))
        series = {}
        if os.path.isfile(m6_run.LOG):
            for line in open(m6_run.LOG, encoding='utf-8'):
                try:
                    e = json.loads(line)
                except ValueError:
                    continue
                if e.get('split') and e.get('try') == 1:
                    series[(e['bank'], e['routine'])] = series.get((e['bank'], e['routine']), 0) + 1
        cands = [c for c in candidates(a.min_insns) if (c[0]['bank'] * 0x10000 + c[0]['start']) % sn == si
                 and series.get((c[0]['bank'], c[0]['name']), 0) <= a.max_series]
        if a.list_only:
            for r, n, why in cands:
                print('%d %04x %-28s %4d insns  %s' % (r['bank'], r['start'], r['name'], n, why))
            print('%d candidates' % len(cands))
            return
        todo = [(r['bank'], r['start']) for r, n, why in cands[:a.routines]]
    passed = 0
    for bank, addr in todo:
        try:
            ok, n, tot = solve(bank, addr, a.piece, a.repairs)
        except SystemExit:
            raise
        except Exception as e:  # one routine's crash must not stop an unattended run
            print('  crashed: %r' % e)
            ok = False
        passed += ok
    print('split: %d/%d passed' % (passed, len(todo)))


if __name__ == '__main__':
    main()
