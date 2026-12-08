"""tools/dread/symbolic.py's proof on hand-assembled instruction words (no game data, no compiler).

Each case is a pair (original, ours) written for this test, placed at address 0; a `bl` or `b` to a far address
stands for a call or tail call (the two versions name the same absolute target from different offsets). Every
pair that differs in behaviour must be refused: the reviewer's reproducers of the reviews of #830, #838 and
#844 (statement order: a load or a store moved across a store or a call, two stores or calls swapped; the
renaming walk's attacks) and the controls; every genuine reordering listed must be proved."""

import struct
import types
import unittest
from pathlib import Path
from unittest import mock

from tools.tests import _path  # noqa: F401

try:
    from dread import symbolic
    import capstone  # noqa: F401
except ImportError:  # capstone missing
    symbolic = None
try:
    import equiv_test
    import asmdiff
except ImportError:  # (their optional imports)
    equiv_test = None

V0 = [("v", 0)]
X0X1 = frozenset({("x", 0), ("x", 1)})
X0X1X2 = X0X1 | {("x", 2)}

# (name, original, ours, proved?)
CASES = [
    # --- genuine reorderings: proved
    ("independent register computations swapped",   # add x8, x0, #1; add x9, x1, #2; add x0, x8, x9
     [0x91000408, 0x91000829, 0x8b090100, 0xd65f03c0],
     [0x91000829, 0x91000408, 0x8b090100, 0xd65f03c0], True),
    ("two loads swapped",                           # ldr x8, [x0]; ldr x9, [x1]; sub x0, x8, x9
     [0xf9400008, 0xf9400029, 0xcb090100, 0xd65f03c0],
     [0xf9400029, 0xf9400008, 0xcb090100, 0xd65f03c0], True),
    ("a load moved across register arithmetic",     # ldr x8, [x0]; add x9, x1, #1; mul x0, x8, x9
     [0xf9400008, 0x91000429, 0x9b097d00, 0xd65f03c0],
     [0x91000429, 0xf9400008, 0x9b097d00, 0xd65f03c0], True),
    ("integer operands commuted",                   # ldr x8, [x0]; ldr x9, [x1]; add x0, x8, x9 (x8, x9 swapped)
     [0xf9400008, 0xf9400029, 0x8b090100, 0xd65f03c0],
     [0xf9400009, 0xf9400028, 0x8b090100, 0xd65f03c0], True),
    ("a dead temporary",                            # add x9, x1, #1 (dead), and x10 in ours
     [0x91000429, 0x91000400, 0xd65f03c0],
     [0x91000400, 0x9100042a, 0xd65f03c0], True),
    ("loads swapped before a store and a call",     # frame; ldr x8, [x0]; ldr x9, [x0, #8]; str x9, [x8]; bl
     [0xa9bf7bfd, 0x910003fd, 0xf9400008, 0xf9400409, 0xf9000109, 0x94004003, 0xa8c17bfd, 0xd65f03c0],
     [0xa9bf7bfd, 0x910003fd, 0xf9400409, 0xf9400008, 0xf9000109, 0x94004003, 0xa8c17bfd, 0xd65f03c0], True),
    ("an inverted branch, the blocks laid out the other way",   # cmp w8, #3; b.eq / b.ne
     [0xb9400008, 0x71000d1f, 0x54000060, 0x52800020, 0xd65f03c0, 0x52800040, 0xd65f03c0],
     [0xb9400008, 0x71000d1f, 0x54000061, 0x52800040, 0xd65f03c0, 0x52800020, 0xd65f03c0], True),
    ("a loop, renamed and reordered",               # sum of x1 words at x0
     [0xaa1f03e8, 0xf8408409, 0x8b090108, 0xf1000421, 0x54ffffa1, 0xaa0803e0, 0xd65f03c0],
     [0xaa1f03e9, 0xf8408408, 0xf1000421, 0x8b080129, 0x54ffffa1, 0xaa0903e0, 0xd65f03c0], True),
    ("cbz against cbnz",
     [0xb4000060, 0xf9400000, 0xd65f03c0, 0xaa0103e0, 0xd65f03c0],
     [0xb5000060, 0xaa0103e0, 0xd65f03c0, 0xf9400000, 0xd65f03c0], True),
    ("a renaming carried through a block that does not touch it",
     [0xaa0003e8, 0xaa0103e9, 0xb4000082, 0xb4000063, 0xcb090100, 0xd65f03c0, 0xaa1f03e0, 0xd65f03c0],
     [0xaa0003e9, 0xaa0103e8, 0xb4000082, 0xb4000063, 0xcb080120, 0xd65f03c0, 0xaa1f03e0, 0xd65f03c0], True),
    ("stores to disjoint fields swapped",           # str w1, [x0, #8]; str x2, [x0, #16]
     [0xb9000801, 0xf9000802, 0xd65f03c0],
     [0xf9000802, 0xb9000801, 0xd65f03c0], True),
    ("a load moved across a store to a disjoint field",   # str x1, [x0, #8]; ldr x0, [x0, #16]
     [0xf9000401, 0xf9400800, 0xd65f03c0],
     [0xf9400808, 0xf9000401, 0xaa0803e0, 0xd65f03c0], True),
    ("stores through an added base and the base, disjoint",   # add x8, x0, #16; [x0, #8] and [x8]
     [0x91004008, 0xf9000401, 0xf9000102, 0xd65f03c0],
     [0x91004008, 0xf9000102, 0xf9000401, 0xd65f03c0], True),
    ("a compare swapped with its condition",        # cmp x0, x1; b.gt / cmp x1, x0; b.lt
     [0xeb01001f, 0x5400006c, 0xaa1f03e0, 0xd65f03c0, 0xaa0203e0, 0xd65f03c0],
     [0xeb00003f, 0x5400006b, 0xaa1f03e0, 0xd65f03c0, 0xaa0203e0, 0xd65f03c0], True),
    ("a float compare swapped, on equality",        # fcmp s0, s1; b.eq / fcmp s1, s0; b.eq
     [0x1e212000, 0x54000060, 0xaa1f03e0, 0xd65f03c0, 0xaa0203e0, 0xd65f03c0],
     [0x1e202020, 0x54000060, 0xaa1f03e0, 0xd65f03c0, 0xaa0203e0, 0xd65f03c0], True),
    ("an fmov immediate and an lsl write all of their register",   # v0 and x9 hold no value at the entry
     [0x1e2c1000, 0xbd400001, 0x1e212800, 0xd37df029, 0x91000520, 0xd65f03c0],
     [0xbd400001, 0x1e2c1000, 0xd37df029, 0x1e212800, 0x91000520, 0xd65f03c0], True),
    # --- refused
    ("a load moved across a store",                 # ldr x8, [x1]; str x2, [x0]
     [0xf9400028, 0xf9000002, 0xaa0803e0, 0xd65f03c0],
     [0xf9000002, 0xf9400028, 0xaa0803e0, 0xd65f03c0], False),
    ("a load moved across a call",
     [0xa9bf7bfd, 0x910003fd, 0xaa0003f4, 0xf9400293, 0x94004004, 0xaa1303e0, 0xa8c17bfd, 0xd65f03c0],
     [0xa9bf7bfd, 0x910003fd, 0xaa0003f4, 0x94004005, 0xf9400293, 0xaa1303e0, 0xa8c17bfd, 0xd65f03c0], False),
    ("two stores swapped",                          # str x1, [x0]; str x2, [x3]
     [0xf9000001, 0xf9000062, 0xd65f03c0],
     [0xf9000062, 0xf9000001, 0xd65f03c0], False),
    ("a store moved across a call",
     [0xa9bf7bfd, 0x910003fd, 0xf9000041, 0x94004003, 0xa8c17bfd, 0xd65f03c0],
     [0xa9bf7bfd, 0x910003fd, 0x94004004, 0xf9000041, 0xa8c17bfd, 0xd65f03c0], False),
    ("two calls swapped",
     [0xa9bf7bfd, 0x910003fd, 0x94004004, 0x94004004, 0xa8c17bfd, 0xd65f03c0],
     [0xa9bf7bfd, 0x910003fd, 0x94004005, 0x94004003, 0xa8c17bfd, 0xd65f03c0], False),
    ("a float add with its operands swapped",       # fadd s0, s0, s1 / fadd s0, s1, s0
     [0x1e212800, 0xd65f03c0],
     [0x1e202820, 0xd65f03c0], False),
    ("a compare of another width",                  # cmp w0, #0 / cmp x0, #0
     [0x7100001f, 0x1a9f17e0, 0xd65f03c0],
     [0xf100001f, 0x1a9f17e0, 0xd65f03c0], False),
    ("another branch target",
     [0xb4000040, 0xaa0103e0, 0xd65f03c0],
     [0xb4000020, 0xaa0103e0, 0xd65f03c0], False),
    ("a live-out register that differs at a join",
     [0xaa0003e8, 0xb4000042, 0xaa0103e8, 0xaa0803e0, 0xd65f03c0],
     [0xaa0003e8, 0xb4000042, 0xaa0103e9, 0xaa0803e0, 0xd65f03c0], False),
    ("a loop's registers swapped on the back edge",
     [0xaa0003e8, 0xaa0103e9, 0x8b090108, 0xd1000442, 0xb5ffffc2, 0xaa0803e0, 0xd65f03c0],
     [0xaa0003e8, 0xaa0103e9, 0x8b080129, 0xd1000442, 0xb5ffffc2, 0xaa0903e0, 0xd65f03c0], False),
    ("a renaming carried through a block that does not touch it, then broken",
     [0xaa0003e8, 0xaa0103e9, 0xb4000082, 0xb4000063, 0xaa0803e0, 0xd65f03c0, 0xaa1f03e0, 0xd65f03c0],
     [0xaa0003e9, 0xaa0103e8, 0xb4000082, 0xb4000063, 0xaa0803e0, 0xd65f03c0, 0xaa1f03e0, 0xd65f03c0], False),
    ("stores to overlapping fields swapped",        # str x1, [x0, #8]; str w2, [x0, #12]
     [0xf9000401, 0xb9000c02, 0xd65f03c0],
     [0xb9000c02, 0xf9000401, 0xd65f03c0], False),
    ("a load moved across a store to an overlapping field",
     [0xf9000401, 0xb9400c00, 0xd65f03c0],
     [0xb9400c08, 0xf9000401, 0x2a0803e0, 0xd65f03c0], False),
    ("stores through an added base and the base, overlapping",
     [0x91003008, 0xf9000401, 0xb9000102, 0xd65f03c0],
     [0x91003008, 0xb9000102, 0xf9000401, 0xd65f03c0], False),
    ("stores through two bases swapped",            # str x1, [x0]; str x2, [x3, #8]
     [0xf9000001, 0xf9000462, 0xd65f03c0],
     [0xf9000462, 0xf9000001, 0xd65f03c0], False),
    ("a post-index write-back against the old base",
     [0xf8008401, 0xf9000002, 0xd65f03c0],
     [0xf9000402, 0xf9000001, 0xd65f03c0], False),
    ("a store moved across a release store to a disjoint field",   # str x1, [x0, #8]; stlr x2, [x0]
     [0xf9000401, 0xc89ffc02, 0xd65f03c0],
     [0xc89ffc02, 0xf9000401, 0xd65f03c0], False),
    ("a compare swapped without its condition",
     [0xeb01001f, 0x5400006c, 0xaa1f03e0, 0xd65f03c0, 0xaa0203e0, 0xd65f03c0],
     [0xeb00003f, 0x5400006c, 0xaa1f03e0, 0xd65f03c0, 0xaa0203e0, 0xd65f03c0], False),
    ("a float compare swapped, on an order (unordered differs)",
     [0x1e212000, 0x5400006c, 0xaa1f03e0, 0xd65f03c0, 0xaa0203e0, 0xd65f03c0],
     [0x1e202020, 0x5400006b, 0xaa1f03e0, 0xd65f03c0, 0xaa0203e0, 0xd65f03c0], False),
    # the review of #838 and #844 (round 1): a store or a call moved
    ("B1 a store to p+16 moved across a load from q",
     [0xf9000802, 0xf9400020, 0xd65f03c0],
     [0xf9400028, 0xf9000802, 0xaa0803e0, 0xd65f03c0], False),
    ("B2 a 32-bit store to p+4 moved across a load from q",
     [0xb9000402, 0xb9400020, 0xd65f03c0],
     [0xb9400028, 0xb9000402, 0xaa0803e0, 0xd65f03c0], False),
    ("B3 a store through one member pointer moved across a load through another",
     [0xf9400008, 0xf9400409, 0xf9000102, 0xf9400120, 0xd65f03c0],
     [0xf9400008, 0xf9400409, 0xf940012a, 0xf9000102, 0xaa0a03e0, 0xd65f03c0], False),
    ("B4 set, call, reset: the first store moved after the call",
     [0xaa1e03f5, 0xaa0003f3, 0xf9000262, 0x94004004, 0xf9000263, 0xaa1503fe, 0xd65f03c0],
     [0xaa1e03f5, 0xaa0003f3, 0x94004005, 0xf9000262, 0xf9000263, 0xaa1503fe, 0xd65f03c0], False),
    ("B5 set, call, reset through a member pointer",
     [0xaa1e03f5, 0xf9400013, 0xf9000262, 0x94004004, 0xf9000263, 0xaa1503fe, 0xd65f03c0],
     [0xaa1e03f5, 0xf9400013, 0x94004005, 0xf9000262, 0xf9000263, 0xaa1503fe, 0xd65f03c0], False),
    ("B6 two calls swapped",
     [0xaa1e03f5, 0x94004004, 0x94004004, 0xaa1503fe, 0xd65f03c0],
     [0xaa1e03f5, 0x94004005, 0x94004003, 0xaa1503fe, 0xd65f03c0], False),
    ("B7 a local whose address escaped, read before or after a second call",
     [0xaa1e03f5, 0xd10043ff, 0x910003f3, 0xaa1303e0, 0x94004007, 0x94004007, 0xf9400274, 0x910043ff, 0xaa1403e0,
      0xaa1503fe, 0xd65f03c0],
     [0xaa1e03f5, 0xd10043ff, 0x910003f3, 0xaa1303e0, 0x94004007, 0xf9400274, 0x94004006, 0x910043ff, 0xaa1403e0,
      0xaa1503fe, 0xd65f03c0], False),
    # round 2
    ("T1 an indexed store moved across a load from q",
     [0x92400463, 0xf8237802, 0xf9400020, 0xd65f03c0],
     [0x92400463, 0xf9400028, 0xf8237802, 0xaa0803e0, 0xd65f03c0], False),
    ("T2 a store to a global's address moved across a load from p",
     [0xd2830009, 0xf9000122, 0xf9400020, 0xd65f03c0],
     [0xd2830009, 0xf9400028, 0xf9000122, 0xaa0803e0, 0xd65f03c0], False),
    ("T4 a store through an added address moved across a load from q",
     [0x91008008, 0xf9000102, 0xf9400020, 0xd65f03c0],
     [0x91008008, 0xf9400029, 0xf9000102, 0xaa0903e0, 0xd65f03c0], False),
    ("T5 a store through the ninth member pointer moved across a load through the first",
     [0xf9400008, 0xf9400409, 0xf940080a, 0xf9400c0b, 0xf940100c, 0xf940140d, 0xf940180e, 0xf9401c0f, 0xf9402010,
      0xf9000202, 0xf9400100, 0xd65f03c0],
     [0xf9400008, 0xf9400409, 0xf940080a, 0xf9400c0b, 0xf940100c, 0xf940140d, 0xf940180e, 0xf9401c0f, 0xf9402010,
      0xf9400111, 0xf9000202, 0xaa1103e0, 0xd65f03c0], False),
    # round 3
    ("N1 a store on a rarely taken path, a load moved before the branch",
     [0x39402009, 0x51016929, 0x35000049, 0xf9000802, 0xf9400028, 0xaa0803e0, 0xd65f03c0],
     [0xf9400028, 0x39402009, 0x51016929, 0x35000049, 0xf9000802, 0xaa0803e0, 0xd65f03c0], False),
    ("N5 a[i] = v; return a[j]: reordered",
     [0x92401c63, 0x92401c84, 0xf8237802, 0xf8647808, 0xaa0803e0, 0xd65f03c0],
     [0x92401c63, 0x92401c84, 0xf8647808, 0xf8237802, 0xaa0803e0, 0xd65f03c0], False),
    ("N3 a store through a pointer a callee returned, moved across a load",
     [0xaa1e03f5, 0xaa0103f3, 0xaa0203f4, 0x94004006, 0xf9000014, 0xf9400268, 0xaa0803e0, 0xaa1503fe, 0xd65f03c0],
     [0xaa1e03f5, 0xaa0103f3, 0xaa0203f4, 0x94004006, 0xf9400268, 0xf9000014, 0xaa0803e0, 0xaa1503fe, 0xd65f03c0],
     False),
    # the review of #830: the renaming walk's attacks, and its controls
    ("svc", [0xd4000001, 0xaa0103e0, 0xd65f03c0], [0xd4000001, 0xaa0203e0, 0xd65f03c0], False),
    ("stxr status", [0xc85f7c03, 0x91000463, 0xc8087c03, 0x35ffffa8, 0xaa0803e0, 0xd65f03c0],
     [0xc85f7c03, 0x91000463, 0xc8097c03, 0x35ffffa8, 0xaa0803e0, 0xd65f03c0], False),
    ("stlxp status", [0xc8288801, 0x2a0803e0, 0xd65f03c0], [0xc8298801, 0x2a0803e0, 0xd65f03c0], False),
    ("a save slot escapes (str, add x0, sp)",
     [0xa9be7bfd, 0xf9000bf3, 0x910043e0, 0x94004004, 0xf9400bf3, 0xa8c27bfd, 0xd65f03c0],
     [0xa9be7bfd, 0xf9000bf4, 0x910043e0, 0x94004004, 0xf9400bf4, 0xa8c27bfd, 0xd65f03c0], False),
    ("a save slot escapes (stp, mov x0, sp)",
     [0xa9bf7bf3, 0x910003e0, 0x94004003, 0xa8c17bf3, 0xd65f03c0],
     [0xa9bf7bf4, 0x910003e0, 0x94004003, 0xa8c17bf4, 0xd65f03c0], False),
    ("vector orr with an immediate", [0x4ea01c02, 0x4f001422, 0x4ea21c40, 0xd65f03c0],
     [0x4ea01c03, 0x4f001422, 0x4ea21c40, 0xd65f03c0], False),
    ("vector bic with an immediate", [0x4ea01c02, 0x6f047402, 0x4ea21c40, 0xd65f03c0],
     [0x4ea01c03, 0x6f047402, 0x4ea21c40, 0xd65f03c0], False),
    ("a save slot read back", [0xa9be7bfd, 0xf9000bf3, 0xf9400be0, 0x94004001],
     [0xa9be7bfd, 0xf9000bf4, 0xf9400be0, 0x94004001], False),
    ("the link register from a differing slot", [0xf81f0ff3, 0xf84107fe, 0x14004001],
     [0xf81f0ff4, 0xf84107fe, 0x14004001], False),
    ("an argument register dropped", [0xf9400008, 0xaa0803e1, 0x94004003, 0xaa1f03e0, 0x14004001],
     [0xf9400002, 0xaa0203e1, 0x94004003, 0xaa1f03e0, 0x14004001], False),
    ("a result dropped", [0xf9400020, 0xd65f03c0], [0xf9400028, 0xd65f03c0], False),
    ("a caller-saved register across a call",
     [0xa9bf7bfd, 0xaa0003f3, 0x94004004, 0xaa1303e0, 0xa8c17bfd, 0xd65f03c0],
     [0xa9bf7bfd, 0xaa0003e9, 0x94004004, 0xaa0903e0, 0xa8c17bfd, 0xd65f03c0], False),
    ("a callee-saved register not saved",
     [0xa9bf7bf3, 0xaa0003f3, 0x94004004, 0xaa1303e0, 0xa8c17bf3, 0xd65f03c0],
     [0xa9bf7bf3, 0xaa0003f4, 0x94004004, 0xaa1403e0, 0xa8c17bf3, 0xd65f03c0], False),
    ("a compare of another register", [0xf100001f, 0x1a9f17e0, 0xd65f03c0], [0xf100003f, 0x1a9f17e0, 0xd65f03c0],
     False),
    ("a lane write", [0x4e0c1c20, 0xd65f03c0], [0x4e0c1c21, 0xd65f03c0], False),
    ("csel's operands", [0x9a820020, 0xd65f03c0], [0x9a810040, 0xd65f03c0], False),
    ("x16 across a call", [0xaa0003f0, 0x94004003, 0xaa1003e0, 0x14004001],
     [0xaa0003f1, 0x94004003, 0xaa1103e0, 0x14004001], False),
    ("a post-index base", [0xf8408408, 0xf9400000, 0xd65f03c0], [0xf8408428, 0xf9400000, 0xd65f03c0], False),
    ("movk", [0xaa0103e8, 0xf2a00028, 0xaa0803e0, 0xd65f03c0], [0xaa0103e9, 0xf2a00028, 0xaa0803e0, 0xd65f03c0],
     False),
    ("an indirect call's target", [0xf9400008, 0xd63f0100, 0x14004001], [0xf9400009, 0xd63f0100, 0x14004001], False),
    ("an ld1 lane", [0x0d409000, 0xd65f03c0], [0x0d409001, 0xd65f03c0], False),
    ("bsl", [0x4ea01c02, 0x6e631c22, 0x4ea21c40, 0xd65f03c0], [0x4ea01c04, 0x6e631c22, 0x4ea21c40, 0xd65f03c0],
     False),
    ("x8 at a tail call", [0xf9400008, 0x14004001], [0xf9400009, 0x14004001], False),
    ("fcmp's operands", [0x1e212000, 0x1e21cc00, 0xd65f03c0], [0x1e202020, 0x1e21cc00, 0xd65f03c0], False),
    ("an ldp pair", [0xa9402408, 0xcb090100, 0xd65f03c0], [0xa9402009, 0xcb090100, 0xd65f03c0], False),
    ("the second result register", [0xaa0203e1, 0xd65f03c0], [0xaa0203e3, 0xd65f03c0], False),
    ("d8", [0x1e604008, 0xd65f03c0], [0x1e604009, 0xd65f03c0], False),
    ("x18", [0xaa0003f2, 0xd65f03c0], [0xaa0103f2, 0xd65f03c0], False),
]
KWARGS = {
    "an fmov immediate and an lsl write all of their register": {"args": frozenset({("x", 0), ("x", 1)}),
                                                                  "results": [("x", 0), ("v", 0)]},
    "a float add with its operands swapped": {"results": V0},
    "vector orr with an immediate": {"results": V0},
    "vector bic with an immediate": {"results": V0},
    "an argument register dropped": {"args": X0X1X2, "call_args": lambda off: X0X1X2},
    "a result dropped": {"results": [("x", 0)]},
    "a lane write": {"results": V0},
    "an ld1 lane": {"results": V0},
    "bsl": {"results": V0},
    "fcmp's operands": {"results": V0},
    "the second result register": {"results": [("x", 0), ("x", 1)]},
    "d8": {"results": []},
}


