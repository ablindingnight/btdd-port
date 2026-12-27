"""Unit tests for tools/m6/m6_clean.py semantic soundness (Codex P1.9 regression suite)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import m6_clean  # noqa: E402


def check(cond, msg):
    if cond:
        print(f"ok  : {msg}")
    else:
        print(f"FAIL: {msg}")
        sys.exit(1)


def main():
    # Case 1: Declaration initializer side effect (`t++`) must NOT allow deleting `m->a = t;`
    src1 = (
        "void f(M6 *m) {\n"
        "    uint8_t t = m->a;\n"
        "    uint8_t u = t++;\n"
        "    m->a = t;\n"
        "    m->x = u;\n"
        "}\n"
    )
    out1, _ = m6_clean.clean_text(src1, {})
    check("m->a = t;" in out1, "preserves m->a = t after uint8_t u = t++ side effect")

    # Case 2: Spaced `m -> a` read must NOT allow deleting preceding `m->a = 2;`
    src2 = (
        "void f(M6 *m) {\n"
        "    m->a = 2;\n"
        "    uint8_t x = m -> a;\n"
        "    m->a = 4;\n"
        "    m->x = x;\n"
        "}\n"
    )
    out2, _ = m6_clean.clean_text(src2, {})
    check("m->a = 2;" in out2, "preserves m->a = 2 before spaced m -> a read")

    # Case 3: Multi-line unbraced `if (x &&\n y)` must NOT delete its body or change control flow
    src3 = (
        "void f(M6 *m, int x, int y) {\n"
        "    if (x &&\n"
        "        y)\n"
        "        m->a = 2;\n"
        "    m->a = 3;\n"
        "}\n"
    )
    out3, _ = m6_clean.clean_text(src3, {})
    check("m->a = 2;" in out3 and "m->a = 3;" in out3, "preserves multi-line unbraced if body and following store")

    # Case 4: Compound shift assignment `(x <<= 1)` inside RHS must NOT be treated as side-effect-free
    src4 = (
        "void f(M6 *m, uint8_t x) {\n"
        "    m->c = (x <<= 1);\n"
        "    m->c = 0;\n"
        "    m->x = x;\n"
        "}\n"
    )
    out4, _ = m6_clean.clean_text(src4, {})
    check("x <<= 1" in out4, "preserves shift-assign side effect (x <<= 1) before m->c overwrite")

    # Case 5 (Codex Round-2 counterexample): parenthesized lvalue `(t)++` must NOT delete `m->a = t;`
    src5 = (
        "void f(M6 *m) {\n"
        "    uint8_t t = m->a;\n"
        "    (t)++;\n"
        "    m->a = t;\n"
        "}\n"
    )
    out5, _ = m6_clean.clean_text(src5, {})
    check("m->a = t;" in out5, "preserves m->a = t after parenthesized (t)++")

    # Case 6: prefix parenthesized `++(t)` and declaration initializer `uint8_t u = (t)++;`
    src6 = (
        "void f(M6 *m) {\n"
        "    uint8_t t = m->a;\n"
        "    uint8_t u = ++(t);\n"
        "    m->a = t;\n"
        "    m->x = u;\n"
        "}\n"
    )
    out6, _ = m6_clean.clean_text(src6, {})
    check("m->a = t;" in out6, "preserves m->a = t after uint8_t u = ++(t)")

    # Case 7: parenthesized field write `(m->a) = 5;` invalidates `same_as['a']`
    src7 = (
        "void f(M6 *m) {\n"
        "    uint8_t t = m->a;\n"
        "    (m->a) = 5;\n"
        "    m->a = t;\n"
        "}\n"
    )
    out7, _ = m6_clean.clean_text(src7, {})
    check("m->a = t;" in out7, "preserves m->a = t after parenthesized (m->a) = 5")

    # Case 8: multi-line unbraced if body writing a write-only local must NOT be deleted by prune_write_only_locals
    src8 = (
        "void f(M6 *m, int x, int y) {\n"
        "    uint8_t dead;\n"
        "    if (x &&\n"
        "        y)\n"
        "        dead = 1;\n"
        "    m->a = 3;\n"
        "}\n"
    )
    out8, _ = m6_clean.clean_text(src8, {})
    check("dead = 1;" in out8 and "m->a = 3;" in out8,
          "prune_write_only_locals preserves multi-line unbraced if body")

    # Case 9: parenthesized address-of `&(c)` must prevent dead local flag elimination on `c`
    src9 = (
        "void f(M6 *m) {\n"
        "    uint8_t c;\n"
        "    uint8_t *p = &(c);\n"
        "    c = 1;\n"
        "    m->a = *p;\n"
        "    c = 0;\n"
        "}\n"
    )
    out9, _ = m6_clean.clean_text(src9, {})
    check("c = 1;" in out9 and "c = 0;" in out9, "preserves local flag stores when address taken via &(c)")

    # Case 10 (Codex Round-3 counterexample): escaped local modified via pointer `*p = 5;`
    src10 = (
        "void f(M6 *m) {\n"
        "    uint8_t t;\n"
        "    uint8_t *p = &t;\n"
        "    t = m->a;\n"
        "    *p = 5;\n"
        "    m->a = t;\n"
        "}\n"
    )
    out10, _ = m6_clean.clean_text(src10, {})
    check("m->a = t;" in out10, "preserves m->a = t when t escaped via uint8_t *p = &t; *p = 5")

    # Case 11: escaped local via parenthesized `&(t)` + subscript write `p[0] = 5;`
    src11 = (
        "void f(M6 *m) {\n"
        "    uint8_t t = m->a;\n"
        "    uint8_t *p = &(t);\n"
        "    p[0] = 5;\n"
        "    m->a = t;\n"
        "}\n"
    )
    out11, _ = m6_clean.clean_text(src11, {})
    check("m->a = t;" in out11, "preserves m->a = t when modified via p[0] = 5")

    # Case 12: indirect dereference write `*(p) = 5;` clears tracked aliases even without visible `&t`
    src12 = (
        "void f(M6 *m, uint8_t *p) {\n"
        "    uint8_t t = m->a;\n"
        "    *(p) = 5;\n"
        "    m->a = t;\n"
        "}\n"
    )
    out12, _ = m6_clean.clean_text(src12, {})
    check("m->a = t;" in out12, "preserves m->a = t across indirect *(p) = 5 write")

    # Positive sanity: genuinely dead straight-line store is still cleaned
    src13 = (
        "void f(M6 *m) {\n"
        "    m->c = 1;\n"
        "    m->c = 0;\n"
        "}\n"
    )
    out13, _ = m6_clean.clean_text(src13, {})
    check("m->c = 1;" not in out13 and "m->c = 0;" in out13, "still eliminates genuinely dead pure store")

    # Case 14 (Carbon P0.3): `x>c` comparison without spaces must recognize `c` as read (not `->c`)
    src14 = (
        "void f(M6 *m, uint8_t x) {\n"
        "    uint8_t c;\n"
        "    c = 1;\n"
        "    if (x>c) m->a = 2;\n"
        "    c = 0;\n"
        "}\n"
    )
    out14, _ = m6_clean.clean_text(src14, {})
    check("c = 1;" in out14, "preserves `c = 1;` when read via `x>c` without spaces")

    # Case 15 (Carbon P0.3): `val>>shift` without spaces must keep `shift` live in prune_write_only_locals
    src15 = (
        "void f(M6 *m, uint8_t val) {\n"
        "    uint8_t shift = 2;\n"
        "    m->a = (uint8_t)(val>>shift);\n"
        "}\n"
    )
    out15, _ = m6_clean.clean_text(src15, {})
    check("shift = 2" in out15, "preserves `shift` when read via `val>>shift` without spaces")

    # Case 16 (Carbon P0.3): spaced `m ->v` read must block eliminate_dead_flag_passthroughs
    src16 = (
        "void f(M6 *m) {\n"
        "    m->v = 1;\n"
        "    m->a = m ->v;\n"
        "}\n"
    )
    out16, _ = m6_clean.eliminate_dead_flag_passthroughs(src16, bank=0, callee_reads={}, dead_exit_flags={'v'})
    check("m->v = 1;" in out16, "preserves `m->v = 1;` when read via spaced `m ->v`")

    print("test_m6_clean: PASS")


if __name__ == "__main__":
    main()
