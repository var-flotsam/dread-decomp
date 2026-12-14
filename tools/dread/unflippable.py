"""Branch outcomes of the original that no input can take, each proved: data/unflippable_branches.csv.

The functional tier (tools/equiv_test.py --any-kind, verdict `behaves`) and every pass of the emulator test need
full coverage of the ORIGINAL: every instruction run and every conditional branch both ways, over the inputs
compared (equiv_test.coverage_verdict). Some outcomes cannot happen on any input: a pointer loaded again from the
same field and tested for null again with nothing between, a value compared with the same constant twice. A
function with one can never pass, however it behaves. The owner's rule (2026-12-12, docs/reference.md, "Decisions
made"): such an outcome counts as covered only with a recorded proof that it cannot happen, one branch at a time,
never by pattern. This module is that proof, and the table's reader.

Coverage is measured on the original, so a row is about the original: the function's address, the address of the
conditional branch in it, the outcome that never happens ("taken" or "not taken", as the emulator records
outcomes: taken means the branch goes to its target), the argument the proof used, and a digest of the
original's bytes for the function (code_digest()). The original does not change, so the digest is a guard against
a row recorded for other bounds (another size in build/recon/<version>/main_eh_functions.json, which
asmdiff.Original.sizes reads, or another version); the proof itself is run again
by every reader, never read from the table: exempt() and the --check of tools/unflippable.py prove each row on the
code they read, and a row whose proof fails counts for nothing (and fails --check).

The proof (prove()), on the original's code alone, nothing sampled:

  graph      the function is split into basic blocks (a call does not end one) at its entry, every branch target
             and after every branch, return, tail call and trap. Refused: a function that forms an address in its
             own body (tools/dread/renaming.py self_references: it could be entered elsewhere), an indirect jump
             (`br`: its targets are not known here), an instruction tools/dread/symbolic.py does not decode (a
             system or exclusive instruction, one outside its tables), a conditional branch out of the function.
  paths      the paths that reach the branch are followed backwards, block by block, from the branch's own block.
             Each path suffix is run forward on terms (below) from its first block, every register and every byte
             of memory there unknown. A suffix whose facts decide the branch is closed: whatever came before it,
             the branch goes the way the facts say. Decided the other way, the outcome is proved impossible on
             that suffix; decided the recorded way, the proof fails. A suffix whose facts contradict each other is
             closed too: no execution follows it. Otherwise it is extended by each predecessor of its first block.
             The proof fails when a suffix reaches the function's entry block undecided (the caller's state is any
             state), a block with no predecessor (it may be entered some other way, a landing pad), more than
             MAX_BLOCKS blocks (a loop), or when more than MAX_PATHS suffixes were taken.
  loops      only when the proof above fails, it is tried once more with loops summed up (the argument then
             names `loop`, so a row says which way it was proved and every reader takes the same way): a back
             edge into a block H is an edge from a block H dominates (every way in to it passes through H, a
             way in starting at the entry or at any block the entry does not reach, a landing pad being entered
             some other way); H's loop is H and every block that reaches the source of one of its back edges without
             passing through H. A suffix that starts at H is not extended through H's back edges, but by each other
             predecessor P of H with the loop in between: [P, loop of H, H, ...]. Whatever ran between P's edge
             into H and the last arrival at H ran in H's loop (an arrival at H after P's is by a back edge, and
             what runs between two arrivals, by a back edge, is in the loop), so the summary gives every register
             any instruction of the loop may write a new unknown term (a call's: every caller-saved register, v8 to
             v15 and the flags; a flag setter's: the flags), and, when the loop has a store, a call, a barrier or an
             acquire or release access, takes memory as changed (as a call does). A register the loop never writes
             keeps its term, so a fact about it from before the loop still holds after any number of passes: the
             loop-carried facts. Zero passes is covered too, the summary being weaker than none. A cycle with no
             block dominating it (one entered in two places, or from a block the entry does not reach) is not
             summed up and fails as before. The argument names `loop` only when a suffix that settled the branch
             passed a summary.
  terms      as tools/dread/symbolic.py runs a block: a register read before the suffix writes it is a symbol of
             its own; an instruction's result is a term of its operation (its decoded form, registers abstracted)
             and its operands' terms; a 64-bit register copy gives its source's term. A load's term names the
             calls, barriers and acquire or release accesses before it on the suffix and every store since the
             last of those that may reach its bytes (two accesses miss each other only when they are the same root
             term plus constant ranges that do not meet: symbolic._may_alias). So two loads are one term only when
             nothing that could change their bytes came between. A plain `ldr`/`ldur` of a general register whose
             last such store wrote exactly its bytes (the same root, offset and size) from a general register
             reads that register's term (for 4 bytes only when the term's upper half is zero). A call makes every
             caller-saved register, v8-v15 and the flags a new unknown.
  facts      each conditional branch the suffix passes adds what its direction says, in three forms: about the
             value of a term in 32 or 64 bits ("value": cbz and cbnz, and b.<cc> after a compare or subs of a
             register with an immediate; cmn and adds with an immediate for eq and ne), as a set of unsigned
             intervals; about one bit of a term ("bit": tbz, tbnz, and b.eq or b.ne after tst or ands with a
             one-bit immediate); and about the flags a compare left ("flags": the same flags term, or the same
             two registers compared in either order, any condition: decided over the 16 NZCV values the facts
             allow). Three more sources of facts: a `mov` of an immediate or of the zero register gives its value;
             a register compared with itself (one term) sets Z and C and clears N and V; and a load or store whose
             address is a root term plus a constant (no index) and that completed was not on the null page
             (below NULL_PAGE, where the emulator faults and ends the run), so the root is not one of those values
             minus the constant (a pointer used before it is tested for null). A term written through a 32-bit
             register holds its 64-bit value in its low 32 bits, so its 32-bit and 64-bit facts are one. The
             branch is decided when a form of its condition is decided by the facts of the same form; the argument
             recorded is the set of forms used ("contradiction" for a suffix closed as impossible).
  spills     where the paths above refuse, the proof is tried once more keeping the stack across calls, when the
             function's frame never escapes (_private_frame: following every path from the entry and from every
             block the entry does not reach, no value made from sp is ever an argument or the target of a call,
             or stored anywhere, so no callee is given an address in the frame). Then a store whose address is
             sp's root term plus a constant at or above sp's own at a call (the frame the function has allocated:
             in the emulator's model a callee writes below the sp it is called with)
             is still the last store of its bytes after the call, and a load of exactly those bytes reads what it
             stored (as above, and for `stp` and `ldp` of general registers too, part by part). Such a proof's
             argument names `spill`; a proof that needs no spill is what it was.
  callees    where the paths above refuse, the proof is tried once more, with loops summed up and (where the
             frame is private) spills kept, and with what each direct callee (`bl` to an
             address) can return: the second prover's analysis (tools/dread/branch_ranges.py) of the callee's own
             code in the original, from its entry with any state, gives the values x0 may hold at each of its
             returns, at 64 and at 32 bits; their union is a fact about the call's new x0 (_returns). A callee
             that may leave some other way than its own return (a tail call, a `br` out, falling off its end),
             that the analysis refuses, or whose code is not found gives nothing. Such a proof's argument names
             `callee` when a path closed only with such a fact (the same path without them does not); a proof that
             needs none is what it was, and a refusal gives every pass's reason.

What a proof assumes: what tools/dread/symbolic.py assumes of an instruction (its operand-role table, capstone's
decoding, an instruction a function of the registers it reads and, a load, of the bytes it reads); a callee changes
no register but the caller-saved ones and the flags (AAPCS64) and returns where it was called from, or not at all;
memory changes only by the function's own stores and by its calls, barriers and acquire or release accesses (no
other thread writes it between two of those; the emulator test runs one thread), and nothing is mapped below
NULL_PAGE; the code is entered only at its entry (checked as above); and (spills) a callee writes the caller's frame
only through addresses in it that the caller gave it (in an argument register, or stored where it can read them;
tools/pcode_emu.py writes the stack only as out-parameters through x0-x8 and through stack objects whose address
escaped) and below the sp it is called with. That last is the emulator's model, not AAPCS64's: a real callee
reads, and may write, the arguments passed on the stack above that sp, which the emulator never does (it writes the
stack only through out-parameters in x0-x8). These are the emulator test's own model: what it runs, it runs under
them.
A `callee` proof also assumes that a direct call runs the code at its target in
the original (the image is read-only; no symbol is interposed) and that the second prover's assumptions hold of
that code. The emulator does not run callees (it makes their results up); for a function with such a row, the
made-up result of a call to a callee whose code bounds it is drawn from inside that bound (callee_results;
tools/pcode_emu.py Machine.call), so its runs keep to this model. Inputs stay free, and an exemption only takes a
requirement away.

Which instructions then never run (cut_instructions()): those the function's entry reaches through the graph, but
not once every recorded and proved outcome is taken out of it. equiv_test.coverage_verdict does not require them.
An instruction the graph does not reach at all (a landing pad) is still required, as before. For a function this
graph refuses (a jump table) the second prover's graph is used, which follows Clang's jump tables and refuses a
block it does not reach.

Two provers (owner, 2026-12-13: #1233 folded in "as prover 2"). The one above is the first. The second,
tools/dread/branch_ranges.py, runs forward from the function's entry over value ranges and known bits, through loops
and Clang's jump tables (read from the original's image: default_tables()), and decides a branch that every path
from the entry decides. They are independent: a row is proved when the prover its `argument` names proves it, and
every reader runs that prover alone (row_problems): `ranges` names the second; any other argument (the forms of
ARGUMENTS but `ranges`, joined by "+") names the first, which must still use exactly those forms. Re-running only
the recorded prover keeps a reader's work one proof per row and its answer the one `add` saw; when that prover stops
proving a row that the other proves, `add` records it again (a new row, so the verdicts that rest on it are judged
again). `add` tries the first prover, then the second, so a row the first proves reads as it always has.
"""

