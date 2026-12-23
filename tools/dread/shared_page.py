"""The page load a later low half uses, for a function's own static registered at exit.

Clang may load the page of a function-local static once, into a register it keeps, and use it for several low halves:
an assignment to a counted member reads the old value through it, releases that value, and stores the new one
through it. asmdiff.check_relocs pairs a page load with the first low half after it; a later one named no address, so
nothing compared it. page_load() finds the page load such a low half uses, so that check_relocs can form the address
the original encodes for it and hand it to check.owned_statics, which compares it with every other reference to the
static in the function (a difference is a mismatch of kind `static`).

It answers for one case only: the static is the function's own (`_ZZ<function>E...`, not its guard and not another
function's), and the function calls __cxa_atexit. The rule is all paths: walking back from the low half through every
predecessor (fall-through and direct branches), every path must end at one page load, the same for all of them, of the
same symbol and addend, into the low half's base register, with that register not written in between. It answers None,
and the reference stays unchecked, when any path meets another write of the register, a call when the register is not
callee-saved, an ARMv8.1 atomic (ATOMICS), a second page load, the function's start or an instruction nothing known
leads to; and for any function
with an indirect jump, an instruction capstone does not decode, or a reference to the C++ unwinder (its landing pads
are entered from calls; the project compiles without exceptions).

The code read is the original's, which equals ours outside relocated fields; the relocations are ours.
"""

from __future__ import annotations

from dread import exit_registrations as registrations
from dread import inline_statics

UNWINDER = ("_Unwind_", "__cxa_begin_catch", "__cxa_end_cleanup", "__cxa_rethrow", "__clang_call_terminate",
            "__gxx_personality")
# (mask, value) of the ARMv8.1 atomics: ldadd, swp and the rest of that class; cas; casp. Some return a value into a
# register that is not their first operand, which registrations._writes does not see. The project's compiler emits none
# for this target, so any of them on a path refuses, whatever registers it names.
ATOMICS = ((0x3B200C00, 0x38200000), (0x3FA07C00, 0x08A07C00), (0xBFA07C00, 0x08207C00))


def applies(function: str, r, relocs: dict) -> bool:
    """Whether `r`, a relocation of `function` (its mangled symbol), names a static of that very function, and the
    function calls __cxa_atexit."""
    if r.section or not r.symbol.startswith("_ZZ") or inline_statics.owner_symbol(r.symbol, {function}) != function:
        return False
    return any(q.type == registrations.CALL26 and not q.section and q.symbol == registrations.REGISTER
               for q in relocs.values())


def page_load(function: str, code: bytes, base: int, relocs: dict, low: int) -> int | None:
    """The offset of the one page load that sets the base register of the low half at offset `low` on every path to
    it, or None (see above). `code` is the original's function at `base`, `relocs` ours."""
    r = relocs[low]
    if not applies(function, r, relocs) or any(q.symbol.startswith(UNWINDER) for q in relocs.values()):
        return None
    insns = registrations._decode(code, base)
    if any(i is None or i.mnemonic.startswith("br") and i.mnemonic != "brk" for i in insns):   # br, braa, ...
        return None
    reg = int.from_bytes(code[low:low + 4], "little") >> 5 & 31        # the base of an add, a load or a store
    if reg == 31:
        return None
    before: dict[int, list[int]] = {4 * k: [] for k in range(len(insns))}
    for k, insn in enumerate(insns):
        if not registrations._ends_flow(insn) and 4 * k + 4 in before:
            before[4 * k + 4].append(4 * k)
        for target in registrations._branch_targets([insn], base):
            if target in before:
                before[target].append(4 * k)
    pages: set[int] = set()
    seen: set[int] = set()
    todo = [low]
    while todo:
        at = todo.pop()
        if at == 0 or not before[at]:   # the function's start, or code nothing known leads to
            return None
        for off in before[at]:
            if off in seen:
                continue
            seen.add(off)
            insn = insns[off // 4]
            word = int.from_bytes(code[off:off + 4], "little")
            if any(word & mask == value for mask, value in ATOMICS):
                return None
            if insn.mnemonic.startswith("bl"):   # bl, blr and its authenticated forms
                if reg not in registrations.CALLEE_SAVED:
                    return None
            elif registrations._writes(insn, reg):
                q = relocs.get(off)
                if q is None or q.section or insn.mnemonic != "adrp" or q.type not in registrations.PAGES \
                        or (q.symbol, q.addend) != (r.symbol, r.addend):
                    return None
                pages.add(off)
                continue
            todo.append(off)
    return pages.pop() if len(pages) == 1 else None
