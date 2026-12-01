#!/usr/bin/env python3
"""Mechanical canonical-header migration of fn_/g_unk_ symbols, verified by tools/baseline.py.

Most of a hub migration (CONTRIBUTING.md, "Migrating a hub to its canonical header") is mechanism:
delete a local prototype, add an #include, rebuild, compare. This does that part for every
hand-written file that declares a symbol locally, and leaves to a person only the files whose
output changes.

For each symbol the canonical header is the one header under include/ that declares it; --header
names it when there is none or several, and --declaration adds the prototype to that header first
(appended; move it into place by hand afterwards). Every other hand-written .cpp or .h that declares
the symbol has the declaration statement removed (the whole statement, a same-line trailing comment
included) and the header included, in sorted position among the file's quoted includes, unless it
already includes it. Before editing, tools/baseline.py records trymatch output for every file to be
touched and for the hand-written includers of every header to be touched; after editing each is
rebuilt and compared. A file whose output changed, or that no longer compiles, is restored from
the baseline and listed with its first differing line (usually the local declaration's types
differ from the header's in a way the call needs, or the file used the symbol's placeholder type
elsewhere), keeping its own declaration next to the header's. If it still differs then, the headers
it includes go back too (a header is all or nothing), and when that is the canonical header's new
declaration, every file migrated onto it goes back with it (printed as UNDONE). Those files are the
next batch's hand work; everything else is done.

  python tools/hub_migrate.py --version 2.1.0 SYMBOL [SYMBOL...] [--header include/x.h [--declaration "..."]]
  python tools/hub_migrate.py --version 2.1.0 --header-redeclared        # every symbol include/ declares once
                                                                        # that another file re-declares
  python tools/hub_migrate.py --version 2.1.0 SYMBOL --dry-run             # show the edits, change nothing
  python tools/hub_migrate.py --version 2.1.0 --plan PLAN.tsv [--generated-sample N] [--dry-run]

--plan takes a file of tab-separated lines `SYMBOL<TAB>include/x.h[<TAB>declaration[<TAB>needs]]` (`#`
starts a comment line; `needs` is what the declaration needs in the header, includes and forward
declarations separated by ` ;; `, written with the declaration and taken back with it) and does every
symbol's edits at once: one baseline of every file to edit and every
includer of a header to edit, one rebuild and compare, then narrowing down. A changed file goes back
alone first (keeping its own declarations next to the headers'); when files still differ, every
symbol whose header edits reach them goes back (its declaration and every file migrated onto it),
and the rest are tried again from scratch, until nothing differs; symbols that went back together
(sharing a header edit, so which one is at fault is unknown) are then retried one run each
(--no-retry skips that). That is what one run per symbol gives, in far fewer builds when the symbols share files (a family of globals in a few files: a
handful of rebuild rounds instead of one baseline per symbol). The generated sources (src/clones/,
src/reflection*/, src/lifted/, src/tables/) that include a header to edit are listed (WARN), and the
smallest --generated-sample of them per header (default 2) are rebuilt with the rest: baseline.py
otherwise sees hand-written files only, so a header type that clashes with a generated declaration
showed only in check.py.
tools/decl_plan.py --write puts the forward declarations a plan needs into the headers before this
runs. A symbol that goes back leaves its forward declaration behind, and one such name can stop
another file compiling (a file with its own type of that name in a namespace it opens). At the end
of a plan run every forward declaration a header gained since HEAD that nothing in the header uses
is removed again, and so is every include it gained whose types the header does not mention (printed
as DROPPED).
Drafts (drafts/, built by nothing else) go along: before the run, what each draft that names a symbol compiles
to is recorded; after it, a draft that declares a symbol one header under include/ now declares gets the same
edit, kept only where it then compiles to the same code; a draft the run breaks is listed (LEFT ... BROKEN).
Exit 0 when every file migrated; 1 when some were restored; 2 when a symbol has no usable header.
Nothing is committed; `git diff --stat` shows the result. Standard library only, plus the project tools.
"""

from __future__ import annotations

import argparse
import os
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import baseline  # noqa: E402
import decl_check  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
INCLUDE_LINE = re.compile(r'^[ \t]*#[ \t]*include[ \t]*(["<])([^">]+)[">][^\n]*$', re.M)
QUOTED_INCLUDE = re.compile(r'^[ \t]*#[ \t]*include[ \t]*"([^"]+)"[^\n]*$', re.M)
PRAGMA_ONCE = re.compile(r"^[ \t]*#[ \t]*pragma[ \t]+once[^\n]*$", re.M)