# The review of #846 (2026-12-01): pairs that differ in behaviour and were proved (each must be refused now), and
# a control beside each fix (proved). (name, original, ours, proved?, keyword arguments)
X0 = {"results": [("x", 0)]}
RET = 0xd65f03c0
REVIEW_846 = [
    # 1. commutation: only plain registers of one arrangement, no lane index
    ("D1 mul by element, the sources swapped",              # mul v0.4s, v1.4s, v2.s[1] / v2.4s, v1.s[1]
     [0x4fa28020, RET], [0x4fa18040, RET], False, {"results": V0}),
    ("vector add commuted",                                 # add v0.4s, v1.4s, v2.4s / v2.4s, v1.4s
     [0x4ea28420, RET], [0x4ea18440, RET], True, {"results": V0}),
    ("vector eor commuted",                                 # eor v0.16b, v1.16b, v2.16b / v2, v1
     [0x6e221c20, RET], [0x6e211c40, RET], True, {"results": V0}),
    ("mul commuted",                                        # mov x8, x0; mov x9, x1; mul x0, x8, x9 (swapped)
     [0xaa0003e8, 0xaa0103e9, 0x9b097d00, RET], [0xaa0003e9, 0xaa0103e8, 0x9b097d00, RET], True, X0),
    ("adds commuted, its overflow flag read",               # adds x0, x1, x2; cset x1, vs
     [0xab020020, 0x9a9f77e1, RET], [0xab010040, 0x9a9f77e1, RET], True, {"results": [("x", 0), ("x", 1)]}),
    ("sub's operands swapped", [0xcb020020, RET], [0xcb010040, RET], False, X0),
    ("subs's operands swapped, the carry read",             # subs x0, x1, x2; cset x0, hi
     [0xeb020020, 0x9a9f97e0, RET], [0xeb010040, 0x9a9f97e0, RET], False, X0),
    ("bic's operands swapped", [0x8a220020, RET], [0x8a210040, RET], False, X0),
    ("orn's operands swapped", [0xaa220020, RET], [0xaa210040, RET], False, X0),
    ("eon's operands swapped", [0xca220020, RET], [0xca210040, RET], False, X0),
    ("add with a shifted operand swapped",                  # add x0, x1, x2, lsl #1 / x2, x1, lsl #1
     [0x8b020420, RET], [0x8b010440, RET], False, X0),
    ("madd's addend and a factor swapped", [0x9b020c20, RET], [0x9b030820, RET], False, X0),
    ("sbc's operands swapped", [0xda020020, RET], [0xda010040, RET], False, X0),
    # 2. write-back: the base after a register post-index is no constant; the immediate forms are
    ("A1 ld1 post-index by a register, then two stores swapped",   # [x0 + x2] against [x0 + 64]
     [0xaa0003e9, 0x4cc27000, 0xf9000003, 0xf9002124, RET],
     [0xaa0003e9, 0x4cc27000, 0xf9002124, 0xf9000003, RET], False, {"results": V0}),
    ("A1b st1 post-index by a register, then a load moved across a store",
     [0xaa0003e9, 0x4c827000, 0xf9000003, 0xf9402120, RET],
     [0xaa0003e9, 0x4c827000, 0xf9402128, 0xf9000003, 0xaa0803e0, RET], False, X0),
    ("ld1 post-index by 16, then stores to +16 and +64 swapped",
     [0xaa0003e9, 0x4cdf7000, 0xf9000003, 0xf9002124, RET],
     [0xaa0003e9, 0x4cdf7000, 0xf9002124, 0xf9000003, RET], True, {"results": V0}),
    ("ldr post-index by 8, then two stores to +8 swapped",   # ldr x8, [x0], #8; [x0] and [x9, #8]: one address
     [0xaa0003e9, 0xf8408408, 0xf9000003, 0xf9000524, 0xaa0803e0, RET],
     [0xaa0003e9, 0xf8408408, 0xf9000524, 0xf9000003, 0xaa0803e0, RET], False, X0),
    ("ldp pre-index by 16, then two stores to +16 swapped",  # ldp x7, x8, [x0, #16]!; [x0] and [x9, #16]
     [0xaa0003e9, 0xa9c12007, 0xf9000003, 0xf9000924, RET],
     [0xaa0003e9, 0xa9c12007, 0xf9000924, 0xf9000003, RET], False, X0),
    # 3. references into the function's own body
    ("C2 a call into the function's own body, the code there differs",
     [0xaa1e03f5, 0x94000003, 0xaa1503fe, RET, 0xd2800020, RET],
     [0xaa1e03f5, 0x94000003, 0xaa1503fe, RET, 0xd2800040, RET], False, X0),
    ("C2b the address of a place in the body, loaded from",
     [0x10000068, 0xb9400100, RET, 0xd2800020, RET], [0x10000068, 0xb9400100, RET, 0xd2800040, RET], False, X0),
    ("adrp of the function's own page", [0x90000008, 0xf9400100, RET], [0x90000008, 0xf9400100, RET], False, X0),
    ("a recursive call to the entry",                       # frame; sub x0, x0, #1; bl <entry>
     [0xa9bf7bfd, 0xd1000400, 0x97fffffe, 0xa8c17bfd, RET], [0xa9bf7bfd, 0xd1000400, 0x97fffffe, 0xa8c17bfd, RET],
     True, X0),
    # 4. both edges of a branch into one block
    ("C1 both edges of the original's branch into one block",   # cbz x0, <next>; ret / cbz to a block of its own
     [0xb4000020, RET], [0xb4000040, RET, 0xd28000a0, RET], False, X0),
    ("C1b as C1, ours stores on the path never compared",
     [0xb4000021, RET], [0xb4000041, RET, 0xf9000062, RET], False, X0),
    ("both versions branch to the next instruction",        # ldr x8 / x9, [x1]; cbz x0, <next>; mov x0, x8 / x9
     [0xf9400028, 0xb4000020, 0xaa0803e0, RET], [0xf9400029, 0xb4000020, 0xaa0903e0, RET], True, X0),
    # 5. an instruction the tables do not list: cfinv inverts the carry, and capstone reports no flags for it
    ("cfinv moved across the compare",                      # cmp x0, x1; cfinv; cset x0, hs
     [0xeb01001f, 0xd500401f, 0x9a9f37e0, RET], [0xd500401f, 0xeb01001f, 0x9a9f37e0, RET], False, X0),
    ("an instruction not in the tables", [0xdac00028, 0xaa0803e0, RET], [0xdac00029, 0xaa0903e0, RET], False, X0),
]


