#!/usr/bin/env python3
"""Whole-binary decompilation progress, from the status column of data/functions/.

Library functions (status L: nn::atk, SDK, runtime, Lua standard library) are excluded
from the totals, like BotW's "library function" status.

The default output is three figures (owner, 2026-12-15, the friction audit's 2.10: work is steered by done):
done (`O`, or `m` proved equivalent), the headline ("matched, clean code", below; it needs check.py's
cache) and `U` left; and read and right, below. Every other figure is behind a flag: `--status` (matching,
usable, done, tested and the table by status), `--subsystems` (the table by subsystem, `--top` rows; inferred '?'
subsystems are folded in), `--quality`, `--fuzzy`, `--origin`, `--units` and the slices. `--no-headline` leaves the headline out (a quick
run: tools/verify.py).

The expensive figures (the headline's parts, `--quality`, and the reflection sub-families) are memoised under
build/progress_memo/<version>/ (memoised, inputs_digest): keyed on every input they read (each tracked file's
content as git's index has it, the content of every file that differs from it or is untracked, check.py's cached
diffs, the interpreter's version and the demangler's identity), so a second run on an unchanged tree reads them
back. A tree the key cannot describe (a submodule with changes in it, no git) is never memoised. `--fresh`
computes them again.

objdiff's report (tools/objdiff_gen.py, then `objdiff-cli report generate`) covers only
the units in src/; this report covers the whole of main.

A slice adds the same status table for one part of the call graph (tools/callgraph.py, from
the Ghidra export, so it needs build/ghidra_export/<version>/): `--slice boot` is everything
reachable from nnMain, `--slice-from NAME|ADDR` everything reachable from that function. The
graph has direct calls only, so a slice is a lower bound; the output says so.

`--handoff` rewrites the status table between the `progress:begin` and `progress:end` markers of
docs/HANDOFF.md, so the page's numbers are generated, never typed. Without a slice it replaces only
the whole-binary row and keeps the boot row it finds there.

"Done" is the second figure of CLAUDE.md's completion: matching, or `m` with a `proved` verdict of
tools/equiv_test.py in data/equivalence.csv (tools/check.py --update rewrites a verdict that is not about the
code in the tree any more as `stale`, which no figure counts). It is printed beside "matching" and written under the handoff's table. Since 2026-12-01
(owner: only a proof grants "verified equivalent") an `m` that only passed the emulator test (`tested`) is not
done: it is tier 3, a figure of its own printed beside done and in --quality, like functional.

`--origin` splits the matched (`O`, `m`) functions and bytes by where their source lives: hand-typed
(`src/` outside the generated directories) or generated (reflection, clones, tables, byte-identical
lifts). Of the generated share only what the headline (below) names counts toward completion. It reads check.py's
diff cache (build/check/<version>/**/*.o.diff.json, the object that defines each function), so run check.py first.

`--quality` reports the qualities each function needs, apart (owner, 2026-11-13): the bytes match, and the
source is clean in form. Its headline (owner, 2026-11-23) is *matched, clean code* (so called since 2026-12-24;
"matching and clean in form" before, and `finished` in some code and data columns): a function that
byte-matches, has no steering form and is hand-written (the row "byte-matching, hand-written, no steering form":
none of tools/fakematch.py's steering forms in the function), or is of a generated class description that passes the
same checks (owner, 2026-12-28: COUNTED_BY_CHECKS, the sub-family reflection-declared), or comes from another generated
family whose sampled read in data/family_reads.csv passed ("generated, read and passed"). "Complete" keeps its strict
meaning (matching,
readable, real names); the headline does not claim it: a hand-written function's names and comments are not looked at.
*Read and right* (owner, 2026-12-24) is a figure of its own beside it (READ_RIGHT, with why it has no number yet).
Identical behaviour with other bytes (verified equivalent) has a row of its own: acceptable now, a match later. The same figures go under the handoff's table with --handoff
when check.py's cache is there, the headline first.

Names are a second figure beside the headline, not a cut to it (reporting only; no figure above changes). Of the
byte-matching, hand-written functions with no steering form: those whose names are *loose* (its own name, class and
members real; references to placeholder functions allowed) and *strict* (no placeholder anywhere), tested on each
function's own text, by file where the tool does not find its definition. *Named* is the loose ones whose own name
the function list records: from a source (`name_source` rtti, reflection, string, symbol, library) or inferred
(`inferred`, through data/names.csv), the two parts shown apart (owner, 2026-11-23: inferred names count as named,
as their own tier). A function whose source spells a real name while its row in data/functions/ has none (a
placeholder name, `name_source` unknown) is shown apart and not counted as named: a name counts once the list
records it with its source (tools/rename.py). A documented unknown (owner, 2026-12-05: "yes to the documented
unknown tier"), a member data/documented_unknowns.csv lists where the text ties it to its class
(tools/dread/documented_unknowns.py), is not a placeholder; the loose functions that touch one are their own figure.
Per generated directory, the matching functions whose file has no placeholder ("clean, not yet read"). The names
line goes under the handoff's table with --handoff. The name and placeholder scans are a floor a tool can see, not a
reading.

A generated directory is read as sub-families (owner, 2026-11-29; SPLIT): `src/reflection/` is, by the rule in
tools/refl_families.py, which puts each function in exactly one of them from its generated text. A sampled read of a
sub-family (data/family_reads.csv, tools/family_read.py) stands until the sub-family's generated text or its
membership changes (owner, 2026-12-15, the friction audit's 2.8): a row records the sub-family's key at the read
(refl_families.family_keys: each function's address, name, file and the text a reader judges, its own and what is in
its reach), and the read counts while that is the sub-family's key now. Of a sub-family's reads of today's key, a
fail decides if there is one (fail-closed: a later pass never hides it); else a pass of STANDARD_READ functions or
more, or of the whole sub-family, counts its matching functions toward the headline ("read and passed"); a smaller
pass is shown and does not count. A second read of the same key is never drawn (tools/family_read.py refuses it).
With no read of today's key, the sub-family's latest read is shown as one that no longer counts. Each sub-family has
a row with its matching functions, bytes and read state. Rows about anything
that is not a sub-family (the whole of src/reflection/, read before the split) and rows with no key (the reads
before 2026-12-15, counted by generator release) stay in the file as history and count for nothing; a generated
directory not read as sub-families has no read that counts.

A function marked `// NON_MATCHING(functional)` with a current `behaves` verdict of tools/equiv_test.py
--any-kind (tier 3, owner 2026-11-19) has a row of its own in --quality: the same results on every input tried,
not proven, not counted as done.

`--fuzzy` (owner, 2026-11-19) adds partial credit: the game's bytes weighted by how close each function is,
1 for `O` and for verified equivalent (`proved`), a draft by its similarity in its row (drafts/index/), a non-matching
source in src/ (a `tested` one too) by its diff score in check.py's cache (the higher of the two), 0 for nothing written. It also counts
the drafts at 95% similarity or more. A figure of closeness, never of completion; it goes under the handoff's
table with --handoff when it is computed.

`--units` adds the translation units by state (matched, done, partial, untouched), from tools/tu_status.py,
which has the rest: one unit's functions, the units nearest to matched, data/tu_status.csv.

Usage: python tools/progress.py [--json build/progress.json] [--no-headline] [--fresh]
       python tools/progress.py --status [--subsystems --top 15]
       python tools/progress.py --slice boot [--version 2.1.0] [--json build/progress.json]
       python tools/progress.py --slice boot --handoff
       python tools/progress.py --slice-from CGameBlackboard::refl_GetClass
       python tools/progress.py --origin [--version 2.1.0]
       python tools/progress.py --quality [--version 2.1.0]
       python tools/progress.py --fuzzy [--version 2.1.0]
       python tools/progress.py --units
"""

from __future__ import annotations

import argparse
import datetime
import hashlib
import json
import os
import re
import sys
from collections import defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from dread import documented_unknowns, functions  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
STATUSES = ["O", "m", "M", "W", "U"]
LABELS = {"O": "matching", "m": "minor", "M": "major", "W": "wip", "U": "not decompiled"}


def load() -> list[dict]:
    return functions.rows()


VERIFIED: frozenset[int] = frozenset()  # addresses with a `proved` row in data/equivalence.csv (main sets it)
TESTED: frozenset[int] = frozenset()  # addresses with a `tested` row (main sets it)
FUNCTIONAL: frozenset[int] = frozenset()  # addresses with a `behaves` row (main sets it)
CROSSCHECK_APART: dict[str, frozenset[int]] = {}  # equiv_test.crosscheck_apart() (main sets it)


def verified_addresses() -> frozenset[int]:
    """The functions tools/equiv_test.py verified equivalent (tier 2): the `proved` rows of data/equivalence.csv
    under the test's current rules (owner, 2026-12-01: only a proof grants the tier). tools/check.py keeps the
    table true to the tree (--update makes a row whose code changed `stale`, and the self-hosted check fails a
    branch that does not commit that)."""
    import equiv_test
    return equiv_test.addresses_with(equiv_test.PROVED)


def tested_addresses() -> frozenset[int]:
    """The functions only the emulator test passed (tier 3, `tested`): the `tested` rows under the test's current
    rules. Not done; tools/check.py --update makes one whose code changed `stale`, as for `proved`."""
    import equiv_test
    return equiv_test.addresses_with(equiv_test.TESTED)


def functional_addresses() -> frozenset[int]:
    """The functions tools/equiv_test.py --any-kind found to behave the same with another kind of difference
    (tier 3, `functional`): the `behaves` rows under the test's current rules; tools/check.py keeps them true."""
    import equiv_test
    return equiv_test.addresses_with(equiv_test.BEHAVES)


