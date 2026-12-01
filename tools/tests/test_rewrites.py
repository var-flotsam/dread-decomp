"""tools/dread/rewrites.py: each rewrite permute.py tries, on made-up C++. No compiler and no game data."""
import unittest

from tools.tests import _path  # noqa: F401
from dread import rewrites as rw


def body(text: str) -> tuple[list[str], int, int]:
    lines = text.strip("\n").split("\n")
    return lines, 1, len(lines) - 2


def results(kind: str, text: str) -> list[str]:
    lines, lo, hi = body(text)
    return ["\n".join(out[lo:len(out) - 1]) for out in rw.ALL[kind](lines, lo, hi)]


def one_line(kind: str, line: str) -> list[str]:
    return [r.strip() for r in results(kind, f"void f() {{\n    {line}\n}}")]


class Operands(unittest.TestCase):
    def test_a_binary_operator_is_spaced_and_a_unary_one_is_not(self):
        toks = rw.tokens("x = *p * -q;")
        self.assertEqual([t.text for t in toks if rw.binop(t)], ["*"])
        self.assertEqual([t.text for t in rw.tokens("Foo<T> a = b < c;") if rw.binop(t)], ["<"])

    def test_operands_reach_over_calls_groups_and_tighter_operators(self):
        line = "return f(a, b) + (c - d) * e[2] == g->h;"
        toks = rw.tokens(line)
        k = next(i for i, t in enumerate(toks) if t.text == "+")
        a, b = rw.left_operand(toks, k), rw.right_operand(toks, k)
        self.assertEqual(line[toks[a].start:toks[k - 1].end], "f(a, b)")
        self.assertEqual(line[toks[k + 1].start:toks[b].end], "(c - d) * e[2]")


class Expressions(unittest.TestCase):
    def test_commute(self):
        self.assertEqual(one_line("commute", "x = f(a) + b->c;"), ["x = b->c + f(a);"])
        self.assertEqual(one_line("commute", "y = s * v.x + 1.0f;"), ["y = v.x * s + 1.0f;", "y = 1.0f + s * v.x;"])
        # a chain of one precedence on the left keeps its order in parentheses
        self.assertIn("z = c + (a - b);", one_line("commute", "z = a - b + c;"))
        self.assertEqual(one_line("commute", "if (owner == data) {"), ["if (data == owner) {"])

    def test_compare_turns_the_comparison_round(self):
        self.assertEqual(one_line("compare", "if (a->n < Count(b)) {"), ["if (Count(b) > a->n) {"])

    def test_bound_moves_a_constant_by_one(self):
        self.assertEqual(one_line("bound", "if (kind < 5) {"), ["if (kind <= 4) {"])
        self.assertEqual(one_line("bound", "if (kind >= 0x10u) {"), ["if (kind > 0xfu) {"])
        self.assertEqual(one_line("bound", "if (3 > kind) {"), ["if (2 >= kind) {"])
        self.assertEqual(one_line("bound", "if (kind < 0) {"), [])          # would need -1: not written so
        self.assertEqual(one_line("bound", "if (t > 1.0f) {"), [])           # not an integer

    def test_negate(self):
        self.assertEqual(one_line("negate", "if (!Ready(x)) {"), ["if (Ready(x) == 0) {", "if (Ready(x) ^ 1) {"])
        self.assertEqual(one_line("negate", "y = !a && b;"), ["y = a == 0 && b;", "y = a ^ 1 && b;"])
        self.assertEqual(one_line("negate", "y = !a + b;"), ["y = (a == 0) + b;", "y = (a ^ 1) + b;"])
        self.assertEqual(one_line("negate", "y = f(x) == 0;"), ["y = !f(x);"])
        self.assertEqual(one_line("negate", "y = (a & b) ^ 1;"), ["y = !(a & b);"])

    def test_mulsub(self):
        self.assertEqual(one_line("mulsub", "r = a - b * c;"), ["r = a + b * -c;"])
        self.assertEqual(one_line("mulsub", "r = a + b * -c;"), ["r = a - b * c;"])
        self.assertEqual(one_line("mulsub", "r = a - b * (m - n);"), ["r = a + b * (n - m);"])
        self.assertEqual(one_line("mulsub", "r = a - b * 12;"), ["r = a + b * -12;"])

    def test_tests_exchange_two_tests_that_call_nothing(self):
        self.assertEqual(one_line("tests", "if (a->x && !b) {"), ["if (!b && a->x) {"])
        self.assertEqual(one_line("tests", "if (Ready() && b) {"), [])
        self.assertEqual(one_line("tests", "if ((u32)a || b) {"), ["if (b || (u32)a) {"])

    def test_compound(self):
        self.assertEqual(one_line("compound", "value |= self->mask;"),
                         ["value = value | self->mask;", "value = self->mask | value;"])
        self.assertEqual(one_line("compound", "n -= a + b;"), ["n = n - (a + b);"])
        self.assertEqual(one_line("compound", "v = m & v;"), ["v &= m;"])
        self.assertEqual(one_line("compound", "v = v - a * b;"), ["v -= a * b;"])
        self.assertEqual(one_line("compound", "v = v - a + b;"), [])          # (v - a) + b is not v -= a + b

    def test_retype(self):
        self.assertEqual(one_line("retype", "bool hit = Test(a);"),
                         ["u32 hit = Test(a);", "s32 hit = Test(a);", "u8 hit = Test(a);"])
        self.assertEqual(one_line("retype", "const u64 n = 4;"), ["const u32 n = 4;", "const s64 n = 4;"])


