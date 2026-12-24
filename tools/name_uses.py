"""List what may lean on a corrected name or note, for the second reader to check. It writes and judges nothing.

Usage: python tools/name_uses.py CLASS::MEMBER [OLD_NAME ...]    # a row of data/class_members.csv
       python tools/name_uses.py NAME [OLD_NAME ...]             # a function or global of data/names.csv or
                                                                 # data/global_names.csv, or any other identifier

Searches the tracked files a person writes (data tables, include/, src/, drafts/, not the generated ones) and prints,
each place once:
  names      lines and table rows with one of the names, or with a function's or global's address (evidence written
             before it had a name). A name with no underscore (`scrolled`), a placeholder (`field_0x2c`) or one that
             another class's name ends in too is an ordinary word, so for a member or a name in a class only lines about
             its class, or a class derived from it, are listed; the rest are counted
  type       member only: its type's row in data/class_member_types.csv (the type may repeat the claim)
  offset     member only: comments and declarations at its offset in files about those classes (a view's copy of it)
  functions  member only: comments and declarations of the functions its evidence cites, and their data/names.csv rows
A place that repeats the claim in other words, naming none of these, is not found. When a listed row's own name changes
too, run it again on that name. The first line says whether a second reader checked the name (`(checked #N)` at the end
of its evidence).
"""

from __future__ import annotations

import argparse
import csv
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
WRITTEN = ["data/*.csv", "include", "src", "drafts", ":(exclude)data/family_reads.csv",
           ":(exclude,attr:linguist-generated=true)"]
COMMON = 12   # a function named in more files is a shared helper: its mentions say nothing about the member


def rows(name: str) -> list[dict]:
    with open(ROOT / "data" / name, encoding="utf-8", newline="") as f:
        return list(csv.DictReader(f))


def grep(pattern: str, *paths: str) -> list[tuple[str, int, str]]:
    """(file, line, text) of the tracked hand-written lines that match an extended regex."""
    out = subprocess.run(["git", "grep", "-nzE", "-e", pattern, "--", *(paths or WRITTEN)], cwd=ROOT,
                         capture_output=True, encoding="utf-8", errors="replace")
    if out.returncode > 1:
        sys.exit(out.stderr)
    return [(f, int(n), t) for f, n, t in (line.split("\0", 2) for line in out.stdout.splitlines())]


def family(cls: str) -> set[str]:
    """The class and every class derived from it."""
    out, parents = {cls}, [(r["type"], r["parent"]) for r in rows("reflection_types.csv")]
    while more := {t for t, p in parents if p in out} - out:
        out |= more
    return out


def word(names, *patterns: str) -> str:
    return r"\b(" + "|".join([*map(re.escape, names), *patterns]) + r")\b"


def show(title: str, hits: list[tuple[str, int, str]], pattern: str, seen: set) -> None:
    hits = [h for h in hits if h[:2] not in seen and not seen.add(h[:2])]
    print(f"{title}: {len(hits)}")
    for f, n, text in hits:
        m = re.search(pattern, text)
        at = max(0, m.start() - 70) if m else 0
        key = ",".join(text.split(",", 4)[:4]) + " | " if at and f.endswith(".csv") else ""   # its row
        print(f"  {f}:{n}: {key}{text[at:at + 170].strip()}")


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("name")
    ap.add_argument("old", nargs="*", help="earlier spellings to search for as well")
    a = ap.parse_args()
    cls, _, member = a.name.rpartition("::")
    table = rows("class_members.csv")
    row = next((r for r in table if (r["class"], r["name"]) == (cls, member)), None)
    own = next((r for t in ("names.csv", "global_names.csv") for r in rows(t) if r["name"] == a.name), None)
    if not row and not own and any(r["class"] == cls for r in table):
        sys.exit(f"{cls} has no member {member} in data/class_members.csv: give its present name first, then the old one")
    names, seen = [member if row or own else a.name, *a.old], set()
    if row or own:
        mark = re.search(r"\(checked (#\d+)\)$", row["source"] if row else own["reason"])
        print(f"{a.name}: " + (f"checked, {mark.group(1)}" if mark else "not checked by a second reader"))
    pattern = word(names, *([f"(fn_|g_unk_|0x){own['address'][2:]}"] if own and not row else []))
    hits = grep(pattern)
    if not cls or not (row or own):
        show("names", hits, pattern, seen)
        return 0
    code = ("include", "src", "drafts", WRITTEN[-1])
    about = word(sorted({c.rpartition("::")[2] for c in family(cls)}))
    files = {f for f, _, _ in grep(about) if not f.endswith(".csv")}
    files |= {f for f in subprocess.run(["git", "ls-files", "include", "src", "drafts"], cwd=ROOT, capture_output=True,
                                        encoding="utf-8").stdout.splitlines() if re.search(about, f)}
    others = {n for c, n in [*((r["class"], r["name"]) for r in table),
                             *((c, n) for c, _, n in (r["name"].rpartition("::") for r in rows("global_names.csv")))]
              if c != cls}
    plain = {n for n in names if "_" not in n or re.match(r"(field|unk)_0x", n) or n in others}
    kept = [h for h in hits if h[0] in files or re.search(about, h[2]) or
            any(m.group(1) not in plain for m in re.finditer(pattern, h[2]))]
    show("names", kept, pattern, seen)
    if len(kept) < len(hits):
        print(f"  ({len(hits) - len(kept)} more lines use an ordinary word of these elsewhere)")
    if not row:
        return 0
    show("type", [h for h in grep(r"^\"?" + re.escape(row["type"]), "data/class_member_types.csv")
                  if next(csv.reader([h[2]]))[0] == row["type"]], re.escape(row["type"]), seen)
    offset = rf"(?<!->field_)(?<!\.field_)(?<![0-9a-f]){row['offset']}(?![0-9a-f])"
    told = re.compile(rf"^(?!.*\bpad_0x).*//.*{offset}|^\s+[\w:<>,* ]+\s\*?(?!pad_)\w*{offset}\w*(\[\w+\])?;")
    show("offset", [h for h in grep(row["offset"], *code)
                    if h[0] in files and told.search(h[2])], offset, seen)
    named = {r["address"]: r["name"].rpartition("::")[2] for r in rows("names.csv")}
    listed, common = [], []
    for at in sorted(set(re.findall(r"\b(?:fn_|0x)(71[0-9a-f]{8})\b", row["source"]))):
        listed += grep(f"^0x{at},", "data/names.csv")
        found = grep(word([f"fn_{at}", *filter(None, [named.get("0x" + at)])]), *code)
        if len({h[0] for h in found}) > COMMON:
            common.append(f"fn_{at}")
        else:
            listed += [h for h in found if not h[2][:1].isspace()]
    show("functions", listed, "", seen)
    if common:
        print(f"  (not listed, named in more than {COMMON} files: {', '.join(common)})")
    return 0


if __name__ == "__main__":
    sys.exit(main())
