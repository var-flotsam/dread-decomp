"""A proof that two versions of a function differ only by a consistent renaming of registers.

tools/asmdiff.py's classify() calls a pair `registers` when the two have the same instructions in the same order
and only the registers differ. Such a pair is equivalent when the renaming is consistent: wherever the original
reads a register, ours reads the register that holds the same value. `prove()` checks that by a walk over the
original's control-flow graph, carrying the set of register pairs (a, b) known to hold the same value (a in the
original, b in ours), and needs no emulator, no inputs and no game data:

  entry      every register holds the same value in both (the caller's state): every (r, r) is a pair.
  an instruction   the two must be the same instruction (capstone's id, condition, operand types, immediates,
             shifts, extends, arrangements, lanes, memory offsets and write-back) with registers of the same
             class and width in the same places. Every register it reads must be paired with the one ours reads
             there; every register it writes is paired with the one ours writes, and pairs naming either are
             dropped first (a register written in one version and not in the other is no longer known).
  a join     where paths meet, only the pairs every path brings in are kept (iterated to a fixed point, so loops
             are covered).
  a call     each argument register (x0-x8, v0-v7) must be (r, r), unless the original's holds a value no one set
             since the last call (it is no argument then); after it, the caller-saved registers hold the callee's
             results (x0, x1, v0-v3: the same in both) or nothing anyone may read.
  a return   sp, x18 and every callee-saved register (x19-x29, d8-d15) must be (r, r) or hold its entry value in
             both; each result register must be (r, r) unless the original's holds nothing set.
  memory     every store writes the same value to the same address, so memory stays the same in both, except a
             prologue's save of two different callee-saved registers to one frame slot: that slot is then known to
             differ, a restore from it gives back each version's entry value, and any other access to it fails.
             While such a slot exists, no frame address may escape (sp, or x29 once it points into the frame,
             copied or added into another register, or stored as a value), on any path: through it a callee or a
             load not based on sp or x29 could read the slot (review of #830).
  a tail call   as a call, and x30 must be the same in both (the callee returns there).

What a pass assumes, beyond the two versions placed at the same address with relocations naming the same targets
(the caller checks those: tools/asmdiff.py check_relocs):
  - capstone's decoding is right: which operands an instruction reads and writes (with corrections here for the
    compare aliases, read-modify-write instructions, vector orr/bic with an immediate, vector lanes and atomics,
    all of which count as a read; tools/tests/test_renaming.py's ROLES checks about 110 forms);
  - callees follow AAPCS64: they read only the argument registers, sp and memory; they preserve x19-x29, sp and
    d8-d15; their results depend only on what they read; a callee-saved register's value is no input to them;
    they do not walk the frame-pointer chain into this frame, and read above their sp only the stack arguments
    the caller set;
  - the caller (tools/equiv_test.py) gives as arguments and results the union of our IR's and the original's own
    (tools/abi_facts.py: the registers it reads before writing, x0/s0 when its callers may read a result), and
    the argument registers each callee reads from its facts (every one for an indirect call): those are right;
  - the original does not pass a value no one set as an argument, nor read a result register its callee leaves
    unset (both would be reading garbage);
  - a breakpoint or undefined instruction (brk, udf, hlt) does not return;
  - the code is entered only at its entry: no reference into its own body other than a call to the entry
    (self_references, checked on the original; a recursive call rests on induction over the depth of recursion),
    no exception landing pad, no pointer into the body held in data and called through.

Anything the walk cannot follow (an indirect jump, a pc-relative literal load, a system call, an instruction
outside the tables below, a reference into the function's own body, an implicit register capstone reports outside
the operands, a frame access whose address is not known while a save differs, a frame address escaping while one
differs) is no proof, and the caller falls back to testing. A write-back by a register makes sp or x29 unknown, and
a frame slot that holds a differing save on one path into a join and not on another is one no access may reach.
"""

from __future__ import annotations

import re

