"""test_m6_repair.py: the repair round gets the failing entry state and every difference.

Breaks a passing candidate (private/m6/sub_8624.c, or M6_CANDIDATE) by flipping one constant, runs the differential
test, and checks that the failure carries the harness's DETAIL line (RAM differences entry -> expected / got,
registers at exit) and that m6_run.repair_prompt puts it into the repair prompt. Prints one PASS/FAIL/SKIP line;
exit 0 on PASS or SKIP.
"""
import os
import re
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, HERE)
import m6_test  # noqa: E402
import m6_run  # noqa: E402


def main():
    cand = os.environ.get('M6_CANDIDATE') or os.path.join(REPO, 'private', 'm6', 'sub_8624.c')
    if not os.path.isfile(cand):
        print('SKIP: no private candidate (set M6_CANDIDATE to a passing sub_8624.c)')
        return 0
    src = open(cand, encoding='utf-8').read()
    broken = src.replace('a ^= v2f;', 'a ^= v2f ^ 1;', 1)
    if broken == src:
        broken = re.sub(r'0x([0-9A-Fa-f]{2})\b', lambda m: '0x%02X' % (int(m.group(1), 16) ^ 1), src, count=1)
    with tempfile.TemporaryDirectory(prefix='m6_repair_') as work:
        path = os.path.join(work, 'broken.c')
        with open(path, 'w', encoding='utf-8', newline='\n') as f:
            f.write(broken)
        rc, msg = m6_test.run_test(0, 0x8624, path, '-', work=work)
    prompt = m6_run.repair_prompt(broken, msg)
    checks = [
        ('mismatch', rc == 1 and msg.startswith('FAIL')),
        ('entry state', '| entry A=$' in msg),
        ('RAM differences', 'DETAIL RAM differences' in msg),
        ('registers at exit', 'registers at exit expected A=$' in msg and ', got A=$' in msg),
        ('hardware accesses', 'hardware accesses: original' in msg),
        ('in the prompt', 'What the original 6502 code did' in prompt and 'registers at exit' in prompt
         and broken.strip()[:40] in prompt),
    ]
    bad = [n for n, ok in checks if not ok]
    if bad:
        print('FAIL: missing %s (message: %s)' % (', '.join(bad), msg[:200].replace('\n', ' | ')))
        return 1
    print('PASS: failure carries entry state, RAM differences, registers at exit; repair prompt includes them')
    return 0


if __name__ == '__main__':
    sys.exit(main())
