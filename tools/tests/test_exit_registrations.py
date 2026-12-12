"""check.py's verification of function-local statics registered for destruction at exit (owner, 2026-12-10, issue
#1174: not a relocation-ceiling class; check.py verifies them): tools/dread/exit_registrations.py traces each call to
__cxa_atexit back to the destructor (x0) and the static (x1) it registers; check.exit_registrations_of records them,
with_destructors verifies a destructor whose name resolves to no address against its own matched definition, and
with_registrations counts the static's and its guard's references as checked when the registration verifies and they
pass the per-site checks of 2026-12-08. Hand-assembled objects and a made-up original; no game data."""

import struct
import unittest
from collections import Counter
from unittest import mock

from tools.tests import _path  # noqa: F401
from dread import inline_statics, special_copies

try:
    import asmdiff
    import capstone  # noqa: F401
    import check
    from dread import exit_registrations
except ImportError:  # pyelftools or capstone missing
    asmdiff = check = exit_registrations = None

CALLER, DEF, ELSEWHERE = 0x7100000100, 0x7100000500, 0x7100000600
ATEXIT, DSO = 0x7100000250, 0x7101a19000          # tools/dread/runtime_symbols.py
STATIC, GUARD, SLOT = 0x7101b00000, 0x7101b00008, 0x7101c00010
OTHER_IMPORT = 0x7100000900                        # a PLT stub of another import

FN = "_Z13fn_7100000100v"
S = "_ZZ13fn_7100000100vE1s"
G = "_ZGVZ13fn_7100000100vE1s"
D = "_ZN17Unk_fn_7100000500D2Ev"                  # its definition maps to DEF by its tag; a reference resolves to none
FULL = {FN: "fn_7100000100()", S: "fn_7100000100()::s", G: "guard variable for fn_7100000100()::s",
        D: "Unk_fn_7100000500::~Unk_fn_7100000500()", "__cxa_atexit": "__cxa_atexit", "__dso_handle": "__dso_handle"}
D_NAME = "Unk_fn_7100000500::~Unk_fn_7100000500"
RET = 0xD65F03C0


def adrp(rd: int, pc: int, target: int) -> int:
    imm = ((target & ~0xFFF) - (pc & ~0xFFF)) >> 12
    return 0x90000000 | (imm & 3) << 29 | ((imm >> 2) & 0x7FFFF) << 5 | rd


def add(rd: int, rn: int, imm: int) -> int:
    return 0x91000000 | (imm & 0xFFF) << 10 | rn << 5 | rd