def tally(rows: list[dict], verified: frozenset[int] | None = None, tested: frozenset[int] | None = None) -> dict:
    verified = VERIFIED if verified is None else verified
    tested = TESTED if tested is None else tested
    t = {s: {"functions": 0, "bytes": 0} for s in STATUSES}
    ver = {"functions": 0, "bytes": 0}
    tes = {"functions": 0, "bytes": 0}
    for r in rows:
        t[r["status"]]["functions"] += 1
        t[r["status"]]["bytes"] += int(r["size"])
        for got, among in ((ver, verified), (tes, tested)):
            if r["status"] == "m" and among and int(r["address"], 16) in among:
                got["functions"] += 1
                got["bytes"] += int(r["size"])
    total_f = sum(v["functions"] for v in t.values())
    total_b = sum(v["bytes"] for v in t.values())
    # the verified functions whose proof's emulator cross-check did not complete (or is unrecorded): they count,
    # and are listed apart (owner, 2026-12-09, R2-18)
    apart = {why: sorted(r["address"] for r in rows if r["status"] == "m" and int(r["address"], 16) in among
                         and int(r["address"], 16) in verified)
             for why, among in CROSSCHECK_APART.items()}
    return {"by_status": t, "functions": total_f, "bytes": total_b, "verified": ver, "tested": tes,
            "verified_apart": apart,
            "matching_bytes_pct": 100 * t["O"]["bytes"] / total_b if total_b else 0.0,
            "done_bytes_pct": 100 * (t["O"]["bytes"] + ver["bytes"]) / total_b if total_b else 0.0,
            "usable_bytes_pct": 100 * (t["O"]["bytes"] + t["m"]["bytes"]) / total_b if total_b else 0.0}


def print_status(overall: dict) -> None:
    """The matching/done/usable lines and the status table (shared by the whole binary and a slice)."""
    print(f"matching (O): {overall['by_status']['O']['functions']} functions, "
          f"{overall['matching_bytes_pct']:.4f}% of code; usable (O+m): {overall['usable_bytes_pct']:.4f}%")
    print(f"done (O, or m proved equivalent by tools/equiv_test.py): {overall['done_bytes_pct']:.4f}% of code; "
          f"{overall['verified']['functions']} of the {overall['by_status']['m']['functions']} m functions are "
          f"verified ({overall['verified']['bytes']:,} bytes)")
    for why, among in sorted(overall.get("verified_apart", {}).items()):
        if among:
            print(f"  of them, listed apart (owner, 2026-12-09: they count), cross-check {why}: {len(among)} "
                  f"({', '.join(among)})")
    tes = overall.get("tested", {"functions": 0, "bytes": 0})
    print(f"tested (m that only the emulator test passed, tier 3, not done): {tes['functions']} functions "
          f"({tes['bytes']:,} bytes)")
    print()
    print("| Status | Functions | Bytes |")
    print("|---|---|---|")
    for s in STATUSES:
        v = overall["by_status"][s]
        print(f"| `{s}` {LABELS[s]} | {v['functions']:,} | {v['bytes']:,} |")


def slice_report(version: str, rows: list[dict], boot: bool, start: str | None) -> dict:
    """Status tally of the functions reachable (by direct calls) from nnMain or from `start`."""
    sys.path.insert(0, str(Path(__file__).resolve().parent))
    import callgraph  # noqa: E402  (needs the Ghidra export; imported only for a slice)

    graph = callgraph.CallGraph(version, rows={int(r["address"], 16): r for r in rows})
    root = callgraph.NNMAIN if boot else graph.resolve(start)
    reach = graph.reachable(root)
    members = [graph.funcs[a] for a in sorted(reach)]
    game = [r for r in members if r["status"] != "L"]
    return {"kind": "boot" if boot else "from", "root": graph.name(root), "root_address": f"0x{root:x}",
            "functions": len(members), "library_functions": len(members) - len(game),
            "overall": tally(game), "caveat": callgraph.CAVEAT}


GENERATED_DIRS = {"reflection", "reflection_types", "reflection_statics", "clones", "tables", "lifted"}
ORIGINS = {"hand": "Hand-typed (`src/` outside the generated directories)",
           "generated": "Generated (reflection, clones, tables, byte-identical lifts)"}


def cached_diffs(cache: Path, src: Path | None = None) -> list[Path]:
    """check.py's cached diffs under `cache` whose source exists in this checkout (`src`, default src/), sorted. The
    cache is shared by every worktree whose build/ is the same folder and keeps a moved or deleted source's last
    diff until a full check.py run prunes it, so a result is counted only when this tree has its source."""
    src = ROOT / "src" if src is None else src
    return sorted(p for p in cache.rglob("*.o.diff.json")
                  if (src / (p.relative_to(cache).as_posix()[:-len(".o.diff.json")] + ".cpp")).is_file())


def origin_report(version: str, rows: list[dict]) -> dict:
    """Matched (`O`, `m`) functions and bytes by the origin of their source, from check.py's diff
    cache (the object that defines each function). A function defined in both a generated and a
    hand-written file counts as hand-typed (the hand-written definition is the one the port keeps)."""
    cache = ROOT / "build" / "check" / version
    if not cache.is_dir():
        raise SystemExit(f"{cache}: no check cache; run tools/check.py --version {version} first")
    by_addr = {int(r["address"], 16): r for r in rows}
    origin: dict[int, str] = {}
    for p in cached_diffs(cache):
        kind = "generated" if p.relative_to(cache).parts[0] in GENERATED_DIRS else "hand"
        try:
            entries = json.loads(p.read_text(encoding="utf-8"))["entries"]
        except (OSError, ValueError, KeyError, TypeError):
            continue
        for e in entries:
            a = e.get("address")
            if a in by_addr and (kind == "hand" or a not in origin):
                origin[a] = kind
    out = {k: {s: {"functions": 0, "bytes": 0} for s in ("O", "m")} for k in ORIGINS}
    for a, kind in origin.items():
        r = by_addr[a]
        if r["status"] in ("O", "m"):
            out[kind][r["status"]]["functions"] += 1
            out[kind][r["status"]]["bytes"] += int(r["size"])
    return out


def print_origin(o: dict, overall: dict) -> None:
    matched = overall["by_status"]["O"]["bytes"] + overall["by_status"]["m"]["bytes"]
    print("| Origin of the source | `O` functions | `O` bytes | `m` functions | `m` bytes | Share of matched bytes |")
    print("|---|---|---|---|---|---|")
    for kind, label in ORIGINS.items():
        v = o[kind]
        share = 100 * (v["O"]["bytes"] + v["m"]["bytes"]) / matched if matched else 0.0
        print(f"| {label} | {v['O']['functions']:,} | {v['O']['bytes'] / 1e6:.2f} MB | {v['m']['functions']:,} | "
              f"{v['m']['bytes'] / 1e6:.2f} MB | {share:.1f}% |")


# Whether an untyped store of a constant size (tools/fakematch.py `fixed-store`: a __builtin_memcpy or
# __builtin_memset whose size is literals and sizeof only, compiled into plain loads and stores) is a steering form.
# True: it stands for member stores the text does not name, as an offset form does. Those of a variable size (a
# block copy, the original's own memcpy call) never are; `untyped-store`, which has both, is reported, not counted.
COUNT_FIXED_STORES = True
# `padding` (padding statics standing in for a unit's statics not reconstructed yet, tools/fakematch.py): allowed in
# a hand-written file since the 2026-12-15 audit (section 2.12), and counted like a steering form, outside the clean
# headline, until the statics it stands for are written. A byte match that needs a steering form lands as O with the
# cleanup mark (fakematch.py --cleanup lists both); this row keeps it out of the headline until the form goes, and so
# does the mark itself (quality_by_address), for a form the scan does not see.
STEERING = ("offset-cast", "offset-form", "offset-helper", "volatile", "empty-block", "barrier", "barrier-no-comment",
            "goto-no-comment", "inlining", "union", "tag", "padding") + (("fixed-store",) if COUNT_FIXED_STORES else ())
# "complete" is the key of the hand-written part of the headline (matched, clean code); the key keeps its
# old spelling for tools/tu_status.py and the JSON report, the label says what the row tests.
QUALITIES = {
    "complete": "Byte-matching, hand-written, no steering form",
    "match_steered": "Byte-matching, hand-written with a steering form",
    "match_generated": "Byte-matching, generated source",
    "equivalent": "Identical behaviour, bytes differ (verified equivalent: proved)",
    "tested": "Same instructions, passed the emulator test, not proved (tested, tier 3, not done)",
    "functional": "Same results on every input tried, bytes differ (functional, tier 3, not done)",
    "unproven": "Written, not proven (`m`, `M`, `W` without a current verdict above)",
    "missing": "Not decompiled (`U`)",
}


def quality(status: str, hand: bool, steered: bool, verified: bool, functional: bool = False,
            tested: bool = False) -> str:
    """Which row of the completeness table a function is in. Two qualities, both needed (owner, 2026-11-13):
    the bytes match, and the source is clean in form. Identical behaviour with other bytes is a match for later;
    an emulator pass alone (`tested`) is tier 3 (owner, 2026-12-01)."""
    if status == "O":
        return "match_generated" if not hand else "match_steered" if steered else "complete"
    if status == "U":
        return "missing"
    if status == "m" and verified:
        return "equivalent"
    if status == "m" and tested:
        return "tested"
    return "functional" if status == "M" and functional else "unproven"


_CACHE_OBJECTS: dict[str, list[tuple[Path, list[dict]]]] = {}


def cache_objects(version: str) -> list[tuple[Path, list[dict]]]:
    """(path relative to check.py's cache, entries) of each object in build/check/<version>/, sorted; read once
    per run (quality_by_address and names_report both walk it)."""
    if version not in _CACHE_OBJECTS:
        cache = ROOT / "build" / "check" / version
        if not cache.is_dir():
            raise SystemExit(f"{cache}: no check cache; run tools/check.py --version {version} first")
        objs = []
        for p in cached_diffs(cache):
            try:
                objs.append((p.relative_to(cache), json.loads(p.read_text(encoding="utf-8"))["entries"]))
            except (OSError, ValueError, KeyError, TypeError):
                continue
        _CACHE_OBJECTS[version] = objs
    return _CACHE_OBJECTS[version]


def source_of(rel: Path) -> Path:
    """The source under src/ that check.py compiled into the cached object `rel`."""
    return ROOT / "src" / (rel.as_posix()[:-len(".o.diff.json")] + ".cpp")


_ALIAS = re.compile(r"\b(\w+)\s*\([^;{}()]*\)\s*__attribute__\s*\(\(\s*alias\s*\(\s*\"([^\"]+)\"")


def aliases(text: str) -> dict[str, str]:
    """{alias: the symbol it stands for} of the `__attribute__((alias("...")))` declarations in a source: how a
    source gives a constructor its address's name, which Clang 9's asm label does not (src/base/global/
    CFilePathStrId.cpp)."""
    return dict(_ALIAS.findall(text))