from __future__ import annotations

import csv
import hashlib
from dataclasses import dataclass, field
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
TABLE = ROOT / "data" / "unflippable_branches.csv"
FIELDS = ["function", "branch", "never", "argument", "digest"]
NEVER = ("taken", "not taken")
ARGUMENTS = ("bit", "callee", "contradiction", "flags", "loop", "spill", "value")   # the first prover's forms
# (callee: what one returns; loop: loops summed up; spill: the stack kept)
RANGES = "ranges"       # the argument of a row the second prover proved (tools/dread/branch_ranges.py), alone
VERSION = "2.1.0"       # the original whose image default_tables() reads jump tables from (tools/unflippable.py sets it)
DIGEST = "o1"           # the digest's format: sha256 of the function's address, size and the original's bytes
MAX_PATHS = 512         # path suffixes one proof takes, at most (its cost: each is run once, forward)
MAX_BLOCKS = 32         # blocks one suffix holds, at most (a loop is not unrolled past it)
ENUMERATE = 256         # a value set this small or smaller is enumerated to decide a bit
NULL_PAGE = 0x10000     # tools/pcode_emu.py's NULL_PAGE: an access below it faults and ends the run (a test checks)


class Refused(Exception):
    """The proof cannot be made; the message says where and why."""


# --- the table --------------------------------------------------------------------------------------------

@dataclass(frozen=True)
class Row:
    function: int
    branch: int
    never: str          # "taken" or "not taken"
    argument: str       # the forms the proof used, joined by "+", in ARGUMENTS order
    digest: str

    @property
    def taken(self) -> bool:
        """The emulator's outcome that never happens: (branch, True) is the branch taken."""
        return self.never == "taken"


def code_digest(code: bytes, address: int) -> str:
    """The identity of the original's code a row was proved on: its address, size and bytes (a hash, no bytes)."""
    h = hashlib.sha256(f"{address:x}:{len(code)}|".encode())
    h.update(code)
    return f"{DIGEST}:{h.hexdigest()[:32]}"


def read_table(path: Path = TABLE) -> list[Row]:
    """The rows, in file order. A malformed row raises ValueError (tools/unflippable.py --check says which)."""
    if not path.is_file():
        return []
    out = []
    with path.open(encoding="utf-8", newline="") as fh:
        reader = csv.DictReader(fh)
        try:
            if reader.fieldnames != FIELDS:
                raise ValueError(f"{path.name}: columns {reader.fieldnames}, not {FIELDS}")
            for n, r in enumerate(reader, 2):
                try:
                    out.append(Row(int(r["function"], 16), int(r["branch"], 16), r["never"], r["argument"],
                                   r["digest"]))
                except (TypeError, ValueError) as e:
                    raise ValueError(f"{path.name}:{n}: {e}") from None
        except csv.Error as e:   # (a field over the csv module's size limit, a stray NUL: malformed too)
            raise ValueError(f"{path.name}:{reader.line_num}: {e}") from None
    return out


def write_table(rows: list[Row], path: Path = TABLE) -> None:
    """The rows sorted by function and branch, one per line (LF)."""
    with path.open("w", encoding="utf-8", newline="") as fh:
        w = csv.writer(fh, lineterminator="\n")
        w.writerow(FIELDS)
        for r in sorted(rows, key=lambda r: (r.function, r.branch, r.never)):
            w.writerow([f"{r.function:#x}", f"{r.branch:#x}", r.never, r.argument, r.digest])


def row_problems(row: Row, code: bytes | None, tables=None) -> list[str]:
    """Why a row counts for nothing (empty when it counts): a malformed field, no code for the function, a digest
    that is not this code's, a branch that is not a conditional branch of it, or a proof by the prover the row
    names (its argument: RANGES the second, else the first) that fails or, the first, uses another argument than
    the row records. `code` is the original's bytes for row.function (None: not found); `tables` reads jump
    tables for the second prover (default_tables when None)."""
    where = f"{row.function:#x} {row.branch:#x} {row.never}"
    if row.never not in NEVER:
        return [f"{where}: `never` must be one of {', '.join(NEVER)}"]
    if row.argument != RANGES and (not row.argument or any(p not in ARGUMENTS for p in row.argument.split("+"))):
        return [f"{where}: `argument` must be {RANGES}, or one or more of {', '.join(ARGUMENTS)} joined by +"]
    if code is None:
        return [f"{where}: no function at {row.function:#x} in the original"]
    if row.digest != code_digest(code, row.function):
        return [f"{where}: stale: the digest is not the original's code at {row.function:#x} ({len(code)} bytes)"]
    try:
        if row.argument == RANGES:
            prove_ranges(code, row.function, row.branch, row.taken, tables)
            return []
        p = prove(code, row.function, row.branch, row.taken)
    except Refused as e:
        return [f"{where}: not proved: {e}"]
    if p.argument != row.argument:
        return [f"{where}: the proof uses {p.argument}, the row says {row.argument}"]
    return []


# --- the second prover (tools/dread/branch_ranges.py) -------------------------------------------------------

_af = None
_ranges: dict[tuple, object] = {}


def default_tables(ins: list, i: int):
    """The targets of the jump table dispatched by the br at ins[i], read from the image of the original VERSION
    (tools/abi_facts.py AbiFacts.table_targets, strict: the count from its own bounds check, every table of the
    function agreeing); None when it cannot be read. Loads the original on first use only."""
    global _af
    if _af is None:
        import abi_facts
        import asmdiff
        _af = abi_facts.AbiFacts(asmdiff.Original(VERSION), rows={})
    return _af.table_targets(ins, i, strict=True)


