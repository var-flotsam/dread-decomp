"""check.py's verification of calls to template instances (owner, 2026-12-11, issue #1188: no relocation-ceiling
class; check.py checks them): a call whose symbol resolves to no address is compared with the address of the
instance's own matched definition elsewhere in the tree (check.instance_calls, instance_definitions,
verify_instances, with_instances). A call whose instance the tree does not define and match stays unchecked, of class
template-call, which data/reloc_classes.csv does not approve. Hand-assembled objects and a made-up original; no game
data."""

import struct
import unittest
from collections import Counter
from unittest import mock

from tools.tests import _path  # noqa: F401
from dread import reloc_ceiling, special_copies

try:
    import asmdiff
    import check
except ImportError:  # pyelftools missing
    asmdiff = check = None

INSTANCE = "_ZN4test4FindI21UnkRefl_fn_7100000500EEPvv"    # void* test::Find<UnkRefl_fn_7100000500>()
INSTANCE_NAME = "void* test::Find<UnkRefl_fn_7100000500>"
OTHER = "_ZN4test4FindI14UnkRefl_OtherAEEPvv"               # void* test::Find<UnkRefl_OtherA>(): no address
OTHER_NAME = "void* test::Find<UnkRefl_OtherA>"
PLAIN = "_ZN4test5PlainEv"                                   # test::Plain(): not a template
CALLER, DEF, ELSEWHERE, IMPORT = 0x7100000100, 0x7100000500, 0x7100000600, 0x7100000900
RET, NOP = 0xD65F03C0, 0xD503201F
FULL = {INSTANCE: INSTANCE_NAME + "()", OTHER: OTHER_NAME + "()", PLAIN: "test::Plain()",
        "fn_7100000100": "fn_7100000100", "fn_7100000600": "fn_7100000600", "fn_7100000a00": "fn_7100000a00"}
WRONG_CALLEE = 0x7100000a00   # what a definition's own callee names where the original calls ELSEWHERE