def code(words) -> bytes:
    return b"".join(struct.pack("<I", w) for w in words)


# The review of #846, round 5 (2026-12-01). (name, original, ours, proved?, keyword arguments)
MOV_X0_X1, MOV_X0_X2, MOV_X9_X0, NOP = 0xaa0103e0, 0xaa0203e0, 0xaa0003e9, 0xd503201f
ST2_POST32 = 0x4c9f8800    # st2 {v0.4s, v1.4s}, [x0], #32 (capstone reports no operand for the 32)
ST4_POST64 = 0x4c9f0800    # st4 {v0.4s, v1.4s, v2.4s, v3.4s}, [x0], #64
LD2_LANE_POST8 = 0x0dff9000   # ld2 {v0.s, v1.s}[1], [x0], #8
# a body's last two words (never walked), which differ: mov x0, x1 / mov x0, x2; ret
TAIL_A, TAIL_B = [MOV_X0_X1, RET], [MOV_X0_X2, RET]
ROUND_5 = [
    # 1. a structure store or load's post-index by an immediate: the base moves by the register list's size
    ("st2 post-index 32, then two stores to the new base and the old base + 32 swapped",
     [MOV_X9_X0, ST2_POST32, 0xf9000001, 0xf9001122, RET],      # str x1, [x0]; str x2, [x9, #32]
     [MOV_X9_X0, ST2_POST32, 0xf9001122, 0xf9000001, RET], False, X0),
    ("st2 post-index 32, a load from the new base moved across a store to the old base + 32",
     [MOV_X9_X0, ST2_POST32, 0xf9001121, 0xf9400000, RET],      # str x1, [x9, #32]; ldr x0, [x0]
     [MOV_X9_X0, ST2_POST32, 0xf9400008, 0xf9001121, 0xaa0803e0, RET], False, X0),
    ("st4 post-index 64, then two stores to one address swapped",
     [MOV_X9_X0, ST4_POST64, 0xf9000001, 0xf9002122, RET],      # str x1, [x0]; str x2, [x9, #64]
     [MOV_X9_X0, ST4_POST64, 0xf9002122, 0xf9000001, RET], False, X0),
    ("ld2 lane post-index 8, then two stores to one address swapped",
     [MOV_X9_X0, LD2_LANE_POST8, 0xf9002001, 0xf9002522, RET],  # str x1, [x0, #64]; str x2, [x9, #72]
     [MOV_X9_X0, LD2_LANE_POST8, 0xf9002522, 0xf9002001, RET], False, {"results": V0}),
    ("st2 post-index 32, then stores to the new base and the old base + 40 swapped (disjoint)",
     [MOV_X9_X0, ST2_POST32, 0xf9000001, 0xf9001522, RET],      # str x1, [x0]; str x2, [x9, #40]
     [MOV_X9_X0, ST2_POST32, 0xf9001522, 0xf9000001, RET], True, X0),
    # 2. an address formed from adr/adrp, then moved into the body
    ("adr to the body's end, a sub back into it, a load",        # adr x8, <end>; sub x8, x8, #8; ldr w0, [x8]
     [0x100000c8, 0xd1002108, 0xb9400100, RET] + TAIL_A, [0x100000c8, 0xd1002108, 0xb9400100, RET] + TAIL_B,
     False, {**X0, "base": 0x1000}),
    ("adr before the start, a load offset into the body",       # adr x8, .-8; ldr w0, [x8, #24]
     [0x10ffffc8, 0xb9401900, RET, NOP] + TAIL_A, [0x10ffffc8, 0xb9401900, RET, NOP] + TAIL_B,
     False, {**X0, "base": 0x1000}),
    ("adrp of the page two before, an add of a shifted immediate into the body",
     [0xd0ffffe8, 0x91400908, 0xb9401100, RET] + TAIL_A,         # adrp x8, -2 pages; add x8, x8, #2, lsl #12;
     [0xd0ffffe8, 0x91400908, 0xb9401100, RET] + TAIL_B,         # ldr w0, [x8, #16]
     False, {**X0, "base": 0x2000}),
    ("adr before the start, a load indexed by a register (near the body)",   # adr x8, .-0x40; ldr x0, [x8, x1, lsl #3]
     [0x10fffe08, 0xf8617900, RET], [0x10fffe08, 0xf8617900, RET], False, {**X0, "base": 0x1000}),
    ("adr to the body's end plus a register, returned",          # adr x8, <end>; add x0, x8, x1
     [0x10000068, 0x8b010100, RET], [0x10000068, 0x8b010100, RET], False, {**X0, "base": 0x1000}),
    ("(control) the address of a function before this one, passed on",   # adr x8, .-0x40; mov x0, x8; b <far>
     [0x10fffe08, 0xaa0803e0, 0x14004000], [0x10fffe08, 0xaa0803e0, 0x14004000], True, {"base": 0x1000}),
    ("(control) adrp of a far page, add, a load indexed by a register",  # adrp x8, +2 MiB; add x8, x8, #16;
     [0x90001008, 0x91004108, 0xf8617900, RET],                          # ldr x0, [x8, x1, lsl #3]
     [0x90001008, 0x91004108, 0xf8617900, RET], True, {**X0, "base": 0x7100100000}),
]

