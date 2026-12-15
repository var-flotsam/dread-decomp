#!/usr/bin/env python3
"""Check the function list (data/functions/main_XX.csv), the denominator of every progress figure.

Every percentage divides by the rows that are not L (library) and by their sizes. tools/check.py --update writes
only statuses, and tools/lost_matches.py only keeps an O row O, so without this a row's address or size, a
deleted or added row, or a U turned L would move every figure and pass every check (review of 2026-12-01, V5).
Names, subsystems and the O/m/M/W/U statuses are other checks' business (rename.py, check.py, lost_matches.py).

The table itself (every mode; no game data):
  - each row sits in the file of its MiB (main_XX.csv, XX = (address - base) >> 20), with the six columns;
  - addresses rise through the files, no two rows overlap, every size is positive;
  - a row is L exactly when tools/dread/library.py says its subsystem and name source are library code, the rule
    tools/gen_functions_csv.py writes it by.

--base REF (hosted, on every pull request; no game data): compared with the merge base of REF and the head (not
REF's tip, which may hold rows the change never saw), the set of (address, size) is the same and no row moved into
or out of L. Such a change is legal only
  - together with a change to a file the generator reads (GENERATOR_INPUTS: the generator, the tools/ modules it
    loads and the data files those name, data/names.csv excepted), for a pull request from this repository: the
    self-hosted check's nightly run regenerates the list and fails a row the generator does not write (--derived;
    on pull requests until 2026-12-15, friction audit A39), so a wrong row is caught within a day. The waiver needs
    --regenerated, which the policy job passes for such a pull request alone; a fork's fails here, and the
    maintainer runs `--version VER --derived` locally (review of 2026-12-08, R2-5). data/names.csv is no waiver
    (friction audit B46): a name decides no address or size, and its inferred names cannot move a row into or out
    of L, so a names-only change that does fails here. GENERATOR_INPUTS is a list of exact paths:
    tools/tests/test_decomp_paths.py derives the generator's load-time import closure and the data files it names,
    and fails when this list differs from that, data/names.csv apart; or
  - with a row of data/function_list_changes.csv (address,change,reason) that the same change adds, one per
    address, so it shows in the diff for review (a re-export of Ghidra's analysis, which no tracked file records:
    the recon and Ghidra export scripts write untracked files under build/, so a change to one waives nothing).
Every status must be one of the six letters (STATUSES), exactly.
In 654 commits that changed data/functions/ before this check (2026-10-15 to 2026-12-02), no address or size
changed after the list was first written and no row came or went; every move into or out of L came with a change
to tools/gen_functions_csv.py or data/library_symbols.csv.

--version VER (self-hosted; needs orig/VER/, build/recon/VER/ and build/ghidra_export/VER/; seconds):
  - the (address, size) set is the one the generator derives (gen_functions_csv.extents: .eh_frame, then Ghidra);
  - every row lies inside the module's text, except Ghidra's placeholders for imports (subsystem "import"), which
    lie past the module's end; the rows the generator classes as PLT stubs or padding are exactly the rows of
    subsystem "linker" (gen_functions_csv.non_code);
  - the bytes no row covers, between rows and at both ends of the text, are padding (PADDING_WORDS), apart from
    the module header before the first function (the MOD0 offset and the MOD0 block) and the PLT's header (PLT0,
    `stp x16, x30, [sp, #-16]!` and a stub) before the first PLT stub.
--derived (with --version; about two minutes): also runs tools/gen_functions_csv.py --out build/fnlist/VER and
compares: a row present on one side only, a different size or a different L flag fails; differences in names,
name sources or subsystems are counted on one line and do not fail.

Usage: python tools/fnlist_check.py --base origin/main               # working tree vs the merge base
       python tools/fnlist_check.py --base origin/main --regenerated # the policy job, for this repository's PRs
       python tools/fnlist_check.py --base REF --head REF            # two commits
       python tools/fnlist_check.py --version 2.1.0 [--derived]      # against the dump (CI, self-hosted check job)
"""

from __future__ import annotations

import argparse
import csv
import io
import re
import subprocess
import sys
import time
from pathlib import Path
from typing import Callable

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))

from dread import functions  # noqa: E402
from dread.library import PADDING_WORDS, is_library, is_plt_stub  # noqa: E402

