"""check.py's resolution of relocation targets that have no fn_/g_unk_ name (review of 2026-12-01, V1): the C runtime
symbols the compiler names (tools/dread/runtime_symbols.py) and a qualified name whose last component is a name
unique in data/functions/. Each resolved target is compared with the original's, so a wrong one is a mismatch. The
instructions are hand-assembled; no game data or compiler."""

import struct
import unittest

from tools.tests import _path  # noqa: F401
from dread import runtime_symbols

try:
    import asmdiff
    import check
except ImportError:  # pyelftools missing
    asmdiff = check = None

FN = 0x7100001000
ATEXIT = runtime_symbols.ADDRESSES["__cxa_atexit"]
DSO = runtime_symbols.ADDRESSES["__dso_handle"]
RET = 0xD65F03C0


def bl(pc: int, target: int) -> int:
    return 0x94000000 | (((target - pc) >> 2) & 0x3FFFFFF)


def adrp(pc: int, target: int) -> int:
    imm = ((target >> 12) - (pc >> 12)) & 0x1FFFFF
    return 0x90000000 | ((imm & 3) << 29) | ((imm >> 2) << 5)  # adrp x0


def add_lo12(target: int) -> int:
    return 0x91000000 | ((target & 0xFFF) << 10)  # add x0, x0, #lo12


class FakeOriginal:
    def __init__(self, *words: int):
        self.code = struct.pack(f"<{len(words)}I", *words)
        self.imports = {}

    def function(self, address: int) -> bytes:
        return self.code

    def plt_import(self, address: int):
        return self.imports.get(address)


@unittest.skipIf(asmdiff is None, "pyelftools not installed")
class Resolve(unittest.TestCase):
    BY_NAME = {"CIngameMenu_EnterIconsHudState": [0x7100b2cebc], "Twice": [0x7100000100, 0x7100000200],
               "Unique": [0x7100000300], "Helper::Run": [0x7100000400]}

    def resolve(self, demangled: str):
        return check.target_resolver(self.BY_NAME, {"_sym": demangled}, {})("_sym")

    def test_runtime_symbols(self):
        self.assertEqual(self.resolve("__cxa_atexit"), 0x7100000250)
        self.assertEqual(self.resolve("__dso_handle"), 0x7101a19000)

    def test_last_component(self):
        self.assertEqual(self.resolve("UnkMenuStateMachine::CIngameMenu_EnterIconsHudState()"), 0x7100b2cebc)
        self.assertEqual(self.resolve("a::b<c::d>::Unique(int)"), 0x7100000300)
        # Ambiguous, absent, or not a plain identifier: unresolved.
        self.assertIsNone(self.resolve("X::Twice()"))
        self.assertIsNone(self.resolve("X::Missing()"))
        self.assertIsNone(self.resolve("X::operator=(X const&)"))
        self.assertIsNone(self.resolve("Unknown"))
        # Only the whole last component, never a scoped tail: Other::Helper::Run is not Helper::Run.
        self.assertIsNone(self.resolve("Other::Helper::Run()"))

    def test_an_exact_name_comes_first(self):
        self.assertIsNone(self.resolve("Twice"))  # present but ambiguous: no fallback
        self.assertEqual(self.resolve("Helper::Run()"), 0x7100000400)


@unittest.skipIf(asmdiff is None, "pyelftools not installed")
class Compared(unittest.TestCase):
    """A resolved target is checked: the original's own target passes, any other is a mismatch."""

    def report(self, symbol: str, rtypes: list[int], original: FakeOriginal, demangled: str | None = None):
        relocs = {4 * i: asmdiff.ObjReloc(t, symbol, 0) for i, t in enumerate(rtypes)}
        n = len(original.code)
        res = asmdiff.FunctionResult("fn_7100001000", FN, n, n, relocs=relocs)
        targets = check.target_resolver(Resolve.BY_NAME, {symbol: demangled or symbol}, {})
        return asmdiff.check_relocs(res, original, targets)

    def test_cxa_atexit_call(self):
        ok = self.report("__cxa_atexit", [asmdiff.CALL26], FakeOriginal(bl(FN, ATEXIT), RET))
        self.assertEqual((dict(ok.checked), ok.mismatches, dict(ok.unchecked)), ({"call26": 1}, [], {}))
        wrong = self.report("__cxa_atexit", [asmdiff.CALL26], FakeOriginal(bl(FN, ATEXIT + 0x10), RET))
        self.assertEqual([(m.kind, m.expected, m.actual) for m in wrong.mismatches],
                         [("call26", ATEXIT, ATEXIT + 0x10)])

    def test_dso_handle_address(self):
        pair = [275, 277]  # ADR_PREL_PG_HI21 + ADD_ABS_LO12_NC
        ok = self.report("__dso_handle", pair, FakeOriginal(adrp(FN, DSO), add_lo12(DSO), RET))
        self.assertEqual((dict(ok.checked), ok.mismatches), ({"adrp+lo12": 1}, []))
        other = DSO + 0x1008
        wrong = self.report("__dso_handle", pair, FakeOriginal(adrp(FN, other), add_lo12(other), RET))
        self.assertEqual([(m.kind, m.expected, m.actual) for m in wrong.mismatches], [("adrp+lo12", DSO, other)])

    def test_member_named_by_its_last_component(self):
        sym, name = "_ZN19UnkMenuStateMachine30CIngameMenu_EnterIconsHudStateEv", \
            "UnkMenuStateMachine::CIngameMenu_EnterIconsHudState()"
        ok = self.report(sym, [asmdiff.CALL26], FakeOriginal(bl(FN, 0x7100b2cebc), RET), name)
        self.assertEqual((dict(ok.checked), ok.mismatches), ({"call26": 1}, []))
        wrong = self.report(sym, [asmdiff.CALL26], FakeOriginal(bl(FN, 0x7100b2d278), RET), name)
        self.assertEqual([m.actual for m in wrong.mismatches], [0x7100b2d278])

    def test_an_import_is_compared_by_its_mangled_name(self):
        """The nothrow operator new is an import, the plain one a function of the module; both have one bare name."""
        plain, stub, nothrow = 0x7100083B60, 0x710123A090, "_ZnwmRKSt9nothrow_t"

        def call(symbol: str, target: int):
            original = FakeOriginal(bl(FN, target), RET)
            original.imports = {stub: nothrow, stub + 0x10: "_ZnamRKSt9nothrow_t"}
            res = asmdiff.FunctionResult("fn_7100001000", FN, 8, 8, relocs={0: asmdiff.ObjReloc(asmdiff.CALL26, symbol, 0)})
            return asmdiff.check_relocs(res, original, lambda sym: plain)

        ok = call(nothrow, stub)
        self.assertEqual((dict(ok.checked), ok.mismatches), ({"call26-plt": 1}, []))
        ok = call("_Znwm", plain)
        self.assertEqual((dict(ok.checked), ok.mismatches), ({"call26": 1}, []))
        for symbol, target, name in (("_Znwm", stub, nothrow), (nothrow, stub + 0x10, "_ZnamRKSt9nothrow_t")):
            wrong = call(symbol, target)
            self.assertEqual((dict(wrong.checked), [(m.expected, m.actual) for m in wrong.mismatches]),
                             ({}, [(plain, target)]), (symbol, name))


if __name__ == "__main__":
    unittest.main()