# The review of #851, round 6 (2026-12-01): a constant near the body that leaves the registers (stored, then loaded
# back untracked; passed to or returned from a call of the function's own entry) and is then offset into the
# body. Each original ends in two words never walked (mov x0, x1; ret) that ours replaces (mov x0, x2; ret).
TAIL_A, TAIL_B = [0xaa0103e0, RET], [0xaa0203e0, RET]
ROUND_6_NEAR = [
    # adr x8, .-8; sub sp, sp, #16; str x8, [sp]; ldr x9, [sp]; add sp, sp, #16; ldr w0, [x9, #36]
    ("A a constant before the body spilled to the stack, reloaded, offset into the body",
     [0x10ffffc8, 0xd10043ff, 0xf90003e8, 0xf94003e9, 0x910043ff, 0xb9402520, RET]),
    # adr x8, .-8; stp x8, xzr, [sp, #-16]!; ldp x9, x10, [sp], #16; ldr w0, [x9, #28]
    ("A2 the same by stp and ldp with write-back", [0x10ffffc8, 0xa9bf7fe8, 0xa8c12be9, 0xb9401d20, RET]),
    # adr x8, .-8; str x8, [x1]; ldr x9, [x1]; ldr w0, [x9, #28]
    ("A3 the same through the caller's memory", [0x10ffffc8, 0xf9000028, 0xf9400029, 0xb9401d20, RET]),
    # cbnz x1, 1f; ldr w0, [x0, #44]; ret; 1: stp x29, x30, [sp, #-16]!; adr x0, .-24; mov x1, #0; bl <entry>;
    # ldp x29, x30, [sp], #16; ret
    ("a constant before the body passed to a call of the entry, offset there into the body",
     [0xb5000061, 0xb9402c00, RET, 0xa9bf7bfd, 0x10ffff40, 0xd2800001, 0x97fffffa, 0xa8c17bfd, RET]),
    # cbnz x1, 1f; adr x0, .-12; ret; 1: stp x29, x30, [sp, #-16]!; mov x1, #0; bl <entry>; ldr w0, [x0, #44];
    # ldp x29, x30, [sp], #16; ret
    ("a constant before the body returned to a call of the entry, offset there into the body",
     [0xb5000061, 0x10ffffa0, RET, 0xa9bf7bfd, 0xd2800001, 0x97fffffb, 0xb9402c00, 0xa8c17bfd, RET]),
]
ROUND_6_FAR = [
    # adrp x8, <2 MiB on>; add x8, x8, #16; stp x8, xzr, [sp, #-16]!; ldp x9, x10, [sp], #16; ldr w0, [x9]
    ("(control) adrp of a far page spilled to the stack and reloaded",
     [0x90001008, 0x91004108, 0xa9bf7fe8, 0xa8c12be9, 0xb9400120, RET]),
    # adrp x8, <2 MiB on>; str x8, [x1]; ldr x9, [x1]; ldr w0, [x9, #28]
    ("(control) adrp of a far page stored to the caller's memory and reloaded",
     [0x90001008, 0xf9000028, 0xf9400029, 0xb9401d20, RET]),
]