def read(path: str) -> tuple[str, bool]:
    with open(ROOT / path, encoding="utf-8", newline="") as f:   # newline="": keep "\r\n" to detect it
        raw = f.read()
    return raw.replace("\r\n", "\n"), "\r\n" in raw


def write(path: str, text: str, crlf: bool) -> None:
    if crlf:
        text = text.replace("\n", "\r\n")
    (ROOT / path).write_text(text, encoding="utf-8", newline="")


def include_spelling(header: str) -> str:
    """How a source includes a header: relative to include/ or to src/ (the project's -I roots)."""
    for root in ("include/", "src/"):
        if header.startswith(root):
            return header[len(root):]
    return header


def remove_statement(text: str, start: int, end: int) -> str:
    """Delete text[start:end] together with the rest of its line (a trailing // comment) and, when
    the statement began its line, the line itself; a blank line left between two blank lines goes."""
    line_start = text.rfind("\n", 0, start) + 1
    line_end = text.find("\n", end)
    line_end = len(text) if line_end < 0 else line_end
    before, tail = text[line_start:start], text[end:line_end]
    if before.strip() or (tail.strip() and not tail.strip().startswith("//")):
        # the statement shares its line with other code: cut the statement (and a comment after it) only
        cut_end = line_end if tail.strip().startswith("//") else end
        return text[:start] + text[cut_end:]
    cut_end = line_end + 1 if line_end < len(text) else line_end
    out = text[:line_start] + text[cut_end:]
    prev_blank = line_start >= 2 and out[line_start - 2:line_start] == "\n\n"
    next_blank = out[line_start:line_start + 1] == "\n"
    if prev_blank and next_blank:  # a blank line on both sides of the removed line: keep one
        out = out[:line_start] + out[line_start + 1:]
    if out.endswith("\n\n"):
        out = out.rstrip("\n") + "\n"
    return out


def has_include(text: str, header: str) -> bool:
    name = Path(header).name
    return any(m.group(1).rsplit("/", 1)[-1] == name for m in QUOTED_INCLUDE.finditer(text))


def add_include(text: str, spelling: str) -> str:
    """Insert `#include "spelling"` into the first block of quoted includes in sorted order; else
    after the last include; else after `#pragma once` or the leading comment block."""
    line = f'#include "{spelling}"'
    quoted = list(QUOTED_INCLUDE.finditer(text))
    if quoted:
        # the first contiguous block of quoted includes
        block = [quoted[0]]
        for m in quoted[1:]:
            between = text[block[-1].end():m.start()]
            if between.strip() == "":
                block.append(m)
            else:
                break
        for m in block:
            if m.group(1) > spelling:
                return text[:m.start()] + line + "\n" + text[m.start():]
        last = block[-1]
        return text[:last.end()] + "\n" + line + text[last.end():]
    anys = list(INCLUDE_LINE.finditer(text))
    if anys:
        last = anys[-1]
        return text[:last.end()] + "\n\n" + line + text[last.end():]
    pragma = PRAGMA_ONCE.search(text)
    if pragma:
        return text[:pragma.end()] + "\n\n" + line + text[pragma.end():]
    # after the leading comment block
    pos = 0
    lines = text.split("\n")
    i = 0
    while i < len(lines) and (lines[i].startswith("//") or lines[i].strip() == "" and i == 0):
        pos += len(lines[i]) + 1
        i += 1
    return text[:pos] + ("\n" if pos and not text[:pos].endswith("\n\n") else "") + line + "\n\n" + text[pos:].lstrip("\n")


FORWARD = re.compile(r"^(?:struct|class)[ \t]+(\w+)[ \t]*;[^\n]*\n", re.M)


def unused_forwards(text: str, before: str) -> list[str]:
    """Names forward-declared in `text` and not in `before` (the header as committed) that nothing
    else in `text` mentions."""
    had = set(FORWARD.findall(before))
    out = []
    for m in FORWARD.finditer(text):
        name = m.group(1)
        if name not in had and not re.search(rf"\b{re.escape(name)}\b", text[:m.start()] + text[m.end():]):
            out.append(name)
    return out


