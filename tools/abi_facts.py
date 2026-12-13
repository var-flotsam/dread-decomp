#!/usr/bin/env python3
"""Calling-convention facts of main's functions, read from their instructions.

The byte-identical lifter (tools/gen_lift.py) does not need to know how many arguments a callee
takes: a register the caller leaves set reaches the callee in the original and in the lift alike,
since both are AArch64. A semantic lift compiled for x86-64 (tools/port_lift.py) passes only what
its C call names, so it needs the callee's real argument registers; its oracle needs them too, to
know which registers of a call to compare. This module computes, per function:

  args      argument registers the function may read before writing them, on some path from its
            entry: x0-x7 (keys 0-7), x8 (8, the indirect result register) and v0-v7 (100-107).
            A direct call reads its callee's `args` (recursively, memoized); an indirect call
            (blr/br) reads its target register, x0, the argument registers written earlier in
            the same block (the lifter's own rule for indirect calls) and `fwd`; every call
            clobbers x0-x18 and v0-v7/v16-v31. An estimate: the lifter needs what the callee really takes.
  upper     an upper bound of `args`, for the proofs (tools/equiv_test.py) and the emulator test, which must
            not skip a register the function may read (review of 2026-12-09, R2-21; Facts.bound). The same
            liveness once more, with nothing guessed: an indirect call, a `br` whose jump table is not
            found and read, a callee without facts and a system call read every argument register; a direct
            call reads its callee's bound; a variadic import, and an import taking a class by value (other
            than the one-word classes of ONE_WORD), reads every argument register, and an import of a
            scoped name its possible `this` and x8 as well.
  reads, writes  each instruction's from capstone's access lists and tools/dread/renaming.py's roles by
            rule (review of 2026-12-08, R2-1): a register is read when either says so; it is surely
            written (Insn.defs: a write that hides an earlier value) only when both do, and possibly
            written (Insn.may_defs: a write that sets a register for a later call) when either does.
  fwd      argument registers the function's direct callers set for it (written in the block
            before the call and not read again before it; vector copies through q/v registers
            do not count): what an indirect call, whose callee nothing names, may be passed on.
            A wrapper `this->vf(0.0f)` reached as fn(this, 0.0f) reads s0 that way. x8 counts only
            when a `bl` caller points it at its own frame (`mov x8, sp`): a virtual call through a
            wrapper whose result is built in the caller's local. Only for functions with an
            indirect call (empty otherwise).
  open      a function with an indirect call and no direct caller (a virtual function, a
            function pointer): nothing tells what its callers set, so an indirect call reads every
            integer argument register x0-x7 still holding its incoming value. A forwarder
            `this->items->vf(this, a + 8, b, c & 1)` reached through a vtable with seven arguments
            passes x4-x6 on untouched (the allocator of a buffer three calls down).
  stack     whether it reads its caller's frame (a load from [sp, #k] at or above the entry sp):
            arguments beyond the eight registers; stack_slots counts the 8-byte slots up to the
            highest one read.
  ret_used  whether some caller reads x0 (or s0/d0) after calling it, before writing it; a tail
            call passes the question on to the caller's callers. None when no direct caller is
            known (a virtual function, a function pointer): the oracle then compares the result.
            Given the set of functions that may be called through a pointer (AbiFacts' `indirect`,
            tools/equiv_test.py's indirect_targets), each of them answers at least None too, and that
            floor flows to every function whose result it returns (a tail branch, or `bl` with x0 live
            only to its return). Without the set (the port's tools), only the call graph decides.

Facts are None for functions that cannot be decoded or are larger than MAX_SIZE, and for imports
(their thunks are a `br x17`); C library imports with a known signature have fixed facts (CLIB).
Standard library plus capstone; the Ghidra export (tools/callgraph.py) gives the callers.

Usage: python tools/abi_facts.py --version 2.1.0 ADDR [ADDR...]   (prints the facts of each)
       python tools/abi_facts.py --version 2.1.0 --export-json build/port/abi_args.json
           (every function's integer and float argument registers, stack slots and x8 result, from the complete
            table port_lift caches; tools/port_link.py reads it, in Docker, where capstone is missing)
       python tools/abi_facts.py --version 2.1.0 --check-result-used
           (ret_used with the indirect targets, asked one function at a time, against a fixed point over the whole
            call graph: exits 1 on any difference; about six minutes)
"""

from __future__ import annotations

import argparse
import json
import os
import pickle
import re
import subprocess
import sys
import time
from dataclasses import dataclass
from pathlib import Path

import capstone
from capstone import arm64

sys.path.insert(0, str(Path(__file__).resolve().parent))
import asmdiff  # noqa: E402
import callgraph  # noqa: E402
from dread import capstone_pin  # noqa: E402

capstone_pin.require()   # (the reads and writes below were checked against one capstone version only)

MAX_SIZE = 65536
# result_shape's and result_main's analysis (their cache is kept apart: a change does not cost the table)
SHAPE_VERSION = 5   # (5: a write hides a caller's register only where capstone and the rule agree, R2-1)
CACHE_VERSION = 20  # bump when the analysis changes (AbiFacts.load ignores other versions)
#                     (18, R2-1 and R2-21: reads by union, two sets of writes, the bound; 17 was a trial's;
#                     20, the bound's jump tables: value numbers carry their width, every table's targets kept out
#                     of every bounds check's stretch)
MAX_DEPTH = 48  # callee recursion; deeper chains count as unknown
INT_ARGS = frozenset(range(9))  # x0-x7 and x8
FLOAT_ARGS = frozenset(range(100, 108))
ARGS = INT_ARGS | FLOAT_ARGS
CLOBBER = frozenset(range(19)) | frozenset(range(100, 108)) | frozenset(range(116, 132)) | {"nzcv"}
RESULTS = frozenset({0, 1, 100, 101, 102, 103})  # what a call may return in: x0:x1, an HFA in s0-s3
# C library imports by name: (integer arguments, float arguments, returns a value).
CLIB = {"memcpy": (3, 0), "memmove": (3, 0), "memset": (3, 0), "memcmp": (3, 0), "strlen": (1, 0),
        "strcmp": (2, 0), "strncmp": (3, 0), "strcpy": (2, 0), "strncpy": (3, 0), "strchr": (2, 0),
        "strrchr": (2, 0), "strstr": (2, 0), "strcat": (2, 0), "free": (1, 0), "malloc": (1, 0),
        "calloc": (2, 0), "realloc": (2, 0), "abort": (0, 0), "sinf": (0, 1), "cosf": (0, 1),
        "tanf": (0, 1), "atan2f": (0, 2), "sqrtf": (0, 1), "powf": (0, 2), "expf": (0, 1),
        "logf": (0, 1), "fmodf": (0, 2), "floorf": (0, 1), "ceilf": (0, 1), "acosf": (0, 1),
        "asinf": (0, 1), "atanf": (0, 1), "vsnprintf": (4, 0), "snprintf": (3, 0), "sprintf": (2, 0),
        "__cxa_guard_acquire": (1, 0), "__cxa_guard_release": (1, 0), "__cxa_guard_abort": (1, 0),
        "__cxa_atexit": (3, 0), "__cxa_pure_virtual": (0, 0)}
VARIADIC = frozenset({"snprintf", "sprintf"})  # CLIB entries that take more after their named parameters

CS = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_ARM)
CS.detail = True
BRANCHES = ("b", "cbz", "cbnz", "tbz", "tbnz")
# operations of one register and immediates whose result is a function of that register's value alone (the switch
# index's value numbering, AbiFacts.checked)
PURE_IMM = ("and", "ubfx", "sbfx", "lsr", "lsl", "asr", "add", "sub", "eor", "orr")
# Corrections to capstone's register access (Insn.of).
FLAGS_ONLY = frozenset({"cmp", "cmn", "tst"})
# Vector-register forms that move one float (Clang 9 copies an FPR as `mov v0.16b, v8.16b`): not
# a vector copy (Insn.vec), so they count as a caller setting a float argument.
SCALAR_COPIES = frozenset({"mov", "fmov", "dup", "umov", "ins"})
NO_DEST_READ = frozenset({"lsl", "lsr", "asr", "ror", "ubfx", "sbfx", "ubfiz", "sbfiz", "sxtb", "sxth", "sxtw",
                          "uxtb", "uxth", "fmov", "tbl"})