@unittest.skipIf(symbolic is None, "capstone is not installed")
class Round5(unittest.TestCase):
    def test_cases(self):
        names = [c[0] for c in ROUND_5]
        self.assertEqual(len(names), len(set(names)))
        for name, a, b, want, kw in ROUND_5:
            with self.subTest(name):
                ok, why = symbolic.prove(code(a), code(b), **kw)
                self.assertEqual(ok, want, why)
                if not want and "adr" in name:
                    self.assertEqual(why.split(":", 1)[0], "self-reference", why)

    def test_a_structure_post_index_moves_the_base(self):
        # the base after each form is the old base plus the register list's size, as an address term
        for word, amount in ((ST2_POST32, 32), (ST4_POST64, 64), (LD2_LANE_POST8, 8), (0x4ddfc800, 4)):
            with self.subTest(hex(word)):        # (0x4ddfc800: ld1r {v0.4s}, [x0], #4)
                op = symbolic._decode(code([word]), 0)[0]
                self.assertEqual(op.access[5], amount)


@unittest.skipIf(symbolic is None, "capstone is not installed")
class Round6(unittest.TestCase):
    def test_a_near_constant_leaving_the_registers(self):
        for name, words in ROUND_6_NEAR:
            with self.subTest(name):
                ok, why = symbolic.prove(code(words + TAIL_A), code(words + TAIL_B), **X0, base=0x7100100000)
                self.assertFalse(ok)
                self.assertEqual(why.split(":", 1)[0], "self-reference", why)

    def test_a_far_constant_spilled_is_proved(self):
        for name, words in ROUND_6_FAR:
            with self.subTest(name):
                ok, why = symbolic.prove(code(words + TAIL_A), code(words + TAIL_B), **X0, base=0x7100100000)
                self.assertTrue(ok, why)


@unittest.skipIf(symbolic is None, "capstone is not installed")
class ReviewOf846(unittest.TestCase):
    def test_cases(self):
        names = [c[0] for c in REVIEW_846]
        self.assertEqual(len(names), len(set(names)))
        for name, a, b, want, kw in REVIEW_846:
            with self.subTest(name):
                ok, why = symbolic.prove(code(a), code(b), **kw)
                self.assertEqual(ok, want, why)

    def test_reasons(self):
        cases = {c[0]: c for c in REVIEW_846}
        for name, rule in (("C2 a call into the function's own body, the code there differs", "self-reference"),
                           ("C2b the address of a place in the body, loaded from", "self-reference"),
                           ("adrp of the function's own page", "self-reference"),
                           ("C1 both edges of the original's branch into one block", "graph"),
                           ("cfinv moved across the compare", "unknown"),
                           ("an instruction not in the tables", "unknown")):
            _, a, b, _, kw = cases[name]
            ok, why = symbolic.prove(code(a), code(b), **kw)
            self.assertFalse(ok)
            self.assertEqual(why.split(":", 1)[0], rule, why)

    def test_commutative_forms(self):
        # each form the table lets commute is one whose operands are all registers, two of them sources
        for m, n in symbolic.COMMUTATIVE.items():
            with self.subTest(m):
                self.assertIn(m, symbolic.renaming.PURE)
                self.assertIn(n, (2, 3))
        for m in ("sub", "subs", "cmp", "bic", "bics", "orn", "eon", "adc", "adcs", "sbc", "madd", "msub",
                  "smull", "umull", "fadd", "fmul", "fmax", "fmin"):
            self.assertNotIn(m, symbolic.COMMUTATIVE)

    def test_pure_forms_are_plain(self):
        # every form of tools/tests/test_renaming.py's PURE_FORMS is a plain operation here, with the flags it
        # reads and writes
        from tools.tests.test_renaming import PURE_FORMS
        for word, text, _, _, flags in PURE_FORMS:
            with self.subTest(text):
                op = symbolic._decode(code([word]), 0x1000000)[0]
                self.assertEqual(op.kind, "plain")
                if "r" in flags:
                    self.assertTrue(op.rflags, "a flag read not seen")
                if "w" in flags:
                    self.assertTrue(op.wflags, "a flag write not seen")