CHAIN = """
void f(Obj* self) {
    if (self->kind == 1) {
        A();
    } else if (self->kind == 2 || self->kind == 3) {
        B();
    } else {
        C();
    }
}"""

SWITCH = """
void f(Obj* self) {
    switch (self->kind) {
    case 1:
        A();
        break;
    case 2:
    case 3: {
        u32 n = B();
        D(n);
        break;
    }
    default:
        C();
        return;
    }
}"""


class Statements(unittest.TestCase):
    def test_a_statement_s_extent(self):
        lines = ["void f() {", "    if (a)", "        return;", "    else", "        b();", "    for (;;) {",
                 "        g();", "    }", "    h(1,", "      2);", "}"]
        self.assertEqual(rw.stmt_end(lines, 1, 9), 4)
        self.assertEqual(rw.stmt_end(lines, 5, 9), 7)
        self.assertEqual(rw.stmt_end(lines, 8, 9), 9)
        self.assertIsNone(rw.stmt_end(lines, 3, 9))  # an else does not start a statement

    def test_stmts_exchanges_an_if_and_its_neighbour(self):
        text = "void f() {\n    if (!owner)\n        return;\n    if (charged) {\n        g();\n    }\n}"
        self.assertEqual(results("stmts", text), ["    if (charged) {\n        g();\n    }\n    if (!owner)\n        return;"])
        self.assertEqual(results("stmts", "void f() {\n    a();\n    b();\n}"), [])  # permute.py's swap does those

    def test_arms_exchanges_two_arms_on_distinct_values(self):
        out = results("arms", CHAIN)
        self.assertEqual(len(out), 1)
        self.assertTrue(out[0].startswith("    if (self->kind == 2 || self->kind == 3) {\n        B();\n"
                                          "    } else if (self->kind == 1) {"))
        # not when the conditions might both hold
        self.assertEqual(results("arms", CHAIN.replace("self->kind == 1", "self->flag")), [])

    def test_arms_exchanges_two_case_groups_that_each_jump(self):
        out = results("arms", SWITCH)
        self.assertEqual(len(out), 2)
        self.assertTrue(out[0].startswith("    switch (self->kind) {\n    case 2:\n    case 3: {"))
        self.assertIn("    default:\n        C();\n        return;\n    case 2:", out[1])

    def test_a_chain_becomes_a_switch_and_back(self):
        out = results("switch", CHAIN)
        self.assertEqual(out, ["    switch (self->kind) {\n    case 1:\n        A();\n        break;\n    case 2:\n"
                               "    case 3:\n        B();\n        break;\n    default:\n        C();\n"
                               "        break;\n    }"])
        back = results("switch", "void f(Obj* self) {\n" + out[0] + "\n}")
        self.assertEqual(back, [CHAIN.strip("\n").split("\n", 1)[1].rsplit("\n", 1)[0]])

    def test_a_switch_with_a_declaration_in_a_group_becomes_a_chain(self):
        out = results("switch", SWITCH)
        self.assertEqual(out, ["    if (self->kind == 1) {\n        A();\n    } else if (self->kind == 2 || "
                               "self->kind == 3) {\n        u32 n = B();\n        D(n);\n    } else {\n        C();\n"
                               "        return;\n    }"])

    def test_no_switch_where_a_break_would_change_its_target(self):
        loop = "void f() {\n    if (k == 1) {\n        break;\n    } else if (k == 2) {\n        g();\n    }\n}"
        self.assertEqual(results("switch", loop), [])

    def test_invert(self):
        text = "void f() {\n    if (a < b) {\n        A();\n    } else {\n        B();\n    }\n}"
        self.assertEqual(results("invert", text), ["    if (a >= b) {\n        B();\n    } else {\n        A();\n    }",
                                                   "    if (!(a < b)) {\n        B();\n    } else {\n        A();\n    }"])
        self.assertEqual(rw.negated("!(x && y)"), ["x && y", "!(!(x && y))"])
        self.assertEqual(rw.negated("Ready(x)"), ["!Ready(x)", "!(Ready(x))"])

    def test_temp_puts_a_local_used_once_in_place(self):
        text = "void f(Obj* o) {\n    u32 n = o->a + 1;\n    g(n);\n}"
        self.assertIn("    g((o->a + 1));", results("temp", text))

    def test_temp_gives_a_call_a_local(self):
        out = results("temp", "void f(Obj* o) {\n    x = Count(o) + o->b;\n}")
        self.assertIn("    auto tmp = Count(o);\n    x = tmp + o->b;", out)
        self.assertIn("    auto b = o->b;\n    x = Count(o) + b;", out)    # named for the member it reads
        # a name already taken is not reused, however many are
        out = results("temp", "void f(Obj* tmp, Obj* tmp1, u32 b) {\n    x = Count(tmp) + tmp1->b + b;\n}")
        self.assertIn("    auto tmp2 = Count(tmp);\n    x = tmp2 + tmp1->b + b;", out)
        self.assertIn("    auto tmp2 = tmp1->b;\n    x = Count(tmp) + tmp2 + b;", out)


class Helpers(unittest.TestCase):
    def test_the_inline_helpers_a_body_calls(self):
        lines = ["inline void Set(u32& w, u32 b) {", "    w = w | b;", "}", "static inline u32 Get(u32 x) {",
                 "    return Twice(x);", "}", "inline u32 Twice(u32 x) {", "    return x + x;", "}",
                 "void fn_7100000100(u32& w) {", "    Set(w, Get(1));", "}"]
        self.assertEqual(sorted(rw.helper_spans(lines, (10, 10))), [(1, 1), (4, 4), (7, 7)])


if __name__ == "__main__":
    unittest.main()
