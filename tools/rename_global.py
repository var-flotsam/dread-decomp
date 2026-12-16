#!/usr/bin/env python3
"""Give a global a readable name: the global name map (data/global_names.csv) and every hand-written use.

A global of the original (.data, .rodata, .bss) is spelled `g_unk_<addr>` until it has a name. A name used to need
an asm label to keep its address (`extern T g_name asm("g_unk_<addr>")`), which the readability rule counts as a
placeholder (tools/refl_families.py). The map replaces the label: tools/check.py, tools/ref_check.py,
tools/name_check.py, tools/port_link.py, tools/equiv_test.py and tools/data_map.py look a mapped name up the way
they read the address out of `g_unk_<addr>` (tools/dread/global_names.py). This tool writes the map's row and
rewrites the code of every hand-written file (src/ and include/ outside the generated directories, drafts/,
port/): the placeholder (`g_unk_<addr>`, the older `unk_<addr>`) and any earlier name become the new one, and the
asm labels that name the address are dropped. Comments and other string literals are left alone. Generated
sources keep the placeholder (they are regenerated, and the tools resolve both spellings to the one address).

Only a namespace-scope variable (or a class's static data member) is named this way: its symbol is its qualified
name. A function-local static's symbol carries its function's (`_ZZ...`), so one keeps its label. The new name's
qualifier must be the scope the declarations are written in: renaming keeps the global where it is.

`--revert` takes a name back: the map's row goes and every use is spelled `g_unk_<addr>` again (a label the
rename dropped is not restored: the placeholder needs none). The reason for a revert is printed, for the commit.

Which occurrences are the global's. A placeholder spelling (`g_unk_<addr>`, `unk_<addr>`) names nothing else and is
replaced wherever it is code. A readable spelling (a revert, a second rename, or a name an asm label binds to the
address) can also be a local, a parameter, a member, a type or another scope's variable, so it goes through
tools/rename.py's scoped rewrite (review finding T1, 2026-12-01), with the variable's text rule: the declarations
and the definition in the global's scope, and uses qualified with that scope, are rewritten; a type, a local, a
parameter, a member, another scope's declaration, a member access (the global is no member) and a use qualified
with another scope are kept; an unqualified use, an operand that could be a declarator (`a * g_x`) and a use in a
macro is decided by the compiler, as for functions: a syntax-only build with the declarations renamed reports the
global's genuine uses, and every source that built cleanly must compile to the same object apart from the global's
own symbol, or nothing is written. `--by-hand` and `--no-compile` are rename.py's. The map's name is looked for in
every hand-written file (it is the symbol); a name only an asm label gives is looked for in the file that declares
it with the label and, for a header, the files that include it (another file's same spelling is another variable,
often bound to another address). A global with two readable spellings is refused (rename by hand).

Gates: a rename changes no code. After one, `python tools/check.py --version <ver> --update` reports no REGRESSION
and no RELOC line, data/equivalence.csv's verdicts stay current (the digest spells a mapped global as its
placeholder), and `python tools/decl_check.py --conflicts --base origin/main` passes. `--check` (CI's policy job)
verifies the map and that no hand-written code still spells a mapped global's placeholder or label.

Usage:
  python tools/rename_global.py 0x71016477a8 g_vector3d_one --reason "(1, 1, 1) in .rodata, copied as a scale"
  python tools/rename_global.py 0x71016477a8 g_vector3d_one --reason "..." --dry-run   # nothing written
  python tools/rename_global.py ADDR NAME --source string --reason "..."  # named by a string the code uses
  python tools/rename_global.py --revert 0x71016477a8 --reason "the code does not support the name" [--dry-run]
  python tools/rename_global.py --revert ADDR --reason "..." --by-hand   # leave undecided occurrences to you
  python tools/rename_global.py --check                # the map is valid and applied; exit 1 if not
  python tools/rename_global.py --list                 # the map
Standard library only, no game data (the compiler step of a readable spelling needs the project toolchain).
"""

from __future__ import annotations

