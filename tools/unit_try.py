#!/usr/bin/env python3
"""Build a draft inside its translation unit, as the original compiled it, and diff the draft's functions.

A draft is compiled alone (tools/trymatch.py). Some near-misses differ only because of what the original's unit
held beside them: a function-local static whose distance from its guard is the size of the unit's other statics
sorted between them (AArch64 GlobalMerge merges a unit's statics into one block sorted by size, equal sizes in
the order the module created them; #644), or a tail call the compiler makes only when the callee is defined in
the same unit. This assembles the unit: every source under src/ that defines a function of the draft's unit
(tools/tu_map.py; found through tools/check.py's diff cache, else by `fn_<addr>` in the text), the draft, and
with --with-drafts the unit's other drafts, compiled as one module, then diffs the draft's functions the way
trymatch.py does.

How: each source is compiled to unoptimised LLVM IR with its own flags (`-disable-llvm-passes`, so its
`// build-flags:` and its declarations stay its own). A function that maps to an address outside the unit becomes
a declaration, as it was in the original, unless its source is mostly the unit's (a boundary tu_map.py has off);
a function the draft defines replaces another source's definition of it; an inline helper with no address stays
each source's own, under a private name, as when the sources are compiled apart; the generated reflection sources'
stand-ins for the unit's other statics (`refl_UnkStaticsUse_*`) are left out, since the real statics are there
(--keep-padding keeps them). Clang links the modules (`-mlink-bitcode-file`); the definitions and globals are then
put back in each source's own order, the sources interleaved by address (reorder()), and the module is compiled
with the project's flags (tools/buildcfg.py). Compiling one source this way gives the same object as compiling it
directly.

The report: the draft's functions as trymatch.py prints them (KIND, SHAPE, RELOC lines), then the rest of the
unit: how many of the unit's functions the assembly has (from src/, from drafts) and which are missing (-v; a
static of a missing function cannot be reproduced), and every unit function whose result differs from the one
its status in data/functions/ gives it alone (GAINED: matches only in the unit; LOST: matches only alone, usually a
source with a placeholder layout of the unit's statics). --minimal then finds the fewest sources the match needs.

A function that matches only here lands in a source of its unit beside what it needs (tools/drafts.py absorb, or
promote and move), not in a file of its own.

Usage:
  python tools/unit_try.py --version 2.1.0 drafts/game/UnkTU2553/fn_7100df492c.cpp
  python tools/unit_try.py --version 2.1.0 0x7100df492c --with-drafts -v   # a draft (or src file) by address
  python tools/unit_try.py --version 2.1.0 0x710015ddc0 --unit 180 --add src/game/UnkTU181/foo.cpp
  python tools/unit_try.py --version 2.1.0 src/game/CGameManager.cpp --only 0x7100df19c0 --minimal
Every compile (to IR, to bitcode, the link, the unit's object) has a time limit and a memory limit
(--compile-timeout, default limited.COMPILE_TIMEOUT; --compile-memory; tools/dread/limited.py), past which its
process tree is stopped: a source is then a build failure, and another draft left out, each with the limit's
reason in place of the compiler's error.
Exit status: 0 when every function of the draft matches in the unit, 1 otherwise, 2 on a build failure.
"""

from __future__ import annotations

import argparse
import csv
import dataclasses
import json
import os
import re
import sys
from concurrent.futures import ThreadPoolExecutor
from dataclasses import dataclass, field
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from dread import limited  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
INDEX = ROOT / "drafts" / "INDEX.csv"
QUIET = ["-Wno-unused-command-line-argument"]
NOPASSES = ["-Xclang", "-disable-llvm-passes"]
LIMITS = [limited.COMPILE_TIMEOUT, limited.COMPILE_MEMORY]   # (seconds, MiB) of every compile; main() sets them

# ---------------------------------------------------------------------------------------------
# Textual LLVM IR: the top-level entities this needs (no game data, no compiler; unit-tested)

NAME = r'(?:"(?:[^"\\]|\\.)*"|[-a-zA-Z$._0-9]+)'
DEFINE_NAME = re.compile(r"@(" + NAME + r")\(")
GLOBAL_LINE = re.compile(r"^@(" + NAME + r") = ")
ALIAS = re.compile(r"^@" + NAME + r" = (?:[a-z_]+ )*(?:alias|ifunc) ")
LINKAGE = re.compile(r"^(?:private|internal|available_externally|linkonce_odr|linkonce|weak_odr|weak|common|"
                     r"extern_weak|external)\s+")