def drop_forwards(text: str, names: list[str]) -> str:
    for name in names:
        text = re.sub(rf"^(?:struct|class)[ \t]+{re.escape(name)}[ \t]*;[^\n]*\n", "", text, count=1, flags=re.M)
    return text


def unused_includes(text: str, before: str, types_of) -> list[str]:
    """Quoted includes `text` has and `before` had not, none of whose types the rest of `text` mentions.
    `types_of(header)` gives the names of the types that header defines, or None when it cannot be read
    (the include is then kept)."""
    had = set(QUOTED_INCLUDE.findall(before))
    out = []
    for m in QUOTED_INCLUDE.finditer(text):
        header = m.group(1)
        if header in had or header == "types.h":
            continue
        names = types_of(header)
        rest = text[:m.start()] + text[m.end():]
        if names is not None and not any(re.search(rf"\b{re.escape(n)}\b", rest) for n in names):
            out.append(header)
    return out


def drop_includes(text: str, headers: list[str]) -> str:
    for header in headers:
        text = re.sub(rf'^[ \t]*#[ \t]*include[ \t]*"{re.escape(header)}"[^\n]*\n', "", text, count=1, flags=re.M)
    return text


def types_defined(header: str) -> list[str] | None:
    """The plain names of the types include/<header> defines, None when there is no such file."""
    import decl_plan

    path = ROOT / "include" / header
    if not path.is_file():
        return None
    return [name for _full, name in decl_plan.defined_types(path.read_text(encoding="utf-8"))]


def committed(path: str) -> str:
    """The file's text at HEAD, empty for a new file."""
    try:
        return decl_check.git("show", f"HEAD:{path}").decode("utf-8", errors="replace").replace("\r\n", "\n")
    except Exception:
        return ""


def canonical_header(report: decl_check.Report, symbol: str, header: str | None) -> tuple[str | None, str]:
    """(header path, reason) for a symbol; header None when none is usable."""
    headers = [p for p in report.paths.get(symbol, []) if p.startswith("include/")]
    if header:
        return header, "given"
    if not headers:
        return None, "no header under include/ declares it (give --header and --declaration)"
    if len(headers) > 1:
        return None, "several headers declare it: " + " ".join(headers) + " (give --header)"
    return headers[0], "the one header that declares it"


