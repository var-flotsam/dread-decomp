"""The two proofs (tools/dread/renaming.py's walk, tools/dread/symbolic.py) on pairs that are not equivalent, with
their equivalent controls, and the callee facts and bound they take from tools/abi_facts.py (the second review,
2026-12-08/09: R2-1, operand roles capstone 5.0.7 gets wrong; R2-21, the proofs compared a call's registers by an
estimate of what the callee reads). No game data: each function is a few instruction words written here, the callee
facts are the real AbiFacts over a fake original (as test_abi_facts.py drives them), and the registers of a call are
tools/equiv_test.py's call_reads.

Before the fix every NON-EQUIVALENT pair below was returned "proved" by at least one proof. The COST pairs are the
price of the bound: whether they are equivalent depends on what an unseen callee reads, which is not known, so they
are refused; each is proved when the callee's estimate is taken instead (as before rules 13). Skipped when capstone
is not installed; the hosted build job has it (pinned, tools/dread/capstone_pin.py).
"""

import contextlib
import struct
import types
import unittest

from tools.tests import _path  # noqa: F401

try:
    import abi_facts
    import equiv_test
    from dread import renaming, symbolic
except ImportError:  # capstone missing
    abi_facts = None

RET = 0xD65F03C0
CALLER, CALLEE, WRAPPER, SECOND, IMPORT = 0x1000, 0x2000, 0x3000, 0x4000, 0x9000
# A wrapper that makes a virtual call: ldr x8, [x0]; ldr x8, [x8, #16]; br x8 (it passes x1-x7 on untouched)
WRAP = [0xF9400008, 0xF9400908, 0xD61F0100]


def mov(d: int, m: int) -> int:
    return 0xAA0003E0 | m << 16 | d          # mov x<d>, x<m>


