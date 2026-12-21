"""m6_recheck.py: re-run the differential test on every passing private/m6 file with the current harness.

  python tools/m6/m6_recheck.py [--fuzz 0] [--jobs 8] [--only name,name]

Use after a harness change (names header, callee handling, far calls) to confirm nothing that passed before
breaks. Prints one line per routine and the list of failures; exit code 1 if any fail. No model involved.
"""
import argparse
import concurrent.futures as cf
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import m6_prompt  # noqa: E402
import m6_test  # noqa: E402


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--fuzz', type=int, default=0)
    ap.add_argument('--jobs', type=int, default=min(8, os.cpu_count() or 4))
    ap.add_argument('--only')
    a = ap.parse_args()
    routs = m6_prompt.m6_pick.routines()
    by_key = {(r['bank'], r['start']): r for r in routs}
    by_name = {r['name']: r for r in routs}
    only = set(a.only.split(',')) if a.only else None
    files = sorted(f for f in os.listdir(m6_test.PRIVATE) if f.endswith('.c'))
    tasks = []
    bad = []
    for f in files:
        name = f[:-2]
        if only and name not in only:
            continue
        p = os.path.join(m6_test.PRIVATE, f)
        first = open(p, encoding='utf-8').readline()
        head = re.match(r'/\* \S+: bank (\d) \$([0-9A-F]{4})', first)
        r = by_key.get((int(head.group(1)), int(head.group(2), 16))) if head else by_name.get(name)
        if r is None:
            print('%-24s no such routine in btdd.meta' % name)
            bad.append(name)
            continue
        tasks.append((name, p, r, 'RANDOM-ONLY' in first))

    # Pre-warm shared caches on main thread before parallel execution
    m6_test.ram_lines()
    m6_test._base_objs()
    m6_prompt.rom_bank(0)

    def check_one(item):
        name, p, r, is_rnd = item
        info, _, _, outs = m6_prompt.routine_meta(r['bank'], r['start'])
        work = os.path.join(m6_test.M6, 'work', 'recheck', 'b%d_%04x' % (r['bank'], r['start']))
        has_corpus = bool(m6_test.corpus_files(r['bank'], r['start']))
        rnd = (not has_corpus)
        fuzz = max(a.fuzz, 2000) if rnd else a.fuzz
        rc, msg = m6_test.run_test(r['bank'], r['start'], p, outs or '-', work=work,
                                   fuzz=fuzz, callees=info.get('callees'), random_only=rnd)
        return name, rc, msg

    checked = len(tasks) + len(bad)
    if a.jobs <= 1:
        results = (check_one(t) for t in tasks)
    else:
        ex = cf.ThreadPoolExecutor(max_workers=a.jobs)
        results = ex.map(check_one, tasks)
    for name, rc, msg in results:
        print('%-24s %s' % (name, msg.splitlines()[0][:110] if msg else rc), flush=True)
        if rc != 0:
            bad.append(name)
    if a.jobs > 1:
        ex.shutdown()
    print('\n%d checked, %d failed%s' % (checked, len(bad), (': ' + ' '.join(bad)) if bad else ''))
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
