"""The function-local statics a matching function registers for destruction at exit (owner, 2026-12-10; issue #1174).

A function-local static whose type has a destructor is registered when it is initialised: inside the static's guarded
initialisation Clang emits `__cxa_atexit(<destructor>, &<static>, &__dso_handle)`. The owner decided on 2026-12-10
that such a static is not a relocation-ceiling class: tools/check.py verifies its references instead
(docs/reference.md, "Decisions made"). This module finds the registrations in a function's code; check.py
(with_registrations) then requires, for each one, that

  1. the destructor reference resolves to the original's destructor: by its name, as any target is resolved, or, when
     the name resolves to no address, by the address of the destructor's own matched definition in the tree (the
     mapping check.py's instance_definitions gives every definition, as for a call to a template instance);
  2. the registration call is the exit-registration function: the relocation names `__cxa_atexit` and its target is
     the original's (main defines it itself, tools/dread/runtime_symbols.py; an import would be compared by name);
  3. the static and its guard pass the per-site checks the owner approved on 2026-12-08 (tools/dread/inline_statics.py:
     the original's address in writable data, a guard in .bss; no other symbol of the tree and no named global at
     that address; each guard named with its static; for an inline function's static, the guard after its
     variable). Having one user, the one condition of inline_statics.verify these statics fail, is what the
     registration stands in for.

Then the references to the static and its guard count as checked (kind `registered`), and a destructor verified by
its definition counts as kind `destructor`.

How a registration is found (registrations): for each call whose relocation names the registration function, the
values of x0 (the destructor) and x1 (the object) at the call are traced back through the function's code to the
relocations that formed them: a `mov` from another register is followed, a call is crossed only by a callee-saved
register (x19-x28), and the value must come from a relocated `add` (an address: ADD_ABS_LO12_NC) or `ldr` (a GOT
cell: LD64_GOT_LO12_NC) whose base register in turn comes from the page relocation (ADRP) of the same symbol and
addend. The trace fails closed: it stops, finding nothing, at an instruction it cannot decode, at any other write
to the register it follows (capstone's written registers, joined with the first register operand of every
instruction but a compare or a branch, a write-back base, and x0-x7 for svc, hvc and smc), at a direct branch's
target (another path may arrive
there with another value), at an unconditional branch or return, and at the start of the function. A function with
an indirect jump (`br`) that may land inside it (jumps_inside) is not traced at all, since its targets are not known
here. Such a registration is still listed, with what could not be found, and its static stays unchecked.

The code read is the original's at the function's address: it equals ours outside relocated fields, since only a
function whose bytes match is traced, and the relocations are ours. Metadata only (offsets and symbols), never code
bytes. Standard library plus capstone (tools/dread/capstone_pin.py).
"""

from __future__ import annotations

import re
from dataclasses import dataclass

# ELF relocation types for AArch64 (the same numbers as tools/asmdiff.py's)
ADR_PREL_PG_HI21, ADR_PREL_PG_HI21_NC, ADD_ABS_LO12_NC = 275, 276, 277
CALL26, ADR_GOT_PAGE, LD64_GOT_LO12_NC = 283, 311, 312
PAGES = (ADR_PREL_PG_HI21, ADR_PREL_PG_HI21_NC)

REGISTER = "__cxa_atexit"   # the exit-registration function's name (tools/dread/runtime_symbols.py)
DESTRUCTOR = re.compile(r"^_ZN.*?D[12]E")   # a complete or base destructor (tools/dread/asm_labels.py's form)
CALLEE_SAVED = range(19, 29)
DIRECT_BRANCHES = ("b", "cbz", "cbnz", "tbz", "tbnz")
SUPERVISOR_CALLS = ("svc", "hvc", "smc")   # taken as writing x0-x7 (a system call's results)
NO_WRITE = ("cmp", "cmn", "tst", "ccmp", "ccmn", "cbz", "cbnz", "tbz", "tbnz", "br", "ret")


@dataclass(frozen=True)
class Origin:
    """Where a traced register's value comes from: `symbol` + `addend`, as an address (`use` "address", ADRP + ADD)
    or a GOT cell's content (`use` "got", ADRP + LDR); `page` and `low` are the two instructions' offsets."""
    symbol: str
    addend: int
    use: str
    page: int
    low: int


@dataclass(frozen=True)
class Registration:
    """A call to the registration function at offset `call`: `destructor` (x0) and `object` (x1) where traced, else
    None with `why`."""
    call: int
    destructor: Origin | None
    object: Origin | None
    why: str = ""


