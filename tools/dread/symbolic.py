"""A proof that two versions of a function with the same instructions in another order behave the same.

tools/asmdiff.py's classify() calls a pair `order` when the two have the same instructions in another order
(registers may differ too). tools/dread/renaming.py proves only a renaming (the same order); this proves an
order pair, or refuses it, by symbolic execution of corresponding basic blocks with uninterpreted operations.
It needs no emulator, no inputs and no game data, and nothing is sampled: a pass holds for every input.

  blocks     each version is split into basic blocks (a call does not end one), and a block whose only way in
             is an unconditional edge from a block with no other way out is merged into that block. The two
             graphs must be the same: blocks are paired from the entries along the edges (the branch taken with
             the branch taken, the fall-through with the fall-through, `b.ne T` against `b.eq F` with the
             condition and the targets swapped back), one to one; the layout in memory may differ. A successor
             is paired once: a branch with both edges into one block in one version and into two in the other
             is no proof, and at the end every block either version reaches from its entry must be paired with
             exactly one of the other's and run, its edges with the other's (review of 2026-12-01).
  a block    each version's block is run on terms. A register (x0-x30, v0-v31, sp, and the flags) read before
             the block writes it is a symbol for its value at the block's entry; an instruction's result is the
             term (its mnemonic and operands with every register abstracted to its class and width, kept
             immediates, pc-relative targets as absolute addresses; the terms of the registers it reads, by the
             operand-role table of tools/dread/renaming.py, and the flags when it reads them; which of its
             outputs). Only the instructions of tools/dread/renaming.py's tables are run (PURE, LOADS, STORES,
             ACQUIRES, RELEASES, branches, barriers and hints, traps, the thread pointer's read); any other is no
             proof. Nothing is interpreted: two terms are equal only when they are the same operation on equal
             terms, except that (1) the two sources of add, adds, and, ands, orr, eor, mul, smulh, umulh (three
             register operands) or cmn, tst (two), both plain registers of one class, width and arrangement (no
             shift, extend or lane index), are put in a fixed order (COMMUTATIVE; floating point is never
             reordered: NaN payloads); (2) a 64-bit register copy (`mov x0, x1`, `mov x29, sp`) or a
             whole vector's (`mov v0.16b, v1.16b`) gives its source's term; (3) a scalar fmov and the ubfm/sbfm
             aliases (lsl, lsr, asr, sxt*, uxt*, ubfx, sbfx, ubfiz, sbfiz) do not read their destination, which
             capstone marks read (DEST_ONLY).
  memory     the block's effects are a list of EVENTS: each store (its term: address and value), and FENCES:
             each call (its target, the argument registers the callee reads, sp, x18), acquire load, release
             store and barrier. The fences must be the same, term for term and in order. Between two fences the
             stores must be the same multiset, and any two stores that may reach a common byte in the same order
             (two stores commute only when provably disjoint, below). A load's term names the fences before it in
             its block and the stores since the last fence that may reach its bytes, so a load moved across a
             fence, or across a store that may overlap it, is a different term and no proof follows; loads move
             freely among loads, register-only instructions and stores they provably miss. The loads of a block
             must be the same multiset in both (a load can fault; none is dropped as dead).
  disjoint   two accesses are provably disjoint only when their addresses are the same root term (the base's
             term through `add`/`sub` of an immediate and write-backs by an immediate, with the same index term,
             shift and extend) plus constants whose byte ranges [c, c + size) do not meet; anything else may
             overlap. A base written back by a register (`ld1 {v0.16b}, [x0], x2`) is a new root; a structure
             load or store's post-index by an immediate moves it by the amount its text names (capstone reports
             no operand for some: `st2 {v0.4s, v1.4s}, [x0], #32`, round 5), or else is a new root. The size of a
             load or store is its access size (64 when not known: ld1-ld4, st1-st4).
  a pair     two blocks are equivalent when their fences, stores and loads agree as above, their branch
             conditions are equal terms (a `b.cc` on a register `cmp a, b` reads the relation of a and b: the
             branch on `cmp b, a` with the condition swapped, lt for gt and lo for hi, reads it too; floats eq
             and ne only), their successors pair, and every register live into a successor holds in the original
             the term some register of ours holds there. That correspondence is the successor's renaming, chosen
             when it is first run from every edge into it run so far (blocks run in the original's reverse
             postorder, so only back edges come later; where it is ambiguous, up to AMBIGUOUS choices are tried
             against the block), and every later edge into it must agree. Should the proof fail, it is run again
             with the renaming into a loop's header fixed to another one-to-one choice, checked on every edge into
             the header, the entering ones and the back edges (the loop-header rule, at LOOP_RUNS; 2026-12-08).
             Terms that reach none of these are dead and ignored.
  calls      as tools/dread/renaming.py: each argument register the callee reads (call_args; every one for an
             indirect call) must be equal unless the original's holds a value no one set (it is no argument
             then), and sp and x18 equal. After a call x0, x1 and v0-v3 are the callee's results (equal terms in
             both, named by the call), the other caller-saved registers and the flags hold nothing anyone may
             read, x19-x29 and sp keep their terms, and v8-v15 their low halves (a term of the old one and the
             call).
  a return   x30, sp, x18 and every callee-saved register (x19-x29, v8-v15) must hold equal terms, and each
             result register too unless the original's holds a value no one set. A tail call: the call's checks,
             then the return's without the results. (A callee-saved register saved to another slot, or another
             register saved, is a store that differs: no proof, where tools/dread/renaming.py has a rule.)
  junk       a value no one set (an argument register the function is not given, x9-x17 and v16-v31 at the
             entry, a caller-saved register after a call) is a symbol of its own version, equal to nothing; where
             the original's argument, result or live-out register holds one it is not compared (as in
             tools/dread/renaming.py). A value computed from one is compared like any other.

What a pass assumes, beyond what tools/dread/renaming.py's docstring lists (capstone's decoding and its operand
roles, AAPCS64 callees, the caller's argument and result registers, the original reading no value no one set, a
trap not returning):
  - an instruction is a function of the registers it reads (the operand-role table, the flags as capstone or its
    condition says) and, for a load, of the bytes it reads: the same operation on equal values gives equal
    results, and it has no effect but its register results, except a store, a call, an acquire load, a release
    store and a barrier. The floating-point status flags (FPSR's cumulative bits) are not observed, and FPCR does
    not change;
  - a load has no effect and reads only [address, address + size) (no device memory, no volatile access whose
    count or order matters among loads or against stores it misses); no other thread observes the order of plain
    (not acquire or release) accesses, as C++ leaves a data race undefined;
  - a callee is deterministic: the same target given equal argument registers, sp, x18 and memory does the same
    thing (it may change memory, and its results are named by the call);
  - two pc-relative or relocated references are equal when they form the same absolute address: the caller
    places our function's relocations at the original's targets (tools/equiv_test.py linked_code: a string
    literal at the one place the original function forms that holds its bytes; a function-local static at the
    original's only one of its class, forced_statics). A load or store through a constant's low bits reaches no
    byte beyond the bytes compared (checked); an address formed with `add` is used within its object (the string
    to its terminator, the constant's entry), as compiled code uses one;
  - the code is entered and read only at its entry. Checked for each version: its references into its own body
    (renaming.self_references: a call other than to the entry, an `adr`, an `adrp` of its own page, a literal
    load, and any address formed from an `adr`/`adrp` by constant arithmetic, across blocks, that a load or store
    reaches into the body or that is passed on while in it; one formed with a value not known is refused within
    renaming.NEAR of the body). That check follows an address only while it stays in registers; one within NEAR
    of the body may not leave them (stored by any store form, passed to or returned from a call of the function's
    own entry: refused), so none comes back untracked. Assumed, not checked: an address formed farther than NEAR
    from the body, and one outside the body passed to another function or returned, stays within the object it
    names, as compiled code uses one ("returned" covers one that comes back from a call: a callee that returns its
    own argument hands back the address it was passed); an absolute address built with movz/movk is not followed, and needs no
    following, since the module is position-independent and loaded at a base that varies; no exception landing
    pad in the body, and no pointer into the body held in data; that last rests on a scan of the whole module
    (tools/tests/test_renaming.py InteriorPointers, on the user's dump), not on anything this proof sees. A
    recursive call rests on induction over the depth of recursion;
  - the tables' instructions do what the operand-role table says, as tools/tests/test_renaming.py's ROLES and
    PURE_FORMS check form by form.
Anything else (an indirect jump, a system or exclusive or atomic instruction, an instruction outside the tables, a
conditional branch out of the function, a reference into its own body, an implicit register beyond the flags and
the link register) is no proof, and the caller falls back to testing.
"""