def alias_names(text: str) -> dict[str, str]:
    """{alias: the qualified name of the function it stands for} (aliases, demangled); empty when there are none
    or llvm-cxxfilt is missing."""
    found = aliases(text)
    if not found:
        return {}
    import subprocess
    import asmdiff
    try:
        names = asmdiff.demangle(list(found.values()))
    except (OSError, subprocess.SubprocessError):
        return {}
    return {a: names[t] for a, t in found.items() if t in names}


def quality_by_address(version: str, rows: list[dict], verified: frozenset[int] | None = None) -> dict[int, tuple[str, bool]]:
    """Each function's row of the completeness table (a key of QUALITIES), and whether its source has a
    steering form. tools/tu_status.py --quality adds these up per translation unit; quality_report, below,
    for the whole binary, and its docstring says what clean in form means here."""
    import fakematch
    verified = VERIFIED if verified is None else verified
    by_addr = {int(r["address"], 16): r for r in rows}
    hand: set[int] = set()
    steered: set[int] = set()
    generated: set[int] = set()   # steered in a generated source: for a function no hand-written source has
    seen: set[int] = set()
    for rel, entries in cache_objects(version):
        if not isinstance(entries, list):
            continue
        mine = [e for e in entries if e.get("address") in by_addr]
        seen.update(e["address"] for e in mine)
        if (rel.parts[0] in GENERATED_DIRS and rel.parts[0] not in SPLIT) or not mine:
            continue
        if rel.parts[0] not in SPLIT:
            hand.update(e["address"] for e in mine)
        src = source_of(rel)
        if not src.is_file():
            continue
        text = src.read_text(encoding="utf-8", errors="replace")
        flagged = {h.function.split("::")[-1] for h in fakematch.scan_text(src.relative_to(ROOT).as_posix(), text)
                   if h.kind in STEERING and h.function}
        # The cleanup mark counts on its own (fakematch.py, "The cleanup mark"): a form the scan cannot attribute
        # (a union in a layout, an inline helper, in a header under include/) still keeps the function steered.
        flagged |= {name.split("::")[-1] for _, name in fakematch.marked_definitions(text)}
        if not flagged:
            continue
        target = alias_names(text)   # a function the cache knows by an alias (fn_<addr>) the source sets
        (generated if rel.parts[0] in SPLIT else steered).update(
            e["address"] for e in mine
            if (e.get("name", "") if e.get("name", "") not in target else target[e["name"]]).split("::")[-1]
            in flagged)
    steered |= generated - hand
    out: dict[int, tuple[str, bool]] = {}
    for a, r in by_addr.items():
        k = quality(r["status"], a in hand, a in steered, a in verified, a in FUNCTIONAL, a in TESTED)
        if k == "match_generated" and a not in seen:
            k = "unproven"  # an O the cache does not know: the cache is older than the function list
        out[a] = (k, a in steered)
    return out


def quality_report(version: str, rows: list[dict], verified: frozenset[int] | None = None,
                   qa: dict[int, tuple[str, bool]] | None = None) -> dict:
    """The game's functions by the qualities the project needs of each: byte-matching, and clean in form.

    Clean in form is measured, for hand-written code, by what a tool can see: the function's source is not in a
    generated directory and has none of the forms that are there to steer the compiler (tools/fakematch.py's
    offset casts and the other offset forms the batch screen refuses, offset helpers such as `At<T>(self, 0x..)`,
    `volatile`, empty blocks, barriers, a `goto` without its comment, untyped stores of a constant size while
    COUNT_FIXED_STORES says so, inlining attributes and unions that wrap a member, attributed
    to the function they sit in, or for a union in a type of the file, the functions that reach it, and for a form
    in an inline function of the file or of a header beside it under src/, the functions of the file that call
    it), and a function whose definition carries the cleanup mark (`// CLEANUP(steering): ...`; fakematch.py,
    "The cleanup mark") wherever its form sits; a generated class description is held to the same
    (COUNTED_BY_CHECKS), other generated code is clean in form once its family's sampled read
    passed (names_report). It cannot see a wrong comment, a meaningless name, a struct private to one file or an
    unmarked form inside a shared inline helper or a layout under include/: reading does (tools/sample_review.py).
    Needs check.py's diff cache for where each function is defined."""
    by_addr = {int(r["address"], 16): r for r in rows}
    out = {k: {"functions": 0, "bytes": 0} for k in QUALITIES}
    out["equivalent_readable"] = {"functions": 0, "bytes": 0}
    for a, (k, steered) in (qa if qa is not None else quality_by_address(version, rows, verified)).items():
        for key in [k] + (["equivalent_readable"] if k == "equivalent" and not steered else []):
            out[key]["functions"] += 1
            out[key]["bytes"] += int(by_addr[a]["size"])
    return out


HEADLINE = "Matched, clean code"
# No record covers all of a function's names and comments. A family read is of a sample, and asks for placeholders and
# false comments, not for every name. A number needs a row per function: the reader, and a hash of the text read.
READ_RIGHT = ("read and right (names and comments read against the original by someone other than the writer): not "
              "counted yet, no record says which functions were")


def headline(q: dict, n: dict | None) -> dict:
    """The headline (owner, 2026-11-23, 2026-12-28): byte-matching, hand-written, no steering form, plus
    counted_generated."""
    g = counted_generated(n)
    return {"functions": q["complete"]["functions"] + g["functions"], "bytes": q["complete"]["bytes"] + g["bytes"]}


def counted_generated(n: dict | None) -> dict:
    """The generated code the headline counts: by the same checks (names_report's `by_checks`, COUNTED_BY_CHECKS), or
    read and passed (`read_passed`); none when names were not computed."""
    parts = [(n or {}).get(k, {"functions": 0, "bytes": 0}) for k in ("by_checks", "read_passed")]
    return {k: sum(p[k] for p in parts) for k in ("functions", "bytes")}


def print_quality(q: dict, overall: dict, n: dict | None = None) -> None:
    total = overall["bytes"]
    print("| Completeness | Functions | Bytes | Share of code |")
    print("|---|---|---|---|")
    for k, label in QUALITIES.items():
        v = q[k]
        print(f"| {label} | {v['functions']:,} | {v['bytes'] / 1e6:.2f} MB | {100 * v['bytes'] / total:.2f}% |")
    e = q["equivalent_readable"]
    print(f"(of the verified-equivalent ones, {e['functions']:,} have no steering form: they need only a match, later.)")
    h = headline(q, n)
    rp = counted_generated(n)
    print(f"**{HEADLINE}** (the headline): **{100 * h['bytes'] / total:.2f}%** ({h['functions']:,} functions): "
          f"byte-matching, hand-written, no steering form {100 * q['complete']['bytes'] / total:.2f}% plus generated, "
          f"by the same checks (class descriptions) or read and passed (`data/family_reads.csv`) "
          f"{100 * rp['bytes'] / total:.2f}%. Names are a second figure, "
          "below, not a cut to it.")


def quality_line(q: dict, overall: dict, n: dict | None = None) -> str:
    total = overall["bytes"]

    def pct(k: str) -> str:
        return f"{100 * q[k]['bytes'] / total:.2f}%"
    h = headline(q, n)
    rp = h["bytes"] - q["complete"]["bytes"]
    not_yet = q["match_steered"]["bytes"] + q["match_generated"]["bytes"] - rp
    return (f"Completeness, whole binary (`tools/progress.py --quality`): {HEADLINE.lower()} "
            f"**{100 * h['bytes'] / total:.2f}%** ({h['functions']:,} functions; byte-matching, hand-written, no "
            f"steering form {pct('complete')}, plus generated, by the same checks or read and passed "
            f"{100 * rp / total:.2f}%); byte-matching "
            f"but not clean in form yet {100 * not_yet / total:.2f}% (generated source not counted "
            f"{100 * (q['match_generated']['bytes'] - rp) / total:.2f}%, hand-written with a steering form "
            f"{pct('match_steered')}); identical behaviour with other bytes {pct('equivalent')} "
            f"({q['equivalent']['functions']:,} functions, proved, a match for later); tested (same instructions, the emulator "
            f"test alone, tier 3) {pct('tested')} ({q['tested']['functions']:,} functions); functional (same results "
            f"on every input tried, tier 3) {pct('functional')} ({q['functional']['functions']:,} functions). "
            f"{READ_RIGHT[0].upper()}{READ_RIGHT[1:]}. Names are a second figure, on the next line.")


# Names (CLAUDE.md, "Purpose and completion" and "Names"). A placeholder is a name that says only where something
# is: `fn_<addr>`, an `Unk...` type (not `UnkNoArg`, which names a fact: the original leaves that argument register
# unloaded; not `Unknown`), a member `field_0x..`, `unk_<addr>` or `unk_0x..`, a global `g_unk_...`, and a virtual
# slot `vf_<slot>` (a number, not a role). `refl_...` is an inferred role (refl_GetClass, refl_TypeOf) that reads
# as what the function does, so it is a name; so is `pad_0x..`, the layout's own mark for bytes nothing reads.
# Comments, string contents and preprocessor lines are not tested.
PLACEHOLDER = re.compile(r"\bfn_[0-9a-fA-F]{6,}\b|\bUnk(?!NoArg\b)(?![a-z])\w*|\bfield_(?:0x)?[0-9a-fA-F]+\b"
                         r"|\bunk_(?:0x)?[0-9a-fA-F]+\b|\bg_unk_\w+|\bvf_(?:0x[0-9a-fA-F]+|\d+)\b")
# Loose (a function's own name, class and members real; placeholder callees allowed): in its body, a reference to
# another function is allowed (`fn_<addr>` called or passed as a pointer, `vf_<slot>`), and so is an `Unk...` class
# that only qualifies a callee (`UnkFoo::fn_x(`). Its members, globals and the types of what it touches still count.
_LOOSE_OK = re.compile(r"fn_|vf_")
_QUALIFIES_CALL = re.compile(r"(?:\s*::\s*~?\w+)+\s*(?:<[^<>;{}()]*>)?\s*\(")
_PARENS, _BRACES = re.compile(r"[()]"), re.compile(r"[{}]")
_NOT_CODE = re.compile(r"//[^\n]*|/\*.*?\*/|\"(?:\\.|[^\"\\\n])*\"|'(?:\\.|[^'\\\n])*'|^[ \t]*#[^\n]*(?:\\\n[^\n]*)*",
                       re.S | re.M)
_INIT = re.compile(r"\s*[\w:~<>,\s]+?\s*([({])")
NAME_KINDS = {"loose": "Hand-written clean in form, names loose (its own name, class and members real; placeholder "
                       "callees allowed)",
              "strict": "Hand-written clean in form, names strict (no placeholder anywhere in it)"}
