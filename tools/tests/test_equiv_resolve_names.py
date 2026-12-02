"""Names tools/equiv_test.py could not resolve, and how they resolve now (2026-12-02).

A dry run of `--minor --unjudged --any-kind` left 43 functions `inconclusive` on "unresolved <name>". Each cause
here has the smallest input that shows it, and the check that a name with no sound address stays unresolved:

  M  an ordinary member declared beside its class with a trailing `// fn_<addr>` comment (an out-of-line
     operator=): the address the comment names, as a constructor's comment already was;
  K  a clone instance called by its instantiation's name (`CRntVector<UnkCloneElem<UnkClone_fn_<addr>, 8>>::GrowAt`):
     the address src/clones/ instantiates that very name at;
  P  a function of the object's own with no address in the original, called directly (an out-of-line copy of an
     inline function the original inlines): run in place, its effects compared with the original's inlined code;
     any other reference to it is still unresolved, and so is the function when a helper names something
     unresolved or the original calls a function ours never names;
  S  function-local statics: an access with writeback moves its base off the address it held (an acquire load
     through it afterwards is of another place), and objects whose first-formed order differs are paired through
     the guard that initialises them.

Synthetic text, hand-assembled words and a fixture compiled with the project compiler: no game data.
"""

import subprocess
import tempfile
import unittest
from pathlib import Path

from tools.tests import _path  # noqa: F401
from tools.tests import test_equiv_calibration as cal
from tools.tests import test_equiv_harness_faults as hf
import buildcfg
import equiv_test
import fetch_toolchains
from dread import asm_labels

try:
    import pcode_emu
except ImportError:  # pyelftools missing
    pcode_emu = None


HEADER = """
struct UnkRef;
// A handle assigned out of line.
struct UnkHandle_a {
    UnkRef* ptr;
    UnkHandle_a& operator=(const UnkHandle_a& o);  // fn_7100002a5c
    UnkHandle_a& operator=(UnkHandle_a&& o);  // fn_7100002b00
    void Reset();  // fn_7100002c00
    UnkHandle_a(const char* name);  // fn_7100002d00
};
struct UnkHandle_b {
    UnkHandle_b& operator=(const UnkHandle_b& o);  // fn_7100003000
};
template <class T>
struct UnkVec {
    void Grow(unsigned n);  // fn_7100004000
};
void FreeFunction(int x);  // fn_7100005000
inline void Body() {
    int Local(int);  // fn_7100006000
}
"""
OTHER = """
struct UnkHandle_b {
    UnkHandle_b& operator=(const UnkHandle_b& o);  // fn_7100003100
};
"""


class M_MemberComments(unittest.TestCase):
    def labels(self, files):
        root = Path(tempfile.mkdtemp())
        for name, text in files.items():
            (root / name).parent.mkdir(parents=True, exist_ok=True)
            (root / name).write_text(text, encoding="utf-8")
        return asm_labels.Labels(root, files=[])

    def test_the_comment_of_a_member_in_a_class_body(self):
        got = {(lab.cls, lab.kind, lab.params, lab.address) for lab in asm_labels.scan_members(HEADER, "a.h")}
        self.assertEqual(got, {("UnkHandle_a", "member:operator=", ("UnkHandle_a&",), 0x7100002A5C),
                               ("UnkHandle_a", "member:operator=", ("UnkHandle_a&&",), 0x7100002B00),
                               ("UnkHandle_a", "member:Reset", (), 0x7100002C00),
                               ("UnkHandle_b", "member:operator=", ("UnkHandle_b&",), 0x7100003000)})
        # (not the constructor, lookup()'s; not a class template's member, a free function or a local declaration)

    def test_lookup_by_symbol_overload_and_scope(self):
        labels = self.labels({"src/a.cpp": HEADER, "include/b.h": OTHER})
        look = labels.lookup_member
        self.assertEqual(look("_ZN11UnkHandle_aaSERKS_", "UnkHandle_a::operator=(UnkHandle_a const&)", "src/a.cpp"),
                         (0x7100002A5C, ""))
        self.assertEqual(look("_ZN11UnkHandle_aaSEOS_", "UnkHandle_a::operator=(UnkHandle_a&&)", "src/a.cpp")[0],
                         0x7100002B00)
        # the object's own source first: its UnkHandle_b, not the header's
        self.assertEqual(look("_ZN11UnkHandle_baSERKS_", "UnkHandle_b::operator=(UnkHandle_b const&)", "src/a.cpp")[0],
                         0x7100003000)
        self.assertEqual(look("_ZN11UnkHandle_baSERKS_", "UnkHandle_b::operator=(UnkHandle_b const&)", "src/c.cpp")[0],
                         0x7100003100)

    def test_what_no_comment_names_stays_unresolved(self):
        labels = self.labels({"src/a.cpp": HEADER})
        look = labels.lookup_member
        # other parameters, another member, a class template's instance, a constructor
        self.assertIsNone(look("_ZN11UnkHandle_aaSERi", "UnkHandle_a::operator=(int&)", "src/a.cpp")[0])
        self.assertIsNone(look("_ZN11UnkHandle_a4DropEv", "UnkHandle_a::Drop()", "src/a.cpp")[0])
        self.assertIsNone(look("_ZN6UnkVecIiE4GrowEj", "UnkVec<int>::Grow(unsigned int)", "src/a.cpp")[0])
        self.assertIsNone(look("_ZN11UnkHandle_aC1EPKc", "UnkHandle_a::UnkHandle_a(char const*)", "src/a.cpp")[0])

    def test_two_addresses_for_one_member_are_ambiguous(self):
        labels = self.labels({"src/a.cpp": OTHER + OTHER.replace("3100", "3200")})
        hit, why = labels.lookup_member("_ZN11UnkHandle_baSERKS_", "UnkHandle_b::operator=(UnkHandle_b const&)",
                                        "src/a.cpp")
        self.assertIsNone(hit)
        self.assertIn("different addresses", why)


