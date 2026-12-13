#!/usr/bin/env python3
"""Proofs that one way of one conditional branch of the original can never be taken (owner, 2026-12-12).

The owner decided on 2026-12-12 that a branch no input can take counts as covered only with a recorded proof that it
cannot flip, one branch at a time, never by pattern (docs/reference.md, "Decisions made"). The functional tier
(tools/equiv_test.py --any-kind, verdict `behaves`) needs every instruction of the original run and every conditional
branch taken both ways (coverage_verdict), so a function whose original tests a null pointer again with nothing in
between, or re-checks in a case block the value its jump table already decided, could never pass, however its draft
behaves. This module proves such a branch one way only, from the original's own instructions, and keeps the proofs a
person chose to record in data/branch_proofs.csv. tools/equiv_test.py counts a recorded way as covered, and the
instructions only that way reaches as run, only when the proof holds again at the time of judging (excused()).

The proof (prove): a forward analysis of the original function's instructions over its control-flow graph, from its
entry, of what is known of the values in the integer registers. Nothing is sampled: a way the analysis finds
impossible is impossible on every input, under the assumptions below.

  values     each register holds a value number. A value read at 32 or 64 bits has, per width, a set of possible
             unsigned values: a list of disjoint ranges, and bits known to be 0 and known to be 1 (Abs). A value written
             through a w<n> destination has its upper 32 bits zero (the architecture's rule), so its two widths read
             alike (`zext`). Nothing is kept of memory: a load gives a new value, bounded only by its width (ldrb,
             ldrh: 8 and 16 bits). Value numbers are local to a pass over one block: at every block's entry the values
             are renamed by the registers that hold them (("in", block, first register)), and a value written in the
             block is named by its instruction and register, so the same name never stands for two values (a loop's
             second pass over an instruction renames everything at the next block's entry first).
  writes     every register an instruction may write (tools/abi_facts.py Insn.may_defs: what capstone or the operand
             rules of tools/dread/renaming.py report, and the first register operand when no rule covers it), and a
             write-back base, gets a new value. Exactly known: a register copy (`mov x<d>, x<s>` keeps the value;
             `mov w<d>, w<s>` keeps its low half), a constant (`mov`), `and` with an immediate, a zero extension or
             a right shift by an immediate, a `cset`, and the width of a narrow load. Anything else is a new value
             with no facts. A call (`bl`, `blr`) writes x0-x18, x30 and the flags (AAPCS64: x19-x29 and sp are kept);
             `svc`, `hvc` and `smc` write every register.
  flags      a compare is remembered as (its kind, its address, its first operand's value and width, its second
             operand: an immediate, or a value): `cmp` and `subs` (a - b), `cmn` and `adds` with an immediate (a + b),
             `tst` and `ands` with an immediate (a & b). Any other write of the flags forgets them: one capstone
             reports (an access list or update_flags) or one of FLAG_WRITES.
  branches   cbz and cbnz test a register's value at its width, tbz and tbnz one bit, b.<cond> the remembered compare:
             eq, ne, hs, lo, hi, ls, ge, lt, gt, le and mi, pl after `cmp`; eq and ne after `cmn`; eq, ne, mi and pl
             after `tst`. Any other condition, or flags not remembered, is decided by nothing and refines nothing. On
             each way out of a branch the tested value's set is cut to the values that take that way; a way whose set
             is empty is never taken, and nothing flows along it.
  switches   a `br` of Clang's jump table goes to the targets its table holds, read from the original's image with the
             entry count from its own bounds check (tools/abi_facts.py AbiFacts.table_targets, strict, with every table
             of the function agreeing: tables_agree). On the way to each target, the value the bounds check compared
             is cut to the indices whose entry is that target. A `br` with an `adr` in the ten instructions before it
             whose table cannot be read refuses the whole function; any other `br` leaves the function (a tail call).
  loops      blocks are run to a fixed point; a value's ranges that still grow after WIDEN passes over a block are
             widened to everything. More than MAX_PASSES passes in all refuses the function.

A function is refused (no proof of any branch) when an instruction does not decode, when a jump table cannot be read,
when a block is not reached along the graph's edges from the entry (it is reached some way the graph does not show:
a dispatch of another shape, a computed goto; or it is dead code), or when the analysis does not settle. Refusing proves nothing and costs nothing: the branch stays uncovered.

What a proof assumes beyond its own checks, as the equivalence proofs do (tools/dread/renaming.py): that capstone
decodes operands rightly (the pinned version, tools/dread/capstone_pin.py) and Insn.may_defs names every register an
instruction may write; that callees follow AAPCS64; that code is entered only at a function's entry (the game is
built with -fno-exceptions, so there are no landing pads); and that the original's jump tables are what its image
holds (the image is read-only).

The record, data/branch_proofs.csv: `function,branch,impossible,prover,proof`. `function` and `branch` are addresses
(0x + 10 hex digits), `impossible` is `taken` or `not taken` (the way no input takes), `prover` is PROVER when the
row was written, and `proof` is the fact the analysis derived (proof_text). A row is added by `record`, never by hand,
one branch at a time, by the person or session that wants that branch covered; `check` proves every row again and
fails on any that no longer holds or reads otherwise. A change to the analysis raises PROVER; rows are then proved
again (check --write rewrites their text and prover, and refuses one that no longer holds).

How tools/equiv_test.py uses a row (excused): the recorded way of the branch counts as taken; the instructions that
only that way reaches (reachable from the entry along every edge, but not once the recorded ways are removed) count
as run; and a conditional branch among them needs neither way. Only rows that prove again on the original's bytes at
the time of judging count; a row the analysis no longer proves counts for nothing.

Usage: python tools/branch_proof.py --version 2.1.0 ADDR [ADDR...]          # the branches each function decides
       python tools/branch_proof.py --version 2.1.0 record FUNCTION BRANCH   # add the row, if it proves
       python tools/branch_proof.py check                                    # the table's form (no game data)
       python tools/branch_proof.py --version 2.1.0 check [--write]          # and every row proved again

A recorded row counts in a verdict from the next time the function is judged (tools/equiv_test.py --rejudge --only).
"""