BASE = 0x7100000000
ALLOWANCES = "data/function_list_changes.csv"
# Tracked files that change what tools/gen_functions_csv.py writes: the generator, the tools/ modules it loads (its
# load-time import closure) and the data files those name, data/functions/ itself excepted. A pull request that
# changes one of them may change the address, size and L columns (--regenerated; the nightly run regenerates the list).
# data/names.csv is left out on purpose (friction audit B46): it changes names only. Exact paths:
# tools/tests/test_decomp_paths.py derives the set and fails when this one differs, data/names.csv apart.
GENERATOR_INPUTS = (
    "data/library_symbols.csv", "data/tu_map.csv",
    "tools/dread/__init__.py", "tools/dread/library.py", "tools/dread/names.py", "tools/dread/paths.py",
    "tools/gen_functions_csv.py", "tools/hostenv.py", "tools/nso.py", "tools/nso2elf.py",
    "tools/recon/image.py", "tools/recon/reflection.py")
STATUSES = ("O", "m", "M", "W", "U", "L")   # tools/check.py writes O m M W and U, gen_functions_csv.py U and L
PLT0_FIRST = 0xA9BF7BF0  # stp x16, x30, [sp, #-16]!
MOD0_WORDS = 7           # the MOD0 block: magic and six offsets

Rows = dict[int, dict]


# ---- reading ---------------------------------------------------------------------------------------------------

def _git(*args: str) -> str:
    return subprocess.run(["git", *args], cwd=ROOT, capture_output=True, check=True, encoding="utf-8").stdout


# A control character in a file name (tools/changed_paths.py's CONTROL, which tools/policy_check.py refuses too;
# repeated here so the check loads no more modules than it needs).
CONTROL = re.compile("[\x00-\x1f\x7f-\x9f\u200e\u200f\u202a-\u202e\u2066-\u2069]")


def _paths(*args: str) -> list[str]:
    """The NUL-separated paths a git command prints with -z (passed in `args`), never in git's quoted form (a
    non-ASCII name in quotes and octal escapes, which `.split()` also cut at a space); SystemExit when one has a
    control character, which no project file needs."""
    out = subprocess.run(["git", "-c", "core.quotePath=false", *args], cwd=ROOT, capture_output=True,
                         check=True).stdout.decode("utf-8", "surrogateescape")
    paths = [p for p in out.split("\0") if p]
    bad = [p for p in paths if CONTROL.search(p)]
    if bad:
        raise SystemExit("fnlist_check: control character (a newline, say) in the file name: "
                         + ", ".join(repr(p) for p in bad[:10]) + " (no project file needs one; rename it)")
    return paths


def files_at(ref: str | None) -> dict[str, list[dict]]:
    """File name -> rows of data/functions/ at `ref`, or in the working tree when None, in file order."""
    if ref is None:
        return functions.by_file()
    out = {}
    for path in sorted(_paths("ls-tree", "-z", "--name-only", ref, "--", "data/functions/")):
        if path.endswith(".csv"):
            out[path.rsplit("/", 1)[-1]] = list(csv.DictReader(io.StringIO(_git("show", f"{ref}:{path}"))))
    return out


def by_address(files: dict[str, list[dict]]) -> Rows:
    return {int(r["address"], 16): r for frows in files.values() for r in frows}


def allowances_at(ref: str | None) -> set[int]:
    """Addresses listed in data/function_list_changes.csv at `ref` (working tree when None); empty if absent."""
    if ref is None:
        p = ROOT / ALLOWANCES
        text = p.read_text(encoding="utf-8") if p.exists() else None
    else:
        try:
            text = _git("show", f"{ref}:{ALLOWANCES}")
        except subprocess.CalledProcessError:
            text = None
    if not text:
        return set()
    return {int(r["address"], 16) for r in csv.DictReader(io.StringIO(text)) if r.get("address", "").strip()}


def merge_base(base: str, head: str | None) -> str:
    """The commit the change branched from: the merge base of `base` and `head` (HEAD when None)."""
    return _git("merge-base", base, head or "HEAD").strip()


def changed_files(base: str, head: str | None) -> list[str]:
    """Paths the change touches: `head` (the working tree when None) against `base` (a merge base: merge_base),
    unquoted (`-z`: the old text output quoted a non-ASCII name and `.split()` cut one with a space); a name with
    a control character fails."""
    return _paths("diff", "-z", "--no-renames", "--name-only", "--no-relative", "--no-ext-diff", base,
                  *([head] if head else []), "--")