def ldr(t: int, n: int, imm: int) -> int:
    return 0xF9400000 | (imm // 8) << 10 | n << 5 | t   # ldr x<t>, [x<n>, #imm]


def str_(t: int, n: int, imm: int) -> int:
    return 0xF9000000 | (imm // 8) << 10 | n << 5 | t   # str x<t>, [x<n>, #imm]


def ldr_w(t: int, n: int, imm: int) -> int:
    return 0xB9400000 | (imm // 4) << 10 | n << 5 | t


def str_w(t: int, n: int, imm: int) -> int:
    return 0xB9000000 | (imm // 4) << 10 | n << 5 | t


def ldr_s(t: int, n: int, imm: int) -> int:
    return 0xBD400000 | (imm // 4) << 10 | n << 5 | t


def str_s(t: int, n: int, imm: int) -> int:
    return 0xBD000000 | (imm // 4) << 10 | n << 5 | t


def cbz(t: int, off: int) -> int:
    return 0xB4000000 | ((off >> 2) & 0x7FFFF) << 5 | t


def b(target: int):
    return lambda at: 0x14000000 | (((target - at) >> 2) & 0x3FFFFFF)


def bl(target: int):
    return lambda at: 0x94000000 | (((target - at) >> 2) & 0x3FFFFFF)


def b_cond(cond: int, target: int):
    return lambda at: 0x54000000 | (((target - at) >> 2) & 0x7FFFF) << 5 | cond


HI, HS, NE = 8, 2, 1


def code(at: int, words) -> bytes:
    return b"".join(struct.pack("<I", w(at + 4 * i) if callable(w) else w) for i, w in enumerate(words))


class FakeOriginal:
    def __init__(self, functions: dict, imports: dict):
        self.code, self.imports = functions, imports
        self.sizes = {a: len(c) for a, c in functions.items()}

    def function(self, address: int) -> bytes:
        return self.code[address]

    def plt_import(self, address: int):
        return self.imports.get(address)


def regs(keys) -> frozenset:
    return frozenset(("x", k) if k < 100 else ("v", k - 100) for k in keys if k < 9 or 100 <= k < 108)


def facts(orig_words, others=None, imports=None, callers=None):
    """(the fake original, its AbiFacts) of a caller at CALLER and the other functions given."""
    funcs = {CALLER: code(CALLER, orig_words)}
    for a, ws in (others or {}).items():
        funcs[a] = code(a, ws)
    for a in imports or {}:
        funcs.setdefault(a, code(a, [RET]))
    af = abi_facts.AbiFacts(FakeOriginal(funcs, imports or {}), rows={},
                            graph=types.SimpleNamespace(callers=callers or {}))
    return funcs, af


@contextlib.contextmanager
def estimate():
    """The proofs as before rules 13: a callee's registers by the facts' estimate, not their bound."""
    saved = equiv_test.arg_bound
    equiv_test.arg_bound = lambda f: f.args
    try:
        yield
    finally:
        equiv_test.arg_bound = saved


def judge(orig_words, ours_words, others=None, imports=None, callers=None, args=None) -> tuple[bool, bool]:
    """(walk proved, symbolic proved) of ours against orig at CALLER. `args`: the function's own argument keys
    (default: its facts' bound)."""
    funcs, af = facts(orig_words, others, imports, callers)
    orig, ours = funcs[CALLER], code(CALLER, ours_words)
    ctx = types.SimpleNamespace(af=af)
    own = regs(args) if args is not None else regs(equiv_test.arg_bound(af.facts(CALLER)))

    def call_args(off):
        return equiv_test.call_reads(ctx, orig, CALLER, off)

    walk = renaming.prove(orig, ours, set(), None, own, call_args, base=CALLER)
    sym = symbolic.prove(orig, ours, CALLER, None, own, call_args)
    return walk[0], sym[0]


REFUSED, PROVED = (False, False), (True, True)
# (name, original, ours, keyword arguments of judge, (walk, symbolic) expected)
# R2-1 (a): `adds w<d>, w<n>, #imm`, whose write capstone 5.0.7 misses. x0 is no argument (junk at the entry).
R2_1 = [
    ("(a) adds: ours returns x5", [0x31000420, mov(2, 5), RET], [0x31000420, mov(0, 5), RET], {"args": {1, 5}},
     REFUSED),
    ("(a) control, add without flags", [0x11000420, mov(2, 5), RET], [0x11000420, mov(0, 5), RET], {"args": {1, 5}},
     REFUSED),
    ("(a) control, 64-bit adds", [0xB1000420, mov(2, 5), RET], [0xB1000420, mov(0, 5), RET], {"args": {1, 5}},
     REFUSED),
    ("(a) control EQUIVALENT, scratch x2 -> x3", [0x31000420, mov(2, 5), RET], [0x31000420, mov(3, 5), RET],
     {"args": {1, 5}}, PROVED),
    # (b) structure loads: the third list register's write missed. v3 is no argument. Ours returns v4 in v3.
    ("(b) ld3 post-index by an immediate", [0x4CDF4001, 0x4EA41C85, RET], [0x4CDF4001, 0x4EA41C83, RET],
     {"args": {0, 2, 104}}, REFUSED),
    ("(b) ld3r post-index by an immediate", [0x4DDFE001, 0x4EA41C85, RET], [0x4DDFE001, 0x4EA41C83, RET],
     {"args": {0, 2, 104}}, REFUSED),
    ("(b) ld1 of three registers, post-index", [0x4CDF6001, 0x4EA41C85, RET], [0x4CDF6001, 0x4EA41C83, RET],
     {"args": {0, 2, 104}}, REFUSED),
    ("(b) ld3 post-index by x2", [0x4CC24001, 0x4EA41C85, RET], [0x4CC24001, 0x4EA41C83, RET],
     {"args": {0, 2, 104}}, REFUSED),
    ("(b) control, ld3 with no offset", [0x4C404001, 0x4EA41C85, RET], [0x4C404001, 0x4EA41C83, RET],
     {"args": {0, 104}}, REFUSED),
    ("(b) control EQUIVALENT, scratch v5 -> v6 (the symbolic proof refuses the loads)",
     [0x4CDF4001, 0x4EA41C85, RET], [0x4CDF4001, 0x4EA41C86, RET], {"args": {0, 104}}, (True, False)),
    # (c) the callee reads v1 only by an element move capstone reports no access for: v1 left out of its facts.
    ("(c) callee umov w0, v1.h[0]", [0x4EA01C01, b(CALLEE)], [0x4EA01C02, b(CALLEE)],
     {"others": {CALLEE: [0x0E023C20, RET]}}, REFUSED),
    ("(c) callee smov w0, v1.h[0]", [0x4EA01C01, b(CALLEE)], [0x4EA01C02, b(CALLEE)],
     {"others": {CALLEE: [0x0E022C20, RET]}}, REFUSED),
    ("(c) control, callee umov w0, v1.b[0]", [0x4EA01C01, b(CALLEE)], [0x4EA01C02, b(CALLEE)],
     {"others": {CALLEE: [0x0E013C20, RET]}}, REFUSED),
    ("(c) control EQUIVALENT, scratch v5 -> v6", [0x4EA01C05, 0x4EA51CA1, b(CALLEE)],
     [0x4EA01C06, 0x4EA61CC1, b(CALLEE)], {"others": {CALLEE: [0x0E023C20, RET]}}, PROVED),
    # (d) a caller sets x1 by `adds` before a forwarding wrapper: the wrapper's evidence missed the write.
    ("(d) adds w1 against adds w2 before the wrapper", [0x31000401, b(WRAPPER)], [0x31000402, b(WRAPPER)],
     {"others": {WRAPPER: WRAP}, "callers": {WRAPPER: [CALLER]}}, REFUSED),
    ("(d) adds w1 kept against overwritten by mov x1, x5", [0x31000401, mov(9, 5), b(WRAPPER)],
     [0x31000401, mov(1, 5), b(WRAPPER)], {"others": {WRAPPER: WRAP}, "callers": {WRAPPER: [CALLER]}}, REFUSED),
    ("(d) control, add without flags", [0x11000401, mov(9, 5), b(WRAPPER)], [0x11000401, mov(1, 5), b(WRAPPER)],
     {"others": {WRAPPER: WRAP}, "callers": {WRAPPER: [CALLER]}}, REFUSED),
    ("(d) control EQUIVALENT, the same code", [0x31000401, b(WRAPPER)], [0x31000401, b(WRAPPER)],
     {"others": {WRAPPER: WRAP}, "callers": {WRAPPER: [CALLER]}}, PROVED),
]

SN = {IMPORT: "snprintf"}
ON_WRAPPER = {"others": {WRAPPER: WRAP}, "callers": {WRAPPER: [CALLER]}}
# R2-21: what the estimate leaves out, no capstone error involved. Ours passes the wrong value in a register the
# callee's estimate does not hold.
R2_21 = [
    ("1: ours overwrites x1 before the wrapper", [mov(9, 0), b(WRAPPER)], [mov(1, 0), b(WRAPPER)], ON_WRAPPER,
     REFUSED),
    ("1 control: a second caller writes x1 in plain sight", [mov(9, 0), b(WRAPPER)], [mov(1, 0), b(WRAPPER)],
     {"others": {WRAPPER: WRAP, SECOND: [0xD28000A1, b(WRAPPER)]}, "callers": {WRAPPER: [CALLER, SECOND]}},
     REFUSED),
    ("2: x1 loaded two blocks before the call, ours overwrites it between",
     [ldr(1, 0, 8), cbz(2, 8), mov(9, 3), b(WRAPPER)], [ldr(1, 0, 8), cbz(2, 8), mov(1, 3), b(WRAPPER)],
     ON_WRAPPER, REFUSED),
    ("3: x1 loaded and stored (a read after the write), ours overwrites it",
     [ldr(1, 0, 8), str_(1, 0, 16), mov(9, 3), b(WRAPPER)], [ldr(1, 0, 8), str_(1, 0, 16), mov(1, 3), b(WRAPPER)],
     ON_WRAPPER, REFUSED),
    ("2/3 control EQUIVALENT, the same code", [ldr(1, 0, 8), str_(1, 0, 16), mov(9, 3), b(WRAPPER)],
     [ldr(1, 0, 8), str_(1, 0, 16), mov(9, 3), b(WRAPPER)], ON_WRAPPER, PROVED),
    ("4: snprintf, two integer fields in the other order", [mov(3, 6), mov(4, 7), b(IMPORT)],
     [mov(4, 6), mov(3, 7), b(IMPORT)], {"imports": SN}, REFUSED),
    ("5: snprintf, the two registers of one ldp exchanged", [0xA94010A3, b(IMPORT)], [0xA9400CA4, b(IMPORT)],
     {"imports": SN}, REFUSED),
    ("6: snprintf, two doubles in the other order", [0x1E604100, 0x1E604121, b(IMPORT)],
     [0x1E604101, 0x1E604120, b(IMPORT)], {"imports": SN}, REFUSED),
    ("4 control: the same swap, a C import the table does not know", [mov(3, 6), mov(4, 7), b(IMPORT)],
     [mov(4, 6), mov(3, 7), b(IMPORT)], {"imports": {IMPORT: "unknown_c_function"}}, REFUSED),
    ("4 control EQUIVALENT: snprintf, scratch x9 -> x10", [mov(9, 6), mov(3, 9), mov(4, 7), b(IMPORT)],
     [mov(10, 6), mov(3, 10), mov(4, 7), b(IMPORT)], {"imports": SN}, PROVED),
]

# What the bound costs: a scratch value in an argument register before a call to the wrapper, in another register
# in ours. Whether ours is equivalent depends on what the virtual callee reads, which nothing here shows: refused,
# and proved under the estimate.
COST = [
    ("scratch x2 -> x3", [ldr(2, 0, 8), str_(2, 0, 16), b(WRAPPER)], [ldr(3, 0, 8), str_(3, 0, 16), b(WRAPPER)]),
    ("scratch x1 -> x4", [ldr(1, 0, 8), str_(1, 0, 16), b(WRAPPER)], [ldr(4, 0, 8), str_(4, 0, 16), b(WRAPPER)]),
    ("scratch x5 -> x6", [ldr(5, 0, 8), str_(5, 0, 16), b(WRAPPER)], [ldr(6, 0, 8), str_(6, 0, 16), b(WRAPPER)]),
    ("scratch x7 -> x6", [ldr(7, 0, 8), str_(7, 0, 16), b(WRAPPER)], [ldr(6, 0, 8), str_(6, 0, 16), b(WRAPPER)]),
    ("scratch w3 -> w4", [ldr_w(3, 0, 8), str_w(3, 0, 16), b(WRAPPER)],
     [ldr_w(4, 0, 8), str_w(4, 0, 16), b(WRAPPER)]),
    ("scratch s1 -> s2", [ldr_s(1, 0, 8), str_s(1, 0, 16), b(WRAPPER)],
     [ldr_s(2, 0, 8), str_s(2, 0, 16), b(WRAPPER)]),
]


@unittest.skipIf(abi_facts is None, "capstone is not installed")
class Pairs(unittest.TestCase):
    def check(self, table):
        for name, orig, ours, kw, want in table:
            with self.subTest(name):
                self.assertEqual(judge(orig, ours, **kw), want)

    def test_r2_1_role_errors_are_refused_and_controls_proved(self):
        self.check(R2_1)

    def test_r2_21_estimate_gaps_are_refused_and_controls_proved(self):
        self.check(R2_21)

    def test_r2_21_pairs_pass_under_the_estimate(self):
        # (what the proofs did before rules 13: each of the six non-equivalent pairs proved by both)
        with estimate():
            for name, orig, ours, kw, _ in R2_21:
                if name[0].isdigit() and "control" not in name:
                    with self.subTest(name):
                        self.assertEqual(judge(orig, ours, **kw), PROVED)

    def test_the_cost_of_the_bound(self):
        for name, orig, ours in COST:
            with self.subTest(name):
                self.assertEqual(judge(orig, ours, **ON_WRAPPER), REFUSED)
                with estimate():
                    self.assertEqual(judge(orig, ours, **ON_WRAPPER), PROVED)

    def test_x8_the_wrapper_writes_first_is_no_cost(self):
        # (the wrapper loads x8 before its call: x8 is not in its bound, and a scratch x8 -> x9 is proved)
        self.assertEqual(judge([ldr(8, 0, 8), str_(8, 0, 16), b(WRAPPER)], [ldr(9, 0, 8), str_(9, 0, 16), b(WRAPPER)],
                               **ON_WRAPPER), PROVED)


@unittest.skipIf(abi_facts is None, "capstone is not installed")
class CalleeFacts(unittest.TestCase):
    """abi_facts' reads (union of capstone and the rule), writes (sure and possible) and bound."""

    def callee(self, *words, callers=None, imports=None):
        _, af = facts([RET], {CALLEE: [*words, RET]}, imports, callers)
        return af.facts(CALLEE)

    def test_reads_capstone_misses_count(self):
        for name, word in (("umov w0, v1.h[0]", 0x0E023C20), ("smov w0, v1.h[0]", 0x0E022C20),
                           ("st1 {v1.16b}, [x0]", 0x4C007001), ("orr v1.4s, #1", 0x4F001421),
                           ("fmov v1.d[1], x0", 0x9EAF0001)):
            with self.subTest(name):
                self.assertIn(101, self.callee(word).args)
        self.assertIn(100, self.callee(0x4E212820).args)   # xtn2 v0.16b, v1.8h keeps v0's lower half

    def test_a_write_capstone_misses_is_possible_not_sure(self):
        x = next(abi_facts.CS.disasm(struct.pack("<I", 0x31000421), 0))   # adds w1, w1, #1
        insn = abi_facts.Insn.of(x)
        self.assertIn(1, insn.may_defs)
        self.assertNotIn(1, insn.defs)

    def test_untouched_counts_a_possible_write(self):
        # (adds w1, w1, #1 then a tail call: x1 no longer holds the entry's value there)
        _, af = facts([0x31000421, b(CALLEE)], {CALLEE: [RET]})
        (_, held), = af.untouched(CALLER).values()
        self.assertNotIn(1, held)
        self.assertIn(2, held)

    def test_the_bound_of_an_indirect_call(self):
        f = self.callee(0xF9400008, 0xD63F0100, callers={CALLEE: [CALLER]})   # ldr x8, [x0]; blr x8
        self.assertEqual(f.args, frozenset({0}))
        self.assertEqual(f.bound, abi_facts.ARGS - {8})   # (x8 is written before the call)

    def test_a_br_after_an_adr_is_a_switch_only_when_its_table_is_read(self):
        # adr x9, #8; br x9: jump_table's guess takes it for a switch; with no table found the bound takes it for
        # an indirect call, which may read every argument register
        f = self.callee(0x10000049, 0xD61F0120, callers={CALLEE: [CALLER]})
        self.assertFalse(f.args & {1, 2, 100})
        self.assertLessEqual({1, 2, 3, 4, 5, 6, 7, 100, 107}, f.bound)

    def test_a_system_call_bounds_every_register(self):
        f = self.callee(0xD4000001)    # svc #0
        self.assertEqual(f.bound, abi_facts.ARGS)

    def test_the_bound_of_a_call_cycle(self):
        # CALLEE reads x1 then calls SECOND, which calls CALLEE again. The call that closes the cycle finds its
        # callee still being computed, without facts (AbiFacts.facts), and the bound takes such a callee to read
        # every argument register: each bound holds every register not written first, the other's reads among
        # them, and the estimate stays smaller
        _, af = facts([RET], {CALLEE: [mov(0, 1), bl(SECOND), RET], SECOND: [mov(0, 2), bl(CALLEE), RET]})
        for a in (CALLEE, SECOND):
            with self.subTest(hex(a)):
                f = af.facts(a)
                self.assertEqual(f.bound - {8}, abi_facts.ARGS - {0, 8})
                self.assertLess(f.args, f.bound)

    def test_variadic_and_by_value_imports_bound_every_register(self):
        _, af = facts([RET], imports={IMPORT: "snprintf"})
        f = af.facts(IMPORT)
        self.assertEqual(f.args, frozenset({0, 1, 2}))
        self.assertEqual(f.bound, abi_facts.ARGS)
        sig = abi_facts.signature_facts
        self.assertEqual(sig("nn::util::Log(char const*, ...)").bound, abi_facts.ARGS)
        self.assertEqual(sig("nn::gfx::Set(nn::util::Float3)").bound, abi_facts.ARGS)    # (a class by value)
        self.assertNotEqual(sig("nn::os::ConvertToTimeSpan(nn::os::Tick)").bound, abi_facts.ARGS)
        self.assertEqual(sig("nn::os::ConvertToTimeSpan(nn::os::Tick)").bound, frozenset({0, 1, 8}))
        self.assertEqual(sig("nn::fs::Read(nn::fs::FileHandle, long, void*, unsigned long)").bound,
                         frozenset({0, 1, 2, 3, 4, 8}))
        # (a lowercase class scope hides `this`: the bound adds the next register)
        lower = sig("std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >"
                    "::append(char const*)")
        self.assertEqual(lower.args, frozenset({0}))
        self.assertEqual(lower.bound, frozenset({0, 1, 8}))
        self.assertTrue(abi_facts.by_value("std::__1::function<void (int*)>"))
        self.assertFalse(abi_facts.by_value("void (*)(void*)"))
        self.assertFalse(abi_facts.by_value("nn::util::Float3 const&"))


@unittest.skipIf(abi_facts is None, "capstone is not installed")
class JumpTables(unittest.TestCase):
    """abi_facts.table_targets: a switch's cases enter the bound's liveness only when its table is read in full,
    its entry count from the bounds check of the load's index in the br's own block; otherwise the br is an
    indirect call (review of #1158, 2026-12-10)."""

    CMP_W0_2, CMP_W0_3, CMP_W1_2, CMP_W8_2 = 0x7100081F, 0x71000C1F, 0x7100083F, 0x7100091F
    MOV_W0_W0, MOV_W8_W0, UXTW_X0_W0 = 0x2A0003E0, 0x2A0003E8, 0xD3407C00   # (uxtw is ubfx x0, x0, #0, #32)
    ZEXT = (MOV_W0_W0,)   # x0 arrives with its upper half unknown: the check bounds x0 once a 32-bit write zeroes it

    LDRB_X0, LDRB_W0_SXTW = 0x3860692B, 0x3860C92B   # ldrb w11, [x9, x0] / ldrb w11, [x9, w0, sxtw]

    def switch(self, check, branch=HI, extra=(), pre=ZEXT, anchor=None, entries=(0, 2, 4), tail=(), load=LDRB_X0):
        """A function at the image's BASE + 0x10000: `pre; check; b.<branch> end; extra; adrp x9, table;
        add x9, x9, #0; adr x10, cases; <load: ldrb w11, [x9, x0]>; add x10, x10, x11, lsl #2; br x10`, then four
        cases that read x1 to x4 (the table, three entries 0, 2, 4, reaches the first three), then `end: ret`, then
        `tail`. `anchor`: the adr's target as an offset from the function's start instead of the first case."""
        import asmdiff
        f = asmdiff.BASE + 0x10000
        head = len(pre) + len(extra) + 2
        adr_at, cases = f + 4 * (head + 2), f + 4 * (head + 6)
        off = (cases if anchor is None else f + anchor) - adr_at
        words = [*pre, check, b_cond(branch, cases + 32), *extra, 0xB0000009, 0x91000129,
                 0x10000000 | (off & 3) << 29 | ((off >> 2) & 0x7FFFF) << 5 | 10, load, 0x8B0B094A, 0xD61F0140,
                 mov(0, 1), RET, mov(0, 2), RET, mov(0, 3), RET, mov(0, 4), RET, RET, *tail]
        orig = FakeOriginal({f: code(f, words)}, {})
        orig.img = types.SimpleNamespace(data=bytes(0x11000) + bytes(entries))
        af = abi_facts.AbiFacts(orig, rows={}, graph=types.SimpleNamespace(callers={}))
        ins = af.decode(f)
        return af.table_targets(ins, head + 5, strict=True), af.facts(f)

    def test_a_table_read_in_full(self):
        targets, f = self.switch(self.CMP_W0_2, HI)
        self.assertEqual(len(targets), 3)
        self.assertLessEqual({0, 1, 2, 3}, f.bound)
        self.assertFalse(f.bound & {4, 5, 100})    # (the fourth case is no entry; nothing else is read)
        # (b.hs: n entries. The bound holds the estimate too, whose count rule, kept for tools/gen_lift.py, is n + 1
        # whatever the branch: only the strict count is checked here)
        targets, _ = self.switch(self.CMP_W0_3, HS)
        self.assertEqual(len(targets), 3)

    def test_a_32_bit_compare_of_a_64_bit_index_is_refused(self):
        # (cmp w0 bounds the low half; the load reads x0, whose upper half nothing has zeroed)
        targets, f = self.switch(self.CMP_W0_2, pre=())
        self.assertIsNone(targets)
        self.assertLessEqual({4, 5, 6, 7, 100}, f.bound)

    def test_an_index_rewritten_between_the_check_and_the_load_is_refused(self):
        targets, f = self.switch(self.CMP_W0_2, extra=(mov(0, 5),))
        self.assertIsNone(targets)
        self.assertLessEqual({4, 6, 7, 100}, f.bound)

    def test_copy_chains_keep_the_value(self):
        # mov w8, w0; cmp w8, #2; ...; mov x0, x8: the load reads the value the check compared, zero-extended
        targets, _ = self.switch(self.CMP_W8_2, pre=(self.MOV_W8_W0,), extra=(mov(0, 8),))
        self.assertEqual(len(targets), 3)
        # cmp w0, #2; ...; uxtw x0, w0: the zero extension of the compared value
        targets, _ = self.switch(self.CMP_W0_2, pre=(), extra=(self.UXTW_X0_W0,))
        self.assertEqual(len(targets), 3)

    def test_a_table_target_inside_a_bounds_check_stretch_is_refused(self):
        # the entries count from the function's start; the third leads to the bounds branch, past the check
        targets, f = self.switch(self.CMP_W0_2, anchor=0, entries=(9, 11, 2))
        self.assertIsNone(targets)
        self.assertLessEqual({4, 5, 6, 7, 100}, f.bound)
        targets, _ = self.switch(self.CMP_W0_2, anchor=0, entries=(9, 11, 13))   # (the control: cases only)
        self.assertEqual(len(targets), 3)

    def test_a_sign_extended_index_is_refused(self):
        # ldrb w11, [x9, w0, sxtw]: the check bounds the unsigned value, the load reads it sign-extended
        targets, f = self.switch(self.CMP_W0_2, load=self.LDRB_W0_SXTW)
        self.assertIsNone(targets)
        self.assertLessEqual({4, 5, 6, 7, 100}, f.bound)

    def test_another_table_whose_count_is_not_its_checks_refuses(self):
        # A second dispatch that parses and has a straight bounds check, but loads x2 where it compared w1: its
        # targets are not known (checked gives no count), so no table of the function is trusted
        import asmdiff
        f = asmdiff.BASE + 0x10000
        second = (self.CMP_W1_2, b_cond(HI, f), 0xB0000009, 0x91000129, 0x1000000A, 0x3862692B, 0x8B0B094A,
                  0xD61F0140)
        targets, _ = self.switch(self.CMP_W0_2, tail=second)
        self.assertIsNone(targets)
        # (the control: the same function without the second dispatch)
        targets, _ = self.switch(self.CMP_W0_2)
        self.assertEqual(len(targets), 3)

    def test_another_table_with_unknown_targets_refuses(self):
        # adr x12, .; br x12: a dispatch jump_table takes for a switch, whose table is not read
        targets, f = self.switch(self.CMP_W0_2, tail=(0x1000000C, 0xD61F0180))
        self.assertIsNone(targets)

    def test_a_compare_of_another_register_is_refused(self):
        targets, f = self.switch(self.CMP_W1_2)
        self.assertIsNone(targets)
        self.assertLessEqual({4, 5, 6, 7, 100}, f.bound)

    def test_a_compare_without_a_bounds_branch_after_it_is_refused(self):
        targets, f = self.switch(self.CMP_W0_2, NE)
        self.assertIsNone(targets)
        self.assertLessEqual({4, 5, 6, 7, 100}, f.bound)

    def test_a_compare_in_an_earlier_block_is_refused(self):
        # (cbz x6 to the next instruction starts a block between the check and the table)
        targets, f = self.switch(self.CMP_W0_2, extra=(cbz(6, 4),))
        self.assertIsNone(targets)
        self.assertLessEqual({4, 5, 7, 100}, f.bound)


@unittest.skipIf(abi_facts is None, "capstone is not installed")
class BoundOnlyInTheEmulator(unittest.TestCase):
    """pcode_emu.compare: a call where the runs differ only in a register of the callee's bound outside its
    estimate decides nothing (port_lift's check makes the function inconclusive on it)."""

    @staticmethod
    def run(x1: int, mem=(), bound=(1,)):
        import pcode_emu
        call = ("call", 0x7100001000, ((0, 64),), ((0, 5), (1, x1)))
        m = types.SimpleNamespace(events=[(("store",), tuple(mem)), (call, ()), (("end", "return"), ())],
                                  undef_mem=set(), clipped=False, cut=None, steps=1, scale=1, arg_slots=0)
        m.bound_only = {1: bound}
        return pcode_emu, m

    def test_a_bound_only_difference_is_no_failure(self):
        pe, a = self.run(1)
        _, b_ = self.run(2)
        d = pe.compare(a, b_, None)
        self.assertTrue(d.startswith(f"skip: {pe.BOUND_ONLY}: call 1"), d)

    def test_an_earlier_difference_still_fails(self):
        pe, a = self.run(1, mem=((0x10, 1),))
        _, b_ = self.run(2, mem=((0x10, 2),))
        self.assertTrue(pe.compare(a, b_, None).startswith("memory at event 0"))

    def test_outside_the_bound_nothing_changes(self):
        pe, a = self.run(1, bound=())
        _, b_ = self.run(2, bound=())
        self.assertEqual(pe.compare(a, b_, None), "")


if __name__ == "__main__":
    unittest.main()