from __future__ import annotations

import argparse
import csv
import io
import sys
from dataclasses import dataclass, field
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

ROOT = Path(__file__).resolve().parent.parent
TABLE = ROOT / "data" / "branch_proofs.csv"
FIELDS = ["function", "branch", "impossible", "prover", "proof"]
OUTCOMES = ("taken", "not taken")
PROVER = 1          # raise when the analysis changes: every row is then proved again (check --write)
WIDEN = 3           # passes over a block after which a value's ranges that still grow become everything
MAX_PASSES = 4000   # block passes in all before a function is refused
MAX_RANGES = 16     # ranges a value keeps; more are merged (over the smallest gaps)
MASK = {32: (1 << 32) - 1, 64: (1 << 64) - 1}
CALL_WRITES = frozenset(range(19)) | {30}            # AAPCS64: x0-x18 and the link register
ALL_GPRS = frozenset(range(31)) | {"sp"}
COND_BRANCHES = ("cbz", "cbnz", "tbz", "tbnz")
# writes of the flags capstone's access lists leave out (`msr nzcv, x0` lists none)
FLAG_WRITES = frozenset({"msr", "cfinv", "setf8", "setf16", "rmif", "axflag", "xaflag"})
ENDS = ("ret", "retaa", "retab", "brk", "udf", "hlt")


# --- sets of values ----------------------------------------------------------------------------------------------

def _norm(ranges, w: int) -> tuple:
    """Sorted, disjoint, merged ranges within [0, 2**w), at most MAX_RANGES (the smallest gaps closed first)."""
    rs = sorted((max(lo, 0), min(hi, MASK[w])) for lo, hi in ranges if lo <= hi and hi >= 0 and lo <= MASK[w])
    out: list[list[int]] = []
    for lo, hi in rs:
        if out and lo <= out[-1][1] + 1:
            out[-1][1] = max(out[-1][1], hi)
        else:
            out.append([lo, hi])
    while len(out) > MAX_RANGES:
        k = min(range(len(out) - 1), key=lambda i: out[i + 1][0] - out[i][1])
        out[k][1] = out[k + 1][1]
        del out[k + 1]
    return tuple((lo, hi) for lo, hi in out)


def _intersect(a: tuple, b: tuple) -> tuple:
    out = []
    i = j = 0
    while i < len(a) and j < len(b):
        lo, hi = max(a[i][0], b[j][0]), min(a[i][1], b[j][1])
        if lo <= hi:
            out.append((lo, hi))
        if a[i][1] < b[j][1]:
            i += 1
        else:
            j += 1
    return tuple(out)


def _complement(a: tuple, w: int) -> tuple:
    out, at = [], 0
    for lo, hi in a:
        if lo > at:
            out.append((at, lo - 1))
        at = hi + 1
    if at <= MASK[w]:
        out.append((at, MASK[w]))
    return tuple(out)


def next_fit(lo: int, kz: int, ko: int, w: int) -> int | None:
    """The least v >= lo below 2**w with no bit of kz set and every bit of ko set; None when there is none."""
    if lo > MASK[w] or kz & ko:
        return None
    if lo & kz == 0 and lo & ko == ko:
        return lo
    for i in range(w):
        bit = 1 << i
        if lo & bit or kz & bit:
            continue
        above = ~((bit << 1) - 1) & MASK[w]
        prefix = lo & above
        if prefix & kz or (prefix & ko) != (ko & above):
            continue
        v = prefix | bit | (ko & (bit - 1))
        return v
    return None


@dataclass(frozen=True)
class Abs:
    """The values one value may have read at one width: in one of `ranges`, no bit of `kz` set, every bit of `ko` set."""
    w: int
    ranges: tuple
    kz: int = 0
    ko: int = 0

    @staticmethod
    def top(w: int) -> "Abs":
        return Abs(w, ((0, MASK[w]),))

    @staticmethod
    def const(w: int, v: int) -> "Abs":
        v &= MASK[w]
        return Abs(w, ((v, v),), MASK[w] & ~v, v)

    def empty(self) -> bool:
        return all(self._first(lo, hi) is None for lo, hi in self.ranges)

    def _first(self, lo: int, hi: int) -> int | None:
        v = next_fit(lo, self.kz, self.ko, self.w)
        return v if v is not None and v <= hi else None

    def meets(self, ranges: tuple = None, kz: int = 0, ko: int = 0) -> bool:
        """Whether some value of this set lies in `ranges` (all, when None) with the extra known bits."""
        rs = self.ranges if ranges is None else _intersect(self.ranges, ranges)
        k0, k1 = self.kz | kz, self.ko | ko
        return any(next_fit(lo, k0, k1, self.w) is not None and next_fit(lo, k0, k1, self.w) <= hi for lo, hi in rs)

    def cut(self, ranges: tuple = None, kz: int = 0, ko: int = 0) -> "Abs":
        rs = self.ranges if ranges is None else _intersect(self.ranges, ranges)
        return Abs(self.w, _norm(rs, self.w), self.kz | kz, self.ko | ko)

    def join(self, other: "Abs") -> "Abs":
        return Abs(self.w, _norm(self.ranges + other.ranges, self.w), self.kz & other.kz, self.ko & other.ko)

    def singleton(self) -> int | None:
        if len(self.ranges) == 1 and self.ranges[0][0] == self.ranges[0][1]:
            v = self.ranges[0][0]
            return v if v & self.kz == 0 and v & self.ko == self.ko else None
        return None

    def text(self) -> str:
        """A deterministic description (proof_text)."""
        parts = []
        if self.ranges != ((0, MASK[self.w]),):
            parts.append("in " + ", ".join(f"{lo:#x}" if lo == hi else f"[{lo:#x}, {hi:#x}]" for lo, hi in self.ranges))
        if self.kz:
            parts.append(f"bits {self.kz:#x} clear")
        if self.ko:
            parts.append(f"bits {self.ko:#x} set")
        return "; ".join(parts) or "anything"


