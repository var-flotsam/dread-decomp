"""The operand roles of the two proofs (tools/dread/renaming.py's _Insn, which tools/dread/symbolic.py uses too) and
the reads and writes of tools/abi_facts.py (Insn.of), over every word of slices of the A64 encoding space, against
committed expectation files (review of 2026-12-08, R2-1, step 6a).

Capstone's access tables are wrong form by form (an encoding of one mnemonic right, another wrong), and the tests
of the proofs check one form per mnemonic; only a test over encodings sees that class of error. Each word capstone
decodes is reduced to a pattern, its mnemonic and operands with registers numbered by first appearance and every
immediate as `#i` (a lane index is kept as 0 or not: `umov w0, v1.h[0]` is a form of its own in capstone 5.0.7),
and each pattern to the set of answers its words got:

  W <pattern> = <answer>|...   the walk's role of each register operand ("<operand>u", "d", or "b" for read and
                               written), or "noproof" (an instruction the walk refuses); only for instructions the
                               proofs understand (renaming.understood)
  F <pattern> = <answer>|...   abi_facts: for each register operand whether it is read (u), surely written (d),
                               possibly written (m), and "v" for a vector copy (Insn.vec); then the registers
                               read or written beyond the operands

A slice is every value of bits 31-21 and 15-10, with bits 20-16 (a third register, an element's imm5, an opcode)
taken from a short list and bits 9-0 (the first two registers) fixed: SLICES. The hosted run checks slice 1 (about
260,000 words, under a minute); DREAD_ROLES_SWEEP=all checks all three, which the hosted build job sets on a push to
main and a manual run (.github/workflows/build.yml), and anyone may set by hand.

A difference is a change of capstone (the version is pinned, tools/dread/capstone_pin.py) or of the roles' code: read
every pattern that changed, then regenerate the files:

  DREAD_CAPSTONE_UNPINNED=1 python -m tools.tests.test_roles_sweep --write   (all three slices)

No game data: the words are the encoding space, not the binary's.
"""

from __future__ import annotations

import os
import re
import struct
import sys
import unittest
from pathlib import Path

from tools.tests import _path  # noqa: F401

try:
    import capstone
    from capstone import arm64_const as c

    from dread import capstone_pin
    if __name__ == "__main__" and "--write" in sys.argv:
        capstone_pin.for_sweep()    # (DREAD_CAPSTONE_UNPINNED=1 counts here only: --write records no verdict)
    import abi_facts
    from dread import renaming
except ImportError:  # capstone missing
    capstone = None

DATA = Path(__file__).resolve().parent / "data"
# (bits 20-16 taken, bits 9-0): Rn = x3 and Rd = x1 in slices 1 and 2, Rn = Rd = x2 in slice 3 (aliasing)
SLICES = {
    1: ((0b00010, 0b11111), 3 << 5 | 1),            # h[0] of an element move; a post-index by the list size
    2: ((0b00001, 0b00011, 0b00100), 3 << 5 | 1),   # b[0], b[1], s[0]; Rm = x1, x3, x4
    3: ((0b01000, 0b00000, 0b00110, 0b10000), 2 << 5 | 2),   # d[0], h[1]; Rm = x0, x16
}
REG = re.compile(r"\b(?:([xwbhsdqvz])(\d+)|(sp|wsp|xzr|wzr|fp|lr))\b")
IMM = re.compile(r"#-?(?:0x[0-9a-f]+|\d+(?:\.\d+(?:e[-+]?\d+)?)?)")
LANE = re.compile(r"\[(\d+)\]")


def words(n: int):
    high, low = SLICES[n]
    for top in range(1 << 11):
        for mid in high:
            for six in range(1 << 6):
                yield top << 21 | mid << 16 | six << 10 | low


