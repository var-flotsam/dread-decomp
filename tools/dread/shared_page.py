"""The addresses a function's registers hold: how check.py compares a reference no relocation shows whole.

Clang names a function-local static in ways a page relocation paired with the next low half does not show:

  - it loads the static's page once, into a register it keeps or copies with a plain `mov`, and uses it for several low
    halves (page_load);
  - it merges a unit's internal statics into one block and forms one static's address by adding to another's, most often
    the guard's, in an `add` or in the offset of a load or a store, so that no relocation names the static at all
    (formed);
  - the address it passes to __cxa_atexit is such a sum, or was copied on another path (at, for x1).

at() follows the original's code forward, every path at once: a register's value is known at an instruction only when
every path to it (fall-through and direct branches) gives the same one, from the same page load. A value is the address
the original encodes with what our relocations name there: `symbol` + `addend`. It starts at an ADRP with our
relocation, becomes whole at the low half of the same symbol and addend, and is carried by a plain 64-bit `mov`, by an
`add` of an immediate and by the base a load or store of `[xN, #imm]!` writes back. Anything else that may write the
register ends it (registrations._writes), a call when the register is not callee-saved, and an ARMv8.1 atomic (ATOMICS)
ends them all. A switch's `br` goes to every entry of its jump table, where the caller gives them (asmdiff.switch_jumps:
the table equals the original's). Nothing is known at the function's start or where nothing known leads, nor anywhere in
a function with another indirect jump that may stay inside it (registrations.jumps_inside), an instruction capstone does
not decode, or a reference to the C++ unwinder (its landing pads are entered from calls; the project compiles without
exceptions).

The code read is the original's, which equals ours outside relocated fields; the relocations are ours. What a value
gives is an address to compare, never a verdict: check.owned_statics compares a static's references with one another,
and inline_statics.verify_owned holds the address to the per-site checks.
"""

from __future__ import annotations

from typing import NamedTuple

from dread import exit_registrations as registrations

UNWINDER = ("_Unwind_", "__cxa_begin_catch", "__cxa_end_cleanup", "__cxa_rethrow", "__clang_call_terminate",
            "__gxx_personality")
# (mask, value) of the ARMv8.1 atomics: ldadd, swp and the rest of that class; cas; casp. Some return a value into a
# register that is not their first operand, which registrations._writes does not see. The project's compiler emits none
# for this target, so any of them on a path refuses, whatever registers it names.
ATOMICS = ((0x3B200C00, 0x38200000), (0x3FA07C00, 0x08A07C00), (0xBFA07C00, 0x08207C00))


class Value(NamedTuple):
    """What a register holds: `address` in the original, our `symbol` + `addend`, the page load at offset `page`, and
    whether the low half is in it (`whole`; else `address` is the page's)."""
    address: int
    symbol: str
    addend: int
    page: int
    whole: bool


def _after(insn, off: int, word: int, base: int, held: dict[int, Value], r) -> dict[int, Value]:
    """The values held after the instruction at `off`, given those before it and our relocation there (or None)."""
    from capstone import arm64
    if any(word & mask == value for mask, value in ATOMICS):
        return {}
    if insn.mnemonic.startswith("bl"):   # bl, blr and its authenticated forms
        return {reg: v for reg, v in held.items() if reg in registrations.CALLEE_SAVED}
    ops, new = insn.operands, None
    named = r is not None and not r.section
    if insn.mnemonic == "adrp" and named and r.type in registrations.PAGES:
        new = Value(ops[1].imm, r.symbol, r.addend, off, False)
    elif insn.mnemonic in ("add", "mov") and len(ops) > 1 and ops[1].type == arm64.ARM64_OP_REG \
            and insn.reg_name(ops[0].reg).startswith("x"):
        v = held.get(registrations._number(insn.reg_name(ops[1].reg))) if insn.reg_name(ops[1].reg)[0] == "x" else None
        if v is None:
            pass
        elif insn.mnemonic == "mov":
            new = v if len(ops) == 2 and r is None else None
        elif ops[2].type == arm64.ARM64_OP_IMM:
            imm = ops[2].imm << ops[2].shift.value
            if r is None and v.whole:
                new = v._replace(address=v.address + imm, addend=v.addend + imm)
            elif named and r.type == registrations.ADD_ABS_LO12_NC and not v.whole \
                    and (r.symbol, r.addend) == (v.symbol, v.addend):
                new = v._replace(address=v.address + imm, whole=True)
    out = {reg: v for reg, v in held.items() if not registrations._writes(insn, reg)}
    if new is not None:
        out[registrations._number(insn.reg_name(ops[0].reg))] = new
    elif insn.writeback and r is None and ops[-1].type == arm64.ARM64_OP_MEM and not ops[-1].mem.index:
        base_reg, imm = registrations._number(insn.reg_name(ops[-1].mem.base)), ops[-1].mem.disp   # `[xN, #imm]!`
        v = held.get(base_reg)
        if v is not None and v.whole:
            out[base_reg] = v._replace(address=v.address + imm, addend=v.addend + imm)
    return out