def bl(pc: int, target: int) -> int:
    return 0x94000000 | ((target - pc) // 4) & 0x3FFFFFF


class Original:
    """The caller at CALLER: `bl call_target; ret`; the instance at DEF and another function at ELSEWHERE: `ret`.
    IMPORT is a PLT stub of `import_name`."""

    def __init__(self, call_target: int = DEF, import_name: str | None = None, def_code: bytes | None = None):
        self.code = {CALLER: struct.pack("<2I", bl(CALLER, call_target), RET),
                     DEF: def_code or struct.pack("<I", RET), ELSEWHERE: struct.pack("<I", RET)}
        self.sizes = {a: len(c) for a, c in self.code.items()}
        self.import_name = import_name

    def function(self, address: int) -> bytes:
        return self.code[address]

    def plt_import(self, address: int):
        return self.import_name if address == IMPORT else None


class NoLabels:
    def lookup(self, symbol, demangled, source):
        return None, "no declaration names its address"


def caller(symbol: str = INSTANCE, kind: int | None = None) -> "asmdiff.ObjFunction":
    """fn_7100000100: bl (or b) `symbol`, then ret."""
    kind = kind or asmdiff.CALL26
    return asmdiff.ObjFunction("fn_7100000100", struct.pack("<2I", 0x94000000, RET),
                               {0: asmdiff.ObjReloc(kind, symbol, 0, bind="undefined")})


def definition(symbol: str = INSTANCE, insn: int = RET) -> "asmdiff.ObjFunction":
    """The instance's own definition: one instruction; it maps to DEF through its tag."""
    return asmdiff.ObjFunction(symbol, struct.pack("<I", insn), {})


@unittest.skipIf(asmdiff is None, "pyelftools not installed")
class InstanceCalls(unittest.TestCase):
    def entries(self, functions, original, name="caller"):
        """diff_entries of one made-up object, as check.py caches it."""
        with mock.patch.object(special_copies, "rows", return_value={}), \
                mock.patch.object(check, "labels", return_value=NoLabels()):
            return check.diff_entries(check.ROOT / "src" / "test" / f"{name}.cpp", functions, dict(FULL), original,
                                      {"fn_7100000100": [CALLER]}, False)

    def tree(self, original, *objects):
        """[(source, entry)] of the objects (name -> functions) as run() sees them."""
        out = []
        for name, functions in objects:
            src = check.ROOT / "src" / name
            out += [(src, e) for e in self.entries(functions, original, name.replace("/", "_"))]
        return out

    def verify(self, tree, skip=()):
        """(checked, unchecked, unresolved, wrong) of the caller's entry once run() has verified its calls."""
        instances = check.verify_instances(tree, list(skip))
        e = next(e for _src, e in tree if e["address"] == CALLER)
        checked, unchecked, unresolved = check.with_statics(e, {})
        wrong = check.with_instances(e, instances, checked, unchecked, unresolved)
        return checked, +unchecked, unresolved, wrong

    def test_the_call_is_recorded_with_the_originals_target(self):
        e, = self.entries([caller()], Original())
        self.assertEqual(e["unresolved"], [["call", INSTANCE_NAME]])
        self.assertEqual(e["calls"], [[0, INSTANCE, "call", 0, DEF, INSTANCE_NAME]])

    def test_a_call_to_the_matched_instance_is_checked(self):
        original = Original()
        tree = self.tree(original, ("game/caller.cpp", [caller()]), ("reflection_statics/s.cpp", [definition()]))
        checked, unchecked, unresolved, wrong = self.verify(tree)
        self.assertEqual((checked["instance"], unchecked, unresolved, wrong), (1, Counter(), [], []))

    def test_a_jump_to_the_matched_instance_is_checked(self):
        original = Original()
        tree = self.tree(original, ("game/caller.cpp", [caller(kind=asmdiff.JUMP26)]),
                         ("reflection_statics/s.cpp", [definition()]))
        checked, unchecked, _unresolved, wrong = self.verify(tree)
        self.assertEqual((checked["instance"], unchecked, wrong), (1, Counter(), []))

    def test_a_call_the_original_makes_elsewhere_is_a_mismatch(self):
        original = Original(call_target=ELSEWHERE)
        tree = self.tree(original, ("game/caller.cpp", [caller()]), ("reflection_statics/s.cpp", [definition()]))
        checked, unchecked, unresolved, wrong = self.verify(tree)
        self.assertEqual([(m.kind, m.expected, m.actual) for m in wrong], [("instance", DEF, ELSEWHERE)])
        self.assertEqual((checked["instance"], unchecked, unresolved), (0, Counter(), []))
        line = check.reloc_line(f"{CALLER:#x}", wrong[0], {}, check.ROOT / "src" / "game" / "caller.cpp")
        self.assertTrue(line.startswith(f"RELOC  {CALLER:#x}  {INSTANCE_NAME}: ") and "instance" in line, line)

    def test_an_instance_the_tree_does_not_define_stays_unchecked(self):
        original = Original()
        for tree in (self.tree(original, ("game/caller.cpp", [caller()])),
                     self.tree(original, ("game/caller.cpp", [caller(OTHER)]),
                               ("reflection_statics/s.cpp", [definition(OTHER)]))):   # maps to no address
            checked, unchecked, unresolved, wrong = self.verify(tree)
            self.assertEqual((checked["instance"], unchecked["unresolved"], wrong), (0, 1, []))
            found, problems = reloc_ceiling.classify(unchecked, unresolved, [], [], set(), [], False)
            self.assertEqual(found, Counter({reloc_ceiling.TEMPLATE_CALL: 1}))
            table = reloc_ceiling.parse_classes((reloc_ceiling.CLASSES_PATH).read_text(encoding="utf-8"))
            self.assertTrue(reloc_ceiling.refusals(found, problems, {reloc_ceiling.TEMPLATE_CALL}, table))

    def test_an_instance_that_does_not_match_stays_unchecked(self):
        original = Original()
        tree = self.tree(original, ("game/caller.cpp", [caller()]),
                         ("reflection_statics/s.cpp", [definition(insn=NOP)]))
        _checked, unchecked, _unresolved, wrong = self.verify(tree)
        self.assertEqual((unchecked["unresolved"], wrong), (1, []))

    def test_an_instance_defined_twice_needs_every_definition_to_match(self):
        """Two sources defining the instance at one address: a real run also fails it as a DUPLICATE (run(), on
        the sources that define one address); the instance check only must not lean on either definition alone."""
        original = Original()
        tree = self.tree(original, ("game/caller.cpp", [caller()]), ("reflection_statics/s.cpp", [definition()]),
                         ("game/other.cpp", [definition(insn=NOP)]))
        self.assertEqual(len({src for src, e in tree if e["address"] == DEF}), 2)   # the DUPLICATE condition
        _checked, unchecked, _unresolved, wrong = self.verify(tree)
        self.assertEqual((unchecked["unresolved"], wrong), (1, []))
        tree = self.tree(original, ("game/caller.cpp", [caller()]), ("reflection_statics/s.cpp", [definition()]),
                         ("game/other.cpp", [definition()]))
        self.assertEqual(len({src for src, e in tree if e["address"] == DEF}), 2)   # a DUPLICATE all the same
        checked, unchecked, _unresolved, wrong = self.verify(tree)
        self.assertEqual((checked["instance"], unchecked, wrong), (1, Counter(), []))

    def test_a_definition_with_a_wrong_relocation_stands_for_nothing(self):
        original = Original(def_code=struct.pack("<2I", bl(DEF, ELSEWHERE), RET))   # the original's calls 0x...600
        wrong_callee = asmdiff.ObjFunction(INSTANCE, struct.pack("<2I", 0x94000000, RET),
                                           {0: asmdiff.ObjReloc(asmdiff.CALL26, "fn_7100000a00", 0, bind="undefined")})
        tree = self.tree(original, ("game/caller.cpp", [caller()]), ("reflection_statics/s.cpp", [wrong_callee]))
        definer = next(e for _src, e in tree if e["address"] == DEF)
        self.assertTrue(definer["matching"])   # bytes match; check_relocs finds the callee wrong
        self.assertEqual([(m["kind"], m["expected"], m["actual"]) for m in definer["mismatches"]],
                         [("call26", WRONG_CALLEE, ELSEWHERE)])
        _checked, unchecked, _unresolved, wrong = self.verify(tree)
        self.assertEqual((unchecked["unresolved"], wrong), (1, []))

    def test_a_definition_whose_own_instance_call_is_wrong_stands_for_nothing(self):
        original = Original()
        tree = self.tree(original, ("game/caller.cpp", [caller()]), ("reflection_statics/s.cpp", [definition()]))
        definer = next(e for _src, e in tree if e["address"] == DEF)
        definer["calls"] = [[0, INSTANCE, "call", 0, ELSEWHERE, INSTANCE_NAME]]   # it calls itself elsewhere
        self.assertNotIn(INSTANCE, check.verify_instances(tree, []))
        _checked, unchecked, _unresolved, wrong = self.verify(tree)
        self.assertEqual((unchecked["unresolved"], wrong), (1, []))

    def test_a_definition_in_an_identification_sample_is_not_counted(self):
        original = Original()
        tree = self.tree(original, ("game/caller.cpp", [caller()]), ("compiler_id/s.cpp", [definition()]))
        _checked, unchecked, _unresolved, wrong = self.verify(tree, skip=[check.ROOT / "src" / "compiler_id"])
        self.assertEqual((unchecked["unresolved"], wrong), (1, []))

    def test_only_unresolved_calls_to_template_instances_are_recorded(self):
        e, = self.entries([caller(PLAIN)], Original())   # not a template: stays unresolved, class other
        self.assertEqual((e["unresolved"], e["calls"]), ([["call", "test::Plain"]], []))
        e, = self.entries([caller()], Original(call_target=IMPORT, import_name=INSTANCE))   # through the PLT
        self.assertEqual((e["unresolved"], e["calls"]), ([], []))
        self.assertEqual(e["checked"], {"call26-plt": 1})
        e1, e2 = self.entries([caller(), definition()], Original())   # the object defines it: checked there
        self.assertEqual((e1["unresolved"], e1["calls"], e1["checked"]), ([], [], {"call26": 1}))

    def test_the_template_call_class_and_the_recorded_calls_agree(self):
        for use, name, want in (("call", INSTANCE_NAME, True), ("jump", INSTANCE_NAME, True),
                                ("got", INSTANCE_NAME, False), ("call", "test::Plain", False),
                                ("call", "test::Foo<int>::~Foo", False)):
            self.assertEqual(reloc_ceiling.is_template_call(use, name), want, (use, name))


if __name__ == "__main__":
    unittest.main()