import argparse
import re
import sys
from dataclasses import dataclass
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import decl_check  # noqa: E402
import rename  # noqa: E402
from dread import functions  # noqa: E402
from dread import global_names  # noqa: E402
from dread import names  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
# An asm label that names an original global: `asm("g_unk_<addr>")` (or `__asm__`, or the older `unk_<addr>`).
LABEL = re.compile(r"\s*\b(?:asm|__asm__)\s*\(\s*\"(?:g_)?unk_([0-9a-f]{10})\"\s*\)")
DECLARED = re.compile(r"([A-Za-z_]\w*)\s*(?:\[[^\]]*\]\s*)*$")   # the name a declarator ends with
WRITTEN_QUALIFIER = re.compile(r"((?:[A-Za-z_]\w*\s*::\s*)+)$")


@dataclass
class Declaration:
    path: str
    line: int
    ident: str
    scope: str           # the qualified scope the declaration names the global in ("" at global scope)
    in_function: bool    # inside a function's body: a function-local static
    labelled: bool       # carries the address's asm label


def _blank(m: re.Match) -> str:
    return re.sub(r"[^\n]", " ", m.group(0))


def code_view(text: str) -> str:
    """`text` with comments and preprocessor lines blanked (offsets kept; string literals kept, and a `//` inside
    one is not a comment)."""
    text = decl_check.LEXEMES.sub(lambda m: m.group(0) if m.group(0)[0] in "\"'" else _blank(m), text)
    return decl_check.PREPROCESSOR.sub(_blank, text)


def mentions(text: str, address: int, idents: set[str]) -> bool:
    """Whether `text` could declare or use the global at all: a cheap test before the parsing."""
    return f"{address:x}" in text or any(i in text for i in idents)


def scope_stack(code: str, offset: int) -> list[tuple[str, str]]:
    """The braces open at `offset` of comment-blanked code, as decl_check.classify sees each."""
    stack: list[tuple[str, str]] = []
    start = 0
    for m in re.finditer(r"[{};]", code[:offset]):
        c = m.group(0)
        if c == "{":
            stack.append(decl_check.classify(code[start:m.start()]))
        elif c == "}" and stack:
            stack.pop()
        start = m.end()
    return stack


def statement_head(code: str, offset: int) -> str:
    """The text of the statement `offset` is in, from its start (after the last `;`, `{` or `}`) to `offset`."""
    start = max(code.rfind(c, 0, offset) for c in ";{}") + 1
    return code[start:offset]


def declarations(path: str, text: str, idents: set[str], address: int) -> list[Declaration]:
    """The declarations in `text` of the global at `address`: those carrying its asm label (by whatever name they
    declare), and the declarations of `idents` (`extern ... ident`, or `T ident` at namespace or class scope)."""
    if not mentions(text, address, idents):
        return []
    code = code_view(text)
    out = []
    labelled_at = set()
    for m in LABEL.finditer(code):
        if int(m.group(1), 16) != address:
            continue
        d = DECLARED.search(code, 0, m.start())
        if not d:
            continue
        labelled_at.add(d.start(1))
        out.append(declaration(path, code, d.start(1), d.group(1), True))
    if idents:
        pat = re.compile(r"(?<![\w$])(" + "|".join(map(re.escape, sorted(idents))) + r")(?![\w$])")
        for m in pat.finditer(code):
            if m.start() in labelled_at:
                continue
            head = statement_head(code, m.start())
            flat = " ".join(head.split())
            stack = scope_stack(code, m.start())
            if any(k == "other" for k, _ in stack):
                continue   # a use inside a function's body (or an initializer's braces)
            # A declaration: `extern ...`, or a type then the name at namespace or class scope; not an
            # initializer, a default argument, a template argument or an alias.
            if not re.match(r"extern\b", flat) and (not flat or re.search(r"[=(<,&]|\breturn$", flat)
                                                    or flat.startswith(("using ", "typedef "))):
                continue
            out.append(declaration(path, code, m.start(), m.group(1), False))
    return out


def declaration(path: str, code: str, offset: int, ident: str, labelled: bool) -> Declaration:
    stack = scope_stack(code, offset)
    scopes = [n for k, n in stack if k in ("ns", "struct") and n != "(anonymous)"]
    written = WRITTEN_QUALIFIER.search(code, 0, offset)
    if written and written.end() == offset:
        scopes += [s.strip() for s in written.group(1).split("::") if s.strip()]
    return Declaration(path, code.count("\n", 0, offset) + 1, ident, "::".join(scopes),
                       any(k == "other" for k, _ in stack), labelled)