def unquote(name: str) -> str:
    return name[1:-1] if name.startswith('"') else name


@dataclass
class Entity:
    """One top-level item of a module's text: `kind` is define, global or other; `name` the symbol, unquoted."""
    kind: str
    lines: list[str]
    name: str = ""


def parse(text: str) -> list[Entity]:
    """Split a module's text into its top-level items (a function body is one item, from `define` to `}`)."""
    out: list[Entity] = []
    lines = text.splitlines()
    i = 0
    while i < len(lines):
        line = lines[i]
        if line.startswith("define "):
            j = i
            while j < len(lines) and lines[j] != "}":
                j += 1
            m = DEFINE_NAME.search(line)
            out.append(Entity("define", lines[i:j + 1], unquote(m.group(1)) if m else ""))
            i = j + 1
            continue
        m = GLOBAL_LINE.match(line)
        if m and not ALIAS.match(line):
            out.append(Entity("global", [line], unquote(m.group(1))))
        else:
            out.append(Entity("other", [line]))
        i += 1
    return out


def render(entities: list[Entity]) -> str:
    return "\n".join(line for e in entities for line in e.lines) + "\n"


def declaration(header: str) -> str:
    """The `declare` line for a function definition's header line (`define ... {`)."""
    h = header.rstrip()
    if not h.startswith("define ") or not h.endswith("{"):
        raise ValueError(f"not a definition header: {header!r}")
    h = h[len("define "):-1].rstrip()
    h = LINKAGE.sub("", h)
    h = re.sub(r"\s+comdat(?:\(\$" + NAME + r"\))?", "", h)
    h = re.sub(r'\s+section\s+"[^"]*"', "", h)
    h = re.sub(r"\s+personality\s+.*$", "", h)
    h = re.sub(r"\s+!\S+\s+!\d+", "", h)
    return "declare " + h


def is_local(header: str) -> bool:
    """A definition only its own module sees (internal or private: the link renames a second one)."""
    return bool(re.match(r"(?:private|internal)\s", header[len("define "):]))


INLINE = re.compile(r"^define (?:linkonce_odr|linkonce|weak_odr|weak)\s")
PRIVATE = re.compile(r"\.unit\d+$")
REF = re.compile(r"@(" + NAME + r")")


def is_inline(header: str) -> bool:
    """A definition the link merges with another of the same name (linkonce or weak: inline functions, templates)."""
    return bool(INLINE.match(header))


def privatize(entities: list[Entity], names: set[str], suffix: str) -> list[Entity]:
    """The module with its definitions of `names` renamed `<name><suffix>` everywhere in it and taken out of their
    comdats, their linkage kept (so the compiler treats them as before). Each source then uses its own inline
    helpers, as when it is compiled alone, instead of the first one the link meets."""
    def rename(m: re.Match) -> str:
        raw = unquote(m.group(1))
        if raw not in names:
            return m.group(0)
        return "@" + (raw + suffix if not m.group(1).startswith('"') else f'"{raw}{suffix}"')

    out = []
    for e in entities:
        lines = [REF.sub(rename, line) if "@" in line else line for line in e.lines]
        if e.kind == "define" and e.name in names:
            lines[0] = re.sub(r"\s+comdat(?:\(\$" + NAME + r"\))?", "", lines[0])
            out.append(Entity("define", lines, e.name + suffix))
        else:
            out.append(Entity(e.kind, lines, e.name))
    return out


def drop_bodies(entities: list[Entity], names: set[str]) -> list[Entity]:
    """The module with the named functions' definitions turned into declarations."""
    return [Entity("other", [declaration(e.lines[0])]) if e.kind == "define" and e.name in names else e
            for e in entities]


ALIASEE = re.compile(r"^@" + NAME + r" = (?:[a-z_]+ )*alias .*@(" + NAME + r")\)*\s*$")
PADDING = "refl_UnkStaticsUse_"