# Of the loose ones, where the function list's own name comes from (owner, 2026-11-23: inferred names count as named,
# as their own tier). "unlisted": the source spells a real name, the list's row does not (a placeholder name or
# `name_source` unknown); not counted as named until tools/rename.py records it.
SOURCED = frozenset({"rtti", "reflection", "string", "symbol", "library"})
NAME_TIERS = {"named_sourced": "of which own name from a source (`name_source` rtti, reflection, string, symbol, "
                               "library)",
              "named_inferred": "of which own name inferred (`name_source` inferred, `data/names.csv`)",
              "named_unlisted": "of which a real name in the source only, not in `data/functions/` (not counted as "
                                "named)"}
# Of the loose ones, those whose own text touches a documented unknown (owner, 2026-12-05: "yes to the documented
# unknown tier"): a member data/documented_unknowns.csv lists, which is not a placeholder; its own figure.
DOCUMENTED = ("of which touching a documented unknown (a member with no meaning in the binary, kept neutral; "
              "`data/documented_unknowns.csv`)")


def name_tier(row: dict) -> str:
    """A key of NAME_TIERS for a function that passes the loose test, by its row in data/functions/."""
    if PLACEHOLDER.search(row.get("name", "")):
        return "named_unlisted"
    src = row.get("name_source", "")
    return "named_sourced" if src in SOURCED else "named_inferred" if src == "inferred" else "named_unlisted"
FAMILY_READS = ROOT / "data" / "family_reads.csv"
# The sampled reads of the sub-families (tools/family_read.py; owner, 2026-12-15, the friction audit's 2.8: a read
# stands until the family's generated text or its membership changes). `generator_commit`: the commit the read was
# made at; `failed`: the sampled functions that failed (verdict `pass` exactly when none did); `seed`: the sample's
# seed, derived from the family and its key (tools/family_read.py derive_seed); `key`: the sub-family's key at the
# read (refl_families.family_keys), empty on the rows written before 2026-12-15, which are history.
FAMILY_COLUMNS = ["family", "scope", "generator_commit", "date", "sample_size", "verdict", "reader", "notes", "failed",
                  "seed", "key"]


def code_only(text: str) -> str:
    """`text` with comments, string and character contents and preprocessor lines blanked to spaces; line breaks
    and offsets kept."""
    return _NOT_CODE.sub(lambda m: re.sub(r"[^\n]", " ", m.group(0)), text.replace("\r\n", "\n"))


def placeholders(code: str, loose: bool = False, start: int = 0, end: int | None = None,
                 skip: dict[int, str] | None = None) -> list[str]:
    """The placeholder names in `code` (already code_only), in `code[start:end]` when given; loose skips those
    that refer to another function. A documented unknown (owner, 2026-12-05: a member data/documented_unknowns.csv
    lists, where the text ties it to its class: tools/dread/documented_unknowns.py) is not one: `skip` is where
    they are in `code`, as the caller worked them out on the whole file (by default, on `code` alone)."""
    skip = documented_unknowns.spans(code) if skip is None else skip
    return [m.group(0) for m in PLACEHOLDER.finditer(code, start, len(code) if end is None else end)
            if m.start() not in skip
            and not (loose and (_LOOSE_OK.match(m.group(0))
                                or (m.group(0).startswith("Unk") and _QUALIFIES_CALL.match(code, m.end()))))]


def _in_file(code: str, piece: str, found: dict[int, str]) -> dict[int, str]:
    """`found` (offsets in the file `code`) as offsets in `piece`, a definition taken from it; what holds at every
    place the piece is."""
    rel: dict[int, str] | None = None
    i = code.find(piece)
    while i != -1:
        here = {o - i: v for o, v in found.items() if i <= o < i + len(piece)}
        rel = here if rel is None else {k: v for k, v in rel.items() if here.get(k) == v}
        i = code.find(piece, i + 1)
    return rel or {}


def short_name(name: str) -> str:
    """The last part of a function's name as check.py's cache gives it: `bool ns::C<T>::f(int) const` -> `f`."""
    out, depth = [], 0
    for ch in name:
        if ch == "(" and depth == 0:
            break
        depth += (ch == "<") - (ch == ">")
        if depth == 0 and ch != ">":
            out.append(ch)
    words = "".join(out).split()
    return words[-1].split("::")[-1] if words else ""


def _close(code: str, i: int, rx: re.Pattern) -> int | None:
    """The offset just past the bracket that closes the one at `i`."""
    depth = 0
    for m in rx.finditer(code, i):
        depth += 1 if m.group(0) in "({" else -1
        if depth == 0:
            return m.end()
    return None


def definitions(code: str, name: str) -> list[tuple[str, str]]:
    """(signature, body) of each definition of the function `name` (its last part) in `code` (code_only): one
    that starts at column 0, a one-line definition included. One the tool does not find (indented, made by a
    macro) is not here."""
    out: list[tuple[str, str]] = []
    if not name:
        return out
    rx = re.compile(r"^(?=[^\s#])[^\n;{}]*?(?<![\w~])" + re.escape(name) + r"\s*(?:<[^\n;{}()]*>)?\s*\(", re.M)
    for m in rx.finditer(code):
        i = _close(code, m.end() - 1, _PARENS)
        if i is None:
            continue
        rest = re.compile(r"[^;{:]*").match(code, i).end()
        if rest >= len(code) or code[rest] == ";":
            continue  # a declaration
        if code[rest] == ":" and code.startswith("::", rest):
            continue
        if code[rest] == ":":  # a constructor's initializers
            j = rest + 1
            while True:
                e = _INIT.match(code, j)
                if not e:
                    break
                k = _close(code, e.start(1), _PARENS if e.group(1) == "(" else _BRACES)
                if k is None:
                    break
                j = re.compile(r"\s*").match(code, k).end()
                if j < len(code) and code[j] == ",":
                    j += 1
                    continue
                break
            rest = j
            if rest >= len(code) or code[rest] != "{":
                continue
        end = _close(code, rest, _BRACES)
        if end is not None:
            out.append((code[m.start():rest], code[rest:end]))
    return out


def names_of(code: str, name: str, path: str | None = None) -> tuple[bool, bool, bool]:
    """(loose, strict, by_file) for the function `name` in a file (code_only): by its own definitions where
    definitions() finds them, else by the whole file. Its signature is its own name, class and parameter types,
    so every placeholder there counts in both figures. `path` is the file, repository-relative: a documented
    unknown used through a variable is tied only in a file its row acknowledges (none without one)."""
    defs = definitions(code, short_name(name))
    found = documented_unknowns.spans(code, path=path)   # on the whole file: its namespaces and usings count
    if not defs:
        return not placeholders(code, True, skip=found), not placeholders(code, skip=found), True
    loose = strict = True
    for sig, body in defs:
        whole = sig + body
        skip = _in_file(code, whole, found)
        loose = loose and not placeholders(whole, end=len(sig), skip=skip) \
            and not placeholders(whole, True, len(sig), skip=skip)
        strict = strict and not placeholders(whole, skip=skip)
    return loose, strict, False


def documented_of(code: str, name: str, path: str | None = None) -> list[str]:
    """The documented unknowns (`Class::member`) in the function `name`'s own definitions (code_only), in the
    file `path` (as names_of). None when definitions() does not find it: the whole file would over-count."""
    found = documented_unknowns.spans(code, path=path)
    return sorted({d for s, b in definitions(code, short_name(name)) for d in _in_file(code, s + b, found).values()})


LOOSE_REASONS = {"own_name": "its own name is a placeholder",
                 "own_class": "its own class or namespace is a placeholder",
                 "signature_type": "a parameter or return type is a placeholder",
                 "member": "a member it touches (`field_0x..`, `unk_0x..`)",
                 "global": "a global it touches (`g_unk_...`, `unk_<addr>`)",
                 "body_type": "a local or other type in its body (`Unk...`)"}


def loose_reason(code: str, name: str, path: str | None = None) -> str | None:
    """Why the function `name` fails the loose test (a key of LOOSE_REASONS), by the first reason in that order;
    None when it passes. By the whole file where definitions() does not find it, and in the file `path`, as
    names_of."""
    short = short_name(name)
    parts, depth, cur = [], 0, ""  # the cache's name, cut at top-level `::`, template arguments kept
    for ch in name:
        if ch == "(" and depth == 0:
            break
        depth += (ch == "<") - (ch == ">")
        cur = "" if ch == " " and depth == 0 else cur + ch
        if depth == 0 and cur.endswith("::"):
            parts.append(cur[:-2])
            cur = ""
    structor = bool(parts) and cur.lstrip("~") == parts[-1].split("<")[0]  # named for its class: the class decides
    if not structor and (PLACEHOLDER.fullmatch(short) or placeholders(code_only(cur))):
        return "own_name"  # its template arguments are part of its name
    defs = definitions(code, short)
    quals = parts
    sigs, bodies = [sig for sig, _ in defs], [body for _, body in defs] if defs else [code]
    for sig in sigs:
        m = re.search(r"((?:[\w~]+\s*(?:<[^()]*?>)?\s*::\s*)+)~?" + re.escape(short) + r"\s*(?:<[^()]*>)?\s*\(\s*$",
                      sig[:sig.find(short + "(") + len(short) + 1] if short + "(" in sig else "")
        if m:
            quals.append(m.group(1))
    if any(placeholders(q) for q in quals):
        return "own_class"
    doc = documented_unknowns.spans(code, path=path)
    skips =[_in_file(code, sig + body, doc) for sig, body in defs]
    if any(placeholders(sig + body, end=len(sig), skip=k) for (sig, body), k in zip(defs, skips)):
        return "signature_type"
    found = ([t for (sig, body), k in zip(defs, skips) for t in placeholders(sig + body, True, len(sig), skip=k)]
             if defs else [t for b in bodies for t in placeholders(b, loose=True, skip=doc)])
    if any(t.startswith("field_") or t.startswith("unk_0x") for t in found):
        return "member"
    if any(t.startswith("g_unk_") or t.startswith("unk_") for t in found):
        return "global"
    return "body_type" if found else None


def read_family_reads(path: Path = FAMILY_READS) -> list[dict]:
    """The rows of data/family_reads.csv: the sampled reads of generated families (CLAUDE.md, "Purpose and completion")."""
    import csv
    if not path.is_file():
        return []
    with path.open(newline="", encoding="utf-8") as fh:
        return [r for r in csv.DictReader(fh) if (r.get("family") or "").strip()]


