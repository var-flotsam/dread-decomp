#!/usr/bin/env python3
"""Compare data/reloc_ceiling.csv with the merge base: every raised or added row printed, with its reason.

Only tools/check.py reads the ceiling on unchecked relocations, and a branch could add its own row with check.py's
--raise-reloc-ceiling and pass (the second review, 2026-12-08, R2-2). A session can always edit the file, so the aim
is not prevention: every raise becomes a line someone reads, with its reason in the tree. This runs in the hosted
policy job on every pull request (no game data: it compares one CSV with another), so it runs for a pull request
that skips the self-hosted check too:

  - every row added, or raised above its count at the merge base, is printed: scope, kind, old and new count, and
    its reason;
  - such a row fails when it has no reason, when its reason names no classes or has an item that cannot be read,
    when it names a class the merge base's data/reloc_classes.csv does not approve (so a pull request cannot approve
    its own class: a change to the classes table is printed, and counts from the next pull request on), or when it
    names own-table with no `own-table compared:` evidence;
  - lowered and dropped rows pass and are counted on one line;
  - the pooled `generated` row of the older form may be replaced by per-function `generated:<addr>` rows once, when
    each kind's per-function rows sum to no more than the pooled row (one line); a per-function row that rises
    after that fails like any other, and a pooled row where the merge base has none fails.

This sees text only: whether a reason's classes are the function's references is what the self-hosted check.py
verifies (its CEILING-REASON lines), and a fork's pull request skips that job, so there this is all that runs.

Usage: python tools/ceiling_check.py --base origin/main      # the working tree against the merge base
       python tools/ceiling_check.py --base REF --head REF   # two commits
"""

from __future__ import annotations

import argparse
import subprocess
import sys
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))

from dread import reloc_ceiling as rc  # noqa: E402

CEILING = "data/reloc_ceiling.csv"
CLASSES = "data/reloc_classes.csv"


def _git(*args: str) -> subprocess.CompletedProcess:
    return subprocess.run(["git", *args], cwd=ROOT, capture_output=True, text=True, encoding="utf-8")


def text_at(ref: str | None, path: str) -> str | None:
    """A file's text at `ref` (the working tree when None); None when it does not exist there."""
    if ref is None:
        p = ROOT / path
        return p.read_text(encoding="utf-8") if p.exists() else None
    r = _git("show", f"{ref}:{path}")
    return r.stdout if r.returncode == 0 else None


def compare(base: dict, head: dict, classes: dict[str, dict]) -> tuple[list[str], list[str], int]:
    """(printed lines, failures, rows lowered or dropped) for the ceiling at the merge base (`base`) and here
    (`head`), both reloc_ceiling.parse_rows's form, with the base's classes table."""
    lines, failures = [], []
    base_pool = {k: n for (s, k), (n, _r) in base.items() if s == rc.GENERATED}
    head_pool = {k for (s, k) in head if s == rc.GENERATED}
    split = bool(base_pool) and not head_pool and any(rc.is_generated(s) and s != rc.GENERATED for s, _k in head)
    if split:
        totals = Counter()
        for (s, k), (n, _r) in head.items():
            if rc.is_generated(s):
                totals[k] += n
        over = {k: (n, base_pool.get(k, 0)) for k, n in totals.items() if n > base_pool.get(k, 0)}
        rows = sum(1 for s, _k in head if rc.is_generated(s))
        lines.append(f"split: the pooled generated row becomes {rows} per-function rows "
                     f"({', '.join(f'{k} {totals[k]} of {base_pool.get(k, 0)}' for k in sorted(totals))})")
        for k, (n, c) in sorted(over.items()):
            failures.append(f"split {k}: the per-function rows sum to {n}, above the pooled row's {c}")
    lowered = 0
    for key in sorted(head, key=rc._order):
        n, reason = head[key]
        scope, kind = key
        if split and rc.is_generated(scope):
            continue
        old = base.get(key, (0, ""))[0]
        if n <= old:
            lowered += n < old
            continue
        what = f"{scope} {kind} {old} -> {n}: {reason or '(no reason)'}"
        lines.append(f"raised: {what}")
        if scope == rc.GENERATED and not any(s == rc.GENERATED for s, _k in base):
            failures.append(f"{scope} {kind}: a pooled generated row, which the merge base does not have (generated "
                            "functions have a row each: generated:<addr>)")
            continue
        named, unread = rc.parse_reason(reason)
        if not reason:
            failures.append(f"{scope} {kind}: raised with no reason (check.py --raise-reloc-ceiling writes one)")
        elif named is None or not named:
            failures.append(f"{scope} {kind}: the reason names no classes (`classes: <class> <n>, ...;`)")
        else:
            failures.extend(f"{scope} {kind}: {u}" for u in unread)
            bad = [c for c in sorted(named) if not classes.get(c, {}).get("approved")]
            if bad:
                failures.append(f"{scope} {kind}: class {', '.join(bad)} is not approved in the merge base's {CLASSES}")
            for c in sorted(named):
                if c in rc.COMPARED and f"{rc.COMPARED[c]}:" not in reason:
                    failures.append(f"{scope} {kind}: class {c} with no `{rc.COMPARED[c]}: <evidence>` part")
    lowered += sum(1 for key in base if key not in head and not (split and key[0] == rc.GENERATED))
    return lines, failures, lowered


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--base", required=True, help="the branch the change goes into, e.g. origin/main")
    ap.add_argument("--head", help="a commit to check instead of the working tree")
    args = ap.parse_args(argv)
    mb = _git("merge-base", args.base, args.head or "HEAD")
    if mb.returncode != 0:
        raise SystemExit(f"no merge base of {args.base} and {args.head or 'HEAD'}")
    fork = mb.stdout.strip()
    base = rc.parse_rows(text_at(fork, CEILING) or "scope,kind,count\n")
    head = rc.parse_rows(text_at(args.head, CEILING) or "scope,kind,count\n")
    base_classes, head_classes = text_at(fork, CLASSES), text_at(args.head, CLASSES)
    classes = rc.parse_classes(base_classes) if base_classes else {}
    if head_classes != base_classes:
        print(f"note: this change changes {CLASSES}; raises here are judged by the merge base's table ("
              + (f"{len(classes)} classes" if base_classes else "it has none, so no class is approved") + "); here: "
              + ", ".join(f"{c} {'approved' if v['approved'] else 'not approved'}"
                          for c, v in sorted(rc.parse_classes(head_classes or "class,approved,decided,what\n").items())))
    lines, failures, lowered = compare(base, head, classes)
    for ln in lines:
        print(ln)
    print(f"{CEILING}: {sum(1 for ln in lines if ln.startswith('raised:'))} rows added or raised, {lowered} lowered or "
          f"dropped, against the merge base {fork[:12]}")
    for f in failures:
        print(f"CEILING  {f}")
    if failures:
        print(f"{len(failures)} problem(s): a raise needs `check.py --update --raise-reloc-ceiling <addr> --reloc-class "
              f"<class> --raise-why <text>` (and --own-table-compared <evidence> for own-table) by the coordinator, for "
              f"classes {CLASSES} approves (docs/reference.md, \"Decisions made\", relocation ceilings)")
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