@unittest.skipIf(symbolic is None, "capstone is not installed")
class Symbolic(unittest.TestCase):
    def test_cases(self):
        names = [c[0] for c in CASES]
        self.assertEqual(len(names), len(set(names)))
        self.assertLessEqual(set(KWARGS), set(names))
        for name, a, b, want in CASES:
            with self.subTest(name):
                ok, why = symbolic.prove(code(a), code(b), **KWARGS.get(name, {}))
                self.assertEqual(ok, want, why)

    def test_a_version_against_itself(self):
        # each version of a proved pair is proved against itself (the refused ones' originals may read a value no
        # one set, which is no proof even against itself)
        for name, a, b, want in CASES:
            if want:
                for v in (a, b):
                    with self.subTest(name):
                        ok, why = symbolic.prove(code(v), code(v), **KWARGS.get(name, {}))
                        self.assertTrue(ok, why)

    def test_reasons_name_the_rule(self):
        cases = {c[0]: c for c in CASES}
        for name, rule in (("a load moved across a store", "loads"), ("two stores swapped", "events"),
                           ("two calls swapped", "events"), ("a load moved across a call", "loads"),
                           ("a live-out register that differs at a join", "live-out"),
                           ("another branch target", "graph"), ("svc", "system")):
            _, a, b, _ = cases[name]
            ok, why = symbolic.prove(code(a), code(b), **KWARGS.get(name, {}))
            self.assertFalse(ok)
            self.assertEqual(why.split(":", 1)[0], rule, why)

    def test_an_indirect_jump_is_no_proof(self):
        br = [0xd61f0100]    # br x8
        ok, why = symbolic.prove(code(br), code(br))
        self.assertFalse(ok)
        self.assertIn("indirect jump", why)

    def test_the_callee_reads_only_its_arguments(self):
        # ours loads into x2 what the original loads into x8, so x2 and x8 differ at the call: a callee that reads
        # x0 and x1 only (its facts) is given the same arguments (proved); one that may read every argument
        # register (no facts) is not (refused)
        a = [0xf9400008, 0xaa0803e1, 0x14004003]   # ldr x8, [x0]; mov x1, x8; b (a tail call)
        b = [0xf9400002, 0xaa0203e1, 0x14004003]   # ldr x2, [x0]; mov x1, x2; b
        ok, why = symbolic.prove(code(a), code(b), args=X0X1X2, call_args=lambda off: X0X1)
        self.assertTrue(ok, why)
        ok, why = symbolic.prove(code(a), code(b), args=X0X1X2, call_args=lambda off: X0X1X2)
        self.assertFalse(ok)
        self.assertIn("x2", why)
        self.assertFalse(symbolic.prove(code(a), code(b), args=X0X1X2)[0])


# The loop-header rule (tools/dread/symbolic.py, the comment above LOOP_RUNS): two loops that keep two values in
# swapped registers all the way round. In each original below i (the index) and s (a sum) both start at 0, so on
# entry either register of ours holds what either of the original's does, and the proof as it chooses a
# renaming keeps a wrong one; ours swaps them. Written for this test; `bl` to a far address stands for a call.
#   SUM:   mov x8, xzr; mov x9, xzr; 1: ldr w10, [x0, x8, lsl #2]; add x8, x8, #1; add x9, x9, x10;
#          cmp x8, x1; b.ne 1b; mov x0, x9; ret   (ours: x8 and x9 swapped, the two adds in the other order)
SUM_A = [0xaa1f03e8, 0xaa1f03e9, 0xb868780a, 0x91000508, 0x8b0a0129, 0xeb01011f, 0x54ffff81, 0xaa0903e0, RET]
SUM_B = [0xaa1f03e9, 0xaa1f03e8, 0xb869780a, 0x8b0a0108, 0x91000529, 0xeb01013f, 0x54ffff81, 0xaa0803e0, RET]
#   the same, the header a block of its own that reads neither: 1: ldr w10, [x2]; cbz w10, 2f; ldr w10, [x0, i,
#   lsl #2]; add s, s, x10; 2: add i, i, #1; cmp i, x1; b.ne 1b; mov x0, s; ret
MULTI_A = [0xaa1f03e8, 0xaa1f03e9, 0xb940004a, 0x3400006a, 0xb868780a, 0x8b0a0129, 0x91000508, 0xeb01011f,
           0x54ffff41, 0xaa0903e0, RET]
MULTI_B = [0xaa1f03e9, 0xaa1f03e8, 0xb940004a, 0x3400006a, 0xb869780a, 0x8b0a0108, 0x91000529, 0xeb01013f,
           0x54ffff41, 0xaa0803e0, RET]
#   a call in the loop, i in x19 and s in x20 (callee-saved), the count in x21: frame; mov x21, x0; mov x19, xzr;
#   mov x20, xzr; 1: mov x0, x19; bl f; add x20, x20, x0; add x19, x19, #1; cmp x19, x21; b.ne 1b; mov x0, x20;
#   restore; ret   (ours: x19 and x20 swapped in the loop)
CALL_A = [0xa9bd7bfd, 0xf9000bf5, 0xa9024ff4, 0x910003fd, 0xaa0003f5, 0xaa1f03f3, 0xaa1f03f4, 0xaa1303e0,
          0x94004000, 0x8b000294, 0x91000673, 0xeb15027f, 0x54ffff61, 0xaa1403e0, 0xa9424ff4, 0xf9400bf5,
          0xa8c37bfd, RET]
CALL_B = [0xa9bd7bfd, 0xf9000bf5, 0xa9024ff4, 0x910003fd, 0xaa0003f5, 0xaa1f03f4, 0xaa1f03f3, 0xaa1403e0,
          0x94004000, 0x8b000273, 0x91000694, 0xeb15029f, 0x54ffff61, 0xaa1303e0, 0xa9424ff4, 0xf9400bf5,
          0xa8c37bfd, RET]
#   two back edges: 1: ldr w10, [x0, i, lsl #2]; add i, i, #1; cbz w10, 2f; add s, s, x10; cmp i, x1; b.ne 1b;
#   b 3f; 2: add s, s, #7; cmp i, x1; b.ne 1b; 3: mov x0, s; ret
TWO_A = [0xaa1f03e8, 0xaa1f03e9, 0xb868780a, 0x91000508, 0x340000aa, 0x8b0a0129, 0xeb01011f, 0x54ffff61,
         0x14000004, 0x91001d29, 0xeb01011f, 0x54fffee1, 0xaa0903e0, RET]
TWO_B = [0xaa1f03e9, 0xaa1f03e8, 0xb869780a, 0x91000529, 0x340000aa, 0x8b0a0108, 0xeb01013f, 0x54ffff61,
         0x14000004, 0x91001d08, 0xeb01013f, 0x54fffee1, 0xaa0803e0, RET]
#   nested loops: 1: mov x11, xzr; 2: ldr w10, [x0, x11, lsl #2]; add s, s, x10; add x11, x11, #1; cmp x11, x2;
#   b.ne 2b; add i, i, #1; cmp i, x1; b.ne 1b; mov x0, s; ret
NEST_A = [0xaa1f03e8, 0xaa1f03e9, 0xaa1f03eb, 0xb86b780a, 0x8b0a0129, 0x9100056b, 0xeb02017f, 0x54ffff81,
          0x91000508, 0xeb01011f, 0x54ffff01, 0xaa0903e0, RET]
NEST_B = [0xaa1f03e9, 0xaa1f03e8, 0xaa1f03eb, 0xb86b780a, 0x8b0a0108, 0x9100056b, 0xeb02017f, 0x54ffff81,
          0x91000529, 0xeb01013f, 0x54ffff01, 0xaa0803e0, RET]
#   two exits: 1: ldr w10, [x0, i, lsl #2]; cbz w10, 2f; add i, i, #1; add s, s, x10; cmp i, x1; b.ne 1b;
#   2: mov x0, s; ret
EXITS_A = [0xaa1f03e8, 0xaa1f03e9, 0xb868780a, 0x340000aa, 0x91000508, 0x8b0a0129, 0xeb01011f, 0x54ffff61,
           0xaa0903e0, RET]
EXITS_B = [0xaa1f03e9, 0xaa1f03e8, 0xb869780a, 0x340000aa, 0x91000529, 0x8b0a0108, 0xeb01013f, 0x54ffff61,
           0xaa0803e0, RET]