ARGS = [("x", n) for n in range(9)] + [("v", n) for n in range(8)]
RESULTS_ALL = [("x", 0), ("x", 1)] + [("v", n) for n in range(4)]
CALLEE_SAVED = [("x", n) for n in range(19, 29)] + [("v", n) for n in range(8, 16)]
PRESERVED = frozenset(CALLEE_SAVED + [("x", 29), ("x", 18), ("sp",)])
ALL = frozenset([("x", n) for n in range(31)] + [("v", n) for n in range(32)] + [("sp",)])
CALLER_SAVED = ALL - PRESERVED
# Registers that are never renamed: they must be the same in both versions wherever they appear.
FIXED = {"x18", "w18", "x29", "w29", "x30", "w30", "fp", "lr", "sp", "wsp", "xzr", "wzr"}
# Registers a function's code may not read before writing: not an argument, not callee-saved.
ENTRY_JUNK = frozenset([("x", n) for n in range(9, 18)] + [("v", n) for n in range(16, 32)])

COMPARES = {"cmp", "cmn", "tst", "ccmp", "ccmn", "fcmp", "fcmpe", "fccmp", "fccmpe"}
# Instructions whose first operand is read as well as written, whatever capstone's access table says.
READS_DEST = {"movk", "bfi", "bfxil", "bfm", "bfc", "ins", "mla", "mls", "fmla", "fmls", "sqrdmlah", "sqrdmlsh",
              "tbx", "sli", "sri", "bif", "bit", "bsl", "umlal", "smlal", "umlsl", "smlsl", "sqdmlal", "sqdmlsl",
              "sdot", "udot", "saba", "uaba", "sabal", "uabal", "usra", "ssra", "ursra", "srsra", "fcmla", "fmlal",
              "fmlsl", "sadalp", "uadalp", "suqadd", "usqadd"}
# The vector forms with an immediate of these read their destination too (`orr v0.4s, #1` is v0 |= 1); capstone's
# access table marks it written only (review of 2026-12-01). Their register forms have a source and do not.
READS_DEST_IMM = {"orr", "bic"}
ATOMIC = re.compile(r"^(cas|swp|ld(add|clr|eor|set|smax|smin|umax|umin)|st(add|clr|eor|set|smax|smin|umax|umin))")
REG_TOKEN = re.compile(r"\b([xwbhsdqv])(\d+)\b")
TRAPS = {"brk", "udf", "hlt"}
# A supervisor or hypervisor call returns, with registers the walk knows nothing of: no proof (review of
# 2026-12-01: `svc` was a trap, so nothing after it was checked).
SYSTEM_CALLS = {"svc", "hvc", "smc"}


# The instructions the two proofs understand, by capstone's mnemonic; any other is no proof (review of
# 2026-12-01: tools/dread/symbolic.py took an unknown one as a pure register operation, and this walk any one at
# all). PURE: a function of the registers it reads (by the operand-role table below, tested form by form in
# tools/tests/test_renaming.py, ROLES and PURE_FORMS) and of the flags where its condition or carry says, with
# no effect but its register results and the flags. A mnemonic is added here only with a test of its roles.
PURE = frozenset({
    # integer
    "add", "adds", "sub", "subs", "neg", "and", "ands", "orr", "eor", "bic", "mvn", "mov", "movk",
    "lsl", "lsr", "asr", "sxtw", "sxth", "sxtb", "uxth", "uxtb", "ubfx", "sbfx", "ubfiz", "sbfiz", "bfi",
    "mul", "madd", "msub", "smaddl", "umaddl", "smull", "umull", "smulh", "umulh", "sdiv", "udiv",
    "csel", "cset", "csinc", "cinc", "cneg", "cmp", "cmn", "tst", "ccmp", "ccmn", "adr", "adrp",
    # floating point and vector
    "fadd", "fsub", "fmul", "fdiv", "fnmul", "fabd", "fabs", "fneg", "fsqrt", "fmax", "fmin", "fmaxnm",
    "fminnm", "fmadd", "fmsub", "fnmadd", "fnmsub", "fcmp", "fcmpe", "fccmp", "fccmpe", "fcsel", "fmov", "fcvt",
    "fcvtzs", "fcvtzu", "fcvtas", "fcvtms", "fcvtmu", "scvtf", "ucvtf", "frinta", "frintm", "frintp", "sshll",
})
LOADS = frozenset({"ldr", "ldrb", "ldrh", "ldrsb", "ldrsh", "ldrsw", "ldur", "ldurb", "ldurh", "ldursb", "ldursh",
                   "ldursw", "ldp", "ldpsw", "ldnp", "ld1", "ld2", "ld3", "ld4", "ld1r", "ld2r", "ld3r", "ld4r"})
