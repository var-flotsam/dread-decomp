#!/usr/bin/env python3
# FROZEN (owner, 2026-12-15, friction audit B55): this is the class-prefix gate of tools/name_batch.py, which does
# not run (owner, 2026-12-04). No further hardening until API runs resume. Keep it importable; do not extend it.
"""Is a function named `Class_Method` shown to be a method of `Class`?

The audits of the inferred names (PR #708 and the one after it) found one failure above all others: a class
prefix the function does not earn. A template container's instantiation named for the class whose unit it
landed in, a runtime component's method named for its `CCharClass`, a base class's method named for the derived
class the reader met it in, a movement state's method named `CParams_`. This reads every `inferred` name of
data/names.csv that starts with a class the binary names (a reflected type, an RTTI class, a class of
data/class_members.csv) and sorts the evidence for the prefix into classes:

  a  the function sits in a virtual table that other names tie to the class: a neighbour in the table carries
     the same class, or a class related to it through the reflected parents in the direction the tables allow
     (a function held by more tables is the more basic one), no neighbour contradicts it, and the function is
     not in more tables than the class has reflected subclasses
  b  the first parameter of its definition is typed as the class (or as a view data/member_names.csv records
     for the class) and the highest offset reached through it fits the class's reflected size
  c  reflection registers it under the class: it is the static initialiser of a unit tools/tu_map.py names
     for the class, it sits in a table beside the class's generated `refl_` functions, or only those call it
  d  none of these

A name can hold several (`ab`); the first letter is its class in the counts. Flags say why a class was not
reached, or what else to look at:

  container-verb, container-ctor   Reserve, Shrink, Truncate, PushBack, Resize, Clear, Grow; a constructor,
                                   destructor or copy of a Vector, Array, Dictionary, Map or List
  no-caller-in-unit(N)             N direct callers, none in the function's own unit
  ambiguous-class(N)               N classes share the prefix (the nested `CParams` of every movement state)
  in-table, table-conflict:X       in a table without support; a neighbour named for an unrelated class X, or
                                   for a relative on the wrong side
  more-tables-than-subclasses(N>M) held by N tables while the class and its reflected subclasses make M
  typed-as:X                       the first parameter is another known class
  exceeds-class-size(0xA>0xB)      the view reaches past the class's reflected size
  view-fits, view-in-own-range     a view that fits the class; one that also reaches past the parent's size
  view-unsized, untyped-param, no-class-param, no-definition
  unit-init-not-class              a unit's static initialiser, of a unit named for other classes

The highest offset is read from the source text: `self->field_0x..` in the body, and the extent of the view
struct (its `pad_0x..[..]` and `field_0x..` members, `// 0x..` offset comments, a `static_assert` on its
size). It is a lower bound. Virtual tables come from tools/vtables.py (run it first), callers from the Ghidra
export (direct calls only). A report, not a gate: (d) is where to read, not a verdict.

Usage:
  python tools/name_prefix_check.py --version 2.1.0                   # the table (TSV) and the counts
  python tools/name_prefix_check.py --version 2.1.0 --out FILE        # write the table to FILE
  python tools/name_prefix_check.py --version 2.1.0 --origin          # also the pull request that added each name
  python tools/name_prefix_check.py --version 2.1.0 --only d          # rows of one evidence class
Standard library only; --origin reads git history.
"""

from __future__ import annotations

import argparse
import csv
import io
import re
import subprocess
import sys
from collections import Counter, defaultdict
from dataclasses import dataclass, field
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from dread.paths import DATA, ROOT  # noqa: E402

COLUMNS = ["address", "name", "class", "evidence", "flags"]
GENERATED_SOURCES = ("reflection", "rtti")
BIG_TABLE = 600          # longer runs of function pointers are registration tables (.init_array), not classes
VERB = re.compile(r"(Reserve|Shrink|Truncate|PushBack|Resize|Clear|Grow)(?![a-z])")
CONTAINER = re.compile(r"(Vector|Array|Dictionary|Map|List)s?(?![a-z])")
LIFETIME = re.compile(r"(Construct|Ctor|Destroy|Destruct|Dtor|Copy|Init|Free|Release)(?![a-z])")
QUALIFIERS = frozenset("const volatile struct class union enum typename unsigned signed restrict __restrict".split())
PRIMITIVES = frozenset("""void bool char short int long float double u8 u16 u32 u64 s8 s16 s32 s64 f32 f64 size_t
uintptr_t intptr_t UnkNoArg""".split())
HEX = r"0x[0-9a-fA-F]+"