from __future__ import annotations

import collections
import heapq

from dread import renaming
from dread.renaming import ARGS, CALLER_SAVED, ENTRY_JUNK, PRESERVED, RESULTS_ALL, SYSTEM_CALLS, TRAPS, NoProof

FLAGS = ("nzcv",)
LOCS = sorted(renaming.ALL) + [FLAGS]
VECTOR_SAVED = [("v", n) for n in range(8, 16)]
# The operations whose two register sources may be swapped, with how many operands the form has (all of them
# registers): the result, and for adds, ands, cmn and tst the flags, are the same for every input with the two
# swapped. Only when both sources are plain registers of one class, width and arrangement: no shift, no extend,
# no lane index (`mul v0.4s, v1.4s, v2.s[1]` multiplies by one lane of the second: review of 2026-12-01). The
# vector forms of add, and, orr, eor and mul (one arrangement, lane by lane) qualify too. Never swapped: sub,
# subs, cmp, neg, bic, bics, orn, eon, adc, adcs, sbc, sbcs (carry chains are left out), madd, msub, smaddl,
# umaddl (an addend), smull, umull, mneg, every by-element and widening form, and floating point (NaN payloads).
COMMUTATIVE = {"add": 3, "adds": 3, "and": 3, "ands": 3, "orr": 3, "eor": 3, "mul": 3, "smulh": 3, "umulh": 3,
               "cmn": 2, "tst": 2}
# Instructions whose meaning is not a function of their registers and memory, or that the walk does not model.
SYSTEM = {"msr", "sys", "sysl", "dc", "ic", "tlbi", "at", "hint", "clrex", "wfe", "wfi", "sev", "sevl", "yield",
          "eret", "drps", "hvc", "smc", "svc", "dcps1", "dcps2", "dcps3", "esb", "psb", "csdb", "sb", "ssbb",
          "pssbb", "bti", "pacia", "autia", "xpaclri"}
BARRIERS = {"dmb", "dsb", "isb"}
# Instructions that write all of their destination register and do not read it, which capstone's access table
# marks read and written (the operand-role table then counts a read, which is safe but makes the old value an
# input): a scalar fmov (a lane, `fmov v0.d[1], x1`, is excluded below), the ubfm/sbfm aliases.
DEST_ONLY = {"fmov", "lsl", "lsr", "asr", "sxtw", "sxth", "sxtb", "uxtw", "uxth", "uxtb", "ubfx", "sbfx", "ubfiz",
             "sbfiz"}
SKIP = {"nop", "prfm", "prfum"}   # hints: no effect on registers or memory
EXCLUSIVE = renaming.EXCLUSIVE
FLAG_SETTERS = {"adds", "subs", "ands", "bics", "adcs", "sbcs", "negs", "ngcs"} | renaming.COMPARES
CARRY_READERS = {"adc", "adcs", "sbc", "sbcs", "ngc", "ngcs"}
INVERSE = {"eq": "ne", "hs": "lo", "mi": "pl", "vs": "vc", "hi": "ls", "ge": "lt", "gt": "le"}
INVERSE.update({v: k for k, v in INVERSE.items()})
CANONICAL = {"eq", "hs", "mi", "vs", "hi", "ge", "gt"}
ALIASES = {"cs": "hs", "cc": "lo"}
# The condition that holds for `cmp b, a` when the given one holds for `cmp a, b`.
SWAP = {"eq": "eq", "ne": "ne", "gt": "lt", "lt": "gt", "ge": "le", "le": "ge", "hi": "lo", "lo": "hi", "hs": "ls",
        "ls": "hs"}
AMBIGUOUS = 32   # renamings tried into one block, at most
OFFSET_LIMIT = 1 << 40   # constants beyond which two addresses are not told apart (no wrap-around reasoning)


def prove(orig: bytes, ours: bytes, base: int = 0, results=None, args=None, call_args=None) -> tuple[bool, str]:
    """(True, "") when `ours` does what `orig` does by the rules in the module's docstring, else (False, which
    rule and where). Both are placed at `base` (pc-relative operands decode to absolute addresses there); a
    relocation in ours must already be filled with the original's target. `results`, `args`, `call_args` as
    tools/dread/renaming.py's prove (call_args by the original's offset).

    When the proof as it chooses renamings fails, the loop-header rule (_loop_headers_search) tries it again
    with other renamings into the loops' headers, each a bijection checked on every edge into the header."""
    proof = None
    try:
        proof = _Proof(orig, ours, base, results, args, call_args)
        proof.run()
        return True, ""
    except NoProof as e:
        first = e
    if proof is not None and _loop_headers_search(orig, ours, base, results, args, call_args, proof.headers_met):
        return True, ""
    return False, str(first)