def at(code: bytes, base: int, relocs: dict, jumps: dict[int, list[int]] | None = None) \
        -> tuple[list, list[dict[int, Value]]]:
    """(the function's instructions, for each the general registers whose value is known just before it). `code` is the
    original's function at `base`, `relocs` ours; `jumps` the offsets each switch's `br` may go to, by the `br`'s."""
    insns = registrations._decode(code, base)
    n, jumps = len(insns), jumps or {}
    unknown = any(i is not None and i.mnemonic == "br" and 4 * k not in jumps for k, i in enumerate(insns))
    if any(q.symbol.startswith(UNWINDER) for q in relocs.values()) \
            or any(i is None or i.mnemonic.startswith("bra") for i in insns) \
            or unknown and registrations.jumps_inside(insns, relocs):
        return insns, [{}] * n
    after = [[t // 4 for t in registrations._branch_targets([i], base) if 0 <= t < 4 * n] for i in insns]
    for k, insn in enumerate(insns):
        after[k] += [t // 4 for t in jumps.get(4 * k, ())]
        if k + 1 < n and not registrations._ends_flow(insn):
            after[k].append(k + 1)
    reached = {t for ts in after for t in ts}
    held: list[dict | None] = [{} if k == 0 or k not in reached else None for k in range(n)]
    todo = [k for k in range(n) if held[k] is not None]
    while todo:
        while todo:
            k = todo.pop()
            out = _after(insns[k], 4 * k, int.from_bytes(code[4 * k:4 * k + 4], "little"), base, held[k],
                         relocs.get(4 * k))
            for t in after[k]:
                new = out if held[t] is None else {reg: v for reg, v in held[t].items() if out.get(reg) == v}
                if new != held[t]:
                    held[t] = new
                    todo.append(t)
        todo = [k for k in range(n) if held[k] is None][:1]   # a loop nothing known leads to
        for k in todo:
            held[k] = {}
    return insns, held


def page_load(known: tuple, code: bytes, relocs: dict, low: int) -> int | None:
    """The page address in the base register of the low half at offset `low` (known: at()), when it is the page of the
    same symbol and addend; None otherwise, and the reference stays unchecked."""
    r = relocs[low]
    v = known[1][low // 4].get(int.from_bytes(code[low:low + 4], "little") >> 5 & 31)   # the base of the access
    return v.address if v is not None and not v.whole and (v.symbol, v.addend) == (r.symbol, r.addend) else None


def formed(known: tuple, relocs: dict) -> list[tuple[int, str, int, int]]:
    """(offset, symbol, addend, the original's address) of each address an instruction with no relocation forms from a
    register whose value is known: an `add` of an immediate, or a load's or store's base and offset."""
    from capstone import arm64
    out = []
    for k, (insn, held) in enumerate(zip(*known)):
        if not held or 4 * k in relocs:
            continue
        for j, op in enumerate(insn.operands):
            if op.type == arm64.ARM64_OP_MEM and not op.mem.index:
                reg, amount = op.mem.base, op.mem.disp
            elif insn.mnemonic == "add" and j == 1 and len(insn.operands) == 3 and op.type == arm64.ARM64_OP_REG \
                    and insn.reg_name(op.reg).startswith("x") and insn.operands[2].type == arm64.ARM64_OP_IMM:
                reg, amount = op.reg, insn.operands[2].imm << insn.operands[2].shift.value
            else:
                continue
            v = held.get(registrations._number(insn.reg_name(reg)))
            if v is not None and v.whole:
                out.append((4 * k, v.symbol, v.addend + amount, v.address + amount))
    return out
