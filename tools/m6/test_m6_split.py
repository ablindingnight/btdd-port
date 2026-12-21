"""test_m6_split.py: the long-routine split, without the model.

1. plan() on every split candidate and on the longest routines: pieces cover every instruction once, none is longer
   than the limit, and every branch from one piece into another lands on a piece start or an entry label of the
   piece it lands in.
2. sub_8624 (bank 0, 11 instructions) split into pieces of 4 with canned piece answers (m6_run.ask replaced): the
   stitched routine passes the differential test; with a broken last piece it fails, and the repair round asks
   the suspect piece again with the failing entry state and the RAM differences.
Prints one PASS/FAIL/SKIP line; exit 0 on PASS or SKIP. Needs the ROM and the M6 corpus, not llama-server.
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import m6_split  # noqa: E402
import m6_run  # noqa: E402
import m6_test  # noqa: E402
from m6502 import BRANCHES  # noqa: E402

P1 = '''uint8_t a = RAM(rng_state);
a ^= RAM(unknown_002f);
uint16_t sum = a + RAM(player1_vel_y) + m->c;
a = sum & 0xFF;
m->c = sum >> 8;
RAM(unknown_002d) = a;
m->a = a;'''
P2 = '''uint8_t a = RAM(player1_vel_y);
uint8_t c0 = m->c;
m->c = a >> 7;
a = (uint8_t)((a << 1) | c0);
uint16_t d = a - RAM(unknown_002f) - (1 - m->c);
a = d & 0xFF;
m->c = (d >> 8) ? 0 : 1;
RAM(player1_vel_y) = a;
m->a = a;'''
P3 = '''m->a ^= RAM(unknown_002d);
RAM(rng_state) = m->a;
return;'''
P3_BROKEN = P3.replace('RAM(rng_state) = m->a;', 'RAM(rng_state) = m->a ^ 1;')


def check_plans():
    rs = [r for r, n, why in m6_split.candidates()]
    rs += sorted(m6_split.m6_prompt.m6_pick.routines(), key=lambda r: r['start'] - r['end'])[:20]
    for r in rs:
        ins, _ = m6_split.instructions(r['bank'], r)
        for piece in (40, 25):
            cuts = m6_split.plan(ins, r['start'], r['end'], piece)
            ps = m6_split.pieces_of(ins, cuts)
            if sum(len(p) for p in ps) != len(ins) or any(not p for p in ps) or [p[0][0] for p in ps] != cuts:
                return 'pieces of %s do not cover it' % r['name']
            if any(len(p) > piece for p in ps):
                return 'a piece of %s is longer than %d instructions' % (r['name'], piece)
            ents = m6_split.entries(ins, cuts, r['start'], r['end'])
            own = {a: k for k, p in enumerate(ps) for a, d in p}
            for k, p in enumerate(ps):
                for a, (m, mode, n, v) in p:
                    if (m in BRANCHES or m == 'jmp') and mode != 'ind' and r['start'] <= v <= r['end'] \
                            and own.get(v) != k and v not in cuts and v not in ents.get(own.get(v), []):
                        return '%s: branch at $%04X into another piece has no entry label' % (r['name'], a)
    return None


def main():
    if not os.path.isfile(m6_test.ROM) or not m6_test.corpus_files(0, 0x8624):
        print('SKIP: no ROM or no corpus for sub_8624')
        return 0
    bad = check_plans()
    if bad:
        print('FAIL: ' + bad)
        return 1
    answers, asked = [], []

    def fake_ask(messages, temperature, think=True, retry=False):
        asked.append(messages[1]['content'])
        return '```c\n%s\n```' % answers.pop(0), '', {'prompt_tokens': 1, 'completion_tokens': 1}, {}, 0.0
    m6_run.ask = fake_ask
    m6_run.LOG = os.devnull
    keep = m6_run.PRIVATE
    m6_run.PRIVATE = os.path.join(m6_test.M6, 'work', 'split_selftest_private')
    real_private_file = m6_test.private_file
    m6_test.private_file = lambda name, bank, for_write=False: os.path.join(m6_run.PRIVATE, 'sub_8624.c')
    try:
        answers[:] = [P1, P2, P3]
        ok, rounds, _ = m6_split.solve(0, 0x8624, piece=4, repairs=0)
        if not ok or len(asked) != 3:
            print('FAIL: the canned 3-piece split did not pass (%d pieces asked)' % len(asked))
            return 1
        asked.clear()
        answers[:] = [P1, P2, P3_BROKEN, P3_BROKEN]  # round 2 re-asks only the suspect piece (the last)
        ok, rounds, _ = m6_split.solve(0, 0x8624, piece=4, repairs=1)
        if ok or len(asked) != 4:
            print('FAIL: the broken split %s (%d pieces asked, want 4)' % ('passed' if ok else 'failed', len(asked)))
            return 1
        rp = asked[-1]
        if 'failed the differential test' not in rp or 'entry A=$' not in rp or '-> $' not in rp or \
                P3_BROKEN.splitlines()[1] not in rp:
            print('FAIL: the repair prompt lacks the entry state, the RAM differences or the previous piece')
            return 1
    finally:
        m6_run.PRIVATE = keep
        m6_test.private_file = real_private_file
    print('PASS: plans cover every routine, cross-piece branches land on piece starts or entry labels; canned 3-piece split passes, a '
          'broken piece fails and is re-asked with the failure detail')
    return 0


if __name__ == '__main__':
    sys.exit(main())