@dataclass(frozen=True)
class Facts:
    args: frozenset   # register keys (see the module docstring)
    stack: bool
    wide: frozenset = frozenset()  # argument registers read as x<n> (else only as w<n>), d<n> or wider (else s<n>)
    fwd: frozenset = frozenset()   # argument registers the callers set, for an indirect call
    stack_slots: int = 0           # 8-byte slots of the caller's frame read (stack arguments)
    open: bool = False             # an indirect call and no direct caller (module docstring)
    # An upper bound of `args`, for a proof: what the function may read when every call nothing names (an
    # indirect call, a callee without facts, a variadic import) is passed every argument register. None: `args`
    # itself (an import with a fixed signature).
    upper: frozenset | None = None

    @property
    def bound(self) -> frozenset:
        return self.args if self.upper is None else self.upper

    @property
    def ints(self) -> int:
        """Integer argument registers x0..x(n-1) a caller must set: up to the highest one read."""
        return max([k + 1 for k in self.args if k < 8], default=0)

    @property
    def floats(self) -> int:
        return max([k - 99 for k in self.args if 100 <= k < 108], default=0)

    @property
    def fwd_counts(self) -> tuple[int, int]:
        """(integer, float) argument registers an indirect call of this function is passed, by
        the rule above: x0 always, then up to the highest of `fwd`."""
        return (max([k + 1 for k in self.fwd if k < 8], default=1),
                max([k - 99 for k in self.fwd if 100 <= k < 108], default=0))

    @property
    def sret(self) -> bool:
        return 8 in self.args


def replace(tmp: Path, path: Path) -> bool:
    """os.replace for a cache file other processes may be reading: on Windows a reader holding it
    open makes the replace fail for a moment, so retry, and give up on the save (never the run)."""
    for _ in range(10):
        try:
            os.replace(tmp, path)
            return True
        except PermissionError:
            time.sleep(0.5)
    tmp.unlink(missing_ok=True)
    print(f"{path} is in use; not saved", file=sys.stderr)
    return False


FLOAT_PARAMS = frozenset({"float", "double"})
# Integer parameters of 32 bits or fewer: read as w<n> (not Facts.wide). Anything else that is not
# a float is a pointer, a reference, a 64-bit integer or a class by value: read as x<n>.
NARROW_PARAMS = frozenset({"bool", "char", "signed char", "unsigned char", "short", "unsigned short", "int",
                           "unsigned int", "wchar_t", "char16_t", "char32_t"})


# What may follow a demangled function's parameter list: its cv- and ref-qualifiers, and a clone's suffix.
_QUALIFIERS = re.compile(r"(?:\s*(?:const|volatile|&&|&|noexcept))*\s*$")
_CLONE = re.compile(r"(?:\s+\(\.[\w.]+\)|\s*\[clone [^\]]*\])+$")


def param_list(demangled: str) -> tuple[str, str] | None:
    """(the function's name, the text of its parameter list) of a demangled function name; None for a name without
    a parameter list (an unmangled one) or with unbalanced parentheses. The parameter list is the last balanced
    `(...)` group, after which only qualifiers (` const`, ` &&`) and a clone's suffix may follow: a `(` before it
    belongs to the name (`(anonymous namespace)::f(int)`, `Foo<void (int)>::f(int)`, `A::operator()(int)`) or to a
    parameter (`f(void (*)(int), int)`), so the first `(` is not where the parameters start (#1170). A function
    that returns a function pointer (`void (*f<int>(int))(char)`, a template's name shows its return type) has its
    name and parameters inside the group before the returned function's parameters."""
    s = _CLONE.sub("", demangled.strip())
    end = len(s) - len(_QUALIFIERS.search(s).group(0))
    if end <= 0 or s[end - 1] != ")":
        return None
    depth = 0
    for i in range(end - 1, -1, -1):
        if s[i] == ")":
            depth += 1
        elif s[i] == "(":
            depth -= 1
            if depth == 0:
                break
    else:
        return None
    name = s[:i].rstrip()
    if name.endswith(")") and not name.endswith("operator()"):
        # (the returned function's parameters: the function's own declarator is the group before them)
        inner = param_list(name)
        if inner is None:
            return None
        return param_list(inner[1].lstrip("*& "))
    return name, s[i + 1:end - 1]


def split_params(demangled: str) -> list[str] | None:
    """The parameter types of a demangled function name (`nn::os::ConvertToTimeSpan(nn::os::Tick)`),
    split at top-level commas (param_list); None for a name without a parameter list (an unmangled one)."""
    found = param_list(demangled)
    if found is None:
        return None
    text = found[1]
    depth, start, out = 0, 0, []
    for i, c in enumerate(text):
        if c in "(<[":
            depth += 1
        elif c in ")>]":
            depth -= 1
        elif c == "," and depth == 0:
            out.append(text[start:i].strip())
            start = i + 1
    last = text[start:].strip()
    if last or out:
        out.append(last)
    return [p for p in out if p != "void"]


def signature_facts(demangled: str) -> Facts | None:
    """Facts of an import from its demangled name (the dump's dynamic symbol: its PLT stub reads
    no register itself). `float` and `double` take v0-v7 in order (a double read wide), anything
    else one of x0-x7 (pointers, references, integers, enumerations and the SDK's one-word
    classes: nn::os::Tick, nn::TimeSpan, nn::fs::FileHandle); `...` adds nothing; more than eight
    of either kind count as stack arguments. A member function's `this` is not among the
    parameters: a name in a class scope (CamelCase, as the SDK's and the game's classes are,
    while namespaces are lowercase: movie::Buffer::SetRange, not nn::os::GetSystemTick) counts
    it as x0."""
    found = param_list(demangled)
    if found is None:
        return None
    params = split_params(demangled)
    ints = floats = 0
    wide: set[int] = set()
    name = found[0]
    scope = name.rsplit("::", 1)[0].rsplit("::", 1)[-1] if "::" in name else ""
    if scope[:1].isupper():
        ints, wide = 1, {0}  # (this: a member of a class, CamelCase in the SDK as in the game)
    unknown = False   # (a parameter whose registers the name does not tell: Facts.upper is every one)
    for p in params:
        if p == "...":
            unknown = True
            continue
        if p in FLOAT_PARAMS:
            if p == "double":
                wide.add(100 + floats)
            floats += 1
        else:
            if p not in NARROW_PARAMS:
                wide.add(ints)
                unknown = unknown or by_value(p)
            ints += 1
    stack = ints > 8 or floats > 8
    ints, floats = min(ints, 8), min(floats, 8)
    args = frozenset(range(ints)) | frozenset(range(100, 100 + floats))
    # The bound (Facts.upper): every argument register for a variadic import or a class by value (two registers,
    # or an aggregate of floats); else the registers above, a `this` a lowercase class scope hides
    # (std::__1::basic_string<...>::append) and x8, where a result the name does not show is built.
    upper = ARGS if unknown else args | ({min(ints, 7)} if scope and not scope[:1].isupper() else set()) | {8}
    return Facts(args, stack, frozenset(k for k in wide if k < 8 or 100 <= k < 108), upper=upper)


# Integer types by value that take one x register (beside NARROW_PARAMS), and the SDK's one-word classes
# (signature_facts' docstring): a parameter of another named type by value is a class or an enumeration,
# which the name does not tell apart, and a class may take two registers or float registers (by_value).
WORD_PARAMS = frozenset({"long", "unsigned long", "long long", "unsigned long long", "char8_t", "decltype(nullptr)",
                         "std::nullptr_t"})
ONE_WORD = frozenset({"nn::os::Tick", "nn::TimeSpan", "nn::fs::FileHandle"})


def by_value(param: str) -> bool:
    """Whether a demangled parameter type that is not a float or NARROW_PARAMS may be a class by value: not a
    pointer, reference or function pointer (at the top level, outside template arguments), not a WORD_PARAMS
    integer, not ONE_WORD."""
    top, depth = [], 0
    for c in param:
        if c == "<":
            depth += 1
        elif c == ">":
            depth -= 1
        elif depth == 0:
            top.append(c)
    t = "".join(top).strip()
    if "*" in t or "&" in t:
        return False
    return param not in WORD_PARAMS and param not in ONE_WORD


_KEYS: dict[int, object] = {}


def reg_key(cs_reg: int):
    """Register key: n for x<n>/w<n>, 100+n for v/q/d/s/h/b<n>, 'sp', 'nzcv', else None."""
    if cs_reg not in _KEYS:
        _KEYS[cs_reg] = _reg_key(cs_reg)
    return _KEYS[cs_reg]


def _reg_key(cs_reg: int):
    name = CS.reg_name(cs_reg)
    name = {"fp": "x29", "lr": "x30"}.get(name, name)
    if name in ("sp", "wsp"):
        return "sp"
    if name == "nzcv":
        return "nzcv"
    if name in ("xzr", "wzr"):
        return None
    if name[0] in "xw" and name[1:].isdigit():
        return int(name[1:])
    if name[0] in "vqdshb" and name[1:].isdigit():
        return 100 + int(name[1:])
    return None