# The generated directories read as sub-families (owner, 2026-11-29; docs/reference.md, "Decisions made"), and
# the module whose `classify` puts each function in one of its SUBFAMILIES by a rule on the generated text, whose
# `classes` lists every function with its sub-family and text hash (its own text and what is in its reach), and whose
# `family_keys` makes each sub-family's key of them. A read counts only as a row whose `family` is a sub-family and
# whose `key` is its key now; any other row is history.
SPLIT = {"reflection": "refl_families"}

# Sub-families that never count, whatever rows of data/family_reads.csv say about them, with why (#1167, 2026-12-14; the owner left
# the reflection reads' decisions to the coordinator). `reflection-untyped-pointee` holds
# functions whose reach has a pointer member whose pointee's class is neither named nor recorded as a documented
# unknown (`data/documented_unknowns.csv`, kind `pointee`): it counts when its pointees are typed or recorded, which
# moves the function into `reflection-declared`, never by a read of the sub-family itself.
UNCOUNTED_SUBFAMILIES = {
    "reflection-untyped-pointee": "pointees' classes neither named nor recorded as documented unknowns; "
                                  "counts only once typed or recorded, when its functions move to reflection-declared",
}


# Sub-families that count by the script checks hand-written code must pass (a byte match, no steering form in the
# function), with no read of names (owner, 2026-12-28: nothing in it is false, and a name nobody has proved is shown as
# unknown). Every other generated function counts only by a read, or not at all.
COUNTED_BY_CHECKS = frozenset({"reflection-declared"})


def split_module(d: str):
    import importlib
    return importlib.import_module(SPLIT[d])


def subfamilies() -> dict[str, str]:
    """Sub-family -> the generated directory it is of, for every directory read as sub-families (SPLIT)."""
    return {s: d for d in SPLIT for s in split_module(d).SUBFAMILIES}


def split_states(states: dict[str, dict]) -> tuple[dict[str, dict], list[str]]:
    """`states` (family_states) without the families that are not sub-families (rows about the whole of a directory,
    read before the split, or of a directory not read as sub-families), and the names of those dropped:
    (states, history)."""
    subs = subfamilies()
    history = [f for f in states if f not in subs]
    return {f: v for f, v in states.items() if f not in history}, history


REPO = ROOT  # where git runs (ROOT may stand for a made-up tree in tests; the history is this clone's)


def _git(*args: str, root: Path = REPO) -> tuple[int, str]:
    import subprocess
    # core.quotePath=true, git's default, whatever the checkout's configuration says: a listed name is then ASCII,
    # which the locale's decoding cannot garble (tools/changed_paths.py's unquoted_lines reads it back).
    try:
        r = subprocess.run(["git", "-c", "core.quotePath=true", *args], cwd=root, capture_output=True, text=True)
    except OSError as e:
        return 1, str(e)
    return r.returncode, r.stdout.strip()


def _git_bytes(*args: str, root: Path = REPO) -> tuple[int, bytes]:
    """git's exit code and raw standard output (for `-z` listings: names as git stores them, unquoted)."""
    import subprocess
    try:
        r = subprocess.run(["git", *args], cwd=root, capture_output=True)
    except OSError:
        return 1, b""
    return r.returncode, r.stdout


# The memo of the expensive figures (module docstring): MEMO_FORMAT is hashed into every key, so a change of what is
# kept (or of how the key is made) is a new format; the folder keeps its MEMO_KEEP newest entries (worktrees share
# build/ through a junction, so several trees' entries live side by side).
MEMO_FORMAT = "progress-memo 1"
MEMO_KEEP = 24
_DIGESTS: dict[tuple[str, Path], str | None] = {}
FRESH = False   # main sets it from --fresh: compute again, and write the result over the memo


def _demangler_identity() -> str:
    """What the memo knows of llvm-cxxfilt (alias_names runs it): its path, size and modification time, or why
    there is none."""
    try:
        import shutil
        import asmdiff
        name = asmdiff.cxxfilt()
        p = Path(shutil.which(name) or name)
        st = p.stat()
        return f"{p}\t{st.st_size}\t{st.st_mtime_ns}"
    except Exception as e:   # noqa: BLE001 (any failure to find it is part of the key, not an error here)
        return f"none: {type(e).__name__}"


def inputs_digest(version: str, root: Path | None = None) -> str | None:
    """The key of the memo (SHA-256, hex): everything the memoised figures read. The tracked files as git's index has
    them (`git ls-files -s`: each one's mode and content hash, submodules' commits included); every file that differs
    from the index or is untracked and not ignored (`git status`), by its content, and a deleted one as deleted; each
    of check.py's cached diffs this tree counts (cached_diffs) by its path and content; the version; the
    interpreter's version; the demangler's identity. None when the tree cannot be described that way (git fails, or a
    submodule has changes inside it): then nothing is memoised. `root` is the tree read (ROOT by default). Worked out
    once per run."""
    root = ROOT if root is None else root
    if (version, root) in _DIGESTS:
        return _DIGESTS[(version, root)]
    h = hashlib.sha256(f"{MEMO_FORMAT}\0{version}\0{sys.version}\0{_demangler_identity()}\0".encode("utf-8"))
    digest: str | None = None
    code, listed = _git_bytes("ls-files", "-s", "-z", root=root)
    code2, status = _git_bytes("status", "--porcelain=v1", "-z", "--untracked-files=all", "--ignore-submodules=none",
                               root=root)
    if code == 0 and code2 == 0:
        h.update(listed + b"\0\0")
        entries, i, ok = status.split(b"\0"), 0, True
        while i < len(entries):
            entry = entries[i]
            i += 1
            if len(entry) < 4:
                continue
            if entry[:1] in (b"R", b"C"):
                i += 1   # the path it was renamed or copied from follows; the new one is hashed
            name = entry[3:]
            p = root / os.fsdecode(name)
            if p.is_dir():
                ok = False   # a submodule with changes inside: its files are not described here
                break
            h.update(name + b"\0" + (hashlib.sha256(p.read_bytes()).digest() if p.is_file() else b"deleted") + b"\0")
        if ok:
            cache = root / "build" / "check" / version
            for p in cached_diffs(cache, root / "src") if cache.is_dir() else []:
                h.update(p.relative_to(cache).as_posix().encode("utf-8") + b"\0" + hashlib.sha256(p.read_bytes()).digest())
            digest = h.hexdigest()
    _DIGESTS[(version, root)] = digest
    return digest


def memoised(version: str, label: str, compute, root: Path | None = None):
    """compute()'s value (JSON: lists, dicts with string keys, strings, numbers), memoised under
    build/progress_memo/<version>/ on inputs_digest and `label` (which must name everything else the value depends
    on). Read back when the key is the same; computed, written and returned otherwise (as read back from JSON, so
    both ways give the same value). Not memoised when the tree cannot be described (inputs_digest is None); FRESH
    computes again and writes over it."""
    root = ROOT if root is None else root
    digest = inputs_digest(version, root)
    if digest is None:
        return json.loads(json.dumps(compute()))
    folder = root / "build" / "progress_memo" / version
    path = folder / f"{label}-{digest[:32]}.json"
    if not FRESH and path.is_file():
        try:
            data = json.loads(path.read_text(encoding="utf-8"))
            if data.get("label") == label and data.get("digest") == digest:
                return data["value"]
        except (OSError, ValueError, KeyError):
            pass
    text = json.dumps({"label": label, "digest": digest, "value": compute()})
    try:
        folder.mkdir(parents=True, exist_ok=True)
        tmp = folder / f"{path.name}.{os.getpid()}.tmp"
        tmp.write_text(text, encoding="utf-8")
        os.replace(tmp, path)
        for old in sorted(folder.glob("*.json"), key=lambda q: q.stat().st_mtime, reverse=True)[MEMO_KEEP:]:
            old.unlink(missing_ok=True)
    except OSError:
        pass   # an unwritable memo costs the next run its time, nothing else
    return json.loads(text)["value"]


def verdict(row: dict) -> str:
    """A read's verdict: `pass` or `fail` (lower case, as the file has it; `pending` on a draw recorded before
    2026-12-15, which counts for nothing)."""
    return (row.get("verdict") or "").strip().lower()


def failures(row: dict) -> int | None:
    """The functions a recorded read failed: its `failed` column; 0 for a pass that does not record it; None for a
    fail that does not."""
    text = (row.get("failed") or "").strip()
    if text.isdigit():
        return int(text)
    return 0 if verdict(row) == "pass" else None


STANDARD_READ = 20   # CLAUDE.md: a sampled read is of 20 random functions (tools/family_read.py's STANDARD_SIZE)


def sampled(row: dict) -> int:
    """A recorded read's sample size (0 when the row has none)."""
    size = (row.get("sample_size") or "").strip()
    return int(size) if size.isdigit() else 0


def family_states(reads: list[dict], keys: dict[str, str], sizes: dict[str, int] | None = None) -> dict[str, dict]:
    """Per family with a recorded read, what its reads mean now: {family: {"row", "state", "detail", "date",
    "sampled", "failed", "key"}}. `keys` is each sub-family's key now (refl_families.family_keys), `sizes` its number
    of functions now (the same at every read of today's key: membership is in the key). Only the reads whose `key` is
    the family's key now count (owner, 2026-12-15: a read stands until the family's generated text or its membership
    changes), and of those: any fail decides, state "failed" (the latest fail; fail-closed, so a later pass of the
    same key never hides it); else the latest pass of STANDARD_READ functions or more, or of all of the family's
    functions (`sizes`; unknown, only STANDARD_READ or more), state "passed"; else the latest pass, state "short"
    (detail: a smaller sample does not count). "row" is that read. With none, the family keeps its latest recorded
    read, as "changed" (detail: why it no longer counts): its key is another (the text or membership changed since),
    or it has none (a read made before reads were keyed, or of no sub-family). A `pending` row (a draw recorded before
    2026-12-15) is no read."""
    by_family: dict[str, list[tuple[int, dict]]] = {}
    for i, r in enumerate(reads):
        by_family.setdefault(r["family"].strip(), []).append((i, r))
    out = {}
    for f, rows in by_family.items():
        rows = [r for _, r in sorted(rows, key=lambda t: ((t[1].get("date") or ""), t[0]))]   # oldest first
        recorded = [r for r in rows if verdict(r) in ("pass", "fail")]
        if not recorded:
            continue
        now = keys.get(f)
        same = [r for r in recorded if now and (r.get("key") or "").strip() == now]
        whole = (sizes or {}).get(f)
        enough = [r for r in same if verdict(r) == "pass"
                  and (sampled(r) >= STANDARD_READ or (whole is not None and sampled(r) >= whole))]
        fails = [r for r in same if verdict(r) == "fail"]
        if fails:
            r, st, detail = fails[-1], "failed", ""
        elif enough:
            r, st, detail = enough[-1], "passed", ""
        elif same:
            r, st = same[-1], "short"
            of = whole if whole is not None else "unknown number of"
            detail = (f"a pass of {sampled(r)} of its {of} functions: a pass counts only on {STANDARD_READ} or on all "
                      "of them")
        else:
            r = recorded[-1]
            had = (r.get("key") or "").strip()
            st = "changed"
            detail = ("its generated text or membership changed since; a new read counts" if had and now
                      else "read before reads were keyed on the family's text and membership (2026-12-15); a new "
                           "read counts" if now
                      else "not a sub-family read now")
        out[f] = {"row": r, "state": st, "detail": detail, "date": (r.get("date") or "").strip(),
                  "sampled": sampled(r), "failed": failures(r), "key": (r.get("key") or "").strip()}
    return out