STORES = frozenset({"str", "strb", "strh", "stur", "sturb", "sturh", "stp", "stnp", "st1", "st2", "st3", "st4"})
ACQUIRES = frozenset({"ldar", "ldarb", "ldarh", "ldapr", "ldaprb", "ldaprh"})
RELEASES = frozenset({"stlr", "stlrb", "stlrh"})
BRANCHES = frozenset({"b", "bl", "blr", "br", "ret", "cbz", "cbnz", "tbz", "tbnz"})
EXCLUSIVE = ("ldxr", "ldxp", "ldaxr", "ldaxp", "stxr", "stxp", "stlxr", "stlxp")
BARRIER_HINTS = frozenset({"dmb", "dsb", "isb", "nop", "prfm", "prfum"})


def understood(mnemonic: str, op_str: str = "") -> bool:
    """Whether an instruction is one the proofs model (the tables above, a conditional branch, a trap, the thread
    pointer's read; and for this walk an exclusive or atomic access, whose roles ROLES tests)."""
    m = mnemonic
    return (m in PURE or m in LOADS or m in STORES or m in ACQUIRES or m in RELEASES or m in BRANCHES
            or m in BARRIER_HINTS or m in TRAPS or m.startswith("b.") or (m == "mrs" and op_str.endswith("tpidr_el0"))
            or bool(ATOMIC.match(m)) or m.startswith(EXCLUSIVE))


class NoProof(Exception):
    """The walk cannot show the two versions equivalent; the message says where and why."""


def _reg(name: str):
    """A register's identity, whatever its width: ("x", n) for w<n>/x<n>, ("v", n) for b/h/s/d/q/v<n>, ("sp",),
    or None for the zero register (it holds no value)."""
    if name in ("xzr", "wzr"):
        return None
    if name in ("sp", "wsp"):
        return ("sp",)
    if name == "fp":
        return ("x", 29)
    if name == "lr":
        return ("x", 30)
    m = re.fullmatch(r"([xwbhsdqv])(\d+)", name)
    if not m:
        raise NoProof(f"register {name}")
    return ("x" if m.group(1) in "xw" else "v", int(m.group(2)))


def _abstract(op_str: str) -> str:
    """An instruction's operands with each renameable register as its class and width only."""
    def one(m):
        tok = m.group(0)
        return tok if tok in FIXED else m.group(1) + "?"
    return REG_TOKEN.sub(one, op_str)


def _decode(code: bytes):
    import capstone
    cs = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_ARM)
    cs.detail = True
    out = []
    for off in range(0, len(code) - len(code) % 4, 4):
        insns = list(cs.disasm(code[off:off + 4], off))
        if not insns:
            raise NoProof(f"+{off:#x}: a word capstone does not decode")
        out.append(insns[0])
    return cs, out


def self_references(code: bytes, base: int) -> list[str]:
    """Every reference the code at `base` makes into its own body other than a branch within it (which the walks
    follow) and a call to its entry: a call (`bl`) to another place in it, an address of a place in it (`adr`;
    `adrp` of a page it lies on, whatever the low bits added after), a pc-relative literal load from it. The code
    there is never walked, as a block of either version, so it may differ between the two (review of 2026-12-01):
    a function with one is no proof. A recursive call to the entry is a call like any other: it reaches the
    function being proved, in each version its own, so a pass rests on induction over the depth of recursion (a
    call that makes no deeper call behaves the same in both, and then so does each caller), for executions that
    end. A jump table (`br`) is refused on its own."""
    import capstone
    from capstone import arm64_const as c
    cs = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_ARM)
    cs.detail = True
    end = base + len(code) - len(code) % 4
    out = []
    for off in range(0, end - base, 4):
        for i in cs.disasm(code[off:off + 4], base + off):
            m = i.mnemonic
            imm = [o.imm for o in i.operands if o.type == c.ARM64_OP_IMM]
            mem = any(o.type == c.ARM64_OP_MEM for o in i.operands)
            if m == "bl" and imm and base < imm[-1] < end:
                out.append(f"+{off:#x}: a call into the function's own body (+{imm[-1] - base:#x})")
            elif m == "adr" and imm and base <= imm[-1] < end:
                out.append(f"+{off:#x}: the address of a place in the function's own body")
            elif m == "adrp" and imm and imm[-1] < end and imm[-1] + 0x1000 > base:
                out.append(f"+{off:#x}: adrp of a page the function's own code lies on")
            elif m.startswith(("ldr", "ldrsw")) and not mem and imm and base <= imm[-1] < end:
                out.append(f"+{off:#x}: a literal load from the function's own body")
    return out


