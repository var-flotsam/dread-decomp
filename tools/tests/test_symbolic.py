"""tools/dread/symbolic.py's proof on hand-assembled instruction words (no game data, no compiler).

Each case is a pair (original, ours) written for this test, placed at address 0; a `bl` or `b` to a far address
stands for a call or tail call (the two versions name the same absolute target from different offsets). Every
pair that differs in behaviour must be refused: the reviewer's reproducers of the reviews of #830, #838 and
#844 (statement order: a load or a store moved across a store or a call, two stores or calls swapped; the
renaming walk's attacks) and the controls; every genuine reordering listed must be proved."""

import struct
import unittest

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


def code(words) -> bytes:
    return b"".join(struct.pack("<I", w) for w in words)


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
