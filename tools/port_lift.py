#!/usr/bin/env python3
"""Semantic lifts for the port: a source for every boot-slice function nobody has written yet.

Milestone M1 of docs/PORT_PLAN.md needs a definition for every function reachable from nnMain. Hand
matching cannot cover the 2,148 `U` functions of the boot slice in time, and tools/gen_lift.py keeps
only byte-identical lifts. This tool lifts them with gen_lift's lifters in **semantic mode** and
accepts a lift that behaves like the original, whatever its bytes:

  1. Worklist: --slice boot (the default): the `U` functions reachable by direct calls from nnMain,
     from the run-time roots (nnMain hands main, the per-frame and the shutdown function to the
     SDK as pointers; main stores four callbacks), from the graphics functions and from four the
     boot reaches only through pointers (POINTER_ROOTS), by callers in the slice, with the roots
     and graphics functions themselves whatever their status; --slice pointers: those and what they
     reach through the vtables and function addresses they take; --slice all: every `U` function;
     --worklist CSV (its `U` rows, e.g. tools/port_link.py's boot_missing.csv); --only; --top N
     of any of them. Functions now defined in src/ are skipped, except the
     overrides: src/lifted definitions that read more argument registers than they declare
     (byte-identical on AArch64, where the registers pass through; an x86-64 compile loses them).
     They are listed in build/port/passthrough.json (--passthrough writes just that), added to the
     worklist (--no-overrides leaves them out), and an accepted lift of one is marked in the
     manifest with "overrides": <its src/lifted file>, for tools/port_link.py to link instead of it.
  2. Lift every gen_lift variant with opts {"semantic"}: a direct call passes every argument
     register the callee reads (tools/abi_facts.py), so nothing reaches a callee by a register
     the C call does not name (a float only passed on as f64, which keeps all its bits); a
     callee's x8 result is placed by C++17 copy elision; a call with stack arguments passes the
     words stored for them at [sp] (from the callee's facts, or for an indirect call the slots the
     code before it stores); every condition follows the flags exactly (carry and overflow after adds/cmn,
     C and V clear after ands/tst), and flat mode also keeps NZCV in locals for a condition in
     another block; Clang's compressed jump tables become a switch; string literals stay the
     game's own addresses; division by zero and shift amounts follow AArch64; flat-mode argument
     registers read before their first write in address order are the incoming arguments, other
     registers zero-initialised locals.
  3. Compile each variant for AArch64 with the project compiler and SEMANTIC_FLAGS (no strict
     aliasing, wrapping signed arithmetic, null checks kept), the C semantics the x86-64 build
     uses too.
  4. Oracle (b): run the original and each compiled variant, in variant order, as Ghidra P-code on
     --inputs seeds (tools/pcode_emu.py); the first variant whose calls, memory writes and result
     agree with the original's on every conclusive input is accepted. A function with a snapshot
     in build/port/snapshots/fn_<addr>.snap (a real run's state at its entry, from the Dread recomp:
     tools/recomp_trace.py snapshot) is also run from that state, first, and mutated from it.
  5. Compile the accepted lifts for x86-64 (tools/port_sweep.py's compiler and flags, plus
     SEMANTIC_FLAGS): one source and one object per function under <out>/, which
     tools/port_link.py --lifted <out> links.

Semantic lifts never count as matching and never enter src/ (tools/check.py does not see them).
Where they live is open decision 2 of docs/PORT_PLAN.md; until the owner decides otherwise they are
generated into build/port/lifted/ (gitignored) with GENERATOR (the version below) and the blob hashes
of the generator sources in <out>/manifest.json, so a stale tree is recognisable. Each function has
an outcome in the manifest and the report: accepted, rejected by the oracle (with the first
difference), inconclusive (no input ran to a comparable end: time-outs, an instruction the emulator
does not model), rejected for an x86-64 compile error, or rejected by the lifter (its reason, as
gen_lift --report gives it).

Usage:
  python tools/port_lift.py --version 2.1.0                      # the boot slice (and the overrides) -> build/port/lifted/
  python tools/port_lift.py --version 2.1.0 --slice all --out build/port/lifted_all   # every U function
  python tools/port_lift.py --version 2.1.0 --top 200            # its first 200 entries (-> build/port/lifted_partial/)
  python tools/port_lift.py --version 2.1.0 --only 710007fe68,7101047270 [-v]
Needs the project compiler, the host clang++ (tools/port_sweep.py), Ghidra with PyGhidra
(tools/ghidra/pcode.py, run as a subprocess) and build/ghidra_export/<version>/ (callers).
"""

from __future__ import annotations

import argparse
import bisect
import csv
import hashlib
import json
import os
import pickle
import re
import subprocess
import sys
import time
from collections import Counter
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import abi_facts  # noqa: E402
import asmdiff  # noqa: E402
import buildcfg  # noqa: E402
import callgraph  # noqa: E402
import gen_lift  # noqa: E402
import pcode_emu  # noqa: E402
import port_sweep  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
GENERATOR = "port_lift 2"  # 2: "overrides" entries
SOURCES = ["tools/port_lift.py", "tools/gen_lift.py", "tools/abi_facts.py", "tools/pcode_emu.py", "tools/ghidra/pcode.py"]
DEFAULT_OUT = ROOT / "build" / "port" / "lifted"
SNAPSHOTS = ROOT / "build" / "port" / "snapshots"  # fn_<addr>.snap: real entry states (pcode_emu.load_snapshot)
PARTIAL_OUT = ROOT / "build" / "port" / "lifted_partial"
WORKLIST = ROOT / "build" / "port" / "link" / "boot_missing.csv"
FACTS = ROOT / "build" / "port" / f"abi_facts_v{abi_facts.CACHE_VERSION}.pickle"  # abi_facts.AbiFacts cache (depends on the binary only)
SEMANTIC_FLAGS = ["-fno-strict-aliasing", "-fwrapv", "-fno-delete-null-pointer-checks"]
OPTS = frozenset({"semantic"})
INPUTS = 6          # oracle seeds always run
MAX_SEEDS = 40      # more seeds while they reach new instructions of the original ...
PATIENCE = 10       # ... and one of the last PATIENCE did
FUZZ = 64           # then mutated inputs, while they reach new instructions ...
FUZZ_PATIENCE = 24  # ... and one of the last FUZZ_PATIENCE did (Oracle.originals)
MAX_WORDS = 64      # memory words a mutation picks from: the first a run read
MAX_RESULTS = 16    # call results a mutation picks from: the first calls' (a loop's hundreds would crowd out the rest)
SWEEP_WORDS = 8     # before them, each of the first words read is set to each constant the function compares with
POINTER = pcode_emu.ARENA + 0x7000100  # a valid pointer into the arena (mutation_values' too)
REPAIRS = 96        # runs that set a crashing run's made-up pointers to POINTER, at most
CUT_REPAIRS = 16    # of them, repairs of a run cut off in a loop (each may run to the step limit)
LOOP_REPAIRS = 4    # of them in a row, a loop's elements repaired one by one (each faulting at the same instruction)
# The repairs' objects, one per repair, POINTER + 1 MiB * k: that is Machine.setup's argument object
# x(k-1) of seed 7 (ARENA + 1 MiB * (seed * 16 + i + 1)), so seed 7's start here instead, above every
# seed's. (Only seed 7's moved: the arena words the others' repairs read are the ones they ended on.)
REPAIR_POINTER = pcode_emu.ARENA + 0x40000100
REPAIR_ALIASED_SEED = (POINTER - pcode_emu.ARENA) // 0x100000 // 16
# --small-out-counts: on an input the original did not end on (cut off, a fault, inconclusive), a
# made-up out-parameter word it uses as a count (Machine.count_keys) gets a value below SMALL_COUNT
# instead of the seed's (64 random bits every other seed: a loop over a
# local array walked past it, into frame bytes the two runs lay out differently), and the original is
# run again with it, up to COUNT_ROUNDS times while the run finds more such words.
SMALL_COUNT = 9
COUNT_ROUNDS = 4


def small_count(seed: int, key: tuple) -> int:
    """The small value of out-parameter word key = (call, argument, offset) under a seed."""
    return pcode_emu.mix(seed, *key, 0xC0) % SMALL_COUNT


def placed(base, w: int, v: int) -> int:
    """A repair's value v for the word at w, placed where the run read it (read_at)."""
    return (v << 8 * base.read_at.get(w, 0)) & 0xFFFFFFFFFFFFFFFF


def held(base, w: int) -> int:
    """What a finished run's word at w holds from where the run read it on (read_at), 0 when it
    cannot be read. Machine.peek: a load would record the word again, and move read_at to 0."""
    try:
        return base.peek(w, 8) >> 8 * base.read_at.get(w, 0)
    except (pcode_emu.Fault, pcode_emu.Inconclusive):
        return 0


def small(base, w: int) -> bool:
    """Whether a finished run's word at w holds a small number (a made-up pointer, a count)."""
    try:
        return base.peek(w, 8) < 0x10000
    except (pcode_emu.Fault, pcode_emu.Inconclusive):
        return False


def repair_object(seed: int, depth: int) -> int:
    """The object of a repair `depth` overrides deep under `seed`: POINTER + 1 MiB * depth, at
    REPAIR_POINTER instead for seed 7 and for a depth that meets the seed's own x0-x8 (seed s >= 8
    at depth 16(s-7)+1 .. 16(s-7)+9, which REPAIRS reaches); every other depth stays where it was."""
    low = POINTER + 0x100000 * depth
    if seed == REPAIR_ALIASED_SEED or (low - pcode_emu.ARENA) // 0x100000 - seed * 16 - 1 in range(9):
        return REPAIR_POINTER + 0x100000 * depth
    return low