def migrate(symbols: list[str], version: str, header: str | None, declaration: str | None,
            dry_run: bool, jobs: int) -> int:
    report = decl_check.Report(decl_check.tree_files(None))
    worst = 0
    for symbol in symbols:
        hdr, why = canonical_header(report, symbol, header)
        if hdr is None:
            print(f"SKIP {symbol}: {why}")
            worst = max(worst, 2)
            continue
        if hdr not in report.paths.get(symbol, []) and not declaration:
            print(f"SKIP {symbol}: {hdr} does not declare it; give --declaration to add the prototype")
            worst = max(worst, 2)
            continue
        targets = [p for p in report.paths.get(symbol, []) if p != hdr]
        if not targets and hdr in report.paths.get(symbol, []):
            print(f"DONE {symbol}: already declared only in {hdr}")
            continue
        print(f"{symbol}: canonical header {hdr} ({why}); {len(targets)} file(s) to migrate")
        edits: dict[str, tuple[str, bool]] = {}
        touched_headers = [p for p in targets if p.endswith((".h", ".hpp"))]
        if hdr not in report.paths.get(symbol, []):
            text, crlf = read(hdr)
            edits[hdr] = (text.rstrip("\n") + "\n" + declaration.strip() + "\n", crlf)
            touched_headers.append(hdr)
        spelling = include_spelling(hdr)
        for path in targets:
            text, crlf = read(path)
            decls = sorted((d for d in decl_check.scan(text, path) if d.name == symbol),
                           key=lambda d: d.start, reverse=True)
            for d in decls:
                text = remove_statement(text, d.start, d.end)
            if not has_include(text, hdr):
                text = add_include(text, spelling)
            edits[path] = (text, crlf)
            if dry_run:
                print(f"  {path}: remove {len(decls)} declaration(s) at line(s) "
                      + ", ".join(str(d.line) for d in sorted(decls, key=lambda d: d.line))
                      + ("" if has_include(read(path)[0], hdr) else f'; add #include "{spelling}"'))
        if dry_run:
            continue
        baseline._INCLUDE_CACHE = None  # an earlier symbol of this run may have added includes
        verify = sorted(set(baseline.expand(set(targets) | set(touched_headers))))
        tag = f"hub_migrate-{symbol}"
        print(f"  baseline {tag}: {len(verify)} file(s) to rebuild")
        outputs = baseline.save(tag, verify, version, jobs, copies=touched_headers)
        # A file that does not compile before the edit cannot be verified: leave it alone, and leave
        # alone any header one of its includers is (the header edit would be unverifiable too).
        broken = sorted(p for p in verify if baseline.broken(outputs[p]))
        bad_headers = {h for h in touched_headers if any(b in baseline.expand({h}) for b in broken)}
        for p in broken:
            print(f"  BROKEN  {p}  does not compile before the edit: {baseline.summary_line(outputs[p])[:160]}")
        for h in sorted(bad_headers):
            print(f"  SKIP    {h}  an includer does not compile; fix that first")
        for p in broken + sorted(bad_headers):
            edits.pop(p, None)
        targets = [p for p in targets if p not in broken and p not in bad_headers]
        touched_headers = [h for h in touched_headers if h not in bad_headers]
        verify = [p for p in verify if p not in broken]
        if not edits:
            print(f"  {symbol}: nothing migrated")
            worst = max(worst, 1)
            continue
        undo: set[str] = set()
        still: list[str] = []
        moved: list[str] = []
        try:  # every compare and restore inside: an interrupted run leaves the tree as it was
            for path, (text, crlf) in edits.items():
                write(path, text, crlf)
            result = baseline.compare(tag, verify, version, jobs)
            changed = [p for p, (st, _) in result.items() if st != "UNCHANGED"]
            if changed:
                # First the changed files alone go back: with their own declaration next to the
                # header's (the same signature, or an overload) they usually build as before.
                undo = set(changed)
                baseline.restore(tag, sorted(undo))
                again = baseline.compare(tag, sorted(changed), version, jobs)
                still = [p for p, (st, _) in again.items() if st != "UNCHANGED"]
            if still:
                # Then a header with an includer that still differs: a header is all or nothing.
                # Undoing the canonical header's new declaration takes back every file migrated
                # onto it; undoing another header changes what all its includers see (the files
                # restored alone too), so all are compared again and the symbol is given up if
                # any moved.
                bad = {h for h in touched_headers if any(c in baseline.expand({h}) for c in still)}
                undo |= bad
                if hdr in bad:
                    undo |= set(edits)
                baseline.restore(tag, sorted(undo))
                if hdr not in bad:
                    final = baseline.compare(tag, list(verify), version, jobs)
                    moved = sorted(p for p, (st, _) in final.items() if st != "UNCHANGED")
                    if moved:
                        undo |= set(edits)
                        baseline.restore(tag, sorted(undo))
        except BaseException:
            baseline.restore(tag, list(edits))
            raise
        kept = [p for p in targets if p not in undo]
        if changed:
            for p in sorted(changed):
                st, diff = result[p]
                lines = diff.splitlines()[2:]
                first = (next((ln for ln in lines if ln.startswith("+") and "error" in ln), None)
                         or next((ln for ln in lines if ln.startswith("+")), None)
                         or next((ln for ln in lines if ln.startswith("-")), ""))
                d = baseline.BASE / tag / "diff" / (p + ".txt")
                d.parent.mkdir(parents=True, exist_ok=True)
                d.write_text(diff, encoding="utf-8")
                if p in still:
                    print(f"  LEFT  {p}  {st}: {first.strip()[:200]}")
                else:
                    print(f"  LEFT  {p}  keeps its own declaration next to the header's (migrated: {first.strip()[:160]})")
            for p in moved:
                print(f"  MOVED  {p}  changed once a header went back: the symbol is given up")
            for p in sorted((set(targets) & undo) - set(changed)):
                print(f"  UNDONE  {p}  the header edit it relies on went back")
            worst = max(worst, 1)
        for p in kept:
            print(f"  migrated  {p}")
        left = [d for d in report.decls.get(symbol, []) if d.path in set(targets) - set(kept)]
        print(f"  {symbol}: {len(kept)} migrated, {len(targets) - len(kept)} left"
              + (f" ({len(left)} declaration(s) remain)" if left else ""))
    return worst


GENERATED_EXT = (".cpp",)