def _signed_ranges(slo: int, shi: int, w: int) -> tuple:
    """Unsigned ranges of the values whose signed reading at width w lies in [slo, shi]."""
    half = 1 << (w - 1)
    slo, shi = max(slo, -half), min(shi, half - 1)
    if slo > shi:
        return ()
    out = []
    if slo < 0:
        out.append((slo + (1 << w), min(shi, -1) + (1 << w)))
    if shi >= 0:
        out.append((max(slo, 0), shi))
    return _norm(out, w)


def compare_set(cond: str, c: int, w: int) -> tuple | None:
    """The unsigned ranges of the values a for which `cmp a, c` at width w sets the flags so `cond` holds."""
    c &= MASK[w]
    half = 1 << (w - 1)
    sc = c - (1 << w) if c >= half else c
    m = MASK[w]
    table = {
        "eq": ((c, c),), "ne": _complement(((c, c),), w),
        "hs": ((c, m),), "lo": ((0, c - 1),) if c else (),
        "hi": ((c + 1, m),) if c < m else (), "ls": ((0, c),),
        "ge": _signed_ranges(sc, half - 1, w), "lt": _signed_ranges(-half, sc - 1, w),
        "gt": _signed_ranges(sc + 1, half - 1, w), "le": _signed_ranges(-half, sc, w),
    }
    if cond in table:
        return _norm(table[cond], w)
    if cond in ("mi", "pl"):   # N: the top bit of a - c (mod 2**w): a in [c + half, c + 2**w - 1] (mod 2**w)
        lo, hi = c + half, c + m
        if hi <= m:
            neg = ((lo, hi),)
        elif lo > m:
            neg = ((lo - (1 << w), hi - (1 << w)),)
        else:
            neg = ((lo, m), (0, hi - (1 << w)))
        neg = _norm(neg, w)
        return neg if cond == "mi" else _complement(neg, w)
    return None


# --- the state of a pass -----------------------------------------------------------------------------------------

@dataclass
class State:
    regs: dict            # register key (0-30, "sp") -> value name
    cons: dict            # (value name, width) -> Abs; a missing one is everything
    zext: set             # value names whose upper 32 bits are zero
    flags: tuple | None   # (kind, address, value, width, operand), operand ("imm", c) or ("val", name)

    def copy(self) -> "State":
        return State(dict(self.regs), dict(self.cons), set(self.zext), self.flags)

    def get(self, v, w: int) -> Abs:
        if v == ("zero",):
            return Abs.const(w, 0)
        a = self.cons.get((v, w))
        if a is None and w == 32 and v in self.zext:
            a = self.cons.get((v, 64))
            a = None if a is None else Abs(32, _norm(_intersect(a.ranges, ((0, MASK[32]),)), 32), a.kz & MASK[32],
                                           a.ko & MASK[32])
        if a is None and w == 64 and v in self.zext:
            a32 = self.cons.get((v, 32)) or Abs.top(32)
            return Abs(64, a32.ranges, a32.kz | (MASK[64] & ~MASK[32]), a32.ko)
        if a is None:
            return Abs.top(w)
        if w == 64 and v in self.zext:
            a = a.cut(kz=MASK[64] & ~MASK[32])
        return a

    def put(self, v, w: int, a: Abs) -> None:
        self.cons[(v, w)] = a
        if v in self.zext:   # (the two widths read alike: keep them together)
            other = 64 if w == 32 else 32
            if other == 32:
                self.cons[(v, 32)] = Abs(32, _norm(_intersect(a.ranges, ((0, MASK[32]),)), 32), a.kz & MASK[32],
                                         a.ko & MASK[32])
            else:
                self.cons[(v, 64)] = Abs(64, a.ranges, a.kz | (MASK[64] & ~MASK[32]), a.ko)

    def refine(self, v, w: int, ranges: tuple = None, kz: int = 0, ko: int = 0) -> bool:
        """Cut the value's set; False when nothing is left (the way is never taken)."""
        a = self.get(v, w).cut(ranges, kz, ko)
        if a.empty():
            return False
        if v != ("zero",):
            self.put(v, w, a)
        return True


class Refused(Exception):
    """The function is not analysed: nothing is proved about any of its branches."""


# --- the instructions ---------------------------------------------------------------------------------------------

@dataclass
class Code:
    address: int
    raw: list            # capstone instructions
    ins: list            # abi_facts Insn, one per instruction
    starts: list = field(default_factory=list)   # block starts, in address order
    succ: dict = field(default_factory=dict)     # block start -> [(target block start, edge)], edge: ("taken"|"not taken"|("case", target)|"next")