def _size_of(mnemonic: str, reg: str) -> int:
    if reg in ("fp", "lr", "sp", "xzr"):
        return 8
    if reg in ("wsp", "wzr"):
        return 4
    if re.match(r"^(ldr|str|ldur|stur|ldar|stlr|ldxr|stxr|ldaxr|stlxr|ldtr|sttr)s?b$", mnemonic) or mnemonic in ("ldrsb", "ldursb"):
        return 1
    if re.match(r"^(ldr|str|ldur|stur|ldar|stlr|ldxr|stxr|ldaxr|stlxr|ldtr|sttr)s?h$", mnemonic) or mnemonic in ("ldrsh", "ldursh"):
        return 2
    if mnemonic in ("ldrsw", "ldursw", "ldpsw"):
        return 4
    return {"x": 8, "d": 8, "w": 4, "s": 4, "h": 2, "b": 1, "q": 16}.get(reg[:1], 16)


class _Insn:
    """One instruction of each version, checked to be the same apart from registers, with the register pairs it
    reads and writes."""

    def __init__(self, cs, a, b, relocated: bool):
        from capstone import arm64_const as c
        self.off, self.mnemonic = a.address, a.mnemonic
        if a.id != b.id or a.mnemonic != b.mnemonic:
            raise NoProof(f"+{a.address:#x}: {a.mnemonic} vs {b.mnemonic}")
        sa, sb = _abstract(a.op_str), _abstract(b.op_str)
        if relocated:  # (a field our object leaves to the linker: the caller checked what it names; a zero
            # offset prints as `[x8]`, the original's filled one as `[x8, #0x120]`)
            sa, sb = (re.sub(r"#-?0x[0-9a-f]+|#-?\d+", "#reloc", re.sub(r"\[(\w+\??)\]", r"[\1, #0]", s))
                      for s in (sa, sb))
        if sa != sb:
            raise NoProof(f"+{a.address:#x}: {a.mnemonic} operands differ beyond registers")
        if a.cc != b.cc or a.writeback != b.writeback or len(a.operands) != len(b.operands):
            raise NoProof(f"+{a.address:#x}: {a.mnemonic} differs beyond registers")
        self.uses: list = []
        self.defs: list = []
        self.mem: list = []   # (base pair, index pair or None, disp) per memory operand
        self.values: list = []  # (operand position, register name in the original, pair) of a store's sources
        self.post = None        # a post-index write-back's amount
        self.post_reg = False   # a post-index write-back by a register (`ld1 {v0.16b}, [x0], x2`): no constant
        self.regs_a: list[str] = []
        compare = a.mnemonic in COMPARES
        rmw_all = bool(ATOMIC.match(a.mnemonic))
        reads_dest = a.mnemonic in READS_DEST or (
            a.mnemonic in READS_DEST_IMM and any(o.type == c.ARM64_OP_IMM for o in a.operands)
            and a.operands and a.operands[0].type == c.ARM64_OP_REG and cs.reg_name(a.operands[0].reg)[:1] in "vqdsbh")
        self.frame_src: set = set()  # sp or x29 read as a register operand (not a memory base): a frame address
        #                              (or the frame pointer) copied, added to or stored as a value
        explicit_a, explicit_b = set(), set()
        seen_mem = False
        for k, (x, y) in enumerate(zip(a.operands, b.operands)):
            if x.type != y.type or x.shift.type != y.shift.type or x.shift.value != y.shift.value \
                    or x.ext != y.ext or x.vas != y.vas or x.vector_index != y.vector_index:
                raise NoProof(f"+{a.address:#x}: operand {k} differs beyond its register")
            if x.type == c.ARM64_OP_REG:
                na, nb = cs.reg_name(x.reg), cs.reg_name(y.reg)
                if na[:1] != nb[:1] and not (na in FIXED or nb in FIXED):
                    raise NoProof(f"+{a.address:#x}: {na} vs {nb}")
                explicit_a.add(x.reg)
                explicit_b.add(y.reg)
                if seen_mem and a.writeback:
                    self.post_reg = True
                ra, rb = _reg(na), _reg(nb)
                self.regs_a.append(na)
                if ra is None or rb is None:
                    if ra != rb:
                        raise NoProof(f"+{a.address:#x}: {na} vs {nb}")
                    continue
                access = x.access
                if compare or (a.mnemonic.startswith(("st", "stl")) and not seen_mem and access == 1):
                    role = "use"
                elif rmw_all or access in (0, 3) or x.vector_index != -1 \
                        or (k == 0 and (reads_dest or a.mnemonic.endswith("2"))):
                    role = "usedef"
                elif access == 1:
                    role = "use"
                else:
                    role = "def"
                if role in ("use", "usedef") and ra in (("sp",), ("x", 29)):
                    self.frame_src.add(ra)
                if role in ("use", "usedef"):
                    self.uses.append((ra, rb))
                if role in ("def", "usedef"):
                    self.defs.append((ra, rb))
                if a.mnemonic.startswith("st") and role == "use" and not seen_mem:
                    self.values.append((len(self.values), na, (ra, rb)))
            elif x.type == c.ARM64_OP_MEM:
                seen_mem = True
                if x.mem.disp != y.mem.disp and not relocated:
                    raise NoProof(f"+{a.address:#x}: memory offsets differ")
                pairs = []
                for ka, kb in ((x.mem.base, y.mem.base), (x.mem.index, y.mem.index)):
                    if bool(ka) != bool(kb):
                        raise NoProof(f"+{a.address:#x}: addressing differs")
                    if ka:
                        explicit_a.add(ka)
                        explicit_b.add(kb)
                        pa, pb = _reg(cs.reg_name(ka)), _reg(cs.reg_name(kb))
                        pairs.append((pa, pb))
                        self.uses.append((pa, pb))
                    else:
                        pairs.append(None)
                if a.writeback and pairs[0] is not None:
                    self.defs.append(pairs[0])
                self.mem.append((pairs[0], pairs[1], x.mem.disp, cs.reg_name(x.mem.base) if x.mem.base else None))
            elif x.type == c.ARM64_OP_IMM:
                if x.imm != y.imm and not relocated:
                    raise NoProof(f"+{a.address:#x}: immediates differ")
                if seen_mem and a.writeback:
                    self.post = x.imm
            elif x.type == c.ARM64_OP_FP:
                if x.fp != y.fp:
                    raise NoProof(f"+{a.address:#x}: constants differ")
        # Registers capstone reports beyond the operands: the flags (the same instructions set them from the
        # same values) and the link register of a call are expected; any other is not followed.
        ra_, wa_ = a.regs_access()
        rb_, wb_ = b.regs_access()
        imp_a = {cs.reg_name(r) for r in (*ra_, *wa_) if r not in explicit_a}
        imp_b = {cs.reg_name(r) for r in (*rb_, *wb_) if r not in explicit_b}
        if imp_a != imp_b:
            raise NoProof(f"+{a.address:#x}: implicit registers differ")
        for name in imp_a - {"nzcv", "xzr", "wzr", "lr", "x30", "fpcr", "fpsr"}:
            if name in ("sp", "wsp") and a.mnemonic in ("ret", "bl", "blr"):
                continue
            raise NoProof(f"+{a.address:#x}: {a.mnemonic} reads or writes {name} implicitly")
        if a.mnemonic == "ret" and not a.operands:
            self.uses.append((("x", 30), ("x", 30)))
        if (a.mnemonic.startswith(("ldr", "ldur", "ldp", "ldnp")) and len(a.operands) == 2
                and a.operands[1].type == c.ARM64_OP_IMM):
            raise NoProof(f"+{a.address:#x}: a pc-relative literal load")
        self.raw = a


