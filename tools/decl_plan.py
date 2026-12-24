#!/usr/bin/env python3
"""Plan the move of shared declarations into one header per translation unit.

A function or global that several hand-written files use was declared in each of them (9,309 copies
beyond the first on 2026-11-11). This finds the ones whose move is mechanical, names a header for each by
the unit the symbol belongs to (`include/game/CFoo.h` for a unit with a class name,
`include/game/UnkTU<index>.h` otherwise), and writes the plan tools/hub_migrate.py --plan takes.
hub_migrate does the edits and keeps a file only when its compiled output is unchanged. A function's
unit is the one its address is in (tools/tu_map.py); a global's is the one whose data span holds its
address (tools/data_map.py, read from data/data_map.csv).

A symbol is planned when it is declared in more than one file with one signature, at global scope, in
no header under include/ yet, and its types are builtin, or plain structs that the declaring file
forward-declares or defines, or that every file of the tree agrees on (one keyword, never an alias, never
named through a namespace; a name with such another meaning in some file is never forward-declared),
which are forward-declared in the header, or types that exactly one header
under include/ defines (`CStrId`, `base::math::Vector3`), for which the unit header includes that header and the
declaration names the type in full (`base::global::CStrId`); a type used by value takes its header
whenever there is one. A global's copies must also be
the same text once the macros their files define are written out (the signature leaves attributes out,
and a visibility attribute changes the code). Left
out, and counted: signatures that conflict, declarations inside a namespace, signatures with a namespaced
type or a template that no header defines, or an asm label, globals between two units'
data spans, global arrays of a forward-declared type (an array needs the definition), a unit whose header
exists and was not made by
this tool, and the symbols listed in --exclude (the ones an earlier run could not move).

With --write the unit headers that do not exist are created (a comment and `types.h`) and the plan is
written in chunks of whole headers, one hub_migrate run each. A plan line carries what its declaration
needs in the header (includes, forward declarations): hub_migrate writes those with the declaration and
takes them back with it, so a symbol that cannot move leaves nothing behind for the files that include
the header.

hub_migrate removes a prototype together with the comment at the end of its line, and leaves a comment
that stood above it. --write therefore also lists what the copies say about each planned function
(build/decl_plans/comments.tsv: symbol, header, files, where, text): write one description beside the
declaration in the header, and remove or re-attach the comments left in the sources.

After a batch of new files: `--grown origin/main` plans exactly the symbols that are declared in more
files than at that commit, which `tools/decl_check.py --base` reports (a copy; never a failure since the
owner's decision 5, 2026-12-15), and names the ones it cannot plan. Those need a header by hand
(tools/hub_migrate.py SYMBOL --header H --declaration D), or stay copied.

Usage:
  python tools/decl_plan.py                                   # what would be planned and what is left out
  python tools/decl_plan.py --write --grown origin/main       # after new files: only what they copied
  python tools/decl_plan.py --write --only fn_7100dec788 ...  # only these symbols
  python tools/decl_plan.py --write [--exclude FILE] [--units N] [--chunk 380]   # headers + build/decl_plans/chunk_<k>.tsv
  python tools/hub_migrate.py --version 2.1.0 --plan build/decl_plans/chunk_1.tsv
Standard library and the project tools; no game data.
"""

from __future__ import annotations

import argparse
import bisect
import re
import sys
from collections import Counter
from dataclasses import dataclass, field
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import data_map  # noqa: E402
import decl_check  # noqa: E402
import tu_map  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
OUT = ROOT / "build" / "decl_plans"
BUILTIN = frozenset("""void bool char int unsigned signed short long float double const volatile u8 u16 u32 u64
s8 s16 s32 s64 f32 f64 wchar_t char16_t char32_t extern C""".split())
TOP_LEVEL = {"base", "engine", "game"}
NAMED_SOURCES = ("reflection", "init_call", "names", "library")
IDENT = re.compile(r"[A-Za-z_]\w*")
ADDRESS = re.compile(r"71[0-9a-f]{8}")
UNIT_HEADER = "(tools/tu_map.py unit "        # in the comment of a header this tool made
FUNCTIONS_ONLY = "functions of this translation unit that other files call"
WITH_GLOBALS = "functions and globals of this translation unit that other files use"


@dataclass
class Planned:
    symbol: str
    header: str
    declaration: str             # the statement as one of the files wrote it
    copies: int                  # files that declare it today
    types: dict[str, str] = field(default_factory=dict)   # struct name -> struct | class | union
    unit: dict = field(default_factory=dict)
    includes: tuple[str, ...] = ()                         # headers that define a type it uses ("base/x.h")


