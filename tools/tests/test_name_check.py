"""tools/name_check.py: which names point to more than one address. Made-up references; no game data."""

import struct
import unittest

from tools.tests import _path  # noqa: F401
import name_check


class Inconsistent(unittest.TestCase):
    def test_a_name_with_one_address_is_fine(self):
        uses = {("", "_ZN1AD1Ev"): [(0x7100001000, "src/a.cpp", 0x7100002000), (0x7100001000, "src/b.cpp", 0x7100003000)]}
        self.assertEqual(name_check.inconsistent(uses), [])

    def test_the_references_off_the_usual_address_are_reported(self):
        uses = {
            ("", "_ZN1AD1Ev"): [(0x7100001000, "src/a.cpp", 0x7100002000), (0x7100001000, "src/b.cpp", 0x7100003000),
                                (0x7100009000, "src/c.cpp", 0x7100004000)],
            ("", "_ZTV1B"): [(0x7101a00010, "src/a.cpp", 0x7100002000), (0x7101a00090, "src/d.cpp", 0x7100005000),
                             (0x7101a00050, "src/c.cpp", 0x7100004000)],
        }
        self.assertEqual(name_check.inconsistent(uses), [
            # a tie goes to the lowest address; the names with the most stray references come first
            ("_ZTV1B", 0x7101a00010, [(0x7101a00050, "src/c.cpp", 0x7100004000), (0x7101a00090, "src/d.cpp", 0x7100005000)]),
            ("_ZN1AD1Ev", 0x7100001000, [(0x7100009000, "src/c.cpp", 0x7100004000)]),
        ])

    def test_a_local_static_is_compared_within_its_source(self):
        self.assertTrue(name_check.is_local("_ZZ13fn_7100000100vE6holder"))
        self.assertTrue(name_check.is_local("_ZGVZ13fn_7100000100vE6holder"))
        self.assertFalse(name_check.is_local("_ZTV1B"))
        uses = {("src/a.cpp", "_ZZ1fvE1s"): [(0x7101d00000, "src/a.cpp", 0x7100002000)],
                ("src/b.cpp", "_ZZ1fvE1s"): [(0x7101d00040, "src/b.cpp", 0x7100003000)]}
        self.assertEqual(name_check.inconsistent(uses), [])

    def test_a_static_at_two_addresses_in_one_source_fails(self):
        # Review of 2026-12-08, R2-15: a function's own static (external linkage, so compared across sources) whose
        # references all lie in one source fails; an inline function's static that differs between sources is
        # reported only; a file-local static fails.
        uses = {("", "_ZZ1fvE1s"): [(0x7101d00000, "src/a.cpp", 0x7100002000),
                                    (0x7101d00040, "src/a.cpp", 0x7100002000)],
                ("", "_ZZ1gvE1s"): [(0x7101d00100, "src/a.cpp", 0x7100003000),
                                    (0x7101d00140, "src/b.cpp", 0x7100004000)],
                ("src/c.cpp", "_ZZL1hvE1s"): [(0x7101d00200, "src/c.cpp", 0x7100005000),
                                              (0x7101d00240, "src/c.cpp", 0x7100005000)],
                ("", "_ZTV1B"): [(0x7101e00000, "src/a.cpp", 1), (0x7101e00040, "src/b.cpp", 2)]}
        failing, reported = name_check.failing_and_reported(name_check.inconsistent(uses), uses)
        self.assertEqual(sorted(s for s, _a, _r in failing), ["_ZTV1B", "_ZZ1fvE1s", "_ZZL1hvE1s"])
        self.assertEqual([s for s, _a, _r in reported], ["_ZZ1gvE1s"])

    def test_the_destructor_of_a_static_array_is_its_files_own(self):
        """Clang gives every file's the same name: one address in each file, never two in one."""
        name = "__cxx_global_array_dtor"
        self.assertTrue(name_check.file_local(name) and name_check.file_local(name + ".1"))
        uses = {("src/a.cpp", name): [(0x7100001000, "src/a.cpp", 0x7100005000)],
                ("src/b.cpp", name): [(0x7100002000, "src/b.cpp", 0x7100006000)]}
        self.assertEqual(name_check.inconsistent(uses), [])
        uses["src/b.cpp", name].append((0x7100003000, "src/b.cpp", 0x7100007000))
        self.assertEqual([s for s, _a, _r in name_check.inconsistent(uses)], [name])

    def test_two_statics_at_one_address_are_found_the_other_way(self):
        # Issue #1173, on real-shaped symbols: one helper's static spelled in two scopes (base::global and a lifted
        # unit's lift_guard) at one address of .bss is a pair, and so are their two guards at another; a static and
        # its own guard sit at different addresses and are never a pair; the same file-local symbol from two sources
        # is one name; a read-only address (which a linker may fold) and a name that is not a static do not count.
        a, b = "_ZZN4base6global16EnsureStringPoolEvE8s_holder", "_ZZN10lift_guard16EnsureStringPoolEvE8s_holder"
        uses = {("", a): [(0x7101d47110, "src/base/x.cpp", 0x7100006bc8)],
                ("", b): [(0x7101d47110, "src/lifted/lifted_000.cpp", 0x710000b81c)],
                ("", "_ZGV" + a[2:]): [(0x7101d471f8, "src/base/x.cpp", 0x7100006bc8)],
                ("", "_ZGV" + b[2:]): [(0x7101d471f8, "src/lifted/lifted_000.cpp", 0x710000b81c)],
                # one function's static and its own guard, at their two addresses
                ("", "_ZZ4OnlyvE1s"): [(0x7101d47300, "src/a.cpp", 0x7100006000)],
                ("", "_ZGVZ4OnlyvE1s"): [(0x7101d47308, "src/a.cpp", 0x7100006000)],
                ("src/c.cpp", "_ZZL1hvE1t"): [(0x7101d00100, "src/c.cpp", 0x7100004000)],
                ("src/d.cpp", "_ZZL1hvE1t"): [(0x7101d00100, "src/d.cpp", 0x7100005000)],
                ("", "_ZZ1mvE1c"): [(0x7101900000, "src/a.cpp", 0x7100007000)],
                ("", "_ZZ1nvE1c"): [(0x7101900000, "src/b.cpp", 0x7100008000)],
                ("", "_ZTV1B"): [(0x7101d00300, "src/a.cpp", 1)],
                ("", "_ZTV1C"): [(0x7101d00300, "src/b.cpp", 2)]}
        region = {0x7101d47110: "bss", 0x7101d471f8: "bss", 0x7101d47300: "bss", 0x7101d47308: "bss",
                  0x7101d00100: "data", 0x7101900000: "rodata", 0x7101d00300: "data"}.get
        found = name_check.shared(uses, region)
        self.assertEqual([(x, [s for s, _r in syms]) for x, syms in found],
                         [(0x7101d47110, sorted([a, b])), (0x7101d471f8, sorted(["_ZGV" + a[2:], "_ZGV" + b[2:]]))])
        self.assertEqual(found[0][1][0][1], [(0x7101d47110, "src/lifted/lifted_000.cpp", 0x710000b81c)])
        # without the regions, every address counts (the read-only pair too)
        self.assertEqual(len(name_check.shared(uses)), 3)
        # one static at one address, whoever references it, is fine
        self.assertEqual(name_check.shared({("", a): uses[("", a)] * 2}, region), [])

    def test_shared_statics_are_counted_never_recorded(self):
        # The 2026-12-15 friction audit, A31: the ratchet file data/shared_statics.csv and its failure are gone.
        self.assertFalse((name_check.ROOT / "data" / "shared_statics.csv").exists())
        self.assertFalse(hasattr(name_check, "shared_ratchet"))

    def test_base_lists_the_shared_statics_a_changed_source_references(self):
        # --base REF: the addresses one of whose statics a source changed since REF references, to read (a report).
        pair = [("_ZZ1fvE1s", [(0x7101d47110, "src/a.cpp", 0x7100006000)]),
                ("_ZZ1gvE1s", [(0x7101d47110, "src/b.cpp", 0x7100007000)])]
        other = [("_ZZ1hvE1s", [(0x7101d471f8, "src/c.cpp", 0x7100008000)]),
                 ("_ZZ1kvE1s", [(0x7101d471f8, "src/d.cpp", 0x7100009000)])]
        found = [(0x7101d47110, pair), (0x7101d471f8, other)]
        self.assertEqual(name_check.touched(found, {"src/b.cpp", "include/x.h"}), [(0x7101d47110, pair)])
        self.assertEqual(name_check.touched(found, {"src/c.cpp", "src/a.cpp"}), found)
        self.assertEqual(name_check.touched(found, set()), [])

    def test_an_unreadable_base_stops_before_collecting(self):
        from unittest import mock
        with mock.patch.object(name_check, "changed_since", side_effect=RuntimeError("git merge-base failed")), \
                mock.patch.object(name_check, "collect") as collect, \
                mock.patch("sys.argv", ["name_check.py", "--version", "2.1.0", "--base", "no-such-ref"]), \
                mock.patch("builtins.print") as said:
            self.assertEqual(name_check.main(), 2)
        collect.assert_not_called()
        self.assertIn("FAIL name_check: --base no-such-ref: git merge-base failed", said.call_args.args[0])

    def test_a_refusal_while_reading_the_base_fails_with_the_file(self):
        # (review of #1278, round 4: loaded_code.Changed is a RuntimeError, so it was taken for git's failure, exit 2)
        from unittest import mock
        from dread import loaded_code
        refusal = loaded_code.Changed("tools/helper.py: why", again=False)
        with mock.patch.object(name_check, "changed_since", side_effect=refusal), \
                mock.patch.object(name_check, "collect") as collect, \
                mock.patch("sys.argv", ["name_check.py", "--version", "2.1.0", "--base", "origin/main"]), \
                mock.patch("builtins.print") as said:
            self.assertEqual(name_check.main(), 1)
        collect.assert_not_called()
        self.assertEqual(said.call_args.args[0], "FAIL name_check: tools/helper.py: why")

    def test_a_refusal_only_the_last_verify_sees_fails_with_the_file(self):
        # (review of #1278, round 4: a refusal a caller swallowed during the collection set the key to None silently)
        from unittest import mock
        from dread import loaded_code
        check = mock.Mock(load_csv=mock.Mock(return_value=({}, None)))
        refusal = loaded_code.Changed("this process ran code ...: tools/helper.py: why", again=False)
        with mock.patch.dict("sys.modules", {"check": check}), \
                mock.patch.object(name_check, "collect", return_value=({}, {}, lambda a: None)), \
                mock.patch.object(name_check, "collection_key", return_value="key"), \
                mock.patch.object(name_check.loaded_code, "verify", side_effect=refusal), \
                mock.patch.object(name_check, "write_vtables") as write, \
                mock.patch("sys.argv", ["name_check.py", "--version", "2.1.0"]), \
                mock.patch("builtins.print") as said:
            self.assertEqual(name_check.main(), 1)
        write.assert_not_called()
        self.assertEqual(said.call_args.args[0], "FAIL name_check: this process ran code ...: tools/helper.py: why")

    def test_a_thunk_counts_as_its_target(self):
        words = {0x7100001000: 0x14000004, 0x7100001010: 0xD65F03C0, 0x7100002000: 0x17FFFC00}
        sizes = {0x7100001000: 4, 0x7100001010: 4, 0x7100002000: 12}
        self.assertEqual(name_check.through_thunks(0x7100001000, sizes.get, words.get), 0x7100001010)   # b +0x10
        self.assertEqual(name_check.through_thunks(0x7100001010, sizes.get, words.get), 0x7100001010)   # a ret
        self.assertEqual(name_check.through_thunks(0x7100002000, sizes.get, words.get), 0x7100002000)   # 12 bytes

    def test_copies_of_the_same_code_are_one_meaning(self):
        # bl +8; adrp x8; add x8, x8, #0x10; ldr x9, [x8, #8]; ret   and the same at other places with other targets
        a = struct.pack("<5I", 0x94000002, 0x90000008, 0x91004108, 0xF9400509, 0xD65F03C0)
        b = struct.pack("<5I", 0x94000400, 0xB0000048, 0x91012108, 0xF9400509, 0xD65F03C0)
        c = struct.pack("<5I", 0x94000002, 0x90000008, 0x91004108, 0xF9400909, 0xD65F03C0)   # another field offset
        self.assertEqual(name_check.masked(a), name_check.masked(b))
        self.assertNotEqual(name_check.masked(a), name_check.masked(c))
        code = {0x7100001000: name_check.masked(a), 0x7100002000: name_check.masked(b), 0x7100003000: name_check.masked(c)}
        uses = {("", "f"): [(0x7100001000, "src/a.cpp", 1), (0x7100002000, "src/b.cpp", 2)],
                ("", "g"): [(0x7100001000, "src/a.cpp", 1), (0x7100003000, "src/b.cpp", 2)],
                ("", "v"): [(0x7101a00000, "src/a.cpp", 1), (0x7101a00040, "src/b.cpp", 2)]}
        self.assertEqual([s for s, _a, _r in name_check.inconsistent(uses, code.get)], ["g", "v"])
        self.assertEqual(len(name_check.inconsistent(uses)), 3)


if __name__ == "__main__":
    unittest.main()