@dataclass
class Class:
    name: str                      # the last component: CActor
    size: int | None = None
    parent: str | None = None
    count: int = 1                 # how many qualified types share the last component


@dataclass
class Row:
    address: int
    name: str
    cls: str
    evidence: str
    flags: list[str] = field(default_factory=list)


# ---------------------------------------------------------------------------------------------
# Classes and names

def short(qualified: str) -> str:
    """The last component of a qualified type, template arguments left alone: a::b::C -> C."""
    depth, cut = 0, 0
    for i, ch in enumerate(qualified):
        if ch == "<":
            depth += 1
        elif ch == ">":
            depth -= 1
        elif ch == ":" and depth == 0:
            cut = i + 1
    return qualified[cut:].strip()


def load_classes(type_rows: list[dict], extra: list[str] = ()) -> dict[str, Class]:
    """Classes by last component. `type_rows` are data/reflection_types.csv rows; `extra` are qualified names
    known from elsewhere (RTTI, data/class_members.csv), without a size."""
    out: dict[str, Class] = {}
    for r in type_rows:
        if r.get("kind") == "pointer" or "<" in r["type"]:
            continue
        s = short(r["type"])
        size = int(r["size"], 16) if r.get("size") else None
        parent = short(r["parent"]) if r.get("parent") else None
        if s in out:
            out[s].count += 1
            out[s].size = out[s].parent = None
        else:
            out[s] = Class(s, size, parent)
    for q in extra:
        s = short(q)
        if s and "<" not in s and s not in out:
            out[s] = Class(s)
    return out


def split_name(name: str, classes: dict[str, Class]) -> tuple[str, str] | None:
    """(class, rest) when the name starts with a known class: `A::C::Method`, or `C_Method` with the longest
    class that is a prefix. None for a free function's name."""
    if "::" in name:
        qual, rest = name.rsplit("::", 1)
        s = short(qual)
        return (s, rest) if s in classes and rest else None
    parts = name.split("_")
    for n in range(len(parts) - 1, 0, -1):
        cls = "_".join(parts[:n])
        if cls in classes and all(parts[n:]):
            return cls, "_".join(parts[n:])
    return None


def ancestors(cls: str, classes: dict[str, Class]) -> list[str]:
    out, seen = [], {cls}
    c = classes.get(cls)
    while c and c.parent and c.parent not in seen:
        out.append(c.parent)
        seen.add(c.parent)
        c = classes.get(c.parent)
    return out


def subclass_counts(classes: dict[str, Class]) -> dict[str, int]:
    """Class -> how many reflected classes descend from it."""
    out: Counter = Counter()
    for c in classes:
        for a in ancestors(c, classes):
            out[a] += 1
    return out


def container_flags(rest: str) -> list[str]:
    flags = []
    if VERB.search(rest):
        flags.append("container-verb")
    if CONTAINER.search(rest) and LIFETIME.search(rest):
        flags.append("container-ctor")
    return flags


# ---------------------------------------------------------------------------------------------
# The source text: definitions, first parameters, view extents

def strip_comments(text: str) -> str:
    """Comments blanked out, every offset kept."""
    def blank(m: re.Match) -> str:
        return re.sub(r"[^\n]", " ", m.group(0))
    return re.sub(r"//[^\n]*|/\*.*?\*/", blank, text, flags=re.S)


def matching(text: str, start: int, open_: str = "(", close: str = ")") -> int:
    """The index of the bracket that closes the one at `start`, or -1."""
    depth = 0
    for i in range(start, len(text)):
        if text[i] == open_:
            depth += 1
        elif text[i] == close:
            depth -= 1
            if depth == 0:
                return i
    return -1


def find_definition(code: str, name: str) -> tuple[str, str] | None:
    """(parameter list, body) of the definition of `name` in comment-free `code`; None when it only declares or
    calls it."""
    for m in re.finditer(rf"(?<![\w:]){re.escape(name)}\s*\(", code):
        close = matching(code, m.end() - 1)
        if close < 0:
            continue
        tail = re.match(r"\s*(?:const\b\s*)?(?:noexcept\b\s*)?\{", code[close + 1:])
        if not tail:
            continue
        brace = close + tail.end()
        end = matching(code, brace, "{", "}")
        return code[m.end():close], code[brace:end + 1 if end >= 0 else len(code)]
    return None


