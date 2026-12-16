"""Virtual table addresses derived by agreement, data/vtable_addresses.csv (tools/gen_vtable_addresses.py writes it).

The game is built without RTTI for most classes, so a reference to `vtable for X` (a constructor storing the table,
a destructor restoring it, a type check) names no address check.py can resolve, and its target went unchecked
(18,549 references on 2026-12-01). Here an address is recorded for X only when the original agrees with itself:

  - every reference to X's vtable in the tree's matching functions addresses the same place in the original (the
    target the original's own instructions encode at that reference), from at least MIN_FILES source files;
  - no other class's references address that place;
  - the place looks like a virtual table: a zero offset-to-top word, a type-info word (zero without RTTI, else a
    pointer), then at least one slot holding a function of main (or an import such as __cxa_pure_virtual); and
    where data/class_methods.csv knows X's table (a `vtable` row) or a virtual function of X in a slot (a
    `virtual <slot>` row whose method data/functions names X::<method>), those agree.

Agreement shows that the tree uses one name for one table, and that no two names share it; it cannot show that the
name is the class's real one when every reference to it is wrong in the same way (one generator naming one class
throughout), which the shape and slot checks narrow but do not exclude. A class that fails any test stays
unresolved and is listed by the tool with the reason; the tool never picks a majority.

Columns: class (as `vtable for <class>` demangles), address (the table's symbol, two words before its first slot),
functions, files, references (how many agree), slots (consecutive function slots found), checked (what the table
was checked against). Metadata only: addresses and counts. Standard library only.
"""

from __future__ import annotations

import csv
import re
from collections import Counter, defaultdict
from pathlib import Path

from dread.paths import DATA

PATH = DATA / "vtable_addresses.csv"
COLUMNS = ("class", "address", "functions", "files", "references", "slots", "checked")
PREFIX = "vtable for "
MIN_FILES = 3  # distinct source files whose references must agree

_cache: dict[str, int] | None = None


def read(path: Path | None = None) -> dict[str, int]:
    """class -> address; empty when the file does not exist."""
    path = path or PATH
    if not path.exists():
        return {}
    with path.open(encoding="utf-8", newline="") as f:
        return {r["class"]: int(r["address"], 16) for r in csv.DictReader(f)}


def address(name: str) -> int | None:
    """The address of `vtable for <class>` (a demangled name) when the file records the class, else None."""
    global _cache
    if not name.startswith(PREFIX):
        return None
    if _cache is None:
        _cache = read()
    return _cache.get(name[len(PREFIX):])


def digest() -> str:
    """sha256 of what address() reads, as loaded (each class with its address), not of the file: tools/check.py's diff
    key (diff_inputs), which a count that moves alone leaves as it was."""
    import hashlib
    import json
    address(PREFIX)
    return hashlib.sha256(json.dumps(sorted(_cache.items())).encode()).hexdigest()


def write(rows: list[dict], path: Path | None = None) -> None:
    (path or PATH).write_text(text(rows), encoding="utf-8", newline="\n")


# The columns check.py's resolution rests on, and the derivation's verdict on the table. A regeneration that differs
# in one of them makes the committed file stale (tools/gen_vtable_addresses.py --check, the gate); one that differs in
# the counts alone (functions, files, references) is listed and passes (friction audit A40: check.py reads class and
# address only, and a class whose references stop agreeing, or come from too few files, is not derived at all, which
# fails as REMOVED). A hand edit of a count is caught by the form (form_problems: the counts must fit together, a
# table at least MIN_FILES files agreed on).
KEY = ("class", "address", "slots", "checked")
CHECKED = ("shape", "class_methods vtable")   # with `slot <n>`, the parts of `checked` table_test writes
HEX = re.compile(r"0x71[0-9a-f]{8}")


def text(rows: list[dict]) -> str:
    """The file write() makes of `rows`."""
    import io
    out = io.StringIO()
    w = csv.DictWriter(out, fieldnames=COLUMNS, lineterminator="\n")
    w.writeheader()
    w.writerows(sorted(({c: str(r[c]) for c in COLUMNS} for r in rows), key=lambda r: r["class"]))
    return out.getvalue()