def generated_includers(headers: list[str]) -> dict[str, list[str]]:
    """header -> generated sources that include it directly or through a hand-written header,
    smallest first."""
    names: dict[str, set[str]] = {}
    for h in headers:
        names[h] = {Path(h).name} | {Path(f).name for f in baseline.includers(h) if f.endswith((".h", ".hpp"))}
    found: dict[str, list[str]] = {h: [] for h in headers}
    pat = re.compile(r'^[ \t]*#[ \t]*include[ \t]*"([^"]+)"', re.M)
    for d in decl_check.GENERATED:
        root = ROOT / d
        if not root.is_dir():
            continue
        for f in sorted(root.rglob("*")):
            if not f.is_file() or f.suffix not in GENERATED_EXT:
                continue
            try:
                text = f.read_text(encoding="utf-8", errors="replace")
            except OSError:
                continue
            inc = {m.group(1).rsplit("/", 1)[-1] for m in pat.finditer(text)}
            for h in headers:
                if inc & names[h]:
                    found[h].append(baseline.rel(f))
    for h in found:
        found[h].sort(key=lambda p: (ROOT / p).stat().st_size)
    return found


def read_plan(path: str) -> list[tuple[str, str, str | None]]:
    """SYMBOL<TAB>header[<TAB>declaration] lines; blank lines and lines starting with # are skipped."""
    out = []
    for n, raw in enumerate(Path(path).read_text(encoding="utf-8").splitlines(), 1):
        if not raw.strip() or raw.lstrip().startswith("#"):
            continue
        parts = raw.rstrip().split("\t")
        if len(parts) < 2 or not parts[0].strip() or not parts[1].strip():
            raise SystemExit(f"{path}:{n}: expected SYMBOL<TAB>header[<TAB>declaration]")
        decl = parts[2].strip() if len(parts) > 2 and parts[2].strip() else None
        out.append((parts[0].strip(), parts[1].strip(), decl))
    return out


NEEDS_SEPARATOR = " ;; "


def read_needs(path: str) -> dict[str, list[str]]:
    """{symbol: the lines its declaration needs in the header} from a plan's fourth column."""
    out: dict[str, list[str]] = {}
    for raw in Path(path).read_text(encoding="utf-8").splitlines():
        parts = raw.rstrip().split("\t")
        if raw.lstrip().startswith("#") or len(parts) < 4 or not parts[3].strip():
            continue
        out[parts[0].strip()] = [x.strip() for x in parts[3].split(NEEDS_SEPARATOR) if x.strip()]
    return out


def with_needs(text: str, needs: list[str]) -> str:
    """A header's text with the lines `needs` it lacks: an include goes before `#include "types.h"` (after
    the last include when there is none), a forward declaration after the includes, apart by a blank line."""
    lines = text.split("\n")
    includes = [n for n in dict.fromkeys(needs) if n.startswith("#include") and n not in lines]
    forwards = [n for n in dict.fromkeys(needs) if not n.startswith("#include") and n not in lines]
    is_include = [bool(INCLUDE_LINE.match(ln)) for ln in lines]
    if includes:
        if '#include "types.h"' in lines:
            at = lines.index('#include "types.h"')
        elif any(is_include):
            at = len(is_include) - is_include[::-1].index(True)
        else:
            at = next((i + 1 for i, ln in enumerate(lines) if PRAGMA_ONCE.match(ln)), 0)
        lines[at:at] = includes
    if forwards:
        is_include = [bool(INCLUDE_LINE.match(ln)) for ln in lines]
        at = (len(is_include) - is_include[::-1].index(True)) if any(is_include) else \
            next((i + 1 for i, ln in enumerate(lines) if PRAGMA_ONCE.match(ln)), 0)
        new = list(forwards)
        if at < len(lines) and not lines[at].strip():
            at += 1
        else:
            new.insert(0, "")
        if at < len(lines) and lines[at].strip() and not re.match(r"(struct|class|union)\s+\w+;", lines[at]):
            new.append("")
        lines[at:at] = new
    return "\n".join(lines)


def first_line(diff: str) -> str:
    lines = diff.splitlines()[2:]
    return (next((ln for ln in lines if ln.startswith("+") and "error" in ln), None)
            or next((ln for ln in lines if ln.startswith("+")), None)
            or next((ln for ln in lines if ln.startswith("-")), "")).strip()