def first_param(params: str) -> tuple[str, bool, str] | None:
    """(type, is a pointer or reference, parameter name) of the first parameter; None when there is none."""
    depth, cut = 0, len(params)
    for i, ch in enumerate(params):
        if ch in "<([":
            depth += 1
        elif ch in ">)]":
            depth -= 1
        elif ch == "," and depth == 0:
            cut = i
            break
    first = params[:cut].split("=")[0].strip()
    tokens = [t for t in re.findall(r"[A-Za-z_]\w*(?:::[A-Za-z_]\w*)*", first) if t not in QUALIFIERS]
    if not tokens or first == "void":
        return None
    name = tokens[-1] if len(tokens) > 1 else ""
    return tokens[0], "*" in first or "&" in first, name


def struct_bodies(text: str, code: str) -> dict[str, str]:
    """Struct name -> its body, comments kept (they carry the offsets), for the definitions in one file."""
    out = {}
    for m in re.finditer(r"\b(?:struct|class|union)\s+([A-Za-z_]\w*)\s*(?:final\s*)?(?::[^{;()]*)?\{", code):
        end = matching(code, m.end() - 1, "{", "}")
        if end > 0:
            out.setdefault(m.group(1), text[m.end():end])
    return out


def struct_extent(body: str) -> int | None:
    """One past the highest offset a view's text shows; None when it shows none (an empty tag struct)."""
    best = None

    def seen(v: int) -> None:
        nonlocal best
        best = v if best is None or v > best else best
    for m in re.finditer(rf"\bpad_({HEX})\s*\[\s*({HEX}|\d+)\s*\]", body):
        seen(int(m.group(1), 16) + int(m.group(2), 0))
    for m in re.finditer(rf"\b(?:field|unk|pad|m)_({HEX})\b", body):
        seen(int(m.group(1), 16) + 1)
    for m in re.finditer(rf"(?://|/\*)\s*\+?({HEX})\s*(?:\*/|[:,;]|\s|$)", body, flags=re.M):
        seen(int(m.group(1), 16) + 1)
    return best


def asserted_sizes(code: str) -> dict[str, int]:
    return {m.group(1): int(m.group(2), 0)
            for m in re.finditer(rf"static_assert\s*\(\s*sizeof\s*\(\s*([A-Za-z_]\w*)\s*\)\s*==\s*({HEX}|\d+)", code)}


def touched(body: str, param: str) -> int | None:
    """One past the highest `param->field_0x..` offset in a function body."""
    if not param:
        return None
    offs = [int(m.group(1), 16) + 1
            for m in re.finditer(rf"\b{re.escape(param)}\s*->\s*(?:field|unk|pad|m)_({HEX})\b", body)]
    return max(offs) if offs else None


@dataclass
class Definition:
    path: str
    param_type: str | None        # None: no parameter
    pointer: bool
    extent: int | None            # one past the highest offset shown for the first parameter


class Sources:
    """The hand-written sources, read once: where each wanted name is defined, and every struct's extent."""

    def __init__(self, files: dict[str, str], wanted: set[str]):
        self.definitions: dict[str, Definition] = {}
        self.extents: dict[str, int] = {}          # struct -> the largest extent any file shows for it
        local: dict[str, dict[str, int]] = {}
        pending = []
        lasts = {n.rsplit("::", 1)[-1]: n for n in wanted}
        for path, text in files.items():
            code = strip_comments(text)
            sizes = asserted_sizes(code)
            mine = {}
            for name, body in struct_bodies(text, code).items():
                e = struct_extent(body)
                if name in sizes:
                    e = sizes[name]
                if e is not None:
                    mine[name] = e
            for name, e in sizes.items():
                mine.setdefault(name, e)
            for name, e in mine.items():
                self.extents[name] = max(e, self.extents.get(name, 0))
            local[path] = mine
            if not path.endswith((".cpp", ".c", ".cc")):
                continue
            for ident in set(re.findall(r"[A-Za-z_]\w*", code)) & set(lasts):
                name = lasts[ident]
                if name in self.definitions:
                    continue
                found = find_definition(code, name)
                if found:
                    pending.append((name, path, found))
                    self.definitions[name] = Definition(path, None, False, None)
        for name, path, (params, body) in pending:
            p = first_param(params)
            if p is None:
                continue
            ptype, pointer, pname = p
            ptype = short(ptype)
            ext = [e for e in (touched(body, pname), local[path].get(ptype, self.extents.get(ptype))) if e is not None]
            self.definitions[name] = Definition(path, ptype, pointer, max(ext) if ext else None)