def read_text(v: dict) -> str:
    """A family's read in words (family_states' entry, or names_report's): `date: x of N failed`."""
    failed = "an unrecorded number" if v.get("failed") is None else f"{v['failed']}"
    return f"{v.get('date', '')}: {failed} of {v.get('sampled', 0)} failed"


def read_fields(v: dict | None) -> dict:
    """The figures of a family_states entry that names_report carries (none for a family not read)."""
    if not v:
        return {}
    return {"sampled": v["sampled"], "failed": v["failed"], "read_key": v["key"]}


def split_classes(version: str, memo: bool = False) -> list[tuple[str, int, str, str, str]]:
    """Every function of the directories read as sub-families, with its sub-family and text hash (the module's
    `classes`; with `memo`, its `classes_memo`)."""
    out: list = []
    for d in sorted(SPLIT):
        mod = split_module(d)
        out += mod.classes_memo(version) if memo else mod.classes(version)
    return out


def split_keys(classes: list[tuple[str, int, str, str, str]]) -> dict[str, str]:
    """Each sub-family's key now (the module's family_keys over split_classes' rows of its directory)."""
    keys: dict[str, str] = {}
    for d in sorted(SPLIT):
        keys.update(split_module(d).family_keys([c for c in classes if c[0].startswith(f"src/{d}/")]))
    return keys


def split_sizes(classes: list[tuple[str, int, str, str, str]]) -> dict[str, int]:
    """Each sub-family's number of functions now (split_classes' rows; family_states' `sizes`)."""
    sizes: dict[str, int] = {}
    for c in classes:
        sizes[c[3]] = sizes.get(c[3], 0) + 1
    return sizes


def names_report(version: str, rows: list[dict], qa: dict[int, tuple[str, bool]],
                 reads_path: Path = FAMILY_READS, classes: list | None = None) -> dict:
    """The figures CLAUDE.md, "Purpose and completion", defines and the completeness table does not: the names of
    the byte-matching, hand-written functions with no steering form (`complete`), loose and strict, tested on each
    function's own text (by file when the tool does not find its definition), and the loose ones by where the
    function list's name comes from (NAME_TIERS); per generated directory not read as sub-families, the matching
    functions whose file has no placeholder ("clean, not yet read"); per sub-family, its matching functions and its
    read (family_states, on the keys now: split_keys over `classes`, split_classes(version) when not given). Those of
    a sub-family whose read of today's key passed are "read and passed" (`read_passed`, and `read_passed_families`
    with each one's figures); those of one whose read failed (`read_failed`) or no longer counts (`read_stale`) are
    shown per sub-family and do not count. Reporting only."""
    by_addr = {int(r["address"], 16): r for r in rows}
    zero = lambda: {"functions": 0, "bytes": 0}  # noqa: E731
    out = {"loose": zero(), "strict": zero(), "by_file": zero(), "loose_fails": {k: zero() for k in LOOSE_REASONS}, "own_name_listed": zero(),
           "documented": zero(),
           **{k: zero() for k in NAME_TIERS},
           "generated": {d: {"matching": zero(), "clean": zero()} for d in sorted(GENERATED_DIRS)},
           "by_checks": zero(), "by_checks_steered": zero(), "by_checks_strict": zero(),
           "read_passed": zero(), "read_failed": {}, "read_stale": {}, "subfamilies": {}, "read_history": []}
    classes = split_classes(version) if classes is None else classes
    keys = split_keys(classes)
    family_of = {(c[0], c[1]): c[3] for c in classes}
    states, out["read_history"] = split_states(family_states(read_family_reads(reads_path), keys,
                                                             split_sizes(classes)))
    states = {f: v for f, v in states.items() if f not in UNCOUNTED_SUBFAMILIES and f not in COUNTED_BY_CHECKS}
    sorters: dict[str, tuple] = {}
    for d in sorted(SPLIT):
        mod = split_module(d)
        sorters[d] = (mod, None, {})
        out["subfamilies"][d] = {}
        for s, what in mod.SUBFAMILIES.items():
            v = states.get(s)
            out["subfamilies"][d][s] = {**zero(), "what": what, "state": v["state"] if v else
                                        "checks" if s in COUNTED_BY_CHECKS else "not read",
                                        "date": v["date"] if v else "",
                                        "sample_size": str(v["sampled"]) if v else "",
                                        "detail": v["detail"] if v else UNCOUNTED_SUBFAMILIES.get(s, ""),
                                        "key": keys.get(s, ""), **read_fields(v)}
    out["read_passed_families"] = {f: {"date": v["date"], **read_fields(v)} for f, v in states.items()
                                   if v["state"] == "passed"}
    for f, v in states.items():
        if v["state"] != "passed":
            bucket = "read_failed" if v["state"] == "failed" else "read_stale"
            out[bucket][f] = {**zero(), "date": v["date"], "sample_size": str(v["sampled"]), "state": v["state"],
                              "detail": v["detail"], "subfamily": True, **read_fields(v)}
    files: dict[Path, str | None] = {}

    def scan(src: Path) -> str | None:
        """The file's code (code_only), read once per run."""
        if src not in files:
            files[src] = code_only(src.read_text(encoding="utf-8", errors="replace")) if src.is_file() else None
        return files[src]

    def add(key: dict, a: int) -> None:
        key["functions"] += 1
        key["bytes"] += int(by_addr[a]["size"])

    done: set[int] = set()
    clean_file: dict[Path, bool] = {}
    for rel, entries in cache_objects(version):
        if not isinstance(entries, list):
            continue
        gen = rel.parts[0] if rel.parts[0] in GENERATED_DIRS else None
        mine = [e for e in entries if e.get("address") in by_addr and e["address"] not in done
                and qa.get(e["address"], ("",))[0] == ("match_generated" if gen else "complete")]
        if not mine:
            continue
        src = source_of(rel)
        s = scan(src)
        for e in mine:
            a = e["address"]
            if a in done:
                continue  # a second symbol of the same function
            done.add(a)
            if gen:
                add(out["generated"][gen]["matching"], a)
                if s is None:
                    continue
                if gen in SPLIT:   # by sub-family: its rule is the floor, its own read decides
                    sub = family_of.get((src.relative_to(ROOT).as_posix(), a))
                    if sub is None:   # not in `classes` (a test's made-up list): the rule, here
                        mod, headers, raws = sorters[gen]
                        if headers is None:
                            headers = mod.Headers(ROOT)
                            sorters[gen] = (mod, headers, raws)
                        if src not in raws:
                            raws[src] = src.read_text(encoding="utf-8", errors="replace")
                        sub = mod.classify(raws[src], e.get("name", ""), src, headers)[0]
                    add(out["subfamilies"][gen][sub], a)
                    if sub in COUNTED_BY_CHECKS:
                        add(out["by_checks_steered" if qa[a][1] else "by_checks"], a)
                        if not qa[a][1] and names_of(s, e.get("name", ""), src.relative_to(ROOT).as_posix())[1]:
                            add(out["by_checks_strict"], a)
                        continue
                    st = out["subfamilies"][gen][sub]["state"]
                    if st == "passed":
                        add(out["read_passed"], a)
                    elif st != "not read":
                        add(out["read_failed" if st == "failed" else "read_stale"][sub], a)
                    continue
                if src not in clean_file:
                    clean_file[src] = not placeholders(s)
                if clean_file[src]:
                    add(out["generated"][gen]["clean"], a)
                continue
            if s is None:
                continue
            where = src.relative_to(ROOT).as_posix()
            loose, strict, by_file = names_of(s, e.get("name", ""), where)
            for k, v in (("loose", loose), ("strict", strict), ("by_file", by_file)):
                if v:
                    add(out[k], a)
            if loose:
                add(out[name_tier(by_addr[a])], a)
                if documented_of(s, e.get("name", ""), where):
                    add(out["documented"], a)
            else:
                why = loose_reason(s, e.get("name", ""), where) or "body_type"
                add(out["loose_fails"][why], a)
                if why == "own_name" and not PLACEHOLDER.search(by_addr[a].get("name", "")):
                    add(out["own_name_listed"], a)  # the function list has a real name the source does not use yet
    return out


def quality_names(version: str, rows: list[dict], memo: bool = True) -> tuple[dict[int, tuple[str, bool]], dict, dict]:
    """(quality_by_address, quality_report, names_report) of `rows`, the three expensive figures together, memoised
    (memoised: on the tree, check.py's cache, and here `rows` and the VERIFIED, TESTED and FUNCTIONAL sets they are
    judged with) unless `memo` is false. The sub-families come from refl_families' own memo (split_classes)."""
    def compute() -> dict:
        qa = quality_by_address(version, rows)
        return {"qa": [[a, k, s] for a, (k, s) in sorted(qa.items())],
                "quality": quality_report(version, rows, qa=qa),
                "names": names_report(version, rows, qa, classes=split_classes(version, memo=memo))}
    if memo:
        h = hashlib.sha256()
        for r in rows:
            h.update(f"{r['address']},{r['size']},{r['status']},{r.get('name', '')},{r.get('name_source', '')}\n"
                     .encode("utf-8"))
        for among in (VERIFIED, TESTED, FUNCTIONAL):
            h.update((",".join(f"{a:x}" for a in sorted(among)) + "\n").encode("utf-8"))
        got = memoised(version, f"quality-{h.hexdigest()[:16]}", compute, root=ROOT)
    else:
        got = json.loads(json.dumps(compute()))
    return {a: (k, s) for a, k, s in got["qa"]}, got["quality"], got["names"]