def generator_inputs(paths: list[str]) -> list[str]:
    """The paths among `paths` that are GENERATOR_INPUTS, exactly."""
    return [p for p in paths if p in GENERATOR_INPUTS]


# ---- the table on its own (no game data) -----------------------------------------------------------------------

def table_problems(files: dict[str, list[dict]]) -> list[str]:
    """What is wrong with the table by itself: columns, file per MiB, order, overlap, sizes, the L rule."""
    out = []
    prev: tuple[int, int] | None = None
    for name in sorted(files):
        frows = files[name]
        if frows and list(frows[0].keys()) != functions.COLUMNS:
            out.append(f"{name}: columns {list(frows[0].keys())}, expected {functions.COLUMNS}")
            continue
        for r in frows:
            try:
                a, s = int(r["address"], 16), int(r["size"])
            except ValueError:
                out.append(f"{name}: unreadable row {r['address']},{r['size']}")
                continue
            where = f"{a:#x} ({r['name']})"
            if r["status"] not in STATUSES:
                out.append(f"{where}: status {r['status']!r}, not one of {' '.join(STATUSES)}")
            if name != f"main_{(a - BASE) >> 20:02x}.csv":
                out.append(f"{where}: in {name}, belongs in main_{(a - BASE) >> 20:02x}.csv")
            if s <= 0:
                out.append(f"{where}: size {s}")
            if prev is not None:
                if a <= prev[0]:
                    out.append(f"{where}: out of order after {prev[0]:#x}")
                elif a < prev[0] + prev[1]:
                    out.append(f"{where}: overlaps {prev[0]:#x} (size {prev[1]}, to {prev[0] + prev[1]:#x})")
            prev = (a, s)
            lib = is_library(r["subsystem"], r["name_source"])
            if lib != (r["status"] == "L"):
                out.append(f"{where}: status {r['status']}, but subsystem {r['subsystem']} with name source "
                           f"{r['name_source']} is {'library code (L)' if lib else 'not library code'}")
    return out


def counted(rows: Rows) -> tuple[int, int]:
    """(functions, bytes) the progress figures divide by: the rows that are not L."""
    game = [int(r["size"]) for r in rows.values() if r["status"] != "L"]
    return len(game), sum(game)


# ---- against the base (no game data) ---------------------------------------------------------------------------

def denominator_changes(base: Rows, head: Rows) -> list[tuple[int, str]]:
    """(address, what changed) for each row removed, added, resized, or moved into or out of L."""
    out = []
    for a in sorted(base.keys() | head.keys()):
        old, new = base.get(a), head.get(a)
        if new is None:
            out.append((a, f"removed (was {old['name']}, size {old['size']}, {old['status']})"))
        elif old is None:
            out.append((a, f"added ({new['name']}, size {new['size']}, {new['status']})"))
        else:
            if old["size"] != new["size"]:
                out.append((a, f"size {old['size']} -> {new['size']} ({new['name']})"))
            if (old["status"] == "L") != (new["status"] == "L"):
                out.append((a, f"status {old['status']} -> {new['status']} ({new['name']})"))
    return out


def judge(found: list[tuple[int, str]], generator: list[str], base_allowed: set[int],
          head_allowed: set[int], regenerated: bool = True) -> tuple[list, list]:
    """(allowed, refused): everything is allowed when the change touches a generator input and the self-hosted
    check regenerates the list for it (`regenerated`); otherwise a change is allowed only by a
    data/function_list_changes.csv row this change adds for its address."""
    if generator and regenerated:
        return found, []
    added = head_allowed - base_allowed
    return [f for f in found if f[0] in added], [f for f in found if f[0] not in added]


# ---- against the game files ------------------------------------------------------------------------------------

def extent_problems(rows: Rows, derived: dict[int, int]) -> list[str]:
    """Rows whose address or size is not what the generator derives (gen_functions_csv.extents)."""
    out = []
    for a in sorted(rows.keys() | derived.keys()):
        if a not in derived:
            out.append(f"{a:#x} ({rows[a]['name']}): no function at this address in .eh_frame or Ghidra's export")
        elif a not in rows:
            out.append(f"{a:#x}: a function (size {derived[a]}) with no row")
        elif int(rows[a]["size"]) != derived[a]:
            out.append(f"{a:#x} ({rows[a]['name']}): size {rows[a]['size']}, derived {derived[a]}")
    return out