def param_evidence(d: Definition | None, cls: str, classes: dict[str, Class],
                   views: dict[str, str]) -> tuple[bool, list[str]]:
    """(evidence b holds, flags) for a definition's first parameter."""
    if d is None:
        return False, ["no-definition"]
    if d.param_type is None or not d.pointer and d.param_type in PRIMITIVES:
        return False, ["no-class-param"]
    if d.param_type == "void":
        return False, ["untyped-param"]
    if d.param_type in PRIMITIVES:
        return False, ["no-class-param"]
    c = classes[cls]
    over = c.size is not None and d.extent is not None and d.extent > c.size
    big = [f"exceeds-class-size(0x{d.extent:x}>0x{c.size:x})"] if over else []
    if d.param_type == cls or views.get(d.param_type) == cls:
        return not over and c.count == 1, big
    if d.param_type in classes or d.param_type in views:
        return False, [f"typed-as:{views.get(d.param_type, d.param_type)}"]
    if over:
        return False, big
    if c.size is None or d.extent is None:
        return False, ["view-unsized"]
    parent = classes.get(c.parent) if c.parent else None
    if parent and parent.size is not None and d.extent > parent.size:
        return False, ["view-in-own-range"]
    return False, ["view-fits"]


# ---------------------------------------------------------------------------------------------
# Virtual tables

class Tables:
    """tools/vtables.py's slots with the classes other names give their functions.

    `fn_class`: function -> (class, generated) for every function whose name carries a class."""

    def __init__(self, slots: list[dict], fn_class: dict[int, tuple[str, bool]]):
        self.tables: dict[int, list[int]] = defaultdict(list)
        for s in slots:
            self.tables[s["table"]].append(s["function"])
        self.fn_class = fn_class
        self.of: dict[int, set[int]] = defaultdict(set)
        for t, fns in self.tables.items():
            for f in fns:
                self.of[f].add(t)
        # A table with a generated refl_ function is a reflection table of operations, not a class's own.
        self.reflection = {t for t, fns in self.tables.items()
                           if any(fn_class.get(f, ("", False))[1] for f in fns)}

    def virtual(self, fn: int) -> set[int]:
        return {t for t in self.of.get(fn, ()) if t not in self.reflection and len(self.tables[t]) <= BIG_TABLE}

    def registered(self, fn: int, cls: str) -> bool:
        """In a reflection table beside the class's generated functions."""
        return any(self.fn_class.get(f) == (cls, True) for t in self.of.get(fn, ()) if t in self.reflection
                   for f in self.tables[t])


def table_evidence(fn: int, cls: str, tables: Tables, classes: dict[str, Class],
                   subclasses: dict[str, int]) -> tuple[bool, list[str]]:
    """(evidence a holds, flags)."""
    mine = tables.virtual(fn)
    if not mine:
        return False, []
    flags = []
    c = classes[cls]
    if c.count == 1 and (c.parent or subclasses.get(cls)) and len(mine) > 1 + subclasses.get(cls, 0):
        flags.append(f"more-tables-than-subclasses({len(mine)}>{1 + subclasses.get(cls, 0)})")
    up = set(ancestors(cls, classes))
    agree, conflict = set(), set()
    for t in mine:
        for g in tables.tables[t]:
            other = tables.fn_class.get(g, ("", False))[0]
            if g == fn or not other:
                continue
            if other == cls:
                agree.add(g)
                continue
            if other not in classes or classes[other].count != 1 or c.count != 1:
                continue
            theirs = tables.virtual(g)
            if other in up:                       # the neighbour is named for a base: it may not sit in fewer tables
                (conflict if theirs < mine else agree).add(other if theirs < mine else g)
            elif cls in ancestors(other, classes):  # named for a subclass: it may not sit in more tables
                (conflict if theirs > mine else agree).add(other if theirs > mine else g)
            elif up or ancestors(other, classes):
                conflict.add(other)
    if conflict:
        flags.append("table-conflict:" + "+".join(sorted(conflict)[:3]))
    if flags or not agree:
        return False, ["in-table"] + flags
    return True, []


# ---------------------------------------------------------------------------------------------
# Classification