def aliasees(entities: list[Entity]) -> set[str]:
    """The functions an alias of the module names (a definition an alias names cannot become a declaration)."""
    return {unquote(m.group(1)) for e in entities if e.kind == "other" for m in [ALIASEE.match(e.lines[0])] if m}


def owner(global_name: str, functions: list[str]) -> str | None:
    """The function a function-local static or its guard belongs to (`_ZZ<f>E...`, `_ZGVZ<f>E...` for `_Z<f>`):
    the longest such function among `functions`, or None."""
    for prefix in ("_ZGVZ", "_ZZ"):
        if global_name.startswith(prefix):
            rest = global_name[len(prefix):]
            best = None
            for f in functions:
                if f.startswith("_Z") and rest.startswith(f[2:] + "E") and (best is None or len(f) > len(best)):
                    best = f
            return best
    return None


def reorder(entities: list[Entity], fn_key: dict[str, int], origin: dict[str, tuple[int, int]],
            source_key: list[int], order: str = "merge") -> list[Entity]:
    """The merged module with its definitions and global variables in the original's order.

    `fn_key` gives a function of the unit its address; `origin` gives a symbol the source that made it and its
    place there (the link does not keep a source's order: it can put a guard before its object), and
    `source_key` each source its key (its first address in the unit). An item's key is its own address (a
    definition), its owner's (a function-local static or guard), else the key of the item of its own source
    before it (the source's key for its first). Definitions and globals fill their own slots; other items stay
    where they are.

    order `merge` (the default) keeps each source's own order and puts each item of a later source (by key) right
    after the last item already placed whose key is not greater than its own: the original made a unit's statics
    in the order its functions are defined, while its text is in the order the functions were first named, so a
    source that matches already holds the order its statics need, and a draft's statics go after those of the
    function before it in the original's text. `address` sorts every item by key; `link` puts the sources one
    after another, by key."""
    functions = [e.name for e in entities if e.kind == "define"]

    def keyed(kind: str, own) -> list[Entity]:
        items = [e for e in entities if e.kind == kind]
        queues: dict[int, list[tuple[int, int]]] = {}
        for n, e in enumerate(items):
            src, idx = origin.get(e.name, (-1, n))
            queues.setdefault(src, []).append((idx, n))
        keyed_q: dict[int, list[tuple[int, int]]] = {}
        for src, q in queues.items():
            last = source_key[src] if 0 <= src < len(source_key) else -1
            keyed_q[src] = []
            for _, n in sorted(q):
                k = own(items[n])
                last = last if k is None else k
                keyed_q[src].append((last, n))
        if order == "link":
            return [items[n] for src in sorted(keyed_q, key=lambda s: (s < 0, s)) for _, n in keyed_q[src]]
        if order == "address":
            flat = [(k, src if src >= 0 else len(source_key), pos, n)
                    for src, q in keyed_q.items() for pos, (k, n) in enumerate(q)]
            return [items[n] for *_, n in sorted(flat)]
        merged: list[tuple[int, int]] = []
        for src in sorted(keyed_q, key=lambda s: (s < 0, source_key[s] if 0 <= s < len(source_key) else 0, s)):
            cursor = 0
            for k, n in keyed_q[src]:
                after = max((i + 1 for i, (k2, _) in enumerate(merged) if k2 <= k), default=0)
                pos = max(cursor, after)
                merged.insert(pos, (k, n))
                cursor = pos + 1
        return [items[n] for _, n in merged]

    defines = keyed("define", lambda e: fn_key.get(e.name))
    globs = keyed("global", lambda e: fn_key.get(owner(e.name, functions) or ""))
    out, it = [], {"define": iter(defines), "global": iter(globs)}
    for e in entities:
        out.append(next(it[e.kind]) if e.kind in it else e)
    return out


# ---------------------------------------------------------------------------------------------
# Choosing the unit's sources (unit-tested on made-up maps)

def cached_addresses(version: str) -> dict[str, list[int]]:
    """Repository path of each source under src/ -> the addresses tools/check.py's diff cache maps it to."""
    cache = ROOT / "build" / "check" / version
    out: dict[str, list[int]] = {}
    if not cache.is_dir():
        return out
    for p in cache.rglob("*.o.diff.json"):
        rel = p.relative_to(cache).as_posix()[:-len(".o.diff.json")]
        try:
            entries = json.loads(p.read_text(encoding="utf-8")).get("entries", [])
        except (OSError, ValueError):
            continue
        for ext in (".cpp", ".c"):
            if (ROOT / "src" / (rel + ext)).is_file():
                out[f"src/{rel}{ext}"] = [e["address"] for e in entries]
                break
    return out