A2 = {"results": [("x", 0)], "args": [("x", 0), ("x", 1)]}
A4 = {"results": [("x", 0)], "args": [("x", 0), ("x", 1), ("x", 2), ("x", 3)]}
A1 = {"results": [("x", 0)], "args": [("x", 0)]}
LOOP_HEADERS = [
    # --- a consistent swap: proved
    ("the plain swap", SUM_A, SUM_B, True, A2),
    ("the swap, the header a block that reads neither", MULTI_A, MULTI_B, True, A4),
    ("the swap with a call in the loop (callee-saved registers)", CALL_A, CALL_B, True, A1),
    ("the swap kept on two back edges", TWO_A, TWO_B, True, A2),
    ("the swap kept in nested loops", NEST_A, NEST_B, True, A4),
    ("the swap kept on two exits", EXITS_A, EXITS_B, True, A2),
    # --- refused
    # (a) swapped consistently in the body, wrong on entry: the original's s starts at x2, ours's i does
    ("(a) the renaming wrong on entry", [0xaa1f03e8, 0xaa0203e9] + SUM_A[2:], [0xaa0203e9, 0xaa1f03e8] + SUM_B[2:],
     False, A4),
    # (b) ours right on entry and in the first pass, then i and s change registers on the back edge: add x11,
    #     x8, #1; add x8, x9, x10; mov x9, x11; cmp x9, x1
    ("(b) the roles swapped on the back edge in ours only", SUM_A,
     [0xaa1f03e8, 0xaa1f03e9, 0xb868780a, 0x9100050b, 0x8b0a0128, 0xaa0b03e9, 0xeb01013f, 0x54ffff61, 0xaa0803e0,
      RET], False, A2),
    # (c) two back edges, ours swapped on one and not on the other (the second latch: add x10, x8, #7; mov x8, x9;
    #     mov x9, x10; cmp x8, x1; b.ne 1b; then the exit swaps them back)
    ("(c) two back edges whose renamings conflict", TWO_A,
     [0xaa1f03e9, 0xaa1f03e8, 0xb869780a, 0x91000529, 0x340000aa, 0x8b0a0108, 0xeb01013f, 0x54ffff61, 0x14000008,
      0x91001d0a, 0xaa0903e8, 0xaa0a03e9, 0xeb01011f, 0x54fffea1, 0xaa0803e9, 0xaa0a03e8, 0xaa0803e0, RET],
     False, A2),
    # (c) nested loops: ours swaps i and s on each pass of the inner loop (add x12, x8, x10; mov x8, x9;
    #     mov x9, x12)
    ("(c) nested loops whose renamings conflict", NEST_A,
     [0xaa1f03e9, 0xaa1f03e8, 0xaa1f03eb, 0xb86b780a, 0x8b0a010c, 0xaa0903e8, 0xaa0c03e9, 0x9100056b, 0xeb02017f,
      0x54ffff41, 0x91000529, 0xeb01013f, 0x54fffec1, 0xaa0803e0, RET], False, A4),
    # (d) the original keeps i and j = 2i (ldr w10, [x0, x8, lsl #2]; str w10, [x3, x9, lsl #2]; add x8, x8, #1;
    #     add x9, x9, #2), ours one register for both: only a map of two registers onto one would do
    ("(d) two of the original's registers onto one of ours",
     [0xaa1f03e8, 0xaa1f03e9, 0xb868780a, 0xb829786a, 0x91000508, 0x91000929, 0xeb01011f, 0x54ffff61, RET],
     [0xaa1f03e8, 0xb868780a, 0xb828786a, 0x91000508, 0xeb01011f, 0x54ffff81, RET], False, A4),
    # (e) swapped right in the loop, but ours returns its i
    ("(e) the other value live out after the loop", SUM_A, SUM_B[:7] + [0xaa0903e0, RET], False, A2),
    # (f) as the call's swap, ours's s kept in x9 (caller-saved) across the call: nothing of ours carries it round
    ("(f) a caller-saved register of ours across the call", CALL_A,
     CALL_B[:6] + [0xaa1f03e9] + CALL_B[7:9] + [0x8b000129] + CALL_B[10:13] + [0xaa0903e0] + CALL_B[14:],
     False, A1),
    # (f) ours's i in x9 (caller-saved), read before the call and counted on after it (mov x0, x9; bl f; add x20,
    #     x20, x0; add x9, x9, #1): x19 to x9 is a bijection on entry, and the call breaks it
    ("(f) a caller-saved register of ours read before the call and after it", CALL_A,
     CALL_A[:5] + [0xaa1f03e9, 0xaa1f03f4, 0xaa0903e0, 0x94004000, 0x8b000294, 0x91000529, 0xeb15013f]
     + CALL_A[12:], False, A1),
    # (g) two exits into one block: on the early one (a zero word) ours has i and s the other way round (1: ldr
    #     w10, [x0, x9, lsl #2]; add x11, x8, x10; add x8, x9, #1; mov x9, x11; cbz w10, 2f; then swaps back for
    #     the loop), and the block returns x8
    ("(g) two exits into one block with other renamings",
     [0xaa1f03e8, 0xaa1f03e9, 0xb868780a, 0x8b0a0129, 0x91000508, 0x3400006a, 0xeb01011f, 0x54ffff61, 0xaa0903e0,
      RET],
     [0xaa1f03e9, 0xaa1f03e8, 0xb869780a, 0x8b0a010b, 0x91000528, 0xaa0b03e9, 0x340000ca, 0xaa0803eb, 0xaa0903e8,
      0xaa0b03e9, 0xeb01013f, 0x54fffee1, 0xaa0803e0, RET], False, A2),
]


@unittest.skipIf(symbolic is None, "capstone is not installed")
class LoopHeaderRule(unittest.TestCase):
    def runs(self, a, b, kw) -> tuple[bool, str, int]:
        """symbolic.prove, and how many runs of the proof it made (the first, then the rule's)."""
        made = []
        real = symbolic._Proof.__init__

        def init(s, *args, **kwargs):
            made.append(kwargs.get("pins"))
            real(s, *args, **kwargs)
        with mock.patch.object(symbolic._Proof, "__init__", init):
            ok, why = symbolic.prove(code(a), code(b), **kw)
        return ok, why, len(made)

    def test_cases(self):
        names = [c[0] for c in LOOP_HEADERS]
        self.assertEqual(len(names), len(set(names)))
        for name, a, b, want, kw in LOOP_HEADERS:
            with self.subTest(name):
                ok, why, runs = self.runs(a, b, kw)
                self.assertEqual(ok, want, why)
                if want:   # (proved by the rule, not by the first run: the rule is what these test)
                    self.assertGreater(runs, 1)
                    with mock.patch.object(symbolic, "LOOP_RUNS", 0):
                        self.assertFalse(symbolic.prove(code(a), code(b), **kw)[0])

    def test_the_rule_is_tried_on_the_refusals(self):
        # each refusal whose loop allows a bijection on entry is refused after the rule's runs, not before them;
        # two have none (no register of ours carries the original's second value round), and the rule has nothing
        # to try; a refusal's message is the first run's, as without the rule
        none = {"(d) two of the original's registers onto one of ours",
                "(f) a caller-saved register of ours across the call"}
        for name, a, b, want, kw in LOOP_HEADERS:
            if want:
                continue
            with self.subTest(name):
                ok, why, runs = self.runs(a, b, kw)
                self.assertFalse(ok)
                with mock.patch.object(symbolic, "LOOP_RUNS", 0):
                    self.assertEqual(symbolic.prove(code(a), code(b), **kw), (False, why))
                self.assertEqual(runs == 1, name in none, why)

    def test_a_fixed_renaming_is_checked_on_the_edges_into_the_loop(self):
        # (a): the swap holds on the back edge but not on the edge into the loop
        _, a, b, _, kw = next(c for c in LOOP_HEADERS if c[0].startswith("(a)"))
        x8, x9 = ("x", 8), ("x", 9)
        proof = symbolic._Proof(code(a), code(b), 0, kw["results"], kw["args"], None)
        with self.assertRaises(symbolic.NoProof):
            proof.run()
        head = proof.headers_met[0][0]
        live = proof.a.live_in[head]
        swap = {r: (x9 if r == x8 else x8 if r == x9 else r) for r in live}
        pinned = symbolic._Proof(code(a), code(b), 0, kw["results"], kw["args"], None, pins={head: swap})
        with self.assertRaises(symbolic.NoProof) as e:
            pinned.run()
        self.assertIn("a loop's renaming", str(e.exception))

    def test_a_fixed_renaming_must_be_a_bijection(self):
        # the plain swap's header with x8 and x9 both mapped to ours's x9: refused before anything is run under it
        x8, x9 = ("x", 8), ("x", 9)
        proof = symbolic._Proof(code(SUM_A), code(SUM_B), 0, A2["results"], A2["args"], None)
        with self.assertRaises(symbolic.NoProof):
            proof.run()
        head = proof.headers_met[0][0]
        right = {r: (x9 if r == x8 else x8 if r == x9 else r) for r in proof.a.live_in[head]}
        for pi in ({**right, x9: x9}, {r: s for r, s in right.items() if r != x8}):
            with self.subTest(str(pi)):
                pinned = symbolic._Proof(code(SUM_A), code(SUM_B), 0, A2["results"], A2["args"], None,
                                         pins={head: pi})
                with self.assertRaises(symbolic.NoProof) as e:
                    pinned.run()
                self.assertIn("no bijection", str(e.exception))
        pinned = symbolic._Proof(code(SUM_A), code(SUM_B), 0, A2["results"], A2["args"], None, pins={head: right})
        pinned.run()   # (the right one passes)

    def test_bijections_only(self):
        # every renaming the rule offers is one to one, onto the registers live into ours
        for name, a, b, _, kw in LOOP_HEADERS:
            with self.subTest(name):
                proof = symbolic._Proof(code(a), code(b), 0, kw["results"], kw["args"], None)
                try:
                    proof.run()
                except symbolic.NoProof:
                    pass
                for x, bij in proof.headers_met:
                    for pi in bij:
                        self.assertTrue(proof._is_bijection(x, proof._pairs[x], pi))

    def test_the_walk_already_proves_a_swap_in_the_same_order(self):
        # tools/dread/renaming.py carries register pairs to a fixed point (a join keeps the pairs every path brings
        # in), so a loop's registers swapped in the same order need no rule of its own there
        from dread import renaming
        same_order_b = [0xaa1f03e9, 0xaa1f03e8, 0xb869780a, 0x91000529, 0x8b0a0108, 0xeb01013f, 0x54ffff81,
                        0xaa0803e0, RET]   # SUM_A with x8 and x9 swapped
        self.assertEqual(renaming.prove(code(SUM_A), code(same_order_b), **A2), (True, ""))
        ok, _ = renaming.prove(code(SUM_A), code(SUM_A[:7] + [0xaa0803e0, RET]), **A2)
        self.assertFalse(ok)