def ranges_decided(code: bytes, base: int, tables=None) -> dict[int, str]:
    """{branch address: the outcome no input takes ("taken" or "not taken")} by the second prover for the
    function at `base`, analysed once per code and table reader. Raises Refused (why the function is refused)."""
    from dread import branch_ranges
    tables = tables or default_tables
    key = (base, code_digest(code, base), tables)
    got = _ranges.get(key)
    if got is None:
        try:
            got = branch_ranges.analyse(code, base, tables).decided
        except branch_ranges.Refused as e:
            got = f"{RANGES}: refused: {e}"
        _ranges[key] = got
    if isinstance(got, str):
        raise Refused(got)
    return got


def prove_ranges(code: bytes, base: int, branch: int, taken: bool, tables=None) -> Proof:
    """The second prover's proof that the conditional branch at `branch` never has the outcome `taken` (as prove());
    raises Refused, saying why, when it does not show it."""
    decided = ranges_decided(code, base, tables)
    word = NEVER[0] if taken else NEVER[1]
    if decided.get(branch) != word:
        raise Refused(f"{RANGES}: {branch:#x} is not shown never {word}")
    return Proof(RANGES, 0)


@dataclass(frozen=True)
class Exemption:
    """What coverage need not show for one function: outcomes (branch, taken) and instruction addresses."""
    outcomes: frozenset = frozenset()
    instructions: frozenset = frozenset()
    key: str = ""        # a hash of the rows it rests on (empty: none)
    # (callee address, {width: ((lo, hi), ...)}): what each direct callee's own code can return (_returns), only
    # when one of the rows names `callee`; the emulator's made-up results of those calls are drawn from inside it
    # (callee_results; tools/pcode_emu.py Machine.call), so its runs keep to the model such a row was proved under
    results: tuple = ()

    def __bool__(self) -> bool:
        return bool(self.outcomes)


_cache: dict[tuple, Exemption] = {}
_rows: dict[int, list[Row]] | None = None


def rows_by_function(path: Path = TABLE) -> dict[int, list[Row]]:
    """The table's rows by function, read once (a malformed table counts for nothing here: --check reports it)."""
    global _rows
    if _rows is None:
        try:
            table = read_table(path)
        except (ValueError, csv.Error):   # (csv.Error: e.g. a field over the csv module's size limit)
            table = []
        _rows = {}
        for r in table:
            _rows.setdefault(r.function, []).append(r)
    return _rows


def rows_key(rows: list[Row]) -> str:
    """The hash equiv_test.py notes in a verdict that rests on these rows (unflippable --check reads it back)."""
    text = "|".join(f"{r.branch:x}:{r.never}:{r.digest}" for r in sorted(rows, key=lambda r: (r.branch, r.never)))
    return hashlib.sha256(text.encode()).hexdigest()[:8]


def exempt(address: int, code: bytes, rows: list[Row] | None = None, tables=None) -> Exemption:
    """The outcomes and instructions of the original function at `address` (its bytes: `code`) that coverage need
    not show: those of its rows (data/unflippable_branches.csv unless `rows` is given) whose digest is this code's
    and whose proof holds on it now, and the instructions only those outcomes lead to (cut_instructions; the
    second prover's graph when the first's refuses the function). Each proof is run here, not read from the table.
    Empty for a function with no such row. `tables`: as row_problems."""
    if rows is None:
        rows = rows_by_function().get(address, [])
    if not rows:
        return Exemption()
    ck = (address, code_digest(code, address), tuple(sorted((r.branch, r.never, r.argument, r.digest) for r in rows)),
          tables)
    got = _cache.get(ck)
    if got is None:
        good = [r for r in rows if r.function == address and not row_problems(r, code, tables)]
        outcomes = frozenset((r.branch, r.taken) for r in good)
        cut = frozenset()
        if outcomes:
            try:
                cut = cut_instructions(code, address, outcomes)
            except Refused:
                from dread import branch_ranges
                try:
                    cut = branch_ranges.cut_instructions(code, address, outcomes, tables or default_tables)
                except branch_ranges.Refused:
                    cut = frozenset()
        results = ()
        if any("callee" in r.argument.split("+") for r in good):
            results = _callee_results(code, address)
        got = _cache[ck] = Exemption(outcomes, cut, rows_key(good) if good else "", results)
    return got


def callee_results(address: int, code: bytes, rows: list[Row] | None = None, tables=None) -> dict[int, dict]:
    """{callee address: {width: [(lo, hi), ...]}}: what the direct callees of the original function at `address`
    (its bytes: `code`) can return, by their own code (_returns), when a row of it whose proof holds names
    `callee` (exempt()); {} otherwise, so that every other function's runs are what they were. The emulator test
    draws the made-up result of a call to one of them from inside this (tools/equiv_test.py callee_bounds)."""
    return {t: {w: list(rs) for w, rs in b} for t, b in exempt(address, code, rows, tables).results}


def _callee_results(code: bytes, address: int) -> tuple:
    try:
        g = _graph(code, address)
    except Refused:
        return ()
    out = []
    for t in sorted({op.target for op in g.ops if op.kind == "call" and op.target is not None}):
        got = _returns(t, callee_code)
        if got:
            out.append((t, tuple((w, tuple(got[w])) for w in sorted(got))))
    return tuple(out)


# --- the graph --------------------------------------------------------------------------------------------

@dataclass
class _Graph:
    ops: list                   # symbolic._Op per instruction
    insns: list                 # capstone instruction per instruction (immediates, operand names)
    base: int
    starts: list[int]           # block starts (instruction indexes), sorted
    end: dict[int, int]         # block start -> one past its last instruction
    succ: dict[int, list[int]]  # block start -> successor starts (cbranch: [target, fall-through])
    preds: dict[int, list[int]] = field(default_factory=dict)

    def block_of(self, k: int) -> int:
        """The start of the block holding instruction k."""
        best = 0
        for s in self.starts:
            if s > k:
                break
            best = s
        return best