def layout_problems(rows: Rows, u32: Callable[[int], int], text_end: int, module_end: int,
                    kind: Callable[[int, int], str | None]) -> list[str]:
    """Rows against the module: inside the text (imports past the module's end), the non-code rows exactly the
    "import" and "linker" subsystems (`kind` is gen_functions_csv.non_code), and only padding, the module
    header and PLT0 in the bytes no row covers. Offsets are from the image base; `u32` reads a word at one."""
    out = []
    covered: list[tuple[int, int]] = []
    for a in sorted(rows):
        r = rows[a]
        off, s = a - BASE, int(r["size"])
        where = f"{a:#x} ({r['name']})"
        sub = r["subsystem"] if r["subsystem"] in ("import", "linker") else None
        if sub != kind(a, s):
            out.append(f"{where}: subsystem {r['subsystem']}, but the bytes say {kind(a, s) or 'written code'}")
        if r["subsystem"] == "import":
            if off < module_end:
                out.append(f"{where}: an import placeholder inside the module")
        elif off < 0 or off + s > text_end:
            out.append(f"{where}: outside the text section (0x0-{text_end:#x} from the base)")
        else:
            covered.append((off, off + s))
    header_end = u32(4) + 4 * MOD0_WORDS  # the module's second word holds the MOD0 block's offset
    plt0_seen = False
    if covered and covered[0][0] < header_end:
        out.append(f"{BASE + covered[0][0]:#x}: a row inside the module header (to {BASE + header_end:#x})")
    start = header_end  # the first gap starts after the header
    for lo, hi in covered + [(text_end, text_end)]:
        o = start
        while o + 4 <= lo:
            w = u32(o)
            if w in PADDING_WORDS:
                o += 4
            elif (w == PLT0_FIRST and not plt0_seen and o + 20 <= lo
                    and is_plt_stub([u32(o + 4 * i) for i in range(1, 5)])):
                plt0_seen = True
                o += 20
            else:
                # the address only: the word itself is game code, and this line reaches the Actions log
                out.append(f"{BASE + o:#x}: a word between rows (from {BASE + start:#x} to {BASE + lo:#x}) "
                           "that is not padding")
                break
        start = max(start, hi)
    return out


def derived_problems(rows: Rows, derived: Rows) -> tuple[list[str], dict[str, int]]:
    """(problems, counts of other differing columns) between the committed rows and the regenerated ones."""
    out = []
    others = {c: 0 for c in ("name", "name_source", "subsystem")}
    for a in sorted(rows.keys() | derived.keys()):
        r, d = rows.get(a), derived.get(a)
        if d is None:
            out.append(f"{a:#x} ({r['name']}): the generator writes no row here")
        elif r is None:
            out.append(f"{a:#x} ({d['name']}): the generator writes a row (size {d['size']}) the list lacks")
        else:
            if r["size"] != d["size"]:
                out.append(f"{a:#x} ({r['name']}): size {r['size']}, the generator writes {d['size']}")
            if (r["status"] == "L") != (d["status"] == "L"):
                out.append(f"{a:#x} ({r['name']}): status {r['status']}, the generator writes {d['status']}")
            for c in others:
                others[c] += r[c] != d[c]
    return out, others


# ---- main ------------------------------------------------------------------------------------------------------

def report(title: str, problems: list[str], shown: int = 50) -> None:
    for p in problems[:shown]:
        print(f"{title}: {p}")
    if len(problems) > shown:
        print(f"{title}: ... and {len(problems) - shown} more")


def check_base(base: str, head: str | None, regenerated: bool = False) -> int:
    head_files = files_at(head)
    problems = table_problems(head_files)
    report("TABLE", problems)
    fork = merge_base(base, head)
    b, h = by_address(files_at(fork)), by_address(head_files)
    generator = generator_inputs(changed_files(fork, head))
    found = denominator_changes(b, h)
    ok, bad = judge(found, generator, allowances_at(fork), allowances_at(head), regenerated)
    why = f"the change also changes {', '.join(generator)}" if generator and regenerated \
        else f"listed in {ALLOWANCES} by this change"
    for a, what in ok:
        print(f"allowed: {a:#x} {what} ({why})")
    for a, what in bad:
        print(f"DENOMINATOR: {a:#x} {what}")
    (bn, bb), (hn, hb) = counted(b), counted(h)
    print(f"counted (not L): {bn:,} functions, {bb:,} bytes at the merge base {fork[:12]} with {base}; "
          f"{hn:,} functions, {hb:,} bytes here")
    if bad and generator and not regenerated:
        print(f"\nThe change also changes {', '.join(generator)}, but nothing regenerates the list for it here "
              "(no --regenerated: the self-hosted check runs for this repository's pull requests only), so that "
              "waives nothing. Regenerate and compare locally: python tools/fnlist_check.py --version <ver> --derived")
    elif bad:
        print(f"\n{len(bad)} change(s) to the function list's addresses, sizes or L flags with no change to its "
              f"generator. The list is generated (tools/gen_functions_csv.py); if the change is intended, make it "
              f"there, or add a row per address to {ALLOWANCES} (address,change,reason) in this change.")
    if problems:
        print(f"\n{len(problems)} problem(s) in the table itself")
    return 1 if bad or problems else 0