# Reads capstone's access lists miss (review of 2026-12-08, R2-1 (c)): a register a callee reads only through one
# of these would be left out of its arguments. For an instruction the proofs' tables know, the reads follow from
# its kind and each operand's position (tools/dread/renaming.py, rule_roles); for these families outside the
# tables, every register named after the first is read, and the first too where the instruction keeps part of it.
NARROW_HIGH = frozenset("xtn2 sqxtn2 uqxtn2 sqxtun2 fcvtn2 fcvtxn2 shrn2 rshrn2 sqshrn2 uqshrn2 sqrshrn2 uqrshrn2 "
                        "sqshrun2 sqrshrun2 addhn2 raddhn2 subhn2 rsubhn2".split())


def rule_reads(x) -> list:
    """The capstone registers `x` reads by rule (beside what capstone reports); empty when no rule covers it."""
    from dread import renaming
    roles = renaming.rule_roles(CS, x)
    if roles is not None:
        return [x.operands[k].reg for k, role in roles.items() if role != "def"]
    ops = [op for op in x.operands if op.type == arm64.ARM64_OP_REG]
    if x.mnemonic in NARROW_HIGH or x.mnemonic in renaming.READS_DEST:
        return [op.reg for op in ops]
    if x.mnemonic == "tbl":
        return [op.reg for op in ops[1:]]
    return [op.reg for op in ops if op.access == 0]   # capstone says nothing about the operand: count it as read


def rule_writes(x) -> list | None:
    """The register operands `x` writes by rule; None when no rule covers the instruction."""
    from dread import renaming
    roles = renaming.rule_roles(CS, x)
    if roles is None:
        return None
    return [x.operands[k].reg for k, role in roles.items() if role != "use"]


@dataclass(frozen=True)
class Insn:
    """What liveness needs of one instruction."""
    address: int
    mnemonic: str
    imms: tuple
    uses: frozenset
    defs: frozenset
    reg0: object         # key of the first register operand (the br/blr target)
    mem: tuple | None    # (base key, displacement, writeback) of the memory operand
    reg_ops: tuple       # keys of the register operands, in order
    xreads: frozenset    # registers read in their 64-bit form or wider: x<n>, and d/q/v<n> (Facts.wide)
    vec: bool            # a q register, or a v register outside SCALAR_COPIES: a vector copy, not a float argument
    vcopy: bool = False  # a whole-register copy `mov v<d>.16b, v<s>.16b` or `fmov d<d>, d<s>` (Facts.wide)
    # `uses` are the registers either source reports read. `defs` are those surely written (capstone and the rule
    # agree): a write that hides an earlier value (liveness, result_shape's and result_main's scans). `may_defs`
    # are those either source reports: a write that sets a register for a later call (evidence, call_uses, held)
    # or may change one (untouched). One set cannot be careful for both uses (review of 2026-12-08, R2-1).
    may_defs: frozenset = frozenset()
    # The width of each register operand, in the order of reg_ops: 32 for w<n> and wsp, 64 for x<n> and sp, 0 for
    # any other register (AbiFacts.checked: a 32-bit and a 64-bit operation never share a value number).
    widths: tuple = ()
    # The memory operand's index register: (key, width, extend), the extend as capstone's ARM64_EXT_* (0 for none);
    # None without one (AbiFacts.checked: which value the table load reads)
    index: tuple | None = None

    @staticmethod
    def of(x) -> "Insn":
        r, w = x.regs_access()
        ops = [op for op in x.operands if op.type == arm64.ARM64_OP_REG]
        # capstone 5.0.7's access lists are wrong for some aliases (a census over main): a compare
        # reads its first register and writes only NZCV, where capstone writes the register and
        # does not read it; a shift, extend or bitfield move by immediate, and fmov of an
        # immediate, do not read their destination. (movk, bfi/bfxil and lane inserts do.)
        if x.mnemonic in FLAGS_ONLY:
            r = list(r) + [op.reg for op in ops]
            w = [q for q in w if CS.reg_name(q) == "nzcv"]
        elif x.mnemonic in NO_DEST_READ and ops and "[" not in x.op_str.split(",", 1)[0]:  # (not a lane write)
            sources = {op.reg for op in ops[1:]}
            r = [q for q in r if q != ops[0].reg or q in sources]
        r = list(r) + rule_reads(x)     # (a read either source reports is a read: an argument too many only costs proofs)
        named, by_rule = {op.reg for op in ops}, rule_writes(x)
        if by_rule is None:   # (no rule: capstone alone says what is surely written; the first register named, the
            #                    destination's place, and any it reports no access for may be)
            may = list(w) + [op.reg for k, op in enumerate(ops) if k == 0 or op.access == 0]
        else:
            may = list(w) + by_rule
            w = [q for q in w if q not in named or q in by_rule]
        regs = tuple(reg_key(op.reg) for op in ops)
        mem = [op for op in x.operands if op.type == arm64.ARM64_OP_MEM]
        # (immediates with their lsl shift: `sub sp, sp, #1, lsl #12` moves sp by 4 KiB)
        return Insn(x.address, x.mnemonic, tuple(op.imm << (op.shift.value if op.shift.type == arm64.ARM64_SFT_LSL else 0)
                                                 for op in x.operands if op.type == arm64.ARM64_OP_IMM),
                    frozenset(k for k in map(reg_key, r) if k is not None),
                    frozenset(k for k in map(reg_key, w) if k is not None),
                    regs[0] if regs else None,
                    (reg_key(mem[0].mem.base), mem[0].mem.disp, bool(x.writeback)) if mem else None, regs,
                    frozenset(reg_key(q) for q in r if CS.reg_name(q)[0] in "xdqv" and isinstance(reg_key(q), int)),
                    any(CS.reg_name(op.reg)[0] == "q" for op in ops) or (
                        x.mnemonic not in SCALAR_COPIES and any(CS.reg_name(op.reg)[0] == "v" for op in ops)),
                    x.mnemonic in ("mov", "fmov") and len(ops) == 2 and "[" not in x.op_str
                    and all(isinstance(k, int) and k >= 100 for k in regs)
                    and len({CS.reg_name(op.reg)[0] for op in ops}) == 1 and CS.reg_name(ops[0].reg)[0] in "vd",
                    frozenset(k for k in map(reg_key, may) if k is not None),
                    tuple(_width(op.reg) for op in ops),
                    (reg_key(mem[0].mem.index), _width(mem[0].mem.index), mem[0].ext)
                    if mem and mem[0].mem.index else None)


def _width(cs_reg: int) -> int:
    """Insn.widths: 32 for w<n>/wsp, 64 for x<n>/sp/fp/lr, 0 for any other register."""
    name = CS.reg_name(cs_reg)
    if name in ("sp", "fp", "lr") or (name[0] == "x" and name[1:].isdigit()):
        return 64
    return 32 if name == "wsp" or (name[0] == "w" and name[1:].isdigit()) else 0


def _most(a: bool | None, b: bool | None) -> bool | None:
    """The greater of two answers to ret_used, in the order False, None (not known), True."""
    rank = {False: 0, None: 1, True: 2}
    return a if rank[a] >= rank[b] else b