# The loop-header rule (owner, 2026-12-08: "I'd like to avoid silently passing a bug"; the one extension approved).
#
# What it accepts. The proof gives each block of the original a renaming into its block of ours (which register
# of ours holds the value of each register live into it), chosen when the block is first run from the edges run
# so far: for a loop's header, the edges that enter the loop, never the back edges, which are run later and only
# checked (_check_edge). Where the entering edges allow several renamings (two registers holding equal values on
# entry: a counter and an index both 0), the proof keeps the first under which the header's own block agrees, and
# a loop whose two versions keep such registers swapped all the way round is refused on its back edge, or in a
# later block, though another choice would have held. This rule runs the whole proof again with the renaming into
# one or more loop headers fixed to another choice, and accepts the function when one such run passes.
#
# Why it is sound. Nothing new is assumed and no check is relaxed: every run is the proof of the module's
# docstring with every one of its checks. Only the choice of renaming into a header differs, and the proof never
# depended on how a renaming was chosen, only on its being checked on every edge into its block: on the edges that
# enter the loop (here by _check_edge, since a fixed choice does not come from them) and on every back edge (as
# before, _check_edge, when that edge is run). A renaming that holds on entry and is preserved by every path that
# comes back to the header is an inductive invariant of the pair of loops (a fixed point: it holds at the header
# on the first pass, and if it holds at the header it holds again on each return); each block between is run
# under it, with its stores, loads, calls, conditions and live-out registers compared as always. Memory, the
# flags and the stack are reasoned about exactly as before: a renaming names registers only.
#
# Where it refuses (no proof, the first failure's message, as before):
#   - a fixed renaming that is not a bijection between the registers live into the original's header and those
#     live into ours (two of one version's registers with one partner, a register of either left without one);
#   - a fixed renaming that does not hold on an edge entering the loop (a forward edge), or on any back edge;
#   - a fixed renaming under which any block of the function, the header or any other, disagrees by the rules
#     above (an effect, a load, a branch condition, a call's argument, a result, a register live out);
#   - two back edges into one header, nested loops, or exits by different paths whose renamings conflict: each
#     edge is checked against the one renaming of the block it enters, so a conflict is a failed check;
#   - more than LOOP_RUNS runs needed (the choices tried, in a fixed order: the headers as the proof meets them,
#     each header's bijections in the order of _renames' preference).
LOOP_RUNS = 32


def _loop_headers_search(orig, ours, base, results, args, call_args, headers_met) -> bool:
    """Whether a run of the proof with the renamings into some loop headers fixed (`pins`) passes: the rule in
    the comment above. Each failed run names the loop headers it met, in the order it met them, with their
    bijections (headers_met); the first one no pin fixes yet is fixed to each of its bijections in turn, depth
    first, at most LOOP_RUNS runs in all."""
    def branch(pins: dict, met) -> list[dict]:
        nxt = next(((x, bij) for x, bij in met if x not in pins), None)
        return [] if nxt is None else [{**pins, nxt[0]: pi} for pi in reversed(nxt[1])]   # (first tried first)
    todo = branch({}, headers_met)
    runs = 0
    while todo and runs < LOOP_RUNS:
        pins = todo.pop()
        runs += 1
        proof = _Proof(orig, ours, base, results, args, call_args, pins=pins)
        try:
            proof.run()
            return True
        except NoProof:
            todo += branch(pins, proof.headers_met)
    return False


class _Op:
    """One instruction of one version: its signature (operation without register numbers), the locations it
    reads and writes, and what kind of thing it is."""
    __slots__ = ("off", "m", "sig", "uses", "defs", "rflags", "wflags", "kind", "target", "cond", "commute",
                 "copy", "affine", "compare", "access")