def _graph(code: bytes, base: int) -> _Graph:
    from dread import renaming, symbolic
    n = len(code) // 4
    for k in range(n):
        w = int.from_bytes(code[4 * k:4 * k + 4], "little")
        if w & 0xFFFFFC1F == 0xD61F0000:   # br xN
            raise Refused(f"indirect jump: +{4 * k:#x}: its targets are not known here")
    refs = renaming.self_references(code, base)
    if refs:
        raise Refused(f"self-reference: {refs[0]}")
    try:
        ops = symbolic._decode(code, base)
    except renaming.NoProof as e:
        raise Refused(str(e)) from None
    import capstone
    cs = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_ARM)
    cs.detail = True
    insns = []
    for k in range(n):
        got = list(cs.disasm(code[4 * k:4 * k + 4], base + 4 * k))
        insns.append(got[0])
    n = len(ops)
    leaders = {0}
    for k, op in enumerate(ops):
        if op.kind in ("goto", "cbranch"):
            leaders.add((op.target - base) // 4)
        if op.kind in ("goto", "cbranch", "ret", "tail", "trap"):
            leaders.add(k + 1)
    starts = sorted(x for x in leaders if x < n)
    end, succ = {}, {}
    for j, s in enumerate(starts):
        e = starts[j + 1] if j + 1 < len(starts) else n
        end[s] = e
        last = ops[e - 1]
        if last.kind == "goto":
            succ[s] = [(last.target - base) // 4]
        elif last.kind == "cbranch":
            if e >= n:
                raise Refused("branch: the code runs off the end of the function")
            succ[s] = [(last.target - base) // 4, e]
        elif last.kind in ("ret", "tail", "trap"):
            succ[s] = []
        elif last.kind == "call" and e >= n:
            succ[s] = []   # (a call last in the function never returns)
        elif e >= n:
            raise Refused("branch: the code runs off the end of the function")
        else:
            succ[s] = [e]
    g = _Graph(ops, insns, base, starts, end, succ)
    g.preds = {s: [] for s in starts}
    for s in starts:
        for t in dict.fromkeys(succ[s]):
            g.preds[t].append(s)
    return g


def _reach(g: _Graph, cut: frozenset = frozenset()) -> set[int]:
    """The blocks the entry reaches, without the edges `cut` names: (branch address, taken)."""
    seen, todo = {0}, [0]
    while todo:
        s = todo.pop()
        e = g.end[s]
        nxt = list(g.succ[s])
        last = g.ops[e - 1]
        if last.kind == "cbranch" and len(nxt) == 2 and nxt[0] != nxt[1]:
            at = g.base + 4 * (e - 1)
            nxt = [t for t, taken in zip(nxt, (True, False)) if (at, taken) not in cut]
        for t in nxt:
            if t not in seen:
                seen.add(t)
                todo.append(t)
    return seen


def cut_instructions(code: bytes, base: int, outcomes) -> frozenset[int]:
    """The addresses of the instructions the entry reaches through the graph, but not once the edges of
    `outcomes` ((branch address, taken) pairs, each proved impossible) are taken out: they never run."""
    g = _graph(code, base)
    full, cut = _reach(g), _reach(g, frozenset(outcomes))
    return frozenset(base + 4 * k for s in full - cut for k in range(s, g.end[s]))


@dataclass(frozen=True)
class _Loop:
    """One loop header's summary (the module's docstring, "loops")."""
    back: frozenset     # the header's predecessors by a back edge (blocks it dominates)
    writes: frozenset   # every location an instruction of the loop may write
    memory: bool        # whether the loop may change memory (a store, call, barrier, acquire or release)


def _roots(g: _Graph) -> list[int]:
    """Where a way in to the function's blocks may start: the entry, and every block the entry does not reach (a
    landing pad, code entered through a pointer in data), which may be entered some other way with any state."""
    seen = _reach(g)
    return [0] + [s for s in g.starts if s not in seen]


def _dominators(g: _Graph) -> dict[int, int]:
    """{block: its immediate dominator} (Cooper, Harvey and Kennedy's iteration), every way in starting at one of
    _roots(); a root's is -1 (the roots' common start), so a loop that a root jumps into has no header that
    dominates it. _dominance() reads it."""
    roots = _roots(g)
    post, done = [], set()
    for r in roots:
        if r in done:
            continue
        done.add(r)
        stack = [(r, iter(g.succ[r]))]
        while stack:
            s, it = stack[-1]
            for t in it:
                if t not in done:
                    done.add(t)
                    stack.append((t, iter(g.succ[t])))
                    break
            else:
                stack.pop()
                post.append(s)
    order = {s: i for i, s in enumerate(post)}   # (postorder: a dominator comes later)
    order[-1] = len(post)
    idom = {-1: -1}
    for r in roots:
        idom[r] = -1

    def meet(a, b):
        while a != b:
            while order[a] < order[b]:
                a = idom[a]
            while order[b] < order[a]:
                b = idom[b]
        return a
    changed = True
    while changed:
        changed = False
        for s in reversed(post):
            if s in roots:
                continue
            new = None
            for p in g.preds[s]:
                if p in idom:
                    new = p if new is None else meet(p, new)
            if new is not None and idom.get(s) != new:
                idom[s], changed = new, True
    return idom


def _dominance(idom: dict[int, int]):
    """dominates(h, s): whether every way in to block s passes through block h (_dominators), by the dominator
    tree's numbering (h dominates s when s's interval lies within h's)."""
    kids: dict[int, list[int]] = {}
    for s, d in idom.items():
        if s != -1:
            kids.setdefault(d, []).append(s)
    first, last, n = {}, {}, 0
    stack = [(-1, False)]
    while stack:
        s, closing = stack.pop()
        if closing:
            last[s] = n
            continue
        first[s] = n
        n += 1
        stack.append((s, True))
        stack.extend((k, False) for k in kids.get(s, ()))

    def dominates(h: int, s: int) -> bool:
        return h in first and s in first and first[h] <= first[s] and last[s] <= last[h]
    return dominates


_loops_of: dict[tuple, dict] = {}


def _loops(g: _Graph) -> dict[int, _Loop]:
    """{header: its loop's summary} of every block with a back edge into it (the module's docstring, "loops").
    Kept per function (its address and code); a graph with no edge back to an earlier block has no cycle, so none."""
    key = (g.base, hashlib.sha256(b"".join(i.bytes for i in g.insns)).hexdigest())
    if key not in _loops_of:
        if len(_loops_of) > 64:
            _loops_of.clear()
        has_cycle = any(t <= s for s in g.starts for t in g.succ[s])
        _loops_of[key] = _find_loops(g) if has_cycle else {}
    return _loops_of[key]


def _find_loops(g: _Graph) -> dict[int, _Loop]:
    from dread import symbolic
    dominates = _dominance(_dominators(g))
    out = {}
    for h in g.starts:
        back = frozenset(p for p in g.preds[h] if dominates(h, p))
        if not back:
            continue
        body, todo = {h}, list(back)
        while todo:
            s = todo.pop()
            if s not in body:
                body.add(s)
                todo.extend(g.preds[s])
        writes: set = set()
        memory = False
        for s in body:
            for k in range(s, g.end[s]):
                op = g.ops[k]
                writes.update(d for d in op.defs if d is not None)
                if op.wflags:
                    writes.add(symbolic.FLAGS)
                if op.kind in ("call", "tail"):
                    writes.update(symbolic.CALLER_SAVED)
                    writes.update(symbolic.VECTOR_SAVED)
                    writes.add(symbolic.FLAGS)
                if op.kind in ("store", "release", "acquire", "call", "tail", "barrier"):
                    memory = True
        out[h] = _Loop(back, frozenset(writes), memory)
    return out


# --- facts ------------------------------------------------------------------------------------------------

def _holds(cc: str, nzcv: int) -> bool:
    n, z, c, v = (nzcv >> 3) & 1, (nzcv >> 2) & 1, (nzcv >> 1) & 1, nzcv & 1
    return {"eq": z, "ne": not z, "hs": c, "lo": not c, "mi": n, "pl": not n, "vs": v, "vc": not v,
            "hi": c and not z, "ls": not (c and not z), "ge": n == v, "lt": n != v,
            "gt": not z and n == v, "le": not (not z and n == v)}[cc]


def _norm(ivs: list[tuple[int, int]]) -> list[tuple[int, int]]:
    out: list[list[int]] = []
    for lo, hi in sorted(x for x in ivs if x[0] <= x[1]):
        if out and lo <= out[-1][1] + 1:
            out[-1][1] = max(out[-1][1], hi)
        else:
            out.append([lo, hi])
    return [tuple(x) for x in out]


def _meet(a: list, b: list) -> list:
    out = []
    for lo, hi in a:
        for lo2, hi2 in b:
            if max(lo, lo2) <= min(hi, hi2):
                out.append((max(lo, lo2), min(hi, hi2)))
    return _norm(out)


def _complement(a: list, width: int) -> list:
    out, at = [], 0
    for lo, hi in _norm(a):
        if lo > at:
            out.append((at, lo - 1))
        at = hi + 1
    if at <= (1 << width) - 1:
        out.append((at, (1 << width) - 1))
    return out


def _signed(lo: int, hi: int, width: int) -> list:
    """A signed interval as unsigned intervals of `width` bits."""
    top = 1 << width
    out = []
    if lo < 0:
        out.append((top + lo, top + min(hi, -1)))
    if hi >= 0:
        out.append((max(lo, 0), hi))
    return _norm(out)


def _region(cc: str, k: int, width: int) -> list | None:
    """The unsigned values x (of `width` bits) for which `cmp x, #k` then b.<cc> is taken, or None (mi, pl, vs,
    vc: not a relation of x and k alone)."""
    top = (1 << width) - 1
    half = 1 << (width - 1)
    s = k - (1 << width) if k >= half else k
    table = {"eq": [(k, k)], "ne": _complement([(k, k)], width), "hi": [(k + 1, top)], "hs": [(k, top)],
             "lo": [(0, k - 1)], "ls": [(0, k)], "gt": _signed(s + 1, half - 1, width),
             "ge": _signed(s, half - 1, width), "lt": _signed(-half, s - 1, width), "le": _signed(-half, s, width)}
    got = table.get(cc)
    return None if got is None else _norm(got)


@dataclass
class _Facts:
    values: dict = field(default_factory=dict)   # (width, term) -> allowed unsigned intervals
    bits: dict = field(default_factory=dict)     # (term, bit) -> 0 or 1
    flags: dict = field(default_factory=dict)    # flags key -> NZCV values allowed (a set of 0..15)
    impossible: bool = False

    def allowed(self, key) -> list:
        return self.values.get(key, [(0, (1 << key[0]) - 1)])

    def add(self, view, holds: bool) -> None:
        form = view[0]
        if form == "value":
            _, key, region = view
            have = self.allowed(key)
            new = _meet(have, region if holds else _complement(region, key[0]))
            self.values[key] = new
            if not new:
                self.impossible = True
        elif form == "bit":
            _, key = view
            want = 0 if holds else 1
            if self.bits.get(key, want) != want:
                self.impossible = True
            self.bits[key] = want
        else:
            _, key, cc = view
            have = self.flags.get(key, set(range(16)))
            new = {x for x in have if _holds(cc, x) == holds}
            self.flags[key] = new
            if not new:
                self.impossible = True

    def decide(self, view) -> bool | None:
        """Whether the view's condition holds, by the facts of its form; None when they do not decide it."""
        form = view[0]
        if form == "value":
            _, key, region = view
            have = self.allowed(key)
            if not _meet(have, region):
                return False
            if not _meet(have, _complement(region, key[0])):
                return True
            return None
        if form == "bit":
            _, (term, bit) = view
            if (term, bit) in self.bits:
                return self.bits[(term, bit)] == 0
            # (a value set small enough to list: every value agrees on the bit)
            for width in (32, 64):
                if bit >= width or (width, term) not in self.values:
                    continue
                ivs = self.values[(width, term)]
                if sum(hi - lo + 1 for lo, hi in ivs) <= ENUMERATE:
                    got = {(x >> bit) & 1 for lo, hi in ivs for x in range(lo, hi + 1)}
                    if len(got) == 1:
                        return got.pop() == 0
            return None
        _, key, cc = view
        have = self.flags.get(key)
        if have is None:
            return None
        got = {_holds(cc, x) for x in have}
        return got.pop() if len(got) == 1 else None


# --- the run of one path suffix ---------------------------------------------------------------------------

@dataclass
class Proof:
    argument: str
    paths: int


class _Run:
    """One path suffix run forward on terms (the module's docstring, "terms")."""

    def __init__(self, g: _Graph, ids: dict, spill: bool = False, callees=None):
        self.g = g
        self.ids = ids            # shared across suffixes of one proof: the same key is the same term
        self.spill = spill        # keep the frame's stores across calls (the module's docstring, "spills")
        self.callees = callees    # a callee's code by its address, or None: what it returns is not used
        self.regs: dict = {}
        self.aff: dict = {}
        self.zext: set = set()    # terms written through a 32-bit register: the upper half is zero
        self.flaginfo: dict = {}  # flags term -> views a b.<cc> on it may read
        self.seg = 0              # calls, barriers and acquire or release accesses so far
        self.stores: list = []    # (position, access) since the last of those
        self.pos = 0
        self.facts = _Facts()

    def t(self, *key) -> int:
        i = self.ids.get(key)
        if i is None:
            i = self.ids[key] = len(self.ids)
        return i

    def reg(self, loc) -> int:
        if loc not in self.regs:
            self.regs[loc] = self.t("in", loc)
        return self.regs[loc]

    def _aff(self, term: int) -> tuple[int, int]:
        return self.aff.get(term, (term, 0))

    def _access(self, op) -> tuple:
        base_loc, index_loc, disp, ikey, size, _ = op.access
        root, c = self._aff(self.reg(base_loc))
        idx = self.reg(index_loc) if index_loc is not None else None
        return ((root, idx, ikey if idx is not None else None), c + disp, size, root, c)

    def value_key(self, width: int, term: int):
        """The key of a term's value facts: a term written through a 32-bit register is one value in both widths."""
        return (32, term) if width == 64 and term in self.zext else (width, term)

    def value_view(self, width: int, term: int, region: list):
        key = self.value_key(width, term)
        if key[0] != width:   # (a 64-bit test of a value whose upper half is zero: its low 32 bits)
            region = _meet(region, [(0, (1 << 32) - 1)])
        return ("value", key, region)

    def step(self, k: int) -> None:
        """Run instruction k (not a conditional branch: see views())."""
        from dread import symbolic
        op = self.g.ops[k]
        self.pos += 1
        if op.kind in ("skip", "goto", "ret", "trap", "cbranch"):
            return
        uses = before = tuple(self.reg(u) for u in op.uses)
        if op.copy:
            self.regs[op.defs[0]] = uses[0]
            return
        if op.commute:
            uses = tuple(sorted(uses))
        fl = self.reg(symbolic.FLAGS) if op.rflags else None
        acc = self._access(op) if op.access is not None else None
        if op.kind in ("call", "tail"):
            self.seg, self.stores = self.seg + 1, self._kept() if self.spill else []
            for loc in symbolic.CALLER_SAVED:
                self.regs[loc] = self.t("call", self.pos, loc)
            for loc in symbolic.VECTOR_SAVED:
                self.regs[loc] = self.t("call", self.pos, loc)   # (only their low halves survive: unknown)
            self.regs[symbolic.FLAGS] = self.t("call", self.pos, "flags")
            got = _returns(op.target, self.callees) if op.kind == "call" and self.callees is not None else None
            if got is not None:   # (what the callee's own code can return: the module's docstring, "callees")
                x0 = self.regs[("x", 0)]
                for width, region in got.items():
                    self.facts.add(self.value_view(width, x0, region), True)
            return
        if op.kind == "barrier":
            self.seg, self.stores = self.seg + 1, []
            return
        insn = self.g.insns[k]
        if acc is not None and op.access[1] is None:
            # (an access that completed: its address is not on the null page, where the emulator faults and the
            # run ends; so its base is not one of the NULL_PAGE values below minus the offset)
            lo, hi = (NULL_PAGE - acc[1]) % (1 << 64), (-1 - acc[1]) % (1 << 64)
            region = [(lo, hi)] if lo <= hi else [(lo, (1 << 64) - 1), (0, hi)]
            self.facts.add(self.value_view(64, acc[3], region), True)
        if op.kind in ("load", "acquire"):
            hits = [(p, a, v) for p, a, v in self.stores if symbolic._may_alias(acc, a)]
            got = self._forwarded(op, insn, acc, hits[-1]) if hits and op.kind == "load" else None
            if got is not None:   # (the bytes a store left, read back whole: the stored value)
                for d, term in zip(op.defs, got):
                    self.regs[d] = term
                return
            term = self.t("i", op.sig, uses, fl, ("mem", self.seg, tuple(p for p, _, _ in hits)))
            if op.kind == "acquire":
                self.seg, self.stores = self.seg + 1, []
        elif op.kind in ("store", "release"):
            term = self.t("store", self.pos)
            if op.kind == "release":
                self.seg, self.stores = self.seg + 1, []
            else:
                self.stores.append((self.pos, acc, self._stored(insn, dict(zip(op.uses, before)))))
        else:
            term = self.t("i", op.sig, uses, fl)
        wide = self._dest_widths(insn)
        for d_k, d in enumerate(op.defs):
            if d is not None:
                self.regs[d] = v = self.t("d", term, d_k)
                if wide.get(d) == "w":
                    self.zext.add(v)
        if op.affine is not None:
            root, c = self._aff(uses[0])
            self.aff[self.regs[op.defs[0]]] = (root, c + op.affine)
        if acc is not None and op.access[5] is not None:
            self.aff[self.regs[op.defs[-1]]] = (acc[3], acc[4] + op.access[5])
        constant = self._constant(insn)
        if constant is not None and op.defs and op.defs[0] is not None:
            width, value = constant
            self.facts.add(self.value_view(width, self.regs[op.defs[0]], [(value, value)]), True)
        if op.wflags:
            flags = self.regs[symbolic.FLAGS] = self.t("d", term, "flags")
            info = self.flaginfo[flags] = self._compare(op, insn, dict(zip(op.uses, before)))
            if any(x[0] == "rel" and x[2] == x[3] for x in info):
                # (a register compared with itself, the same term: equal, so Z and C set, N and V clear)
                self.facts.flags[("f", flags)] = self.facts.flags.get(("f", flags), set(range(16))) & {0b0110}

    def _kept(self) -> list:
        """The stores a call leaves (spills): every store, in order, still a store that may reach its bytes, but
        only one into the frame at or above sp keeps its value (to be read back); _private_frame holds."""
        root, c = self._aff(self.reg(("sp",)))
        return [(p, a, v if a[0] == (root, None, None) and a[1] >= c else None) for p, a, v in self.stores]

    @staticmethod
    def _constant(insn) -> tuple[int, int] | None:
        """(width, value) of a `mov` of an immediate or of the zero register into a general register."""
        from capstone import arm64_const as c
        ops = insn.operands
        if insn.mnemonic != "mov" or len(ops) != 2 or ops[0].type != c.ARM64_OP_REG:
            return None
        name = insn.reg_name(ops[0].reg)
        if name[:1] not in "wx" or name in ("wzr", "xzr", "wsp"):
            return None
        width = 32 if name[0] == "w" else 64
        if ops[1].type == c.ARM64_OP_IMM:
            return width, ops[1].imm & ((1 << width) - 1)
        if ops[1].type == c.ARM64_OP_REG and insn.reg_name(ops[1].reg) in ("wzr", "xzr"):
            return width, 0
        return None

    def _stored(self, insn, before: dict):
        """The parts ((offset from the access, size, term), ...) of the values a plain `str`/`stur` of a general
        register stores (spills: and an `stp` of two), or None."""
        from capstone import arm64_const as c
        from dread import renaming
        ops = insn.operands
        pair = insn.mnemonic == "stp" and self.spill
        if insn.mnemonic not in ("str", "stur") and not pair or len(ops) != 2 + pair \
                or any(o.type != c.ARM64_OP_REG for o in ops[:-1]) or ops[-1].type != c.ARM64_OP_MEM \
                or insn.writeback:
            return None
        parts = []
        for j, o in enumerate(ops[:-1]):
            name = insn.reg_name(o.reg)
            size = 4 if name[:1] == "w" else 8
            if name in ("wzr", "xzr"):
                zero = self.t("zero")
                self.zext.add(zero)
                self.facts.add(("value", (32, zero), [(0, 0)]), True)
                parts.append((j * size, size, zero))
                continue
            loc = renaming._reg(name)
            if name[:1] not in "wx" or loc not in before:
                return None
            parts.append((j * size, size, before[loc]))
        return tuple(parts)

    def _forwarded(self, op, insn, acc, last) -> list | None:
        """The terms a plain `ldr`/`ldur` of a general register (spills: and an `ldp` of two) reads when the last
        store that may reach its bytes wrote each of them exactly (the same root term, with no index, offset and
        size) from a general register: the stored term itself, for 8 bytes, or for 4 bytes when that term's upper
        half is zero (it was written through a 32-bit register), so the value is the same whole. Else None (the
        load is a term of its own). The last store wrote every byte of a part it holds, so nothing came between."""
        from capstone import arm64_const as c
        ops = insn.operands
        _, at, value = last
        pair = insn.mnemonic == "ldp" and self.spill
        if insn.mnemonic not in ("ldr", "ldur") and not pair or len(ops) != 2 + pair \
                or any(o.type != c.ARM64_OP_REG for o in ops[:-1]) or insn.writeback or value is None \
                or len(op.defs) != 1 + pair or at[0] != acc[0]:
            return None
        parts = {(at[1] + off, size): term for off, size, term in value}
        got = []
        for j, o in enumerate(ops[:-1]):
            name = insn.reg_name(o.reg)
            size = 4 if name[:1] == "w" else 8 if name[:1] == "x" else None
            term = parts.get((acc[1] + j * (size or 0), size))
            if size is None or term is None or size == 4 and term not in self.zext:
                return None
            got.append(term)
        return got

    @staticmethod
    def _dest_widths(insn) -> dict:
        """{register location: its width letter} of the register operands an instruction names."""
        from capstone import arm64_const as c
        from dread import renaming
        out = {}
        for o in insn.operands:
            if o.type == c.ARM64_OP_REG:
                name = insn.reg_name(o.reg)
                try:
                    loc = renaming._reg(name)
                except renaming.NoProof:
                    continue
                if loc is not None:
                    out.setdefault(loc, name[:1])
        return out

    def _compare(self, op, insn, before: dict) -> list:
        """What a b.<cc> on the flags this instruction set may read, besides the flags term itself: ("imm", how,
        width, term, k) for a compare-like instruction of one plain register and an immediate (how: "sub" for cmp
        and subs, "add" for cmn and adds, "and" for tst and ands), ("rel", form, u, w) for a compare of two plain
        registers of one width (tools/dread/symbolic.py's op.compare). `before`: the terms of the registers the
        instruction read, as they were before it (a subs may write its own source)."""
        from capstone import arm64_const as c
        from dread import renaming
        m = insn.mnemonic
        ops = insn.operands
        regs = [o for o in ops if o.type == c.ARM64_OP_REG]
        imms = [o for o in ops if o.type == c.ARM64_OP_IMM]
        out = []
        compare_like = {"cmp": "sub", "subs": "sub", "cmn": "add", "adds": "add", "tst": "and", "ands": "and"}
        how = compare_like.get(m)
        if how is None:
            return out
        src = regs[-1] if imms or len(regs) < 2 else regs[-2]
        if imms and len(imms) == 1 and regs and not src.shift.type and src.ext == 0:
            name = insn.reg_name(src.reg)
            width = 32 if name.startswith("w") else 64
            loc = renaming._reg(name)
            if loc is None or loc not in before:
                return out
            o = imms[0]
            k = o.imm << (o.shift.value if o.shift.type else 0)
            k &= (1 << width) - 1
            out.append(("imm", how, width, before[loc], k))
        elif op.compare == "int" and len(op.uses) == 2:
            out.append(("rel", op.sig, before[op.uses[0]], before[op.uses[1]]))
        return out

    def summary(self, loop: _Loop) -> None:
        """Any number of passes of a loop (the module's docstring, "loops"): what it may write is a new unknown."""
        self.pos += 1
        for loc in sorted(loop.writes, key=str):
            self.regs[loc] = self.t("loop", self.pos, loc)
        if loop.memory:
            self.seg, self.stores = self.seg + 1, []

    def views(self, k: int) -> list[tuple]:
        """The forms of the condition of the conditional branch k, each (view, holds means taken)."""
        from dread import symbolic
        op = self.g.ops[k]
        self.pos += 1
        uses = tuple(self.reg(u) for u in op.uses)
        kind = op.cond[0]
        if kind == "cbz":
            width = 32 if op.cond[1] == "w" else 64
            return [(self.value_view(width, uses[0], [(0, 0)]), op.cond[2])]
        if kind == "tbz":
            return [(("bit", (uses[0], op.cond[1][1])), op.cond[2])]
        cc = symbolic.ALIASES.get(op.cond[1], op.cond[1])
        fl = self.reg(symbolic.FLAGS)
        out = [(("flags", ("f", fl), cc), True)]
        for info in self.flaginfo.get(fl, ()):
            if info[0] == "rel":
                _, sig, u, w = info
                c2 = cc
                if u > w:
                    u, w, c2 = w, u, symbolic.SWAP.get(cc)
                if c2 is not None:
                    out.append((("flags", ("rel", sig, u, w), c2), True))
                continue
            _, how, width, term, kk = info
            if how == "sub":
                region = _region(cc, kk, width)
                if region is not None:
                    out.append((self.value_view(width, term, region), True))
            elif how == "add" and cc in ("eq", "ne"):
                point = (-kk) & ((1 << width) - 1)
                out.append((self.value_view(width, term, [(point, point)]), cc == "eq"))
            elif how == "and" and cc in ("eq", "ne") and kk and kk & (kk - 1) == 0:
                out.append((("bit", (term, kk.bit_length() - 1)), cc == "eq"))
        return out


def _suffix(g: _Graph, path: list, branch_k: int, ids: dict, loops: dict | None = None, spill: bool = False,
            callees=None) -> tuple[str, bool | None, set]:
    """Run the suffix `path` (block starts, the last one holding the branch as its last instruction; ("loop", H)
    between a block and H: any number of passes of H's loop, `loops[H]`), with the frame's stores kept across calls
    or not (`spill`), and with what the callees return when `callees` (their code by address) is given. Returns
    ("impossible", None, forms) when its facts contradict each other, ("decided", taken, forms) when they decide the
    branch, ("open", None, set()) otherwise."""
    run = _Run(g, ids, spill, callees)
    for j, s in enumerate(path):
        if isinstance(s, tuple):
            run.summary(loops[s[1]])
            continue
        last = j == len(path) - 1
        stop = branch_k if last else g.end[s] - 1
        for k in range(s, stop):
            run.step(k)
        op = g.ops[stop]
        if last:
            break
        if op.kind != "cbranch":
            run.step(stop)
            continue
        target, fall = g.succ[s]
        nxt = next(x for x in path[j + 1:] if not isinstance(x, tuple))
        views = run.views(stop)
        if target == fall:
            continue
        taken = nxt == target
        for view, holds_taken in views:
            run.facts.add(view, taken == holds_taken)
        if run.facts.impossible:
            return "impossible", None, {"contradiction"}
    got = None
    forms = set()
    for view, holds_taken in run.views(branch_k):
        d = run.facts.decide(view)
        if d is None:
            continue
        taken = d == holds_taken
        if got is not None and got != taken:
            return "impossible", None, {"contradiction"}
        got = taken
        forms.add(view[0])
    if got is None:
        return "open", None, set()
    return "decided", got, forms


def prove(code: bytes, base: int, branch: int, taken: bool, callees=None) -> Proof:
    """A proof that the conditional branch at `branch` of the original function at `base` (its bytes: `code`) is
    never taken (`taken` True) or never falls through (`taken` False), by the rules in the module's docstring.
    Raises Refused, saying why (each pass's reason), when it cannot be shown. The paths are tried first as they
    always were. Only where they refuse are the extensions tried, each pass adding to the one before it: with the
    function's loops summed up (when it has any, "loops"), then with the frame kept across calls as well (when the
    frame is private, "spills"), then with what its callees can return as well (when it calls an address,
    "callees"; their code read by `callees`: callee_code when None). So a proof an earlier pass gives is the one it
    always was."""
    g = _graph(code, base)
    k = (branch - base) // 4
    if not (0 <= k < len(g.ops)) or (branch - base) % 4 or g.ops[k].kind != "cbranch":
        raise Refused(f"{branch:#x} is not a conditional branch of the function at {base:#x}")
    if (g.ops[k].target - base) // 4 == k + 1:
        raise Refused(f"{branch:#x}: both of its outcomes go to the next instruction")
    try:
        return _prove(g, k, taken, None, False)
    except Refused as e:
        reasons = [str(e)]
    # (then each extension, adding to those before it, so a proof the earlier ones make is the one they always
    # made: loops summed up, then with the frame's stores kept across calls as well, then with callee results too)
    loops = _loops(g) or None
    private = _private_frame(g)
    passes = ([(loops, False, None, "with loops summed up")] if loops else []) + \
        ([(loops, True, None, "with spills kept")] if private else [])
    if any(op.kind == "call" and op.target is not None for op in g.ops):
        passes.append((loops, private, callees or callee_code, "with callee results"))
    if not passes:
        raise Refused(reasons[0])
    for lp, spill, cc, what in passes:
        try:
            return _prove(g, k, taken, lp, spill, cc)
        except Refused as e:
            reasons.append(f"{what}: {e}")
    raise Refused("; ".join(reasons))


def _prove(g: _Graph, k: int, taken: bool, loops: dict | None, spill: bool = False, callees=None) -> Proof:
    """prove() on the graph, for the conditional branch k; with `loops` (_loops), loops summed up; with `spill`,
    the frame's stores kept across calls; with `callees` (their code by address), what the callees return."""
    base = g.base
    branch = base + 4 * k
    blk = g.block_of(k)
    ids: dict = {}
    todo = [[blk]]
    taken_n = 0
    forms: set = set()
    summed = False   # (whether a path that settled it passed a loop's summary)
    word = "taken" if taken else "not taken"
    while todo:
        path = todo.pop()
        taken_n += 1
        if taken_n > MAX_PATHS:
            raise Refused(f"more than {MAX_PATHS} paths to {branch:#x}")
        state, got, used = _suffix(g, path, k, ids, loops, spill, callees)
        if state == "impossible" or (state == "decided" and got != taken):
            forms |= used
            summed = summed or any(isinstance(x, tuple) for x in path)
            if spill and "spill" not in forms and _suffix(g, path, k, {}, loops, False, callees)[:2] != (state, got):
                forms.add("spill")   # (the suffix closed only with the frame kept: a kept store was used)
            if callees is not None and "callee" not in forms \
                    and _suffix(g, path, k, {}, loops, spill, None)[:2] != (state, got):
                forms.add("callee")   # (the suffix closed only with what a callee returns: the bound was used)
            continue
        where = " -> ".join(f"loop(+{4 * s[1]:#x})" if isinstance(s, tuple) else f"+{4 * s:#x}" for s in path)
        if state == "decided":
            raise Refused(f"{branch:#x} is {word} on the path {where}")
        first = path[0]
        if first == 0:
            raise Refused(f"undecided from the function's entry: {where}")
        if not g.preds[first]:
            raise Refused(f"undecided from a block with no way in from the function (+{4 * first:#x}): {where}")
        if len(path) >= MAX_BLOCKS:
            raise Refused(f"undecided after {MAX_BLOCKS} blocks: {where}")
        loop = loops.get(first) if loops else None
        if loop is None:
            for p in g.preds[first]:
                todo.append([p, *path])
            continue
        into = [p for p in g.preds[first] if p not in loop.back]
        if not into:   # (a header the entry does not reach: a cycle entered only from outside the function)
            raise Refused(f"undecided from a loop with no way in (+{4 * first:#x}): {where}")
        for p in into:
            todo.append([p, ("loop", first), *path])
    if summed:
        forms.add("loop")
    return Proof("+".join(x for x in ARGUMENTS if x in forms), taken_n)


def _private_frame(g: _Graph) -> bool:
    """Whether no callee can be given an address in the function's frame (the module's docstring, "spills"): on
    every path from the entry, a register that may hold a value made from sp (sp itself, and whatever an
    instruction that reads one writes; a load reads memory, never such a value, as none is ever stored; a call
    leaves none in the registers it writes) is never an argument register or the target of a call or tail call,
    and never stored, however (the data registers of a store, of an atomic, an exclusive or a release). A block
    the entry does not reach (a landing pad, code entered through a pointer in data) is a way in too, with every
    register taken as one that may hold such a value."""
    from capstone import arm64_const as c
    from dread import renaming, symbolic
    sp = ("sp",)
    callee_gets = set(renaming.ARGS) | {("x", 8)}
    state: dict[int, frozenset] = {0: frozenset({sp})}
    every = {sp, symbolic.FLAGS} | callee_gets | {x for op in g.ops for x in (*op.uses, *op.defs) if x is not None}
    for s in set(g.starts) - _reach(g):
        state[s] = frozenset(every)
    todo = list(state)
    while todo:
        s = todo.pop()
        made = set(state[s])
        for k in range(s, g.end[s]):
            op = g.ops[k]
            if op.kind in ("call", "tail"):
                if made & ((callee_gets | set(op.uses)) - {sp}):
                    return False
                made -= set(symbolic.CALLER_SAVED) | set(symbolic.VECTOR_SAVED) | {symbolic.FLAGS}
            elif op.access is not None:
                base_loc, index_loc = op.access[0], op.access[1]
                data = set(op.uses) - {base_loc, index_loc}
                if op.kind not in ("load", "acquire"):   # (a store, a release, an atomic: its data registers)
                    insn = g.insns[k]
                    for o in insn.operands:
                        if o.type == c.ARM64_OP_REG:
                            try:
                                loc = renaming._reg(insn.reg_name(o.reg))
                            except renaming.NoProof:
                                return False
                            if loc is not None:
                                data.add(loc)
                if made & data:
                    return False
                wb = op.access[5] is not None and base_loc in made
                made -= set(op.defs)
                if wb:
                    made.add(base_loc)
            elif made & (set(op.uses) | ({symbolic.FLAGS} if op.rflags else set())):
                made |= {d for d in op.defs if d is not None}
                if op.wflags:
                    made.add(symbolic.FLAGS)
            else:
                made -= set(op.defs)
                if op.wflags:
                    made.discard(symbolic.FLAGS)
            made.add(sp)
        for t in g.succ.get(s, []):
            new = state.get(t, frozenset()) | made
            if new != state.get(t):
                state[t] = frozenset(new)
                todo.append(t)
    return True


_orig = None
_returned: dict[tuple, object] = {}


def callee_code(address: int) -> bytes | None:
    """The original's code of the function at `address` (VERSION's image; None when no function starts there, or
    when there is no original here: a reader that proves a row has it, as it has the row's own code). Loads the
    original on first use only."""
    global _orig
    if _orig is None:
        import asmdiff
        try:
            _orig = asmdiff.Original(VERSION)
        except OSError:
            _orig = False
    if not _orig:
        return None
    return _orig.function(address) if address in _orig.sizes else None


def _returns(target: int | None, callees) -> dict | None:
    """{width: region} of the values x0 holds when the function at `target` returns (the module's docstring,
    "callees"): the union over its returns of what the second prover's analysis of its own code finds there, from
    its entry with any state. None when nothing is known: no address, no code, refused, a way out that is not its
    own return, or nothing narrower than every value."""
    from dread import branch_ranges as br
    if target is None:
        return None
    code = callees(target)
    if not code:
        return None
    key = (target, hashlib.sha256(code).hexdigest(), callees)
    if key in _returned:
        return _returned[key]
    got = None
    try:
        r = br.analyse(code, target, default_tables if callees is callee_code else _no_tables)
        got = _at_returns(r)
    except br.Refused:
        got = None
    _returned[key] = got
    return got


def _no_tables(ins: list, i: int):
    return None   # (a callee given by a reader other than the original's: its jump tables are not read)


def _at_returns(r) -> dict | None:
    from dread import branch_ranges as br
    c = r.code
    end = c.address + 4 * len(c.raw)
    union: dict[int, list] = {64: [], 32: []}
    returns = 0
    for s, st in r.entry.items():
        cur = st.copy()
        rng = br._block(c, s)
        for k in rng[:-1]:
            br.step(c, k, cur)
        x = c.raw[rng[-1]]
        m = x.mnemonic
        if m == "ret":
            if x.operands and x.reg_name(x.operands[0].reg) not in ("x30", "lr"):
                return None
            returns += 1
            for w in (64, 32):
                union[w] += list(cur.get(cur.regs[0], w).ranges)
        elif m in ("brk", "udf", "hlt"):
            continue
        elif m in ("bl", "blr") and rng[-1] == len(c.raw) - 1:
            continue   # (a call last in the function never returns)
        elif m in ("b", "br") or m.startswith("b.") or m in br.COND_BRANCHES:
            # (a branch: every way it takes must stay in the function; a tail call leaves it)
            t = c.ins[rng[-1]].imms[-1] if m != "br" else None
            if m == "br" and not c.succ.get(s) or m != "br" and not c.address <= t < end:
                return None
            if m != "b" and m != "br" and rng[-1] == len(c.raw) - 1:
                return None   # (the way it falls through is off its end)
        elif not c.succ.get(s):
            return None   # (falls off its end)
    if not returns:
        return None
    out = {w: [tuple(x) for x in br._norm(union[w], w)] for w in (64, 32)}
    out = {w: rs for w, rs in out.items() if rs != [(0, br.MASK[w])]}
    return out or None


def candidates(code: bytes, base: int) -> list[tuple[int, bool, Proof | str]]:
    """Every conditional branch of the function and outcome, with its proof or why there is none: (branch address,
    taken, Proof or reason). A survey (tools/unflippable.py prove), never a source of rows by itself."""
    try:
        g = _graph(code, base)
    except Refused as e:
        return [(base, True, str(e))]
    out = []
    for k, op in enumerate(g.ops):
        if op.kind != "cbranch":
            continue
        for taken in (True, False):
            try:
                out.append((base + 4 * k, taken, prove(code, base, base + 4 * k, taken)))
            except Refused as e:
                out.append((base + 4 * k, taken, str(e)))
    return out


def survey(code: bytes, base: int, tables=None) -> list[tuple[int, bool, Proof | str, Proof | str]]:
    """Every conditional branch of the function (b.<cc>, cbz, cbnz, tbz, tbnz, in address order) and outcome, with
    each prover's proof or why there is none: (branch address, taken, first prover's, second prover's). A survey
    (tools/unflippable.py prove), never a source of rows by itself."""
    import capstone
    cs = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_ARM)
    branches = []
    for off in range(0, len(code) - len(code) % 4, 4):
        got = list(cs.disasm_lite(code[off:off + 4], base + off))
        if got and (got[0][2].startswith("b.") or got[0][2] in ("cbz", "cbnz", "tbz", "tbnz")):
            branches.append(base + off)
    out = []
    for b in branches:
        for taken in (True, False):
            got = []
            for p in (prove, lambda *a: prove_ranges(*a, tables)):
                try:
                    got.append(p(code, base, b, taken))
                except Refused as e:
                    got.append(str(e))
            out.append((b, taken, got[0], got[1]))
    return out