@dataclass
class Context:
    classes: dict[str, Class]
    subclasses: dict[str, int]
    tables: Tables
    sources: Sources
    views: dict[str, str]                      # view struct -> class (data/member_names.csv)
    unit_of: object                            # address -> (unit index, init_fn or None, [class hints]) or None
    callers: dict[int, list[int]]
    generated: dict[int, str]                  # function with a generated name -> its class


def classify(address: int, name: str, ctx: Context, defined_as: str | None = None) -> Row | None:
    """The row for one inferred name; None when the name does not start with a known class. `defined_as`: the
    name the definition carries in the sources now, when that is not `name` (a proposal not yet applied: its
    placeholder)."""
    parts = split_name(name, ctx.classes)
    if parts is None:
        return None
    cls, rest = parts
    flags = container_flags(rest)
    c = ctx.classes[cls]
    if c.count > 1:
        flags.append(f"ambiguous-class({c.count})")
    a, why = table_evidence(address, cls, ctx.tables, ctx.classes, ctx.subclasses)
    flags += why
    b, why = param_evidence(ctx.sources.definitions.get(defined_as or name), cls, ctx.classes, ctx.views)
    flags += why
    unit = ctx.unit_of(address)
    callers = [x for x in ctx.callers.get(address, ()) if x != address]
    reg = False
    if unit and unit[1] == address:
        reg = cls in unit[2]
        if not reg:
            flags.append("unit-init-not-class")
    reg = reg or ctx.tables.registered(address, cls)
    reg = reg or bool(callers) and all(ctx.generated.get(x) == cls for x in callers)
    if callers and unit and not any((ctx.unit_of(x) or (None,))[0] == unit[0] for x in callers):
        flags.append(f"no-caller-in-unit({len(callers)})")
    evidence = "".join(k for k, ok in (("a", a), ("b", b), ("c", reg)) if ok) or "d"
    return Row(address, name, cls, evidence, flags)


def flag_kind(flag: str) -> str:
    """A flag without its detail: `typed-as:CFoo` -> `typed-as`, `ambiguous-class(2)` -> `ambiguous-class`."""
    return re.sub(r"[(:].*", "", flag)


def facts(address: int, cls: str, ctx: Context, defined_as: str) -> dict:
    """What a reader needs to say what `this` is: the class's reflected size, the first parameter's type and the
    extent its view shows (a lower bound), and the units of the direct callers (index and first class hint)."""
    c = ctx.classes.get(cls)
    d = ctx.sources.definitions.get(defined_as)
    units = []
    for x in sorted(set(ctx.callers.get(address, ())) - {address}):
        u = ctx.unit_of(x)
        label = f"unit {u[0]} ({u[2][0] if u[2] else 'no class name'})" if u else "no unit"
        if label not in units:
            units.append(label)
    return {"class_size": c.size if c else None, "param_type": d.param_type if d else None,
            "pointer": d.pointer if d else False, "extent": d.extent if d else None,
            "defined": d is not None, "callers": len(set(ctx.callers.get(address, ())) - {address}),
            "caller_units": units}


def origins(history: list[tuple[str, dict[str, str]]], current: dict[str, str]) -> dict[str, str]:
    """address -> the label of the commit that added its current name. `history` is oldest first:
    (label, address -> name at that commit)."""
    out: dict[str, str] = {}
    before: dict[str, str] = {}
    for label, names in history:
        for addr, name in names.items():
            if before.get(addr) != name and current.get(addr) == name:
                out[addr] = label
        before = names
    return out


# ---------------------------------------------------------------------------------------------
# Loading the repository's data

def read_csv(path: Path) -> list[dict]:
    with path.open(newline="", encoding="utf-8") as fh:
        return list(csv.DictReader(fh))


def git(*args: str) -> str:
    return subprocess.run(["git", *args], cwd=ROOT, capture_output=True, text=True, encoding="utf-8",
                          check=True).stdout


def git_history(rev: str) -> list[tuple[str, dict[str, str]]]:
    out = []
    log = git("log", "--first-parent", "--reverse", "--format=%H%x09%s", rev, "--", "data/names.csv")
    for line in log.splitlines():
        commit, subject = line.split("\t", 1)
        m = re.match(r"Merge pull request #(\d+) from \S+?/(\S+)", subject)
        label = f"#{m.group(1)} {m.group(2)}" if m else f"{commit[:9]} {subject[:60]}"
        rows = csv.DictReader(io.StringIO(git("show", f"{commit}:data/names.csv")))
        out.append((label, {r["address"]: r["name"] for r in rows}))
    return out