RETRY_INPUTS = 4    # inputs rerun with pcode_emu.RETRY_SCALE times the limits when the original was cut off
MAX_SIZE = 32768    # bytes of the largest function lifted (gen_lift.MAX_SIZE is byte mode's candidates')
ORACLE_BUDGET = 300.0  # wall-clock seconds the oracle spends on one function (--oracle-budget; _check)
_clock = time.monotonic  # (the budget's clock: a test sets a fake one)
NOTE = ["// Generated by tools/port_lift.py (semantic lift for the port; never a match). Regenerate, never edit.",
        "// It behaves like the original on the oracle's inputs (tools/pcode_emu.py); see manifest.json."]
# Each x86-64 source opens its function with DREAD_PORT_LIFTED(<address>): nothing by default; a boot
# built with -DDREAD_PORT_LIFTED(a)=dread_port_lifted(a) (and that function in the runtime) can log which
# semantic lifts the game runs, the first step of oracle (c).
TRACE_HOOK = ["#ifndef DREAD_PORT_LIFTED", "#define DREAD_PORT_LIFTED(address) ((void)0)", "#endif"]
RET_KIND = {"void": None, "char*": "x64", "char&": "x64", "u64": "x64", "u32": "x32", "u16": "x16",
            "u8": "x8", "bool": "x8", "f32": "f32", "f64": "f64", "UnkResult": None}
# Run-time roots: nnMain hands the game's main, per-frame and shutdown functions to the SDK's loop as
# function pointers, and main stores four callbacks, so the slice by direct calls from nnMain misses
# what they reach.
RUNTIME_ROOTS = (0x7100000980, 0x7100000d40, 0x7100000cf0, 0x7100015fc0, 0x710109c880, 0x7100001714, 0x7100001718)
# The graphics worklist (M2): the engine's program loader and variant selector on CProgramResource and
# the program switch (port/nvn/README.md), which the boot reaches through the renderer.
GRAPHICS = (0x71001b0050, 0x71001b0f24, 0x71001b0f7c, 0x71001cc608)
# Reached by the boot only through pointers, under fn_7100015c70: the first traps the Linux run hits
# after the game's main function (port M1, 2026-10-27).
POINTER_ROOTS = (0x7100075730, 0x710008a460, 0x710002f0dc, 0x71000666b0)
PASSTHROUGH = ROOT / "build" / "port" / "passthrough.json"


def blob(path: str) -> str:
    data = (ROOT / path).read_bytes()
    return hashlib.sha1(b"blob %d\0" % len(data) + data).hexdigest()


def worklist(path: Path) -> list[int]:
    with path.open(newline="", encoding="utf-8") as fh:
        return [int(r["address"], 16) for r in csv.DictReader(fh) if r["status"] == "U"]


# --- byte-identical lifts that lose arguments on x86-64 ----------------------------------------------

def boot_reach(version: str, rows: dict) -> set[int]:
    """The boot path: everything reachable by direct calls from nnMain or a run-time root."""
    graph = callgraph.CallGraph(version, rows)
    reach: set[int] = set()
    for r in (callgraph.NNMAIN,) + RUNTIME_ROOTS:
        reach |= graph.reachable(r)
    return reach


def pointed_to(orig: asmdiff.Original, funcs: dict, addr: int) -> set[int]:
    """The functions whose address the function at `addr` takes: an adrp with an add or a load from
    the page (a GOT slot is followed to the address it holds) that names a function start, or a
    table of them there (a vtable: 8-byte slots with RELATIVE relocations to function starts, from
    the address or 16 bytes on, past offset-to-top and the type info). An approximation, register
    by register over the whole function: what an indirect call there may reach."""
    img, out = orig.img, set()

    def table(t: int) -> None:
        if t in funcs:
            out.add(t)
            return
        for start in (t, t + 16):
            off, n = start - asmdiff.BASE, 0
            while n < 1024 and (r := img.relocs.get(off)) is not None and r.type == asmdiff.R_AARCH64_RELATIVE \
                    and asmdiff.BASE + r.addend in funcs:
                out.add(asmdiff.BASE + r.addend)
                off, n = off + 8, n + 1
            if n:
                return

    code = orig.function(addr)
    pages: dict[int, int] = {}
    for i in range(0, len(code) - 3, 4):
        insn, pc = int.from_bytes(code[i:i + 4], "little"), addr + i
        if insn & 0x9F000000 == 0x90000000:  # adrp
            pages[insn & 31] = asmdiff.adrp_target(insn, pc)
            continue
        rn = (insn >> 5) & 31
        if rn not in pages:
            continue
        if insn & 0xFFC00000 == 0x91000000:  # add xd, xn, #lo12
            table(pages[rn] + ((insn >> 10) & 0xFFF))
        elif insn & 0xFFC00000 == 0xF9400000:  # ldr xt, [xn, #lo12]: a GOT slot
            r = img.relocs.get(pages[rn] + ((insn >> 10) & 0xFFF) * 8 - asmdiff.BASE)
            if r is not None and r.type == asmdiff.R_AARCH64_RELATIVE:
                table(asmdiff.BASE + r.addend)
    return out


def slice_worklist(version: str, rows: dict, kind: str) -> list[int]:
    """The `U` functions of a slice: "boot", everything reachable by direct calls from nnMain, the
    run-time roots, the graphics functions and POINTER_ROOTS; "pointers", the boot slice and what
    its functions reach through the addresses they take (pointed_to: vtables and function
    pointers), to a fixed point; "all", every `U` function. The roots and graphics functions
    themselves are listed whatever their status (gen_functions_csv infers `L` for some game code
    next to nnMain). Ordered by callers within the slice, most first."""
    graph = callgraph.CallGraph(version, rows)
    starts = RUNTIME_ROOTS + GRAPHICS + POINTER_ROOTS
    members: set[int] = set(graph.funcs)
    if kind in ("boot", "pointers"):
        members = set()
        for r in (callgraph.NNMAIN,) + starts:
            members |= graph.reachable(r)
    if kind == "pointers":
        orig, todo, done = asmdiff.Original(version), list(members), set()
        while todo:
            a = todo.pop()
            if a in done or a not in orig.sizes:
                continue
            done.add(a)
            for t in pointed_to(orig, graph.funcs, a) - members:
                new = graph.reachable(t) - members
                members |= new
                todo.extend(new)
    wl = {a for a in members if graph.funcs[a]["status"] == "U" and not graph.funcs[a]["name"].startswith(
        callgraph.IMPORT_PREFIX)} | {a for a in starts if a in graph.funcs}  # (imports: the runtime's)
    callers = graph.collapsed()[1]
    return sorted(wl, key=lambda a: (-sum(c in members for c in callers.get(a, [])), a))


def declared(block: str) -> tuple[int, int]:
    """(integer, float) parameters of a src/lifted definition (gen_lift.Lifter.signature's form:
    the integers, then the floats, each `<type> <name>`)."""
    line = next(ln for ln in block.splitlines() if gen_lift.NAME_RE.match(ln) and ln.endswith("{"))
    inner = line[line.index("(", line.index(" fn_")) + 1:line.rindex(")")].strip()
    types = [p.strip().rsplit(" ", 1)[0] for p in inner.split(",")] if inner else []
    floats = sum(t in ("f32", "f64") for t in types)
    return len(types) - floats, floats


CALLEE_DECL = re.compile(r"namespace (callee|noret|fret|dret|sret) \{ [^{}]*?\bfn_([0-9a-f]{10})\(([^)]*)\); \}")
CALL_EXPR = re.compile(r"\b(callee|noret|fret|dret|sret)::fn_([0-9a-f]{10})\(")


def named_args(block: str) -> dict[int, list[tuple[int, int]]]:
    """For each direct callee of a src/lifted block, the (integer, float) registers each call to
    it names, in the order of the calls in the text (the order of the instructions)."""
    decl: dict[tuple[str, int, int], tuple[int, int]] = {}
    for m in CALLEE_DECL.finditer(block):
        ps = [p.strip() for p in m.group(3).split(",") if p.strip()]
        nf = sum(p in ("f32", "f64") for p in ps)
        decl[(m.group(1), int(m.group(2), 16), len(ps))] = (len(ps) - nf, nf)
    out: dict[int, list[tuple[int, int]]] = {}
    for m in CALL_EXPR.finditer(block):
        depth, n, j = 1, 0, m.end()
        empty = block[j:j + 1] == ")"
        while depth and j < len(block):
            ch = block[j]
            depth += ch == "("
            depth -= ch == ")"
            n += ch == "," and depth == 1
            j += 1
        k = decl.get((m.group(1), int(m.group(2), 16), 0 if empty else n + 1))
        if k is not None:
            out.setdefault(int(m.group(2), 16), []).append(k)
    return out


def passthrough(af: abi_facts.AbiFacts, reach: set[int]) -> list[dict]:
    """src/lifted definitions that lose arguments on x86-64: they read more argument registers
    (abi_facts) than their parameter list declares, or a call names fewer registers than its callee
    reads while one of the missing ones holds something there (abi_facts.held: an incoming
    argument or a value the function wrote; the rest is garbage in the original too). On AArch64
    the registers pass through, so the bytes match. tools/gen_lift.py passes on every register it
    can byte-identically (pass-through); these are the rest, which get a semantic lift that
    overrides the src/lifted copy (manifest "overrides"). Indirect calls are not checked here."""
    out = []
    for a, block in sorted(gen_lift.read_out().items()):
        f = af.facts(a)
        if f is None:
            continue
        ints, floats = declared(block)
        named = named_args(block)
        sites = sorted(af.held(a).items())
        order = {}  # callee -> its call instructions, in order
        for site, (c, _) in sites:
            order.setdefault(c, []).append(site)
        calls = []
        for site, (c, held) in sites:
            fc = af.facts(c) if c is not None and c in named else None
            if fc is None:
                continue
            ks = named[c]
            # the k-th call instruction is the k-th call in the text; otherwise the fewest named
            ni, nf = ks[order[c].index(site)] if len(ks) == len(order[c]) else \
                (min(k[0] for k in ks), min(k[1] for k in ks))
            lost = sorted(r for r in fc.args & held if (r < 8 and r >= ni) or (100 <= r < 108 and r - 100 >= nf))
            if lost:
                calls.append({"at": f"{site:#x}", "callee": f"{c:#x}", "lost": [pcode_emu.regname(r) for r in lost]})
        if f.ints > ints or f.floats > floats or calls:
            out.append({"address": f"{a:#x}", "file": lifted_file(a), "lift_ints": ints, "lift_floats": floats,
                        "reads_ints": f.ints, "reads_floats": f.floats, "boot": a in reach,
                        **({"calls": calls} if calls else {})})
    return out