def drop_labels(text: str, address: int) -> tuple[str, int]:
    """`text` without the asm labels (outside comments) that name `address`, and how many there were."""
    code = code_view(text)
    hits = [m for m in LABEL.finditer(code) if int(m.group(1), 16) == address]
    for m in reversed(hits):
        text = text[:m.start()] + text[m.end():]
    return text, len(hits)


def spellings(address: int) -> set[str]:
    """The placeholder spellings of a global: g_unk_<addr> and the older unk_<addr>."""
    return {global_names.placeholder(address), f"unk_{address:x}"}


def plan(address: int, olds: set[str], new_ident: str, texts: dict[str, str]):
    """(changed texts, uses rewritten, labels dropped, files whose string literals spell an old name). `olds` are
    placeholder spellings, replaced wherever they are code: they name nothing else."""
    assert olds <= spellings(address), olds
    changed: dict[str, str] = {}
    uses = labels = 0
    literals = []
    for p, t in texts.items():
        if not mentions(t, address, olds - {new_ident}):
            continue
        out, n_labels = drop_labels(t, address)
        n = 0
        for old in sorted(olds - {new_ident}):
            out, k, lit = rename.replace_in_code(out, old, new_ident)
            n += k
            if lit:
                literals.append(p)
        if n or n_labels:
            changed[p] = out
            uses += n
            labels += n_labels
            print(f"{p}: {n} uses" + (f", {n_labels} labels dropped" if n_labels else ""))
    return changed, uses, labels, sorted(set(literals))


def reach(texts: dict[str, str], decls: list[Declaration], ident: str) -> set[str]:
    """The files a name an asm label gives can mean the global in: those declaring it with the label, and the
    includers of such a header."""
    import baseline
    out = {d.path for d in decls if d.labelled and d.ident == ident}
    for p in sorted(out):
        if not p.endswith(rename.SOURCES):
            out |= {f for f in baseline.includers(p) if f in texts}
    return out


def scoped(texts: dict[str, str], address: int, old_full: str, new_full: str, files: set[str] | None,
           use_compiler: bool, by_hand: bool) -> tuple[dict[str, str] | None, int]:
    """tools/rename.py's scoped rewrite of a readable spelling, with the variable's text rule, over `files` (all
    of `texts` when None)."""
    sub = texts if files is None else {p: t for p, t in texts.items() if p in files}
    return rename.scoped_rewrite(dict(sub), old_full, new_full, address, use_compiler=use_compiler, by_hand=by_hand,
                                 entity=rename.VARIABLE)