def unit_dir(unit: dict) -> str:
    """The folder a unit's files live in under src/ (and its header's path under include/)."""
    hints = unit["class_hint"].split(";") if unit["class_hint"] else []
    if not (hints and unit["hint_source"] in NAMED_SOURCES and unit["confidence"] == "high"):
        return f"game/UnkTU{unit['index']}"
    parts = [p for p in (re.sub(r"[^A-Za-z0-9_]+", "_", p).strip("_") for p in hints[0].split("::")) if p]
    return "/".join(parts if parts[0] in TOP_LEVEL else ["game", *parts])


def unit_finder(units: list[dict]):
    starts = [int(u["start"], 16) for u in units]

    def find(addr: int) -> dict | None:
        i = bisect.bisect_right(starts, addr) - 1
        return units[i] if i >= 0 and addr <= int(units[i]["end"], 16) else None
    return find


def spelled_out(statement: str, text: str) -> str:
    """A declaration on one line, with the object-like macros its file defines (HIDDEN) written out, so it
    means the same in a header."""
    def body(m: re.Match) -> str:
        d = re.search(rf"^[ \t]*#[ \t]*define[ \t]+{m.group(0)}[ \t]+(.+)$", text, re.M)
        return d.group(1).strip() if d else m.group(0)
    return " ".join(IDENT.sub(body, statement).split())


STRUCT = re.compile(r"^(struct|class|union)\s+([A-Za-z_]\w*)\b", re.M)
ALIAS = re.compile(r"\busing\s+([A-Za-z_]\w*)\s*=|\btypedef\b[^;{}]*?\b([A-Za-z_]\w*)\s*;")
QUALIFIED = re.compile(r"::([A-Za-z_]\w*)")


def other_meanings(files: dict[str, str]) -> set[str]:
    """Names that some file defines as an alias (`using X =`, a typedef) or reaches through a namespace
    (`::X`). A header must not forward-declare such a name at global scope: in that file the forward
    declaration is a second meaning of the name, and the file stops compiling."""
    out: set[str] = set()
    for text in files.values():
        for a, b in ALIAS.findall(text):
            out.add(a or b)
        out.update(QUALIFIED.findall(text))
    return out


def type_index(files: dict[str, str]) -> dict[str, str]:
    """{name: struct | class | union} for the types every file agrees on: declared at the start of a line
    with one keyword everywhere, never an alias (`using X =`, a typedef) and never named through a
    namespace (`::X`). Only such a type can be forward-declared in a header for files that do not
    declare it themselves."""
    keywords: dict[str, set[str]] = {}
    out_of_question: set[str] = set()
    for text in files.values():
        for keyword, name in STRUCT.findall(text):
            keywords.setdefault(name, set()).add(keyword)
        for a, b in ALIAS.findall(text):
            out_of_question.add(a or b)
        out_of_question.update(QUALIFIED.findall(text))
    return {n: next(iter(k)) for n, k in keywords.items() if len(k) == 1 and n not in out_of_question}


SCOPE = re.compile(r"\bnamespace\s+([\w:]+)\s*\{|\b(?:struct|class|union)\s+(?:alignas\(\d+\)\s+)?([A-Za-z_]\w*)\b[^;{()]*\{|[{}]")
TEMPLATE_HEAD = re.compile(r"\btemplate\s*<[^<>]*(?:<[^<>]*>[^<>]*)*>")
QNAME = re.compile(r"\b[A-Za-z_]\w*(?:::[A-Za-z_]\w*)+")


def defined_types(text: str) -> list[tuple[str, str]]:
    """(full name, plain name) of the types a header defines with a body, at global scope or in namespaces
    (not the ones nested in a class or a function)."""
    out = []
    open_: list[str | None] = []     # per open brace: a namespace's name, or None
    # a template's parameter list (`template <class T>`) declares no type
    text = TEMPLATE_HEAD.sub(lambda m: " " * len(m.group(0)), decl_check.strip(text))
    for m in SCOPE.finditer(text):
        if m.group(1):
            open_.append(m.group(1))
        elif m.group(2):
            if all(s is not None for s in open_):
                ns = "::".join(open_)
                out.append(((ns + "::" if ns else "") + m.group(2), m.group(2)))
            open_.append(None)
        elif m.group(0) == "{":
            open_.append(None)
        elif open_:
            open_.pop()
    return out