_cs = None


def _disassembler():
    global _cs
    if _cs is None:
        import capstone
        from dread import capstone_pin
        capstone_pin.require()
        _cs = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_ARM)
        _cs.detail = True
    return _cs


def _decode(code: bytes, base: int) -> list:
    """One capstone instruction per word (None where a word does not decode)."""
    cs = _disassembler()
    return [next(cs.disasm(code[o:o + 4], base + o), None) for o in range(0, len(code) - len(code) % 4, 4)]


def _number(name: str) -> int | None:
    """The general register a name denotes (x5 and w5 are 5), or None (sp, xzr, a vector register)."""
    if len(name) > 1 and name[0] in "xw" and name[1:].isdigit():
        return int(name[1:])
    return None


def _writes(insn, reg: int) -> bool:
    """Whether `insn` may write general register `reg` (either width): capstone's written registers, the first
    register operand of any instruction but a compare or a branch, a memory operand's base under write-back, and x0-x7
    for a supervisor, hypervisor or secure monitor call."""
    from capstone import CsError, arm64
    if insn.mnemonic in SUPERVISOR_CALLS and reg in range(8):   # results come back in x0-x7
        return True
    try:
        _read, written = insn.regs_access()
    except CsError:   # no access list for this form: taken as a write, so the trace stops
        return True
    if any(_number(insn.reg_name(r)) == reg for r in written):
        return True
    ops = insn.operands
    if insn.mnemonic not in NO_WRITE and ops and ops[0].type == arm64.ARM64_OP_REG \
            and _number(insn.reg_name(ops[0].reg)) == reg:
        return True
    if getattr(insn, "writeback", False) or "!" in insn.op_str or "], #" in insn.op_str:
        for op in ops:
            if op.type == arm64.ARM64_OP_MEM and op.mem.base and _number(insn.reg_name(op.mem.base)) == reg:
                return True
    return False


def _is_call(insn) -> bool:
    return insn.mnemonic in ("bl", "blr")


def _ends_flow(insn) -> bool:
    """An instruction after which the next one is not reached by falling through."""
    return insn.mnemonic in ("b", "br", "ret", "brk", "udf", "hlt")


def _branch_targets(insns: list, base: int) -> set[int]:
    """Offsets inside the function that a direct branch (b, b.cond, cbz, cbnz, tbz, tbnz) jumps to."""
    from capstone import arm64
    out = set()
    for insn in insns:
        if insn is None or not (insn.mnemonic in DIRECT_BRANCHES or insn.mnemonic.startswith("b.")):
            continue
        imms = [op.imm for op in insn.operands if op.type == arm64.ARM64_OP_IMM]
        if imms:
            out.add(imms[-1] - base)
    return out


def jumps_inside(insns: list, relocs: dict) -> bool:
    """Whether an indirect jump (`br`) of the function may land inside it: the compiler forms such a target from a jump
    table in read-only data, or with an `adr` of the code (the sources write no computed goto), so in a function with
    neither, `br` is a call in tail position, which leaves the function as `ret` does."""
    return any(i is not None and i.mnemonic == "br" for i in insns) and (
        any(i is None or i.mnemonic == "adr" for i in insns) or any(
            getattr(r, "section", False) and not r.symbol.startswith((".rodata.str", ".rodata.cst"))
            for r in relocs.values()))