def migrate_plan(plan: list[tuple[str, str, str | None]], version: str, dry_run: bool, jobs: int,
                 sample: int, tag: str, retry_alone: bool = True,
                 needs: dict[str, list[str]] | None = None) -> int:
    needs = needs or {}
    report = decl_check.Report(decl_check.tree_files(None))
    worst = 0
    # Per symbol: its header, the declaration to append to it (None when it declares it already)
    # and the other files that declare it.
    sym_header: dict[str, str] = {}
    sym_decl: dict[str, str | None] = {}
    sym_targets: dict[str, list[str]] = {}
    for symbol, hdr, declaration in plan:
        if symbol in sym_header:
            print(f"SKIP {symbol}: listed twice in the plan")
            worst = max(worst, 2)
            continue
        declared = report.paths.get(symbol, [])
        if hdr not in declared and not declaration:
            print(f"SKIP {symbol}: {hdr} does not declare it; give a declaration in the plan")
            worst = max(worst, 2)
            continue
        targets = [p for p in declared if p != hdr]
        if not targets and hdr in declared:
            print(f"DONE {symbol}: already declared only in {hdr}")
            continue
        sym_header[symbol] = hdr
        sym_decl[symbol] = None if hdr in declared else declaration
        sym_targets[symbol] = targets
    symbols = list(sym_header)
    if not symbols:
        return worst

    def edited(symbol: str) -> set[str]:
        return set(sym_targets[symbol]) | ({sym_header[symbol]} if sym_decl[symbol] else set())

    files = sorted(set().union(*(edited(s) for s in symbols)))
    original = {p: read(p) for p in files}
    spans = {p: [d for d in decl_check.scan(original[p][0], p) if d.name in sym_header] for p in files}

    def render(kept: set[str], excluded: set[str]) -> dict[str, str]:
        """Each edited file's text with the kept symbols' edits; an excluded file keeps its own
        declarations (a header still gets the new declarations appended)."""
        out = {}
        for p in files:
            text = original[p][0]
            if p not in excluded:
                mine = [s for s in kept if p in sym_targets[s]]
                for d in sorted((d for d in spans[p] if d.name in mine), key=lambda d: d.start, reverse=True):
                    text = remove_statement(text, d.start, d.end)
                for hdr in sorted({sym_header[s] for s in mine}):
                    if not has_include(text, hdr):
                        text = add_include(text, include_spelling(hdr))
            extra = [sym_decl[s] for s in symbols if s in kept and sym_decl[s] and sym_header[s] == p]
            wanted = [n for s in symbols if s in kept and sym_decl[s] and sym_header[s] == p for n in needs.get(s, [])]
            if wanted:
                text = with_needs(text, wanted)
            if extra:
                text = text.rstrip("\n") + "\n" + "".join(d.strip() + "\n" for d in extra)
            out[p] = text
        return out

    if dry_run:
        for s in symbols:
            print(f"{s}: header {sym_header[s]}" + (" (declaration appended)" if sym_decl[s] else "")
                  + f"; {len(sym_targets[s])} file(s) to migrate")
            for p in sym_targets[s]:
                lines = sorted(d.line for d in spans[p] if d.name == s)
                print(f"  {p}: remove {len(lines)} declaration(s) at line(s) " + ", ".join(map(str, lines)))
        return worst

    headers = sorted(p for p in files if p.endswith((".h", ".hpp")))
    # what each header to touch reaches: hand-written includers, and generated ones
    reach = {h: {f for f in baseline.includers(h) if not f.endswith((".h", ".hpp"))} for h in headers}
    gen = generated_includers(headers)
    sampled: set[str] = set()
    for h in headers:
        if gen[h]:
            take = gen[h][:max(0, sample)]
            sampled |= set(take)
            reach[h] |= set(gen[h])
            print(f"WARN {h}: included by {len(gen[h])} generated source(s); rebuilding {len(take)}"
                  + (": " + " ".join(take) if take else "") + (" ..." if len(gen[h]) > len(take) else ""))
    verify = sorted(baseline.expand(set(files)) | sampled)
    print(f"plan: {len(symbols)} symbol(s), {len(files)} file(s) to edit; baseline {tag}: "
          f"{len(verify)} file(s) to rebuild")
    outputs = baseline.save(tag, verify, version, jobs, copies=headers)
    broken = {p for p in verify if baseline.broken(outputs[p])}
    for p in sorted(broken):
        print(f"  BROKEN  {p}  does not compile before the edit: {baseline.summary_line(outputs[p])[:160]}")
    kept = set(symbols)
    for s in symbols:  # a symbol whose header edits reach a file that can't be verified waits
        if any(reach.get(h, set()) & broken for h in edited(s)):
            print(f"  SKIP    {s}  an includer of a header it edits does not compile; fix that first")
            kept.discard(s)
    verify = [p for p in verify if p not in broken]
    first: dict[str, str] = {}       # file -> first differing line when it first differed
    dropped_by: dict[str, str] = {}  # symbol -> the file that made it go back
    ambiguous: set[str] = set()       # symbols that went back together with others
    excluded: set[str] = set(broken)
    rounds = 0
    last: dict[str, str] = {}  # file -> the text written in the last round
    result: dict[str, tuple[str, str]] = {}  # file -> its latest compare result
    try:  # an interrupted run leaves the tree as it was
        while True:
            rounds += 1
            texts = render(kept, excluded)
            # Only what this round's edits can reach is rebuilt: a file whose text changed since the
            # last round, and the includers of a header whose text changed; the rest keep their result.
            delta = [p for p in files if texts[p] != last.get(p, original[p][0])]
            for p in delta:
                write(p, texts[p], original[p][1])
            last.update({p: texts[p] for p in delta})
            todo = set(verify) if not result else (
                {p for p in delta if p in verify}
                | {f for h in delta if h in reach for f in reach[h] if f in verify})
            result.update(baseline.compare(tag, sorted(todo), version, jobs) if todo else {})
            changed = sorted(p for p, (st, _) in result.items() if st != "UNCHANGED")
            if not changed:
                break
            for p in changed:
                if p not in first:
                    first[p] = first_line(result[p][1])
                    d = baseline.BASE / tag / "diff" / (p + ".txt")
                    d.parent.mkdir(parents=True, exist_ok=True)
                    d.write_text(result[p][1], encoding="utf-8")
            fresh = [p for p in changed if p in files and p not in excluded]
            if fresh:
                # First the changed files alone go back: with their own declaration next to the
                # header's (the same signature, or an overload) they usually build as before.
                excluded |= set(fresh)
                continue
            # The rest differ as they were: a header edit reaches them. Every symbol whose edits
            # touch such a header goes back, and the others are tried again from scratch.
            blame = {}
            for s in kept:
                for c in changed:
                    if any(c == h or c in reach.get(h, set()) for h in edited(s)):
                        blame[s] = c
                        break
            if not blame:
                print("  ABORT  files differ that no symbol's edit reaches: " + " ".join(changed[:5]))
                kept.clear()
                break
            dropped_by.update(blame)
            if len(blame) > 1:  # which of them is at fault is not known: each is tried alone at the end
                ambiguous |= set(blame)
            kept -= set(blame)
            excluded = set(broken)
        if not kept:
            for p in files:
                write(p, original[p][0], original[p][1])
    except BaseException:
        for p in files:
            write(p, original[p][0], original[p][1])
        raise
    print(f"  {rounds} rebuild round(s)")
    for s in symbols:
        targets = sym_targets[s]
        print(f"{s}: header {sym_header[s]}" + (" (declaration appended)" if sym_decl[s] else ""))
        if s not in kept:
            why = dropped_by.get(s)
            print(f"  UNDONE  {s}  " + (f"its header edits change {why}: {first.get(why, '')[:160]}" if why
                                         else "not migrated"))
            worst = max(worst, 1)
            continue
        migrated = [p for p in targets if p not in excluded]
        for p in targets:
            if p in excluded and p not in broken:
                print(f"  LEFT  {p}  keeps its own declaration next to the header's: {first.get(p, '')[:160]}")
        for p in migrated:
            print(f"  migrated  {p}")
        if len(migrated) < len(targets):
            worst = max(worst, 1)
        print(f"  {s}: {len(migrated)} migrated, {len(targets) - len(migrated)} left")
    retry = [s for s in symbols if s in ambiguous]
    if retry and retry_alone:
        print(f"retrying {len(retry)} symbol(s) that went back together with others, one run each")
        for s in retry:
            # a plan of one: what the symbol brings is written after its baseline, with its declaration
            worst = max(worst, migrate_plan([(s, sym_header[s], sym_decl[s])], version, False, jobs, sample,
                                            f"{tag}-{s}", False, {s: needs.get(s, [])}))
    for hdr in sorted({h for _, h, _ in plan}):
        if not (ROOT / hdr).exists():
            continue
        text, crlf = read(hdr)
        before = committed(hdr)
        names = unused_forwards(text, before)
        if names:
            text = drop_forwards(text, names)
            print(f"  DROPPED  {hdr}  forward declaration(s) nothing in it uses: " + " ".join(names))
        gone = unused_includes(text, before, types_defined)
        if gone:
            text = drop_includes(text, gone)
            print(f"  DROPPED  {hdr}  include(s) whose types it does not mention: " + " ".join(gone))
        if names or gone:
            write(hdr, text, crlf)
    return worst