class AbiFacts:
    def __init__(self, orig: asmdiff.Original, rows: dict[int, dict] | None = None, graph=None,
                 indirect: frozenset | None = None):
        self.orig = orig
        self.rows = rows if rows is not None else callgraph.load_rows()
        self.graph = graph  # a callgraph.CallGraph, for ret_used (loaded on first use)
        # The functions that may be called through a pointer, for ret_used's floor (module docstring); None
        # leaves it out. The cached answers (load, save) are computed without it, so with it they are not used.
        self.indirect = indirect
        self._saved_ret: dict[int, bool | None] = {}
        self.version = None
        self._facts: dict[int, Facts | None] = {}
        self._busy: set[int] = set()
        self._decoded: dict[int, list | None] = {}
        self._ret: dict[int, bool | None] = {}
        self._shape: dict[int, tuple | None] = {}  # result_shape
        self._main: dict[int, frozenset] = {}  # result_main
        self._evidence: dict[int, frozenset] = {}  # evidence, for result_main's next calls
        self._fwd: dict[int, frozenset] = {}
        self._wide = False  # liveness over 64-bit reads only (Facts.wide)
        self._upper = False  # liveness with every unnamed call passed every argument register (Facts.upper)

    def load(self, path: Path) -> None:
        """The complete table an earlier run computed (complete()); a partial one is ignored."""
        if path.is_file():
            with path.open("rb") as fh:
                saved = pickle.load(fh)
            if saved.get("version") == CACHE_VERSION and saved.get("complete"):
                self._facts.update(saved["facts"])
                if self.indirect is None:
                    self._ret.update(saved["ret"])
                else:  # (answered without the indirect floor: kept only to be written back as they were)
                    self._saved_ret = saved["ret"]
                if saved.get("shape_version") == SHAPE_VERSION:
                    self._shape.update(saved.get("shape", {}))
                    self._main.update(saved.get("main", {}))
                self.is_complete = True

    def complete(self, path: Path) -> None:
        """Facts of every function, computed in address order from nothing, unless `path` holds
        that table already. A call cycle or a chain deeper than MAX_DEPTH leaves the function
        that closes it without facts at that point (facts()), so lazily computed facts would
        depend on the order they are asked for; this one order makes them a function of the
        binary, and tools/gen_lift.py's output with them (about two minutes, then cached)."""
        self.load(path)
        if getattr(self, "is_complete", False):
            return
        self._facts.clear()
        self._fwd.clear()
        for a in sorted(self.orig.sizes):
            self.facts(a)
        self._decoded.clear()  # (every function's instructions: gigabytes, decoded again on demand)
        self.is_complete = True
        self.save(path)

    def save(self, path: Path) -> None:
        """Write the table (only a complete one is ever loaded again). Several tools share the
        file: it is replaced in one step, and a reader that holds it open on Windows only costs
        the save, never the run."""
        path.parent.mkdir(parents=True, exist_ok=True)
        tmp = path.with_name(f"{path.name}.{os.getpid()}.tmp")
        with tmp.open("wb") as fh:
            pickle.dump({"version": CACHE_VERSION, "complete": getattr(self, "is_complete", False),
                         "facts": self._facts, "ret": self._ret if self.indirect is None else self._saved_ret,
                         "shape": self._shape, "main": self._main,
                         "shape_version": SHAPE_VERSION}, fh)
        replace(tmp, path)

    # -- decoding -------------------------------------------------------------------------------

    def decode(self, addr: int) -> list | None:
        if addr in self._decoded:
            return self._decoded[addr]
        size = self.orig.sizes.get(addr)
        out = None
        if size is not None and size <= MAX_SIZE:
            code = self.orig.function(addr)
            ins = list(CS.disasm(code, addr))
            if len(ins) * 4 == len(code):
                out = [Insn.of(x) for x in ins]  # capstone's details are slow to query: once
        self._decoded[addr] = out
        return out

    def import_name(self, addr: int) -> str | None:
        row = self.rows.get(addr)
        if row and row["name"].startswith(callgraph.IMPORT_PREFIX):
            return row["name"][len(callgraph.IMPORT_PREFIX):]
        return self.orig.plt_import(addr)

    def import_facts(self, addr: int) -> Facts | None:
        """An import's facts from the dump's mangled name for it (signature_facts); None for an
        unmangled name outside CLIB (a C function: its parameters are not in its name). Every
        import's name is demangled in one batch, on the first call."""
        if not hasattr(self, "_import_sigs"):
            stubs = {a: self.orig.plt_import(a) for a, r in self.rows.items()
                     if r["name"].startswith(callgraph.IMPORT_PREFIX)}
            mangled = sorted({m for m in stubs.values() if m and m.startswith("_Z")})
            try:
                dem = asmdiff.demangle(mangled, strip=False)
            except (OSError, subprocess.CalledProcessError):
                dem = {}
            self._import_sigs = {a: dem[m] for a, m in stubs.items() if m in dem}
        sig = self._import_sigs.get(addr)
        return signature_facts(sig) if sig else None

    # -- facts ----------------------------------------------------------------------------------

    def facts(self, addr: int, depth: int = 0) -> Facts | None:
        if addr in self._facts:
            return self._facts[addr]
        name = self.import_name(addr)
        if name is not None:
            c = CLIB.get(name)
            f = Facts(frozenset(range(c[0])) | frozenset(range(100, 100 + c[1])), False,
                      frozenset(range(c[0])), upper=ARGS if name in VARIADIC else None) if c else self.import_facts(addr)
            self._facts[addr] = f
            return f
        if addr in self._busy or depth > MAX_DEPTH:
            return None  # a cycle or a deep chain: unknown here, not memoized
        ins = self.decode(addr)
        if ins is None:
            self._facts[addr] = None
            return None
        self._busy.add(addr)
        outer, outer_upper = self._wide, self._upper
        try:
            self._wide = self._upper = False
            live_in, _ = self.liveness(addr, ins, depth)
            args = frozenset(k for k in live_in[0] if k in ARGS)
            # The same backward pass over 64-bit reads only (x<n>, a callee's wide arguments):
            # an argument the function reads whole somewhere before redefining it.
            self._wide = True
            live_wide, _ = self.liveness(addr, ins, depth)
            slots = self.stack_slots(ins)
            # Once more for the upper bound: an indirect call, and a call whose callee has no facts, read every
            # argument register; a direct call reads its callee's bound.
            self._wide, self._upper = False, True
            live_most, _ = self.liveness(addr, ins, depth)
            f = Facts(args, slots > 0, frozenset(k for k in args if (k < 9 or 100 <= k < 108) and k in live_wide[0]),
                      self.fwd_of(addr, ins), slots, self.is_open(addr, ins),
                      args | frozenset(k for k in live_most[0] if k in ARGS))
        finally:
            self._wide, self._upper = outer, outer_upper
            self._busy.discard(addr)
        self._facts[addr] = f
        return f

    @staticmethod
    def block_starts(addr: int, ins: list) -> set[int]:
        """Block starts: the entry, branch targets, and the instruction after a branch or call."""
        end = addr + 4 * len(ins)
        starts = {addr}
        for x in ins:
            if x.mnemonic in BRANCHES or x.mnemonic.startswith("b."):
                starts |= {t for t in x.imms if addr <= t < end}
            if x.mnemonic in BRANCHES or x.mnemonic.startswith("b.") or x.mnemonic in ("bl", "blr", "br", "ret"):
                starts.add(x.address + 4)
        return starts

    @staticmethod
    def jump_table(ins: list, i: int) -> bool:
        """Whether the br at ins[i] dispatches a switch (Clang's `adr` shortly before), not a call."""
        return any(y.mnemonic == "adr" for y in ins[max(i - 10, 0):i])

    def switch(self, ins: list, i: int, at: dict[int, int]) -> bool:
        """Whether liveness takes the br at ins[i] for a switch: by jump_table's guess for the estimate; for the
        bound (Facts.upper) only when its table is found and read and every target is in the function, else it is
        an indirect call (review of 2026-12-09, R2-21, step 5)."""
        if not self._upper:
            return self.jump_table(ins, i)
        targets = self.table_targets(ins, i)
        return targets is not None and all(t in at for t in targets)

    def cases(self, ins: list, i: int, starts: set[int], at: dict[int, int]) -> list[int]:
        """The successors of the switch br at ins[i]: the targets its jump table holds, or, when the
        table is not found, every block after it (its cases and what follows them; more than the
        table holds: a block the cases join again may read what every case writes first)."""
        targets = self.table_targets(ins, i)
        if targets is not None and all(t in at for t in targets):
            return sorted({at[t] for t in targets})
        return [at[t] for t in sorted(starts) if t > ins[i].address and t in at]

    @staticmethod
    def read_value(content: tuple, width: int) -> tuple:
        """The value number of a register read at `width` bits whose whole content has the value number `content`
        (AbiFacts.checked). A content whose upper half is known to be zero (a 32-bit write: its number starts with
        "z") reads the same at either width; any other content read as w<n> is its low half, a value of its own."""
        if width == 64 or content[0] == "z":
            return content
        if width == 32:
            return ("z", "lo32", content)
        return ("other", content)

    @staticmethod
    def copied(y, val) -> tuple | None:
        """The value number y writes into its first register when it copies a value unchanged or zero-extends the
        low half of one, given `val(key, width)`; None for any other instruction. A 64-bit copy keeps the whole
        register (`mov x, x`); a 32-bit copy (`mov w, w`) and a zero extension (`uxtw x, w`, `and x, x, #0xffffffff`,
        `ubfx x, x, #0, #32`) keep the low half, which is then known to be the whole value."""
        if len(y.reg_ops) != 2 or len(y.widths) != 2:
            return None
        wd, ws = y.widths
        src = y.reg_ops[1]
        if y.mnemonic == "mov" and not y.imms and wd == ws and wd in (32, 64):
            return val(src, wd)
        if wd == 64 and ((y.mnemonic == "uxtw" and ws == 32) or (y.mnemonic == "and" and y.imms == (0xFFFFFFFF,))
                         or (y.mnemonic == "ubfx" and y.imms == (0, 32))):
            return val(src, 32)
        return None

    @staticmethod
    def bounds_branch(ins: list, k: int, i: int) -> str | None:
        """The bounds branch of the check at ins[k]: the first branch after it, `b.hi` or `b.hs`, with nothing
        between that sets the flags or branches (a store may come between). None otherwise."""
        for y in ins[k + 1:i]:
            if y.mnemonic in ("b.hi", "b.hs"):
                return y.mnemonic
            if "nzcv" in y.may_defs or AbiFacts.ends_block(y):
                return None
        return None

    def checked(self, ins: list, i: int, k: int, k_load: int, cross: bool = True) -> int | None:
        """The entry count of the switch br at ins[i] from its bounds check `cmp <r>, #<n>` at ins[k], or None
        when the check does not bound the index the table load at ins[k_load] reads: the first branch after the
        check must be `b.hi` (n + 1 entries) or `b.hs` (n) with no flag write between (bounds_branch); from the
        start of the check's block to the br the code must be straight (no branch target but that start, no branch
        but the bounds branch: stretch()), and the load's index must hold the value the check compared, by value
        numbering over that stretch. A copy or zero extension keeps a value (copied); the same operation of the
        same width on the same value with an immediate gives the same value; anything else written is a new value.
        A number carries the width of the operation that made it: a 32-bit and a 64-bit operation share one only
        where a 32-bit write has made the upper half zero (read_value), so `cmp w<i>` bounds an index read as
        x<i> only after a 32-bit write or zero extension of it (review of #1158, 2026-12-10, (a)). The load's index
        is read as x<i>, or as w<i> with `uxtw`; another extend is refused.

        `cross` (default) also requires every jump table of the function to agree (tables_agree): no target of
        any of them, this one included, may land inside the stretch of any, since a jump there would pass the
        check by (review of #1158, (b)). A count from another compare reads part of the table and leaves cases
        out of the bound's liveness (two such tables in 2.1.0); a None makes the br an indirect call there."""
        after = self.bounds_branch(ins, k, i)
        if after is None:
            return None
        s = self.stretch(ins, k, i, after)
        if s is None:
            return None
        load = ins[k_load]
        if load.index is None or load.index[0] is None or not isinstance(load.index[0], int):
            return None
        key, width, ext = load.index
        if not ((width == 64 and ext in (0, arm64.ARM64_EXT_UXTX)) or (width == 32 and ext == arm64.ARM64_EXT_UXTW)):
            return None
        vals: dict = {}

        def val(r, w):
            return self.read_value(vals.get(r, ("entry", r)), w)
        compared = None
        for j in range(s, k_load):
            y = ins[j]
            if j == k:
                if len(y.widths) < 1 or y.widths[0] not in (32, 64):
                    return None
                compared = val(y.reg_ops[0], y.widths[0])
            dests = {r for r in y.may_defs if r != "nzcv"}
            if not dests or y.mnemonic in FLAGS_ONLY:    # (a compare writes the flags alone: Insn.of)
                continue
            first = y.reg_ops[0] if y.reg_ops else None
            wd = y.widths[0] if y.widths else 0
            copy = self.copied(y, val) if dests == {first} else None
            if copy is not None:
                vals[first] = copy
            elif (len(y.reg_ops) == 2 and dests == {first} and y.imms and y.mnemonic in PURE_IMM
                  and y.widths == (wd, wd) and wd in (32, 64)):
                vals[first] = ("z" if wd == 32 else "f", y.mnemonic, wd, val(y.reg_ops[1], wd), y.imms)
            else:
                for r in dests:
                    # (a write of w<n> as the destination zeroes the upper half: the new value reads alike at either
                    # width; any other write is a value of its own)
                    vals[r] = ("z", "def", y.address, r) if r == first and wd == 32 else ("def", y.address, r)
        if compared is None or val(key, width) != compared:
            return None
        if cross and not self.tables_agree(ins):
            return None
        return ins[k].imms[0] + (1 if after == "b.hi" else 0)

    def stretch(self, ins: list, k: int, i: int, after: str) -> int | None:
        """The index of the first instruction of the bounds check's block (the check at ins[k], the br at ins[i]):
        walking back from the check to a direct branch target or the instruction after one that ends a block. None
        when the code from the check to the br is not straight: a direct branch target inside it, or a branch other
        than the one bounds branch `after`."""
        lo = ins[0].address
        hi = lo + 4 * len(ins)
        targets = {t for x in ins if x.mnemonic in BRANCHES or x.mnemonic.startswith("b.") for t in x.imms
                   if lo <= t < hi}
        s = k
        while s > 0 and ins[s].address not in targets and not self.ends_block(ins[s - 1]):
            s -= 1
        branched = False
        for y in ins[k + 1:i]:
            if y.address in targets:
                return None
            if self.ends_block(y):
                if branched or y.mnemonic != after:
                    return None
                branched = True
        return s

    def tables_agree(self, ins: list) -> bool:
        """Whether the bounds of a function's jump tables can be trusted together (checked, `cross`): every br that
        jump_table takes for a switch has its table read with a count from its own bounds check (checked without
        this test), and no target of any of these tables lands inside the stretch of any of them (after the first
        instruction of the check's block, up to and including its br). Otherwise none is trusted: a table whose
        targets are not known may jump anywhere.

        Why together: take the first time a dispatch reads past its count. Every indirect jump before it went to a
        target of these tables, none inside a stretch, and no direct branch lands inside one (stretch), so control
        entered that stretch at its start and passed its check: a contradiction. So the counts hold all at once."""
        key = ins[0].address
        memo = self.__dict__.setdefault("_agree", {})
        if key in memo:
            return memo[key]
        memo[key] = False   # (a cycle through this test, which cannot happen, refuses)
        landing: set[int] = set()
        inside: set[int] = set()
        for j, y in enumerate(ins):
            if y.mnemonic != "br" or not self.jump_table(ins, j):
                continue
            parsed = self.dispatch(ins, j)
            if parsed is None:
                return False
            _base, _load, _table, _count, k_load, k_cmp = parsed
            after = self.bounds_branch(ins, k_cmp, j)
            s = None if after is None else self.stretch(ins, k_cmp, j, after)
            targets = self.table_targets(ins, j, strict=True, cross=False)
            if s is None or targets is None:
                return False
            landing.update(targets)
            inside.update(x.address for x in ins[s + 1:j + 1])
        memo[key] = not landing & inside
        return memo[key]

    @staticmethod
    def ends_block(y) -> bool:
        """Whether control may leave the straight line after y (a branch, a call or a return)."""
        return y.mnemonic in BRANCHES or y.mnemonic.startswith("b.") or y.mnemonic in ("bl", "blr", "br", "ret")

    def table_targets(self, ins: list, i: int, strict: bool | None = None, cross: bool = True) -> list[int] | None:
        """The targets of Clang's compressed jump table dispatched by the br at ins[i]:
        `cmp w<i>, #<n>; b.hi ...; adrp x<t>, ...; add x<t>, x<t>, #...; adr x<c>, <base>;
        ldrb/ldrh w<e>, [x<t>, x<i>...]; add x<c>, x<c>, x<e>, lsl #2; br x<c>` (n + 1 entries of 1
        or 2 bytes, each a word offset from <base>). None for another shape or without the image.

        `strict` (default: for the bound, Facts.upper) takes the entry count from the bounds check only (checked(),
        with `cross`). Otherwise the count is the first `cmp` with an immediate before the table's address, as the
        estimate has always taken it; tools/gen_lift.py's facts stay as they were."""
        data = getattr(getattr(self.orig, "img", None), "data", None)
        if data is None:
            return None
        parsed = self.dispatch(ins, i)
        if parsed is None:
            return None
        base, load, table, count, k_load, k_cmp = parsed
        if self._upper if strict is None else strict:
            count = self.checked(ins, i, k_cmp, k_load, cross)
            if count is None:
                return None
        if not 0 < count <= 4096:
            return None
        import asmdiff
        off = table - asmdiff.BASE
        size = load[1]
        if off < 0 or off + count * size > len(data):
            return None
        return [base + (int.from_bytes(data[off + n * size:off + (n + 1) * size], "little") << 2)
                for n in range(count)]

    @staticmethod
    def dispatch(ins: list, i: int) -> tuple | None:
        """(base, (table register, entry size), table address, estimated count, index of the load, index of the
        compare) of the dispatch table_targets reads before the br at ins[i]; None for another shape."""
        c = ins[i].reg0
        base = load = table = count = None
        k_load = k_cmp = None
        window = ins[max(i - 16, 0):i]
        first = max(i - 16, 0)
        for k in range(len(window) - 1, -1, -1):
            y = window[k]
            if base is None and y.mnemonic == "adr" and y.reg_ops[:1] == (c,) and y.imms:
                base = y.imms[0]
            elif load is None and y.mnemonic in ("ldrb", "ldrh") and y.mem:
                load, k_load = (y.mem[0], 1 if y.mnemonic == "ldrb" else 2), first + k
            elif load and table is None and y.mnemonic == "add" and y.reg_ops[:1] == (load[0],) and y.imms \
                    and k and window[k - 1].mnemonic == "adrp" and window[k - 1].reg_ops[:1] == (load[0],):
                table = window[k - 1].imms[0] + y.imms[0]
            elif table is not None and count is None and y.mnemonic == "cmp" and y.imms:
                count, k_cmp = y.imms[0] + 1, first + k
        if None in (base, load, table, count):
            return None
        return base, load, table, count, k_load, k_cmp

    def fwd_of(self, addr: int, ins: list) -> frozenset:
        """Facts.fwd: the callers' evidence, for a function with an indirect call."""
        if addr not in self._fwd:
            calls = any(x.mnemonic == "blr" or (x.mnemonic == "br" and not self.jump_table(ins, i))
                        for i, x in enumerate(ins))
            self._fwd[addr] = self.evidence(addr) if calls else frozenset()
        return self._fwd[addr]

    def is_open(self, addr: int, ins: list) -> bool:
        """Facts.open: an indirect call, and no direct caller in the call graph."""
        calls = any(x.mnemonic == "blr" or (x.mnemonic == "br" and not self.jump_table(ins, i))
                    for i, x in enumerate(ins))
        if not calls:
            return False
        if self.graph is None:
            self.graph = callgraph.CallGraph(self.version, self.rows)
        return not self.graph.callers.get(addr)

    def evidence(self, addr: int) -> frozenset:
        """Argument registers (x0-x7, v0-v7) that addr's direct callers write in the block before
        calling it and do not read again before the call; a q/v register written by a vector
        copy does not count. Computed from the callers' instructions alone (no facts), so it does
        not depend on the order facts are asked for."""
        if self.graph is None:
            self.graph = callgraph.CallGraph(self.version, self.rows)
        ev: set = set()
        for c in sorted(set(self.graph.callers.get(addr, []))):
            ins = self.decode(c)
            if ins is None:
                continue
            starts = self.block_starts(c, ins)
            for i, x in enumerate(ins):
                if not x.imms or x.imms[-1] != addr or not (
                        x.mnemonic in ("bl", "b") or x.mnemonic in BRANCHES or x.mnemonic.startswith("b.")):
                    continue
                if x.address in starts and i and ins[i - 1].mnemonic in ("b", "ret", "br"):
                    continue  # a block nothing falls into: no write before the call in it
                later: set = set()
                for y in reversed(ins[:i]):
                    if y.mnemonic in ("bl", "blr"):
                        break
                    if not y.vec:
                        ev |= (y.may_defs & ARGS) - later - {8}
                        if x.mnemonic == "bl" and 8 in y.may_defs and 8 not in later and self.frame_address(y):
                            ev.add(8)  # x8 at a slot of the caller's frame: the result built there
                    later |= y.uses

                    if y.address in starts:
                        break
        return frozenset(ev)

    @staticmethod
    def frame_address(y: "Insn") -> bool:
        """`mov x<d>, sp` or `add/sub x<d>, sp|x29, #k`: the address of a slot in the frame."""
        return y.mnemonic in ("mov", "add", "sub") and len(y.reg_ops) == 2 and y.reg_ops[1] in ("sp", 29) \
            and y.mem is None

    def call_uses(self, target: int | None, block: list, k: int, depth: int, reg=None) -> set:
        """Registers a call at block[k] reads: the callee's facts, or the indirect-call rule."""
        if target is not None:
            f = self.facts(target, depth + 1)
            if f is not None:
                return set(f.wide if self._wide else f.bound if self._upper else f.args)
        if self._upper:
            return set(ARGS) | ({reg} if reg is not None else set())
        uses = {0}
        if reg is not None:
            uses.add(reg)
        for x in reversed(block[:k]):
            if x.mnemonic in ("bl", "blr"):
                break
            uses |= x.may_defs & ARGS
        return uses

    def liveness(self, addr: int, ins: list, depth: int, ret_uses: frozenset = frozenset()):
        """Backward liveness over the function's instructions. Returns (live-in per instruction,
        index of each address). `ret_uses` are the registers a `ret` reads (its result, for
        ret_used's question; empty for argument facts)."""
        at = {x.address: i for i, x in enumerate(ins)}
        end = addr + 4 * len(ins)
        n = len(ins)
        uses: list[set] = [set() for _ in range(n)]
        defs: list[set] = [set() for _ in range(n)]
        succ: list[list[int]] = [[] for _ in range(n)]
        fwd = self.fwd_of(addr, ins)  # what an indirect call is passed on (Facts.fwd)
        if self.is_open(addr, ins):
            fwd = fwd | frozenset(range(8))  # (Facts.open: every integer argument register)
        if self._upper:
            fwd = ARGS
        # Blocks for the indirect-call rule: a block starts at a branch target or after a branch.
        starts = self.block_starts(addr, ins)
        block_of: list[tuple[int, int]] = []
        bstart = 0
        for i, x in enumerate(ins):
            if x.address in starts:
                bstart = i
            block_of.append((bstart, i))
        copies = {}  # (the wide pass: a whole-register copy reads its source as wide as its destination is read)
        for i, x in enumerate(ins):
            m = x.mnemonic
            u, d = set(x.xreads if self._wide else x.uses), set(x.defs)
            if self._wide and x.vcopy:
                copies[i] = (x.reg_ops[0], x.reg_ops[1])
                u = set()
            fall = [i + 1] if i + 1 < n else []
            imm = x.imms
            block = ins[block_of[i][0]:i + 1]
            if m == "ret":
                u, d, fall = set(ret_uses) | {30}, set(), []
            elif m == "bl":
                u = self.call_uses(imm[0], block, len(block) - 1, depth)
                d = set(CLOBBER) | {30}
                if i == n - 1:
                    fall = []  # code ending in a call: the callee does not return
            elif m == "blr":
                reg = x.reg0
                u = self.call_uses(None, block, len(block) - 1, depth, reg) | fwd
                d = set(CLOBBER) | {30}
            elif m == "br" and self.switch(ins, i, at):
                u, d, fall = {x.reg0}, set(), self.cases(ins, i, starts, at)
            elif m == "br":
                reg = x.reg0
                u, d, fall = self.call_uses(None, block, len(block) - 1, depth, reg) | set(ret_uses) | fwd, set(), []
            elif m == "b":
                t = imm[0]
                if addr <= t < end:
                    fall = [at[t]] if t in at else []
                    u, d = set(), set()
                else:  # tail call: the callee's arguments, and its result is ours
                    u, d, fall = self.call_uses(t, block, len(block) - 1, depth) | set(ret_uses), set(), []
            elif m.startswith("b.") or m in ("cbz", "cbnz", "tbz", "tbnz"):
                t = imm[-1]
                if addr <= t < end:
                    if t in at:
                        fall = fall + [at[t]]
                else:  # a conditional tail call
                    u |= self.call_uses(t, block, len(block) - 1, depth) | set(ret_uses)
            elif self._upper and m in ("svc", "hvc", "smc"):
                u |= ARGS  # (the bound: a system call's arguments are the argument registers)
            if m == "movk":
                u |= d  # keeps the other halves
            uses[i], defs[i], succ[i] = u, d, fall
        live_in: list[set] = [set() for _ in range(n)]
        changed = True
        while changed:
            changed = False
            for i in range(n - 1, -1, -1):
                out = set()
                for s in succ[i]:
                    out |= live_in[s]
                new = uses[i] | (out - defs[i])
                if i in copies and copies[i][0] in out:
                    new.add(copies[i][1])
                if new != live_in[i]:
                    live_in[i] = new
                    changed = True
        return live_in, at

    def call_flow(self, addr: int, ins: list) -> tuple[list[list[int]], dict[int, int | None]]:
        """Successors of each instruction within the function, and the calls leaving it: index ->
        direct target, or None for an indirect call. A switch's br leads to every case."""
        at = {x.address: i for i, x in enumerate(ins)}
        end = addr + 4 * len(ins)
        n = len(ins)
        starts = self.block_starts(addr, ins)
        succ: list[list[int]] = []
        calls: dict[int, int | None] = {}
        for i, x in enumerate(ins):
            m, t = x.mnemonic, x.imms[-1] if x.imms else None
            fall = [i + 1] if i + 1 < n else []
            if m == "br" and self.jump_table(ins, i):
                fall = self.cases(ins, i, starts, at)
            elif m == "ret" or m == "br":
                if m == "br":
                    calls[i] = None
                fall = []
            elif m in ("bl", "blr"):
                calls[i] = t if m == "bl" else None
                if m == "bl" and i == n - 1:
                    fall = []
            elif m == "b":
                if addr <= t < end:
                    fall = [at[t]] if t in at else []
                else:
                    calls[i], fall = t, []
            elif (m.startswith("b.") or m in BRANCHES) and t is not None:
                if addr <= t < end:
                    fall = fall + ([at[t]] if t in at else [])
                else:
                    calls[i] = t
            succ.append(fall)
        return succ, calls

    def held(self, addr: int) -> dict[int, tuple[int | None, frozenset]]:
        """At each call leaving the function: (its direct target or None, the argument registers
        that may hold something there), by a forward pass: on some path from the entry they still
        hold the entry's value or the function wrote them since its last call (a call leaves its
        possible results, RESULTS). A callee reads garbage in the others, in the original too.
        A switch's br leads to every block after it."""
        ins = self.decode(addr)
        if ins is None:
            return {}
        regs = frozenset(range(8)) | FLOAT_ARGS
        succ, calls = self.call_flow(addr, ins)
        live_in: list[frozenset | None] = [None] * len(ins)
        live_in[0] = regs
        work = [0]
        while work:
            i = work.pop()
            x, s = ins[i], live_in[i]
            if x.mnemonic in ("bl", "blr"):
                out = (s - CLOBBER) | RESULTS
            else:
                out = s | (x.may_defs & regs)
            for j in succ[i]:
                new = out if live_in[j] is None else live_in[j] | out
                if new != live_in[j]:
                    live_in[j] = new
                    work.append(j)
        return {ins[i].address: (t, live_in[i]) for i, t in calls.items() if live_in[i] is not None}

    def untouched(self, addr: int) -> dict[int, tuple[int | None, frozenset]]:
        """At each call leaving the function: (its direct target or None, the argument registers
        that still hold the entry's value on every path from the entry: never written, and no
        call in between). The callee receives exactly what the function was passed in them."""
        ins = self.decode(addr)
        if ins is None:
            return {}
        succ, calls = self.call_flow(addr, ins)
        live_in: list[frozenset | None] = [None] * len(ins)
        live_in[0] = frozenset(range(8)) | FLOAT_ARGS
        work = [0]
        while work:
            i = work.pop()
            x, s = ins[i], live_in[i]
            # (a register either source may write no longer surely holds the entry's value: may_defs, R2-1)
            out = s - CLOBBER if x.mnemonic in ("bl", "blr") else s - x.may_defs
            for j in succ[i]:
                new = out if live_in[j] is None else live_in[j] & out
                if new != live_in[j]:
                    live_in[j] = new
                    work.append(j)
        return {ins[i].address: (t, live_in[i]) for i, t in calls.items() if live_in[i] is not None}

    @staticmethod
    def stack_slots(ins: list) -> int:
        """Loads from the caller's frame: [sp, #k] (or [x29, #k]) at or above the entry sp, with sp
        and fp tracked through the prologue (gen_lift.is_frame's instructions). Returns the 8-byte
        slots up to the highest one read (a pair load reads two), 0 for none."""
        delta, fp, top = 0, None, -1
        for x in ins:
            m, r, mem = x.mnemonic, x.reg_ops, x.mem
            if m == "sub" and r == ("sp", "sp") and x.imms:
                delta -= x.imms[0]
                continue
            if m == "add" and r == (29, "sp") and x.imms:
                fp = delta + x.imms[0]
                continue
            if m == "mov" and r == (29, "sp"):
                fp = delta
                continue
            if mem and m.startswith("st") and mem[2] and mem[0] == "sp":
                delta += mem[1]
                continue
            if mem and m.startswith("ld"):
                at = delta if mem[0] == "sp" else fp if mem[0] == 29 else None
                if at is not None and not mem[2] and at + mem[1] >= 0:
                    top = max(top, at + mem[1] + (8 if m.startswith("ldp") else 0))
        return top // 8 + 1 if top >= 0 else 0

    # -- result use -----------------------------------------------------------------------------

    def ret_used(self, addr: int, depth: int = 0) -> bool | None:
        """Whether a caller reads the result (module docstring); None without known callers.

        A caller that returns the result (a tail branch to `addr`, or `bl addr` with x0/s0 live only
        to its own return) passes the question on to its own callers, so answers can depend on each
        other around a cycle (mutual tail recursion). Every function the question reaches is answered
        together, as the least fixed point (False below None below True: a result is read only if
        some caller reads it, or a function without known callers returns it), and cached only once
        final, so the answer does not depend on the order functions are asked in (review of #851,
        round 6: a cycle was broken by caching a provisional False, which could stay a wrong
        "unused"). With `indirect` given, each function in it starts at None, not False (module docstring).
        `depth` is no longer used."""
        if addr in self._ret:
            return self._ret[addr]
        if self.graph is None:
            self.graph = callgraph.CallGraph(self.version, self.rows)
        group: dict[int, tuple] = {}   # function: (what its callers give whatever their answers, [(caller, by bl, by b)])
        todo = [addr]
        while todo:
            f = todo.pop()
            if f in group or f in self._ret:
                continue
            callers = sorted(set(self.graph.callers.get(f, [])))
            fixed: bool | None = False if callers else None
            deps = []
            for c in callers:
                sites = self.result_sites(c, f)
                if sites is None or sites[0]:
                    fixed = _most(fixed, None if sites is None else True)
                elif sites[1] or sites[2]:
                    deps.append((c, sites[1], sites[2]))
                    todo.append(c)
            if self.indirect is not None and f in self.indirect:
                # A call through a pointer is no edge of the call graph, and its caller may read the result:
                # every member of the group, not only `addr`, so that a result passed on to one is not
                # answered "unused" (review of #852, round 7: the floor was applied to `addr` alone).
                fixed = _most(fixed, None)
            group[f] = (fixed, deps)
        value: dict[int, bool | None] = {f: False for f in group}
        changed = True
        while changed:
            changed = False
            for f, (v, deps) in group.items():
                for c, by_bl, by_b in deps:
                    r = value[c] if c in value else self._ret[c]
                    v = _most(v, (r is not False) if by_bl else False)
                    v = _most(v, r if by_b else False)
                if v != value[f]:
                    value[f], changed = v, True
        self._ret.update(value)
        return value[addr]

    def result_sites(self, caller: int, callee: int) -> tuple[bool, bool, bool] | None:
        """How `caller` treats `callee`'s result: (read whatever the caller's own result is used for,
        read only when the caller's result is (`bl` with x0/s0 live only to its return), passed on by a
        tail branch), or None when the caller cannot be decoded."""
        ins = self.decode(caller)
        if ins is None:
            return None
        lo = self.liveness(caller, ins, 0, frozenset())[0]
        hi = None
        read = by_bl = by_b = False
        n = len(ins)
        for i, x in enumerate(ins):
            imm = x.imms
            if not imm or imm[-1] != callee:
                continue
            if x.mnemonic == "bl":
                if i + 1 < n and lo[i + 1] & {0, 100}:
                    read = True
                    continue
                if hi is None:
                    hi = self.liveness(caller, ins, 0, frozenset({0, 100}))[0]
                by_bl |= i + 1 < n and bool(hi[i + 1] & {0, 100})
            elif x.mnemonic == "b" or x.mnemonic.startswith("b.") or x.mnemonic in ("cbz", "cbnz", "tbz", "tbnz"):
                by_b = True
        return read, by_bl, by_b

    def result_shape(self, addr: int, depth: int = 0) -> tuple | None:
        """A result in more than x0 or s0/d0, from what callers read right after calling: ("x", 2)
        for a 16-byte result in x0:x1, ("s" or "d", n) for a float aggregate in its first n float
        registers (a Vector3 in s0-s2); None for one register or none. A forward scan of each
        caller's straight-line code after `bl addr` for x1 or s1-s3 read before written (a
        caller-saved register read after a call is a result: compiled code never keeps a value
        there across one), and through a caller that returns it (`bl addr` then ret, or `b addr`),
        that caller's own shape."""
        if addr in self._shape:
            return self._shape[addr]
        if self.graph is None:
            self.graph = callgraph.CallGraph(self.version, self.rows)
        callers = self.graph.callers.get(addr, [])
        if not callers or depth > 8:
            return None
        self._shape[addr] = None  # breaks cycles
        regs: set[int] = set()
        letters: set[str] = set()
        targets: dict[int, set[int]] = {}
        for c in sorted(set(callers)):
            ins = self.decode(c)
            if ins is None:
                continue
            targets[c] = {x.imms[-1] for x in ins if x.imms and x.mnemonic not in ("bl", "blr")
                          and x.mnemonic.startswith(("b", "cb", "tb"))}
            for i, x in enumerate(ins):
                if not x.imms or x.imms[-1] != addr or x.mnemonic not in ("bl", "b"):
                    continue
                if x.mnemonic == "b":  # a tail call: the caller's result is this one's
                    own = self.result_shape(c, depth + 1)
                    regs |= set(shape_regs(own))
                    letters |= {own[0]} if own and own[0] != "x" else set()
                    continue
                written: set[int] = set()
                for y in ins[i + 1:]:
                    if y.address in targets[c]:
                        break  # (a join: another path may have written the register)
                    hit = (y.uses & RESULT_EXTRA) - written
                    if hit:
                        regs |= hit
                        if hit - {1}:
                            letters.add(float_letter(self.orig, y.address))
                    if y.mnemonic == "ret":
                        own = self.result_shape(c, depth + 1)
                        regs |= set(shape_regs(own)) - written
                        letters |= {own[0]} if own and own[0] != "x" else set()
                        break
                    if y.mnemonic in ("bl", "blr", "b", "br"):
                        break  # (another call or a jump: the straight line ends; it goes on past a test)
                    written |= y.defs
        if regs & {1} and regs - {1}:
            shape = None  # (an integer and a float register: not one AAPCS64 aggregate)
        elif regs & {1}:
            shape = ("x", 2)
        elif regs:
            shape = ("d" if "d" in letters else "s", max(regs) - 100 + 1)
        else:
            shape = None
        self._shape[addr] = shape
        return shape


    def result_main(self, addr: int, depth: int = 0) -> frozenset:
        """Which of x0 (0) and s0/d0 (100) callers read after calling: the same forward scan as
        result_shape, counting x0 passed on to the next call (a function returning `this`) and a
        caller that returns the result. Empty when no caller says (then the last written wins)."""
        if addr in self._main:
            return self._main[addr]
        if self.graph is None:
            self.graph = callgraph.CallGraph(self.version, self.rows)
        callers = self.graph.callers.get(addr, [])
        if not callers or depth > 8:
            return frozenset()
        self._main[addr] = frozenset()  # breaks cycles
        regs: set[int] = set()
        for c in sorted(set(callers)):
            ins = self.decode(c)
            if ins is None:
                continue
            targets = {x.imms[-1] for x in ins if x.imms and x.mnemonic not in ("bl", "blr")
                       and x.mnemonic.startswith(("b", "cb", "tb"))}
            for i, x in enumerate(ins):
                if not x.imms or x.imms[-1] != addr or x.mnemonic not in ("bl", "b"):
                    continue
                if x.mnemonic == "b":
                    regs |= self.result_main(c, depth + 1)
                    continue
                written: set[int] = set()
                for y in ins[i + 1:]:
                    if y.address in targets:
                        break
                    if y.mnemonic in ("bl", "b") and y.imms:
                        regs |= self.passed_on(y.imms[-1]) - written  # (the result as the next call's argument)
                        if y.mnemonic == "b":
                            regs |= self.result_main(c, depth + 1) - written
                        break
                    regs |= (y.uses & {0, 100}) - written
                    if y.mnemonic == "ret":
                        regs |= self.result_main(c, depth + 1) - written
                        break
                    if y.mnemonic in ("blr", "br"):
                        break
                    written |= y.defs
        self._main[addr] = frozenset(regs)
        return self._main[addr]

    def passed_on(self, callee: int) -> set:
        """Which of x0 and s0/d0 a call to `callee` reads as an argument, for result_main: its facts,
        less s0 when that is no evidence of a float result. A variadic callee's prologue saves
        every argument register (args holds all of v0-v7), and a callee none of whose direct
        callers sets s0 before calling it (Facts.evidence) does not take a float: a void call
        followed by either is not a caller reading a float result."""
        f = self.facts(callee)
        if f is None:
            return set()
        regs = set(f.args) & {0, 100}
        if 100 in regs:
            if callee not in self._evidence:
                self._evidence[callee] = self.evidence(callee)
            if FLOAT_ARGS <= f.args or 100 not in self._evidence[callee]:
                regs.discard(100)
        return regs