def _gpr(name: str):
    """(key, width) of an integer register name; ("zr", w) for the zero register; None for any other."""
    name = {"fp": "x29", "lr": "x30"}.get(name, name)
    if name in ("xzr", "wzr"):
        return ("zr", 64 if name == "xzr" else 32)
    if name == "sp":
        return ("sp", 64)
    if name == "wsp":
        return ("sp", 32)
    if name[0] in "xw" and name[1:].isdigit():
        return (int(name[1:]), 64 if name[0] == "x" else 32)
    return None


def decode(code: bytes, address: int, table_targets=None) -> Code:
    """The function's instructions and its control-flow graph. `table_targets(ins, i)` gives a switch br's targets in
    index order (AbiFacts.table_targets, strict), or None."""
    import abi_facts
    raw = list(abi_facts.CS.disasm(code, address))
    if len(raw) * 4 != len(code) or not raw:
        raise Refused("an instruction does not decode")
    ins = [abi_facts.Insn.of(x) for x in raw]
    end = address + len(code)
    at = {x.address: k for k, x in enumerate(raw)}
    starts = {address}
    exits: dict[int, list] = {}
    for k, x in enumerate(raw):
        m = x.mnemonic
        nxt = x.address + 4
        out: list | None = None
        if m == "b":
            t = ins[k].imms[0]
            out = [(t, "next")] if address <= t < end else []
        elif m.startswith("b.") or m in COND_BRANCHES:
            t = ins[k].imms[-1]
            out = ([(t, "taken")] if address <= t < end else []) + [(nxt, "not taken")]
        elif m == "br":
            if abi_facts.AbiFacts.jump_table(ins, k):
                targets = table_targets(ins, k) if table_targets else None
                if targets is None or not all(address <= t < end and t in at for t in targets):
                    raise Refused(f"the jump table of the br at {x.address:#x} is not read")
                out = [(t, ("case", t)) for t in dict.fromkeys(targets)]
            else:
                out = []           # (a tail call through a register)
        elif m in ENDS:
            out = []
        if out is None:
            continue
        exits[x.address] = out
        for t, _ in out:
            if t < end:
                starts.add(t)
        if nxt < end:
            starts.add(nxt)
    if not all(s in at for s in starts):
        raise Refused("a branch lands inside an instruction")
    order = sorted(starts)
    c = Code(address, raw, ins, order)
    for n, s in enumerate(order):
        last = (order[n + 1] if n + 1 < len(order) else end) - 4
        if last in exits:
            c.succ[s] = [(t, e) for t, e in exits[last] if t < end]
        else:
            c.succ[s] = [(last + 4, "next")] if last + 4 < end else []
    return c