def read_state(v: dict) -> str:
    """A sub-family's read, in words (names_report's `subfamilies`)."""
    st = v["state"]
    if st == "checks":
        return "counted by the checks hand-written code must pass"
    if st == "not read":
        return f"not counted ({v['detail']})" if v.get("detail") else "not read, not counted"
    if st == "passed":
        return f"read and passed ({read_text(v)}), counted"
    if st == "failed":
        return f"read and failed ({read_text(v)}), not counted until its text or membership changes and a new read passes"
    return f"read ({read_text(v)}), not counted: {v['detail']}"


def print_names(n: dict, q: dict, overall: dict) -> None:
    total = overall["bytes"]

    def row(label: str, v: dict, mark: str = "") -> None:
        print(f"| {mark}{label}{mark} | {v['functions']:,} | {v['bytes'] / 1e6:.2f} MB | "
              f"{mark}{100 * v['bytes'] / total:.2f}%{mark} |")
    print("| Names, beside the headline (CLAUDE.md, \"Purpose and completion\") | Functions | Bytes | Share of code |")
    print("|---|---|---|---|")
    row(NAME_KINDS["loose"], n["loose"])
    for k, label in NAME_TIERS.items():
        row(label, n[k])
    row(DOCUMENTED, n.get("documented", {"functions": 0, "bytes": 0}))
    row(NAME_KINDS["strict"], n["strict"])
    for d, g in n["generated"].items():
        if d in n.get("subfamilies", {}):
            for s, v in n["subfamilies"][d].items():
                row(f"Generated `src/{d}/`, sub-family `{s}` ({v['what']}; matching): {read_state(v)}", v)
            continue
        row(f"Generated `src/{d}/`, clean, not yet read (matching, file free of placeholders; "
            f"{g['matching']['functions']:,} match)", g["clean"])
    row("Generated, counted by the checks hand-written code must pass (no steering form)", n["by_checks"])
    row("Generated, the same but for a steering form, not counted", n["by_checks_steered"])
    row("Generated, read and passed (`data/family_reads.csv`)", n["read_passed"])
    if n.get("read_history"):
        print("(only a sub-family's read counts: the rows of `data/family_reads.csv` about anything else are history "
              f"({', '.join('`' + f + '`' for f in n['read_history'])}). Each sub-family's rule is in its tool's "
              "docstring, tools/refl_families.py.)")
    print()
    print("| Hand-written clean in form, failing loose, by the first reason | Functions | Bytes | Share of code |")
    print("|---|---|---|---|")
    for k, label in LOOSE_REASONS.items():
        row(label, n["loose_fails"][k])
    print(f"(of those whose own name is a placeholder, {n['own_name_listed']['functions']:,} have a real name in "
          "data/functions/ that their source does not use yet.)")
    print(f"(names are tested on each such function's own text; {n['by_file']['functions']:,} of them by file, "
          "where the tool did not find the definition. Placeholders: fn_<addr>, Unk... types other than UnkNoArg, "
          "field_0x.., unk_<addr>, g_unk_..., vf_<slot>; refl_ roles are names, and so is a documented unknown "
          "of its class. Comments and strings do not count. "
          "Names are a floor a tool can see, not a reading.)")
    print(named_line(n, overall))


def named(n: dict) -> dict:
    """Named (owner, 2026-11-23): names loose, own name from a source plus own name inferred."""
    s, i = n["named_sourced"], n["named_inferred"]
    return {"functions": s["functions"] + i["functions"], "bytes": s["bytes"] + i["bytes"]}


def named_line(n: dict, overall: dict) -> str:
    total = overall["bytes"]

    def pct(v: dict) -> str:
        return f"{100 * v['bytes'] / total:.2f}%"
    s, i, u, a = n["named_sourced"], n["named_inferred"], n["named_unlisted"], named(n)
    d = n.get("documented", {"functions": 0, "bytes": 0})
    return (f"Named (names loose, own name in the function list): **{pct(a)}** ({a['functions']:,} functions) = from a "
            f"source {pct(s)} ({s['functions']:,}) + inferred {pct(i)} ({i['functions']:,}); a real name in the "
            f"source only, not counted, {pct(u)} ({u['functions']:,}); names loose touching a documented unknown "
            f"{pct(d)} ({d['functions']:,}).")


def names_line(n: dict, q: dict, overall: dict) -> str:
    total = overall["bytes"]

    def pct(v: dict) -> str:
        return f"{100 * v['bytes'] / total:.2f}%"
    clean = {"functions": sum(g["clean"]["functions"] for g in n["generated"].values()),
             "bytes": sum(g["clean"]["bytes"] for g in n["generated"].values())}
    s, i, u, a = n["named_sourced"], n["named_inferred"], n["named_unlisted"], named(n)
    d = n.get("documented", {"functions": 0, "bytes": 0})
    return (f"Names, whole binary (`tools/progress.py --quality`), a second figure beside the headline, not a cut to "
            f"it: named **{pct(a)}** ({a['functions']:,} functions) = own name from a source {pct(s)} "
            f"({s['functions']:,}) + own name inferred {pct(i)} ({i['functions']:,}); a real name in the source only, "
            f"not counted, {pct(u)} ({u['functions']:,}). Of byte-matching, hand-written, no steering form: names loose "
            f"{pct(n['loose'])} ({n['loose']['functions']:,} functions; touching a documented unknown {pct(d)}, "
            f"{d['functions']:,}), names strict {pct(n['strict'])} "
            f"({n['strict']['functions']:,}), per function ({n['by_file']['functions']:,} by file); generated, clean, "
            f"not yet read {pct(clean)} ({clean['functions']:,}); "
            + "".join(f"generated, read and failed ({f}, {read_text(v)}) {pct(v)} ({v['functions']:,}); "
                      for f, v in n.get("read_failed", {}).items())
            + f"generated, counted by the same checks {pct(n['by_checks'])} ({n['by_checks']['functions']:,}); "
            + f"generated, read and passed {pct(n['read_passed'])} ({n['read_passed']['functions']:,}"
            + "".join(f"; {f}, {read_text(v)}" for f, v in n.get("read_passed_families", {}).items()) + ")"
            + "".join(f"; read, not counted ({f}: {v['detail']}) {pct(v)} ({v['functions']:,})"
                      for f, v in n.get("read_stale", {}).items())
            + ". Names are a floor a tool can see, not a reading.")


def fuzzy_report(version: str, rows: list[dict], verified: frozenset[int] | None = None) -> dict:
    """Partial credit by closeness (module docstring, --fuzzy): {score_pct, near: drafts at 95% or more,
    by_band: bytes by similarity band of the functions not yet done}."""
    from dread import drafts_index
    verified = VERIFIED if verified is None else verified
    close: dict[int, float] = {}
    for r in drafts_index.read(drafts_index.directory(ROOT)):
        try:
            v = float(r["similarity"]) / 100
        except ValueError:
            continue  # a draft that does not build has no similarity
        a = int(r["address"], 16)
        close[a] = max(close.get(a, 0.0), v)
    cache = ROOT / "build" / "check" / version
    if cache.is_dir():
        for p in cached_diffs(cache):
            try:
                entries = json.loads(p.read_text(encoding="utf-8"))["entries"]
            except (OSError, ValueError, KeyError, TypeError):
                continue
            for e in entries:
                if isinstance(e.get("address"), int) and isinstance(e.get("score"), (int, float)):
                    close[e["address"]] = max(close.get(e["address"], 0.0), float(e["score"]))
    total = credit = 0.0
    near = {"functions": 0, "bytes": 0}
    bands = {"95-100%": 0, "80-95%": 0, "50-80%": 0, "under 50%": 0}
    for r in rows:
        a, size = int(r["address"], 16), int(r["size"])
        total += size
        if r["status"] == "O" or (r["status"] == "m" and a in verified):
            credit += size
            continue
        v = close.get(a, 0.0)
        credit += size * v
        if a in close:
            bands["95-100%" if v >= 0.95 else "80-95%" if v >= 0.8 else "50-80%" if v >= 0.5 else "under 50%"] += size
            if v >= 0.95:
                near["functions"] += 1
                near["bytes"] += size
    return {"score_pct": 100 * credit / total if total else 0.0, "near": near, "by_band": bands,
            "src_scores": cache.is_dir()}


def fuzzy_line(f: dict) -> str:
    n = f["near"]
    return (f"Near misses, whole binary (`tools/progress.py --fuzzy`): {n['functions']:,} functions not yet done "
            f"are at 95% similarity or more ({n['bytes'] / 1e6:.2f} MB); fuzzy match, each function's bytes "
            f"weighted by its similarity, {f['score_pct']:.2f}%. Closeness, not completion: no threshold uses it.")


HANDOFF = ROOT / "docs" / "HANDOFF.md"
BEGIN, END = "<!-- progress:begin -->", "<!-- progress:end -->"
WHOLE, BOOT = "Whole binary (`L` excluded)", "Boot slice (from `nnMain`, direct calls)"
NAMES_PREFIXES = ("Names, whole binary", "Readable and matching, whole binary")  # the second: before 2026-11-23


def table_row(label: str, t: dict) -> str:
    b = t["by_status"]
    return (f"| {label} | {t['functions']:,} | {t['bytes'] / 1e6:.2f} MB | **{t['matching_bytes_pct']:.2f}%** "
            f"({b['O']['functions']:,}) | {t['usable_bytes_pct']:.2f}% | {b['U']['functions']:,} |")


