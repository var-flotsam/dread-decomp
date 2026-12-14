"""tools/abi_facts.py's result_main on hand-assembled AArch64: which evidence of a caller reading
x0 or s0 after a call counts. No game data: each function is a few instruction words written
here, and the next callee's facts are given. Skipped when capstone is not installed; the hosted
build job has it.
"""

import struct
import unittest

from tools.tests import _path  # noqa: F401

try:
    import abi_facts
except ImportError:  # capstone missing
    abi_facts = None
try:
    import equiv_test
except ImportError:
    equiv_test = None

RET = 0xD65F03C0
STR_S0_X19 = 0xBD000260      # str s0, [x19]


def bl(at: int, target: int) -> int:
    return 0x94000000 | (((target - at) >> 2) & 0x3FFFFFF)


def code(at: int, *words) -> bytes:
    """Words, where a callable is given its own address (for a branch)."""
    return b"".join(struct.pack("<I", w(at + 4 * i) if callable(w) else w) for i, w in enumerate(words))


VOID, NEXT, CALLER, READER, FLOAT = 0x1000, 0x2000, 0x3000, 0x4000, 0x5000
FUNCTIONS = {
    VOID: code(VOID, RET),
    NEXT: code(NEXT, RET),
    FLOAT: code(FLOAT, RET),
    CALLER: code(CALLER, lambda a: bl(a, VOID), lambda a: bl(a, NEXT), RET),   # passes x0, s0 on
    READER: code(READER, lambda a: bl(a, FLOAT), STR_S0_X19, RET),             # reads s0 itself
}


class FakeOriginal:
    def __init__(self, functions: dict[int, bytes]):
        self.code = functions
        self.sizes = {a: len(c) for a, c in functions.items()}

    def function(self, address: int) -> bytes:
        return self.code[address]

    def plt_import(self, address: int):
        return None


class FakeGraph:
    callers = {VOID: [CALLER], FLOAT: [READER]}


@unittest.skipIf(abi_facts is None, "capstone is not installed")
class ResultMain(unittest.TestCase):
    def facts(self, args: set, evidence: set):
        af = abi_facts.AbiFacts(FakeOriginal(FUNCTIONS), rows={}, graph=FakeGraph())
        af._facts[NEXT] = abi_facts.Facts(frozenset(args), False)
        af._evidence[NEXT] = frozenset(evidence)
        return af

    def test_passed_on_float(self):
        af = self.facts({0, 100}, {0, 100})
        self.assertEqual(af.result_main(VOID), frozenset({0, 100}))

    def test_next_callee_no_caller_sets_s0(self):
        af = self.facts({0, 100}, {0})
        self.assertEqual(af.result_main(VOID), frozenset({0}))

    def test_next_callee_variadic(self):
        af = self.facts({0} | set(abi_facts.FLOAT_ARGS), {0, 100})
        self.assertEqual(af.result_main(VOID), frozenset({0}))

    def test_direct_read(self):
        af = self.facts(set(), set())
        self.assertEqual(af.result_main(FLOAT), frozenset({100}))


def b(at: int, target: int) -> int:
    return 0x14000000 | (((target - at) >> 2) & 0x3FFFFFF)


CBZ_X1_8 = 0xB4000041        # cbz x1, +8
STR_X0_X19 = 0xF9000260      # str x0, [x19]
MOV_X0_ZERO = 0xAA1F03E0     # mov x0, xzr
FMOV_S0_ZERO = 0x1E2703E0    # fmov s0, wzr


def mutual(f: int, g: int, outside: int, reads: bool) -> tuple[dict, dict]:
    """f tail-calls g and g tail-calls f (or returns); `outside` calls f, then reads x0, or sets both x0 and s0
    (its own result: it has no known caller, so one may read it)."""
    after = [STR_X0_X19] if reads else [MOV_X0_ZERO, FMOV_S0_ZERO]
    functions = {
        f: code(f, lambda a: b(a, g)),
        g: code(g, CBZ_X1_8, lambda a: b(a, f), RET),
        outside: code(outside, lambda a: bl(a, f), *after, RET),
    }
    return functions, {f: [g, outside], g: [f]}


@unittest.skipIf(abi_facts is None, "capstone is not installed")
class ResultUsedInACycle(unittest.TestCase):
    """Review of #851, round 6: ret_used broke a cycle by caching a provisional False, so with mutual tail
    recursion one function's answer depended on the order of the questions and could be a wrong "unused"."""
    F, G, OUTSIDE = 0x8000, 0x9000, 0xA000

    def answers(self, reads: bool, order) -> dict:
        functions, callers = mutual(self.F, self.G, self.OUTSIDE, reads)
        graph = type("Graph", (), {"callers": callers})()
        af = abi_facts.AbiFacts(FakeOriginal(functions), rows={}, graph=graph)
        return {a: af.ret_used(a) for a in order}

    def test_a_cycle_whose_result_is_read_outside(self):
        for order in ((self.F, self.G), (self.G, self.F)):
            with self.subTest([hex(a) for a in order]):
                self.assertEqual(self.answers(True, order), {self.F: True, self.G: True})

    def test_a_cycle_nobody_reads(self):
        for order in ((self.F, self.G), (self.G, self.F)):
            with self.subTest([hex(a) for a in order]):
                self.assertEqual(self.answers(False, order), {self.F: False, self.G: False})