def _decode(code: bytes, base: int) -> list[_Op]:
    import capstone
    from capstone import arm64_const as c
    cs = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_ARM)
    cs.detail = True
    out = []
    end = base + len(code)
    for off in range(0, len(code) - len(code) % 4, 4):
        insns = list(cs.disasm(code[off:off + 4], base + off))
        if not insns:
            raise NoProof(f"decode: +{off:#x}: a word capstone does not decode")
        i = insns[0]
        op = _Op()
        op.off, op.m = off, i.mnemonic
        m = i.mnemonic
        where = f"+{off:#x} {m}"
        if m in SYSTEM_CALLS or m in SYSTEM or (m == "mrs" and "tpidr_el0" not in i.op_str):
            raise NoProof(f"system: {where}: a system instruction")
        if m.startswith(EXCLUSIVE) or renaming.ATOMIC.match(m):
            raise NoProof(f"atomic: {where}: an exclusive or atomic access")
        if m == "br":
            raise NoProof(f"indirect jump: {where}")
        ins = renaming._Insn(cs, i, i, False)   # (the operand roles; raises on what the walk does not follow)
        op.uses = [a for a, _ in ins.uses]
        op.defs = [a for a, _ in ins.defs]
        if m in DEST_ONLY and i.operands and i.operands[0].type == c.ARM64_OP_REG and op.uses and op.defs \
                and op.uses[0] == op.defs[0] and all(o.vector_index == -1 for o in i.operands) \
                and op.defs[0] not in [renaming._reg(cs.reg_name(o.reg)) for o in i.operands[1:]
                                       if o.type == c.ARM64_OP_REG]:
            op.uses = op.uses[1:]   # (capstone marks the destination read as well: these write all of it)
        rd, wr = i.regs_access()
        names_r = {cs.reg_name(r) for r in rd}
        names_w = {cs.reg_name(r) for r in wr}
        op.rflags = (("nzcv" in names_r or i.cc not in (0, c.ARM64_CC_AL) or m in CARRY_READERS)
                     and m not in ("cbz", "cbnz", "tbz", "tbnz"))
        op.wflags = "nzcv" in names_w or m in FLAG_SETTERS
        op.sig = f"{i.id} {m} {renaming._abstract(i.op_str)} cc{i.cc} wb{int(i.writeback)}"
        op.target = None
        op.cond = None
        mem = any(o.type == c.ARM64_OP_MEM for o in i.operands)
        op.commute = False
        if m in COMMUTATIVE and not mem:
            regs = [o for o in i.operands if o.type == c.ARM64_OP_REG]
            srcs = regs[-2:]
            if len(i.operands) == COMMUTATIVE[m] and len(regs) == len(i.operands) and len(op.uses) == 2 and all(
                    not o.shift.type and o.ext == 0 and o.vector_index == -1 for o in srcs) \
                    and srcs[0].vas == srcs[1].vas \
                    and renaming._abstract(cs.reg_name(srcs[0].reg)) == renaming._abstract(cs.reg_name(srcs[1].reg)):
                op.commute = True
        regops = [o for o in i.operands if o.type == c.ARM64_OP_REG]
        names = [cs.reg_name(o.reg) for o in regops]
        wide = [n.startswith("x") or n in ("sp", "fp", "lr") for n in names]
        # a 64-bit register copy (`mov x0, x1`, `mov x29, sp`) or a whole vector's (`mov v0.16b, v1.16b`): its
        # result IS its source's value
        op.copy = m == "mov" and len(i.operands) == 2 and len(regops) == 2 and len(op.uses) == 1 and (
            all(wide) or all(n.startswith("v") and o.vas == c.ARM64_VAS_16B for n, o in zip(names, regops)))
        # `add xd, xn, #imm` / `sub`: for telling addresses apart only (never for equality): xn plus a constant
        op.affine = None
        if m in ("add", "sub") and len(i.operands) == 3 and len(regops) == 2 and all(wide) \
                and i.operands[2].type == c.ARM64_OP_IMM and not regops[1].shift.type:
            o = i.operands[2]
            v = o.imm << (o.shift.value if o.shift.type else 0)
            op.affine = v if m == "add" else -v
        # an integer or float compare of two registers of one width, no shift or extend: a branch on equality
        # (or, integers, on an order) may read it with the operands swapped
        op.compare = None
        if m in ("cmp", "fcmp", "fcmpe") and len(i.operands) == 2 and len(regops) == 2 and len(op.uses) == 2 \
                and all(not o.shift.type and o.ext == 0 for o in regops) \
                and renaming._abstract(names[0]) == renaming._abstract(names[1]):
            op.compare = "int" if m == "cmp" else "float"
        op.access = None
        if mem:
            o = next(o for o in i.operands if o.type == c.ARM64_OP_MEM)
            base_pair, index_pair, disp, _ = ins.mem[0]
            base_loc = base_pair[0] if base_pair is not None else None
            index_loc = index_pair[0] if index_pair is not None else None
            wb = None
            if i.writeback and not ins.post_reg:
                # (the base after it: plus the displacement, pre-index, or plus the immediate, post-index)
                wb = ins.post if ins.post is not None else disp
            # A post-index by a register (`ld1 {v0.16b}, [x0], x2`): the new base is the base plus x2, which is no
            # constant; with wb None it is a term of its own, told apart from no address (review of 2026-12-01:
            # it was taken as the base plus 0).
            op.access = (base_loc, index_loc, disp, (o.shift.type, o.shift.value, o.ext), _access_size(m, names), wb)
        imm = [o.imm for o in i.operands if o.type == c.ARM64_OP_IMM]
        if m in SKIP:
            op.kind = "skip"
        elif m in BARRIERS:
            op.kind = "barrier"
        elif m in TRAPS:
            op.kind = "trap"
        elif m == "ret":
            if i.operands and cs.reg_name(i.operands[0].reg) not in ("x30", "lr"):
                raise NoProof(f"return: {where}: a return through another register")
            op.kind = "ret"
        elif m == "bl":
            op.kind, op.target = "call", imm[-1]
        elif m == "blr":
            op.kind = "call"
        elif m == "b":
            t = imm[-1]
            op.target = t
            op.kind = "goto" if base <= t < end and not (t - base) % 4 else "tail"
        elif m.startswith("b.") or m in ("cbz", "cbnz", "tbz", "tbnz"):
            t = imm[-1]
            if not (base <= t < end and not (t - base) % 4):
                raise NoProof(f"branch: {where}: a conditional branch out of the function")
            op.kind, op.target = "cbranch", t
            if m.startswith("b."):
                cc = ALIASES.get(m[2:], m[2:])
                if cc not in INVERSE:
                    raise NoProof(f"branch: {where}: condition {cc}")
                op.cond = ("b", cc)
            elif m in ("cbz", "cbnz"):
                width = cs.reg_name(i.operands[0].reg)[:1]
                op.cond = ("cbz", width, m == "cbz")
            else:
                width = cs.reg_name(i.operands[0].reg)[:1]
                op.cond = ("tbz", (width, imm[0]), m == "tbz")
        elif m in renaming.ACQUIRES and mem:
            op.kind = "acquire"
        elif m in renaming.RELEASES and mem:
            op.kind = "release"
        elif m in renaming.LOADS and mem:
            op.kind = "load"
        elif m in renaming.STORES and mem:
            op.kind = "store"
        elif (m in renaming.PURE or m == "mrs") and not mem:   # (mrs: the thread pointer only, above)
            op.kind = "plain"
        else:
            # (an instruction not in the tables is no proof: review of 2026-12-01, where any other was taken as
            # a pure register operation)
            raise NoProof(f"unknown: {where}: an instruction the proof does not model")
        out.append(op)
    return out


def _access_size(m: str, names: list[str]) -> int:
    """How many bytes a load or store reaches from its address: an upper bound (64 when not known)."""
    return renaming.access_size(m, names)


class _Block:
    __slots__ = ("id", "ops", "end", "succ", "preds")

    def __init__(self, id_):
        self.id, self.ops, self.end, self.succ, self.preds = id_, [], None, [], set()