def update_handoff(path: Path, overall: dict, boot: dict | None, quality_text: str | None = None,
                   fuzzy_text: str | None = None, names_text: str | None = None) -> None:
    """Replace the generated table in the handoff; keep the old boot row when no slice was computed, and the
    old completeness line when it was not computed (it needs check.py's cache)."""
    text = path.read_text(encoding="utf-8")
    if BEGIN not in text or END not in text:
        raise SystemExit(f"{path}: no {BEGIN} ... {END} block")
    head, rest = text.split(BEGIN, 1)
    old, tail = rest.split(END, 1)
    old_boot = next((ln for ln in old.splitlines() if ln.startswith(f"| {BOOT} |")), None)
    boot_row = table_row(BOOT, boot) if boot else old_boot
    cmd = "tools/progress.py --slice boot --handoff" if boot else "tools/progress.py --handoff"
    kept = "" if boot else " (the boot row is kept from the last `--slice boot` run)"
    lines = [f"Generated by `{cmd}` on {datetime.date.today().isoformat()} from `data/functions/`{kept}; "
             "rerun it rather than edit.", "",
             "| Scope | Functions | Bytes | `O` matching (bytes) | `O`+`m` usable | `U` left |",
             "|---|---|---|---|---|---|", table_row(WHOLE, overall)]
    if boot_row:
        lines.append(boot_row)
    if "verified" in overall:
        v = overall["verified"]
        tes = overall.get("tested", {"functions": 0, "bytes": 0})
        lines += ["", f"Done, whole binary (`O`, or `m` that `tools/equiv_test.py` proved equivalent): "
                      f"**{overall['done_bytes_pct']:.2f}%**; {v['functions']:,} of the "
                      f"{overall['by_status']['m']['functions']:,} `m` functions are verified ({v['bytes']:,} bytes"
                      + "".join(f"; {len(a)} of them with a cross-check {why}, listed apart"
                                for why, a in sorted(overall.get("verified_apart", {}).items()) if a) + "); "
                      f"{tes['functions']:,} more are tested only (the emulator test alone, tier 3, not done; "
                      f"{tes['bytes']:,} bytes)."]
    quality_text = quality_text or next((ln for ln in old.splitlines() if ln.startswith("Completeness, whole binary")), None)
    if quality_text:
        lines += ["", quality_text]
    names_text = names_text or next((ln for ln in old.splitlines() if ln.startswith(NAMES_PREFIXES)), None)
    if names_text:
        lines += ["", names_text]
    fuzzy_text = fuzzy_text or next((ln for ln in old.splitlines() if ln.startswith("Near misses, whole binary")), None)
    if fuzzy_text:
        lines += ["", fuzzy_text]
    path.write_text(head + BEGIN + "\n" + "\n".join(lines) + "\n" + END + tail, encoding="utf-8", newline="\n")


def summary_lines(overall: dict, h: dict | None, why_not: str = "", n: dict | None = None) -> list[str]:
    """The default output's figures (module docstring): done, the headline (`h`, headline(); None with `why_not` when
    it was not computed), of the headline's functions those with no placeholder (`n`, names_report) and `U` left."""
    total = overall["bytes"] or 1
    o, u, v = overall["by_status"]["O"], overall["by_status"]["U"], overall["verified"]
    out = [f"done (O, or m proved equivalent): {overall['done_bytes_pct']:.4f}% of code "
           f"({o['functions'] + v['functions']:,} functions)"]
    if h is not None:
        out.append(f"headline ({HEADLINE.lower()}: no steering form; hand-written, or a generated class description): "
                   f"{100 * h['bytes'] / total:.4f}% of code ({h['functions']:,} functions)")
    else:
        out.append(f"headline: not computed ({why_not})")
    if n is not None:
        strict = n["strict"]["bytes"] + n["by_checks_strict"]["bytes"]
        out.append(f"of it, no placeholder in the function's own text (a guessed name is not told apart): "
                   f"{100 * strict / total:.4f}% of code")
    out.append(READ_RIGHT)
    out.append(f"U left (not decompiled): {u['functions']:,} functions, {u['bytes']:,} bytes, "
               f"{100 * u['bytes'] / total:.4f}% of code")
    return out


def main() -> int:
    global FRESH
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--json", type=Path, help="also write the report as JSON")
    ap.add_argument("--status", action="store_true",
                    help="also the matching, usable, done and tested lines and the table by status")
    ap.add_argument("--subsystems", action="store_true", help="also the table by subsystem (--top rows)")
    ap.add_argument("--top", type=int, help="rows of the --subsystems table (default 15; given alone, it asks for the "
                                            "table)")
    ap.add_argument("--no-headline", action="store_true",
                    help="leave the headline out (it needs check.py's cache; the rest is quick)")
    ap.add_argument("--fresh", action="store_true",
                    help="compute the memoised figures again (build/progress_memo/), and write them over the memo")
    ap.add_argument("--version", default="2.1.0", help="dump version whose Ghidra export a slice uses (default 2.1.0)")
    sl = ap.add_mutually_exclusive_group()
    sl.add_argument("--slice", choices=["boot"], help="also report the functions reachable from nnMain")
    sl.add_argument("--slice-from", metavar="NAME|ADDR", help="also report the functions reachable from this one")
    ap.add_argument("--handoff", nargs="?", const=HANDOFF, type=Path, metavar="PATH",
                    help="rewrite the generated status table in docs/HANDOFF.md (or PATH)")
    ap.add_argument("--origin", action="store_true",
                    help="split matched bytes into hand-typed and generated source (needs build/check/<version>/)")
    ap.add_argument("--quality", action="store_true",
                    help="the functions by the qualities each needs: byte-matching, and clean in form (the headline), "
                         "with names beside it (needs build/check/<version>/)")
    ap.add_argument("--fuzzy", action="store_true",
                    help="partial credit by similarity: the drafts' rows, and check.py's cache when it is there")
    ap.add_argument("--units", action="store_true",
                    help="the translation units by state (tools/tu_status.py has the per-unit views)")
    args = ap.parse_args()
    if args.handoff and args.slice_from:
        ap.error("--handoff takes the boot slice or none, not --slice-from")
    if args.top is not None:
        args.subsystems = True   # `--top N` alone, as before 2026-12-15, still prints the table
    args.top = 15 if args.top is None else args.top
    FRESH = args.fresh

    global VERIFIED, FUNCTIONAL, TESTED, CROSSCHECK_APART
    VERIFIED = verified_addresses()
    TESTED = tested_addresses()
    FUNCTIONAL = functional_addresses()
    import equiv_test
    CROSSCHECK_APART = equiv_test.crosscheck_apart()
    rows = load()
    library = [r for r in rows if r["status"] == "L"]
    game = [r for r in rows if r["status"] != "L"]
    overall = tally(game)
    by_sub = defaultdict(list)
    for r in game:
        by_sub[r["subsystem"].rstrip("?")].append(r)
    subs = {k: tally(v) for k, v in by_sub.items()}

    report = {"overall": overall, "library_functions": len(library), "subsystems": subs}
    cache = (ROOT / "build" / "check" / args.version).is_dir()
    if args.quality and not cache:
        cache_objects(args.version)   # says what is missing and stops
    if cache and (args.quality or args.handoff or not args.no_headline):
        _, report["quality"], report["names"] = quality_names(args.version, game)
        report["headline"] = headline(report["quality"], report["names"])

    print(f"main: {len(rows)} functions; {len(library)} library (L, excluded); "
          f"{overall['functions']} counted, {overall['bytes']:,} bytes")
    why_not = ("--no-headline" if args.no_headline else
               f"no check.py cache for {args.version}: run tools/check.py --version {args.version}")
    print("\n".join(summary_lines(overall, report.get("headline"), why_not, report.get("names"))))
    if args.status:
        print()
        print_status(overall)
    if args.subsystems:
        print()
        print("| Subsystem | Functions | Bytes | O | m+M+W |")
        print("|---|---|---|---|---|")
        for name, t in sorted(subs.items(), key=lambda kv: -kv[1]["bytes"])[:args.top]:
            b = t["by_status"]
            print(f"| {name} | {t['functions']:,} | {t['bytes']:,} | {b['O']['functions']} | "
                  f"{b['m']['functions'] + b['M']['functions'] + b['W']['functions']} |")
    if args.slice or args.slice_from:
        s = slice_report(args.version, rows, args.slice == "boot", args.slice_from)
        report["slice"] = s
        label = "boot slice" if s["kind"] == "boot" else "slice"
        print()
        print(f"{label}: reachable from {s['root']} ({s['root_address']}) by direct calls: "
              f"{s['functions']} functions; {s['library_functions']} library (L, excluded); "
              f"{s['overall']['functions']} counted, {s['overall']['bytes']:,} bytes")
        print_status(s["overall"])
        print()
        print(s["caveat"])

    if args.origin:
        report["origin"] = origin_report(args.version, game)
        print()
        print("matched bytes by origin of the source (hand-typed code is the completion metric):")
        print_origin(report["origin"], overall)

    if args.quality:
        print()
        print("completeness by the qualities each function needs, byte-matching and clean in form (whole binary):")
        print_quality(report["quality"], overall, report["names"])
        print()
        print("names, a second figure beside the headline, and generated code that reads as source:")
        print_names(report["names"], report["quality"], overall)

    if args.fuzzy or args.handoff:
        report["fuzzy"] = fuzzy_report(args.version, game)
    if args.fuzzy:
        f = report["fuzzy"]
        print()
        print(fuzzy_line(f))
        print("bytes of the functions not yet done, by similarity: "
              + ", ".join(f"{k} {v / 1e6:.2f} MB" for k, v in f["by_band"].items())
              + ("" if f["src_scores"] else " (drafts only: no check.py cache for the scores of src/)"))

    if args.units:
        import tu_map
        import tu_status
        units = tu_status.build(tu_map.load_map(), rows, VERIFIED)
        report["units"] = tu_status.by_state(units)
        print()
        print("translation units by state (data/tu_map.csv; tools/tu_status.py --list STATE, --unit U):")
        print("\n".join(tu_status.state_table(units)))

    if args.handoff:
        update_handoff(args.handoff, overall, report["slice"]["overall"] if "slice" in report else None,
                       quality_line(report["quality"], overall, report["names"]) if "quality" in report else None,
                       fuzzy_line(report["fuzzy"]) if "fuzzy" in report else None,
                       names_line(report["names"], report["quality"], overall) if "names" in report else None)
    if args.json:
        args.json.parent.mkdir(parents=True, exist_ok=True)
        args.json.write_text(json.dumps(report, indent=1), encoding="utf-8")
    return 0


if __name__ == "__main__":
    # Run as a script, this module is __main__; the tools it imports (refl_families, equiv_test) `import progress`.
    # Make that this module, so --fresh (FRESH) and the memo's digest reach them, not a second copy's.
    sys.modules.setdefault("progress", sys.modules[__name__])
    raise SystemExit(main())