def lifted_file(a: int) -> str:
    return f"src/lifted/lifted_{(a - gen_lift.BASE) >> gen_lift.RANGE_BITS:03x}.cpp"


# --- compiling ---------------------------------------------------------------------------------------

def compile_attempts(lifted: list[dict], work: Path) -> list[tuple[Path | None, set[int]]]:
    """Each attempt's definitions in one AArch64 scratch TU (gen_lift.build_all's loop: functions
    with errors are dropped and the rest compiled again). Returns (object, compiled addresses)."""
    work.mkdir(parents=True, exist_ok=True)

    def build(k: int) -> tuple[Path | None, set[int]]:
        defs = dict(lifted[k])
        if not defs:
            return None, set()
        src, obj = work / f"attempt_{k}.cpp", work / f"attempt_{k}.o"
        for _ in range(6):
            decls = sorted({d for _, ds in defs.values() for d in ds})
            lines = gen_lift.head_lines(d for d, _ in defs.values()) + decls
            owner = {}
            for a in sorted(defs):
                owner[len(lines) + 1] = a
                lines += defs[a][0].split("\n")
            src.write_text("\n".join(lines) + "\n", encoding="utf-8")
            r = subprocess.run(buildcfg.cxx_command(src, obj, ["-ferror-limit=0", *SEMANTIC_FLAGS]),
                               capture_output=True, text=True)
            if r.returncode == 0:
                return obj, set(defs)
            starts = sorted(owner)
            bad = set()
            for m in re.finditer(re.escape(src.name) + r":(\d+):\d+: error", r.stderr):
                i = bisect.bisect_right(starts, int(m.group(1))) - 1
                if i >= 0:
                    bad.add(owner[starts[i]])
            if not bad:
                return None, set()
            defs = {a: d for a, d in defs.items() if a not in bad}
            if not defs:
                return None, set()
        return None, set()

    with ThreadPoolExecutor() as pool:
        return list(pool.map(build, range(len(lifted))))


def object_symbols(objs: list[Path]) -> dict[str, str]:
    """Demangled names of every symbol of the objects (llvm-nm, then one llvm-cxxfilt call)."""
    nm = port_sweep.find_nm(port_sweep.host_cxx())
    names = set()
    for o in objs:
        r = subprocess.run([nm, str(o)], capture_output=True, text=True, encoding="utf-8", errors="replace")
        for line in r.stdout.splitlines():
            parts = line.split()
            if parts:
                names.add(parts[-1])
    return asmdiff.demangle(sorted(names), strip=False)


# --- P-code ------------------------------------------------------------------------------------------

def pcode_db(words: set[int], cache: Path) -> dict:
    """P-code of every word (tools/ghidra/pcode.py on the ones the cache lacks)."""
    db = {"ops": {}, "userops": {}, "registers": {}, "opcodes": {}}
    if cache.is_file():
        with cache.open("rb") as fh:
            db = pickle.load(fh)
    todo = sorted(w for w in words if w not in db["ops"] and not pcode_emu.native(w))
    if todo:
        cache.parent.mkdir(parents=True, exist_ok=True)
        # (per process: two runs may share the cache, and the last to finish keeps its words)
        req, res = cache.with_suffix(f".{os.getpid()}.req.txt"), cache.with_suffix(f".{os.getpid()}.new.pickle")
        req.write_text("".join(f"0 {w:08x}\n" for w in todo), encoding="utf-8")
        t = time.time()
        r = subprocess.run([sys.executable, str(ROOT / "tools" / "ghidra" / "pcode.py"), str(req), str(res)],
                           capture_output=True, text=True, encoding="utf-8", errors="replace")
        if r.returncode != 0:
            raise SystemExit(f"tools/ghidra/pcode.py failed:\n{r.stderr[-3000:]}")
        with res.open("rb") as fh:
            new = pickle.load(fh)
        db["ops"].update({w: ops for (_, w), ops in new["ops"].items()})
        for k in ("userops", "registers", "opcodes"):
            db[k] = new[k]
        tmp = cache.with_suffix(f".{os.getpid()}.tmp")
        with tmp.open("wb") as fh:
            pickle.dump(db, fh)
        abi_facts.replace(tmp, cache)
        req.unlink()
        res.unlink()
        print(f"P-code: {len(todo)} new instruction words from Ghidra in {time.time() - t:.0f} s"
              f" ({len(db['ops'])} cached in {port_sweep.rel(cache)})")
    pcode_emu.set_opcodes(db["opcodes"])
    r = db["registers"]
    e = pcode_emu
    if r and (r["x0"][0], r["q0"][0], r["q1"][0], r["sp"][0], r["NG"][0]) != (e.X0, e.Q0, e.Q0 + e.QSTRIDE, e.SP, e.NG):
        raise SystemExit(f"Ghidra's AArch64 register layout differs from tools/pcode_emu.py's constants: {r}")
    return db


# --- the oracle --------------------------------------------------------------------------------------