@unittest.skipIf(abi_facts is None, "capstone is not installed")
class ResultReturnedByAnIndirectTarget(unittest.TestCase):
    """Review of #852, round 7: g may be called through a pointer and its one direct caller ignores x0; g returns
    f's result (a tail branch to f, or `bl f` and return). The indirect floor reached g's own answer only, so the
    fixed point carried g's False down to f, while a virtual caller of g reads f's result."""
    F, G, CALLER = 0x8000, 0x9000, 0xA000

    def functions(self, tail: bool) -> dict:
        g = code(self.G, lambda a: b(a, self.F)) if tail else code(self.G, lambda a: bl(a, self.F), RET)
        return {
            self.F: code(self.F, MOV_X0_ZERO, RET),
            self.G: g,
            self.CALLER: code(self.CALLER, lambda a: bl(a, self.G), MOV_X0_ZERO, FMOV_S0_ZERO, RET),  # ignores x0
        }

    def answers(self, tail: bool, indirect, order) -> dict:
        graph = type("Graph", (), {"callers": {self.F: [self.G], self.G: [self.CALLER]}})()
        af = abi_facts.AbiFacts(FakeOriginal(self.functions(tail)), rows={}, graph=graph, indirect=indirect)
        return {a: af.ret_used(a) for a in order}

    def cases(self):
        for tail in (True, False):
            for order in ((self.F, self.G), (self.G, self.F)):
                yield tail, order

    def test_the_floor_reaches_what_g_returns(self):
        for tail, order in self.cases():
            with self.subTest(tail=tail, order=[hex(a) for a in order]):
                got = self.answers(tail, frozenset({self.G}), order)
                self.assertIsNone(got[self.G])
                self.assertIsNot(got[self.F], False)

    def test_result_used_with_the_set(self):
        if equiv_test is None:
            self.skipTest("tools/equiv_test.py does not import")
        saved = dict(equiv_test._INDIRECT)
        equiv_test._INDIRECT["test"] = frozenset({self.G})
        try:
            for tail, order in self.cases():
                with self.subTest(tail=tail, order=[hex(a) for a in order]):
                    graph = type("Graph", (), {"callers": {self.F: [self.G], self.G: [self.CALLER]}})()
                    af = abi_facts.AbiFacts(FakeOriginal(self.functions(tail)), rows={}, graph=graph,
                                            indirect=equiv_test._INDIRECT["test"])
                    ctx = type("Ctx", (), {"version": "test", "af": af})()
                    got = {a: equiv_test.result_used(ctx, a) for a in order}
                    self.assertIsNone(got[self.G])
                    self.assertIsNot(got[self.F], False)
        finally:
            equiv_test._INDIRECT.clear()
            equiv_test._INDIRECT.update(saved)

    def test_cached_answers_without_the_set_are_not_used_with_it(self):
        import pickle
        import tempfile
        from pathlib import Path
        graph = type("Graph", (), {"callers": {self.F: [self.G], self.G: [self.CALLER]}})()
        plain = abi_facts.AbiFacts(FakeOriginal(self.functions(True)), rows={}, graph=graph)
        plain.ret_used(self.F)
        plain.is_complete = True
        with tempfile.TemporaryDirectory() as d:
            path = Path(d) / "facts.pickle"
            plain.save(path)
            af = abi_facts.AbiFacts(FakeOriginal(self.functions(True)), rows={}, graph=graph,
                                    indirect=frozenset({self.G}))
            af.load(path)
            self.assertIsNone(af.ret_used(self.F))
            af.save(path)   # (writes back the answers it loaded, not its own)
            with path.open("rb") as fh:
                self.assertEqual(pickle.load(fh)["ret"], {self.F: False, self.G: False})

    def test_control_g_not_an_indirect_target(self):
        for tail, order in self.cases():
            for indirect in (None, frozenset()):
                with self.subTest(tail=tail, order=[hex(a) for a in order], indirect=indirect):
                    self.assertEqual(self.answers(tail, indirect, order), {self.F: False, self.G: False})


if __name__ == "__main__":
    unittest.main()


# ldr x8, [x0]; ldr x8, [x8, #0x40]; add x1, x1, #8; and w3, w3, #1; br x8: a virtual forwarder
FORWARD, FORWARD_CALLER = 0x6000, 0x7000
FORWARDER = code(FORWARD, 0xF9400008, 0xF9402108, 0x91002021, 0x12000063, 0xD61F0100)