def form_problems(content: str, min_files: int = MIN_FILES) -> list[str]:
    """What is wrong with the file's text on its own (part of --check's verdict, check_problems): its shape only,
    since a changed address in the right form is caught by the derivation. The columns, one row per class and per
    address, each field in the form derive() writes, a table at least
    min_files source files agreed on, and the text exactly what write() makes of its rows (sorted by class,
    nothing hand-formatted)."""
    lines = content.splitlines()
    if not lines or lines[0] != ",".join(COLUMNS):
        return [f"the header is not {','.join(COLUMNS)}"]
    rows = list(csv.DictReader(content.splitlines()))
    out: list[str] = []
    seen: dict[str, Counter] = {"class": Counter(), "address": Counter()}
    for n, r in enumerate(rows, start=2):
        if None in r or any(r.get(c) is None for c in COLUMNS):
            out.append(f"line {n}: {len(COLUMNS)} columns expected")
            continue
        where = f"line {n} ({r['class']})"
        seen["class"][r["class"]] += 1
        seen["address"][r["address"]] += 1
        if not r["class"].strip() or r["class"] != r["class"].strip():
            out.append(f"{where}: no class, or spaces around it")
        if not HEX.fullmatch(r["address"]):
            out.append(f"{where}: address {r['address']!r} is not 0x71 and eight lower-case hex digits")
        counts = {c: r[c] for c in ("functions", "files", "references", "slots")}
        if not all(v.isdigit() and v == str(int(v)) for v in counts.values()):
            out.append(f"{where}: functions, files, references and slots must be whole numbers")
        else:
            f, files, refs, slots = (int(counts[c]) for c in ("functions", "files", "references", "slots"))
            if files < min_files:
                out.append(f"{where}: {files} files; a table is recorded only when {min_files} agree")
            if not (1 <= f <= refs and files <= refs):
                out.append(f"{where}: the counts do not fit together (functions {f}, files {files}, references {refs})")
            if slots < 1:
                out.append(f"{where}: no slot")
        parts = r["checked"].split("+")
        if parts[:1] != ["shape"] or any(not (p in CHECKED or re.fullmatch(r"slot \d+", p)) for p in parts):
            out.append(f"{where}: checked {r['checked']!r} is not what table_test writes")
    for col, count in seen.items():
        out += [f"{col} {v} is listed {k} times" for v, k in sorted(count.items()) if k > 1]
    if not out and text(rows) != content:
        out.append("the file is not what tools/gen_vtable_addresses.py writes (sorted by class, one form per field): "
                   "regenerate it, never edit it by hand")
    return out


def stale(committed: list[dict], derived: list[dict]) -> tuple[list[str], list[str]]:
    """(differences that make the committed file stale, differences in the counts alone) between the file's rows and
    the rows derive() gives today, each as a line naming the class. The first fail --check; the second only say
    that the class's table and address agree and its counts moved (an ordinary matching change), and pass."""
    have = {r["class"]: {c: str(r[c]) for c in COLUMNS} for r in committed}
    now = {r["class"]: {c: str(r[c]) for c in COLUMNS} for r in derived}
    fail, drift = [], []
    for cls in sorted(have.keys() | now.keys()):
        a, b = have.get(cls), now.get(cls)
        if a is None:
            fail.append(f"ADDED    {cls} at {b['address']} (derived now, not in the file)")
        elif b is None:
            fail.append(f"REMOVED  {cls} at {a['address']} (in the file, not derived now: run the tool without "
                        "--check to see why)")
        elif any(a[c] != b[c] for c in KEY):
            fail.append(f"CHANGED  {cls}: " + ", ".join(f"{c} {a[c]} -> {b[c]}" for c in KEY if a[c] != b[c]))
        elif a != b:
            drift.append(f"counts   {cls}: " + ", ".join(f"{c} {a[c]} -> {b[c]}" for c in COLUMNS if a[c] != b[c]))
    return fail, drift


def refs_from(uses: dict, names: dict[str, str]) -> dict[str, list[tuple[int, str, int]]]:
    """{class: [(address the original encodes, source file, function address)]} from tools/name_check.py's collection
    of the references to `vtable for <class>` ({(scope, symbol): references}, {symbol: demangled name})."""
    refs: dict[str, list[tuple[int, str, int]]] = defaultdict(list)
    for (_scope, symbol), rs in uses.items():
        refs[names.get(symbol, symbol)[len(PREFIX):]].extend(tuple(r) for r in rs)
    return dict(refs)