def ldr(rt: int, rn: int, offset: int) -> int:
    return 0xF9400000 | (offset // 8) << 10 | rn << 5 | rt


def mov(rd: int, rm: int) -> int:
    return 0xAA0003E0 | rm << 16 | rd


def bl(pc: int, target: int) -> int:
    return 0x94000000 | ((target - pc) // 4) & 0x3FFFFFF


def cbz(rt: int, pc: int, target: int) -> int:
    return 0xB4000000 | (((target - pc) // 4) & 0x7FFFF) << 5 | rt


def reloc(kind: int, symbol: str) -> "asmdiff.ObjReloc":
    return asmdiff.ObjReloc(kind, symbol, 0)


def registration(atexit_target: int = ATEXIT, branch_to_mov: bool = False, clobber: bool = False):
    """(the original's code, our relocations) of fn_7100000100: s's address into x19, the destructor's GOT cell into
    x0, __dso_handle into x2, `mov x1, x19`, `bl __cxa_atexit`, then the guard's address, ret. `branch_to_mov` moves
    the `mov` up to just after s's address and puts a `cbz` in front that jumps to it; `clobber` copies x1 from x9
    after a call instead of from x19."""
    pc = CALLER
    words, relocs = [], {}

    def emit(word, rel=None):
        if rel is not None:
            relocs[4 * len(words)] = rel
        words.append(word)
    if branch_to_mov:
        emit(cbz(0, pc, pc + 4 * 3))
    src = 9 if clobber else 19
    emit(adrp(src, pc + 4 * len(words), STATIC), reloc(275, S))
    emit(add(src, src, STATIC & 0xFFF), reloc(277, S))
    if branch_to_mov:
        emit(mov(1, src))
    if clobber:
        emit(bl(pc + 4 * len(words), ELSEWHERE), reloc(283, "fn_7100000600"))
    emit(adrp(0, pc + 4 * len(words), SLOT), reloc(311, D))
    emit(ldr(0, 0, SLOT & 0xFFF), reloc(312, D))
    emit(adrp(2, pc + 4 * len(words), DSO), reloc(275, "__dso_handle"))
    emit(add(2, 2, DSO & 0xFFF), reloc(277, "__dso_handle"))
    if not branch_to_mov:
        emit(mov(1, src))
    emit(bl(pc + 4 * len(words), atexit_target), reloc(283, "__cxa_atexit"))
    emit(adrp(0, pc + 4 * len(words), GUARD), reloc(275, G))
    emit(add(0, 0, GUARD & 0xFFF), reloc(277, G))
    emit(RET)
    return struct.pack(f"<{len(words)}I", *words), relocs


class Original:
    """fn_7100000100 (`code`) at CALLER; the destructor's definition at DEF and another function at ELSEWHERE: `ret`.
    The GOT cell SLOT holds `dtor_target`; STATIC and GUARD are in .bss (or `static_region`); OTHER_IMPORT is a PLT
    stub of `atexit`."""

    def __init__(self, code: bytes, dtor_target: int = DEF, static_region: str = "bss"):
        self.code = {CALLER: code, DEF: struct.pack("<I", RET), ELSEWHERE: struct.pack("<I", RET)}
        self.sizes = {a: len(c) for a, c in self.code.items()}
        self.dtor_target, self.static_region = dtor_target, static_region

    def function(self, address: int) -> bytes:
        return self.code[address]

    def plt_import(self, address: int):
        return "atexit" if address == OTHER_IMPORT else None

    def in_got(self, address: int) -> bool:
        return address == SLOT

    def got_cell(self, slot: int):
        return (self.dtor_target, None) if slot == SLOT else (None, None)

    def region(self, address: int, size: int = 1):
        return self.static_region if address in (STATIC, GUARD) else "data"


class NoLabels:
    def lookup(self, symbol, demangled, source):
        return None, "no declaration names its address"


def ours(code: bytes, relocs: dict) -> bytes:
    """Our object's code: the original's with every relocated field zero."""
    words = list(struct.unpack(f"<{len(code) // 4}I", code))
    for off, r in relocs.items():
        words[off // 4] &= asmdiff.MASKS[r.type]
    return struct.pack(f"<{len(words)}I", *words)


@unittest.skipIf(asmdiff is None, "pyelftools or capstone not installed")
class ExitRegistrations(unittest.TestCase):
    def entries(self, functions, original, name="caller", by_name=None):
        with mock.patch.object(special_copies, "rows", return_value={}), \
                mock.patch.object(check, "labels", return_value=NoLabels()):
            return check.diff_entries(check.ROOT / "src" / "test" / f"{name}.cpp", functions, dict(FULL), original,
                                      by_name or {}, False)

    def tree(self, original, code, relocs, definer=True, by_name=None):
        caller = asmdiff.ObjFunction(FN, ours(code, relocs), relocs)
        out = [(check.ROOT / "src" / "game" / "caller.cpp", e) for e in self.entries([caller], original, "caller",
                                                                                         by_name)]
        if definer:
            d = asmdiff.ObjFunction(D, struct.pack("<I", RET), {})
            out += [(check.ROOT / "src" / "game" / "dtor.cpp", e) for e in self.entries([d], original, "dtor")]
        return out

    def verify(self, original, tree, named=frozenset()):
        """(checked, unchecked, unresolved, wrong, registrations verified) of the caller's entry, as run() does."""
        entries = [e for _src, e in tree]
        instances = check.verify_instances(tree, [])
        owned_found = check.owned_uses(entries)
        owned_ok, problems = inline_statics.verify_owned(owned_found, original.region, set(named), [])
        reasons: dict = {}
        for p in problems:
            reasons.setdefault(p.symbol, set()).add(p.reason)
        e = next(e for _src, e in tree if e["address"] == CALLER)
        checked, unchecked, unresolved = check.with_statics(e, {}, owned_ok)
        wrong = check.with_instances(e, instances, checked, unchecked, unresolved)
        dtor_wrong, dtors_ok = check.with_destructors(e, instances, checked, unchecked, unresolved)
        n = check.with_registrations(e, dtors_ok, {}, owned_ok, reasons, {}, checked, unchecked, unresolved)
        return checked, +unchecked, unresolved, wrong + dtor_wrong, n

    def test_the_tracer_finds_the_destructor_and_the_static(self):
        code, relocs = registration()
        r, = exit_registrations.registrations(code, CALLER, relocs)
        self.assertEqual((r.destructor.symbol, r.destructor.use, r.object.symbol, r.object.use, r.why),
                         (D, "got", S, "address", ""))

    def test_a_verified_destructor_passes(self):
        code, relocs = registration()
        original = Original(code)
        tree = self.tree(original, code, relocs)
        e = next(e for _src, e in tree if e["address"] == CALLER)
        self.assertEqual(e["registrations"], [[0x1c, True, S, D, 0x8, "unresolved", ""]])
        self.assertEqual(e["dtors"], [[0x8, D, "got", 0, DEF, D_NAME]])
        checked, unchecked, unresolved, wrong, n = self.verify(original, tree)
        self.assertEqual((checked["destructor"], checked["registered"], unchecked, unresolved, wrong, n),
                         (1, 2, Counter(), [], [], 1))

    def test_a_destructor_whose_name_resolves_passes(self):
        code, relocs = registration()
        original = Original(code)
        tree = self.tree(original, code, relocs, definer=False, by_name={D_NAME: [DEF]})
        e = next(e for _src, e in tree if e["address"] == CALLER)
        self.assertEqual((e["registrations"][0][5], e["dtors"]), ("checked", []))
        checked, unchecked, unresolved, wrong, n = self.verify(original, tree)
        self.assertEqual((checked["got"], checked["registered"], unchecked, wrong, n), (1, 2, Counter(), [], 1))

    def test_a_wrong_destructor_is_a_reloc_line(self):
        code, relocs = registration()
        original = Original(code, dtor_target=ELSEWHERE)
        tree = self.tree(original, code, relocs)
        checked, unchecked, unresolved, wrong, n = self.verify(original, tree)
        self.assertEqual([(m.kind, m.expected, m.actual) for m in wrong], [("destructor", DEF, ELSEWHERE)])
        line = check.reloc_line(f"{CALLER:#x}", wrong[0], {}, check.ROOT / "src" / "game" / "caller.cpp")
        self.assertTrue(line.startswith(f"RELOC  {CALLER:#x}  ") and "destructor" in line, line)
        # the static and its guard stay unchecked: the registration does not verify
        self.assertEqual((checked["registered"], unchecked["unresolved"], n), (0, 2, 0))

    def test_a_wrong_registration_call_is_a_reloc_line(self):
        for target in (ELSEWHERE, OTHER_IMPORT):   # another function; another import's PLT stub
            with self.subTest(target=hex(target)):
                code, relocs = registration(atexit_target=target)
                original = Original(code)
                tree = self.tree(original, code, relocs)
                e = next(e for _src, e in tree if e["address"] == CALLER)
                self.assertEqual([(m["offset"], m["kind"]) for m in e["mismatches"]], [(0x1c, "call26")])
                self.assertTrue(e["reloc_lines"] and e["reloc_lines"][0].startswith(f"RELOC  {CALLER:#x}"))
                self.assertFalse(e["registrations"][0][1])
                checked, unchecked, _unresolved, _wrong, n = self.verify(original, tree)
                self.assertEqual((checked["registered"], unchecked["unresolved"], n), (0, 2, 0))

    def test_an_unresolvable_destructor_stays_unchecked(self):
        code, relocs = registration()
        original = Original(code)
        tree = self.tree(original, code, relocs, definer=False)
        checked, unchecked, unresolved, wrong, n = self.verify(original, tree)
        self.assertEqual((checked["destructor"], checked["registered"], unchecked["unresolved"], wrong, n),
                         (0, 0, 3, [], 0))
        self.assertIn(["got", D_NAME], unresolved)

    def test_a_static_that_fails_the_per_site_checks_stays_unchecked(self):
        code, relocs = registration()
        for why, original, named in (("not writable data", Original(code, static_region="rodata"), ()),
                                     ("a named global's address", Original(code), (STATIC,))):
            with self.subTest(why=why):
                tree = self.tree(original, code, relocs)
                checked, unchecked, _unresolved, wrong, n = self.verify(original, tree, named)
                self.assertEqual((checked["destructor"], checked["registered"], unchecked["unresolved"], wrong, n),
                                 (1, 0, 2, [], 0))

    def test_the_tracer_fails_closed(self):
        for kw, want in (({"branch_to_mov": True}, "a branch target"), ({"clobber": True}, "clobbers x9")):
            with self.subTest(**kw):
                code, relocs = registration(**kw)
                r, = exit_registrations.registrations(code, CALLER, relocs)
                self.assertIsNone(r.object)
                self.assertIn(want, r.why)
                self.assertIsNotNone(r.destructor)

    def test_a_static_whose_registration_is_not_traced_stays_unchecked(self):
        code, relocs = registration(branch_to_mov=True)
        original = Original(code)
        tree = self.tree(original, code, relocs)
        e = next(e for _src, e in tree if e["address"] == CALLER)
        self.assertIsNone(e["registrations"][0][2])
        checked, unchecked, _unresolved, _wrong, n = self.verify(original, tree)
        self.assertEqual((checked["destructor"], checked["registered"], unchecked["unresolved"], n), (1, 0, 2, 0))

    def test_an_indirect_jump_stops_the_trace(self):
        code, relocs = registration()
        code = code[:-4] + struct.pack("<I", 0xD61F0200)   # br x16 in place of the ret
        r, = exit_registrations.registrations(code, CALLER, relocs)
        self.assertEqual((r.destructor, r.object), (None, None))
        self.assertIn("br", r.why)


if __name__ == "__main__":
    unittest.main()
