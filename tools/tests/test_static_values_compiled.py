"""The static-value comparison (check.static_values, asmdiff.compare_static; review of 2026-12-08, R2-16) on the
project compiler's own output, for the two paths today's tree never reaches (issue #1172): a static whose initial
value is not zero (in .data) and one with a field the linker fills (a pointer to a function, relocated). The
objects come from compiling a few lines written here; the "original" is made up, with no game data. Skipped without
the project compiler."""

import struct
import subprocess
import tempfile
import unittest
from pathlib import Path

from tools.tests import _path  # noqa: F401
import buildcfg
import fetch_toolchains

try:
    import asmdiff
except ImportError:  # pyelftools missing
    asmdiff = None

SOURCE = """
extern "C" void fn_7100000200(int*);
extern "C" void fn_7100000300();
struct Hook { void (*fn)(); int n; };
inline int* Counter() { static int s = 5; return &s; }
inline Hook* Hooks() { static Hook h = {&fn_7100000300, 7}; return &h; }
extern "C" void fn_7100000100() { fn_7100000200(Counter()); Hooks()->n++; }
"""
S = "_ZZ7CountervE1s"
H = "_ZZ5HooksvE1h"
AT_S, AT_H, CALLEE = 0x7101500000, 0x7101500010, 0x7100000300


class Original:
    """The original's writable data at AT_S and AT_H: `memory` its bytes, `cells` what each relocated 8-byte cell
    holds (by the module's own relocation)."""

    def __init__(self, memory: dict[int, bytes], cells: dict[int, int]):
        self.memory, self.cells = memory, cells

    def region(self, address, size=1):
        return "data" if 0x7101500000 <= address and address + size <= 0x7101501000 else None

    def data_at(self, address, size):
        for at, data in self.memory.items():
            if at <= address and address + size <= at + len(data):
                return data[address - at:address - at + size]
        return None

    def got_slot(self, slot):
        return self.cells.get(slot), None


@unittest.skipUnless(asmdiff and fetch_toolchains.clang_path(buildcfg.COMPILER).is_file(),
                     "needs the project compiler and pyelftools")
class CompiledStatics(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        d = Path(tempfile.mkdtemp())
        src, obj = d / "statics.cpp", d / "statics.o"
        src.write_text(SOURCE, encoding="utf-8")
        subprocess.run(buildcfg.cxx_command(src, obj), check=True)
        cls.statics = {}
        asmdiff.read_object(obj, cls.statics)

    def resolve(self, symbol):
        return CALLEE if symbol == "fn_7100000300" else None

    def compare(self, symbol, memory, cells=None):
        return asmdiff.compare_static(self.statics[symbol], Original(memory, cells or {}),
                                      AT_S if symbol == S else AT_H, self.resolve)

    def test_the_compiler_emits_a_non_zero_static_and_a_relocated_one(self):
        s, h = self.statics[S], self.statics[H]
        self.assertEqual((s.kind, s.data, s.relocs), ("data", struct.pack("<i", 5), {}))
        self.assertEqual(h.kind, "data")
        (off, r), = h.relocs.items()
        self.assertEqual((off, r.symbol, r.addend), (0, "fn_7100000300", 0))
        self.assertEqual(h.data[8:12], struct.pack("<i", 7))

    def test_a_non_zero_value_is_compared(self):
        self.assertIsNone(self.compare(S, {AT_S: struct.pack("<i", 5)}))
        why = self.compare(S, {AT_S: struct.pack("<i", 7)})
        self.assertIn("the initial bytes differ at +0x0", why)

    def test_a_relocated_field_is_compared_by_its_target(self):
        theirs = {AT_H: bytes(8) + struct.pack("<iI", 7, 0)}   # the cell itself holds zeros; its relocation, CALLEE
        self.assertIsNone(self.compare(H, theirs, {AT_H: CALLEE}))
        why = self.compare(H, theirs, {AT_H: CALLEE + 4})
        self.assertIn("names 0x7100000300, the original's holds 0x7100000304", why)
        why = self.compare(H, {AT_H: bytes(8) + struct.pack("<iI", 8, 0)}, {AT_H: CALLEE})
        self.assertIn("the initial bytes differ at +0x8", why)


if __name__ == "__main__":
    unittest.main()
