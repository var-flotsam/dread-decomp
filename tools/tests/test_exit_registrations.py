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
from dread import inline_statics, reloc_ceiling, special_copies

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


def reloc(kind: int, symbol: str, bind: str = "") -> "asmdiff.ObjReloc":
    return asmdiff.ObjReloc(kind, symbol, 0, bind=bind)


class Asm:
    """fn_7100000100's code, the original's (immediates encoded), and our relocations, one instruction at a time."""

    def __init__(self):
        self.words, self.relocs = [], {}

    def at(self) -> int:
        return CALLER + 4 * len(self.words)

    def emit(self, word: int, rel=None) -> None:
        if rel is not None:
            self.relocs[4 * len(self.words)] = rel
        self.words.append(word & 0xFFFFFFFF)

    def code(self) -> bytes:
        return struct.pack(f"<{len(self.words)}I", *self.words)


def registration(atexit_target: int = ATEXIT, branch_to_mov: bool = False, clobber: bool = False, bind: str = "",
                 static: int = STATIC, guard: int = GUARD):
    """(the original's code, our relocations) of fn_7100000100: s's address into x19, the destructor's GOT cell into
    x0, __dso_handle into x2, `mov x1, x19`, `bl __cxa_atexit`, then the guard's address, ret. `branch_to_mov` moves
    the `mov` up to just after s's address and puts a `cbz` in front that jumps to it; `clobber` copies x1 from x9
    after a call instead of from x19. `bind` is the static's and the guard's binding ("weak": an inline function's;
    "": the function's own), `static` and `guard` their addresses in the original."""
    a = Asm()
    if branch_to_mov:
        a.emit(cbz(0, a.at(), a.at() + 4 * 3))
    src = 9 if clobber else 19
    a.emit(adrp(src, a.at(), static), reloc(275, S, bind))
    a.emit(add(src, src, static & 0xFFF), reloc(277, S, bind))
    if branch_to_mov:
        a.emit(mov(1, src))
    if clobber:
        a.emit(bl(a.at(), ELSEWHERE), reloc(283, "fn_7100000600"))
    a.emit(adrp(0, a.at(), SLOT), reloc(311, D))
    a.emit(ldr(0, 0, SLOT & 0xFFF), reloc(312, D))
    a.emit(adrp(2, a.at(), DSO), reloc(275, "__dso_handle"))
    a.emit(add(2, 2, DSO & 0xFFF), reloc(277, "__dso_handle"))
    if not branch_to_mov:
        a.emit(mov(1, src))
    a.emit(bl(a.at(), atexit_target), reloc(283, "__cxa_atexit"))
    a.emit(adrp(0, a.at(), guard), reloc(275, G, bind))
    a.emit(add(0, 0, guard & 0xFFF), reloc(277, G, bind))
    a.emit(RET)
    return a.code(), a.relocs


