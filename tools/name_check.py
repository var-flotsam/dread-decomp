#!/usr/bin/env python3
"""Does every name that is not an address stand for one address of the original?

tools/check.py verifies a relocation's target when the symbol is `fn_<addr>`, `g_unk_<addr>` or a name
that data/functions/ carries. A reference to anything else (a named constructor declared in a header, a
vtable by class name, a function-local static) is counted as unchecked: 92,122 of them on 2026-11-11.
The original still says where each such reference points, and one name must point to one place. This
collects, for every matching function, the address the original has at each reference to a name
check.py cannot resolve, and reports the names whose references point to more than one address: a
reference to the wrong function or object, or one name used for different things in different files
(two file-local types of one name, which the port's link cannot tell apart).

A name with internal linkage (a static, or its guard, in a `static` function or an anonymous namespace; a
label) is compared within its own source only. A static in an inline function with external linkage is one
object in the program, so it is compared across sources: the same inline function defined in two files
with statics at two addresses is two functions of the original under one name. References the original does not encode as a whole address (an unpaired page or
low part) are left out. A function that is one branch to another (the 4-byte thunks in front of the
imports' stubs) counts as the function it branches to. Functions with the same code (the same
instructions once branch targets and page addresses are left out: several instantiations of one
template, a second copy of an inline function) count as one meaning too, and are counted apart.

Usage:
  python tools/name_check.py --version 2.1.0            # the report; exit 0
  python tools/name_check.py --version 2.1.0 --strict   # exit 1 when a name points to more than one address, or
                                                        # a target is read through an unrecorded GOT cell (GOT-SLOTS)
  python tools/name_check.py --version 2.1.0 --base origin/main
                                                        # the report, and each shared static (below) that a source
                                                        # changed since the merge base references (SHARED-STATIC)
--strict fails on every such name but a static of an inline function referenced from more than one source at
different addresses, which is reported only (`INLINE-STATIC`); a static whose references all lie in one source,
a function's own included, fails. The other way (issue #1173): one address of the original's writable data that two
different statics or guards point to (shared) is two objects of our link where the original has one; the same
symbol in two sources (a file-local static of a header's function compiled into both) is one name there. The tree
had 350 such addresses when this was added (2026-12-13), most of them one helper's static spelled in two scopes or
reflection templates' statics. They are counted, never failed: a concern of the port's link, which is on hold (the
2026-12-15 friction audit, A31; the ratchet data/shared_statics.csv and its failure are gone, having failed one pull
request and caught nothing). With `--base REF` the addresses one of whose statics or guards a source changed since
the merge base of REF and HEAD references (committed, staged, unstaged or untracked) are listed, `SHARED-STATIC`
with each static and its references: the ones the change may have added, to read and name once (one function's
static, or one shared helper whose static it is). A header's change reaches the sources that include it unseen, so
this is a list to read, never a failure. One target, one GOT slot (issue #1172): a target that matching functions reach through
more than one GOT cell (slot_conflicts) fails --strict (`GOT-SLOTS`) unless KNOWN_GOT_SLOTS records it with exactly
those cells and why (`GOT-SLOTS-KNOWN`): the original has five such targets in 2.1.0, each cell inside its GOT and
relocated to the target, recorded on 2026-12-14; check.py holds every cell to the GOT's bounds.
Reads the objects tools/check.py built (run it first) and the user's own dump. In the same pass it collects the
references to virtual tables that tools/gen_vtable_addresses.py derives its table from, and leaves them in check.py's
cache folder with what they were collected from (collection_key), so that the vtable check after it reads no object
again (friction audit B45).
"""

from __future__ import annotations

import argparse
import struct
import sys
from collections import Counter, defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
# First: the bytes of each tools/ module as this process imports it, which collection_key holds (as check.py's key does).
from dread import loaded_code  # noqa: E402
loaded_code.install()
from dread import vtable_addresses  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
WHOLE = ("call26", "jump26", "adrp+lo12", "got")
SENTINEL = 0x10


def is_local(symbol: str) -> bool:
    """A symbol that names something else in every object: a function-local static, its guard, a label."""
    return symbol.startswith(("_ZZ", "_ZGV", ".L"))


def file_local(symbol: str) -> bool:
    """A local symbol that is one object per source: a label, or a static (or its guard) in a function with
    internal linkage (`static`, mangled `_ZL`, or in an anonymous namespace). A static in an inline function
    with external linkage is one object in the whole program, so its references are compared across files."""
    if not is_local(symbol):
        return False
    return symbol.startswith((".L", "_ZZL", "_ZGVZL")) or "_GLOBAL__N_" in symbol


