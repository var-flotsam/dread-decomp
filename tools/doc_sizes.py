#!/usr/bin/env python3
"""Sizes of the documents a session reads before its first command, and the handoff's limit.

A session outside the lean kit reads `CLAUDE.md`, `docs/HANDOFF.md` and the follow-ups index
(`docs/reviews/2026-12-01/followups.md`) before it runs anything; their size is paid on every start. This
prints each one's lines, bytes and an estimate of its tokens (bytes / 4, the rule of thumb #1187 measured
with), with their total, and holds the handoff to its limit: about 100 lines, as the page itself asks
(`LIMITS`). A file that is absent is listed as absent and is not counted.

  (no option)     print the table
  --summary F     append the table to F as markdown (for $GITHUB_STEP_SUMMARY)
  --check         exit 1 when a file is over its limit (the `policy` job runs it)

Usage: python tools/doc_sizes.py
       python tools/doc_sizes.py --summary FILE
       python tools/doc_sizes.py --check
"""

from __future__ import annotations

import argparse
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent

# The documents a session reads first, in the order it reads them.
DOCS = ("CLAUDE.md", "docs/HANDOFF.md", "docs/reviews/2026-12-01/followups.md")
# Limits by path, as (lines, bytes). The handoff asks for about 100 lines; the margin lets a round's refresh
# add a line or two without failing a pull request that does not touch the page.
LIMITS: dict[str, tuple[int, int]] = {"docs/HANDOFF.md": (110, 12_000)}
BYTES_PER_TOKEN = 4


def measure(root: Path = ROOT, docs: tuple[str, ...] = DOCS) -> list[dict]:
    """One row per document: path, present, lines, bytes, tokens (estimated), limit (lines, bytes) or None,
    and over: the parts of the limit it passes ("lines", "bytes")."""
    rows = []
    for rel in docs:
        p = root / rel
        limit = LIMITS.get(rel)
        if not p.is_file():
            rows.append({"path": rel, "present": False, "lines": 0, "bytes": 0, "tokens": 0, "limit": limit,
                         "over": []})
            continue
        data = p.read_bytes()
        lines = data.count(b"\n") + (1 if data and not data.endswith(b"\n") else 0)
        over = []
        if limit and lines > limit[0]:
            over.append("lines")
        if limit and len(data) > limit[1]:
            over.append("bytes")
        rows.append({"path": rel, "present": True, "lines": lines, "bytes": len(data),
                     "tokens": round(len(data) / BYTES_PER_TOKEN), "limit": limit, "over": over})
    return rows


def limit_text(row: dict) -> str:
    if not row["limit"]:
        return "none"
    text = f"{row['limit'][0]:,} lines, {row['limit'][1]:,} bytes"
    return text + (" (over: " + " and ".join(row["over"]) + ")" if row["over"] else "")


def table(rows: list[dict]) -> list[str]:
    out = ["| Document | Lines | Bytes | Tokens (about) | Limit |", "|---|---:|---:|---:|---|"]
    for r in rows:
        if not r["present"]:
            out.append(f"| `{r['path']}` | absent | | | {limit_text(r)} |")
            continue
        out.append(f"| `{r['path']}` | {r['lines']:,} | {r['bytes']:,} | {r['tokens']:,} | {limit_text(r)} |")
    present = [r for r in rows if r["present"]]
    out.append(f"| **Read before the first command** | {sum(r['lines'] for r in present):,} | "
               f"{sum(r['bytes'] for r in present):,} | {sum(r['tokens'] for r in present):,} | |")
    return out


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--summary", type=Path, help="append the table as markdown to this file")
    ap.add_argument("--check", action="store_true", help="exit 1 when a document is over its limit")
    args = ap.parse_args(argv)
    rows = measure(ROOT)
    lines = table(rows)
    if args.summary:
        with args.summary.open("a", encoding="utf-8") as f:
            f.write("### Documents read before the first command (tools/doc_sizes.py)\n\n")
            f.write("\n".join(lines) + "\n\nTokens are estimated as bytes / 4.\n\n")
    else:
        print("\n".join(lines))
    over = [r for r in rows if r["over"]]
    for r in over:
        print(f"{r['path']}: {r['lines']:,} lines, {r['bytes']:,} bytes, over its limit of {limit_text(r)}; "
              "move detail to the journal or a follow-ups item", file=sys.stderr)
    return 1 if args.check and over else 0


if __name__ == "__main__":
    sys.exit(main())