class Oracle:
    small_counts = False  # --small-out-counts (_init_worker sets it for the process)
    # Whether check() ends at the first bound-only input (pcode_emu.BOUND_ONLY) instead of comparing the rest:
    # set while equiv_test's mutation gate judges mutants (gate_judging), so the gate counts as it did before #1170
    bound_stops = False

    def __init__(self, orig: asmdiff.Original, facts: abi_facts.AbiFacts, db: dict, inputs: int, fuzz: bool = True):
        self.orig, self.af, self.db, self.inputs, self.fuzz = orig, facts, db, inputs, fuzz
        self.image = pcode_emu.ImageMemory(orig.img)
        self.preset_orig = {}
        for slot in gen_lift.GUARDS:  # the guards the lifter turns into lift_guard helpers: taken
            p = orig.img.pointer(slot - pcode_emu.BASE)
            if p is not None:
                self.preset_orig[pcode_emu.BASE + p] = 1
        self.orig_runs: dict[int, list] = {}
        self.retry_runs: dict = {}  # (address, seed, overrides) -> the original's run at RETRY_SCALE (check)
        self.dicts: dict[int, tuple] = {}
        # address -> {callee: {width: ranges}} for pcode_emu.Machine.callee_results, or None (every run as it was):
        # equiv_test.prepare sets it (equiv_test.callee_bounds), for the functions it judges by their proved rows
        self.callee_bounds = None

    def image_word(self, a: int) -> int:
        off = a - pcode_emu.BASE
        return int.from_bytes(self.image.data[off:off + 4], "little")

    def machine(self, seed, inside, word, lift, preset, dictionary=(), overrides=None, track=False, addr=None,
                guide=None, scale=1):
        m = pcode_emu.Machine(self.db, self.image, seed, inside, word, lift, self.af.import_name,
                              self.af.facts, preset, dictionary, overrides, track)
        m.scale = scale
        m.setup()
        if addr is not None:  # the function under test: its stack arguments bound the caller's frame
            f = self.af.facts(addr)
            m.arg_slots = f.stack_slots if f is not None else 0
            m.own_facts = f  # (an indirect call is passed the x8 the callers set: Machine.call)
            if self.callee_bounds is not None:
                m.callee_results = self.callee_bounds(addr)   # (both versions' runs alike: Machine.call)
        m.guide = guide  # (the lift's run: the original's calls, for its out-parameters)
        return m

    def out_of_time(self, phase: str) -> bool:
        """Whether the function's wall-clock budget (_check's deadline, ORACLE_BUDGET) is spent; the
        first phase to find it so is kept for the verdict. Checked between runs, never inside one."""
        if getattr(self, "deadline", None) is None or _clock() <= self.deadline:
            return False
        self.over = self.over or phase
        return True

    def originals(self, addr: int) -> list:
        """The original's runs the lift is compared on: (seed, overrides, machine or why it was
        inconclusive). The first `inputs` seeds always; then more, while one of the last PATIENCE
        seeds reached an instruction none before it did (up to MAX_SEEDS); then mutations of the
        kept runs (up to FUZZ, while one of the last FUZZ_PATIENCE found something): one input,
        an argument register, a call's result or a memory word the run read, set to a value that
        tends to take the other side of a branch (mutation_values). Only runs that reached a new
        instruction are kept, so the comparison covers every path the inputs found at the cost of a
        few runs."""
        if addr not in self.orig_runs:
            size = self.orig.sizes[addr]
            self.dicts[addr] = dictionary(self.orig.function(addr))
            runs, seen, idle = [], set(), 0

            def run(seed: int, ovr: dict):
                return self.run_original(addr, seed, ovr)

            snap = SNAPSHOTS / f"fn_{addr:x}.snap"
            if snap.is_file():
                o = {("s", str(snap)): 0}
                try:
                    m = run(0, o)
                    runs.append((0, o, m))
                    seen |= m.visited
                except pcode_emu.Inconclusive as e:
                    runs.append((0, o, f"snapshot: {e}"))
            for seed in range(MAX_SEEDS):
                if seed >= self.inputs and (idle >= PATIENCE or len(seen) * 4 >= size or self.out_of_time("seeds")):
                    break
                try:
                    m = run(seed, {})
                except pcode_emu.Inconclusive as e:
                    if seed < self.inputs:
                        runs.append((seed, {}, str(e)))
                    idle += 1
                    continue
                new = m.visited - seen
                if seed < self.inputs or new:
                    runs.append((seed, {}, m))
                    seen |= m.visited
                    idle = 0
                else:
                    idle += 1
            f = self.af.facts(addr)
            regs = sorted((f.args if f is not None else frozenset(range(8))) - {8})
            guard_words = {g & ~7 for g in self.preset_orig}
            img = self.orig.img

            def mutable(w: int) -> bool:
                # A word the lift reads at the same address: not a guard variable's (the lift has
                # guards of its own, preset like these), a relocated slot (the GOT: the lift reads
                # its own) or read-only data (jump tables, which the lifter folds into a switch).
                off = w - pcode_emu.BASE
                return w not in guard_words and img.relocs.get(off) is None and not img.in_text(off) \
                    and not img.rodata[0] <= off < img.rodata[1]
            ints, floats = mutation_values(self.dicts[addr])

            first = next((r for r in runs if not isinstance(r[2], str)), None)
            if self.fuzz and first is not None:
                # A sweep first: the words a loop or a state machine tests against a constant (a
                # thread's `while (state != 3)`) are rarely hit by one random word and one random value.
                seed, ovr, base = first
                consts = compare_constants(self.orig.function(addr))
                for w in [w for w in base.read_words if mutable(w)][:SWEEP_WORDS]:
                    for c in consts:
                        if len(seen) * 4 >= size:
                            break
                        o = {**ovr, ("m", w): placed(base, w, c)}
                        try:
                            m = run(seed, o)
                        except pcode_emu.Inconclusive:
                            continue
                        if m.visited - seen:
                            runs.append((seed, o, m))
                            seen |= m.visited
                # A run that crashed on a made-up pointer (a call's result or a word it read, a small
                # number): each of those as a valid pointer instead (an original that crashes on
                # every input decides nothing).
                # A repaired run that crashes further on is repaired again, keeping what was set.
                # The words holding a small number go first (the made-up pointer is one of them), and
                # an integer argument register is one too. Until some run of the original ends
                # without a fault, coverage does not end the repairs, and a repaired run that ends
                # without one is kept though it reaches nothing new (a comparison needs a run that ends).
                def ended() -> bool:
                    return any(not isinstance(r[2], str) and r[2].fault is None and not r[2].cut for r in runs)

                def stuck(m) -> bool:
                    return m.fault is not None or bool(m.cut)

                # (a run cut off in a loop is repaired too: a count a callee wrote through an
                # out-parameter, or a word it read, as 1; 71004f0ab8's `cmp x20, w8, uxtw` over billions)
                todo = ([r for r in runs if not isinstance(r[2], str) and r[2].fault is not None][:2]
                        + [r for r in runs if not isinstance(r[2], str) and r[2].fault is None and r[2].cut][:1])
                budget, cut_budget = REPAIRS, CUT_REPAIRS
                while todo and budget > 0 and not self.out_of_time("repairs"):
                    seed, ovr, base = todo.pop(0)
                    words = [w for w in base.read_words if mutable(w)]
                    near = [w for w in reversed(words) if small(base, w)][:SWEEP_WORDS]
                    outs = getattr(base, "out_words", [])
                    # (a call's result also as true: a cast check's `tst w0, #1` that selects null)
                    calls = range(min(base.calls, MAX_RESULTS), 0, -1)
                    if base.fault is not None:
                        # (first a call whose result the crash was near, the latest first: a virtual
                        # call's object read at [x0, #0xf8], 7100a03a14)
                        hits = [n + 1 for n, r in enumerate(getattr(base, "results", ()))
                                if 0 <= base.fault - r < 0x1000][::-1][:SWEEP_WORDS // 2]
                        keys = [(("c", n), POINTER) for n in hits] \
                            + [(("o", o), POINTER) for o, v in outs if v < 0x10000][:SWEEP_WORDS] \
                            + [(("m", w), POINTER) for w in near] + [(("c", n), POINTER) for n in calls if n not in hits] \
                            + [(("c", n), 1) for n in calls] + [(("r", k), POINTER) for k in regs if k < 8] \
                            + [(("m", w), POINTER) for w in words[-SWEEP_WORDS:] if w not in near]
                        # (in a loop whose elements are being repaired one by one: its count first, a
                        # callee's out-parameter (a returned {pointer, count}) as 1, 710063fbec)
                        # (or a memory word read before the loop's last new instruction, holding more
                        # than 1 and not one of the array the loop scans (words first read at a
                        # coverage three or more share: iterations that reached nothing new), the
                        # latest first: a count read once from an object; without it 71007fcae4,
                        # 7100c12c00 and 7100891ddc are lost once a loop is only a run that reached
                        # nothing new)
                        if getattr(base, "looped", 0):
                            cov: dict = {}
                            for w, c in zip(base.read_words, getattr(base, "read_cov", ())):
                                cov.setdefault(w, c)
                            final = len(base.visited)
                            shared = Counter(cov.values())

                            def count(w: int) -> bool:
                                if cov.get(w, final) >= final or shared[cov[w]] >= 3:
                                    return False
                                return held(base, w) > 1
                            counts = [w for w in reversed(words) if count(w)][:SWEEP_WORDS]
                            keys = [(("o", o), 1) for o, v in outs if v >= 0x10000][:SWEEP_WORDS] \
                                + [(("m", w), 1) for w in counts] + keys
                    else:
                        # (the loop's bound first: a word read before the run's last new instruction,
                        # an array's length read once and the scan's own words read after it, 7100a03a14)
                        cov: dict = {}  # (the first read's)
                        for w, c in zip(base.read_words, getattr(base, "read_cov", ())):
                            cov.setdefault(w, c)
                        final = len(base.visited)
                        early = [w for w in reversed(words) if cov.get(w, final) < final and w not in near][:SWEEP_WORDS]
                        late = [w for w in reversed(words) if w not in near and w not in early][:SWEEP_WORDS]
                        keys = [(("o", o), 1) for o, v in outs if v >= 0x10000][:SWEEP_WORDS] \
                            + [(("m", w), 1) for w in early + late] \
                            + [(("c", n), 1) for n in calls]
                    # (a pointer at either base, the second when the first changed nothing: the arena
                    # words each object reads decide whether the run goes on, and neither base wins
                    # them all)
                    keys = [kv for key, value in keys
                            for kv in ([(key, value)] + ([(key, REPAIR_POINTER)] if value == POINTER else []))]
                    hit = set()
                    for key, value in keys:
                        if (len(seen) * 4 >= size and ended()) or budget <= 0 \
                                or (base.fault is None and cut_budget <= 0):
                            break
                        if key in ovr or key in hit:
                            continue
                        if value == REPAIR_POINTER and repair_object(seed, len(ovr)) >= REPAIR_POINTER:
                            continue  # (the first try was there already: seed 7's, or an aliased depth's)
                        budget -= 1
                        if base.fault is None:
                            cut_budget -= 1  # (each runs to the step limit: CUT_REPAIRS bounds their cost)
                        if value == POINTER:  # (each repair its own object: two would alias, 71006c3e40)
                            value = repair_object(seed, len(ovr))
                        elif value == REPAIR_POINTER:
                            value += 0x100000 * len(ovr)
                        o = {**ovr, key: placed(base, key[1], value) if key[0] == "m" else value}
                        try:
                            m = run(seed, o)
                        except pcode_emu.Inconclusive:
                            continue
                        # (progress is against the run repaired, not every run: another seed may have
                        # covered the instructions past the fault, 71008194e8)
                        # (or the same instruction faulting later in the run: a loop over an array
                        # of pointers, each element made up, reaches no new instruction past the
                        # first; the next element is repaired then)
                        if m.visited - seen or (not stuck(m) and not ended()) \
                                or (m.visited - base.visited and not ended()) \
                                or (not ended() and m.fault is not None and base.fault is not None
                                    and m.fault_pc == base.fault_pc and m.steps > base.steps
                                    and getattr(base, "looped", 0) < LOOP_REPAIRS):
                            # (a loop's only when it reached nothing new: a repair that got further
                            # and crashed at the same load again is not, 710028ce1c)
                            if m.fault is not None and base.fault is not None and m.fault_pc == base.fault_pc \
                                    and not m.visited - base.visited:
                                m.looped = getattr(base, "looped", 0) + 1
                            hit.add(key)
                            runs.append((seed, o, m))
                            seen |= m.visited
                            if stuck(m):
                                todo.insert(0, (seed, o, m))  # (depth first: the run that got further)
                                break
            idle = 0
            for t in range(FUZZ if self.fuzz else 0):
                kept = [r for r in runs if not isinstance(r[2], str)]
                if not kept or idle >= FUZZ_PATIENCE or len(seen) * 4 >= size or self.out_of_time("fuzz"):
                    break
                seed, ovr, base = kept[t % len(kept)]
                choices = [("r", k) for k in regs] + [("c", n) for n in range(1, min(base.calls, MAX_RESULTS) + 1)] \
                    + [("m", w) for w in [w for w in base.read_words if mutable(w)][:MAX_WORDS]]
                if not choices:
                    break
                key = choices[pcode_emu.mix(addr, t, 1) % len(choices)]
                pool = floats if key[0] == "r" and key[1] >= 100 else ints
                v = pool[pcode_emu.mix(addr, t, 2) % len(pool)]
                ovr = {**ovr, key: placed(base, key[1], v) if key[0] == "m" else v}
                try:
                    m = run(seed, ovr)
                except pcode_emu.Inconclusive:
                    idle += 1
                    continue
                if m.visited - seen:
                    runs.append((seed, ovr, m))
                    seen |= m.visited
                    idle = 0
                else:
                    idle += 1
            self.orig_runs[addr] = runs
        return self.orig_runs[addr]

    def run_original(self, addr: int, seed: int, ovr: dict, scale: int = 1):
        """One run of the original on an input (raises pcode_emu.Inconclusive). With small_counts,
        when the run with the seed's words did not end (it was cut off, faulted or was inconclusive:
        a loop over a local array walked past it on a 64-bit count), the out-parameter words it used
        as counts (and no ("o", key) sets) are made small and the original run again, while that
        finds more (COUNT_ROUNDS): the run kept is the last that ran, its small_outs the input's,
        which check() gives the lift's run too. A round that is inconclusive keeps the round before
        it (or raises the first run's exception). A run that ended on the seed's words keeps them:
        a large or negative count is compared too (a lift's unsigned or 64-bit loop bound)."""
        if not self.small_counts:
            return self.one_original(addr, seed, ovr, scale, {})[0]
        small: dict = {}
        m, err = self.one_original(addr, seed, ovr, scale, small)
        if err is None and not getattr(m, "cut", None) and getattr(m, "fault", None) is None:
            return m
        for _ in range(COUNT_ROUNDS):
            keys = {k for k in m.count_keys() if k not in small and ("o", k) not in ovr}
            if not keys:
                break
            small = {**small, **{k: small_count(seed, k) for k in sorted(keys)}}
            m2, err2 = self.one_original(addr, seed, ovr, scale, small)
            if err2 is not None:
                break
            m, err = m2, None
        if err is not None:
            raise err
        return m

    def one_original(self, addr: int, seed: int, ovr: dict, scale: int, small: dict):
        """(the run, None), or (the machine, the pcode_emu.Inconclusive it raised) under small_counts;
        without them it raises."""
        size = self.orig.sizes[addr]
        m = self.machine(seed, lambda a: addr <= a < addr + size, self.image_word, None, self.preset_orig,
                         self.dicts[addr], ovr, True, addr, scale=scale)
        if self.small_counts:
            m.small_outs = small
            m.track_counts()
            try:
                m.run(addr)
            except pcode_emu.Inconclusive as e:
                return m, e
        else:
            m.run(addr)
        m.shrink()
        return m, None

    def check(self, addr: int, lo: pcode_emu.LiftObject, ret: str | None,
              agreed_runs: list | None = None) -> tuple[str, str, int, set]:
        """('pass' | 'fail' | 'inconclusive', detail, conclusive runs, original addresses covered).
        `agreed_runs`, when given, gets (seed, overrides, the original's run) of every input the two runs agreed
        on: the inputs whose comparison reached a verdict (tools/equiv_test.py counts coverage from those only;
        the `covered` returned includes inputs that were skipped).
        When no input agreed and the original was cut off on some (a long loop: out of steps, or of
        events or snapshot room, a loop that calls), the first RETRY_INPUTS of those are run again,
        both sides, with RETRY_SCALE times the limits: two runs cut off still decide nothing
        (pcode_emu.compare). A pass needs an agreement on an input the original ended on without a
        fault: agreements where both runs crashed alike alone are inconclusive. An input on which the two runs
        differ only in a register a callee's facts bound and do not estimate (pcode_emu.BOUND_ONLY) makes the
        function inconclusive, with that input's detail; the inputs after it are still compared, and a `fail` on
        any of them is the verdict (#1170: stopping at the first such input hid a later failure). Its cut-off inputs
        are then not taken again at RETRY_SCALE. With `bound_stops` (the mutation gate's mutants,
        equiv_test.gate_judging) the first such input ends the comparison, as before #1170."""
        start, size = lo.functions[addr]
        bad = [n for p, ns in lo.unresolved.items() if start <= p < start + size for n in ns]
        if bad:
            return "inconclusive", f"unresolved {bad[0]}", 0, set()
        text = lo.text
        word = lambda a: pcode_emu._word(lo, a)  # noqa: E731
        preset = {**self.preset_orig, **{g: 1 for g in lo.guards}}
        agreed, why, covered, retry = 0, "", set(), []
        bound = ""  # (the first input a bound-only difference left undecided: the function is inconclusive, R2-21)
        # (agreements on an input the original ended on without a fault: two runs that crashed alike
        # were compared only up to the crash, never on the result or what follows it, so a function
        # whose every agreement is a crash in both is not shown equivalent, pcode_emu.compare)
        ended = 0

        def crashed(mo) -> bool:
            return bool(mo.events) and mo.events[-1][0] == ("end", "fault")

        def one(seed, ovr, mo, scale) -> tuple[str, str]:
            """('agree' | 'skip' | 'fail', detail) for the lift on one input the original ran."""
            ml = self.machine(seed, lambda a: text[0] <= a < text[1], word, lo, preset, self.dicts[addr], ovr,
                              addr=addr, guide=mo.call_log, scale=scale)
            ml.noret_at = mo.noret_call  # (the original's run ended on a call that never returns)
            if mo.small_outs:
                ml.small_outs = mo.small_outs  # (--small-out-counts: the input's small count words)
            try:
                ml.run(start)
            except pcode_emu.Inconclusive as e:
                # What only the lift does on an input the original ran: its return address was
                # overwritten where the original returned, or it read the caller's frame beyond the
                # stack arguments the original reads (Machine.arg_slots, the original's).
                # (not past the original's own fault: what the lift does after it decides nothing)
                if (str(e) == "return outside" and mo.events and mo.events[-1][0] == ("end", "return")) \
                        or (str(e) == "read in the caller's frame" and not (mo.events and mo.events[-1][0] == ("end", "fault"))):
                    self.last = (mo, ml)
                    return "fail", f"input {seed}: the lift: {e}; the original did not"
                return "skip", f"lift: {e}"
            d = pcode_emu.compare(mo, ml, ret)
            if d.startswith("skip: "):
                return "skip", d[len("skip: "):]
            if d:
                self.last = (mo, ml)
                return "fail", f"input {seed}: {d}"
            # (two runs that crashed with exactly the same events, the crash included: the standard the
            # oracle passed functions on before round 10, as against compare's looser both-fault
            # agreement, where a register the callee is not passed may differ)
            return "agree", "exact" if crashed(mo) and ml.events == mo.events else ""

        for seed, ovr, mo in self.originals(addr):
            if isinstance(mo, str):
                why = why or f"original: {mo}"
                continue
            covered |= mo.visited
            v, d = one(seed, ovr, mo, 1)
            if v == "fail":
                return "fail", d, agreed, covered
            if v == "skip" and d.startswith(pcode_emu.BOUND_ONLY):
                # (a register the callee may read differs: no input can show the function equivalent, R2-21; the
                # remaining inputs are still compared, so that a later one's `fail` is not hidden, #1170, except
                # for the mutation gate's mutants: bound_stops)
                if self.bound_stops:
                    return "inconclusive", d, 0, covered
                bound = bound or d
                continue
            if v == "skip":
                why = why or d
                if mo.cut and len(retry) < RETRY_INPUTS:
                    retry.append((seed, ovr))
                continue
            agreed += 1
            ended += not crashed(mo) or d == "exact"
            if agreed_runs is not None:
                agreed_runs.append((seed, ovr, mo))
        if not ended and retry and not bound:
            # (after a bound-only input nothing can make the function pass: its cut-off inputs are not taken again
            # at RETRY_SCALE, the longest runs of all, as they were not before #1170)
            scale = pcode_emu.RETRY_SCALE
            for seed, ovr in retry:
                if self.out_of_time("retries"):
                    break
                # (the original's long run is the same for every attempt of the function: run once.
                # Still cut off, no lift can agree on it, and its prefix was compared at 1x: the
                # lift's long run is skipped. Those two were most of the whole binary's last hour.)
                key = (addr, seed, tuple(sorted(ovr.items(), key=repr)))
                if key not in self.retry_runs:
                    try:
                        self.retry_runs[key] = self.run_original(addr, seed, ovr, scale)
                    except pcode_emu.Inconclusive as e:
                        self.retry_runs[key] = f"original: {e} (with {scale}x the limits)"
                mo = self.retry_runs[key]
                if isinstance(mo, str):
                    why = mo
                    continue
                covered |= mo.visited
                if mo.cut:
                    why = f"the original was cut off ({mo.cut}) (also with {scale}x the limits)"
                    continue
                v, d = one(seed, ovr, mo, scale)
                if v == "fail":
                    return "fail", f"{d} (with {scale}x the limits)", agreed, covered
                if v == "skip" and d.startswith(pcode_emu.BOUND_ONLY):
                    if self.bound_stops:   # (the mutation gate: as before #1170, in this phase too)
                        return "inconclusive", d, 0, covered
                    bound = bound or d
                    continue
                if v == "agree":
                    agreed += 1
                    ended += not crashed(mo) or d == "exact"
                    if agreed_runs is not None:
                        agreed_runs.append((seed, ovr, mo))
                else:
                    why = f"{d} (also with {scale}x the limits)"
        if bound:
            return "inconclusive", bound, 0, covered
        if not agreed:
            return "inconclusive", why or "no input", 0, covered
        if not ended:
            return "inconclusive", f"only crash agreements: the original faulted on every input that agreed ({agreed})", \
                0, covered
        return "pass", why, agreed, covered


_CTX: dict = {}


def _init_worker(version: str, lo_paths: list, db_path: Path, inputs: int, debug: bool, fuzz: bool = True,
                 budget: float = None, budget_pass: str = "inconclusive", budget_keep: frozenset = frozenset(),
                 junk_scratch: bool = False, small_counts: bool = False) -> None:
    """An oracle process: the image, the P-code, the facts cache; objects load on first use."""
    Oracle.small_counts = small_counts
    pcode_emu.Machine.junk_scratch = junk_scratch  # (--junk-scratch)
    orig = asmdiff.Original(version)
    af = abi_facts.AbiFacts(orig, callgraph.load_rows())
    af.version = version
    af.load(FACTS)
    with db_path.open("rb") as fh:
        db = pickle.load(fh)
    pcode_emu.set_opcodes(db["opcodes"])
    _CTX.update(oracle=Oracle(orig, af, db, inputs, fuzz), lo_paths=lo_paths, los={}, debug=debug,
                budget=ORACLE_BUDGET if budget is None else budget, budget_pass=budget_pass, budget_keep=budget_keep)


def _lift_object(k: int) -> pcode_emu.LiftObject:
    los = _CTX["los"]
    if k not in los:
        with _CTX["lo_paths"][k].open("rb") as fh:
            los[k] = pickle.load(fh)
    return los[k]


def _check(job: tuple[int, list]) -> tuple[int, int | None, dict, str, str, tuple]:
    """One function's attempts in order until one passes: (address, accepted attempt or None,
    its info, the verdict that rejected it, debug text, (wall seconds, the phase that spent the
    budget or None))."""
    a, attempts = job
    oracle = _CTX["oracle"]
    oracle.retry_runs.clear()  # (one function's long runs at a time)
    # (the wall-clock budget: past it the original gets no more runs, no more retries, and no more
    # attempts are checked; every run already made is still compared, so no input goes unchecked)
    start = _clock()
    oracle.deadline, oracle.over = start + _CTX.get("budget", ORACLE_BUDGET), None
    fail, debug = "", []
    for i, (k, ret) in enumerate(attempts):
        if i and oracle.out_of_time("attempts"):
            break
        try:
            verdict, detail, runs, covered = oracle.check(a, _lift_object(k), ret)
        except Exception as e:  # an emulator gap: count it, keep going
            verdict, detail, runs, covered = "inconclusive", f"emulator: {type(e).__name__}: {e}", 0, set()
        if _CTX["debug"]:
            debug.append(f"--- {a:x} attempt {k}: {verdict} {detail} (result compared: {ret})")
            if verdict == "fail":
                for name, m in zip(("original", "lift"), oracle.last):
                    debug.append(f"  {name}: {m.steps} steps, x0={m.x(0):#x}")
                    debug += [f"    {ev}  [{len(mem)} bytes changed]" for ev, mem in m.events]
        if verdict == "pass" and oracle.over and _CTX.get("budget_pass", "inconclusive") == "inconclusive" \
                and a not in _CTX.get("budget_keep", ()):
            # (checked on fewer inputs than the oracle would use: not an accept, unless a fully checked
            # run accepted it before, --budget-keep)
            verdict, detail = "inconclusive", f"oracle budget reached before the check finished (in {oracle.over})"
        if verdict == "pass":
            size = oracle.orig.sizes[a]
            note = detail + (f" (oracle budget reached in {oracle.over})" if oracle.over else "")
            return a, k, {"attempt": k, "oracle_inputs": runs, "coverage": len(covered) * 4 / max(size, 1),
                          "note": note.strip()}, "", "\n".join(debug), (_clock() - start, oracle.over)
        if not fail or verdict == "fail":
            fail = f"{verdict}: {detail}"
    oracle.orig_runs.pop(a, None)
    if oracle.over:
        fail += f" (oracle budget {_CTX.get('budget', ORACLE_BUDGET):.0f} s reached in {oracle.over})"
    return a, None, {}, fail, "\n".join(debug), (_clock() - start, oracle.over)


def dictionary(code: bytes) -> tuple:
    """Constants of a function: compare and move immediates (and their neighbours), for the
    oracle's dictionary inputs."""
    vals = set()
    for x in gen_lift.CS.disasm(code, 0):
        if x.mnemonic in ("cmp", "cmn", "ccmp", "ccmn", "mov", "movz", "movk", "tst", "subs", "adds"):
            for op in x.operands:
                if op.type == gen_lift.arm64.ARM64_OP_IMM and 0 <= op.imm < 1 << 32:
                    vals |= {op.imm, op.imm + 1, max(op.imm - 1, 0)}
    return tuple(sorted(vals))


def compare_constants(code: bytes) -> list[int]:
    """The immediates a function compares or tests with (cmp, cmn, ccmp, ccmn, tst), the first 8:
    the oracle's sweep."""
    vals: list[int] = []
    for x in gen_lift.CS.disasm(code, 0):
        if x.mnemonic in ("cmp", "cmn", "ccmp", "ccmn", "tst"):
            for op in x.operands:
                if op.type == gen_lift.arm64.ARM64_OP_IMM and 0 <= op.imm < 1 << 32 and op.imm not in vals:
                    vals.append(op.imm)
    return vals[:8]


def mutation_values(consts: tuple) -> tuple[list[int], list[int]]:
    """Values a mutated input takes: (integers, float register bits). Edges of comparisons and
    tests (0, 1, small counts, sign and width limits), a pointer into the arena, and the
    function's own constants; for a float register 0, +-1, a half and a large value as f32."""
    ints = [0, 1, 2, 3, 4, 7, 8, 0x10, 0xFF, 0x100, 0xFFFF, 0x7FFFFFFF, 0x80000000, 0xFFFFFFFF,
            0xFFFFFFFFFFFFFFFF, POINTER, *consts[:24]]
    floats = [pcode_emu.f_to(v, 4) for v in (0.0, 1.0, -1.0, 0.5, 1000.0, -0.25)]
    return ints, floats


def ret_kind(definition: str, used: bool | None) -> str | None:
    """How the oracle compares the result (pcode_emu.compare): None (not at all), x<bits>,
    f32/f64, or <kind>*<n> for a multi-register result (gen_lift.shape_type: x0:x1, s0-s<n-1>)."""
    rtype = definition.split(" fn_", 1)[0].strip()
    if used is False:
        return None
    m = re.fullmatch(r"lift_(?:r(2)|f(32|64)x(\d))", rtype)
    if m:
        return "x64*2" if m.group(1) else f"f{m.group(2)}*{m.group(3)}"
    return RET_KIND.get(rtype, "x64")


def returns_nothing(definition: str) -> bool:
    return definition.split(" fn_", 1)[0].strip() == "void"


# --- the oracle's own test ---------------------------------------------------------------------------

# One-point faults a lifter could make: an offset, a comparison, an access width, a constant.
MUTATIONS = [
    (re.compile(r"\) \+ (\d+)\)"), lambda m: f") + {int(m.group(1)) + 8})"),
    (re.compile(r" == "), lambda m: " != "),
    (re.compile(r" != "), lambda m: " == "),
    (re.compile(r" < "), lambda m: " <= "),
    (re.compile(r" > "), lambda m: " >= "),
    (re.compile(r"\*\(u32\*\)"), lambda m: "*(u16*)"),
    (re.compile(r"\*\(u64\*\)"), lambda m: "*(u32*)"),
    (re.compile(r"= (0x[0-9a-f]+|\d+);"), lambda m: f"= {int(m.group(1), 0) + 1};"),
]


def mutate(definition: str, rnd) -> str | None:
    """`definition` with one fault in its body (never in the signature line), or None."""
    head, _, body = definition.partition("\n")
    def line_of(m) -> str:
        return body[body.rfind("\n", 0, m.start()) + 1:body.find("\n", m.end())]

    # (a flat-mode local's zero initialiser is never read before a write, and most flag locals
    # are never read at all: changes there are equivalent)
    sites = [(rx, f, m) for rx, f in MUTATIONS for m in rx.finditer(body)
             if not re.match(r"\s*(u64 X\d+ = 0;$|f[NZCV] = )", line_of(m))]
    if not sites:
        return None
    rx, f, m = rnd.choice(sites)
    return head + "\n" + body[:m.start()] + f(m) + body[m.end():]


def mutation_test(n: int, accepted: dict, orig, af, out: Path, inputs: int, resolve, used: dict,
                  info: dict, fuzz: bool = True) -> list[str]:
    """Faults injected into n accepted lifts: how many the oracle rejects (killed), accepts
    (survived: an equivalent change, or a path the inputs never ran), or cannot decide."""
    import random
    rnd = random.Random(1)
    mutants = {}
    for a in sorted(rnd.sample(sorted(accepted), min(n, len(accepted)))):
        d = mutate(accepted[a][0], rnd)
        if d:
            mutants[a] = (d, accepted[a][1])
    work = out.parent / (out.name + "_work") / "mutants"
    obj, comp = compile_attempts([mutants], work)[0]
    if obj is None:
        return ["mutants: none compiled"]
    demangled = object_symbols([obj])
    lo = pcode_emu.load_object(obj, resolve, demangled)
    words = set(lo.words)
    for a in comp:
        code = orig.function(a)
        words |= {int.from_bytes(code[i:i + 4], "little") for i in range(0, len(code), 4)}
    db = pcode_db(words, out.parent / "pcode_cache.pickle")
    oracle = Oracle(orig, af, db, inputs, fuzz)
    tally: Counter = Counter()
    full: Counter = Counter()  # on functions whose every instruction the inputs ran
    survivors = []
    for a in sorted(comp):
        try:
            v, d, _, _ = oracle.check(a, lo, ret_kind(mutants[a][0], used.get(a)))
        except Exception:
            v = "inconclusive"
        kind = {"fail": "killed", "pass": "survived"}.get(v, "inconclusive")
        tally[kind] += 1
        if info.get(a, {}).get("coverage", 0) >= 0.95:
            full[kind] += 1
        if v == "pass":
            survivors.append(f"{a:x}")
    total = sum(tally.values())
    return [f"mutation test: {total} one-point faults in accepted lifts: {tally['killed']} rejected by the oracle"
            f" ({tally['killed'] / max(total, 1):.0%}), {tally['survived']} accepted, {tally['inconclusive']} inconclusive",
            f"  on functions the inputs ran completely: {full['killed']} of {sum(full.values())} rejected"
            f" ({full['killed'] / max(sum(full.values()), 1):.0%})",
            f"  survivors (equivalent changes or paths the inputs never ran): {' '.join(survivors[:20])}"]


# --- x86-64 ------------------------------------------------------------------------------------------

def host_flags() -> tuple[str, list[str]]:
    cxx = port_sweep.host_cxx()
    target = port_sweep.default_target(cxx)
    flags = [f"--target={target}", *port_sweep.HOST_FLAGS, "-w", *SEMANTIC_FLAGS, *buildcfg.system_includes(),
             *port_sweep.project_includes()]
    return cxx, flags


def write_host(out: Path, accepted: dict[int, tuple[str, set[str]]], info: dict[int, dict]) -> dict[int, str]:
    """One source and one x86-64 object per accepted lift. Returns {address: error} for the ones
    that do not compile."""
    src_dir, obj_dir = out / "src", out / "obj"
    for d in (src_dir, obj_dir):
        d.mkdir(parents=True, exist_ok=True)
        for f in d.iterdir():
            f.unlink()
    cxx, flags = host_flags()

    def one(a: int) -> tuple[int, str]:
        definition, decls = accepted[a]
        i = info[a]
        head = NOTE + [f"// fn_{a:x}: {i['size']} bytes, {i['oracle_inputs']} inputs agreed, "
                       f"{i['coverage']:.0%} of the original's instructions executed."]
        src = src_dir / f"fn_{a:x}.cpp"
        first, _, body = definition.partition("\n")
        traced = f"{first}\n    DREAD_PORT_LIFTED({a:#x});\n{body}"  # oracle (c): which lifts a boot runs
        src.write_text("\n".join(head + gen_lift.head_lines([definition]) + TRACE_HOOK + sorted(decls) + [traced, ""]),
                       encoding="utf-8", newline="\n")
        r = subprocess.run([cxx, *flags, str(src), "-o", str(obj_dir / f"fn_{a:x}.o")], capture_output=True,
                           text=True, encoding="utf-8", errors="replace")
        return a, ("" if r.returncode == 0 else (r.stderr.strip().splitlines() or ["?"])[0][-300:])

    with ThreadPoolExecutor() as pool:
        return {a: e for a, e in pool.map(one, sorted(accepted)) if e}


# --- main --------------------------------------------------------------------------------------------

BANDS = gen_lift.BANDS


def table(sizes: dict[int, int], outcome: dict[int, str]) -> list[str]:
    rows: dict[str, list[int]] = {}
    for a, o in outcome.items():
        rows.setdefault(o, []).append(a)

    def cells(group):
        out = []
        for _, lo, hi in BANDS + [("total", 0, 1 << 62)]:
            s = [sizes[a] for a in group if lo <= sizes[a] < hi]
            out.append(f"{len(s)}/{sum(s) / 1024:.0f}K" if s else "-")
        return out

    first = ["accepted"]
    order = sorted(rows, key=lambda r: (r not in first, -sum(sizes[a] for a in rows[r]), r))
    t = [["outcome"] + [b[0] for b in BANDS] + ["total"]] + [[r] + cells(rows[r]) for r in order] \
        + [["all"] + cells(list(outcome))]
    w = [max(len(row[i]) for row in t) for i in range(len(t[0]))]
    return ["  ".join(row[0].ljust(w[0]) if i == 0 else c.rjust(w[i]) for i, c in enumerate(row)) for row in t]


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--version", required=True)
    ap.add_argument("--slice", choices=["boot", "pointers", "all"], default="boot",
                    help="the worklist when neither --only nor --worklist is given: boot (default), the U functions "
                         "reachable from nnMain, the run-time roots, the graphics functions and POINTER_ROOTS; "
                         "pointers, those and what they reach through the vtables and function addresses they "
                         "take; all, every U function")
    ap.add_argument("--worklist", help=f"CSV with address and status columns, its U rows (for example "
                                       f"{port_sweep.rel(WORKLIST)}, tools/port_link.py's) instead of --slice")
    ap.add_argument("--only", help="ADDR[,ADDR...] or @file instead of the worklist")
    ap.add_argument("--top", type=int, help="the first N worklist entries")
    ap.add_argument("--out", help=f"output directory (default: {port_sweep.rel(DEFAULT_OUT)}; with --only, --top or "
                                  f"--debug {port_sweep.rel(PARTIAL_OUT)}, so a partial run never replaces the "
                                  f"set tools/port_link.py links)")
    ap.add_argument("--inputs", type=int, default=INPUTS, help="oracle seeds per function (default %(default)s)")
    ap.add_argument("--jobs", type=int, default=12, help="oracle processes (default: up to %(default)s)")
    ap.add_argument("--oracle-budget", type=float, default=ORACLE_BUDGET,
                    help="wall-clock seconds the oracle spends on one function (default %(default)s)")
    ap.add_argument("--budget-pass", choices=["inconclusive", "accept"], default="inconclusive",
                    help="a lift that passed only after the budget cut the original's runs short (default %(default)s)")
    ap.add_argument("--budget-keep", help="manifest.json of a fully checked run: its accepted functions keep a pass "
                                          "that hit the budget")
    ap.add_argument("--mutants", type=int, default=0,
                    help="test the oracle: inject one fault into N accepted lifts and count how many it rejects")
    ap.add_argument("--small-out-counts", action=argparse.BooleanOptionalAction, default=True,
                    help="on an input the original did not end on (cut off, a fault, inconclusive), a callee's "
                         "made-up out-parameter word that the original compares with a non-constant or "
                         "scales into an address (a loop count, an index), and never dereferences, gets a value of "
                         f"0-{SMALL_COUNT - 1} instead of the seed's, in both runs (default on since round 10's A/B: "
                         "9 gained, none lost on 536; --no-small-out-counts as before)")
    ap.add_argument("--no-fuzz", action="store_true",
                    help="seeded inputs only (no mutated inputs after the seeds; the oracle before 2026-10-27)")
    ap.add_argument("-v", "--verbose", action="store_true", help="print each function's outcome")
    ap.add_argument("--debug", help="ADDR[,ADDR...]: lift only these and print every attempt, and the events of "
                                    "the first disagreeing input")
    ap.add_argument("--passthrough", action="store_true",
                    help=f"only list the src/lifted definitions that lose arguments on x86-64 -> {port_sweep.rel(PASSTHROUGH)}")
    ap.add_argument("--override", default="",
                    help="ADDR[,ADDR...]: also override these src/lifted definitions with a semantic lift (for a byte-mode"
                         " lift that is wrong on x86-64 for another reason, such as a data table read through a string"
                         " literal; until gen_lift is fixed)")
    ap.add_argument("--junk-scratch", action=argparse.BooleanOptionalAction, default=False,
                    help="track the registers a call leaves undefined (x9-x18, v16-v31, v8-v15's upper halves): an "
                         "input on which the original's compared argument, store, branch or result depends on one is "
                         "skipped (pcode_emu.Machine.junk_scratch; off by default: on round 10's 536-function check "
                         "it doubled the oracle time, 3,906 s against 1,873 s, for the same 506 accepted)")
    ap.add_argument("--no-overrides", action="store_true",
                    help="leave those definitions alone (by default each gets a semantic lift that overrides it, "
                         "added to the worklist unless --only or --top is given)")
    args = ap.parse_args()
    sys.stdout.reconfigure(line_buffering=True)  # progress lines appear as they happen in a log file
    if args.debug:
        args.only = args.debug
    t0 = time.time()
    out = Path(args.out) if args.out else PARTIAL_OUT if (args.only or args.top) else DEFAULT_OUT
    orig = asmdiff.Original(args.version)
    rows = callgraph.load_rows()
    af = abi_facts.AbiFacts(orig, rows)
    af.version = args.version
    af.complete(FACTS)  # (the one table gen_lift uses too)
    overrides: dict[int, str] = {}  # address -> the src/lifted file whose definition a semantic lift replaces
    if args.passthrough or not args.no_overrides:
        pt = passthrough(af, boot_reach(args.version, rows))
        PASSTHROUGH.parent.mkdir(parents=True, exist_ok=True)
        PASSTHROUGH.write_text(json.dumps(pt, indent=1) + "\n", encoding="utf-8")
        defs = sum(e["reads_ints"] > e["lift_ints"] or e["reads_floats"] > e["lift_floats"] for e in pt)
        print(f"passthrough: {len(pt)} src/lifted definitions lose arguments on x86-64 ({sum(e['boot'] for e in pt)} "
              f"on the boot path): {defs} read more argument registers than they declare, "
              f"{sum('calls' in e for e in pt)} make a call that drops one they hold -> {port_sweep.rel(PASSTHROUGH)}")
        if args.passthrough:
            af.save(FACTS)
            return 0
        overrides = {int(e["address"], 16): e["file"] for e in pt}
    forced = gen_lift.parse_only(args.override) if args.override else []
    for a in forced:
        overrides.setdefault(a, lifted_file(a))
    wl = gen_lift.parse_only(args.only) if args.only else worklist(Path(args.worklist)) if args.worklist \
        else slice_worklist(args.version, rows, args.slice)
    if args.top:
        wl = wl[:args.top]
    elif not args.only:
        listed = set(wl)
        wl += [a for a in sorted(overrides) if a not in listed]
    wl += [a for a in forced if a not in set(wl)]
    skip = gen_lift.defined_outside(Path("/nonexistent"))  # every definition in src/, src/lifted included
    hand = gen_lift.defined_outside(gen_lift.OUT)  # ... and outside src/lifted: never overridden
    outcome: dict[int, str] = {}
    todo = []
    for a in wl:
        if a in skip and not (a in overrides and a not in hand):
            outcome[a] = "skipped: defined in src/"
        elif a not in orig.sizes:
            # (no unwind entry: a 4-byte row that is a branch's alignment nop, or a linker `end`)
            outcome[a] = "skipped: not a function"
        elif orig.sizes[a] > MAX_SIZE:
            outcome[a] = "rejected: size cap"
        else:
            todo.append(a)
    overrides = {a: f for a, f in overrides.items() if a in skip and a not in hand and a in set(todo)}
    sizes = {a: orig.sizes.get(a, 0) for a in wl}
    print(f"port_lift: {len(wl)} functions in the worklist, {len(todo)} to lift"
          + (f" ({len(overrides)} of them overriding their src/lifted copy)" if overrides else ""))

    # 1-2. lift
    gen_lift.Lifter.facts = af.facts
    gen_lift.Lifter.shape = af.result_shape
    gen_lift.Lifter.main = af.result_main
    why: dict[int, tuple[int, str]] = {}
    lifted = gen_lift.lift_serial(orig, todo, why, OPTS)
    lifted_any = set().union(*lifted) if lifted else set()
    print(f"lifted: {len(lifted_any)} of {len(todo)} in at least one variant ({time.time() - t0:.0f} s)")

    # 3. compile for AArch64
    work = out.parent / (out.name + "_work")
    built = compile_attempts(lifted, work / "aarch64")
    compiled_any = set().union(*[c for _, c in built])
    print(f"compiled (AArch64): {len(compiled_any)} ({time.time() - t0:.0f} s)")
    objs = [o for o, _ in built if o]
    demangled = object_symbols(objs)
    import_by_name = {}
    for a, r in rows.items():
        if r["name"].startswith(callgraph.IMPORT_PREFIX):
            import_by_name.setdefault(r["name"][len(callgraph.IMPORT_PREFIX):], a)

    # Data imports a lift names (gen_lift: a GOT slot holding a symbol): the value the original reads
    # from its slot in the emulator's image (unrelocated, as pcode_emu.ImageMemory leaves it).
    data_imports = {r.sym: int.from_bytes(orig.img.data[off:off + 8], "little")
                    for off, r in orig.img.relocs.items() if r.sym and r.type in (257, 1025)}  # ABS64, GLOB_DAT
    mangled = {d: m for m, d in demangled.items()}

    def resolve(name: str) -> int | None:
        hit = asmdiff.name_address(asmdiff.strip_params(name))
        if hit is not None:
            return hit
        if name.split("(")[0] in import_by_name:
            return import_by_name[name.split("(")[0]]
        return data_imports.get(mangled.get(name, name))

    lo_paths: list[Path | None] = []
    words = set()
    for k, (o, _) in enumerate(built):
        if o is None:
            lo_paths.append(None)
            continue
        lo = pcode_emu.load_object(o, resolve, demangled)
        words |= lo.words
        p = work / "aarch64" / f"attempt_{k}.lo.pickle"
        with p.open("wb") as fh:
            pickle.dump(lo, fh)
        lo_paths.append(p)
    print(f"laid out {len([p for p in lo_paths if p])} objects ({time.time() - t0:.0f} s)")

    # 4. P-code and the oracle
    for a in compiled_any:
        code = orig.function(a)
        words |= {int.from_bytes(code[i:i + 4], "little") for i in range(0, len(code), 4)}
    db = pcode_db(words, out.parent / "pcode_cache.pickle")
    db_path = work / "pcode.pickle"  # this run's own copy for the workers (another run may replace the cache)
    with db_path.open("wb") as fh:
        pickle.dump(db, fh)
    jobs, void_only = [], set()
    for a in sorted(compiled_any):
        used = af.ret_used(a)  # here, so that the workers find it in the cache
        # A void lift of a function whose callers read its result would hand them garbage, and the
        # oracle compares no result for it. (Direct evidence, abi_facts.result_main: ret_used's
        # liveness also counts a float register a later callee's facts read, never written.)
        read = bool(af.result_main(a) or af.result_shape(a))
        attempts = [(k, ret_kind(lifted[k][a][0], used)) for k, (_, comp) in enumerate(built)
                    if a in comp and not (read and returns_nothing(lifted[k][a][0]))]
        if attempts:
            jobs.append((a, attempts))
        else:
            void_only.add(a)
    af.save(FACTS)
    print(f"facts: callers' use of {len(jobs)} results ({time.time() - t0:.0f} s)")
    # The longest first (size by attempts: a function no attempt passes runs them all), so the pool
    # does not end on a few long ones started last; results are keyed by address, the order is free.
    jobs.sort(key=lambda j: -orig.sizes.get(j[0], 0) * len(j[1]))
    keep = frozenset()
    if args.budget_keep:
        keep = frozenset(int(a, 16) for a, v in json.loads(Path(args.budget_keep).read_text(encoding="utf-8"))
                         ["functions"].items() if v["outcome"] == "accepted")
    ctx = (args.version, lo_paths, db_path, args.inputs, bool(args.debug), not args.no_fuzz, args.oracle_budget,
           args.budget_pass, keep, args.junk_scratch, args.small_out_counts)
    Oracle.small_counts = args.small_out_counts  # (this process's too: --mutants)
    pcode_emu.Machine.junk_scratch = args.junk_scratch  # (this process's oracles too: --mutants)
    accepted: dict[int, tuple[str, set[str]]] = {}
    info: dict[int, dict] = {}
    last_fail: dict[int, str] = {}
    nproc = 1 if args.debug or len(jobs) < 16 else min(os.cpu_count() or 1, args.jobs)
    if nproc == 1:
        _init_worker(*ctx)
        results = map(_check, jobs)
        pool = None
    else:
        import multiprocessing
        pool = multiprocessing.get_context("spawn").Pool(nproc, _init_worker, ctx)
        results = pool.imap_unordered(_check, jobs, chunksize=1)  # (one at a time: four long ones would share a worker)
    # Each function's oracle wall time and verdict as it finishes (written as it goes: an interrupted
    # run keeps what it decided, and the slow ones are named).
    out.mkdir(parents=True, exist_ok=True)
    timing = (out / "timing.tsv").open("w", encoding="utf-8")
    timing.write("address\tseconds\tverdict\tbudget_spent_in\n")
    for n, (a, k, inf, fail, debug, (secs, over)) in enumerate(results):
        if debug:
            print(debug)
        if k is not None:
            accepted[a] = lifted[k][a]
            info[a] = {"size": sizes[a], **inf}
        elif fail:
            last_fail[a] = fail
        timing.write(f"{a:x}\t{secs:.1f}\t{'accepted' if k is not None else fail[:120]}\t{over or ''}\n")
        timing.flush()
        if (n + 1) % 100 == 0:
            print(f"  oracle: {n + 1}/{len(jobs)} functions, {len(accepted)} accepted ({time.time() - t0:.0f} s)")
    timing.close()
    if pool:
        pool.close()
        pool.join()
    print(f"oracle: {len(accepted)} accepted of {len(compiled_any)} compiled ({time.time() - t0:.0f} s)")

    if args.mutants:
        used = {a: af.ret_used(a) for a in accepted}
        for line in mutation_test(args.mutants, accepted, orig, af, out, args.inputs, resolve, used, info, not args.no_fuzz):
            print(line)

    # 5. x86-64
    errors = write_host(out, accepted, info)
    for a in errors:
        del accepted[a]
    for a in todo:
        if a in accepted:
            outcome[a] = "accepted"
        elif a in errors:
            outcome[a] = "rejected: x86-64 compile error"
        elif a in last_fail:
            v = last_fail[a].split(":", 1)[0]
            outcome[a] = "rejected by the oracle" if v == "fail" else "inconclusive"
        elif a in void_only:
            outcome[a] = "rejected: only void lifts, and callers read the result"
        elif a in lifted_any:
            outcome[a] = "rejected: compile error (AArch64)"
        else:
            r = why.get(a, (0, "?"))[1]
            outcome[a] = f"rejected: {r}"
    report = table(sizes, outcome)
    print("\n".join(report))
    reasons = Counter(re.sub(r"input \d+: ", "", re.sub(r"0x[0-9a-f]+|\d+", "N", last_fail[a]))
                      for a in todo if a in last_fail and a not in accepted)
    print("oracle verdicts on rejected functions (first difference, numbers elided):")
    for r, c in reasons.most_common(25):
        print(f"  {c:5d}  {r}")
    if args.verbose:
        for a in wl:
            print(f"  {a:x} {sizes[a]:6d}  {outcome[a]}" + (f"  [{last_fail[a]}]" if a in last_fail and a not in accepted else ""))
    manifest = {
        "generator": GENERATOR, "sources": {s: blob(s) for s in SOURCES}, "version": args.version,
        "build_id": "646761F643AFEBB379EDD5E6A5151AF2CEF93DC1", "inputs": args.inputs, "fuzz": not args.no_fuzz,
        **({"junk_scratch": True} if args.junk_scratch else {}),
        "semantic_flags": SEMANTIC_FLAGS, "host_flags": host_flags()[1],
        "worklist": args.only or (port_sweep.rel(Path(args.worklist)) if args.worklist else f"slice {args.slice}"),
        "seconds": round(time.time() - t0),
        "functions": {f"{a:x}": {"outcome": outcome[a], "size": sizes[a], **info.get(a, {}),
                                 **({"detail": last_fail[a]} if a in last_fail and a not in accepted else {}),
                                 **({"error": errors[a]} if a in errors else {}),
                                 **({"overrides": overrides[a]} if a in overrides else {})} for a in wl},
        "report": report,
        "small_out_counts": bool(args.small_out_counts),  # (since round 10's review: on runs that did not end)
    }
    (out / "manifest.json").write_text(json.dumps(manifest, indent=1) + "\n", encoding="utf-8")
    if overrides:
        print(f"overrides: {len([a for a in overrides if a in accepted])} of {len(overrides)} src/lifted definitions "
              f"that lose arguments on x86-64 have an accepted semantic lift")
    print(f"{len(accepted)} semantic lifts in {port_sweep.rel(out)} (sources in src/, x86-64 objects in obj/,"
          f" manifest.json); {time.time() - t0:.0f} s")
    return 0


if __name__ == "__main__":
    sys.exit(main())