def check_problems(content: str, derived: list[dict], shown: str = "data/vtable_addresses.csv") \
        -> tuple[list[str], list[str]]:
    """--check's verdict, (failures, notes): a class added, removed or changed in a KEY column against the rows
    derived now (stale()'s first list) and what is wrong with the committed file's form (form_problems), which fail;
    the counts that moved alone (stale()'s second list), which pass. Both empty when the file is up to date."""
    committed = list(csv.DictReader(content.splitlines())) if content else []
    fail, drift = stale(committed, derived)
    form = [f"FORM     {shown}: {p}" for p in form_problems(content)] if content else []
    return fail + form, drift


def derive(refs: dict[str, list[tuple[int, str, int]]], table, min_files: int = MIN_FILES):
    """(rows, rejected) from {class: [(address the original encodes, source file, function address)]}.

    table(class, address) -> (slots, checked, problem): the table test; problem is None when it passes.
    rejected: [(class, reason, detail)] for every class that is not recorded, the reason one of `disagree`
    (detail: {address: [(file, function)]}), `shared` (detail: the other classes), `few` (detail: the files),
    `table` (detail: the problem)."""
    rows, rejected = [], []
    owners: dict[int, set[str]] = defaultdict(set)
    for cls, rs in refs.items():
        for a, _src, _fn in rs:
            owners[a].add(cls)
    for cls, rs in sorted(refs.items()):
        at = Counter(a for a, _s, _f in rs)
        if len(at) > 1:
            where = defaultdict(list)
            for a, src, fn in rs:
                where[a].append((src, fn))
            rejected.append((cls, "disagree", dict(where)))
            continue
        (a,) = at
        others = owners[a] - {cls}
        if others:
            rejected.append((cls, "shared", sorted(others)))
            continue
        files = {s for _a, s, _f in rs}
        if len(files) < min_files:
            rejected.append((cls, "few", sorted(files)))
            continue
        slots, checked, problem = table(cls, a)
        if problem:
            rejected.append((cls, "table", problem))
            continue
        rows.append({"class": cls, "address": f"{a:#x}", "functions": len({f for _a, _s, f in rs}),
                     "files": len(files), "references": len(rs), "slots": slots, "checked": checked})
    return rows, rejected


def table_test(original, sizes: dict[int, int], known: dict[str, int], slot_fns: dict[str, dict[int, int]]):
    """The `table` argument of derive for the original module: original.data_at/got_slot read the image and its
    relocations; sizes is its function starts; known[class] a table address data/class_methods.csv records;
    slot_fns[class][slot] a function data/class_methods.csv puts in that slot."""
    def test(cls: str, a: int):
        def word(addr):
            data = original.data_at(addr, 8)
            return None if data is None else int.from_bytes(data, "little")
        if cls in known and known[cls] != a:
            return 0, "", f"data/class_methods.csv records {known[cls]:#x}"
        if word(a) != 0 or original.got_slot(a) != (None, None):
            return 0, "", "the offset-to-top word is not zero"
        rtti = original.got_slot(a + 8) != (None, None)
        if not rtti and word(a + 8) != 0:
            return 0, "", "the type-info word is neither zero nor a pointer"
        entries = []
        while True:
            target, name = original.got_slot(a + 16 + 8 * len(entries))
            if not ((target is not None and target in sizes) or (target is None and name)):
                break
            entries.append(target)
        if not entries:
            return 0, "", "no function slot after the two header words"
        checked = ["shape"]
        if cls in known:
            checked.append("class_methods vtable")
        for slot, fn in sorted(slot_fns.get(cls, {}).items()):
            if slot >= len(entries) or entries[slot] != fn:
                return len(entries), "", f"slot {slot} is not {fn:#x} (data/class_methods.csv)"
            checked.append(f"slot {slot}")
        return len(entries), "+".join(checked), None
    return test


def class_knowledge(rows: list[dict], by_name: dict[str, list[int]]) -> tuple[dict[str, int], dict[str, dict[int, int]]]:
    """(known tables, known slot functions) from data/class_methods.csv rows: `vtable` rows' addresses, and for
    `virtual <slot>` rows the function data/functions names <class>::<method>, when that name is unique."""
    known, slots = {}, defaultdict(dict)
    for r in rows:
        if r["kind"] == "vtable" and r.get("address"):
            known[r["class"]] = int(r["address"], 16)
        m = re.fullmatch(r"virtual (\d+)", r["kind"])
        name = re.search(r"(\w+)\s*\(", r.get("declaration", ""))
        if m and name:
            hits = by_name.get(f"{r['class']}::{name.group(1)}", [])
            if len(hits) == 1:
                slots[r["class"]][int(m.group(1))] = hits[0]
    return known, dict(slots)