RESULT_EXTRA = frozenset({1, 101, 102, 103})  # result registers beyond x0 and s0/d0 (result_shape)


def shape_regs(shape: tuple | None) -> tuple:
    """The registers beyond x0 and s0/d0 a result_shape occupies."""
    if not shape:
        return ()
    return (1,) if shape[0] == "x" else tuple(100 + i for i in range(1, shape[1]))


def float_letter(orig: asmdiff.Original, address: int) -> str:
    """'d' when the instruction at `address` reads a double register, else 's'."""
    off = address - asmdiff.BASE
    x = next(CS.disasm(orig.img.data[off:off + 4], address), None)
    return "d" if x is not None and any(CS.reg_name(op.reg)[0] == "d" for op in x.operands
                                        if op.type == arm64.ARM64_OP_REG) else "s"


def check_result_used(af: AbiFacts) -> dict:
    """ret_used, asked one function at a time (each question answers its own group), against one least fixed point
    over the whole call graph computed here, with the same floors: a function without known callers, and one in
    `af.indirect`, starts at None. The two should agree everywhere; `unsound` counts the functions answered False
    where the whole-graph answer is not (review of #852, round 7, found 35 on 2.1.0 before the floor reached
    every member of a group). Every function of the binary: about six minutes."""
    if af.graph is None:
        af.graph = callgraph.CallGraph(af.version, af.rows)
    memo: dict[tuple, tuple | None] = {}
    plain = af.result_sites

    def sites(caller: int, callee: int):
        if (caller, callee) not in memo:
            memo[caller, callee] = plain(caller, callee)
        return memo[caller, callee]

    af.result_sites = sites
    indirect = af.indirect or frozenset()
    fs = sorted(af.orig.sizes)
    start, deps = {}, {}
    for f in fs:
        callers = sorted(set(af.graph.callers.get(f, [])))
        v = False if callers else None
        if f in indirect:
            v = _most(v, None)
        d = []
        for c in callers:
            s = sites(c, f)
            if s is None or s[0]:
                v = _most(v, None if s is None else True)
            elif s[1] or s[2]:
                d.append((c, s[1], s[2]))
        start[f], deps[f] = v, d
    whole = {f: False for f in fs}
    changed = True
    while changed:
        changed = False
        for f in fs:
            v = start[f]
            for c, by_bl, by_b in deps[f]:
                r = whole.get(c)  # (a caller with no size of its own: not known)
                v = _most(v, (r is not False) if by_bl else False)
                v = _most(v, r if by_b else False)
            if v != whole[f]:
                whole[f], changed = v, True
    asked = {f: af.ret_used(f) for f in fs}
    differ = [f for f in fs if asked[f] != whole[f]]
    unsound = [f for f in differ if asked[f] is False]
    counts = {str(k): sum(1 for f in fs if asked[f] is k) for k in (False, None, True)}
    return {"functions": len(fs), "indirect": len(indirect), "answers": counts, "differ": differ, "unsound": unsound}


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--version", required=True)
    ap.add_argument("addresses", nargs="*")
    ap.add_argument("--export-json", metavar="PATH",
                    help="write every function's (integer, float, stack slot) argument counts as JSON")
    ap.add_argument("--check-result-used", action="store_true",
                    help="ret_used with tools/equiv_test.py's indirect targets, one function at a time, against a "
                         "whole-graph fixed point (check_result_used); fails on any difference")
    args = ap.parse_args()
    if args.check_result_used:
        import equiv_test
        af = AbiFacts(asmdiff.Original(args.version), indirect=equiv_test.indirect_targets(args.version))
        af.version = args.version
        t0 = time.time()
        out = check_result_used(af)
        print(f"{out['functions']} functions, {out['indirect']} indirect targets; answers {out['answers']}; "
              f"{len(out['differ'])} differ from the whole-graph fixed point, {len(out['unsound'])} of them answered "
              f"False ({time.time() - t0:.0f} s)")
        for f in out["differ"][:20]:
            print(f"  {f:x}")
        return 1 if out["differ"] else 0
    if not args.addresses and not args.export_json:
        ap.error("give addresses, --export-json or --check-result-used")
    af = AbiFacts(asmdiff.Original(args.version))
    af.version = args.version
    if args.export_json:
        cache = Path(__file__).resolve().parent.parent / "build" / "port" / f"abi_facts_v{CACHE_VERSION}.pickle"
        af.complete(cache)
        out = {}
        for a in sorted(af.orig.sizes):
            f = af.facts(a)
            if f is not None:
                out[f"{a:x}"] = [f.ints, f.floats, f.stack_slots if f.stack else 0, int(f.sret)]
        Path(args.export_json).parent.mkdir(parents=True, exist_ok=True)
        Path(args.export_json).write_text(json.dumps({"version": CACHE_VERSION, "functions": out}), encoding="utf-8")
        print(f"{len(out)} functions -> {args.export_json}")
    for a in (int(s, 16) for s in args.addresses):
        f = af.facts(a)
        if f is None:
            print(f"{a:x}: unknown")
            continue
        print(f"{a:x}: {f.ints} integer, {f.floats} float arguments{', x8 (indirect result)' if f.sret else ''}"
              f"{f', {f.stack_slots} stack argument slots' if f.stack else ''}; result used: {af.ret_used(a)}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