def build_context(version: str, wanted: set[str]) -> Context:
    import callgraph
    import rename
    import tu_map
    import vtables
    from dread import functions

    frows = {int(r["address"], 16): r for r in functions.rows()}
    extra = [r["name"].rsplit("::", 1)[0] for r in frows.values() if r["name_source"] == "rtti" and "::" in r["name"]]
    members = DATA / "class_members.csv"
    if members.is_file():
        extra += [r["class"] for r in read_csv(members)]
    classes = load_classes(read_csv(DATA / "reflection_types.csv"), extra)
    fn_class: dict[int, tuple[str, bool]] = {}
    generated: dict[int, str] = {}
    for a, r in frows.items():
        if r["name_source"] in GENERATED_SOURCES and "::" in r["name"] and "<" not in r["name"]:
            s = short(r["name"].rsplit("::", 1)[0])
            if s in classes:
                generated[a] = s
                if r["name_source"] == "reflection":
                    fn_class[a] = (s, True)
                else:
                    fn_class[a] = (s, False)
        elif r["name_source"] == "inferred":
            parts = split_name(r["name"], classes)
            if parts:
                fn_class[a] = (parts[0], False)
    units = tu_map.load_map()
    starts = tu_map.unit_starts(units)

    def unit_of(address: int):
        u = tu_map.find_unit(units, address, starts)
        if not u:
            return None
        init = int(u["init_fn"], 16) if u["init_fn"] else None
        return u["index"], init, [short(h) for h in u["class_hint"].split(";") if h]
    files = {}
    for p in rename.tracked_files():
        if p.startswith(("src/", "include/")):
            files[p] = (ROOT / p).read_text(encoding="utf-8", errors="replace")
    views = {}
    names = DATA / "member_names.csv"
    if names.is_file():
        views = {r["struct"]: short(r["class"]) for r in read_csv(names) if r["struct"] != short(r["class"])}
    _, callers = callgraph.CallGraph(version).collapsed()
    return Context(classes, subclass_counts(classes), Tables(vtables.read(version), fn_class),
                   Sources(files, wanted), views, unit_of, callers, generated)


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--version", required=True)
    ap.add_argument("--out", help="write the table here instead of printing it")
    ap.add_argument("--origin", action="store_true", help="add the pull request (or commit) that added each name")
    ap.add_argument("--rev", default="HEAD", help="with --origin: the history to read (default HEAD)")
    ap.add_argument("--only", help="print only rows whose evidence starts with this letter")
    args = ap.parse_args()

    named = [r for r in read_csv(DATA / "names.csv") if r["name_source"] == "inferred"]
    ctx = build_context(args.version, {r["name"] for r in named})
    rows = [row for r in named if (row := classify(int(r["address"], 16), r["name"], ctx))]
    origin = origins(git_history(args.rev), {r["address"]: r["name"] for r in named}) if args.origin else {}
    shown = [r for r in rows if not args.only or r.evidence.startswith(args.only)]
    out = open(args.out, "w", newline="", encoding="utf-8") if args.out else sys.stdout
    w = csv.writer(out, delimiter="\t", lineterminator="\n")
    w.writerow(COLUMNS + (["origin"] if args.origin else []))
    for r in shown:
        addr = f"0x{r.address:x}"
        w.writerow([addr, r.name, r.cls, r.evidence, ",".join(r.flags)] + ([origin.get(addr, "")] if args.origin else []))
    if args.out:
        out.close()

    log = sys.stderr if not args.out else sys.stdout
    print(f"{len(named)} inferred names; {len(rows)} start with a known class, {len(named) - len(rows)} do not", file=log)
    by = Counter(r.evidence[0] for r in rows)
    print("evidence: " + ", ".join(f"{k} {by[k]}" for k in "abcd"), file=log)
    kinds = Counter(re.sub(r"[(:].*", "", f) for r in rows for f in r.flags)
    print("flags: " + ", ".join(f"{k} {v}" for k, v in kinds.most_common()), file=log)
    if args.origin:
        per: dict[str, Counter] = defaultdict(Counter)
        for r in rows:
            per[origin.get(f"0x{r.address:x}", "?")][r.evidence[0]] += 1
        print("origin\ta\tb\tc\td", file=log)
        for label, c in sorted(per.items(), key=lambda kv: -sum(kv[1].values())):
            print(f"{label}\t{c['a']}\t{c['b']}\t{c['c']}\t{c['d']}", file=log)
    return 0


if __name__ == "__main__":
    sys.exit(main())