def _blocks(ops: list[_Op], base: int) -> tuple[list[_Block], dict[int, int]]:
    """The version's basic blocks, merged along single edges. Returns (blocks, the entry's index 0 ...)."""
    n = len(ops)
    leaders = {0}
    for k, op in enumerate(ops):
        if op.kind in ("goto", "cbranch"):
            leaders.add((op.target - base) // 4)
        if op.kind in ("goto", "cbranch", "ret", "tail", "trap"):
            leaders.add(k + 1)
    starts = sorted(x for x in leaders if x < n)
    index = {s: k for k, s in enumerate(starts)}
    blocks = []
    for k, s in enumerate(starts):
        e = starts[k + 1] if k + 1 < len(starts) else n
        b = _Block(k)
        b.ops = list(range(s, e))
        last = ops[e - 1]
        if last.kind == "goto":
            b.end, b.succ = "goto", [index[(last.target - base) // 4]]
        elif last.kind == "cbranch":
            if e >= n:
                raise NoProof("branch: the code runs off the end of the function")
            b.end, b.succ = "cbranch", [index[(last.target - base) // 4], index[e]]
        elif last.kind in ("ret", "tail", "trap"):
            b.end = last.kind
        elif last.kind == "call" and e >= n:
            b.end = "noreturn"   # (a call last in the function never returns)
        elif e >= n:
            raise NoProof("branch: the code runs off the end of the function")
        else:
            b.end, b.succ = "goto", [index[e]]
        blocks.append(b)
    for b in blocks:
        for s in b.succ:
            blocks[s].preds.add(b.id)
    # merge a block into its only predecessor when that predecessor has no other way out
    alive = {b.id for b in blocks}
    changed = True
    while changed:
        changed = False
        for b in blocks:
            if b.id not in alive or b.end != "goto":
                continue
            s = blocks[b.succ[0]]
            if s.id == 0 or s.id == b.id or s.preds != {b.id}:
                continue
            b.ops += s.ops
            b.end, b.succ = s.end, s.succ
            for t in s.succ:
                blocks[t].preds.discard(s.id)
                blocks[t].preds.add(b.id)
            alive.discard(s.id)
            changed = True
    return [b for b in blocks if b.id in alive], index


class _Version:
    """One version's decoded instructions, blocks and liveness."""

    def __init__(self, name: str, code: bytes, base: int):
        self.name = name
        refs = renaming.self_references(code, base)
        if refs:
            raise NoProof(f"self-reference: {name}: {refs[0]}")
        self.ops = _decode(code, base)
        blocks, _ = _blocks(self.ops, base)
        self.blocks = {b.id: b for b in blocks}
        self.live_in: dict[int, frozenset] = {}


def _op_uses_defs(op: _Op, call_reads, results):
    uses = set(op.uses)
    defs = set(op.defs)
    if op.rflags:
        uses.add(FLAGS)
    if op.wflags:
        defs.add(FLAGS)
    if op.kind in ("call", "tail"):
        uses |= set(call_reads(op) or ARGS) | {("sp",), ("x", 18)}
        uses |= set(VECTOR_SAVED)
    if op.kind == "call":
        defs |= (set(CALLER_SAVED) | {FLAGS})
    if op.kind in ("ret", "tail"):
        uses |= set(PRESERVED) | {("x", 30)}
    if op.kind == "ret":
        uses |= set(results)
    return uses, defs


def _liveness(v: _Version, call_reads, results) -> dict[int, frozenset]:
    per = {}
    for b in v.blocks.values():
        use, dead = set(), set()
        for k in b.ops:
            u, d = _op_uses_defs(v.ops[k], call_reads, results)
            use |= (u - dead)
            dead |= d
        per[b.id] = (use, dead)
    live = {b: set() for b in v.blocks}
    changed = True
    while changed:
        changed = False
        for b in v.blocks.values():
            out = set()
            for s in b.succ:
                out |= live[s.id if isinstance(s, _Block) else s]
            use, dead = per[b.id]
            new = use | (out - dead)
            if new != live[b.id]:
                live[b.id] = new
                changed = True
    return {b: frozenset(x) for b, x in live.items()}


class _Run:
    """One version's block run on terms: the registers at its end, its events, its loads, its condition."""
    __slots__ = ("regs", "events", "loads", "cond", "trap")


class _Proof:
    def __init__(self, orig, ours, base, results, args, call_args, pins=None):
        self.base = base
        # The loop-header rule (the comment above LOOP_RUNS): the renamings fixed into some loop headers, by the
        # original's block, and the headers this run meets, in order, each with its bijections.
        self.pins: dict[int, dict] = dict(pins or {})
        self.headers_met: list[tuple[int, list[dict]]] = []
        self.results = list(RESULTS_ALL if results is None else results)
        self.junk0 = set(ENTRY_JUNK) | ({FLAGS})
        if args is not None:
            self.junk0 |= set(ARGS) - set(args)
        self.a = _Version("original", orig, base)
        self.b = _Version("ours", ours, base)
        # The argument registers each callee reads, by target (the original's offsets name them; the same
        # target in ours once the events agree): None for every one.
        self.targets: dict[int, frozenset | None] = {}
        if call_args is not None:
            for op in self.a.ops:
                if op.kind in ("call", "tail") and op.target is not None:
                    got = call_args(op.off)
                    self.targets[op.target] = None if got is None else frozenset(got)
        self.ids: dict = {}
        self.junk: set[int] = set()
        self.aff: dict[int, tuple[int, int]] = {}       # term -> (root term, constant): for addresses only
        self.compares: dict[int, tuple] = {}            # flags term of a register compare -> its operands

    def _reads(self, op: _Op):
        """The argument registers the callee of a call or tail call reads, or None for every one."""
        if op.target is None:
            return None
        return self.targets.get(op.target)

    # --- terms ---------------------------------------------------------------------------------------
    def t(self, *key) -> int:
        i = self.ids.get(key)
        if i is None:
            i = self.ids[key] = len(self.ids)
        return i

    def junk_term(self, *key) -> int:
        i = self.t("junk", *key)
        self.junk.add(i)
        return i

    # --- the walk --------------------------------------------------------------------------------------
    def run(self):
        a, b = self.a, self.b
        a.live_in = _liveness(a, self._reads, self.results)
        b.live_in = _liveness(b, self._reads, self.results)
        order = _rpo(a)
        pair = {0: 0}
        self._pairs = pair
        back = {0: 0}
        renames: dict[int, dict] = {}
        exits: dict[int, tuple] = {}         # A block -> (A run, B run)
        edges: dict[int, list[int]] = collections.defaultdict(list)   # A block -> executed A predecessors
        entry_has_preds = bool(a.blocks[0].preds) or bool(b.blocks[0].preds)
        # a loop's header: a block of the original with an edge into it from a block not before it in the
        # reverse postorder (a back edge)
        headers = {x for x in order for p in a.blocks[x].preds if p in order and order[p] >= order[x]}
        todo = [(order[0], 0)]
        queued = {0}
        while todo:
            _, x = heapq.heappop(todo)
            y = pair[x]
            if x == 0:
                choices = [None if not entry_has_preds else {r: r for r in LOCS}]
            elif x in headers:
                options = self._options(x, y, edges[x], exits)
                self.headers_met.append((x, self._bijections(x, y, options)))
                if x in self.pins:
                    # (the loop-header rule: a fixed renaming, which does not come from the edges run so far, so
                    # it is checked on each of them here; the back edges are checked when they are run, below)
                    pi = self.pins[x]
                    if not self._is_bijection(x, y, pi):
                        raise NoProof(f"live-out: into the block at +{self._at(a, x)}: the fixed renaming is no "
                                      f"bijection")
                    for p in edges[x]:
                        self._check_edge(p, x, pi, exits)
                    choices = [pi]
                else:
                    choices = self._renames(x, y, edges[x], exits)
            else:
                choices = self._renames(x, y, edges[x], exits)
            first = None
            for pi in choices:
                # (where the renaming into a block is ambiguous, two registers of ours holding the same term on
                # every edge so far, each choice is tried: the first under which the block pair agrees is kept,
                # and later edges into the block are checked against it)
                try:
                    ra = self._exec(a, x, x, pi, "A", entry_has_preds)
                    rb = self._exec(b, y, x, pi, "B", entry_has_preds)
                    self._compare(x, ra, rb)
                    sa, sb = self._successors(a.blocks[x], ra), self._successors(b.blocks[y], rb)
                    if len(sa) != len(sb):
                        raise NoProof(f"graph: block at +{self._at(a, x)}: the graphs differ")
                    # (each successor pair checked against the pairs so far and the ones before it in this
                    # block: a branch with both edges into one block in one version and into two in the other
                    # pairs one block with two, review of 2026-12-01)
                    tent, tback = dict(pair), dict(back)
                    for p, q in zip(sa, sb):
                        if tent.get(p, q) != q or tback.get(q, p) != p:
                            raise NoProof(f"graph: block at +{self._at(a, p)}: the graphs differ")
                        tent[p], tback[q] = q, p
                    break
                except NoProof as e:
                    first = first or e
            else:
                raise first
            renames[x] = pi
            exits[x] = (ra, rb)
            for p, q in zip(sa, sb):
                pair[p], back[q] = q, p
                edges[p].append(x)
                if p in renames:          # (an edge into a block already run: a back edge)
                    self._check_edge(x, p, renames[p], exits)
                elif p not in queued:
                    queued.add(p)
                    heapq.heappush(todo, (order.get(p, 1 << 30), p))
        # The pairing, checked whole: one to one, every block either version reaches from its entry paired and
        # run, every edge of each run block followed (into a block run before it: _check_edge; else into the
        # renaming of a block run after it).
        reach_a, reach_b = _reachable(a), _reachable(b)
        if set(pair) != reach_a or set(back) != reach_b or set(renames) != reach_a \
                or any(back.get(q) != p for p, q in pair.items()) or len(set(pair.values())) != len(pair):
            raise NoProof("graph: the blocks of the two versions do not pair one to one")
        for x in reach_a:
            if collections.Counter(a.blocks[x].succ) != collections.Counter(
                    back[q] for q in b.blocks[pair[x]].succ):
                raise NoProof(f"graph: block at +{self._at(a, x)}: its edges and ours do not pair")

    def _at(self, v: _Version, blk: int) -> str:
        return f"{v.ops[v.blocks[blk].ops[0]].off:#x}"

    def _renames(self, x: int, y: int, preds: list[int], exits) -> list[dict]:
        """The renamings into block x (ours: y) to try, best first: for each register live into the original's
        block, a register of ours that holds the same term on every edge run so far (where the original's holds
        a value no one set, any). More than one when that is ambiguous (at most AMBIGUOUS)."""
        options = self._options(x, y, preds, exits)
        out = [{r: c[0] for r, c in options.items()}]
        for r, c in options.items():
            for alt in c[1:]:
                for base in list(out):
                    if len(out) >= AMBIGUOUS:
                        return out
                    out.append({**base, r: alt})
        return out

    def _bijections(self, x: int, y: int, options: dict) -> list[dict]:
        """The loop-header rule's renamings into block x (ours: y): every one-to-one map, at most LOOP_RUNS, from
        the registers live into the original's block onto those live into ours, each register to one of its
        options (_options), in the order of their preference. None when there is none."""
        live_b = self.b.live_in[y]
        regs = list(options)
        if len(regs) != len(live_b) or any(not set(c) & live_b for c in options.values()):
            return []
        out: list[dict] = []

        def assign(k: int, used: set, pi: dict):
            if len(out) >= LOOP_RUNS:
                return
            if k == len(regs):
                out.append(dict(pi))
                return
            r = regs[k]
            for s in options[r]:
                if s in live_b and s not in used:
                    pi[r] = s
                    assign(k + 1, used | {s}, pi)
                    del pi[r]
        assign(0, set(), {})
        return out

    def _is_bijection(self, x: int, y: int, pi: dict) -> bool:
        """Whether a renaming maps the registers live into the original's block x one to one onto those live
        into ours (y)."""
        return (set(pi) == set(self.a.live_in[x]) and len(set(pi.values())) == len(pi)
                and set(pi.values()) == set(self.b.live_in[y]))

    def _options(self, x: int, y: int, preds: list[int], exits) -> dict:
        """For each register live into the original's block x, the registers of ours (block y) that hold its
        term on every edge run so far, best first (see _renames)."""
        live_b = self.b.live_in[y]
        options = {}
        for r in sorted(self.a.live_in[x]):
            cands = None
            for p in preds:
                ra, rb = exits[p]
                ta = ra.regs[r]     # (a register the block did not touch: its entry symbol)
                if ta in self.junk:
                    continue
                here = {s for s in LOCS if rb.regs[s] == ta}
                cands = here if cands is None else cands & here
            if cands is None:
                options[r] = {r}   # (no value anyone set on any edge so far: the same register, checked on the others)
                continue
            if not cands:
                ta, tb = self._closest(r, preds, exits)
                raise NoProof(f"live-out: into the block at +{self._at(self.a, x)}: the original's {_name(r)} "
                              f"holds a value no register of ours holds" + (f": {self.why(ta, tb)}" if tb else ""))
            options[r] = cands
        # best first: the same register; else one no other register of the original keeps as itself (a
        # renaming is most often one to one), live into our block
        kept = {r for r, c in options.items() if r in c}
        return {r: sorted(c, key=lambda s: (s != r, s in kept, s not in live_b, s)) for r, c in options.items()}

    def _closest(self, r, preds, exits):
        """(the original's term for r on the first edge where no register of ours holds it, ours in the same
        register, or in one whose term has the same operation), for a refusal's message."""
        for p in preds:
            ra, rb = exits[p]
            ta = ra.regs[r]
            if ta in self.junk or any(rb.regs[s] == ta for s in LOCS):
                continue
            keys = {i: k for k, i in self.ids.items()}
            same = [rb.regs[s] for s in LOCS if keys.get(rb.regs[s], (None,))[:2] == keys.get(ta, (0,))[:2]]
            return ta, (same[0] if same else rb.regs[r])
        return None, None

    def _check_edge(self, src: int, dst: int, pi: dict, exits) -> None:
        ra, rb = exits[src]
        if pi is None:
            return
        for r, s in pi.items():
            ta = ra.regs[r]
            if ta in self.junk:
                continue
            if r in self.a.live_in[dst] and rb.regs[s] != ta:
                raise NoProof(f"live-out: the edge from +{self._at(self.a, src)} to +{self._at(self.a, dst)}: the "
                              f"original's {_name(r)} and our {_name(s)} differ (a loop's renaming)")

    def _exec(self, v: _Version, blk: int, key: int, pi, side: str, entry_has_preds: bool) -> _Run:
        regs: dict = {}

        def entry(loc):
            if blk == 0 and not entry_has_preds:
                if loc in self.junk0:
                    return self.junk_term(side, "entry", loc)
                return self.t("entry", loc)
            if side == "B":
                return self.t("in", key, loc)
            if loc in pi:
                return self.t("in", key, pi[loc])
            return self.t("unk", key, loc)   # (not live into the block: its value is never compared)

        class Regs(dict):
            def __missing__(s, loc):
                val = s[loc] = entry(loc)
                return val
        regs = Regs()
        events = []
        loads = collections.Counter()
        cond = None
        trap = None
        seg = 0          # how many calls, barriers and acquire loads came before, in this block
        stores = []      # (term, access) of the stores since the last of those
        for k in v.blocks[blk].ops:
            op = v.ops[k]
            if op.kind == "skip":
                continue
            uses = tuple(regs[u] for u in op.uses)
            if op.copy and uses[0] not in self.junk:
                regs[op.defs[0]] = uses[0]
                continue
            if op.commute:
                uses = tuple(sorted(uses))
            fl = regs[FLAGS] if op.rflags else None
            acc = self._access(op, regs) if op.access is not None else None
            if op.kind in ("load", "acquire"):
                # what a load reads: memory at the segment's start and the stores since that may reach its bytes
                alias = tuple(sorted(s for s, sa in stores if _may_alias(acc, sa)))
                term = self.t("i", op.sig, uses, fl, ("mem", key, seg, alias))
                loads[term] += 1
                if op.kind == "acquire":
                    events.append(("acquire", term, op))
                    seg, stores = seg + 1, []
            elif op.kind == "store":
                term = self.t("i", op.sig, uses, fl)
                events.append(("store", term, op, acc))
                stores.append((term, acc))
            elif op.kind == "barrier":
                term = self.t("i", op.sig)
                events.append(("barrier", term, op))
                seg, stores = seg + 1, []
                continue
            elif op.kind == "release":   # (a release store: nothing before it may move after it, nor it before)
                term = self.t("i", op.sig, uses, fl)
                events.append(("release", term, op))
                seg, stores = seg + 1, []
            elif op.kind in ("call", "tail"):
                target = self.t("target", op.target) if op.target is not None else uses[0]
                args = {r: regs[r] for r in ARGS}
                events.append(("call", target, args, regs[("sp",)], regs[("x", 18)], op))
                seg, stores = seg + 1, []
                if op.kind == "call":
                    for loc in CALLER_SAVED:
                        if loc in RESULTS_ALL:
                            regs[loc] = self.t("result", key, seg, loc)
                        else:
                            regs[loc] = self.junk_term(side, "call", key, seg, loc)
                    for loc in VECTOR_SAVED:
                        regs[loc] = self.t("saved-low", key, seg, regs[loc])
                    regs[FLAGS] = self.junk_term(side, "call", key, seg, FLAGS)
                continue
            elif op.kind == "cbranch":
                cond = self._condition(op, uses, fl)
                continue
            elif op.kind == "trap":
                trap = op.sig
                continue
            elif op.kind in ("goto", "ret"):
                continue
            else:
                term = self.t("i", op.sig, uses, fl)
            for d_k, d in enumerate(op.defs):
                if d is not None:
                    regs[d] = self.t("d", term, d_k)
            if op.affine is not None:
                root, c = self._aff(uses[0])
                self.aff[regs[op.defs[0]]] = (root, c + op.affine)
            if acc is not None and op.access[5] is not None:   # (the base after a write-back)
                self.aff[regs[op.defs[-1]]] = (acc[3], acc[4] + op.access[5])
            if op.wflags:
                regs[FLAGS] = self.t("d", term, "flags")
                if op.compare is not None:
                    self.compares[regs[FLAGS]] = (op.compare, op.sig, uses[0], uses[1])
        run = _Run()
        run.regs, run.events, run.loads, run.cond, run.trap = regs, events, loads, cond, trap
        return run

    def why(self, ta: int, tb: int, depth: int = 0) -> str:
        """Why two terms differ, at the first place they do: a short phrase for a refusal's message."""
        if not hasattr(self, "_keys"):
            self._keys = {}
        if len(self._keys) != len(self.ids):
            self._keys = {i: k for k, i in self.ids.items()}
        ka, kb = self._keys.get(ta), self._keys.get(tb)
        if ka is None or kb is None or depth > 64:
            return "values differ"
        if ka[0] != kb[0]:
            names = {"junk": "a value no one set", "in": "a register at the block's entry", "entry":
                     "a register at the function's entry", "result": "a call's result", "unk": "a register not live"}
            return f"{names.get(ka[0], 'a computed value')} against {names.get(kb[0], 'a computed value')}"
        if ka[0] == "i" and ka[1] != kb[1]:
            return "another operation"
        if ka[0] in ("junk", "unk"):
            return "a value no one set" if ka[0] == "junk" else "a register not live"
        if ka[0] in ("in", "entry"):
            return "another register's value at the entry"
        if ka[0] == "d":
            return self.why(ka[1], kb[1], depth + 1) if ka[1] != kb[1] else "another output"
        if ka[0] == "i" and len(ka) > 4 and ka[4] != kb[4]:
            if ka[2] == kb[2]:
                return "a load from the same address at another point among the stores and calls"
        if ka[0] == "i" and ka[2] != kb[2] and sorted(ka[2]) == sorted(kb[2]):
            return f"{ka[1].split()[1]}'s operands in another order (not an operation put in order)"
        for x, y in zip(ka[1:], kb[1:]):
            if x == y:
                continue
            if isinstance(x, int) and isinstance(y, int) and not isinstance(x, bool):
                return self.why(x, y, depth + 1)
            if isinstance(x, tuple) and isinstance(y, tuple) and len(x) == len(y):
                for u, w in zip(x, y):
                    if u != w:
                        if isinstance(u, int) and isinstance(w, int):
                            return self.why(u, w, depth + 1)
                        break
            break
        return "values differ"

    def _aff(self, term: int) -> tuple[int, int]:
        """(root term, constant) such that the term's value is the root's plus the constant."""
        return self.aff.get(term, (term, 0))

    def _access(self, op: _Op, regs) -> tuple:
        """A memory access: (root, offset, size, base root, base constant). The address is the root's value plus
        the offset; the root names the base's root term and the index term with its shift and extend."""
        base_loc, index_loc, disp, ikey, size, _ = op.access
        root, c = self._aff(regs[base_loc])
        idx = regs[index_loc] if index_loc is not None else None
        return ((root, idx, ikey if idx is not None else None), c + disp, size, root, c)

    def _condition(self, op: _Op, uses, fl) -> tuple:
        """A conditional branch's (kind, canonical condition, term, whether taken means it holds, offset). A
        `b.cc` on the flags of a register compare `cmp a, b` reads the relation of a and b, which the branch on
        `cmp b, a` with the condition swapped (lt for gt, lo for hi, eq for eq) reads too: the pair is put in a
        fixed order (floats: eq and ne only)."""
        kind = op.cond[0]
        if kind != "b":
            return (kind, op.cond[1], uses[0], op.cond[2], op.off)
        cc, term = op.cond[1], fl
        cmp = self.compares.get(fl)
        if cmp is not None and (cc in ("eq", "ne") or (cmp[0] == "int" and cc in SWAP)):
            _, sig, u, w = cmp
            if u > w:
                u, w, cc = w, u, SWAP[cc]
            term = self.t("relation", sig, u, w)
        return ("b", cc if cc in CANONICAL else INVERSE[cc], term, cc in CANONICAL, op.off)

    def _successors(self, blk: _Block, run: _Run) -> list[int]:
        """The successors in a fixed order: (condition true, condition false) for a conditional branch."""
        if blk.end == "cbranch":
            taken, fall = blk.succ
            return [taken, fall] if run.cond[3] else [fall, taken]
        return list(blk.succ)

    def _compare(self, x: int, ra: _Run, rb: _Run) -> None:
        a, b = self.a.blocks[x], self.b.blocks[self._pair_of(x)]
        where = f"the block at +{self._at(self.a, x)}"
        if a.end != b.end:
            raise NoProof(f"graph: {where}: ends otherwise in ours ({a.end} against {b.end})")
        fa, sa = _segments(ra.events)
        fb, sb = _segments(rb.events)
        if len(fa) != len(fb):
            raise NoProof(f"events: {where}: {len(fa)} calls, barriers or acquire loads against {len(fb)}")
        for k, (ea, eb) in enumerate(zip(fa, fb)):
            self._same_event(ea, eb, f"{where}, call or barrier {k + 1}")
        for k, (pa, pb) in enumerate(zip(sa, sb)):
            self._same_stores(pa, pb, f"{where}, the stores before call or barrier {k + 1}"
                              if k < len(fa) else f"{where}, the stores after the last call or barrier")
        if ra.loads != rb.loads:
            raise NoProof(f"loads: {where}: the loads differ: one moved across a store or call that may reach its "
                          f"bytes, or reads another address")
        if a.end == "cbranch":
            ca, cb = ra.cond, rb.cond
            if ca[:3] != cb[:3]:
                raise NoProof(f"branch: {where}: the branch condition differs (original +{ca[4]:#x}, ours "
                              f"+{cb[4]:#x})")
        if a.end == "trap" and ra.trap != rb.trap:
            raise NoProof(f"branch: {where}: another trap")
        if a.end in ("ret", "tail"):
            for r in sorted(PRESERVED | {("x", 30)}):
                if ra.regs[r] != rb.regs[r]:
                    raise NoProof(f"return: {where}: {_name(r)} is not the same at the return")
        if a.end == "ret":
            for r in self.results:
                ta = ra.regs[r]
                if ta not in self.junk and ta != rb.regs[r]:
                    raise NoProof(f"return: {where}: the result in {_name(r)} differs: {self.why(ta, rb.regs[r])}")

    def _pair_of(self, x):
        return self._pairs[x]

    def _same_stores(self, sa: list, sb: list, where: str) -> None:
        """The stores between two calls or barriers: the same stores (term for term), and any two that may reach a
        common byte in the same order (trace equivalence: the rest commute)."""
        ca = collections.Counter(e[1] for e in sa)
        cb = collections.Counter(e[1] for e in sb)
        if ca != cb:
            extra = next((e for e in sa if ca[e[1]] > cb[e[1]]), sa[0] if sa else None)
            at, because = "", ""
            if extra is not None:
                at = f" (original +{extra[2].off:#x})"
                other = next((e for e in sb if cb[e[1]] > ca[e[1]] and e[2].sig == extra[2].sig), None)
                if other is not None:
                    at = f" (original +{extra[2].off:#x}, ours +{other[2].off:#x})"
                    because = f": {self.why(extra[1], other[1])}"
            raise NoProof(f"events: {where}: the stores differ{at}{because}")
        where_b: dict[int, list[int]] = collections.defaultdict(list)
        for j, e in enumerate(sb):
            where_b[e[1]].append(j)
        seen: collections.Counter = collections.Counter()
        pos = []
        for e in sa:
            pos.append(where_b[e[1]][seen[e[1]]])
            seen[e[1]] += 1
        for i in range(len(sa)):
            for j in range(i + 1, len(sa)):
                if pos[i] > pos[j] and _may_alias(sa[i][3], sa[j][3]):
                    raise NoProof(f"events: {where}: two stores that may reach a common byte in another order "
                                  f"(original +{sa[i][2].off:#x} and +{sa[j][2].off:#x})")

    def _same_event(self, ea, eb, where: str) -> None:
        at = f" (original +{ea[-1].off:#x}, ours +{eb[-1].off:#x})"
        if ea[0] != eb[0]:
            raise NoProof(f"events: {where}: a {ea[0]} against a {eb[0]}{at}: an effect moved")
        if ea[0] != "call":
            if ea[1] != eb[1]:
                raise NoProof(f"events: {where}: the {ea[0]}s differ{at}")
            return
        _, ta, aa, spa, x18a, op = ea
        _, tb, ab, spb, x18b, _ = eb
        if ta != tb:
            raise NoProof(f"events: {where}: calls to other targets (calls swapped or moved)")
        if spa != spb or x18a != x18b:
            raise NoProof(f"call: {where}: sp or x18 differs at a call")
        reads = self._reads(op) if op.target is not None else None
        for r in (ARGS if reads is None else [r for r in ARGS if r in reads]):
            if aa[r] not in self.junk and aa[r] != ab[r]:
                raise NoProof(f"call: {where}: argument register {_name(r)} does not hold the same value in both: "
                              f"{self.why(aa[r], ab[r])}")


def _may_alias(p: tuple, q: tuple) -> bool:
    """Whether two accesses may reach a common byte: unless both are the same root plus constants whose ranges
    do not meet."""
    if p[0] != q[0]:
        return True
    (c1, s1), (c2, s2) = (p[1], p[2]), (q[1], q[2])
    if max(abs(c1), abs(c2)) >= OFFSET_LIMIT:
        return True
    return not (c1 + s1 <= c2 or c2 + s2 <= c1)


def _segments(events: list) -> tuple[list, list[list]]:
    """(the calls, barriers and acquire loads in order, the stores between them: one list more than those)."""
    fences, segs = [], [[]]
    for e in events:
        if e[0] == "store":
            segs[-1].append(e)
        else:
            fences.append(e)
            segs.append([])
    return fences, segs


def _reachable(v: _Version) -> set[int]:
    seen, todo = {0}, [0]
    while todo:
        for s in v.blocks[todo.pop()].succ:
            if s not in seen:
                seen.add(s)
                todo.append(s)
    return seen


def _rpo(v: _Version) -> dict[int, int]:
    seen, post = set(), []
    stack = [(0, iter(v.blocks[0].succ))]
    seen.add(0)
    while stack:
        node, it = stack[-1]
        nxt = next(it, None)
        if nxt is None:
            post.append(node)
            stack.pop()
        elif nxt not in seen:
            seen.add(nxt)
            stack.append((nxt, iter(v.blocks[nxt].succ)))
    return {b: k for k, b in enumerate(reversed(post))}


def _name(r) -> str:
    return "flags" if r == FLAGS else renaming._name(r)