def draft_edit(text: str, path: str, headers: dict[str, str]) -> str | None:
    """A draft's edit, the rule src/ got: its own declarations of the symbols (symbol -> the one header under
    include/ that declares it now) go, and the headers come in; None when it declares none of them."""
    decls = [d for d in decl_check.scan(text, path) if d.name in headers]
    if not decls:
        return None
    for d in sorted(decls, key=lambda d: d.start, reverse=True):
        text = remove_statement(text, d.start, d.end)
    for header in sorted({headers[d.name] for d in decls}):
        if not has_include(text, header):
            text = add_include(text, include_spelling(header))
    return text


def with_drafts(symbols: list[str], version: str, dry_run: bool, run) -> int:
    """Run a migration and take drafts/ along (built by nothing else, so an edit src/ gets and they do not
    breaks them silently): what each draft that names a symbol compiles to is recorded first; afterwards a draft
    that declares a symbol that one header under include/ now declares gets src/'s edit, kept only where it
    compiles to the same code (carry() of tools/drafts.py). A draft the migration breaks is listed."""
    import drafts
    names = [] if dry_run else drafts.drafts_naming(symbols)
    if names:
        drafts.init(version)
    before = drafts.snapshot(names)
    worst = run()
    if not before:
        return worst
    report = decl_check.Report(decl_check.tree_files(None))
    headers = {}
    for s in symbols:
        found = [p for p in report.paths.get(s, []) if p.startswith("include/")]
        if len(found) == 1:
            headers[s] = found[0]
    drafts.print_carried(*drafts.carry(before, lambda path, text: draft_edit(text, path, headers)))
    return worst


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("symbols", nargs="*", help="fn_<addr> / g_unk_<addr>")
    ap.add_argument("--version", default="2.1.0")
    ap.add_argument("--header", help="the canonical header (required when none or several declare the symbol)")
    ap.add_argument("--declaration", help="prototype to append to --header when it does not declare the symbol yet")
    ap.add_argument("--header-redeclared", action="store_true",
                    help="migrate every symbol that exactly one header under include/ declares and a file outside it re-declares")
    ap.add_argument("--plan", help="file of SYMBOL<TAB>header[<TAB>declaration] lines: every symbol in one build")
    ap.add_argument("--generated-sample", type=int, default=2,
                    help="with --plan: generated includers rebuilt per header to edit (0: only list them)")
    ap.add_argument("--no-retry", action="store_true",
                    help="with --plan: don't retry alone the symbols that went back together with others")
    ap.add_argument("--dry-run", action="store_true", help="print the planned edits and change nothing")
    ap.add_argument("--jobs", type=int, default=os.cpu_count() or 4)
    args = ap.parse_args()

    if args.plan:
        if args.symbols or args.header or args.declaration or args.header_redeclared:
            ap.error("--plan takes no symbols, --header, --declaration or --header-redeclared")
        plan = read_plan(args.plan)
        return with_drafts([s for s, _, _ in plan], args.version, args.dry_run, lambda: migrate_plan(
            plan, args.version, args.dry_run, args.jobs, args.generated_sample,
            "hub_migrate-plan-" + Path(args.plan).stem, not args.no_retry, read_needs(args.plan)))
    symbols = list(args.symbols)
    if args.header_redeclared:
        report = decl_check.Report(decl_check.tree_files(None))
        for s in report.header_redeclared:
            if len([p for p in report.paths[s] if p.startswith("include/")]) == 1:
                symbols.append(s)
        print(f"{len(symbols)} symbol(s) declared in exactly one header under include/ and re-declared elsewhere")
    if not symbols:
        ap.error("give symbols or --header-redeclared")
    if (args.header or args.declaration) and len(symbols) != 1:
        ap.error("--header/--declaration apply to one symbol")
    return with_drafts(symbols, args.version, args.dry_run, lambda: migrate(
        symbols, args.version, args.header, args.declaration, args.dry_run, args.jobs))


if __name__ == "__main__":
    sys.exit(main())