def rename_global(address: int, new: str, reason: str, dry_run: bool, source: str = "inferred",
                  use_compiler: bool = True, by_hand: bool = False) -> int:
    addr = f"{address:#012x}"
    if not 0x7100000000 <= address < 0x7200000000:
        return fail(f"{addr} is not an address of main")
    why = global_names.name_problem(new)
    if why:
        return fail(f"{new}: {why}")
    if not reason.strip():
        return fail("a name needs its reason (--reason)")
    if source not in global_names.SOURCES:
        return fail(f"name_source {source!r} is not one of {'|'.join(global_names.SOURCES)}")
    if any(r["name"] == new for r in functions.rows()):
        return fail(f"{new} is a function's name in data/functions/: a lookup by name has to find one address")
    mapped = global_names.read()
    taken = [r["address"] for r in mapped if r["name"] == new and r["address"] != addr]
    if taken:
        return fail(f"{new} already names {', '.join(taken)}")
    row = next((r for r in mapped if r["address"] == addr), None)
    new_qual, new_ident = names.split(new)

    texts = {p: rename.read(p) for p in rename.tracked_files()}
    # Declarations by a placeholder spelling or by this address's asm label; the map's earlier name is placed by
    # the map (another declaration of that spelling may be another variable).
    decls = [d for p, t in texts.items() for d in declarations(p, t, spellings(address), address)]
    local = [d for d in decls if d.in_function]
    if local:
        return fail(f"{local[0].path}:{local[0].line}: {local[0].ident} is a function-local static: its symbol "
                    "carries its function's, so it keeps its asm label")
    scopes = sorted({d.scope for d in decls} | ({names.split(row["name"])[0]} if row else set()))
    if len(scopes) > 1:
        where = "; ".join(f"{d.path}:{d.line} {d.scope or '(global)'}" for d in decls[:6])
        return fail(f"the global is declared in more than one scope ({where}"
                    f"{'; the map: ' + row['name'] if row else ''})")
    if scopes and scopes[0] != new_qual:
        return fail(f"the global is declared in scope {scopes[0] or '(global)'}, the new name in "
                    f"{new_qual or '(global)'}: a rename keeps the scope (move the declaration first)")
    if not scopes:
        print(f"note: no hand-written declaration of {addr}; the scope {new_qual or '(global)'} is taken as given")
    readable = {d.ident for d in decls if d.labelled} - spellings(address) - {new_ident}
    mapped_ident = names.split(row["name"])[1] if row else None
    if mapped_ident and mapped_ident != new_ident:
        readable.add(mapped_ident)
    if len(readable) > 1:
        return fail(f"{addr} is spelled {', '.join(sorted(readable))} in the code: more than one readable spelling "
                    "to rewrite; make them one by hand first")
    olds = spellings(address) | {d.ident for d in decls if d.labelled} | readable | (
        {mapped_ident} if mapped_ident else set())
    if new_ident not in olds:
        clash = [p for p, t in texts.items() if new_ident in t and rename.uses_in_code(t, new_ident)]
        if clash:
            return fail(f"{new_ident} is spelled already in {', '.join(clash[:5])}: pick a name nothing uses")

    scoped_changed: dict[str, str] = {}
    scoped_uses = 0
    if readable:
        old_ident = readable.pop()
        files = None if old_ident == mapped_ident else reach(texts, decls, old_ident)
        result, scoped_uses = scoped(texts, address, f"{new_qual}::{old_ident}" if new_qual else old_ident, new,
                                     files, use_compiler, by_hand)
        if result is None:
            return 1
        scoped_changed = result
    current = {p: scoped_changed.get(p, t) for p, t in texts.items()}
    changed, uses, labels, literals = plan(address, spellings(address), new_ident, current)
    if literals:
        return fail(f"a placeholder of {addr} is spelled in a string literal in {', '.join(literals[:5])}: "
                    "rename by hand")
    changed = {**scoped_changed, **changed}
    uses += scoped_uses
    for old in sorted(olds - {new_ident}):
        for p in rename.tools_mentioning(old):
            print(f"warning: {p} mentions {old}; a generator keeps the placeholder, but a tool that looks the "
                  "global up by that name needs the address")
    rows = [r for r in mapped if r["address"] != addr]
    rows.append({"address": addr, "name": new, "name_source": source, "reason": " ".join(reason.split())})
    print(f"{addr}: {row['name'] if row else global_names.placeholder(address)} -> {new}, {uses} uses and "
          f"{labels} asm labels in {len(changed)} files")
    if dry_run:
        print("dry run: nothing written")
        return 0
    for p, t in changed.items():
        rename.write(p, t)
    global_names.write(rows)
    print("next: python tools/check.py --version <ver> --update (no REGRESSION, no RELOC), python "
          "tools/decl_check.py --conflicts --base origin/main, python tools/rename_global.py --check")
    return 0


def revert(address: int, reason: str, dry_run: bool, use_compiler: bool = True, by_hand: bool = False) -> int:
    """Take a name back: the map's row goes and every use of the global is spelled g_unk_<addr> again (and
    nothing else of that spelling)."""
    addr = f"{address:#012x}"
    mapped = global_names.read()
    row = next((r for r in mapped if r["address"] == addr), None)
    if row is None:
        return fail(f"{addr} has no row in data/global_names.csv")
    if not reason.strip():
        return fail("a revert needs its reason (--reason)")
    placeholder = global_names.placeholder(address)
    ident = names.split(row["name"])[1]
    texts = {p: rename.read(p) for p in rename.tracked_files()}
    stale = [p for p, t in texts.items()
             if f"{address:x}" in t and any(rename.uses_in_code(t, s) for s in spellings(address))]
    if stale:
        return fail(f"{stale[0]} already spells {placeholder} beside {ident}: the rename was not complete "
                    "(python tools/rename_global.py --check)")
    qual = names.split(row["name"])[0]
    # The placeholder in the global's scope: its symbol after the revert (a namespace's nested name).
    changed, uses = scoped(texts, address, row["name"], f"{qual}::{placeholder}" if qual else placeholder, None,
                           use_compiler, by_hand)
    if changed is None:
        return 1
    print(f"{addr}: {row['name']} -> {placeholder}, {uses} uses in {len(changed)} files")
    print(f"reason: {' '.join(reason.split())}")
    if dry_run:
        print("dry run: nothing written")
        return 0
    for p, t in changed.items():
        rename.write(p, t)
    global_names.write([r for r in mapped if r["address"] != addr])
    print("next: python tools/check.py --version <ver> --update (no REGRESSION), python tools/rename_global.py --check")
    return 0