def header_types(files: dict[str, str]) -> dict[str, tuple[str, str]]:
    """{plain name: (full name, header as included)} for the types exactly one header under include/
    defines. A declaration that uses such a type can go to a unit header that includes that header."""
    found: dict[str, set[tuple[str, str]]] = {}
    for path, text in files.items():
        if path.startswith("include/") and path.endswith((".h", ".hpp")):
            for full, name in defined_types(text):
                found.setdefault(name, set()).add((full, path[len("include/"):]))
    return {n: next(iter(v)) for n, v in found.items() if len(v) == 1}


def plan(report: decl_check.Report, files: dict[str, str], units: list[dict],
         data_unit=None, known: dict[str, str] | None = None,
         shared: dict[str, tuple[str, str]] | None = None,
         clashing: set[str] | None = None) -> tuple[list[Planned], Counter]:
    """(what can move, why the rest of the multiply-declared symbols cannot). `data_unit` gives the index of
    the unit a data address belongs to, or None (data_map.finder); without it no global is planned. `known`
    (type_index) lets a type the declaring file takes from an include be forward-declared too; `shared`
    (header_types) lets a type one header defines be used through that header; a name in `clashing`
    (other_meanings) is never forward-declared, whatever the declaring file does."""
    find = unit_finder(units)
    by_index = {str(u["index"]): u for u in units}
    out: list[Planned] = []
    why: Counter = Counter()
    for sym in report.multi:
        is_global = not sym.startswith("fn_")
        if is_global and data_unit is None:
            why["a global, not a function"] += 1
            continue
        if len(report.sigs[sym]) != 1:
            why["conflicting signatures"] += 1
            continue
        ds = report.decls[sym]
        if any(d.path.startswith("include/") for d in ds):
            why["already in a header under include/"] += 1
            continue
        if any(d.scope != ds[0].scope for d in ds) or "global" not in ds[0].scope:
            why["declared inside a namespace or struct"] += 1
            continue
        sig = report.sigs[sym][0]
        if shared:   # the full name of a header's type reads as its plain name from here on
            sig = QNAME.sub(lambda m: (m.group(0).rsplit("::", 1)[-1]
                                       if shared.get(m.group(0).rsplit("::", 1)[-1], ("",))[0] == m.group(0)
                                       else m.group(0)), sig)
        # a template is planned when a header defines it (it comes with that header); a function-pointer
        # type is made of types like any other
        templates = set(re.findall(r"\b([A-Za-z_]\w*)\s*<", sig))
        if ("::" in sig or "asm" in sig or "::*" in sig or (not shared and ("<" in sig or "(*" in sig))
                or any(n not in (shared or {}) for n in templates)):
            why["namespaced, template, function-pointer or asm-label types"] += 1
            continue
        text = files[ds[0].path].replace("\r\n", "\n")
        types: dict[str, str] = {}
        full: dict[str, tuple[str, str]] = {}
        for t in {t for t in IDENT.findall(sig) if t not in BUILTIN and t != sym}:
            m = re.search(rf"^\s*(struct|class|union)\s+{t}\b", text, re.M)
            # used by value (a parameter, a result, an array's element), the type needs its definition
            by_value = re.search(rf"\b{t}\b(?!\s*[*&])", sig) is not None or t in templates
            if by_value and shared and t in shared:
                full[t] = shared[t]
            elif m and not (clashing and t in clashing):
                types[t] = m.group(1)
            elif known and t in known:
                types[t] = known[t]
            elif shared and t in shared:
                full[t] = shared[t]
            else:
                types = None
                break
        if types is None:
            why["a type that is not a plain struct every file agrees on"] += 1
            continue
        if is_global:
            address = ADDRESS.search(sym)
            texts = {spelled_out(t[d.start:d.end], t) for d in ds for t in [files[d.path].replace("\r\n", "\n")]}
            if len(texts) != 1:
                why["a global whose copies differ in their attributes"] += 1
                continue
            if types and "[" in sig and "*" not in sig:
                why["a global array of a struct type"] += 1
                continue
            index = data_unit(int(address.group(0), 16)) if address else None
            unit = by_index.get(str(index)) if index is not None else None
            if unit is None:
                why["a global in no unit's data span"] += 1
                continue
        else:
            unit = find(int(sym[3:], 16))
            if unit is None:
                why["in no unit"] += 1
                continue
        header = f"include/{unit_dir(unit)}.h"
        declaration = spelled_out(text[ds[0].start:ds[0].end], text)
        for t, (name, _) in full.items():   # the header has no using-declarations: the full name
            declaration = re.sub(rf"(?<![\w:]){t}\b", name, declaration)
        includes = tuple(sorted({h for _, h in full.values() if f"include/{h}" != header}))
        out.append(Planned(sym, header, declaration, len(report.paths[sym]), types, unit, includes))
    out.sort(key=lambda p: (-p.copies, p.symbol))
    return out, why


