"""m6_status.py: compact M6 -> M15 progress dashboard (coverage by bank & kind, remaining breakdown, lint summary).

  python tools/m6/m6_status.py [--lint] [--remaining]
"""
import argparse
import collections
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import m6_lint  # noqa: E402
import m6_pick  # noqa: E402
import m6_prompt  # noqa: E402
import m6_test  # noqa: E402


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--lint', action='store_true', help='also compute m6_lint score summary across passing files')
    ap.add_argument('--remaining', action='store_true', help='list remaining classifiable routines')
    a = ap.parse_args()

    passing = m6_test.passing_keys()
    routs = m6_pick.routines()
    by_bank_tot = collections.Counter()
    by_bank_pass = collections.Counter()
    by_kind_tot = collections.Counter()
    by_kind_pass = collections.Counter()
    non_m6 = collections.Counter()
    rem = []

    for r in routs:
        key = (r['bank'], r['start'])
        ok, kind, _, why = m6_pick.classify(m6_prompt.rom_bank(r['bank']), r)
        if not ok:
            non_m6[why] += 1
            continue
        by_bank_tot[r['bank']] += 1
        by_kind_tot[kind] += 1
        if key in passing:
            by_bank_pass[r['bank']] += 1
            by_kind_pass[kind] += 1
        else:
            rem.append((r['bank'], r['start'], r['name'], kind, r['end'] - r['start'] + 1))

    tot_ok = sum(by_bank_tot.values())
    tot_pass = sum(by_bank_pass.values())
    print('M6 -> M15 Progress: %d / %d classifiable routines passing (%.1f%%), %d remaining' % (
        tot_pass, tot_ok, 100.0 * tot_pass / max(tot_ok, 1), tot_ok - tot_pass))
    print('Runtime/system routines (non-M6): %d (%s)' % (
        sum(non_m6.values()), ', '.join('%s=%d' % kv for kv in non_m6.most_common())))

    print('\nBy bank:')
    for b in sorted(by_bank_tot):
        p, t = by_bank_pass[b], by_bank_tot[b]
        print('  bank %d: %4d / %4d  (%5.1f%%)  remaining %d' % (b, p, t, 100.0 * p / max(t, 1), t - p))

    print('\nBy kind:')
    for k in m6_pick.KIND_ORDER:
        t = by_kind_tot.get(k, 0)
        if not t:
            continue
        p = by_kind_pass.get(k, 0)
        print('  %-10s: %4d / %4d  (%5.1f%%)  remaining %d' % (k, p, t, 100.0 * p / t, t - p))

    if a.lint and os.path.isdir(m6_test.PRIVATE):
        info = m6_lint.routine_info()
        scores = []
        for fn in sorted(os.listdir(m6_test.PRIVATE)):
            if not fn.endswith('.c'):
                continue
            p = os.path.join(m6_test.PRIVATE, fn)
            key = m6_test._header_key(p)
            if not key or key not in info:
                continue
            name, bank, addr, insns, mem = info[key]
            outs, _ = m6_prompt.caller_outputs(bank, addr, mem)
            sc = m6_lint.score(p, outs)
            scores.append((m6_lint.total(sc, insns), name, bank, addr, insns, sc))
        scores.sort(key=lambda x: -x[0])
        if scores:
            vals = [x[0] for x in scores]
            vals_s = sorted(vals)
            med = vals_s[len(vals_s) // 2]
            print('\nLint across %d passing files: mean %.1f, median %.1f, <=5: %d (%.0f%%), <=15: %d (%.0f%%)' % (
                len(scores), sum(vals) / len(vals), med,
                sum(1 for v in vals if v <= 5.0), 100.0 * sum(1 for v in vals if v <= 5.0) / len(vals),
                sum(1 for v in vals if v <= 15.0), 100.0 * sum(1 for v in vals if v <= 15.0) / len(vals)))
            print('Top 10 highest-lint routines:')
            for tot, name, bank, addr, insns, sc in scores[:10]:
                print('  %5.1f  b%d:%04X %-34s insns=%3d raw=%d goto=%d flag=%d lines=%d' % (
                    tot, bank, addr, name, insns, sc['named_raw'], sc['goto'], sc['flag_noise'], sc['lines']))

    if a.remaining and rem:
        print('\nRemaining classifiable routines (%d):' % len(rem))
        for b, addr, name, kind, sz in rem:
            print('  b%d:%04X %-36s %-8s %4dB' % (b, addr, name, kind, sz))


if __name__ == '__main__':
    main()