def through_thunks(address: int, size_of, word_at) -> int:
    """The address a call to `address` ends at when `address` is a 4-byte function holding one `b`."""
    for _ in range(3):
        word = word_at(address) if size_of(address) == 4 else None
        if word is None or word & 0xFC000000 != 0x14000000:
            break
        offset = word & 0x3FFFFFF
        address += (offset - (1 << 26) if offset & (1 << 25) else offset) << 2
    return address


def masked(code: bytes) -> bytes:
    """A function's code with what depends on where it and its targets are left out: the offsets of b and
    bl, the page of adrp, and the low 12 bits added to or loaded through a register that holds a page."""
    out = []
    pages: set[int] = set()
    for (w,) in struct.iter_unpack("<I", code[:len(code) // 4 * 4]):
        rd, rn = w & 31, (w >> 5) & 31
        if w & 0x7C000000 == 0x14000000:                       # b, bl
            w &= 0xFC000000
        elif w & 0x9F000000 == 0x90000000:                     # adrp
            pages.add(rd)
            w &= 0x9F00001F
        elif w & 0xFFC00000 == 0x91000000 and rn in pages:      # add xd, xn, #lo12
            pages.discard(rd)
            w &= 0xFFC003FF
        elif w & 0x3B000000 == 0x39000000 and rn in pages:      # load/store through a page
            w &= 0xFFC003FF
        else:
            pages.discard(rd)
        out.append(w)
    return struct.pack(f"<{len(out)}I", *out)


def inconsistent(uses: dict[tuple[str, str], list[tuple[int, str, int]]],
                 code_of=None) -> list[tuple[str, int, list]]:
    """[(symbol, the address most references point to, the references that point elsewhere)] from
    {(source for a local symbol else "", symbol): [(address pointed to, source, function address)]},
    the names with the most stray references first. With `code_of(address)` (a function's masked code, or
    None), a name whose addresses all hold the same code is left out."""
    out = []
    for (_scope, symbol), refs in uses.items():
        count = Counter(a for a, _s, _f in refs)
        if len(count) < 2:
            continue
        if code_of is not None:
            codes = {code_of(a) for a in count}
            if len(codes) == 1 and None not in codes:
                continue
        best = max(count.values())
        usual = min(a for a, n in count.items() if n == best)
        out.append((symbol, usual, sorted(r for r in refs if r[0] != usual)))
    out.sort(key=lambda t: (-len(t[2]), t[0]))
    return out


def sources_of(uses: dict[tuple[str, str], list[tuple[int, str, int]]], symbol: str) -> set[str]:
    """The sources whose functions reference `symbol` (a file-local symbol counts as its one source each)."""
    if file_local(symbol):
        return {"(file-local)"}
    return {src for (scope, sym), refs in uses.items() if sym == symbol and not scope for _a, src, _f in refs}


def failing_and_reported(everything: list[tuple[str, int, list]], uses) -> tuple[list, list]:
    """inconsistent()'s names split into (those --strict fails on, those it reports only: a static of an inline
    function referenced at different addresses from more than one source)."""
    reported = [t for t in everything if is_local(t[0]) and len(sources_of(uses, t[0])) > 1]
    return [t for t in everything if t not in reported], reported


STATICS = ("_ZZ", "_ZGV")   # a function-local static, a guard (a label, `.L`, names no object)
WRITABLE = ("data", "bss")


def shared(uses: dict[tuple[str, str], list[tuple[int, str, int]]],
           region_of=None) -> list[tuple[int, list[tuple[str, list]]]]:
    """[(address, [(symbol, its references at the address)])] for every address of the original that two or more
    different statics or guards point to: two objects of our link where the original has one, the converse of
    inconsistent()'s one name, one address (issue #1173). Symbols, not scopes, are compared: the same file-local
    static in two sources (a header's `static` function compiled into both, where the original's one unit is our
    two files) is one name. With `region_of(address)` (asmdiff.Original.region) only an address in the module's
    writable data counts, where no linker folds two objects into one."""
    at: dict[int, dict[str, list]] = defaultdict(lambda: defaultdict(list))
    for (_scope, symbol), refs in uses.items():
        if symbol.startswith(STATICS):
            for r in refs:
                at[r[0]][symbol].append(r)
    out = []
    for address, by in sorted(at.items()):
        if len(by) > 1 and (region_of is None or region_of(address) in WRITABLE):
            out.append((address, sorted((s, sorted(rs)) for s, rs in by.items())))
    return out


def touched(found: list[tuple[int, list[tuple[str, list]]]], changed: set[str]) -> list[tuple[int, list]]:
    """shared()'s addresses one of whose statics or guards a source in `changed` (paths from the repository's top)
    references: the ones a change to those sources may have added."""
    return [(a, syms) for a, syms in found if any(src in changed for _s, refs in syms for _t, src, _f in refs)]


def changed_since(ref: str) -> set[str]:
    """The paths the working tree changes against the merge base of `ref` and HEAD, the untracked ones under src/
    included; RuntimeError when git cannot say."""
    import changed_paths
    from equiv_audit import git_ok
    base = git_ok(ROOT, "merge-base", ref, "HEAD").strip()
    return set(changed_paths.worktree_changes(ROOT, base)) | set(changed_paths.untracked(ROOT, ("src",)))


def slot_conflicts(slots: dict) -> list[tuple[object, list[int]]]:
    """[(what a GOT cell holds, the cells)] for each target matched code reaches through more than one GOT cell
    (`slots`: target -> set of cell addresses, collect's `slots`). A linker gives a symbol one slot, but two
    symbols at one address get one each, so this is a list to read, not a failure (review of 2026-12-08, R2-14;
    check.py holds each cell to the GOT's bounds, asmdiff.Original.got_bounds)."""
    return sorted(((t, sorted(cells)) for t, cells in slots.items() if len(cells) > 1), key=lambda x: str(x[0]))


# The targets matched code reaches through more than one GOT cell that were recorded when --strict began to fail on
# the others (2026-12-14, issue #1172): target -> (its cells, why). In each, the original's own GOT has the two cells,
# each relocated by the module to the target, and both are inside the GOT (check.py holds every cell to its bounds);
# a linker gives a symbol one slot, so the likely cause is two symbols at one address (folded identical code, an
# alias). Each of our matching functions reads the cell the original's function reads at that place (check.py
# compares the cell), so this is the original's layout, not a pointer variable of ours.
_TWO_SYMBOLS = "the original's GOT has both cells, each relocated to this address"
KNOWN_GOT_SLOTS: dict[object, tuple[frozenset[int], str]] = {
    0x71000407f0: (frozenset({0x7101cbbb38, 0x7101cbcca0}), f"fn_71000407f0: {_TWO_SYMBOLS}"),
    0x710007ecd4: (frozenset({0x7101cbc290, 0x7101cc5f78}), f"CRntString_Destroy: {_TWO_SYMBOLS}"),
    0x7100096604: (frozenset({0x7101cba240, 0x7101cbc9e8}), f"fn_7100096604: {_TWO_SYMBOLS}"),
    0x710009cc04: (frozenset({0x7101cba388, 0x7101cbcec0}), f"fn_710009cc04: {_TWO_SYMBOLS}"),
    0x7101d46060: (frozenset({0x7101cba048, 0x7101cba050}), f"g_unk_7101d46060: {_TWO_SYMBOLS}"),
}


def slot_failures(doubled: list[tuple[object, list[int]]],
                  known: dict | None = None) -> list[tuple[object, list[int]]]:
    """slot_conflicts' targets that --strict fails on (issue #1172): every one but a target KNOWN_GOT_SLOTS records
    with exactly these cells. A new target, or a recorded one read through another cell, is a pointer variable of the
    original's GOT standing for the target, or two of our symbols where the original has one: name it so that one
    cell is read (or record it here, with why, when the original itself has the second cell)."""
    known = KNOWN_GOT_SLOTS if known is None else known
    return [(t, cells) for t, cells in doubled if t not in known or set(cells) != set(known[t][0])]


def is_vtable(name: str) -> bool:
    """Whether a demangled name is a class's virtual table (`vtable for X`): what tools/gen_vtable_addresses.py
    collects."""
    return name.startswith(vtable_addresses.PREFIX)


def collect(version: str, only=None, slots: dict | None = None, regions: dict | None = None,
            vtables: dict | None = None):
    """({(scope, symbol): references}, {symbol: demangled name}, code_of) over every object check.py built;
    code_of(address) is the masked code of the original's function at that address, or None. With
    `only(demangled name) -> bool`, the references to the names it accepts are collected instead, whether
    check.py resolves them or not (tools/gen_vtable_addresses.py derives what check.py resolves them to).
    `slots`, when given, gets every GOT cell the matching functions read, under what the cell holds
    (slot_conflicts). `regions`, when given, gets the original's asmdiff.Original.region under "of" (shared).
    `vtables`, when given, gets in the same pass what collect(only=is_vtable) returns first, the references to the
    virtual tables (main writes it for tools/gen_vtable_addresses.py: write_vtables): the matching functions whose
    relocations name a vtable are checked a second time, with those names left unresolved."""
    import asmdiff
    import check

    original = asmdiff.Original(version)
    if regions is not None:
        regions["of"] = original.region
    rows, _ = check.load_csv()
    by_name = check.csv_by_name(rows)
    loaded, symbols = [], set()
    for src in check.sources():
        obj = check.object_path(version, src)
        if obj.is_file():
            functions = asmdiff.read_object(obj)
            loaded.append((src, functions))
            symbols.update(check.object_symbols(functions))
    names: dict[str, str] = {}
    ordered = sorted(symbols)
    for i in range(0, len(ordered), 4000):
        names.update(asmdiff.demangle(ordered[i:i + 4000], strip=False))
    uses: dict[tuple[str, str], list[tuple[int, str, int]]] = defaultdict(list)

    def word_at(address: int) -> int | None:
        data = original.data_at(address, 4)
        return int.from_bytes(data, "little") if data else None

    def record(rep, res, rel: str, unresolved: set[str], into: dict) -> None:
        """Each reference of `rep` to an `unresolved` name, at the address the original encodes, into `into`."""
        for m in rep.mismatches:
            if m.symbol in unresolved and m.kind in WHOLE and m.actual is not None and m.expected is not None:
                target = m.actual - (m.expected - SENTINEL)
                if m.kind in ("call26", "jump26"):
                    target = through_thunks(target, original.sizes.get, word_at)
                into[(rel if file_local(m.symbol) else "", m.symbol)].append((target, rel, res.address))
    vtable_uses: dict[tuple[str, str], list[tuple[int, str, int]]] = defaultdict(list)
    for src, functions in loaded:
        rel = src.relative_to(ROOT).as_posix()
        diffs, _n, _f, targets = check.diff_with_targets(functions, original, by_name, names)
        unresolved: set[str] = set()
        left: set[str] = set()   # the vtables, unresolved for `vtables` (as with only=is_vtable)

        def resolve(symbol: str, targets=targets, unresolved=unresolved) -> int:
            if only is not None:
                if only(names.get(symbol, symbol)):
                    unresolved.add(symbol)
                    return SENTINEL
                return targets(symbol) or 0
            address = targets(symbol)
            if address is None:
                unresolved.add(symbol)
                return SENTINEL
            return address

        def resolve_vtables(symbol: str, targets=targets, left=left) -> int:
            if is_vtable(names.get(symbol, symbol)):
                left.add(symbol)
                return SENTINEL
            return targets(symbol) or 0

        for res in diffs:
            if not res.bytes_match:
                continue
            rep = asmdiff.check_relocs(res, original, resolve)
            if slots is not None:
                for cell, target in rep.got_slots:
                    slots.setdefault(target, set()).add(cell)
            record(rep, res, rel, unresolved, uses)
            # (check_relocs resolves the symbols of the function's own relocations only)
            if vtables is not None and any(is_vtable(names.get(r.symbol, r.symbol)) for r in res.relocs.values()):
                record(asmdiff.check_relocs(res, original, resolve_vtables), res, rel, left, vtable_uses)
    if vtables is not None:
        vtables.update(vtable_uses)

    def code_of(address: int) -> bytes | None:
        size = original.sizes.get(address)
        return masked(original.data_at(address, size)) if size else None
    return uses, names, code_of


# What runs only after main has written the collection (write_vtables): the report, which collection_key's key leaves
# out with the rest of main (check.source_key; tools/tests/test_vtable_addresses.py holds this list to that), and what
# makes, keeps or moves the collection, which nothing left out may reach. (changed_since runs before the collection,
# so that a wrong --base stops before it: it and the modules it calls are in the key.)
REPORT = frozenset({"inconsistent", "sources_of", "failing_and_reported", "shared", "touched", "slot_conflicts",
                    "slot_failures"})
SPLIT = ("main", "write_vtables")
WRITERS = frozenset({"collect", "collection_key", "vtables_path", "write_vtables"})
# The statements of modules this key holds that use what check.DYNAMIC lists, reviewed and pinned (check.py's
# REVIEWED_DYNAMIC, whose form this follows): changed_since reaches equiv_audit (git_ok), which imports equiv_test.
# installed_packages reads the installed distributions' names and versions; ghidra_version loads tools/ghidra/common.py
# by its path and calls its find_ghidra; bounded stops the thread a cross-check runs in (ctypes.pythonapi's
# PyThreadState_SetAsyncExc) and collects the garbage it leaves. None reaches this file's code or check.py's.
REVIEWED = {"equiv_audit.py": {"installed_packages": "0e765f68bb44e942", "ghidra_version": "8c5b445e26341d17"},
            "equiv_test.py": {"bounded": "34404dc59880b45f"}}


def own_key():
    """(the key of this file's code but the report, check.source_key, as check.py's key: every statement but the bodies
    of REPORT and main's after write_vtables, as this process imported it, the cut failing closed as check.code_plan
    does; the tools/ modules it holds whole, check.py aside; why it holds more than REPORT and SPLIT ask; the names that
    code, theirs included, takes from check.py; what it leaves out, for dread/loaded_code.guard)."""
    import check
    here, checker = Path(__file__).resolve(), Path(check.__file__).resolve()
    k = check.source_key(loaded_code.text(here), here, here.parent, (), REPORT, SPLIT, [checker], WRITERS,
                         {**check.REVIEWED_DYNAMIC, **REVIEWED})
    return k.sha, k.files, k.problems, k.away[checker], k.left


def collection_key(version: str, left: dict | None = None) -> str:
    """What a collection over check.py's objects depends on: each source with its object's bytes, what every object's
    diff reads whole (check.diff_inputs: the original, the declarations, the tables, the code), every name of
    data/functions/, the code of check.py this file runs (check.key_for the names it takes from check.py: every line of
    check.py but the verdicts and the report, which it never calls), and the code of this file but its report, with
    every tools/ module that code calls (own_key; review of #1278: a key of the functions collect calls had left out
    statements that bind no name), all of it as this process imported it. tools/gen_vtable_addresses.py takes the
    vtable references name_check collected (write_vtables) only when it computes the same key. `left`, when given, gets
    what the key leaves out of this file and of check.py, which main watches while it collects (loaded_code.guard)."""
    import hashlib
    import json
    import check

    rows, _ = check.load_csv()
    objects = []
    for src in check.sources():
        obj = check.object_path(version, src)
        objects.append([src.relative_to(ROOT).as_posix(), check.digest(obj) if obj.is_file() else None])
    sha, files, _problems, taken, mine = own_key()
    tools = Path(__file__).resolve().parent
    parts = [objects, check.diff_inputs(version, rows, False), check.names_digest(rows), check.key_for(taken, left),
             sha, sorted([p.relative_to(tools).as_posix(), loaded_code.digest(p)] for p in files)]
    if left is not None:
        for p in files:   # (what check.py's key leaves out of a module this file's key holds whole is in the key)
            left.pop(p, None)
        left.update(mine)
    return hashlib.sha256(json.dumps(parts).encode()).hexdigest()


def vtables_path(version: str) -> Path:
    """Where main leaves its collection of the vtable references for tools/gen_vtable_addresses.py: check.py's cache
    folder, beside the objects it was collected from."""
    import check
    return check.cache_dir(version) / "name_check_vtables.json"


def write_vtables(version: str, key: str, refs: dict) -> None:
    import check
    check.write_json(vtables_path(version), {"key": key, "refs": refs})


def read_vtables(version: str) -> dict[str, list[tuple[int, str, int]]] | None:
    """The vtable references name_check last collected ({class: [(address, source, function)]}), when they were
    collected from the objects and inputs there are now (collection_key); else None."""
    import json
    try:
        saved = json.loads(vtables_path(version).read_text(encoding="utf-8"))
    except (OSError, ValueError):
        return None
    if not isinstance(saved, dict) or saved.get("key") != collection_key(version) or \
            not isinstance(saved.get("refs"), dict):
        return None
    return {cls: [tuple(r) for r in rs] for cls, rs in saved["refs"].items()}


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--version", required=True)
    ap.add_argument("--strict", action="store_true", help="exit 1 when a name points to more than one address, or a "
                    "target is read through more than one GOT cell and KNOWN_GOT_SLOTS does not record those cells")
    ap.add_argument("--base", metavar="REF", help="also list each shared static that a source changed since the merge "
                    "base of REF and HEAD references (reported only)")
    args = ap.parse_args()
    changed: set[str] = set()
    if args.base:
        try:
            changed = changed_since(args.base)
        except RuntimeError as e:
            print(f"FAIL name_check: --base {args.base}: {e}")
            return 2
    slots: dict = {}
    regions: dict = {}
    vtables: dict = {}
    left: dict = {}
    key = collection_key(args.version, left)
    # Until the collection is written, a start of code its key leaves out (the report below, check.py's verdicts) stops
    # the run (loaded_code.LeftOutRan), whatever reached it.
    with loaded_code.guard(left):
        uses, names, code_of = collect(args.version, slots=slots, regions=regions, vtables=vtables)
        try:
            loaded_code.verify()   # (a module a function imported since, with other bytes than the key read)
            same = collection_key(args.version) == key
        except loaded_code.Changed:
            same = False
        if same:   # (nothing changed while it read: else gen_vtable_addresses collects)
            write_vtables(args.version, key, vtable_addresses.refs_from(vtables, names))
    doubled = slot_conflicts(slots)
    slot_fails = slot_failures(doubled)
    print(f"name_check: {sum(len(c) for c in slots.values())} GOT cells read by matching functions for "
          f"{len(slots)} targets; {len(doubled)} targets read through more than one cell, "
          f"{len(slot_fails)} of them not recorded in KNOWN_GOT_SLOTS")
    for target, cells in doubled:
        shown = f"0x{target:x}" if isinstance(target, int) else target
        tag = "GOT-SLOTS  " if (target, cells) in slot_fails else "GOT-SLOTS-KNOWN  "
        print(f"{tag}{shown}  " + "  ".join(f"0x{c:x}" for c in cells)
              + ("" if (target, cells) in slot_fails else f"  {KNOWN_GOT_SLOTS[target][1]}"))
    everything = inconsistent(uses, code_of)
    copies = len(inconsistent(uses)) - len(everything)
    # A static of an inline function defined in several files with different statics: reported, not yet failed
    # (added 2026-12-01 with one known case; --strict fails on it once that case is resolved and this split goes).
    # A static whose references all lie in one source (a function's own static, or a file-local one) at two
    # addresses fails like any other name: the source merged two of the original's objects into one (review of
    # 2026-12-08, R2-15; check.py fails the function's own case too).
    found, inline = failing_and_reported(everything, uses)
    print(f"name_check: {sum(len(v) for v in uses.values())} references under {len(uses)} names that check.py cannot "
          f"resolve; {len(found)} names point to more than one address ({sum(len(s) for _n, _a, s in found)} "
          f"references off the usual one); {copies} more point to several copies of the same code; "
          f"{len(inline)} statics of inline functions differ between files (reported only)")
    for symbol, usual, stray in found + inline:
        tag = "INLINE-STATIC  " if (symbol, usual, stray) in inline else ""
        print(f"{tag}{names.get(symbol, symbol)}\n    usually 0x{usual:x}")
        for address, src, function in stray:
            print(f"    0x{address:x} in fn_{function:x}  {src}")
    if inline:
        print("an inline function's static is one object in the program: two files whose statics differ define two "
              "functions of the original under one name (give each its own name, or make it `static`)")
    # The other way (issue #1173): one object of the original's writable data, two statics or guards of ours;
    # counted, never failed (see the docstring).
    doubled_statics = shared(uses, regions.get("of"))
    near = touched(doubled_statics, changed)
    print(f"name_check: {len(doubled_statics)} addresses of writable data that more than one static or guard points "
          "to (reported only: the port's link, on hold)"
          + (f"; {len(near)} of them referenced from a source changed since {args.base} (SHARED-STATIC below)"
             if args.base else "; `--base <ref>` lists the ones a change since <ref> touches"))
    for address, symbols in near:
        print(f"SHARED-STATIC  0x{address:x}  {len(symbols)} statics or guards (reported only)")
        for symbol, refs in symbols:
            print(f"    {names.get(symbol, symbol)}: " + ", ".join(f"fn_{f:x} {src}" for _t, src, f in refs))
    if near:
        print("one object of the original is two statics of ours: name it once (one function's static, or one shared "
              "helper whose static it is)")
    if slot_fails:
        print("a target read through a GOT cell KNOWN_GOT_SLOTS does not record (GOT-SLOTS) is two of our names for "
              "one object, or a cell that is not the target's slot: read it through the cell the original's function "
              "reads, or record it in KNOWN_GOT_SLOTS with why when the original itself has the second cell")
    if (found or slot_fails) and args.strict:
        print("FAIL name_check: give each of these one meaning: correct the reference, or rename what is another thing")
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