def copy_comments(report: decl_check.Report, files: dict[str, str], planned: list[Planned]) -> list[tuple]:
    """What the copies of each planned declaration say about it: (symbol, header, files, where, text) per
    distinct text, `where` being `line` (the comment that ends the prototype's line) or `above` (the comment
    block over the prototype, or over the group of prototypes it stands in)."""
    out = []
    for p in planned:
        seen: Counter = Counter()
        for d in report.decls[p.symbol]:
            lines = files[d.path].replace("\r\n", "\n").split("\n")
            text = "\n".join(lines)
            rest = text[d.end:].split("\n", 1)[0].strip()
            if rest.startswith("//"):
                seen[("line", rest[2:].strip())] += 1
            above = text.count("\n", 0, d.start) - 1
            while above >= 0 and lines[above].strip() and not lines[above].lstrip().startswith("//"):
                above -= 1                        # the other prototypes of its group
            block = []
            while above >= 0 and lines[above].lstrip().startswith("//"):
                block.insert(0, lines[above].strip()[2:].strip())
                above -= 1
            if block:
                seen[("above", " ".join(block))] += 1
        out += [(p.symbol, p.header, n, where, text) for (where, text), n in seen.most_common()]
    return out


def grown(now: decl_check.Report, before: decl_check.Report) -> set[str]:
    """The symbols declared in more than one file now, and in more files than before."""
    return {s for s, paths in now.paths.items() if len(paths) > max(len(before.paths.get(s, [])), 1)}


def header_text(header: str, mine: list[Planned]) -> str:
    unit = mine[0].unit
    types: dict[str, str] = {}
    for p in mine:
        types.update(p.types)
    name = header.rsplit("/", 1)[-1][:-2]
    what = FUNCTIONS_ONLY if all(p.symbol.startswith("fn_") for p in mine) else WITH_GLOBALS
    lines = ["#pragma once", "",
             f"// {name}: {what} {UNIT_HEADER}{unit['index']},",
             f"// {unit['start']}-{unit['end']}). One declaration per symbol: include this instead of declaring one.",
             "// Inferred names, layouts and comments are unchecked unless marked.",
             *[f'#include "{h}"' for h in sorted({h for p in mine for h in p.includes})], '#include "types.h"', ""]
    return "\n".join(lines + [f"{k} {t};" for t, k in sorted(types.items())]) + "\n"


def extended(text: str, mine: list[Planned]) -> str:
    """An existing unit header's text with the includes and forward declarations `mine` needs and it lacks."""
    types: dict[str, str] = {}
    for p in mine:
        types.update(p.types)
    lines = text.replace("\r\n", "\n").split("\n")
    wanted = [f'#include "{h}"' for h in sorted({h for p in mine for h in p.includes})]
    at = lines.index('#include "types.h"')
    lines[at:at] = [w for w in wanted if w not in lines]
    new = [f"{k} {t};" for t, k in sorted(types.items())
           if not re.search(rf"^\s*(struct|class|union)\s+{t}\b", text, re.M)]
    if any(not p.symbol.startswith("fn_") for p in mine):
        lines = [ln.replace(FUNCTIONS_ONLY, WITH_GLOBALS) for ln in lines]
    if new:
        at = lines.index('#include "types.h"') + 1
        if at < len(lines) and not lines[at].strip():
            at += 1
        else:
            new.insert(0, "")
        if at < len(lines) and lines[at].strip() and not re.match(r"(struct|class|union)\s+\w+;", lines[at]):
            new.append("")
        lines[at:at] = new
    return "\n".join(lines)


def needs(p: Planned) -> list[str]:
    """The lines p's declaration needs in its header before it: includes, then forward declarations."""
    return [f'#include "{h}"' for h in p.includes] + [f"{k} {t};" for t, k in sorted(p.types.items())]