class _Original:
    """The parts of asmdiff.Original that equiv_test.linked_code reads, over a function and some data."""

    def __init__(self, address, words, data):
        self.address, self.code, self.data = address, code(words), data

    def function(self, address):
        assert address == self.address
        return self.code

    def got_slot(self, at):
        return None, None

    def plt_import(self, target):
        return None

    def data_at(self, address, size):
        return self.data.get(address, b"")[:size]


class _Facts:
    def facts(self, address):
        return None

    def ret_used(self, address):
        return True

    def result_main(self, address):
        return frozenset()

    def result_shape(self, address):
        return None


@unittest.skipIf(symbolic is None or equiv_test is None, "capstone or equiv_test's imports are missing")
class LinkedCode(unittest.TestCase):
    """equiv_test.prove_order end to end on a synthetic pair: our relocations placed by linked_code (review of
    #846: equal strings, two statics of one kind and a load wider than a constant had no test)."""
    A = 0x7100100000                 # the function
    S1, S2 = 0x7101800000, 0x7101800010   # strings
    ADRP_X8, ADRP_X9 = 0x90000008, 0x90000009
    ADD_X0_X8, ADD_X1_X9 = 0x91000100, 0x91000121   # add x0, x8, #0; add x1, x9, #0
    SIG = ("x*2", frozenset())

    def original(self, words_targets, data):
        """The original's words with each (word, relocation type, target) filled at its place."""
        words = []
        for k, (w, rtype, target) in enumerate(words_targets):
            words.append(w if rtype is None else equiv_test.fill_field(w, rtype, target, self.A + 4 * k))
        ctx = types.SimpleNamespace(orig=_Original(self.A, words, data), af=_Facts(), version="unit-test")
        return ctx

    def prove(self, ctx, ours, relocs, statics=None):
        res = types.SimpleNamespace(address=self.A, relocs=relocs)
        named = (None, None, None, statics or {})
        with mock.patch.object(equiv_test, "object_names", lambda c, o, a: named):
            return equiv_test.prove_order(ctx, res, code(ours), lambda sym: None, self.SIG, Path("unit.o"))

    def string_pair(self, place2):
        """The original forms "hi" at S1 for x0 and at place2 for x1; ours forms its two equal literals the other
        way round."""
        ctx = self.original([(self.ADRP_X8, 275, self.S1), (self.ADD_X0_X8, 277, self.S1),
                             (self.ADRP_X9, 275, place2), (self.ADD_X1_X9, 277, place2), (RET, None, None)],
                            {self.S1: b"hi\0", self.S2: b"hi\0"})
        lit = lambda t: asmdiff.ObjReloc(t, ".rodata.str1.1", 0, True, b"hi\0")   # noqa: E731
        ours = [self.ADRP_X9, self.ADD_X1_X9, self.ADRP_X8, self.ADD_X0_X8, RET]
        return self.prove(ctx, ours, {0: lit(275), 4: lit(277), 8: lit(275), 12: lit(277)})

    def test_equal_strings(self):
        # one place in the original holds the bytes: both of ours are placed there (the linker merged them)
        ok, why = self.string_pair(self.S1)
        self.assertTrue(ok, why)
        # two places hold them: which of ours goes where is not known
        ok, why = self.string_pair(self.S2)
        self.assertFalse(ok)
        self.assertIn("more than one place", why)

    def test_local_statics(self):
        x1, x2 = 0x7101900000, 0x7101900008
        ctx = self.original([(self.ADRP_X8, 275, x1), (self.ADD_X0_X8, 277, x1), (self.ADRP_X9, 275, x2),
                             (self.ADD_X1_X9, 277, x2), (RET, None, None)], {})
        static = lambda t, s: asmdiff.ObjReloc(t, s, 0)   # noqa: E731
        ours = [self.ADRP_X8, self.ADD_X0_X8, self.ADRP_X9, self.ADD_X1_X9, RET]
        relocs = {0: static(275, "_ZZ1fvE1a"), 4: static(277, "_ZZ1fvE1a"), 8: static(275, "_ZZ1fvE1b"),
                  12: static(277, "_ZZ1fvE1b")}
        # two statics of one kind: paired by order, which an order pair need not keep: no proof
        ok, why = self.prove(ctx, ours, relocs, {"_ZZ1fvE1a": x1, "_ZZ1fvE1b": x2})
        self.assertFalse(ok)
        self.assertIn("not known", why)
        # one: placed at the original's only one
        ctx = self.original([(self.ADRP_X8, 275, x1), (self.ADD_X0_X8, 277, x1), (RET, None, None)], {})
        ok, why = self.prove(ctx, ours[:2] + [RET], {0: relocs[0], 4: relocs[4]}, {"_ZZ1fvE1a": x1})
        self.assertTrue(ok, why)

    def test_an_access_wider_than_the_constant(self):
        c8 = 0x7101a00000
        data = {c8: b"\x00\x00\x00\x00\x00\x00\xf0\x3f"}   # 1.0
        for word, rtype, want in ((0xfd400100, 286, True),     # ldr d0, [x8]: the 8 bytes compared
                                  (0x3dc00100, 299, False)):   # ldr q0, [x8]: 16 bytes, 8 of them never compared
            with self.subTest(rtype):
                ctx = self.original([(self.ADRP_X8, 275, c8), (word, rtype, c8), (RET, None, None)], data)
                rel = lambda t: asmdiff.ObjReloc(t, ".rodata.cst8", 0, True, data[c8])   # noqa: E731
                ok, why = self.prove(ctx, [self.ADRP_X8, word, RET], {0: rel(275), 4: rel(rtype)})
                self.assertEqual(ok, want, why)


@unittest.skipIf(symbolic is None or equiv_test is None, "capstone or equiv_test's imports are missing")
class FillField(unittest.TestCase):
    def test_each_field_reaches_its_value(self):
        pc = 0x7100001000
        cases = [
            (0x94000000, asmdiff.CALL26, 0x7100200040, lambda w: asmdiff.branch_target(w, pc)),
            (0x14000000, asmdiff.JUMP26, 0x70fff00000, lambda w: asmdiff.branch_target(w, pc)),
            (0x90000008, 275, 0x7101cba068, lambda w: asmdiff.adrp_target(w, pc)),
            (0x90000008, asmdiff.GOT_PAGE, 0x7101cba068, lambda w: asmdiff.adrp_target(w, pc)),
            (0x91000108, 277, 0x7101cba068, lambda w: asmdiff.lo12_field(w, 277)),
            (0xf9400108, 286, 0x7101cba068, lambda w: asmdiff.lo12_field(w, 286)),
            (0xf9400108, asmdiff.GOT_LO12, 0x7101cba068, lambda w: asmdiff.lo12_field(w, asmdiff.GOT_LO12)),
        ]
        for word, rtype, value, read in cases:
            with self.subTest(rtype=rtype):
                w = equiv_test.fill_field(word, rtype, value, pc)
                want = value & ~0xFFF if rtype in (275, asmdiff.GOT_PAGE) else \
                    value & 0xFFF if rtype not in (asmdiff.CALL26, asmdiff.JUMP26) else value
                self.assertEqual(read(w), want)
                kept = asmdiff.MASKS.get(rtype, {asmdiff.GOT_PAGE: 0x9F00001F}.get(rtype, ~(0xFFF << 10) & 0xFFFFFFFF))
                self.assertEqual(w & kept, word & kept)   # (only the field changed)

    def test_misaligned_low_bits_and_unknown_types(self):
        self.assertIsNone(equiv_test.fill_field(0xf9400108, 286, 0x7101cba06c, 0))   # an 8-byte load at +4
        self.assertIsNone(equiv_test.fill_field(0x54000000, asmdiff.CONDBR19, 0x100, 0))


if __name__ == "__main__":
    unittest.main()