@unittest.skipIf(abi_facts is None, "capstone is not installed")
class OpenForwarder(unittest.TestCase):
    def facts(self, callers: dict):
        graph = type("Graph", (), {"callers": callers})()
        af = abi_facts.AbiFacts(FakeOriginal({FORWARD: FORWARDER, FORWARD_CALLER: code(FORWARD_CALLER, RET)}),
                                rows={}, graph=graph)
        return af.facts(FORWARD)

    def test_no_direct_caller_passes_every_integer_register(self):
        f = self.facts({})
        self.assertTrue(f.open)
        self.assertEqual(f.ints, 8)

    def test_direct_caller_keeps_the_block_rule(self):
        f = self.facts({FORWARD: [FORWARD_CALLER]})
        self.assertFalse(f.open)
        self.assertEqual(f.ints, 4)


@unittest.skipIf(abi_facts is None, "capstone is not installed")
class ImportSignatures(unittest.TestCase):
    """An import's facts from the dump's demangled name: its PLT stub reads no register itself, so
    without them a lifted call passed nothing (nn::os::ConvertToTimeSpan lost its tick, and the
    frame timer's wait never ended)."""

    def facts(self, demangled):
        return abi_facts.signature_facts(demangled)

    def test_free_functions(self):
        f = self.facts("nn::os::ConvertToTimeSpan(nn::os::Tick)")
        self.assertEqual((f.args, f.wide), (frozenset({0}), frozenset({0})))
        self.assertEqual(self.facts("nn::os::GetSystemTick()").args, frozenset())
        f = self.facts("nn::audio::SetVoiceVolume(nn::audio::VoiceType*, float)")
        self.assertEqual((f.args, f.wide), (frozenset({0, 100}), frozenset({0})))

    def test_members_take_this_and_narrow_integers(self):
        f = self.facts("movie::Buffer::SetRange(int, int)")
        self.assertEqual((f.args, f.wide), (frozenset({0, 1, 2}), frozenset({0})))
        self.assertEqual(self.facts("movie::Buffer::Buffer()").args, frozenset({0}))

    def test_nested_commas_variadic_and_stack(self):
        f = self.facts("nn::util::SNPrintf(char*, unsigned long, char const*, ...)")
        self.assertEqual(f.args, frozenset({0, 1, 2}))
        f = self.facts("f(std::pair<int, int>, void (*)(int, double), double)")
        self.assertEqual(f.args, frozenset({0, 1, 100}))
        self.assertEqual(f.wide, frozenset({0, 1, 100}))
        self.assertTrue(self.facts("g(" + ", ".join(["long"] * 9) + ")").stack)
        self.assertIsNone(self.facts("memcpy"))

    def test_the_parameter_list_is_the_last_group_not_the_first_paren(self):
        """A `(` before the parameter list belongs to the name (#1170: the parser split at the first `(`)."""
        f = self.facts("(anonymous namespace)::Pick(int, float)")
        self.assertEqual(f.args, frozenset({0, 100}))
        f = self.facts("Holder<void (int)>::Run(long, double)")   # (a class: `this` in x0)
        self.assertEqual((f.args, f.wide), (frozenset({0, 1, 100}), frozenset({0, 1, 100})))
        f = self.facts("Functor::operator()(int, int) const")
        self.assertEqual(f.args, frozenset({0, 1, 2}))
        self.assertEqual(self.facts("Functor::operator()()").args, frozenset({0}))

    def test_a_function_pointer_parameter_and_a_returned_function_pointer(self):
        f = self.facts("nn::os::SetHook(void (*)(void*, int), void*)")
        self.assertEqual(f.args, frozenset({0, 1}))
        self.assertFalse(abi_facts.by_value("void (*)(void*, int)"))
        # (a template's demangled name shows its return type: here a function pointer around the declarator)
        f = self.facts("void (*nn::util::Pick<int>(int, float))(char)")
        self.assertEqual(f.args, frozenset({0, 100}))

    def test_qualifiers_and_a_clone_suffix_follow_the_parameters(self):
        self.assertEqual(abi_facts.split_params("A::f(int, long) const &&"), ["int", "long"])
        self.assertEqual(abi_facts.split_params("f(int) (.constprop.0)"), ["int"])
        self.assertEqual(abi_facts.split_params("f(void)"), [])
        self.assertEqual(abi_facts.split_params("f()"), [])
        self.assertIsNone(abi_facts.split_params("f(int"))
        self.assertIsNone(abi_facts.split_params("memcpy"))

    def test_param_list_names_the_function(self):
        self.assertEqual(abi_facts.param_list("(anonymous namespace)::Pick(int)"),
                         ("(anonymous namespace)::Pick", "int"))
        self.assertEqual(abi_facts.param_list("void (*nn::util::Pick<int>(int))(char)"), ("nn::util::Pick<int>", "int"))
        self.assertEqual(abi_facts.param_list("Functor::operator()(int)"), ("Functor::operator()", "int"))