class Original:
    """fn_7100000100 (`code`) at CALLER; the destructor's definition at DEF and another function at ELSEWHERE: `ret`.
    The GOT cell SLOT holds `dtor_target` and the cells of `cells` their values; addresses at or above STATIC and
    below SLOT are in .bss (or `static_region`); OTHER_IMPORT is a PLT stub of `atexit`."""

    def __init__(self, code: bytes, dtor_target: int = DEF, static_region: str = "bss", cells: dict | None = None):
        self.code = {CALLER: code, DEF: struct.pack("<I", RET), ELSEWHERE: struct.pack("<I", RET)}
        self.sizes = {a: len(c) for a, c in self.code.items()}
        self.dtor_target, self.static_region = dtor_target, static_region
        self.cells = {SLOT: dtor_target, **(cells or {})}

    def function(self, address: int) -> bytes:
        return self.code[address]

    def plt_import(self, address: int):
        return "atexit" if address == OTHER_IMPORT else None

    def in_got(self, address: int) -> bool:
        return address in self.cells

    def got_cell(self, slot: int):
        return (self.cells[slot], None) if slot in self.cells else (None, None)

    def region(self, address: int, size: int = 1):
        return self.static_region if STATIC - 0x1000 <= address < SLOT else "data"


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
        statics_uses, owned_found = check.static_uses(entries), check.owned_uses(entries)
        statics_ok, recordable, statics_problems = inline_statics.verify(
            statics_uses, {}, original.region, set(named), update=True, others=owned_found)
        owned_ok, problems = inline_statics.verify_owned(owned_found, original.region, set(named), statics_uses)
        reasons: dict = {}
        for p in statics_problems + problems:
            reasons.setdefault(p.symbol, set()).add(p.reason)
        e = next(e for _src, e in tree if e["address"] == CALLER)
        checked, unchecked, unresolved = check.with_statics(e, statics_ok, owned_ok)
        wrong = check.with_instances(e, instances, checked, unchecked, unresolved)
        dtor_wrong, dtors_ok = check.with_destructors(e, instances, checked, unchecked, unresolved)
        n = check.with_registrations(e, dtors_ok, statics_ok, owned_ok, reasons, recordable, checked, unchecked,
                                     unresolved)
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
        tail = code[:-4] + struct.pack("<I", 0xD61F0200)   # br x16 in place of the ret: a call in tail position
        r, = exit_registrations.registrations(tail, CALLER, relocs)
        self.assertEqual((r.destructor.symbol, r.object.symbol), (D, S))
        jump = tail + struct.pack("<I", 0x10FFFF8A)        # and an adr x10 of the function's code: it may stay inside
        r, = exit_registrations.registrations(jump, CALLER, relocs)
        self.assertEqual((r.destructor, r.object), (None, None))
        self.assertIn("br", r.why)

    def test_an_object_formed_from_the_guard(self):
        """`add x1, x19, #8` for `mov x1, x19`, x19 the guard's address, or `str xzr, [x19, #8]!` before the `mov`: the
        static 8 after it in our object is the one registered; at another distance there is no static, and the
        registration does not name one."""
        guard, static = STATIC, STATIC + 8
        code, relocs = registration(static=guard, guard=guard)
        relocs = {off: r if r.symbol != S else reloc(r.type, G) for off, r in relocs.items()}
        for imm, want, store in ((8, S, False), (0x10, None, False), (8, S, True), (0x10, None, True)):
            words = list(struct.unpack(f"<{len(code) // 4}I", code))
            if store:   # (in place of the load of x2, which nothing here reads)
                words[4], words[5] = 0xF8000C1F | imm << 12 | 19 << 5, mov(9, 9)
                relocs = {off: r for off, r in relocs.items() if off not in (16, 20)}
            else:
                words[6] = add(1, 19, imm)
            built = struct.pack(f"<{len(words)}I", *words)
            layout = asmdiff.ObjLayout({G: (3, 0, 8), S: (3, 8, 8)})
            fn = asmdiff.ObjFunction(FN, ours(built, relocs), relocs, layout=layout)
            with self.subTest(imm=hex(imm), store=store):
                e, = self.entries([fn], Original(built))
                self.assertEqual(e["registrations"][0][2], want)
                self.assertEqual({(o[1], o[2]) for o in e["owned"] if o[0].startswith(S)},
                                 {("formed", static)} if want else set())

    def test_a_formed_object_agrees_with_the_references_to_the_static(self):
        """x1 is the guard's address plus 8, where our object has the static; the function also names the static itself,
        there or 0x10 further on in the original: then what it registers is not the static it uses, so the registration
        verifies nothing."""
        guard = STATIC
        for static, want in ((STATIC + 8, S), (STATIC + 0x18, None)):
            code, relocs = registration(static=guard, guard=static)   # (the last reference: the static's here)
            relocs = {off: r if r.symbol not in (S, G) else reloc(r.type, G if r.symbol == S else S)
                      for off, r in relocs.items()}
            words = list(struct.unpack(f"<{len(code) // 4}I", code))
            words[6] = add(1, 19, 8)
            built = struct.pack(f"<{len(words)}I", *words)
            layout = asmdiff.ObjLayout({G: (3, 0, 8), S: (3, 8, 8)})
            fn = asmdiff.ObjFunction(FN, ours(built, relocs), relocs, layout=layout)
            with self.subTest(hex(static)):
                e, = self.entries([fn], Original(built))
                self.assertEqual((e["matching"], e["registrations"][0][2]), (True, want))

    def test_a_supervisor_call_ends_the_trace_of_x0_to_x7(self):
        code, relocs = registration()
        words = list(struct.unpack(f"<{len(code) // 4}I", code))
        words[5] = 0xD4000001   # svc #0 in place of the add of __dso_handle (between the loads and the call)
        del relocs[0x14]
        r, = exit_registrations.registrations(struct.pack(f"<{len(words)}I", *words), CALLER, relocs)
        self.assertIsNone(r.destructor)
        self.assertIn("svc", r.why)

    def test_a_destructor_is_a_last_component_starting_with_a_tilde(self):
        for demangled, want in ((D_NAME, True), ("ns::Foo<a::~b>::Bar", False), ("Foo<int>::~Foo", True),
                                ("Foo", False)):
            self.assertEqual(exit_registrations.is_destructor(D, demangled), want, demangled)

    def test_a_low_half_its_page_was_not_paired_with_is_not_checked(self):
        """One GOT page for two loads of the destructor: check_relocs pairs the page with the first load only and
        counts the second `got-unpaired`, so the second registration's destructor was compared by nothing (review of
        #1221, finding 1)."""
        s2, static2, slot2 = "_ZZ13fn_7100000100vE2s2", STATIC + 0x100, SLOT + 8
        a = Asm()
        a.emit(adrp(19, a.at(), SLOT), reloc(311, D))
        a.emit(ldr(0, 19, SLOT & 0xFFF), reloc(312, D))
        a.emit(adrp(20, a.at(), STATIC), reloc(275, S))
        a.emit(add(1, 20, STATIC & 0xFFF), reloc(277, S))
        a.emit(bl(a.at(), ATEXIT), reloc(283, "__cxa_atexit"))
        a.emit(ldr(0, 19, slot2 & 0xFFF), reloc(312, D))
        a.emit(adrp(20, a.at(), static2), reloc(275, s2))
        a.emit(add(1, 20, static2 & 0xFFF), reloc(277, s2))
        a.emit(bl(a.at(), ATEXIT), reloc(283, "__cxa_atexit"))
        a.emit(RET)
        original = Original(a.code(), cells={slot2: ELSEWHERE})
        with mock.patch.dict(FULL, {s2: "fn_7100000100()::s2"}):
            tree = self.tree(original, a.code(), a.relocs, definer=False, by_name={D_NAME: [DEF]})
        e = next(e for _src, e in tree if e["address"] == CALLER)
        self.assertEqual(e["unchecked"], {"unresolved": 2, "got-unpaired": 1})
        self.assertEqual([r[5] for r in e["registrations"]], ["checked", None])
        checked, unchecked, _unresolved, _wrong, n = self.verify(original, tree)
        self.assertEqual((n, checked["registered"], unchecked), (1, 1, Counter({"unresolved": 1, "got-unpaired": 1})))

    def test_one_destructor_load_shared_by_two_registrations_is_verified_once(self):
        """Two registrations pass one load of the destructor (`mov x0, x19` twice), and a third reference to it, not
        traced, reads a cell that holds another function: only the shared load is verified, and the third stays
        unchecked (review of #1221, finding 2)."""
        s2, static2, slot3 = "_ZZ13fn_7100000100vE2s2", STATIC + 0x100, SLOT + 0x10
        a = Asm()
        a.emit(adrp(19, a.at(), SLOT), reloc(311, D))
        a.emit(ldr(19, 19, SLOT & 0xFFF), reloc(312, D))
        for sym, addr in ((S, STATIC), (s2, static2)):
            a.emit(adrp(20, a.at(), addr), reloc(275, sym))
            a.emit(add(1, 20, addr & 0xFFF), reloc(277, sym))
            a.emit(mov(0, 19))
            a.emit(bl(a.at(), ATEXIT), reloc(283, "__cxa_atexit"))
        a.emit(adrp(8, a.at(), slot3), reloc(311, D))
        a.emit(ldr(8, 8, slot3 & 0xFFF), reloc(312, D))
        a.emit(RET)
        original = Original(a.code(), cells={slot3: ELSEWHERE})
        with mock.patch.dict(FULL, {s2: "fn_7100000100()::s2"}):
            tree = self.tree(original, a.code(), a.relocs)
        e = next(e for _src, e in tree if e["address"] == CALLER)
        self.assertEqual(e["dtors"], [[0, D, "got", 0, DEF, D_NAME]])
        checked, unchecked, unresolved, wrong, n = self.verify(original, tree)
        self.assertEqual((n, checked["destructor"], checked["registered"], wrong), (2, 1, 2, []))
        self.assertEqual((unchecked, unresolved), (Counter({"unresolved": 1}), [["got", D_NAME]]))

    def test_an_inline_static_registered_with_its_guard_after_it_passes(self):
        code, relocs = registration(bind="weak")
        original = Original(code)
        tree = self.tree(original, code, relocs)
        e = next(e for _src, e in tree if e["address"] == CALLER)
        self.assertEqual(([s[0] for s in e["statics"]], e["owned"]), ([S, G], []))
        checked, unchecked, _unresolved, _wrong, n = self.verify(original, tree)
        self.assertEqual((n, checked["registered"], unchecked), (1, 2, Counter()))

    def test_an_inline_static_whose_guard_is_before_it_stays_unchecked(self):
        code, relocs = registration(bind="weak", static=GUARD, guard=STATIC)
        original = Original(code)
        tree = self.tree(original, code, relocs)
        checked, unchecked, _unresolved, _wrong, n = self.verify(original, tree)
        self.assertEqual((n, checked["registered"], unchecked["unresolved"]), (0, 0, 2))

    def test_a_static_with_one_user_and_another_reason_is_refused(self):
        key = f"{S}@{CALLER:#x}"
        e = {"registrations": [[0x1c, True, S, D, 0x8, "checked", ""]], "statics": [],
             "owned": [[key, "address", STATIC, "fn_7100000100()::s"]]}
        for reasons, want in (({key: {inline_statics.SINGLE}}, 1),
                              ({key: {inline_statics.SINGLE, inline_statics.SHARED}}, 0),
                              ({key: {inline_statics.GLOBAL}}, 0)):
            with self.subTest(reasons=sorted(reasons[key])):
                checked, unchecked = Counter(), Counter({"unresolved": 1})
                unresolved = [["address", "fn_7100000100()::s"]]
                n = check.with_registrations(e, set(), {}, {}, reasons, {}, checked, unchecked, unresolved)
                self.assertEqual((n, checked["registered"], unchecked["unresolved"]), (want, want, 1 - want))

    def test_an_uncompared_low_half_of_a_registered_static_is_of_class_other(self):
        """The registration verifies and its static's compared references are checked; a later low half, ours at s + 8
        where the original encodes +0x40, is on the page load of s + 0, so nothing compares it. It has the name of the
        checked ones, but it is not one of them: class `other`, which no ceiling allows."""
        a = Asm()
        a.emit(adrp(19, a.at(), STATIC), reloc(275, S))
        a.emit(add(20, 19, STATIC & 0xFFF), reloc(277, S))
        a.emit(adrp(0, a.at(), SLOT), reloc(311, D))
        a.emit(ldr(0, 0, SLOT & 0xFFF), reloc(312, D))
        a.emit(mov(1, 20))
        a.emit(bl(a.at(), ATEXIT), reloc(283, "__cxa_atexit"))
        a.emit(ldr(3, 19, (STATIC + 0x40) & 0xFFF), asmdiff.ObjReloc(286, S, 8))
        a.emit(RET)
        original = Original(a.code())
        tree = self.tree(original, a.code(), a.relocs)
        verdicts = check.tree_verdicts(tree, {}, original.region, frozenset, True, [])
        v = check.judge_entry(next(e for _src, e in tree if e["address"] == CALLER), verdicts)
        self.assertEqual((v.registrations, v.checked["registered"], v.wrong), (1, 1, []))
        self.assertEqual((v.unchecked, v.classes), (Counter({"unresolved": 1}), Counter({"other": 1})))
        refused = reloc_ceiling.refusals(v.classes, v.problems, {"own-static", "other"}, reloc_ceiling.read_classes())
        self.assertEqual(len(refused), 1)
        self.assertIn("class other", refused[0])

    def test_a_definition_whose_own_destructor_reference_is_wrong_stands_for_nothing(self):
        code, relocs = registration()
        original = Original(code)
        tree = self.tree(original, code, relocs)
        definer = next(e for _src, e in tree if e["address"] == DEF)
        definer["dtors"] = [[0, D, "got", 0, ELSEWHERE, D_NAME]]   # it registers itself, and the original elsewhere
        self.assertNotIn(D, check.verify_instances(tree, []))
        checked, unchecked, _unresolved, wrong, n = self.verify(original, tree)
        self.assertEqual((n, checked["destructor"], unchecked["unresolved"], wrong), (0, 0, 3, []))


@unittest.skipIf(asmdiff is None, "pyelftools or capstone not installed")
class InlineStaticsOthers(unittest.TestCase):
    """inline_statics.verify counts a matched function's own static at the same address (check.py's owned uses,
    passed as `others`) as another symbol there (review of #1221, finding 3)."""

    def test_an_own_static_at_the_address_is_another_symbol(self):
        uses = [inline_statics.Use("0x7100000100", G, "address", GUARD),
                inline_statics.Use("0x7100000200", G, "address", GUARD)]
        own = [inline_statics.Use("0x7100000300", f"{S}@0x7100000300", "address", GUARD)]

        def region(_address, _size=1):
            return "bss"
        ok, _recordable, problems = inline_statics.verify(uses, {}, region, set(), update=True)
        self.assertEqual((ok, problems), ({G: GUARD}, []))
        ok, _recordable, problems = inline_statics.verify(uses, {}, region, set(), update=True, others=own)
        self.assertEqual((ok, [p.reason for p in problems]), ({}, [inline_statics.SHARED]))


if __name__ == "__main__":
    unittest.main()