def check_game(version: str, derive: bool) -> int:
    t0 = time.monotonic()
    import gen_functions_csv as gen
    from image import Image

    files = functions.by_file()
    rows = by_address(files)
    problems = table_problems(files)
    report("TABLE", problems)
    derived, _ = gen.extents(ROOT / "build" / "recon" / version, ROOT / "build" / "ghidra_export" / version)
    extents = extent_problems(rows, derived)
    report("EXTENT", extents)
    img = Image(ROOT / "orig" / version / "exefs" / "main")
    if img.text[0] != 0:
        raise SystemExit(f"the text section starts at {img.text[0]:#x} from the base, not at it")
    layout = layout_problems(rows, img.u32, img.text[1], len(img.data), lambda a, s: gen.non_code(img, a, s))
    report("LAYOUT", layout)
    n, b = counted(rows)
    print(f"{len(rows):,} rows; counted (not L): {n:,} functions, {b:,} bytes; text {img.text[1]:,} bytes; "
          f"{time.monotonic() - t0:.0f} s")
    bad = problems + extents + layout
    if derive:
        t1 = time.monotonic()
        out = ROOT / "build" / "fnlist" / version
        subprocess.run([sys.executable, str(ROOT / "tools" / "gen_functions_csv.py"), "--version", version,
                        "--out", str(out)], cwd=ROOT, check=True, stdout=subprocess.DEVNULL)
        regen = {}
        for p in sorted((out / "functions").glob("main_*.csv")):
            regen.update(by_address({p.name: functions.read(p)}))
        derived_bad, others = derived_problems(rows, regen)
        report("DERIVED", derived_bad)
        print(f"regenerated {len(regen):,} rows in {time.monotonic() - t1:.0f} s; differing names, name sources, "
              f"subsystems (not failed here): {others['name']}, {others['name_source']}, {others['subsystem']}")
        bad += derived_bad
    if bad:
        print(f"\n{len(bad)} problem(s): data/functions/ is not what tools/gen_functions_csv.py derives from the "
              f"dump. Regenerate it (python tools/gen_functions_csv.py --version {version}) or fix the generator.")
        return 1
    print("data/functions/ agrees with the dump" + (" and with the generator's output" if derive else ""))
    return 0


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--base", help="compare with this branch or commit (no game data), e.g. origin/main")
    ap.add_argument("--head", help="with --base: a commit to check instead of the working tree")
    ap.add_argument("--version", help="check against the dump of this version (orig/, build/recon, build/ghidra_export)")
    ap.add_argument("--derived", action="store_true", help="with --version: also regenerate the list and compare")
    ap.add_argument("--regenerated", action="store_true",
                    help="with --base: the self-hosted check regenerates the list for this change, so a change to a "
                         "generator input may waive denominator changes (the policy job, this repository's PRs)")
    args = ap.parse_args(argv)
    for stream in (sys.stdout, sys.stderr):   # changed_paths.safe_console(), here so the check loads no more modules
        try:
            stream.reconfigure(errors="backslashreplace")   # a non-ASCII name on a cp1252 console never raises
        except (AttributeError, ValueError, OSError):
            pass
    if bool(args.base) == bool(args.version):
        ap.error("give --base or --version")
    if args.head and not args.base:
        ap.error("--head goes with --base")
    if args.derived and not args.version:
        ap.error("--derived goes with --version")
    if args.regenerated and not args.base:
        ap.error("--regenerated goes with --base")
    if args.base:
        return check_base(args.base, args.head, args.regenerated)
    sys.path.insert(0, str(ROOT / "tools" / "recon"))
    return check_game(args.version, args.derived)


if __name__ == "__main__":
    sys.exit(main())