def pattern(op_str: str, mnemonic: str) -> str:
    seen: dict[str, int] = {}

    def reg(m):
        if m.group(3):
            return m.group(3)
        key = ("x" if m.group(1) in "xw" else "v", m.group(2))   # (w3 is x3; s3, d3, q3 and v3 are one register)
        seen.setdefault(key, len(seen))
        return f"{m.group(1)}{seen[key]}"
    text = LANE.sub(lambda m: "[0]" if m.group(1) == "0" else "[n]", op_str)
    return f"{mnemonic} {IMM.sub('#i', REG.sub(reg, text))}".strip()


def walk_answer(cs, x) -> str | None:
    if not renaming.understood(x.mnemonic, x.op_str):
        return None
    try:
        ins = renaming._Insn(cs, x, x, False)
    except renaming.NoProof:
        return "noproof"
    return " ".join(f"{k}{'b' if r == 'usedef' else r[0]}" for k, r in ins.roles) or "-"


def facts_answer(x) -> str:
    i = abi_facts.Insn.of(x)
    ops = [op for op in x.operands if op.type == c.ARM64_OP_REG]
    keys = [abi_facts.reg_key(op.reg) for op in ops]
    out = []
    for k, key in enumerate(keys):
        flags = "".join(f for f, s in (("u", i.uses), ("d", i.defs), ("m", i.may_defs)) if key in s)
        out.append(f"{k}{flags or '-'}")
    named = set(keys)
    extra = sorted((str(key) for key in (i.uses | i.defs | i.may_defs) if key not in named))
    for key in extra:
        k = key if not key.isdigit() else int(key)
        flags = "".join(f for f, s in (("u", i.uses), ("d", i.defs), ("m", i.may_defs)) if k in s)
        out.append(f"r{key}{flags}")
    return (" ".join(out) or "-") + (" v" if i.vec else "")


def sweep(n: int) -> dict[str, set[str]]:
    """{"W <pattern>" or "F <pattern>": the answers its words got} for slice n."""
    cs = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_ARM)
    cs.detail = True
    out: dict[str, set[str]] = {}
    for w in words(n):
        x = next(cs.disasm(struct.pack("<I", w), 0x1000), None)
        if x is None:
            continue
        p = pattern(x.op_str, x.mnemonic)
        try:
            f = facts_answer(x)
        except Exception as e:  # noqa: BLE001  (an instruction the facts cannot read: recorded as such)
            f = f"error {type(e).__name__}"
        out.setdefault("F " + p, set()).add(f)
        wa = walk_answer(cs, x)
        if wa is not None:
            out.setdefault("W " + p, set()).add(wa)
    return out


def path(n: int) -> Path:
    return DATA / f"roles_sweep_{n}.txt"


def render(n: int, table: dict[str, set[str]]) -> str:
    head = (f"# tools/tests/test_roles_sweep.py, slice {n}: capstone {capstone.__version__}, "
            f"{sum(1 for k in table if k[0] == 'W')} walk and {sum(1 for k in table if k[0] == 'F')} facts patterns\n")
    lines = []
    for p in sorted({k[2:] for k in table}):
        f, w = table.get("F " + p), table.get("W " + p)
        lines.append(f"{p} = {'|'.join(sorted(f or ()))}" + (f" ;; {'|'.join(sorted(w))}" if w else "") + "\n")
    return head + "".join(lines)


def read(n: int) -> tuple[str, dict[str, set[str]]]:
    """(the header line, the table) of slice n's file: one line per pattern, `<pattern> = <facts answers>` and
    ` ;; <walk answers>` when the walk understands it."""
    lines = path(n).read_text(encoding="utf-8").splitlines()
    table = {}
    for line in lines[1:]:
        p, _, v = line.partition(" = ")
        f, _, w = v.partition(" ;; ")
        if f:
            table["F " + p] = set(f.split("|"))
        if w:
            table["W " + p] = set(w.split("|"))
    return lines[0], table