class _State:
    __slots__ = ("pairs", "junk", "ent_a", "ent_b", "saved", "sp", "fp", "escaped")

    def __init__(self, pairs, junk, ent_a, ent_b, saved, sp, fp, escaped=False):
        self.pairs, self.junk, self.ent_a, self.ent_b = pairs, junk, ent_a, ent_b
        self.saved, self.sp, self.fp = saved, sp, fp
        self.escaped = escaped  # a frame address went into another register or memory on some path

    def key(self):
        return (self.pairs, self.junk, self.ent_a, self.ent_b, self.saved, self.sp, self.fp, self.escaped)

    def meet(self, other: "_State") -> "_State":
        # A slot saved differently on two paths, or holding a differing save on one path only (on the other it
        # holds whatever it held, and a restore from it gives back no entry value: review of 2026-12-01), is
        # None: any use of it fails.
        mine, theirs = dict(self.saved), dict(other.saved)
        saved = {slot: (mine.get(slot) if mine.get(slot) == theirs.get(slot) else None)
                 for slot in mine.keys() | theirs.keys()}
        return _State(self.pairs & other.pairs, self.junk & other.junk, self.ent_a & other.ent_a,
                      self.ent_b & other.ent_b, frozenset(saved.items()),
                      self.sp if self.sp == other.sp else None, self.fp if self.fp == other.fp else None,
                      self.escaped or other.escaped)


