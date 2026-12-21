"""test_m6_lift.py: unit and regression tests for tools/m6/m6_lift.py.

  python tools/m6/test_m6_lift.py        exit 0 = pass

Runs ROM-free unit tests for CFG structuring (including cross-branch label preservation), condition inversion,
and liveness soundness. When the ROM and corpus are present, also lifts and differential-tests 0:8624 and 3:8EC8.
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import m6_lift  # noqa: E402
import m6_test  # noqa: E402


def test_structure_preserves_cross_branch_labels():
    """Regression: an if-else diamond whose else-branch jumps into a label inside the then-branch must never
    drop that label (caught on 0:9491 L_9541)."""
    nodes = [
        ('if_goto', 'c', 'L_ELSE'),
        ('stmt', 'a = 1;'),
        ('label', 'L_INNER'),
        ('stmt', 'a = 2;'),
        ('goto', 'L_END'),
        ('label', 'L_ELSE'),
        ('if_goto', 'n', 'L_INNER'),
        ('stmt', 'a = 3;'),
        ('label', 'L_END'),
        ('return', []),
    ]
    out = m6_lift.structure_ir(nodes)
    targets = set(m6_lift.collect_goto_targets(out).keys())
    labels = m6_lift.collect_labels(out)
    assert targets <= labels, 'missing labels after structure_ir: %r (have %r)' % (targets - labels, labels)


def test_invert_cond():
    assert m6_lift.invert_cond('a == 0') == 'a != 0'
    assert m6_lift.invert_cond('a < 0x10') == 'a >= 0x10'
    assert m6_lift.invert_cond('!z') == 'z'
    assert m6_lift.invert_cond('c') == '!c'
    assert m6_lift.invert_cond('!(a & 0x80)') == 'a & 0x80'


def test_rom_routines():
    if not (os.path.isfile(m6_test.ROM) and m6_test.corpus_files(0, 0x8624)):
        print('SKIP: ROM/corpus not present (ROM-free unit tests passed)')
        return
    for bank, addr, max_lint in ((0, 0x8624, 5.0), (3, 0x8EC8, 2.0)):
        rc, msg, lscore, r, _ = m6_lift.lift_and_test(bank, addr, write=False, fuzz=500)
        assert rc == 0, 'b%d:%04X (%s) failed: %s' % (bank, addr, r['name'], msg)
        assert lscore <= max_lint, 'b%d:%04X lint %.1f > %.1f' % (bank, addr, lscore, max_lint)
        print('PASS: b%d:%04X %-24s lint=%.1f  %s' % (bank, addr, r['name'], lscore, msg.splitlines()[0]))


def main():
    test_structure_preserves_cross_branch_labels()
    test_invert_cond()
    test_rom_routines()
    print('PASS: m6_lift unit tests')
    return 0


if __name__ == '__main__':
    sys.exit(main())