def differences(n: int) -> list[str]:
    head, want = read(n)
    got = sweep(n)
    out = [f"{k}: expected {sorted(want.get(k, ()))}, got {sorted(got.get(k, ()))}"
           for k in sorted(set(want) | set(got)) if want.get(k) != got.get(k)]
    return out


@unittest.skipIf(capstone is None, "capstone is not installed")
class Pin(unittest.TestCase):
    """capstone_pin.require: another version is refused, DREAD_CAPSTONE_UNPINNED=1 notwithstanding, except in a
    process that called for_sweep() (the sweep's --write path)."""

    def setUp(self):
        self.saved = (capstone.__version__, capstone_pin._ok, capstone_pin._sweep,
                      os.environ.get("DREAD_CAPSTONE_UNPINNED"))
        capstone.__version__, capstone_pin._ok, capstone_pin._sweep = "0.0.1", False, False
        os.environ["DREAD_CAPSTONE_UNPINNED"] = "1"

    def tearDown(self):
        capstone.__version__, capstone_pin._ok, capstone_pin._sweep, env = self.saved
        if env is None:
            os.environ.pop("DREAD_CAPSTONE_UNPINNED", None)
        else:
            os.environ["DREAD_CAPSTONE_UNPINNED"] = env

    def test_the_variable_alone_does_not_admit_another_version(self):
        with self.assertRaisesRegex(RuntimeError, "capstone 0.0.1 is installed"):
            capstone_pin.require()

    def test_the_sweep_s_write_path_admits_it_with_the_variable(self):
        capstone_pin.for_sweep()
        capstone_pin.require()
        capstone_pin._ok = False
        del os.environ["DREAD_CAPSTONE_UNPINNED"]
        with self.assertRaises(RuntimeError):
            capstone_pin.require()


@unittest.skipIf(capstone is None, "capstone is not installed")
class RolesSweep(unittest.TestCase):
    def check(self, n: int):
        head, _ = read(n)
        self.assertIn(f"capstone {capstone.__version__},", head,
                      "the expectation was made under another capstone: regenerate and read it (module docstring)")
        diff = differences(n)
        self.assertEqual(diff[:20], [], f"{len(diff)} patterns differ from {path(n).name} (module docstring)")

    def test_slice_1(self):
        self.check(1)

    @unittest.skipUnless(os.environ.get("DREAD_ROLES_SWEEP") == "all", "DREAD_ROLES_SWEEP=all checks slices 2 and 3")
    def test_slices_2_and_3(self):
        self.check(2)
        self.check(3)

    def test_the_known_capstone_errors_are_covered(self):
        # (R2-1: the forms the review found; each answer is the joined one, not capstone's)
        _, table = read(1)
        # adds: capstone marks the destination read only; the rule's write stands (_capstone_wrong)
        self.assertEqual(table["W adds w0, w1, #i"], {"0d 1u"})
        # umov and smov of element 0: capstone reports no access; the rule's read counts, and the write is possible
        # (it sets a register for a later call) but not sure (it does not hide an earlier value)
        self.assertEqual(table["F umov w0, v1.h[0]"], {"0m 1u"})
        self.assertEqual(table["F smov w0, v1.h[0]"], {"0m 1u v"})
        # a structure load's third list register: written
        # a structure load's third list register: written (the first two capstone marks read and written, the
        # rule written: a disagreement, so read and written)
        self.assertEqual(table["W ld3 {v0.16b, v1.16b, v2.16b}, [x3], #i"], {"0b 1b 2d"})


def main() -> int:
    if "--write" not in sys.argv:
        return unittest.main(module=__name__, argv=[a for a in sys.argv if a != "--write"]) or 0
    DATA.mkdir(exist_ok=True)
    for n in (int(a) for a in sys.argv[2:]) if len(sys.argv) > 2 else SLICES:
        table = sweep(n)
        path(n).write_text(render(n, table), encoding="utf-8", newline="\n")
        print(f"{path(n)}: {len(table)} patterns")
    return 0


if __name__ == "__main__":
    sys.exit(main())