CLONES = """
struct UnkClone_fn_7100008a60;
template UnkCloneElem<UnkClone_fn_7100008a60, 16>& base::global::CRntVector<UnkCloneElem<UnkClone_fn_7100008a60, 16>>::GrowAt(u32);
struct UnkClone_fn_71000a53c0;
template void* base::refl_KeyedFind<UnkClone_fn_71000a53c0, 0xc0, 0x18>(char*, const base::UnkStrIdMember*);
template <> struct Traits<UnkClone_fn_71000a53c0> { };
"""


class K_CloneInstances(unittest.TestCase):
    def table(self):
        d = Path(tempfile.mkdtemp())
        (d / "clones_00.cpp").write_text(CLONES, encoding="utf-8")
        return equiv_test.clone_names(d)

    def test_the_instance_by_its_name_template_arguments_by_value(self):
        t = self.table()
        self.assertEqual(equiv_test.clone_address(
            "base::global::CRntVector<UnkCloneElem<UnkClone_fn_7100008a60, 16ul>>::GrowAt(unsigned int)", t),
            0x7100008A60)
        # (its return type, 192u for 0xc0, and a typedef'd parameter spelled otherwise)
        self.assertEqual(equiv_test.clone_address(
            "void* base::refl_KeyedFind<UnkClone_fn_71000a53c0, 192u, 24ul>(char*, base::UnkStrIdMemberOf<g> const*)",
            t), 0x71000A53C0)

    def test_another_member_or_other_arguments_of_the_same_tag_are_not_the_clone(self):
        t = self.table()
        for name in ("base::global::CRntVector<UnkCloneElem<UnkClone_fn_7100008a60, 16ul>>::PushBack(unsigned int)",
                     "base::global::CRntVector<UnkCloneElem<UnkClone_fn_7100008a60, 8ul>>::GrowAt(unsigned int)",
                     "base::global::CRntVector<UnkTunableLine>::GrowAt(unsigned int)"):
            self.assertIsNone(equiv_test.clone_address(name, t), name)


HELPERS = """
extern "C" void fn_7100000900(int*);
static __attribute__((noinline)) void Helper(int* p, int k) { *p += k; fn_7100000900(p); }
extern "C" void fn_7100000100(int* p, int k) { Helper(p, k); Helper(p, k + 1); }
extern "C" void* fn_7100000300() { return (void*)&Helper; }
"""


def resolve(name: str):
    import asmdiff
    m = asmdiff.TARGET_RE.match(asmdiff.strip_params(name))
    return int(m.group(1), 16) if m else None


@unittest.skipUnless(pcode_emu and fetch_toolchains.clang_path(buildcfg.COMPILER).is_file(),
                     "needs the project compiler and pyelftools")