def chunks(planned: list[Planned], size: int) -> list[list[Planned]]:
    """The plan split by whole headers into runs of about `size` symbols."""
    out: list[list[Planned]] = [[]]
    for h in sorted({p.header for p in planned}):
        mine = [p for p in planned if p.header == h]
        if out[-1] and len(out[-1]) + len(mine) > size:
            out.append([])
        out[-1] += mine
    return out


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--write", action="store_true", help="create the headers and write the plan")
    ap.add_argument("--exclude", type=Path, help="a file of symbols to leave out (whitespace-separated)")
    ap.add_argument("--units", type=int, help="only the N units with the most local copies (a pilot)")
    ap.add_argument("--chunk", type=int, default=380, help="symbols per plan file (default %(default)s)")
    ap.add_argument("--only", nargs="+", metavar="SYMBOL", help="plan only these symbols")
    ap.add_argument("--grown", metavar="REF", help="plan only the symbols declared in more files than at REF")
    args = ap.parse_args()

    files = decl_check.tree_files(None)
    report = decl_check.Report(files)
    data_unit = data_map.finder(data_map.load()) if data_map.OUT.is_file() else None
    planned, why = plan(report, files, tu_map.load_map(), data_unit, type_index(files), header_types(files),
                        other_meanings(files))
    print(f"{len(report.multi)} symbols declared in more than one file; {len(planned)} can move "
          f"({sum(p.copies for p in planned)} local copies)")
    for k, v in why.most_common():
        print(f"  {v:5}  left out: {k}")
    existing = {p.header for p in planned if (ROOT / p.header).exists()}
    foreign = sorted(h for h in existing if UNIT_HEADER not in (ROOT / h).read_text(encoding="utf-8")[:600])
    if foreign:
        print(f"  {len(foreign):5}  headers exist and are not unit headers of this tool; their "
              f"{sum(1 for p in planned if p.header in foreign)} symbols are left out")
    planned = [p for p in planned if p.header not in foreign]
    wanted = set(args.only or [])
    if args.grown:
        wanted |= grown(report, decl_check.Report(decl_check.tree_files(args.grown)))
    if args.only or args.grown:
        cannot = sorted(wanted - {p.symbol for p in planned})
        planned = [p for p in planned if p.symbol in wanted]
        print(f"  {len(wanted):5}  symbols asked for; {len(planned)} planned" + (f"; not plannable: {' '.join(cannot)}" if cannot else ""))
    if args.exclude:
        skip = set(args.exclude.read_text(encoding="utf-8").split())
        planned = [p for p in planned if p.symbol not in skip]
        print(f"  {len(skip):5}  symbols excluded ({args.exclude})")
    if args.units:
        weight = Counter()
        for p in planned:
            weight[p.header] += p.copies
        keep = {h for h, _ in weight.most_common(args.units)}
        planned = [p for p in planned if p.header in keep]
    headers = sorted({p.header for p in planned})
    print(f"plan: {len(planned)} symbols, {sum(p.copies for p in planned)} local copies, {len(headers)} headers")
    if not args.write:
        return 0
    OUT.mkdir(parents=True, exist_ok=True)
    for old in OUT.glob("chunk_*.tsv"):
        old.unlink()
    for h in headers:
        # only the frame: what each declaration needs comes with it (the plan's fourth column)
        mine = [Planned(p.symbol, p.header, p.declaration, p.copies, {}, p.unit) for p in planned if p.header == h]
        (ROOT / h).parent.mkdir(parents=True, exist_ok=True)
        text = extended((ROOT / h).read_text(encoding="utf-8"), mine) if h in existing else header_text(h, mine)
        (ROOT / h).write_bytes(text.encode("utf-8"))
    parts = chunks(planned, args.chunk)
    for k, part in enumerate(parts, 1):
        text = "".join(f"{p.symbol}\t{p.header}\t{p.declaration}\t{' ;; '.join(needs(p))}".rstrip("\t") + "\n"
                       for p in part)
        (OUT / f"chunk_{k}.tsv").write_bytes(text.encode("utf-8"))
    print(f"{len(headers) - len(existing & set(headers))} headers created, {len(existing & set(headers))} extended; "
          f"{len(parts)} plan files in {OUT.relative_to(ROOT).as_posix()}/: "
          + ", ".join(str(len(p)) for p in parts) + " symbols")
    said = copy_comments(report, files, planned)
    (OUT / "comments.tsv").write_bytes("".join("\t".join(map(str, row)) + "\n" for row in said).encode("utf-8"))
    print(f"{len({row[0] for row in said})} of the symbols have a comment on a copy, listed in "
          f"{OUT.relative_to(ROOT).as_posix()}/comments.tsv: the migration drops or strands these, so put one in the header")
    return 0


if __name__ == "__main__":
    sys.exit(main())
