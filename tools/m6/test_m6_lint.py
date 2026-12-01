"""test_m6_lint.py: m6_lint.score must give the same score to a routine with or without its PASS header line.

  python tools/m6/test_m6_lint.py        exit 0 = pass

The bug this guards (fixed 2026-11-27): score() always dropped the first line as the header, so a fresh candidate
(no header) lost a line of real code and always looked more readable; the readability pass then "improved" tiny
routines every round. No ROM or model needed.
"""
import os
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import m6_lint  # noqa: E402

BODY = """void routine(M6 *m) {
    goto L1;            /* first code line: must be counted */
L1:
    m->c = 1;           /* flag noise when c is not an output */
    /* lda #$00 */
    RAM(0x0700) = 0;
}
"""
HEADER = ('/* sub_test: bank 0 $8000-$8003. Private decompile (M6): passed the differential test, PASS 1/1 states. '
          'Never commit or ship. */\n')


def main():
    d = tempfile.mkdtemp(prefix='m6lint_')
    bare, headed = os.path.join(d, 'bare.c'), os.path.join(d, 'headed.c')
    open(bare, 'w', newline='\n').write(BODY)
    open(headed, 'w', newline='\n').write(HEADER + BODY)
    s_bare, s_headed = m6_lint.score(bare, 'a'), m6_lint.score(headed, 'a')
    fails = []
    if s_bare != s_headed:
        fails.append('header changes the score: %r vs %r' % (s_bare, s_headed))
    if s_bare['goto'] != 1:
        fails.append('the goto on the first code line was not counted (%d)' % s_bare['goto'])
    if s_bare['flag_noise'] != 1 or s_bare['asm_comments'] != 1:
        fails.append('flag noise / asm comment counts wrong: %r' % s_bare)
    t_bare, t_headed = m6_lint.total(s_bare, 3), m6_lint.total(s_headed, 3)
    if t_bare != t_headed:
        fails.append('totals differ: %.1f vs %.1f' % (t_bare, t_headed))
    for f in fails:
        print('FAIL: ' + f)
    if not fails:
        print('PASS: same score with and without the header (total %.1f)' % t_bare)
    return 1 if fails else 0


if __name__ == '__main__':
    sys.exit(main())