class P_HelpersLoaded(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        d = Path(tempfile.mkdtemp())
        src, cls.obj = d / "helpers.cpp", d / "helpers.o"
        src.write_text(HELPERS, encoding="utf-8")
        subprocess.run(buildcfg.cxx_command(src, cls.obj), check=True)

    def load(self, helpers):
        def anchor(name, section, offset, kind):
            if kind == "STT_FUNC":
                hit = resolve(name)
                return hit + offset if hit is not None else False
            return None
        return pcode_emu.load_object(str(self.obj), resolve, {}, anchor=anchor, helpers=helpers)

    def inside(self, lo, a):
        s, n = lo.functions[a]
        return [x for p, xs in lo.unresolved.items() if s <= p < s + n for x in xs]

    def test_a_direct_call_runs_the_object_s_own_copy(self):
        lo = self.load(True)
        s, n = lo.functions[0x7100000100]
        self.assertEqual(self.inside(lo, 0x7100000100), [])
        calls = {p: h for p, h in lo.helper_calls.items() if s <= p < s + n}
        self.assertTrue(calls)
        starts = {h[0] for h in calls.values()}
        self.assertEqual(len(starts), 1)
        self.assertTrue(all(lo.branch[p] in starts for p in calls))   # the object's own address, kept
        self.assertNotIn(next(iter(starts)), {st for st, _ in lo.functions.values()})   # never registered

    def test_its_address_taken_is_still_unresolved(self):
        lo = self.load(True)
        self.assertTrue(self.inside(lo, 0x7100000300))
        self.assertTrue(all("no address in the original" in x for x in self.inside(lo, 0x7100000300)))

    def test_without_helpers_the_call_is_unresolved_as_before(self):
        lo = self.load(False)
        self.assertTrue(self.inside(lo, 0x7100000100))
        self.assertEqual(lo.helper_calls, {})


class _Lift:
    """A LiftObject's fields helper_verdict reads."""
    def __init__(self, functions, branch, helper_calls, unresolved=None):
        self.functions, self.branch, self.helper_calls = functions, branch, helper_calls
        self.unresolved = unresolved or {}


@unittest.skipIf(pcode_emu is None, "pyelftools or capstone is not installed")
class P_HelperVerdict(unittest.TestCase):
    A, L = 0x7100000000, 0x7200000000   # the original's function; where our object is laid out
    # the original: bl 0x7100000100; ret (the helper's call, inlined)
    ORIG = cal._code([cal.bl(0, 0x100), cal.RET])

    def lift(self, callee=0x7100000100, unresolved=None):
        # ours: bl helper (at L+0x40); the helper calls `callee`
        return _Lift({self.A: (self.L, 0x10)}, {self.L: self.L + 0x40, self.L + 0x44: callee},
                     {self.L: (self.L + 0x40, 0x10, "Helper(int*)")}, unresolved)

    def test_sound_when_ours_names_every_call_the_original_makes(self):
        self.assertIsNone(equiv_test.helper_verdict(self.lift(), self.ORIG, self.A))

    def test_inconclusive_when_the_original_calls_what_ours_never_names(self):
        why = equiv_test.helper_verdict(self.lift(callee=0x7100000200), self.ORIG, self.A)
        self.assertIn("0x7100000100", why)

    def test_inconclusive_when_a_helper_names_something_unresolved(self):
        why = equiv_test.helper_verdict(self.lift(unresolved={self.L + 0x48: ["UnkThing::Missing()"]}), self.ORIG,
                                        self.A)
        self.assertTrue(why.startswith("unresolved UnkThing::Missing()"), why)

    def test_no_helper_nothing_to_say(self):
        lo = _Lift({self.A: (self.L, 0x10)}, {self.L: 0x7100000100}, {})
        self.assertIsNone(equiv_test.helper_verdict(lo, self.ORIG, self.A))


class P_HelperRun(hf._Emulated):
    """The run executes a helper in place: f(p, v) { *p = v; } with the store in a helper of ours."""
    ORIGINAL = [cal.STR_X2_X0, cal.RET]
    # ours: x21 = lr; bl helper; lr = x21; ret; helper: str x2, [x0]; ret
    OURS = [cal.MOV_X21_LR, cal.bl(4, 16), cal.MOV_LR_X21, cal.RET, cal.STR_X2_X0, cal.RET]

    def test_the_helper_s_effects_are_compared_and_agree(self):
        self.assertEqual(self.compare(self.ORIGINAL, self.OURS, ours_as_lift=True), "")

    def test_a_helper_that_does_something_else_differs(self):
        other = self.OURS[:4] + [cal.STR_X3_X1, cal.RET]
        self.assertNotEqual(self.compare(self.ORIGINAL, other, ours_as_lift=True), "")

    def test_no_call_event_for_the_helper(self):
        m = hf.run(self.OURS, as_lift=True)
        self.assertEqual([v for v, _ in m.events if v[0] == "call"], [])


def words(*ws):
    return b"".join(w.to_bytes(4, "little") for w in ws)


def ldr_post(rt, rn, imm):   # ldr xT, [xN], #imm
    return 0xF8400400 | ((imm & 0x1FF) << 12) | (rn << 5) | rt


@unittest.skipIf(pcode_emu is None, "pyelftools or capstone is not installed")
class S_Writeback(unittest.TestCase):
    A = 0x7100000000
    PAGE = A + 0x1000

    def test_an_acquire_load_after_a_post_indexed_access_is_not_of_the_old_address(self):
        from tools.tests.test_equiv_test import adrp, add, ldarb, mov
        # x21 = &object; x23 = x21; ldr x8, [x23], #8 (x23 is now &object + 8: the guard); ldarb w8, [x23]
        code = words(adrp(21, 1), add(21, 21, 0x6F0), mov(23, 21), ldr_post(8, 23, 8), ldarb(8, 23))
        got = equiv_test.original_targets(code, self.A, {}.get)
        self.assertEqual(got, [(self.PAGE + 0x6F0, False, False)])   # (not acquire-loaded)

    def test_without_writeback_it_still_is(self):
        from tools.tests.test_equiv_test import adrp, add, ldarb, mov
        code = words(adrp(21, 1), add(21, 21, 0x6F8), mov(23, 21), ldarb(8, 23))
        self.assertEqual(equiv_test.original_targets(code, self.A, {}.get), [(self.PAGE + 0x6F8, False, True)])


class S_PairedThroughGuards(unittest.TestCase):
    G1, O1, G2, O2 = "_ZGVZ1avE1s", "_ZZ1avE1s", "_ZGVZ1bvE1s", "_ZZ1bvE1s"
    THEIRS = [(0x7172000100, False, True), (0x7172000200, False, True), (0x7172000110, False, False),
              (0x7172000210, False, False)]

    def pair(self, ours, regions):
        return equiv_test.pair_statics(ours, self.THEIRS, lambda s: None, lambda t: True, regions=regions)

    def mine(self, order):
        f = lambda s: ("form", (s, 0, False))   # noqa: E731
        ev = [f(self.G1), ("call", "acq"), f(self.O1), ("call", "rel"), f(self.G2), ("call", "acq"), f(self.O2),
              ("call", "rel")]
        return equiv_test.guard_regions(ev, "acq", "rel", lambda k: equiv_test.is_guard(k[0]))

    def test_objects_formed_in_another_order_pair_through_their_guards(self):
        ours = [(self.G1, 0, False), (self.G2, 0, False), (self.O2, 0, False), (self.O1, 0, False)]
        theirs_r = {(0x7172000100, False): {(0x7172000110, False)}, (0x7172000200, False): {(0x7172000210, False)}}
        self.assertEqual(self.pair(ours, (self.mine(ours), theirs_r)),
                         {self.G1: 0x7172000100, self.G2: 0x7172000200, self.O1: 0x7172000110,
                          self.O2: 0x7172000210})

    def test_a_guard_whose_initialisation_forms_two_candidates_pairs_nothing(self):
        ours = [(self.G1, 0, False), (self.G2, 0, False), (self.O2, 0, False), (self.O1, 0, False)]
        theirs_r = {(0x7172000100, False): {(0x7172000110, False), (0x7172000210, False)},
                    (0x7172000200, False): {(0x7172000210, False)}}
        self.assertEqual(self.pair(ours, (self.mine(ours), theirs_r)), {})

    def test_two_guards_initialising_one_object_pair_nothing(self):
        ours = [(self.G1, 0, False), (self.G2, 0, False), (self.O2, 0, False), (self.O1, 0, False)]
        theirs_r = {(0x7172000100, False): {(0x7172000210, False)}, (0x7172000200, False): {(0x7172000210, False)}}
        self.assertEqual(self.pair(ours, (self.mine(ours), theirs_r)), {})


if __name__ == "__main__":
    unittest.main()