def check() -> list[str]:
    """Every problem with the map: its rows, and hand-written code still spelling a mapped global's placeholder
    or asm label."""
    mapped = global_names.read()
    problems = global_names.row_problems(mapped, {r["name"] for r in functions.rows()})
    by_addr = {int(r["address"], 16): r for r in mapped if re.fullmatch(r"0x[0-9a-f]{10}", r["address"] or "")}
    if not by_addr:
        return sorted(set(problems))
    hexes = [f"{a:x}" for a in by_addr]
    for p in rename.tracked_files():
        t = (ROOT / p).read_text(encoding="utf-8")
        if not any(h in t for h in hexes):
            continue
        for is_code, piece in rename.code_spans(t):
            if not is_code:
                continue
            for m in global_names.PLACEHOLDER.finditer(piece):
                r = by_addr.get(int(m.group(1), 16))
                if r:
                    problems.append(f"{p}: still spells {m.group(0)}, which the map names {r['name']} "
                                    "(tools/rename_global.py rewrites every use)")
        for m in LABEL.finditer(code_view(t)):
            r = by_addr.get(int(m.group(1), 16))
            if r:
                problems.append(f"{p}: an asm label names {r['address']}, which the map names {r['name']}: drop it "
                                "(tools/rename_global.py)")
    return sorted(set(problems))


def fail(msg: str) -> int:
    print(f"rename_global: {msg}", file=sys.stderr)
    return 1


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("address", nargs="?", help="the global's address (0x71016477a8)")
    ap.add_argument("name", nargs="?", help="the new qualified name (g_name, or ns::g_name in a namespace)")
    ap.add_argument("--reason", default="", help="one line: what the name is based on (required)")
    ap.add_argument("--source", default="inferred", choices=global_names.SOURCES,
                    help="the name's name_source: inferred (default), or the metadata that names it")
    ap.add_argument("--dry-run", action="store_true",
                    help="print what would change; write nothing (the compiler step writes and restores the files)")
    ap.add_argument("--revert", action="store_true",
                    help="take the address's name back: g_unk_<addr> again in the map and the code (no name argument)")
    ap.add_argument("--by-hand", action="store_true",
                    help="from a readable spelling: write the occurrences found to be the global's and leave the "
                         "listed undecided ones for you to edit")
    ap.add_argument("--no-compile", action="store_true",
                    help="from a readable spelling: decide by the text alone (no syntax build, no object comparison)")
    ap.add_argument("--check", action="store_true", help="verify the map and that the code carries it")
    ap.add_argument("--list", action="store_true", help="print the map")
    args = ap.parse_args()
    if args.check:
        problems = check()
        for p in problems:
            print(f"GLOBALS  {p}")
        print(f"rename_global --check: {len(global_names.read())} names in data/global_names.csv, "
              f"{len(problems)} problems")
        return 1 if problems else 0
    if args.list:
        for r in global_names.read():
            print(f"{r['address']}  {r['name']}  ({r['name_source']}: {r['reason']})")
        return 0
    if args.revert:
        if not args.address or args.name:
            ap.error("--revert takes an address and --reason, and no name")
    elif not (args.address and args.name):
        ap.error("an address and a name, or --revert and an address, or --check, or --list")
    try:
        address = int(args.address.removeprefix("g_unk_"), 16)
    except ValueError:
        ap.error(f"{args.address}: not a hex address")
    if args.revert:
        return revert(address, args.reason, args.dry_run, not args.no_compile, args.by_hand)
    return rename_global(address, args.name, args.reason, args.dry_run, args.source, not args.no_compile,
                         args.by_hand)


if __name__ == "__main__":
    sys.exit(main())