class _Tracer:
    def __init__(self, code: bytes, base: int, relocs: dict):
        self.insns = _decode(code, base)
        self.relocs = relocs
        self.targets = _branch_targets(self.insns, base)

    def origin(self, at: int, reg: int, depth: int = 0) -> tuple[Origin | None, str]:
        """Where general register `reg` holds its value from, just before the instruction at offset `at`:
        (Origin, "") or (None, why)."""
        if depth > 4:
            return None, "too many moves"
        page_of: tuple | None = None   # (symbol, addend, use, low) once the low half is found: the base's page
        j = at // 4
        while True:
            if 4 * j in self.targets:
                return None, f"a branch target at +{4 * j:#x} before the value is found"
            j -= 1
            if j < 0:
                return None, "the start of the function before the value is found"
            insn = self.insns[j]
            if insn is None:
                return None, f"an instruction capstone does not decode at +{4 * j:#x}"
            if _ends_flow(insn):
                return None, f"`{insn.mnemonic}` at +{4 * j:#x}: no fall-through"
            if _is_call(insn):
                if reg not in CALLEE_SAVED:
                    return None, f"a call at +{4 * j:#x} clobbers x{reg}"
                continue
            if not _writes(insn, reg):
                continue
            off = 4 * j
            r = self.relocs.get(off)
            ops = insn.operands
            from capstone import arm64
            regs = [op for op in ops if op.type == arm64.ARM64_OP_REG]
            dest = _number(insn.reg_name(regs[0].reg)) if regs else None
            wide = bool(regs) and insn.reg_name(regs[0].reg).startswith("x")
            if page_of is not None:   # the base of the low half: the page of the same symbol and addend
                symbol, addend, use, low = page_of
                want = ADR_GOT_PAGE if use == "got" else PAGES
                if r is not None and not getattr(r, "section", False) and r.symbol == symbol \
                        and r.addend == addend and (r.type == want if use == "got" else r.type in want) \
                        and insn.mnemonic == "adrp" and dest == reg and wide:
                    return Origin(symbol, addend, use, off, low), ""
                return None, f"the base of +{low:#x} is not the page of {symbol}"
            if r is not None and not getattr(r, "section", False) and dest == reg and wide:
                mems = [op for op in ops if op.type == arm64.ARM64_OP_MEM]
                if r.type == ADD_ABS_LO12_NC and insn.mnemonic == "add" and len(regs) == 2:
                    page_of, reg = (r.symbol, r.addend, "address", off), _number(insn.reg_name(regs[1].reg))
                elif r.type == LD64_GOT_LO12_NC and insn.mnemonic == "ldr" and len(mems) == 1 \
                        and not insn.op_str.endswith("!") and "], #" not in insn.op_str:
                    page_of, reg = (r.symbol, r.addend, "got", off), _number(insn.reg_name(mems[0].mem.base))
                else:
                    return None, f"x{reg} is written at +{off:#x} by a relocated `{insn.mnemonic}` of another form"
                if reg is None:
                    return None, f"the base at +{off:#x} is not a general register"
                continue
            if insn.mnemonic == "mov" and len(regs) == 2 and len(ops) == 2 and wide \
                    and insn.reg_name(regs[1].reg).startswith("x") and dest == reg:
                src = _number(insn.reg_name(regs[1].reg))
                if src is None:
                    return None, f"x{reg} is copied at +{off:#x} from a register that is not general"
                return self.origin(off, src, depth + 1)
            return None, f"x{reg} is written at +{off:#x} by `{insn.mnemonic}`"


def registrations(code: bytes, base: int, relocs: dict) -> list[Registration]:
    """Every call in the function (`code` at `base`, our `relocs`: offset -> relocation with .type, .symbol, .addend,
    .section) to the registration function, with the origins of its destructor (x0) and object (x1)."""
    calls = sorted(off for off, r in relocs.items()
                   if r.type == CALL26 and not getattr(r, "section", False) and r.symbol == REGISTER)
    if not calls:
        return []
    tracer = _Tracer(code, base, relocs)
    if jumps_inside(tracer.insns, relocs):
        return [Registration(c, None, None, "the function jumps indirectly (br): its targets are not known")
                for c in calls]
    out = []
    for c in calls:
        dtor, why0 = tracer.origin(c, 0)
        obj, why1 = tracer.origin(c, 1)
        why = "; ".join(f"{name}: {w}" for name, w in (("destructor", why0), ("object", why1)) if w)
        out.append(Registration(c, dtor, obj, why))
    return out


def is_destructor(symbol: str, demangled: str) -> bool:
    """Whether a registration's x0 names a destructor: a complete or base destructor by its mangled name, whose
    demangled name (parameters stripped) has a last component, after its last `::` outside template arguments, that
    starts with `~`."""
    return DESTRUCTOR.match(symbol) is not None and _last_component(demangled).startswith("~")


def _last_component(name: str) -> str:
    """What follows a qualified name's last `::` outside template arguments (`<...>`); "" when there is none."""
    depth = 0
    for i in range(len(name) - 1, 0, -1):
        depth += {">": 1, "<": -1}.get(name[i], 0)
        if depth == 0 and name[i - 1:i + 1] == "::":
            return name[i + 1:]
    return ""


def is_static(symbol: str) -> bool:
    """Whether a registration's x1 names a function-local static (`_ZZ...`; its guard is `_ZGV` + the rest)."""
    return symbol.startswith("_ZZ")


def guard_of(static: str) -> str:
    """The guard variable of a function-local static: `_ZZ...` -> `_ZGVZ...`."""
    return "_ZGV" + static[len("_Z"):]