def unit_sources(by_source: dict[str, list[int]], texts: dict[str, str], start: int, end: int) -> list[str]:
    """The sources defining a function of [start, end): by the cache's addresses, and for a source the cache does
    not know, by a `fn_<addr>` of the range in its text (`texts`: path -> text, only for those)."""
    found = {s for s, addrs in by_source.items() if any(start <= a < end for a in addrs)}
    for s, text in texts.items():
        if s in by_source:
            continue
        if any(start <= int(m, 16) < end for m in re.findall(r"\bfn_(7[0-9a-fA-F]{9})\b", text)):
            found.add(s)
    return sorted(found)


def keeps_whole(addresses: list[int | None], start: int, end: int) -> bool:
    """Whether a source's functions outside the unit stay in the assembly: when at least half of the functions it
    defines that map to an address are in [start, end) (a file written for the unit, whose few others mark a
    boundary tools/tu_map.py has off), not when it spans many units (a generated or address-slice file)."""
    mapped = [a for a in addresses if a is not None]
    inside = sum(1 for a in mapped if start <= a < end)
    return bool(mapped) and inside * 2 >= len(mapped)


def draft_rows() -> list[dict]:
    with INDEX.open(newline="", encoding="utf-8") as fh:
        return list(csv.DictReader(fh))


# ---------------------------------------------------------------------------------------------
# Building

@dataclass
class Module:
    path: str                      # repository path (or absolute, outside it)
    role: str                      # subject, src, draft, add
    entities: list[Entity] = field(default_factory=list)
    defined: dict[str, int | None] = field(default_factory=dict)   # defined function -> address
    key: int = 0
    whole: bool = False            # its functions outside the unit stay too


def rel(p: Path) -> str:
    p = p.resolve()
    return p.relative_to(ROOT).as_posix() if p.is_relative_to(ROOT) else str(p)


def compile_error(cmd: list[str]) -> tuple[str | None, str | None]:
    """Why a compile under the limits (LIMITS) did not succeed: (None, None) when it did; (the limit's reason,
    None) when a limit stopped it (limited.run_or_reason()); (None, the compiler's error output) when it failed."""
    r, why = limited.run_or_reason(cmd, *LIMITS, text=True)
    if why:
        return why, None
    return None, None if r.returncode == 0 else r.stderr


def failure_text(what: str, why: str | None, err: str | None) -> str:
    """The BUILD FAILED report of a source: the limit's reason on its line, else the compiler's output under it."""
    return f"BUILD FAILED {what}: {why}\n" if why else f"BUILD FAILED {what}\n{err}"


def sort_outcomes(outcomes: list[tuple[str | None, str | None]], jobs: list[tuple[Path, str]]) -> list[bool] | None:
    """What emit_all() does with its compiles' outcomes (compile_error(), one per (path, role) of `jobs`): None,
    after a BUILD FAILED report for each, when a source that is not a draft did not compile (the unit cannot be
    assembled); else whether each compiled, another draft that did not being left out with why (the limit that
    stopped it, or that it does not compile: drafts are not built, so headers move on without them)."""
    failed = False
    for (why, err), (path, role) in zip(outcomes, jobs):
        if role != "draft" and (why or err is not None):
            print(failure_text(rel(path), why, err), end="")
            failed = True
    if failed:
        return None
    built = []
    for (why, err), (path, role) in zip(outcomes, jobs):
        built.append(not why and err is None)
        if not built[-1]:
            print(f"  left out: {rel(path)} ({why or 'does not compile'})")
    return built


def run(cmd: list[str], what: str) -> bool:
    why, err = compile_error(cmd)
    if why or err is not None:
        print(failure_text(what, why, err), end="")
        return False
    return True