def _block(c: Code, s: int) -> range:
    n = c.starts.index(s)
    end = c.starts[n + 1] if n + 1 < len(c.starts) else c.address + 4 * len(c.raw)
    return range((s - c.address) // 4, (end - c.address) // 4)


# --- one pass over a block --------------------------------------------------------------------------------------

def _value(st: State, op_name: str):
    """(value name, width) a register operand reads; constants of the zero register are named ("zero",)."""
    g = _gpr(op_name)
    if g is None:
        return None
    key, w = g
    if key == "zr":
        return ("zero",), w
    v = st.regs.get(key)
    if v is None:
        v = ("entry", key)
        st.regs[key] = v
    return v, w


def _flags_of(x, st: State):
    """The remembered compare x sets, or None (any other write of the flags)."""
    from capstone import arm64
    m = x.mnemonic
    ops = list(x.operands)
    kind = {"cmp": "cmp", "subs": "cmp", "cmn": "cmn", "adds": "cmn", "tst": "tst", "ands": "tst"}.get(m)
    if kind is None:
        return None
    if m in ("subs", "adds", "ands"):
        ops = ops[1:]
    if len(ops) != 2 or ops[0].type != arm64.ARM64_OP_REG or ops[0].shift.type or ops[0].ext:
        return None
    a = _value(st, x.reg_name(ops[0].reg))
    if a is None:
        return None
    second = ops[1]
    if second.type == arm64.ARM64_OP_IMM:
        imm = second.imm
        if second.shift.type == arm64.ARM64_SFT_LSL:
            imm <<= second.shift.value
        elif second.shift.type:
            return None
        return (kind, x.address, a[0], a[1], ("imm", imm & MASK[a[1]]))
    if second.type == arm64.ARM64_OP_REG and not second.shift.type and not second.ext and kind == "cmp":
        b = _value(st, x.reg_name(second.reg))
        if b is None or b[1] != a[1]:
            return None
        return (kind, x.address, a[0], a[1], ("val", b[0]))
    return None


def step(c: Code, k: int, st: State) -> None:
    """Run instruction k on the state (writes and flags; a branch's own effect is the edges')."""
    from capstone import arm64
    x, y = c.raw[k], c.ins[k]
    m = x.mnemonic
    name = ("def", x.address)
    if m in ("svc", "hvc", "smc"):
        for r in ALL_GPRS:
            st.regs[r] = name + (r,)
        st.flags = None
        return
    if m in ("bl", "blr"):
        for r in CALL_WRITES:
            st.regs[r] = name + (r,)
        st.flags = None
        return
    if m == "br" or m.startswith("b.") or m in COND_BRANCHES or m == "b" or m in ENDS:
        return
    # the flags first (they read the values before this instruction writes any)
    if "nzcv" in y.may_defs or x.update_flags or m in FLAG_WRITES:
        st.flags = _flags_of(x, st)
    regs = [op for op in x.operands if op.type == arm64.ARM64_OP_REG]
    first = _gpr(x.reg_name(regs[0].reg)) if regs else None
    # what the destination is known to hold, computed before any write
    known = None   # ("copy", value) | ("abs", {w: Abs}, zext)
    if first is not None and first[0] not in ("zr",) and first[0] in y.defs and not x.writeback:
        known = _known(x, st, regs, first)
    for r in y.may_defs:
        if isinstance(r, int) and r <= 30 or r == "sp":
            st.regs[r] = name + (r,)
    mem = [op for op in x.operands if op.type == arm64.ARM64_OP_MEM]
    if mem and x.writeback:   # (a write-back base: written whatever the access lists say)
        b = _gpr(x.reg_name(mem[0].mem.base))
        if b is not None and b[0] != "zr":
            st.regs[b[0]] = name + (b[0],)
    if first is None or first[0] == "zr" or first[0] not in y.may_defs:
        return
    key, w = first
    v = name + (key,)
    if known is not None and known[0] == "copy":
        st.regs[key] = known[1]
        return
    if w == 32 and key in y.defs:
        st.zext.add(v)
    if known is not None:
        for kw, a in known[1].items():
            st.put(v, kw, a)


def _known(x, st: State, regs, first):
    """What the destination of x holds, where it is exactly known (step); None otherwise."""
    from capstone import arm64
    m = x.mnemonic
    key, w = first
    imms = [op for op in x.operands if op.type == arm64.ARM64_OP_IMM]
    srcs = regs[1:]
    if m == "mov" and len(srcs) == 1 and not imms and not srcs[0].shift.type and not srcs[0].ext:
        s = _value(st, x.reg_name(srcs[0].reg))
        if s is None or s[1] != w:
            return None
        if w == 64:
            return ("copy", s[0])
        return ("abs", {32: st.get(s[0], 32)}, True)
    if m in ("mov", "movz", "movn") and not srcs and len(imms) == 1 and not imms[0].shift.type:
        # (capstone's `mov` shows the value; an unaliased `movn` its immediate, which the value inverts)
        v = (~imms[0].imm if m == "movn" else imms[0].imm) & MASK[w]
        return ("abs", {w: Abs.const(w, v)}, w == 32)
    if m == "and" and len(srcs) == 1 and len(imms) == 1 and not srcs[0].shift.type:
        mask = imms[0].imm & MASK[w]
        s = _value(st, x.reg_name(srcs[0].reg))
        if s is None or s[1] != w:
            return None
        sa = st.get(s[0], w)
        return ("abs", {w: Abs(w, ((0, mask),), (MASK[w] & ~mask) | sa.kz, sa.ko & mask)}, w == 32)
    if m in ("uxtb", "uxth") and len(srcs) == 1:
        keep = 0xFF if m == "uxtb" else 0xFFFF
        return ("abs", {w: Abs(w, ((0, keep),), MASK[w] & ~keep)}, w == 32)
    if m in ("lsr", "ubfx") and len(srcs) == 1 and imms:
        bits = w - imms[0].imm if m == "lsr" else imms[1].imm if len(imms) > 1 else None
        if bits is None or not 0 < bits <= w:
            return None
        keep = (1 << bits) - 1
        return ("abs", {w: Abs(w, ((0, keep),), MASK[w] & ~keep)}, w == 32)
    if m in ("cset", "csetm") and not srcs:
        hi = 1 if m == "cset" else MASK[w]
        return ("abs", {w: Abs(w, ((0, 0), (hi, hi)), 0 if m == "csetm" else MASK[w] & ~1)}, w == 32)
    if m in ("ldrb", "ldrh", "ldarb", "ldarh", "ldaxrb", "ldaxrh", "ldxrb", "ldxrh") and not srcs:
        keep = 0xFF if m.endswith("b") else 0xFFFF
        return ("abs", {w: Abs(w, ((0, keep),), MASK[w] & ~keep)}, w == 32)
    return None


# --- branches -----------------------------------------------------------------------------------------------------

def ways(c: Code, k: int, st: State):
    """{"taken": State | None, "not taken": State | None} out of the conditional branch at c.raw[k] (None: never taken
    that way), and a description of what decided it."""
    from capstone import arm64
    x = c.raw[k]
    m = x.mnemonic
    out = {"taken": st.copy(), "not taken": st.copy()}
    what = None
    if m in COND_BRANCHES:
        r = _value(st, x.reg_name(x.operands[0].reg))
        if r is None:
            return out, None
        v, w = r
        if m in ("cbz", "cbnz"):
            zero = ((0, 0),)
            sets = {"cbz": (zero, _complement(zero, w)), "cbnz": (_complement(zero, w), zero)}[m]
            for way, rs in zip(("taken", "not taken"), sets):
                if not out[way].refine(v, w, ranges=rs):
                    out[way] = None
        else:
            bit = 1 << x.operands[1].imm
            if bit > MASK[w]:
                return out, None
            set_when = {"tbnz": "taken", "tbz": "not taken"}[m]
            for way in out:
                if not (out[way].refine(v, w, ko=bit) if way == set_when else out[way].refine(v, w, kz=bit)):
                    out[way] = None
        what = (x.reg_name(x.operands[0].reg), st.get(v, w))
        return out, what
    cond = m[2:]
    if cond in ("al", "nv"):
        out["not taken"] = None
        return out, ("always", None)
    f = st.flags
    if f is None:
        return out, None
    kind, at, v, w, operand = f
    if operand[0] == "imm":
        c_ = operand[1]
    else:
        c_ = st.get(operand[1], w).singleton()
        if c_ is None:
            return out, None
    if kind == "cmp":
        rs = compare_set(cond, c_, w)
        if rs is None:
            return out, None
        cut = {"taken": rs, "not taken": _complement(rs, w)}
        for way in out:
            if not out[way].refine(v, w, ranges=cut[way]):
                out[way] = None
    elif kind == "cmn":
        if cond not in ("eq", "ne"):
            return out, None
        eq = ((-c_ & MASK[w], -c_ & MASK[w]),)
        cut = {"eq": eq, "ne": _complement(eq, w)}
        other = "ne" if cond == "eq" else "eq"
        for way, cc in (("taken", cond), ("not taken", other)):
            if not out[way].refine(v, w, ranges=cut[cc]):
                out[way] = None
    elif kind == "tst":
        mask = c_
        if cond in ("mi", "pl"):
            top = 1 << (w - 1)
            if not mask & top:
                (out.__setitem__("taken" if cond == "mi" else "not taken", None))
            else:
                set_way = "taken" if cond == "mi" else "not taken"
                for way in out:
                    if out[way] is None:
                        continue
                    if not (out[way].refine(v, w, ko=top) if way == set_way else out[way].refine(v, w, kz=top)):
                        out[way] = None
        elif cond in ("eq", "ne"):
            zero_way = "taken" if cond == "eq" else "not taken"
            nonzero_way = "not taken" if cond == "eq" else "taken"
            if not out[zero_way].refine(v, w, kz=mask):
                out[zero_way] = None
            a = st.get(v, w)
            if not any(a.meets(kz=0, ko=1 << b) for b in range(w) if mask >> b & 1):
                out[nonzero_way] = None
            elif bin(mask).count("1") == 1:
                if not out[nonzero_way].refine(v, w, ko=mask):
                    out[nonzero_way] = None
        else:
            return out, None
    else:
        return out, None
    what = (f"the value compared at {at:#x}", st.get(v, w))
    return out, what


def _switch_cut(c: Code, k: int, st: State, target: int, targets: list) -> State | None:
    """The state on the way from the switch br at c.raw[k] to `target`: the index its bounds check compared cut to the
    entries that hold the target, when the remembered compare is that bounds check; else unchanged."""
    import abi_facts
    parsed = abi_facts.AbiFacts.dispatch(c.ins, k)
    out = st.copy()
    f = st.flags
    if parsed is None or f is None:
        return out
    k_cmp = parsed[5]
    if k_cmp is None or f[0] != "cmp" or f[1] != c.raw[k_cmp].address:
        return out
    _, _, v, w, _ = f
    idx = tuple((n, n) for n, t in enumerate(targets) if t == target)
    if not out.refine(v, w, ranges=_norm(idx, w)):
        return None
    return out


# --- joins and the fixed point ------------------------------------------------------------------------------------

def join(block: int, states: list) -> State:
    """The state at a block's entry from its predecessors' states: registers that hold the same value in every
    predecessor share one ("in", block, first register) name; a value's sets are joined; flags are kept when every
    predecessor remembers the same compare of the same values."""
    regs: dict = {}
    cons: dict = {}
    zext: set = set()
    keys = sorted({r for s in states for r in s.regs}, key=str)
    groups: dict[tuple, object] = {}

    def name_of(tup, label):
        if tup not in groups:
            groups[tup] = ("in", block, label)
            nm = groups[tup]
            for w in (32, 64):
                a = None
                for s, v in zip(states, tup):
                    b = s.get(v, w)
                    a = b if a is None else a.join(b)
                if a != Abs.top(w):
                    cons[(nm, w)] = a
            if all(v in s.zext for s, v in zip(states, tup)):
                zext.add(nm)
        return groups[tup]
    for r in keys:
        tup = tuple(s.regs.get(r, ("entry", r)) for s in states)
        regs[r] = name_of(tup, r)
    flags = None
    fs = [s.flags for s in states]
    if all(f is not None for f in fs) and len({(f[0], f[1], f[3], f[4][0]) for f in fs}) == 1:
        kind, at, _, w, (okind, _) = fs[0]
        a = name_of(tuple(f[2] for f in fs), "flags")
        if okind == "imm":
            if len({f[4][1] for f in fs}) == 1:
                flags = (kind, at, a, w, fs[0][4])
        else:
            b = name_of(tuple(f[4][1] for f in fs), "flags operand")
            flags = (kind, at, a, w, ("val", b))
    st = State(regs, cons, zext, flags)
    return st


def _same(a: State | None, b: State | None) -> bool:
    return a is not None and b is not None and a.regs == b.regs and a.cons == b.cons and a.zext == b.zext \
        and a.flags == b.flags


def _widen(old: State, new: State) -> State:
    for key, a in list(new.cons.items()):
        b = old.cons.get(key)
        if b is not None and a.ranges != b.ranges and a.join(b) != b:
            new.cons[key] = Abs(a.w, ((0, MASK[a.w]),), a.kz, a.ko)
    return new


@dataclass
class Result:
    code: Code
    entry: dict           # block start -> State at its entry (only reached blocks)
    decided: dict         # branch address -> (impossible way, proof text)


def analyse(code: bytes, address: int, table_targets=None) -> Result:
    """The fixed point of the analysis over one function (module docstring); raises Refused."""
    c = decode(code, address, table_targets)
    tables = {}
    for k, x in enumerate(c.raw):
        if x.mnemonic == "br":
            import abi_facts
            if abi_facts.AbiFacts.jump_table(c.ins, k):
                tables[x.address] = table_targets(c.ins, k)
    entry: dict[int, State] = {}
    incoming: dict[int, dict] = {s: {} for s in c.starts}
    visits: dict[int, int] = {}
    incoming[address][("entry",)] = State({r: ("entry", r) for r in ALL_GPRS}, {}, set(), None)
    work = [address]
    passes = 0
    while work:
        s = min(work)   # (lowest address first: close to reverse postorder for compiled code)
        work.remove(s)
        passes += 1
        if passes > MAX_PASSES:
            raise Refused("the analysis did not settle")
        states = list(incoming[s].values())
        new = join(s, states)
        visits[s] = visits.get(s, 0) + 1
        if s in entry and visits[s] > WIDEN:
            new = _widen(entry[s], new)
            new = join(s, [entry[s], new])
        if s in entry and _same(entry[s], new):
            continue
        entry[s] = new
        for (t, e), out in _flow(c, s, new, tables).items():
            if out is None:
                incoming[t].pop((s, e), None)   # (an edge no longer taken: cannot happen in a monotone pass; kept safe)
                continue
            incoming[t][(s, e)] = out
            if t not in work:
                work.append(t)
    # every block of the graph must be reachable along its edges: a block that is not is reached some way the graph
    # does not show (a dispatch of another shape than Clang's jump table, a computed goto), whose paths would be
    # missing at its merges (review of the first draft)
    if set(reach(c, set())) != set(c.starts):
        raise Refused("an instruction is not reached in the control-flow graph")
    # the decided branches, from the settled entry states
    decided = {}
    for s, st in entry.items():
        rng = _block(c, s)
        cur = st.copy()
        for k in rng:
            x = c.raw[k]
            if x.mnemonic.startswith("b.") or x.mnemonic in COND_BRANCHES:
                out, what = ways(c, k, cur)
                gone = [w for w in OUTCOMES if out[w] is None]
                if len(gone) == 1 and what is not None:
                    decided[x.address] = (gone[0], proof_text(x, gone[0], what))
                elif len(gone) == 2:
                    raise Refused(f"no way out of the branch at {x.address:#x}")
            step(c, k, cur)
    return Result(c, entry, decided)


def _flow(c: Code, s: int, st: State, tables: dict) -> dict:
    """{(successor block, edge): its incoming state, or None when that edge is never taken} of block s. Keyed by the
    edge too: both ways of a branch may go to one block (review of the first draft: a `cbz` to the next instruction
    lost its taken way's state)."""
    cur = st.copy()
    rng = _block(c, s)
    out: dict = {}
    last = rng[-1]
    for k in rng[:-1]:
        step(c, k, cur)
    x = c.raw[last]
    m = x.mnemonic
    if m.startswith("b.") or m in COND_BRANCHES:
        ws, _ = ways(c, last, cur)
        for t, e in c.succ[s]:
            out[(t, e)] = ws[e]
        return out
    if m == "br" and x.address in tables and tables[x.address] is not None:
        step(c, last, cur)
        for t, e in c.succ[s]:
            out[(t, e)] = _switch_cut(c, last, cur, t, tables[x.address])
        return out
    step(c, last, cur)
    for t, e in c.succ[s]:
        out[(t, e)] = cur.copy()
    return out


def proof_text(x, impossible: str, what) -> str:
    """The recorded proof: which way is never taken and the fact that decides it."""
    if what[0] == "always":
        return f"{x.mnemonic} is always taken"
    subject, a = what
    return f"{x.mnemonic} {'never' if impossible == 'taken' else 'always'} taken: {subject} is {a.text()} at " \
           f"{a.w} bits on every path from the entry"


def prove(code: bytes, address: int, table_targets=None) -> dict:
    """{branch address: (impossible way, proof text)} of the function; empty when it is refused."""
    try:
        return analyse(code, address, table_targets).decided
    except Refused:
        return {}


# --- the record and its use ---------------------------------------------------------------------------------------

def read_table(path: Path = TABLE) -> list[dict]:
    if not path.is_file():
        return []
    with path.open(newline="", encoding="utf-8") as f:
        return list(csv.DictReader(f))


def write_table(rows: list[dict], path: Path = TABLE) -> None:
    rows = sorted(rows, key=lambda r: (int(r["function"], 16), int(r["branch"], 16)))
    buf = io.StringIO()
    w = csv.DictWriter(buf, FIELDS, lineterminator="\n")
    w.writeheader()
    for r in rows:
        w.writerow({k: r[k] for k in FIELDS})
    path.write_text(buf.getvalue(), encoding="utf-8")


def rows_by_function(path: Path = TABLE) -> dict[int, dict[int, str]]:
    """{function: {branch: impossible way}} of the record."""
    out: dict[int, dict[int, str]] = {}
    for r in read_table(path):
        out.setdefault(int(r["function"], 16), {})[int(r["branch"], 16)] = r["impossible"]
    return out


def reach(c: Code, cut: set) -> set:
    """The block starts reachable from the entry without the edges in `cut` ((branch address, way))."""
    seen = {c.address}
    todo = [c.address]
    while todo:
        s = todo.pop()
        last = _block(c, s)[-1]
        for t, e in c.succ[s]:
            if (c.raw[last].address, e) in cut or t in seen:
                continue
            seen.add(t)
            todo.append(t)
    return seen


@dataclass(frozen=True)
class Excused:
    """What recorded proofs that hold excuse from coverage: ways of branches, instructions, branches."""
    ways: frozenset = frozenset()          # (branch address, way): counts as taken
    instructions: frozenset = frozenset()  # addresses that count as run
    branches: frozenset = frozenset()      # conditional branches that need neither way
    proofs: tuple = ()                     # the recorded rows that held, (branch, way)


def excused(code: bytes, address: int, recorded: dict[int, str], table_targets=None) -> Excused:
    """What the recorded ways of `address`'s branches excuse, counting only those the analysis proves again now."""
    if not recorded:
        return Excused()
    try:
        r = analyse(code, address, table_targets)
    except Refused:
        return Excused()
    held = {(b, way) for b, way in recorded.items() if r.decided.get(b, (None,))[0] == way}
    if not held:
        return Excused()
    c = r.code
    every = reach(c, set())
    left = reach(c, held)
    gone = every - left
    instr, branches = set(), set()
    for s in gone:
        for k in _block(c, s):
            x = c.raw[k]
            instr.add(x.address)
            if x.mnemonic.startswith("b.") or x.mnemonic in COND_BRANCHES:
                branches.add(x.address)
    return Excused(frozenset(held), frozenset(instr), frozenset(branches), tuple(sorted(held)))


# --- the command line ---------------------------------------------------------------------------------------------

def _hex(v: int) -> str:
    return f"0x{v:010x}"


def check_form(rows: list[dict], path: Path = TABLE) -> list[str]:
    """The table's form, without game data: header, addresses, ways, prover, one row per branch, sorted."""
    errors = []
    if path.is_file():
        first = path.read_text(encoding="utf-8").split("\n", 1)[0]
        if first != ",".join(FIELDS):
            errors.append(f"{path.name}: the header is not {','.join(FIELDS)}")
    seen = set()
    last = None
    for n, r in enumerate(rows, 2):
        try:
            f, b = int(r["function"], 16), int(r["branch"], 16)
        except (TypeError, ValueError):
            errors.append(f"line {n}: an address is not hexadecimal")
            continue
        if r["function"] != _hex(f) or r["branch"] != _hex(b):
            errors.append(f"line {n}: addresses are written 0x and ten hex digits")
        if not f <= b or b % 4 or f % 4:
            errors.append(f"line {n}: the branch is not an instruction of the function")
        if r["impossible"] not in OUTCOMES:
            errors.append(f"line {n}: impossible is `taken` or `not taken`")
        if not (r["prover"] or "").isdigit():
            errors.append(f"line {n}: prover is a number")
        if not (r["proof"] or "").strip():
            errors.append(f"line {n}: no proof text")
        if b in seen:
            errors.append(f"line {n}: a second row for the branch at {b:#x}")
        seen.add(b)
        if last is not None and (f, b) < last:
            errors.append(f"line {n}: rows are sorted by function, then branch")
        last = (f, b)
    return errors


class Original:
    """The original's functions and jump tables (needs the dump: tools/setup.py)."""

    def __init__(self, version: str):
        import abi_facts
        import asmdiff
        self.orig = asmdiff.Original(version)
        self.af = abi_facts.AbiFacts(self.orig, rows={})

    def code(self, address: int) -> bytes:
        if address not in self.orig.sizes:
            raise SystemExit(f"{address:#x} is not a function of the original")
        return self.orig.function(address)

    def tables(self, ins, i):
        return self.af.table_targets(ins, i, strict=True)


def main(argv=None) -> int:
    p = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    p.add_argument("--version", help="the game version whose original is read (needs the dump)")
    p.add_argument("--table", type=Path, default=TABLE)
    p.add_argument("args", nargs="*", help="addresses; or `record FUNCTION BRANCH`; or `check`")
    p.add_argument("--write", action="store_true", help="with check: rewrite the proof text and prover of rows that hold")
    a = p.parse_args(argv)
    args = a.args
    if args[:1] == ["check"]:
        rows = read_table(a.table)
        errors = check_form(rows, a.table)
        if a.version and not errors:
            o = Original(a.version)
            by_f: dict[int, dict] = {}
            for r in rows:
                f = int(r["function"], 16)
                if f not in by_f:
                    by_f[f] = prove(o.code(f), f, o.tables)
                got = by_f[f].get(int(r["branch"], 16))
                if got is None or got[0] != r["impossible"]:
                    errors.append(f"{r['function']} {r['branch']}: the branch is no longer proved {r['impossible']} "
                                  "never")
                elif got[1] != r["proof"] or r["prover"] != str(PROVER):
                    if a.write:
                        r["proof"], r["prover"] = got[1], str(PROVER)
                    else:
                        errors.append(f"{r['function']} {r['branch']}: the proof now reads otherwise (check --write)")
            if a.write and not errors:
                write_table(rows, a.table)
        for e in errors:
            print(e)
        print(f"{len(rows)} recorded branch proofs: {'fail' if errors else 'ok'}"
              + ("" if a.version else " (the form only; --version proves each again)"))
        return 1 if errors else 0
    if not a.version:
        p.error("--version is needed (the original's code)")
    o = Original(a.version)
    if args[:1] == ["record"]:
        if len(args) != 3:
            p.error("record FUNCTION BRANCH")
        f, b = int(args[1], 16), int(args[2], 16)
        got = prove(o.code(f), f, o.tables).get(b)
        if got is None:
            print(f"{b:#x}: not proved one way only; nothing recorded")
            return 1
        rows = [r for r in read_table(a.table) if int(r["branch"], 16) != b]
        rows.append({"function": _hex(f), "branch": _hex(b), "impossible": got[0], "prover": str(PROVER),
                     "proof": got[1]})
        write_table(rows, a.table)
        print(f"recorded {b:#x}: {got[1]}")
        return 0
    for s in args:
        f = int(s, 16)
        try:
            r = analyse(o.code(f), f, o.tables)
        except Refused as e:
            print(f"{f:#x}: refused ({e})")
            continue
        if not r.decided:
            print(f"{f:#x}: no branch is decided")
        for b, (way, text) in sorted(r.decided.items()):
            print(f"{f:#x} {b:#x}: {text}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