def _with_entries(pairs: set, ent_a, ent_b) -> frozenset:
    """A register holding its entry value in both versions is a pair with itself."""
    return frozenset(pairs | {(r, r) for r in ent_a & ent_b})


def _define(pairs: set, defs) -> set:
    for a, b in defs:
        pairs = {(x, y) for x, y in pairs if x != a and y != b}
    return pairs | set(defs)


def prove(orig: bytes, ours: bytes, relocated=frozenset(), results=None, args=None, call_args=None,
          base: int = 0) -> tuple[bool, str]:
    """(True, "") when `ours` is `orig` under a consistent renaming of registers (see the module's docstring), else
    (False, where and why). `relocated`: the offsets of ours's instructions whose fields a relocation fills (their
    targets checked by the caller). `results`: the registers the caller reads as the function's result (x0, x1,
    v0-v3 when None), as ("x", n) / ("v", n). `args`: the argument registers the function is given (every one when
    None); the others hold nothing the function may read. `call_args(offset)`: the argument registers the callee
    of the call (or tail call) at that offset reads, or None for every one (x0-x8, v0-v7). `base`: the original's
    address (an `adrp` names a page relative to it)."""
    try:
        return _prove(orig, ours, frozenset(relocated), results, args, call_args, base), ""
    except NoProof as e:
        return False, str(e)


def _prove(orig, ours, relocated, results, args, call_args=None, base=0) -> bool:
    if len(orig) != len(ours):
        raise NoProof("the two differ in length")
    cs, ia = _decode(orig)
    _, ib = _decode(ours)
    insns = [_Insn(cs, a, b, a.address in relocated) for a, b in zip(ia, ib)]
    for ins in insns:
        if ins.mnemonic in SYSTEM_CALLS:
            raise NoProof(f"+{ins.off:#x}: {ins.mnemonic}, a system call: what it reads and writes is not known")
        if not understood(ins.mnemonic, ins.raw.op_str):
            raise NoProof(f"+{ins.off:#x}: {ins.mnemonic}, an instruction the walk does not model")
    # (the original's references into itself; ours makes the same ones: its words that no relocation fills are
    # the original's, operand for operand, and a relocated one names the original's target, which the caller
    # checks)
    refs = self_references(orig, base)
    if refs:
        raise NoProof(f"self-reference: {refs[0]}")
    n = len(insns)
    results = list(RESULTS_ALL if results is None else results)
    junk0 = set(ENTRY_JUNK)
    if args is not None:
        junk0 |= set(ARGS) - set(args)
    start = _State(frozenset((r, r) for r in ALL), frozenset(junk0), ALL, ALL, frozenset(), 0, None)
    states: dict[int, _State] = {0: start}
    todo = [0]
    while todo:
        i = todo.pop()
        st = states[i]
        for j, out in _step(insns, i, st, n, results, relocated, call_args):
            old = states.get(j)
            new = out if old is None else old.meet(out)
            if old is None or new.key() != old.key():
                states[j] = new
                todo.append(j)
    return True


def _frame_access(ins: _Insn, st: _State):
    """(address relative to the entry sp, after write-back) of a frame access through sp or x29 with a known
    offset, else None (not through either), or "unknown"."""
    if not ins.mem:
        return None, None
    base_pair, index_pair, disp, base_name = ins.mem[0]
    if base_name not in ("sp", "x29", "fp"):
        return None, None
    delta = st.sp if base_name == "sp" else st.fp
    if delta is None or index_pair is not None:
        return "unknown", None
    if ins.post_reg:
        return delta + disp, None   # (the base after it is not known: sp or x29 becomes unknown)
    if ins.post is not None:
        return delta, delta + ins.post
    if ins.raw.writeback:
        return delta + disp, delta + disp
    return delta + disp, None