def main() -> int:
    import asmdiff
    import buildcfg
    import check
    import tu_map

    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--version", required=True)
    ap.add_argument("subject", help="a draft or source file, or an address (its draft, else its src/ file)")
    ap.add_argument("--with-drafts", action="store_true", help="add the unit's other drafts")
    ap.add_argument("--unit", type=int, help="this unit of data/tu_map.csv instead of the subject's")
    ap.add_argument("--add", action="append", default=[], type=Path,
                    help="another source; all its functions count as the unit's (a boundary tu_map.py has off)")
    ap.add_argument("--exclude", action="append", default=[], type=Path, help="leave this source out")
    ap.add_argument("--keep-padding", action="store_true",
                    help="keep the generated reflection sources' stand-ins for the unit's other statics")
    ap.add_argument("--order", choices=["merge", "address", "link"], default="merge",
                    help="how the sources' functions and statics interleave (reorder(); default merge)")
    ap.add_argument("--only", action="append", default=[], metavar="ADDR",
                    help="judge only this function of the subject (repeatable; default all it defines)")
    ap.add_argument("--minimal", action="store_true",
                    help="after a match, find the fewest of the unit's sources it needs (where it should land)")
    ap.add_argument("--jobs", type=int, default=os.cpu_count() or 4, help="parallel compiles (default: all cores)")
    ap.add_argument("--out-dir", type=Path,
                    help="where the work goes (default build/unit_try/<version>/<subject's stem>)")
    ap.add_argument("-v", "--verbose", action="store_true", help="side-by-side disassembly; list missing functions")
    ap.add_argument("--no-reloc", action="store_true", help="skip the relocation target check")
    ap.add_argument("--compile-timeout", type=float, default=limited.COMPILE_TIMEOUT, metavar="SECONDS",
                    help="seconds one compile may take before its process tree is killed "
                         f"(default {limited.COMPILE_TIMEOUT:g}; tools/dread/limited.py)")
    ap.add_argument("--compile-memory", type=int, default=limited.COMPILE_MEMORY, metavar="MIB",
                    help="MiB each process of one compile may take "
                         f"(default {limited.COMPILE_MEMORY}; 0: no limit; tools/dread/limited.py)")
    args = ap.parse_args()
    LIMITS[:] = [args.compile_timeout, args.compile_memory]

    rows, _ = check.load_csv()
    by_name = check.csv_by_name(rows)
    by_source = cached_addresses(args.version)
    drafts = draft_rows()

    # The subject: a file, or an address's draft (else the src/ file the cache says defines it).
    subject_addr = None
    sp = Path(args.subject)
    if sp.suffix in (".cpp", ".c") and (sp.is_file() or (ROOT / sp).is_file()):
        subject = sp if sp.is_file() else ROOT / sp
        row = next((r for r in drafts if r["file"] == rel(subject)), None)
        subject_addr = int(row["address"], 16) if row else None
    else:
        subject_addr = tu_map.resolve_function(args.subject, tu_map.load_functions())
        row = next((r for r in drafts if int(r["address"], 16) == subject_addr), None)
        if row:
            subject = ROOT / row["file"]
        else:
            hit = next((s for s, a in by_source.items() if subject_addr in a), None)
            if hit is None:
                print(f"0x{subject_addr:x}: no draft in drafts/INDEX.csv and no source in the check cache")
                return 2
            subject = ROOT / hit

    out = args.out_dir or ROOT / "build" / "unit_try" / args.version / subject.stem
    out.mkdir(parents=True, exist_ok=True)

    # Compile the subject first: its defined functions give the unit when no address was given.
    def emit_all(jobs: list[tuple[Path, str]]) -> bool:
        """Compile sources to unoptimised IR, in parallel, and add them to `modules` in the given order. Another
        draft that no longer compiles (drafts are not built, so headers move on without them) is left out."""
        base = len(modules)
        lls = [out / f"{base + k:03d}_{path.stem}.ll" for k, (path, _) in enumerate(jobs)]

        def one(k: int) -> tuple[str | None, str | None]:
            path, role = jobs[k]
            return compile_error(buildcfg.cxx_command(path, lls[k], [*QUIET, *NOPASSES, "-S", "-emit-llvm"]))

        with ThreadPoolExecutor(args.jobs) as pool:
            built = sort_outcomes(list(pool.map(one, range(len(jobs)))), jobs)
        if built is None:
            return False
        for ok, (path, role), ll in zip(built, jobs, lls):
            if ok:
                modules.append(Module(rel(path), role, parse(ll.read_text(encoding="utf-8"))))
        return True

    modules: list[Module] = []
    if not emit_all([(subject, "subject")]):
        return 2
    texts: dict[str, str] = {}
    for p in sorted((ROOT / "src").rglob("*.c*")):
        r_ = rel(p)
        if p.suffix in (".cpp", ".c") and r_ not in by_source:
            texts[r_] = p.read_text(encoding="utf-8", errors="replace")

    def map_symbols(ms: list[Module]) -> None:
        syms = sorted({e.name for m in ms for e in m.entities if e.kind == "define"})
        full = asmdiff.demangle(syms, strip=False)
        for m in ms:
            names = {e.name: full.get(e.name, e.name).split("(")[0] for e in m.entities if e.kind == "define"}
            resolve = check.with_labels(check.resolver(by_name, names), full, m.path)
            # A local class's member (`_ZZ<f>E...`) demangles to a name that starts with its function's: no address.
            m.defined = {s: None if s.startswith("_ZZ") else resolve(s) for s in names}

    map_symbols(modules)
    if subject_addr is None:
        subject_addr = next((a for a in modules[0].defined.values() if a is not None), None)
    if subject_addr is None and args.unit is None:
        print(f"{modules[0].path}: defines no function that maps to an address; pass --unit")
        return 2
    umap = tu_map.load_map()
    unit = (next((u for u in umap if u["index"] == args.unit), None) if args.unit is not None
            else tu_map.find_unit(umap, subject_addr))
    if unit is None:
        print("no such unit")
        return 2
    start, end = unit["start_i"], unit["end_i"]
    hints = unit["class_hint"].split(";")[0] if unit["class_hint"] else "(no hint)"
    print(f"unit {unit['index']} ({hints}): {unit['start']}-{unit['end']}, {unit['functions']} functions")

    excluded = {rel(p) for p in args.exclude} | {modules[0].path}
    added = [rel(p) for p in args.add]
    srcs = [s for s in unit_sources(by_source, texts, start, end) if s not in excluded and s not in added]
    sibling = []
    if args.with_drafts:
        sibling = sorted({r["file"] for r in drafts if start <= int(r["address"], 16) < end
                          and r["file"] not in excluded and (ROOT / r["file"]).is_file()})
    if not emit_all([(ROOT / s, role) for role, group in (("src", srcs), ("add", added), ("draft", sibling))
                     for s in group]):
        return 2
    map_symbols(modules)

    # Which definitions stay: the unit's, and all of a source kept whole (the subject, an --add file, a source
    # with at least half its functions in the unit); of two definitions of one function, the first by role
    # (subject, src, add, draft). An internal helper with no address is each source's own (the link renames a
    # second one); a linkonce one is merged by the link.
    for m in modules:
        m.whole = m.role in ("subject", "add") or keeps_whole(list(m.defined.values()), start, end)
        outside = sum(1 for a in m.defined.values() if a is not None and not start <= a < end)
        if m.whole and outside and m.role != "subject":
            print(f"  kept whole: {m.path} ({outside} of its functions outside the unit)")

    def in_unit(m: Module, addr: int | None) -> bool:
        return m.whole or (addr is not None and start <= addr < end)

    # Of two definitions of one function of the unit, the first by role is kept. An inline helper (no address)
    # stays each source's own (privatize()), as when the sources are compiled apart: shared, the link would keep
    # the first one it meets for all, and a source that only declares it would see a body it never saw.
    taken: set[str | int] = set()
    for n, m in enumerate(modules):
        drop, private = set(), set()
        named = aliasees(m.entities)
        for e in m.entities:
            if e.kind != "define" or e.name in named:
                continue
            addr = m.defined.get(e.name)
            if PADDING in e.name and not args.keep_padding:
                drop.add(e.name)
            elif addr is not None and not in_unit(m, addr):
                drop.add(e.name)
            elif addr is None and is_inline(e.lines[0]):
                private.add(e.name)
            elif addr is not None or not is_local(e.lines[0]):
                ident = addr if addr is not None else e.name
                if ident in taken:
                    drop.add(e.name)
                taken.add(ident)
        m.entities = privatize(drop_bodies(m.entities, drop), private, f".unit{n}")
        m.defined = {s: a for s, a in m.defined.items() if s not in drop}
        keys = [a for a in m.defined.values() if a is not None and start <= a < end]
        m.key = min(keys) if keys else (subject_addr if m.role == "subject" and subject_addr else end)

    def to_bitcode(n: int) -> bool:
        ll = out / f"{n:03d}_edited.ll"
        ll.write_text(render(modules[n].entities), encoding="utf-8")
        return run(buildcfg.cxx_command(ll, ll.with_suffix(".bc"), [*QUIET, *NOPASSES, "-x", "ir", "-emit-llvm"]),
                   modules[n].path)

    with ThreadPoolExecutor(args.jobs) as pool:
        if not all(pool.map(to_bitcode, range(len(modules)))):
            return 2
    fn_key = {s: a for m in modules for s, a in m.defined.items() if a is not None and in_unit(m, a)}
    padded = {m.path for m in modules if any(PADDING in e.lines[0] for e in m.entities if e.kind == "other")}
    original = asmdiff.Original(args.version)
    only = {tu_map.resolve_function(a, tu_map.load_functions()) for a in args.only}
    mine = {s for s, a in modules[0].defined.items() if not only or a in only}

    empty = out / "unit.cpp"
    empty.write_text("", encoding="utf-8")

    def assemble(chosen: list[int], tag: str) -> Path | None:
        """Link the chosen modules (by index) in key order, put them in the original's order, compile."""
        order = sorted(chosen, key=lambda n: (modules[n].key, n))
        link = [a for n in order
                for a in ("-Xclang", "-mlink-bitcode-file", "-Xclang", str(out / f"{n:03d}_edited.bc"))]
        merged = out / f"{tag}_merged.ll"
        if not run(buildcfg.cxx_command(empty, merged, [*QUIET, *NOPASSES, "-S", "-emit-llvm", *link]), "the link"):
            return None
        origin: dict[str, tuple[int, int]] = {}
        for pos, n in enumerate(order):
            for idx, e in enumerate(modules[n].entities):
                if e.kind in ("define", "global"):
                    origin.setdefault(e.name, (pos, idx))
        final = out / f"{tag}.ll"
        keys = [modules[n].key for n in order]
        final.write_text(render(reorder(parse(merged.read_text(encoding="utf-8")), fn_key, origin, keys, args.order)),
                         encoding="utf-8")
        obj = out / f"{tag}.o"
        return obj if run(buildcfg.cxx_command(final, obj, [*QUIET, "-x", "ir"]), "the unit") else None

    def judge(obj: Path):
        """(results, status by address, reloc mismatches by address, names, full names, codes) of a unit object.
        A constructor's or destructor's address is looked for first in the source that calls it, so each
        function's relocations are resolved as from its own source."""
        funcs = asmdiff.read_object(obj)
        for f in funcs:   # a privatized helper goes by its own name again
            f.symbol = PRIVATE.sub("", f.symbol)
            f.relocs = {o: dataclasses.replace(r, symbol=PRIVATE.sub("", r.symbol)) for o, r in f.relocs.items()}
        results, names, full_names, targets = check.diff_with_targets(funcs, original, by_name,
                                                                      source=modules[0].path)
        defined = {f.symbol for f in funcs}
        path_of = {s: m.path for m in reversed(modules) for s in m.defined}
        at = {r.symbol: r.address for r in results}
        resolvers = {modules[0].path: targets}
        status: dict[int, bool] = {}
        bad: dict[int, list] = {}
        for res in results:
            ok = res.matching
            if res.matching and not args.no_reloc:
                src = path_of.get(res.symbol, modules[0].path)
                if src not in resolvers:
                    resolvers[src] = check.with_labels(check.target_resolver(by_name, full_names, at), full_names, src)
                rep = asmdiff.check_relocs(res, original, resolvers[src])
                rep.mismatches += check.special_mismatches(res, original, resolvers[src], full_names, src, defined)
                ok = not rep.mismatches
                bad[res.address] = rep.mismatches
            status[res.address] = ok
        return results, status, bad, names, full_names, {f.symbol: f.code for f in funcs}

    def subject_matches(chosen: list[int], tag: str = "minimal") -> bool:
        o = assemble(chosen, tag)
        if o is None:
            return False
        rs, st, *_ = judge(o)
        own = [st[r.address] for r in rs if r.symbol in mine]
        return bool(own) and all(own)

    everything = list(range(len(modules)))
    obj = assemble(everything, "unit")
    if obj is None:
        return 2
    results, status, bad, names, full_names, codes = judge(obj)

    def reloc_text(mm) -> str:
        return asmdiff.format_mismatch(mm, check.strip_params(full_names.get(mm.symbol, mm.symbol)))

    print(f"sources: {modules[0].path} with {len(srcs)} of src/"
          + (f", {len(added)} added" if added else "") + (f", {len(sibling)} drafts" if sibling else ""))
    matched = total = 0
    for res in results:
        if res.symbol not in mine:
            continue
        total += 1
        matched += status[res.address]
        st = "MATCH" if res.matching else f"{res.score:5.1%}"
        print(f"{st:>6}  {res.address:#x}  {names.get(res.symbol, res.symbol)}  "
              f"orig {res.orig_size} B, ours {res.our_size} B, {len(res.diff_insns)} differing insns")
        if not res.bytes_match:
            print(f"  KIND   {asmdiff.classify(original.function(res.address), codes[res.symbol])}")
            print(f"  SHAPE  {asmdiff.structure(original.function(res.address), codes[res.symbol])}")
        if args.verbose and not res.matching:
            asmdiff.print_side_by_side(res, original, codes[res.symbol])
        for mm in bad.get(res.address, []):
            print(f"  RELOC  {reloc_text(mm)}")

    unit_fns = [a for a in (int(r["address"], 16) for r in rows.values()) if start <= a < end]
    have = {a for m in modules for a in m.defined.values() if a is not None and start <= a < end}
    from_drafts = {a for m in modules if m.role == "draft" for a in m.defined.values() if a is not None}
    missing = sorted(set(unit_fns) - have)
    print(f"unit: {len(have)} of {len(unit_fns)} functions present ({len(have & from_drafts)} from drafts), "
          f"{len(missing)} missing")
    if args.verbose and missing:
        print("  missing: " + ", ".join(f"{a:#x} ({rows[f'0x{a:x}']['size'] if f'0x{a:x}' in rows else '?'} B)"
                                        for a in missing))
    alone = {int(a, 16): r["status"] == "O" for a, r in rows.items() if r["status"] in ("O", "m", "M", "W")}
    path_of = {s: m.path for m in reversed(modules) for s in m.defined}
    for res in results:
        a = res.address
        if a not in alone or alone[a] == status[a] or not start <= a < end or res.symbol in mine:
            continue
        why = "matches only in the unit" if status[a] else "matches alone, not here"
        if not status[a] and path_of.get(res.symbol) in padded:
            why += "; its source's stand-ins for the unit's statics are left out (--keep-padding)"
        print(f"  {'GAINED' if status[a] else 'LOST':6}  {a:#x}  {names.get(res.symbol, res.symbol)}  ({why})")
        if args.verbose and not status[a] and not res.matching:
            asmdiff.print_side_by_side(res, original, codes[res.symbol])
        elif args.verbose and not status[a]:
            for mm in bad.get(a, []):
                print(f"    RELOC  {reloc_text(mm)}")
    print(f"{matched}/{total} of the subject's functions match in the unit")
    ok = bool(total) and matched == total

    if args.minimal and ok:
        # The fewest sources the match needs: each one alone with the subject first, then one at a time out.
        others = everything[1:]
        need = None
        if subject_matches([0]):
            need = []
        if need is None:
            with ThreadPoolExecutor(args.jobs) as pool:
                alone_ok = list(pool.map(lambda n: subject_matches([0, n], f"minimal_{n:03d}"), others))
            need = next(([n] for n, good in zip(others, alone_ok) if good), None)
        if need is None:
            need = list(others)
            for n in others:
                trial = [k for k in need if k != n]
                if subject_matches([0, *trial]):
                    need = trial
        print("needs: " + (", ".join(modules[n].path for n in need) if need else "nothing beside it"))
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