def _step(insns: list[_Insn], i: int, st: _State, n: int, results, relocated=frozenset(), call_args=None):
    """[(next index, state)] after instruction i from state `st`."""
    ins = insns[i]
    read = call_args(ins.off) if call_args is not None else None
    read = ARGS if read is None else [r for r in ARGS if r in read]
    m = ins.mnemonic
    pairs = set(st.pairs)
    junk, ent_a, ent_b = set(st.junk), set(st.ent_a), set(st.ent_b)
    saved = dict(st.saved)
    where = f"+{ins.off:#x} {m}"

    # memory: the frame's differing save slots
    addr, wb = _frame_access(ins, st)
    special = set()   # use pairs a save accounts for
    restore = {}      # def pair -> (a, b) a restore gives back
    if addr is not None and (saved or ins.values):
        if addr == "unknown":
            if saved:
                raise NoProof(f"{where}: a frame access at an unknown offset while a save differs")
        else:
            regs = [r for r in ins.regs_a]
            size = _size_of(m, regs[0]) if regs else 16
            count = 2 if m.startswith(("ldp", "stp", "ldnp", "stnp")) else 1
            if m.startswith(("ld1", "ld2", "ld3", "ld4", "st1", "st2", "st3", "st4")):
                size, count = 64, 1
            span = range(addr, addr + size * count)
            slots = [(addr + k * size, size) for k in range(count)]
            if m.startswith("st") and ins.values:
                for k, name, (a, b) in ins.values:
                    if (a, b) in pairs or k >= count:
                        continue
                    if a in CALLEE_SAVED and b in CALLEE_SAVED and a in ent_a and b in ent_b and size == 8:
                        special.add((a, b))
                        saved[slots[k]] = (a, b)
            for slot, v in list(saved.items()):
                if slot[0] < span.stop and span.start < slot[0] + slot[1]:
                    if slot in slots and m.startswith("st"):
                        k = slots.index(slot)
                        if not any(kk == k for kk, _, p in ins.values if p in special):
                            del saved[slot]  # (overwritten with one value in both)
                    elif slot in slots and m.startswith("ld") and v is not None:
                        restore[ins.defs[slots.index(slot)]] = v
                    else:
                        raise NoProof(f"{where}: an access to a frame slot that holds a differing save")

    for a, b in ins.uses:
        if (a, b) not in pairs and (a, b) not in special:
            raise NoProof(f"{where}: reads {_name(a)} where ours reads {_name(b)}, which does not hold its value")

    # a frame address escaping: copied into another register (`mov x0, sp`, `add x8, x29, #16`) or stored as a
    # value. Through it a callee, or a load not based on sp or x29, may reach a slot that holds a differing save
    # (review of 2026-12-01), so no proof while both are so. x29 holding the caller's frame pointer (its entry
    # value, in both) is no address of this frame.
    escaped = st.escaped
    src = set(ins.frame_src)
    if ("x", 29) in src and ("x", 29) in st.ent_a and ("x", 29) in st.ent_b:
        src.discard(("x", 29))
    if src and (m.startswith("st") or any(d[0] not in (("sp",), ("x", 29)) for d in ins.defs)):
        escaped = True
    if escaped and saved:
        raise NoProof(f"{where}: a frame address escapes while a frame slot holds a differing save")

    # control flow
    raw = ins.raw
    nxt = i + 1
    if m in ("bl", "blr"):
        _call_check(pairs, junk, where, read)
        pairs = {(a, b) for a, b in pairs if a in PRESERVED and b in PRESERVED}
        pairs |= {(r, r) for r in RESULTS_ALL}
        junk = (junk & PRESERVED) | (CALLER_SAVED - set(RESULTS_ALL))
        ent_a &= PRESERVED
        ent_b &= PRESERVED
        pairs = set(_with_entries(pairs, ent_a, ent_b))
        out = _State(frozenset(pairs), frozenset(junk), frozenset(ent_a), frozenset(ent_b), frozenset(saved.items()),
                     st.sp, st.fp, escaped)
        return [] if nxt >= n else [(nxt, out)]   # (a call last in the function never returns)

    # registers written
    plain = [d for d in ins.defs if d not in restore]
    pairs = _define(pairs, plain)
    for a, b in ins.defs:
        ent_a.discard(a)
        ent_b.discard(b)
        junk.discard(a)
    for (da, db), (a, b) in restore.items():
        pairs = {(x, y) for x, y in pairs if x != da and y != db}
        if da == a:
            ent_a.add(da)
        if db == b:
            ent_b.add(db)
    pairs = set(_with_entries(pairs, ent_a, ent_b))
    sp, fp = st.sp, st.fp
    defined = {a for a, _ in ins.defs}
    if ("sp",) in defined:
        sp = _new_offset(ins, "sp", st, wb)
    if ("x", 29) in defined:
        fp = _new_offset(ins, "x29", st, wb)
    out = _State(frozenset(pairs), frozenset(junk), frozenset(ent_a), frozenset(ent_b), frozenset(saved.items()),
                 sp, fp, escaped)
    if escaped and out.saved:
        raise NoProof(f"{where}: a frame slot holds a differing save after a frame address escaped")

    if m in TRAPS:
        return []
    if m == "ret":
        _return_check(out, results, where)
        return []
    if m == "br":
        raise NoProof(f"{where}: an indirect jump")
    target = None
    if m == "b" or m.startswith("b.") or m in ("cbz", "cbnz", "tbz", "tbnz"):
        from capstone import arm64_const as c
        imm = [o.imm for o in raw.operands if o.type == c.ARM64_OP_IMM]
        target = imm[-1] if imm else None
    if m == "b":
        if target is None or not 0 <= target < 4 * n or target % 4 or ins.off in relocated:
            # a tail call: the callee is given what a call is given, and returns to our caller
            _call_check(out.pairs, out.junk, where, read)
            _return_check(out, None, where, results_from_callee=True)
            return []
        return [(target // 4, out)]
    if m.startswith("b.") or m in ("cbz", "cbnz", "tbz", "tbnz"):
        if target is None or not 0 <= target < 4 * n or target % 4 or ins.off in relocated:
            raise NoProof(f"{where}: a conditional branch out of the function")
        succ = [(target // 4, out)]
        if nxt < n:
            succ.append((nxt, out))
        return succ
    if nxt >= n:
        raise NoProof(f"{where}: the code runs off the end of the function")
    return [(nxt, out)]


def _new_offset(ins: _Insn, reg: str, st: _State, wb):
    """The offset from the entry sp that sp or x29 holds after `ins` writes it, or None when not known."""
    from capstone import arm64_const as c
    raw = ins.raw
    m = ins.mnemonic
    if wb is not None and ins.mem and ins.mem[0][3] in (reg, "fp" if reg == "x29" else reg):
        return wb
    ops = raw.operands
    if m in ("add", "sub", "mov") and ops and ops[0].type == c.ARM64_OP_REG:
        names = [ins.raw.reg_name(o.reg) if o.type == c.ARM64_OP_REG else None for o in ops]
        dest = names[0]
        if (dest in ("fp", "x29") and reg == "x29") or (dest == "sp" and reg == "sp"):
            src = names[1] if len(names) > 1 else None
            base = st.sp if src == "sp" else st.fp if src in ("fp", "x29") else None
            if base is None:
                return None
            if m == "mov" and len(ops) == 2:
                return base
            if len(ops) == 3 and ops[2].type == c.ARM64_OP_IMM:
                imm = ops[2].imm << (ops[2].shift.value if ops[2].shift.type else 0)
                return base + imm if m == "add" else base - imm
    return None


def _call_check(pairs, junk, where: str, read=ARGS) -> None:
    for r in read:
        if r not in junk and (r, r) not in pairs:
            raise NoProof(f"{where}: argument register {_name(r)} does not hold the same value in both")
    for r in (("sp",), ("x", 18)):
        if (r, r) not in pairs:
            raise NoProof(f"{where}: {_name(r)} differs at a call")


def _return_check(st: _State, results, where: str, results_from_callee: bool = False) -> None:
    for r in PRESERVED:
        if (r, r) not in st.pairs and not (r in st.ent_a and r in st.ent_b):
            raise NoProof(f"{where}: {_name(r)} is not the same at the return")
    if results_from_callee:
        # (a tail call: the callee returns where x30 points)
        lr = ("x", 30)
        if (lr, lr) not in st.pairs and not (lr in st.ent_a and lr in st.ent_b):
            raise NoProof(f"{where}: x30 is not the same at a tail call")
        return
    for r in results:
        if (r, r) not in st.pairs and r not in st.junk:
            raise NoProof(f"{where}: the result in {_name(r)} differs")


def _name(r) -> str:
    return "sp" if r == ("sp",) else f"{r[0]}{r[1]}"
