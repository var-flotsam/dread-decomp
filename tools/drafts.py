#!/usr/bin/env python3
"""drafts/: file a function that does not match yet, regrade what is there, move a draft into src/.

`drafts/` holds hand-written functions that neither match nor are verified equivalent (drafts/README.md); each has
a row, a file of its own under `drafts/index/` (tools/dread/drafts_index.py: one file a row, so two pull requests
that file or retire different drafts never conflict). Nothing there is built or counted. This is the way in and the
way out:

  add      file a source as the draft of one function: it is copied to drafts/<unit folder>/fn_<addr>.cpp
           (the folder its function would have under src/, tools/tu_map.py), graded, and given a row. A source
           named for its unit and the address as the lean kit's workers name one (`<Unit>_<What>_l<last six
           digits>.cpp`) keeps its name, so promote lands it under that name (CLAUDE.md, "Files by unit").
           Where a non-match of an agent run goes, and a file of src/ that has to come back (--remove).
  grade    compile the drafts again and say what separates each from the original now. A row is a record
           of the day it was graded: after a header changed, or after tools/permute.py --write, this is how
           it is brought up to date (--write).
  promote  move a draft to src/ when it has earned it (CLAUDE.md, "Purpose and completion"): every function
           its file defines matches, or differs in registers or order only and tools/equiv_test.py says `proved` (a
           `tested` verdict, the emulator test alone, is tier 3 and keeps it a draft; owner, 2026-12-01). The copy
           gets its includes rewritten for the new folder and `// NON_MATCHING(minor)` above a function
           that does not match, and is graded again where it now is. It goes to the draft's folder under
           src/ with the draft's own name; when a file of that name is there already, the draft is held.
           A declaration of a symbol that a header
           under include/ declares is replaced by that header where the file then compiles to the same code.
           Then its declarations are checked against the tree (tools/decl_check.py's file_problems): a draft
           that declares a shared symbol its own way stays a draft, with the reason in its row's note. So does a
           draft whose file defines, besides its own function, one that src/ defines already (its status in
           data/functions/ is O, m, M or W): a copy of a whole unit would define its siblings twice. Without
           --write nothing is kept. With --functional (tier 3, owner 2026-11-19) a function with any other
           difference moves too when tools/equiv_test.py --any-kind says `behaves`; it gets
           `// NON_MATCHING(functional)` and counts as functional, not done.
  absorb   retire drafts whose functions now live in another source of src/ (a function that matches only beside
           its unit's other functions, in their file): checks that the target defines each draft's function,
           by its placeholder `fn_<addr>` or its name in data/functions/, then deletes the draft and its row.
           Text only: it neither compiles nor grades (no dump needed); the byte check is tools/check.py's and
           CI's. Without --write it only says what it would do.
  build-check
           compile every draft, syntax and types only (-fsyntax-only, the project compiler and the flags drafts
           are graded with, tools/buildcfg.py), and list the ones that do not build with each one's first
           error. No dump and no grading, so it runs on a hosted runner. Nothing else builds drafts/, so a
           header move or rename breaks them silently; with --base REF the drafts are compiled again in REF's
           drafts/, include/, lib/ and src/ headers (from `git archive`, under build/drafts-check/; the
           submodules and the compiler are this tree's, so the two sides differ only in the repository's
           text), and it says which drafts built there and do not build here ("this branch breaks N drafts")
           and which it repairs. Only the drafts that fail here or read a file the branch changes (clang's
           dependency list) are compiled at the base: the others compile the same text on both sides
           (--full-base compiles all). A report, never a gate: it exits 0 whatever it finds; run by hand
           (--summary writes the report as Markdown).
  index    the rows as one table, generated and never tracked: written to build/drafts/INDEX.csv (--out). With
           --import FILE, rows of a table in the old one-file form (drafts/INDEX.csv, before the split of
           2026-12-15) are written into drafts/index/: with --base REF only what FILE changes against REF's
           drafts/INDEX.csv (the rows it adds or changes are written, the rows it removes are removed), so a branch
           cut before the split carries its own rows across a merge of main and leaves main's alone; without
           --base every row of FILE is written. Then `git rm` the old file. No dump needed.

After `promote --write`: tools/equiv_test.py --write on the moved files that do not match (the verdict is what
makes them count), then tools/decl_plan.py and tools/hub_migrate.py for declarations they copied, then
tools/check.py --update as after any change of src/. A file one of those rejects goes back with `add --remove`.
A batch: give promote every draft at once. The tree is read once and each draft costs its compiles and a rescan
of the files it changed. The verdicts can come from one tools/equiv_test.py --prove-only --json run (--verdicts)
when the --write run above follows: that run, the emulator test as well as the proofs, is what records them, and a
moved function it does not record as `proved` goes back with `add --remove` (tools/check.py does not fail a
NON_MATCHING(minor) function that has no row; it only counts it as not done).

Usage:
  python tools/drafts.py --version 2.1.0 add FILE.cpp ADDR --from TAG [--note TEXT] [--replace] [--remove]
  python tools/drafts.py --version 2.1.0 grade [FILE.cpp ...] [--from TAG] [--write] [--jobs N]
  python tools/drafts.py --version 2.1.0 promote FILE.cpp [...] [--write] [--verdicts JSON ...]
  (every command that compiles takes --compile-timeout SECONDS and --compile-memory MIB before it, defaults
  limited.COMPILE_TIMEOUT and limited.COMPILE_MEMORY: tools/dread/limited.py)
  python tools/drafts.py absorb DRAFT.cpp [...] --into src/FILE.cpp [--write]
  python tools/drafts.py build-check [--base REF] [--jobs N] [--json OUT] [--summary FILE.md]
  python tools/drafts.py index [--out FILE.csv] | index --import drafts/INDEX.csv [--base REF]
Needs the dump, but for absorb, build-check and index; promote needs what tools/equiv_test.py needs for a draft that
does not match.
"""

from __future__ import annotations

import argparse
import hashlib
import json
import os
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
from dread import drafts_index, limited  # noqa: E402

INDEX = drafts_index.DIR   # the row files (tools/dread/drafts_index.py)
OUT = ROOT / "build" / "drafts"
FIELDS = drafts_index.FIELDS
KINDS = {"registers": "registers or order", "order": "registers or order", "operations": "operations",
         "conditions": "conditions", "control": "control flow", "calls": "calls"}
REGISTERS = KINDS["registers"]
MINOR_NOTE = ("// NON_MATCHING(minor): the same instructions in another order or with other registers; proved "
              "equivalent by tools/equiv_test.py.")
FUNCTIONAL_NOTE = ("// NON_MATCHING(functional): {difference} differ from the original; behaves the same on every "
                   "input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.")
INCLUDE = re.compile(r'^(\s*#\s*include\s+")([^"]+)(")', re.M)
STALE = "a verdict of other code"   # promote --verdicts: a verdict whose digest is not the draft's code now
_state: dict = {}


# ---- text ---------------------------------------------------------------------------------------------

def rehome(text: str, old_dir: Path, new_dir: Path) -> str:
    """The text with every include that is relative to its file's folder (it names a file there) written for
    the file's new folder. Includes found through include/ are left as they are."""
    def fix(m: re.Match) -> str:
        target = old_dir / m.group(2)
        if not target.is_file():
            return m.group(0)
        return m.group(1) + Path(os.path.relpath(target.resolve(), new_dir.resolve())).as_posix() + m.group(3)
    return INCLUDE.sub(fix, text)


def definition_line(lines: list[str], name: str) -> int | None:
    """The line a function's definition starts on (not a declaration, not a call): `name(` on a line that
    starts at the margin and has no `;` before a `{` follows."""
    for i, line in enumerate(lines):
        if re.match(rf"^[^\s/#][^;]*\b{re.escape(name)}\s*\(", line):
            for later in lines[i:i + 8]:
                if ";" in later.split("{")[0] and "{" not in later:
                    break
                if "{" in later:
                    return i
    return None


def annotate(text: str, names: list[str], notes: dict[str, str] | None = None) -> tuple[str, list[str]]:
    """The text with the tier-2 note (or the one `notes` gives the name) above the definition of each named
    function that has no NON_MATCHING note yet; and the names whose definition was not found."""
    lines = text.split("\n")
    missing = []
    notes = notes or {}
    for name in names:
        i = definition_line(lines, name)
        if i is None:
            missing.append(name)
            continue
        k = i
        while k > 0 and lines[k - 1].lstrip().startswith("//"):
            k -= 1
        if not any("NON_MATCHING(" in line for line in lines[k:i]):
            lines.insert(i, notes.get(name, MINOR_NOTE))
    return "\n".join(lines), missing


def read_index() -> list[dict]:
    """Every draft's row, in address order (drafts/index/: tools/dread/drafts_index.py). A malformed row file (an
    unquoted comma in a note, a file not named for its row's address) is refused here, naming it, before a caller
    copies anything: write_index could not write it back."""
    try:
        return drafts_index.read(INDEX)
    except drafts_index.Malformed as e:
        raise SystemExit(f"drafts: {e}") from None


def write_index(rows: list[dict]) -> None:
    """Make drafts/index/ hold exactly these rows: only the files whose row changed are written (each beside itself
    first, then put in its place) and the files of rows not among them are removed."""
    try:
        drafts_index.write(rows, INDEX)
    except drafts_index.Malformed as e:
        raise SystemExit(f"drafts: {e}") from None


def short(text: str, n: int = 150) -> str:
    text = " ".join(text.split())
    return text if len(text) <= n else text[:n - 3] + "..."


# ---- grading ------------------------------------------------------------------------------------------

def init(version: str) -> None:
    if "orig" in _state:
        return
    sys.path.insert(0, str(ROOT / "tools"))
    import asmdiff
    import buildcfg
    import check
    _state.update(asmdiff=asmdiff, buildcfg=buildcfg, check=check, orig=asmdiff.Original(version))
    rows, _ = check.load_csv()
    _state["by_name"] = check.csv_by_name(rows)
    _state["sizes"] = {int(r["address"], 16): r["size"] for r in rows.values()}
    # what src/ defines: tools/check.py --update gives each function a source of src/ defines O, m, M or W
    _state["defined"] = {int(r["address"], 16) for r in rows.values() if r["status"] in ("O", "m", "M", "W")}


def functions(src: Path) -> list[dict] | str:
    """Every function the file defines, as it compiles now: [{address, name, difference, similarity,
    differing}], difference being `match`, one of KINDS' values or `wrong reference` (the bytes match and a
    relocation names another target than the original's). A string, the first error line, when it does not
    build."""
    asmdiff, check = _state["asmdiff"], _state["check"]
    obj = OUT / "obj" / (re.sub(r"\W+", "_", src.resolve().relative_to(ROOT).as_posix()) + ".o")
    obj.parent.mkdir(parents=True, exist_ok=True)
    timeout = _state.get("compile_timeout", limited.COMPILE_TIMEOUT)
    memory = _state.get("compile_memory", limited.COMPILE_MEMORY)
    try:
        r = limited.run(_state["buildcfg"].cxx_command(src, obj), timeout, memory, text=True)
    except subprocess.TimeoutExpired:   # the tree is killed; the draft counts as not building
        return limited.timed_out_text(timeout)
    except limited.MemoryLimitExceeded:  # past the memory limit: the same
        return limited.memory_text(memory)
    except limited.LimitSetupFailed as e:  # the limit could not be set: the same, and the batch goes on
        return limited.setup_failed_text(e)
    except ValueError as e:             # a `// build-flags:` line naming no flag tools/buildcfg.py knows
        return short(str(e))
    if r.returncode != 0:
        errors = [line for line in r.stderr.splitlines() if "error" in line]
        return short((errors or r.stderr.splitlines() or ["no output"])[0])
    funcs = asmdiff.read_object(obj)
    codes = {f.symbol: f.code for f in funcs}
    by_symbol = {f.symbol: f for f in funcs}
    source = src.resolve().relative_to(ROOT).as_posix()
    results, names, full_names, targets = check.diff_with_targets(funcs, _state["orig"], _state["by_name"],
                                                                  source=source)
    defined = set(by_symbol)
    out = []
    for res in results:
        if res.bytes_match:
            bad = asmdiff.check_relocs(res, _state["orig"], targets).mismatches
            bad += check.special_mismatches(res, _state["orig"], targets, full_names, source, defined)
            difference = "wrong reference" if bad else "match"
        else:
            kind = asmdiff.classify(_state["orig"].function(res.address), codes[res.symbol]).split(" ")[0]
            difference = KINDS.get(kind, kind)
        out.append({"address": res.address, "name": names.get(res.symbol, res.symbol).split("::")[-1],
                    "difference": difference, "similarity": f"{res.score * 100:.1f}",
                    "differing": str(len(res.diff_insns)), "code": code_digest(by_symbol[res.symbol]),
                    "verdict_digests": verdict_digests(by_symbol[res.symbol])})
    return out


def verdict_digests(f) -> tuple[str, ...]:
    """The digests a verdict of tools/equiv_test.py for this code carries (its `digest`, today's format): what
    promote --verdicts matches a verdict of a file with, besides the address."""
    import equiv_test
    return equiv_test.digests_of(f)


def file_verdicts(paths: list[Path], state: dict) -> dict[int, tuple[str, str]]:
    """promote --verdicts: address -> (verdict, detail) from tools/equiv_test.py --json files, each taken only when
    its digest is one of the code the draft compiles to now (`state`: file -> functions()); a verdict of other code
    (the draft changed since, or the address is another file's) is "a verdict of other code"."""
    now = {x["address"]: x.get("verdict_digests", ()) for found in state.values() if not isinstance(found, str)
           for x in found}
    out = {}
    for f in paths:
        for o in json.loads(f.read_text(encoding="utf-8")):
            if not o.get("address"):
                continue
            address = int(o["address"], 16)
            if o.get("digest") and o["digest"] in now.get(address, ()):
                out[address] = (o["verdict"], o.get("detail", ""))
            elif address not in out:
                out[address] = (STALE, "its digest is not of the code the draft compiles to now")
    return out


def code_digest(f) -> str:
    """A function of an object as a digest of its bytes and of what each relocation names (a function
    data/names.csv names as its placeholder, so a rename leaves a draft's grade current)."""
    from dread.names import normalise_symbol
    h = hashlib.sha256(f.code)
    for off, r in sorted(f.relocs.items()):
        h.update(repr((off, r.type, normalise_symbol(r.symbol) if r.symbol else r.symbol, r.addend, r.section,
                       r.data)).encode())
    return h.hexdigest()


def grade(src: Path, address: int) -> dict:
    """The three graded columns of a row for the function at address, as src compiles now."""
    found = functions(src)
    if isinstance(found, str):
        return {"difference": "build fails", "similarity": "", "differing_instructions": "", "error": found}
    f = next((f for f in found if f["address"] == address), None)
    if f is None:
        return {"difference": "build fails", "similarity": "", "differing_instructions": "",
                "error": f"the file does not define the function at {address:#x}"}
    return {"difference": f["difference"], "similarity": f["similarity"], "differing_instructions": f["differing"]}


# ---- the three commands -------------------------------------------------------------------------------

def unit_folder(address: int) -> str:
    import tu_map
    if "units" not in _state:
        _state["units"] = tu_map.load_map()
        _state["starts"] = tu_map.unit_starts(_state["units"])
    u = tu_map.find_unit(_state["units"], address, _state["starts"])
    if u is None:
        raise SystemExit(f"drafts: {address:#x} is in no unit of data/tu_map.csv")
    return tu_map.source_folder(u)


def unit_named(name: str, address: int) -> bool:
    """Whether a file name is named for its unit and for this address, as the lean kit's workers name a function's
    file (`<Unit>_<What>_l<last six digits>.cpp`, CLAUDE.md "Files by unit"): add keeps such a name, so promote
    lands the function under it."""
    return (not name.startswith("fn_")
            and re.fullmatch(rf"[A-Za-z_][A-Za-z0-9_]*_l{address & 0xffffff:06x}\.cpp", name) is not None)


def add(src: Path, address: int, tag: str, note: str = "", replace: bool = False, remove: bool = False,
        rows: list[dict] | None = None) -> dict:
    """File src as the draft of the function at address; returns its row. With rows, the caller writes the
    index (a batch); without, it is written here. The draft is drafts/<unit folder>/fn_<addr>.cpp, or src's own
    name when that is named for its unit and this address (unit_named)."""
    own = rows is None
    rows = read_index() if own else rows
    name = src.name if unit_named(src.name, address) else f"fn_{address:x}.cpp"
    dst = ROOT / "drafts" / unit_folder(address) / name
    rel = dst.relative_to(ROOT).as_posix()
    old = next((r for r in rows if int(r["address"], 16) == address), None)
    if (old or dst.exists()) and not replace:
        raise SystemExit(f"drafts: {address:#x} has a draft already ({old['file'] if old else rel}); --replace to "
                         "put this one in its place")
    size = _state["sizes"].get(address)
    if size is None:
        raise SystemExit(f"drafts: {address:#x} is not a function of data/functions")
    text = src.read_text(encoding="utf-8").replace("\r\n", "\n")
    dst.parent.mkdir(parents=True, exist_ok=True)
    dst.write_text(rehome(text, src.parent, dst.parent), encoding="utf-8", newline="\n")
    if old:
        rows.remove(old)
        if old["file"] != rel and (ROOT / old["file"]).is_file():
            (ROOT / old["file"]).unlink()
    if remove and src.resolve() != dst.resolve():
        src.unlink()
    g = grade(dst, address)
    g.pop("error", None)
    row = {"address": f"0x{address:x}", "size": str(size), "file": rel, **g, "from": tag,
           "note": " ".join(note.replace(",", ";").split())}
    rows.append(row)
    if own:
        write_index(rows)
    return row


def cmd_add(args) -> int:
    row = add(args.file.resolve(), int(args.address, 16), args.tag, args.note, args.replace, args.remove)
    print(",".join(row[f] for f in FIELDS))
    return 0


def selected(rows: list[dict], files: list[Path], tag: str | None) -> list[dict]:
    want = {f.resolve().relative_to(ROOT).as_posix() for f in files}
    unknown = want - {r["file"] for r in rows}
    if unknown:
        raise SystemExit("drafts: no row in drafts/index/ for " + ", ".join(sorted(unknown)))
    return [r for r in rows if (not want or r["file"] in want) and (tag is None or r["from"] == tag)]


def cmd_grade(args) -> int:
    rows = read_index()
    chosen = selected(rows, args.files, args.tag)

    def one(r):
        p = ROOT / r["file"]
        if not p.is_file():
            return {"difference": "build fails", "similarity": "", "differing_instructions": "", "error": "no file"}
        return grade(p, int(r["address"], 16))
    with ThreadPoolExecutor(args.jobs) as pool:
        graded = list(pool.map(one, chosen))
    changed = 0
    for r, g in zip(chosen, graded):
        error = g.pop("error", None)
        was = (r["difference"], r["similarity"], r["differing_instructions"])
        now = (g["difference"], g["similarity"], g["differing_instructions"])
        if was != now:
            changed += 1
            print(f"{r['address']}  {was[0]} {was[1]}% ({was[2]})  ->  {now[0]} {now[1]}% ({now[2]})  {r['file']}"
                  + (f"  [{error}]" if error else ""))
            r.update(g)
    counts: dict[str, int] = {}
    for r in chosen:
        counts[r["difference"]] = counts.get(r["difference"], 0) + 1
    print(f"drafts: {len(chosen)} graded, {changed} differ from their row"
          + ("" if not changed else " (written)" if args.write else " (--write to record)") + "; now "
          + ", ".join(f"{n} {k}" for k, n in sorted(counts.items(), key=lambda kv: -kv[1])))
    if args.write and changed:
        write_index(rows)
    return 0


def verdicts(version: str, files: list[Path], any_kind: bool = False) -> dict[int, tuple[str, str]]:
    """address -> (verdict, detail) from tools/equiv_test.py for the non-matching functions of these files."""
    out = OUT / "equiv.json"
    out.unlink(missing_ok=True)
    r = subprocess.run([sys.executable, str(ROOT / "tools" / "equiv_test.py"), "--version", version,
                        *[str(f) for f in files], "--json", str(out), *(["--any-kind"] if any_kind else [])],
                       cwd=ROOT, capture_output=True, text=True)
    if not out.is_file():
        raise SystemExit("drafts: tools/equiv_test.py gave no verdicts:\n" + (r.stdout + r.stderr)[-600:])
    return {int(o["address"], 16): (o["verdict"], o.get("detail", "")) for o in json.loads(out.read_text("utf-8"))
            if o.get("address")}


def compiled(found: list[dict] | str):
    """A file's functions as their code (bytes and relocation targets), for telling whether an edit changed it."""
    return found if isinstance(found, str) else [(x["address"], x["difference"], x["code"]) for x in found]


def take_header(lines: list[str], line: int, name: str, header: str) -> list[str] | None:
    """The file's lines without its own declaration of `name` (on 1-based `line`) and with the header that
    declares it included; None when the declaration is not one statement on one line, which is hand work."""
    import decl_check
    stmt = lines[line - 1].split("//")[0].rstrip() if 0 < line <= len(lines) else ""
    if (name not in stmt or not stmt.endswith(";") or len(decl_check.SYMBOL.findall(stmt)) != 1
            or not re.match(r"[A-Za-z_]", stmt) or stmt.startswith(name)):  # at the margin, a type before the name
        return None
    out = lines[:line - 1] + lines[line:]
    include = f'#include "{header}"'
    if include not in out:
        at = max((i for i, x in enumerate(out) if x.startswith("#include")), default=None)
        if at is None:  # no include yet: under the file's opening comment
            at = next((i for i, x in enumerate(out) if not x.startswith("//")), 0) - 1
        out.insert(at + 1, include)
    return out


def tree() -> dict[str, str]:
    """The hand-written files of src/ and include/ (tools/decl_check.py's tree_files), read once per run and kept
    up to date by put() as promote writes and removes files: each check of a draft's declarations reads it from
    here, not from the disk again."""
    if "tree" not in _state:
        import decl_check
        _state["tree"] = decl_check.tree_files(None)
    return _state["tree"]


def put(path: Path, text: str | None) -> None:
    """Write (or, with None, remove) a file of src/, and keep tree() the same as the disk."""
    rel = path.resolve().relative_to(ROOT).as_posix()
    if text is None:
        path.unlink()
        tree().pop(rel, None)
    else:
        path.write_text(text, encoding="utf-8", newline="\n")
        tree()[rel] = text


def take_headers(path: Path, rel: str, before=None) -> list[str]:
    """For each declaration in the file of a symbol that a header under include/ declares: include the header
    and drop the declaration, one at a time, keeping an edit only when every function of the file compiles as
    before (`before`: compiled() of the file as it is now, when the caller has it). Returns the symbols now taken
    from headers; the others are left for file_problems to name."""
    import decl_check
    taken: list[str] = []
    tried: set[str] = set()
    while True:
        todo = [c for c in decl_check.header_copies({rel}, tree()) if c[2] not in tried]
        if not todo:
            return taken
        _, line, name, header = todo[0]
        tried.add(name)
        old = path.read_text(encoding="utf-8")
        new = take_header(old.split("\n"), line, name, header)
        if new is None:
            continue
        if before is None:   # the file as it was before any edit: every kept edit compiles to the same
            before = compiled(functions(path))
        put(path, "\n".join(new))
        if compiled(functions(path)) == before:
            taken.append(name)
        else:
            put(path, old)


def already_defined(found: list[dict] | str, target: int) -> list[str]:
    """The functions other than `target` that a draft's file defines (functions(): `found`) and src/ defines
    already (_state["defined"], from data/functions/), as `name (address)`. A draft that copies its whole unit
    would define them a second time (tools/check.py's DUPLICATE), so promote holds it."""
    if isinstance(found, str):
        return []
    defined = _state.get("defined", set())
    return [f"{x['name']} ({x['address']:#x})" for x in found if x["address"] != target and x["address"] in defined]


def landing(draft: str) -> Path:
    """Where promote puts a draft (`draft`: its path from the repository root): the folder its function has under
    src/ (the draft's own folder with drafts/ for src/), under the draft's own name (add keeps a worker's
    `<Unit>_<What>_l<addr>.cpp`). When that path exists promote holds the draft, whatever its name: a second file
    under another name beside it would define the function twice."""
    return ROOT / "src" / Path(draft).relative_to("drafts")


def cmd_promote(args) -> int:
    import decl_check
    rows = read_index()
    chosen = selected(rows, args.files, None)
    if not chosen:
        raise SystemExit("drafts: name the drafts to move")
    # 1. what each file's functions are now (each compile its own process: in parallel, as grade does)
    with ThreadPoolExecutor(args.jobs) as pool:
        state = dict(zip((r["file"] for r in chosen), pool.map(lambda r: functions(ROOT / r["file"]), chosen)))
    twice = {r["file"]: already_defined(state[r["file"]], int(r["address"], 16)) for r in chosen}
    loose = args.functional
    need = [ROOT / f for f, found in state.items() if not isinstance(found, str) and not twice[f]
            and (loose or all(x["difference"] in ("match", REGISTERS) for x in found))
            and any(x["difference"] != "match" for x in found)]
    if args.verdicts:  # a run of tools/equiv_test.py --json made beforehand: by address and digest
        judged = file_verdicts(args.verdicts, state)
    else:
        judged = verdicts(args.version, need, loose) if need else {}

    def proven(x) -> bool:
        # tier 2 needs a proof (owner, 2026-12-01): a `tested` pair stays a draft
        v = judged.get(x["address"], ("",))[0]
        return v == "proved" or loose and v == "behaves"
    moved, held, not_yet = [], [], []
    for r in chosen:
        found = state[r["file"]]
        if isinstance(found, str):
            not_yet.append((r, f"does not build: {found}"))
            continue
        if twice[r["file"]]:
            held.append((r, f"src/ defines {len(twice[r['file']])} other function"
                            f"{'s' if len(twice[r['file']]) > 1 else ''} of this file already: "
                            + ", ".join(twice[r["file"]])))
            continue
        other =[x for x in found if x["difference"] not in ("match", REGISTERS) and not loose]
        if other:
            not_yet.append((r, "; ".join(f"{x['name']}: {x['difference']}" for x in other)))
            continue
        unproven = [x for x in found if x["difference"] != "match" and not proven(x)]
        if unproven:
            not_yet.append((r, "; ".join(f"{x['name']}: {x['difference']}, tools/equiv_test.py says "
                                         f"{judged.get(x['address'], ('nothing',))[0]}" for x in unproven)))
            continue
        # 2. the copy in src/
        src = ROOT / r["file"]
        dst = landing(r["file"])
        rel = dst.relative_to(ROOT).as_posix()
        if dst.exists():
            held.append((r, f"{rel} exists"))
            continue
        text = rehome(src.read_text(encoding="utf-8").replace("\r\n", "\n"), src.parent, dst.parent)
        own = [m.group(2) for m in INCLUDE.finditer(text) if "/drafts/" in m.group(2)]
        if own:
            held.append((r, f"includes {own[0].split('/drafts/')[1]} of drafts/: that header has to move first"))
            continue
        behaves = {x["name"]: FUNCTIONAL_NOTE.format(difference=x["difference"].capitalize().replace(" or order", ""))
                   for x in found if judged.get(x["address"], ("",))[0] == "behaves"}
        text, missing = annotate(text, [x["name"] for x in found if x["difference"] != "match"], behaves)
        dst.parent.mkdir(parents=True, exist_ok=True)
        put(dst, text)
        why, taken = None, []
        again = functions(dst)
        if missing:
            why = "no definition line found for " + ", ".join(missing)
        elif isinstance(again, str):
            why = f"does not build in src/: {again}"
        elif compiled(again) != compiled(found):
            why = "compiles to other code in src/"
        else:
            taken = take_headers(dst, rel, compiled(again))
            problems = decl_check.file_problems({rel}, tree())
            if problems:
                why = f"{len(problems)} declaration problem{'s' if len(problems) > 1 else ''}: " + short(problems[0], 260)
        if why:
            put(dst, None)
            held.append((r, why))
        elif args.write:
            src.unlink()
            rows.remove(r)
            moved.append((r, rel, taken))
        else:
            # a dry run takes the copy off the disk but keeps it in tree(): the drafts after it have their
            # declarations checked beside it, as --write checks them
            dst.unlink()
            moved.append((r, rel, taken))
        for d in (dst.parent, src.parent):
            if d.is_dir() and not any(d.iterdir()):
                d.rmdir()
    for r, rel, taken in moved:
        print(f"{'moved' if args.write else 'would move'}  {r['address']}  {rel}"
              + (f"  ({len(taken)} declarations taken from headers)" if taken else ""))
    for r, why in held:
        print(f"held   {r['address']}  {r['file']}\n       {why}")
        if args.write:
            head = "matches" if r["difference"] == "match" else "behaves (functional)" \
                if judged.get(int(r["address"], 16), ("",))[0] == "behaves" else "proved by tools/equiv_test.py"
            r["note"] = f"{head}; held: " + short(why.replace(",", ";"), 200)
    for r, why in not_yet:
        print(f"not yet  {r['address']}  {r['file']}\n       {why}")
    print(f"drafts: {len(moved)} {'moved' if args.write else 'can move'} to src/, {len(held)} held (on their "
          f"declarations or on what src/ defines),{len(not_yet)} not ready")
    if args.write:
        write_index(rows)
    return 0


def candidate_names(address: int, listed: str | None) -> list[str]:
    """The names a source may define the function at address under: its placeholder, and its name in
    data/functions/ (qualified, parameters left out) when that is another."""
    names = [f"fn_{address:x}"]
    if listed and listed not in names:
        names.append(listed)
    return names


def defines(text: str, name: str) -> bool:
    """Whether a source's text defines the function `name` (a qualified name is looked for as written, its class
    and the function's own name together, so another class's function of the same name is not taken for it)."""
    lines = text.split("\n")
    parts = name.split("::")
    if len(parts) == 1:
        return definition_line(lines, name) is not None
    tail = r"\s*::\s*".join(re.escape(x) for x in parts[-2:])
    for i, line in enumerate(lines):
        if re.match(rf"^[^\s/#][^;]*\b{tail}\s*\(", line):
            for later in lines[i:i + 8]:
                if ";" in later.split("{")[0] and "{" not in later:
                    break
                if "{" in later:
                    return True
    return False


def absorb(drafts_: list[Path], into: Path, rows: list[dict], listed: dict[int, str], write: bool) -> tuple[list[str], list[str]]:
    """Retire the drafts whose function `into` now defines: (lines saying what was or would be done, problems).
    With write, the draft files go and their rows leave `rows` (the caller writes the index); a problem stops
    nothing else, and a draft with one is left as it is."""
    done, problems = [], []
    target = into.resolve()
    try:
        trel = target.relative_to(ROOT).as_posix()
    except ValueError:
        return [], [f"{into}: not in the repository"]
    if not trel.startswith("src/") or not target.is_file():
        return [], [f"{trel}: not a source file under src/"]
    text = target.read_text(encoding="utf-8").replace("\r\n", "\n")
    for d in drafts_:
        rel = d.resolve().relative_to(ROOT).as_posix() if d.resolve().is_relative_to(ROOT) else str(d)
        mine = [r for r in rows if r["file"] == rel]
        if not mine:
            problems.append(f"{rel}: no row in drafts/index/")
            continue
        if len(mine) > 1:
            problems.append(f"{rel}: {len(mine)} rows in drafts/index/ name this file; absorb takes one function a file")
            continue
        r = mine[0]
        address = int(r["address"], 16)
        names = candidate_names(address, listed.get(address))
        found = next((n for n in names if defines(text, n)), None)
        if found is None:
            problems.append(f"{rel}: {trel} does not define {r['address']} (looked for {' or '.join(names)})")
            continue
        verb = "removed" if write else "would remove"
        done.append(f"{verb}  {r['address']}  {rel} and its row: {trel} defines it as {found}")
        if write:
            p = ROOT / rel
            if p.is_file():
                p.unlink()
            rows.remove(r)
            if p.parent.is_dir() and not any(p.parent.iterdir()):
                p.parent.rmdir()
    return done, problems


def cmd_absorb(args) -> int:
    from dread import functions as function_list
    listed = {int(r["address"], 16): r["name"] for r in function_list.rows()}
    rows = read_index()
    done, problems = absorb(args.files, args.into, rows, listed, args.write)
    for line in done:
        print(line)
    for line in problems:
        print(f"not absorbed  {line}")
    print(f"drafts: {len(done)} {'absorbed' if args.write else 'can be absorbed (--write to do it)'}, "
          f"{len(problems)} not; nothing was compiled: tools/check.py and CI check the bytes")
    if args.write and done:
        write_index(rows)
    return 1 if problems else 0


# ---- carrying drafts along with a rewrite of src/ and include/ -----------------------------------------
# tools/struct_migrate.py and tools/hub_migrate.py rewrite src/ and include/ and prove each edit by comparing
# code before and after. Drafts are built by neither, so an edit that src/ takes and a draft does not breaks the
# draft silently (pull request #828). These give them the same edit under the same proof: before the rewrite,
# snapshot() what each draft that names the rewritten thing compiles to; after it, carry() edits each one the
# rewrite's way and keeps the edit only where the draft compiles to the same code. Both need init(version).

def drafts_naming(words: list[str]) -> list[str]:
    """The draft sources and headers (paths relative to the root) whose text names any of these words."""
    if not words:
        return []
    pat = re.compile(r"\b(?:" + "|".join(re.escape(w) for w in sorted(set(words))) + r")\b")
    out = []
    for p in sorted((ROOT / "drafts").rglob("*")):
        if p.suffix in (".cpp", ".h") and p.is_file() and pat.search(p.read_text(encoding="utf-8", errors="replace")):
            out.append(p.relative_to(ROOT).as_posix())
    return out


def snapshot(paths: list[str]) -> dict[str, object]:
    """What each draft source compiles to now (compiled(functions())); a header of drafts/ is left out."""
    sources = [p for p in paths if p.endswith(".cpp")]
    with ThreadPoolExecutor(os.cpu_count() or 4) as pool:
        return dict(zip(sources, pool.map(lambda p: compiled(functions(ROOT / p)), sources)))


def carry(before: dict[str, object], edit) -> tuple[list[str], list[tuple[str, str]]]:
    """Give each draft of `before` the rewrite's edit (edit(path, text) -> new text, or None for no edit) and keep
    it where the draft compiles to the code it did before the rewrite; (kept, [(left, why)]). A draft left alone
    or put back is listed when it no longer builds: the rewrite broke it, and a person settles it."""
    kept, left = [], []
    for p, was in before.items():
        path = ROOT / p
        raw = path.read_bytes()
        text = raw.decode("utf-8").replace("\r\n", "\n")
        if isinstance(was, str):  # broken already (build-check lists it): nothing to compare an edit with
            continue
        new = edit(p, text)
        if new is not None and new != text:
            path.write_bytes(new.replace("\n", "\r\n" if b"\r\n" in raw else "\n").encode("utf-8"))
            now = compiled(functions(path))
            if now == was:
                kept.append(p)
                continue
            path.write_bytes(raw)
            why = now if isinstance(now, str) else "compiles to other code"
        else:
            why = "not edited"
        now = compiled(functions(path))
        if now != was:
            left.append((p, "BROKEN by the rewrite: " + (now if isinstance(now, str) else "compiles to other code")
                         + ("" if why == "not edited" else f" (the edit: {why})")))
        elif why != "not edited":
            left.append((p, f"keeps its own text: with the edit, {why}"))
    return kept, left


def print_carried(kept: list[str], left: list[tuple[str, str]]) -> None:
    for p in kept:
        print(f"migrated  {p}  (a draft)")
    for p, why in left:
        print(f"LEFT  {p}  (a draft) {short(why, 200)}")
    if kept or left:
        print(f"drafts: {len(kept)} taken along, {len(left)} left")


# ---- build-check: do the drafts still compile (no dump, no grading) -----------------------------------

CHECK_DIR = ROOT / "build" / "drafts-check"
# What of the repository a draft can reach: its own folder, include/, lib/ (Lua by relative path) and the
# headers of src/ (by relative path). A submodule (lib/nnsdk, lib/musl) is not in an archive: this tree's is used.
BASE_PATHS = ["drafts", "include", "lib", ":(glob)src/**/*.h"]
BASE_KEEP_DAYS = 3
LOCATION = re.compile(r"^((?:[A-Za-z]:[\\/])?[^:]*):(\d+):(\d+): ")


def draft_sources(root: Path) -> list[str]:
    """Every draft source of the tree at root, as paths relative to it."""
    d = root / "drafts"
    return sorted(p.relative_to(root).as_posix() for p in d.rglob("*.cpp")) if d.is_dir() else []


def syntax_command(rel: str, root: Path = ROOT) -> list[str]:
    """The command that compiles the source root/rel for its syntax and types only, from root: the project
    compiler with the flags a draft is graded with (tools/buildcfg.py), include/ taken from root."""
    import buildcfg
    import fetch_toolchains
    own = str(ROOT / "include")
    includes = [str(root / "include") if a == own else a for a in buildcfg.project_includes()]
    return [str(fetch_toolchains.clang_path(buildcfg.COMPILER)), *buildcfg.CODEGEN, *buildcfg.CXX,
            *buildcfg.system_includes(), *includes, *buildcfg.source_flags(root / rel), "-fsyntax-only",
            "-fno-color-diagnostics", rel]


def plain_paths(text: str, roots: list[Path]) -> str:
    """A compiler message with the roots taken off the file name it starts with, in forward slashes, so the same
    error reads the same from any tree and any machine."""
    m = LOCATION.match(text)
    if not m:
        return text
    where = m.group(1).replace("\\", "/")
    for r in roots:
        for form in {r.as_posix(), r.resolve().as_posix()}:
            if where.lower().startswith(form.lower() + "/"):
                where = where[len(form) + 1:]
                break
    return f"{where}:{m.group(2)}:{m.group(3)}: " + text[m.end():]


def first_error(stderr: str, roots: list[Path]) -> str:
    """The first error line of a compiler's output, its path relative to the tree."""
    lines = stderr.splitlines()
    line = (next((x for x in lines if ": error: " in x or x.startswith("error: ")), None)
            or next((x for x in lines if "error" in x), None) or (lines[0] if lines else "no output"))
    return short(plain_paths(line, roots), 300)


def parse_deps(text: str, root: Path) -> set[str]:
    """The files under root that a make-style dependency list (clang -MD -MT draft) names, relative to root in
    forward slashes; files outside it (the libc++ headers) are left out."""
    body = text.replace("\\\r\n", " ").replace("\\\n", " ")
    body = body.split("draft:", 1)[1] if "draft:" in body else body
    out: set[str] = set()
    base = os.path.normcase(os.path.normpath(str(root)))
    for tok in re.split(r"(?<!\\)\s+", body.strip()):
        if not tok:
            continue
        tok = tok.replace("\\ ", " ").replace("$$", "$")
        p = os.path.normcase(os.path.normpath(tok if os.path.isabs(tok) else os.path.join(str(root), tok)))
        if p.startswith(base + os.sep):
            out.add(p[len(base) + 1:].replace(os.sep, "/"))
    return out


def build_errors(root: Path, files: list[str], jobs: int,
                 deps: dict[str, set[str]] | None = None) -> dict[str, str | None]:
    """Each draft source of the tree at root -> None when it compiles, else its first error. With deps, the
    repository files each one that compiles reads are put there too (relative paths, in the case of the file
    system's names on Windows)."""
    def one(rel: str) -> tuple[str, str | None]:
        try:
            cmd = syntax_command(rel, root)
        except ValueError as e:  # an unknown `// build-flags:` name
            return rel, short(str(e), 300)
        if deps is not None:
            cmd += ["-MD", "-MF", "-", "-MT", "draft"]  # with -fsyntax-only the list is all stdout has
        timeout = _state.get("compile_timeout", limited.COMPILE_TIMEOUT)
        memory = _state.get("compile_memory", limited.COMPILE_MEMORY)
        try:
            r = limited.run(cmd, timeout, memory, cwd=root, text=True, encoding="utf-8", errors="replace")
        except subprocess.TimeoutExpired:
            return rel, limited.timed_out_text(timeout)
        except limited.MemoryLimitExceeded:
            return rel, limited.memory_text(memory)
        except limited.LimitSetupFailed as e:
            return rel, limited.setup_failed_text(e)
        if r.returncode != 0:
            return rel, first_error(r.stderr, [root, ROOT])
        if deps is not None:
            deps[rel] = parse_deps(r.stdout, root)
        return rel, None
    with ThreadPoolExecutor(max(1, jobs)) as pool:
        return dict(pool.map(one, files))


def changed_since(sha: str) -> tuple[set[str], set[str]]:
    """(paths this tree changes against the commit, tracked or not; the file names of the paths it deletes),
    the paths in the case parse_deps gives them."""
    out = git("diff", "--name-status", "--no-renames", "-z", sha).split("\0")
    changed, deleted = set(), set()
    for status, path in zip(out[0::2], out[1::2]):
        changed.add(path)
        if status.startswith("D"):
            deleted.add(path_key(path.rsplit("/", 1)[-1]))
    changed |= {p for p in git("ls-files", "--others", "--exclude-standard", "-z").split("\0") if p}
    return {path_key(p) for p in changed}, deleted


def path_key(path: str) -> str:
    """A relative path as parse_deps gives it: forward slashes, in the file system's case (lower on Windows)."""
    return os.path.normcase(path).replace("\\", "/")


def needs_base(rel: str, error: str | None, deps: dict[str, set[str]], changed: set[str], deleted: set[str]) -> bool:
    """Whether a draft of this tree has to be compiled at the base too: it does not build here, or it reads a
    file the branch changes, or one with the name of a file it deletes (which the base might have found first
    on the include path). Otherwise both sides compile the same text and the base's result is this one."""
    if error is not None or rel not in deps:
        return True
    return any(d in changed or d.rsplit("/", 1)[-1] in deleted for d in deps[rel])


def git(*args: str) -> str:
    return subprocess.run(["git", *args], cwd=ROOT, capture_output=True, text=True, check=True).stdout


def base_tree(ref: str) -> tuple[Path, str]:
    """(folder, commit): the parts of the commit a draft can reach (BASE_PATHS), from `git archive`, under
    build/drafts-check/base-<commit>/; made once per commit, and folders older than BASE_KEEP_DAYS go."""
    import io
    import shutil
    import tarfile
    import time
    sha = git("rev-parse", "--verify", f"{ref}^{{commit}}").strip()
    dest = CHECK_DIR / f"base-{sha[:12]}"
    CHECK_DIR.mkdir(parents=True, exist_ok=True)
    for old in CHECK_DIR.glob("base-*"):
        if old != dest and old.is_dir() and time.time() - old.stat().st_mtime > BASE_KEEP_DAYS * 86400:
            shutil.rmtree(old, ignore_errors=True)
    if not (dest / ".complete").is_file():
        tar = subprocess.run(["git", "archive", "--format=tar", sha, "--", *BASE_PATHS], cwd=ROOT,
                             capture_output=True, check=True).stdout
        tmp = CHECK_DIR / f"tmp-{sha[:12]}-{os.getpid()}"
        shutil.rmtree(tmp, ignore_errors=True)
        with tarfile.open(fileobj=io.BytesIO(tar)) as t:
            if hasattr(tarfile, "data_filter"):
                t.extractall(tmp, filter="data")
            else:  # pragma: no cover (Python before 3.12 without the backported filters)
                t.extractall(tmp)
        (tmp / ".complete").write_text(sha + "\n", encoding="utf-8")
        shutil.rmtree(dest, ignore_errors=True)
        try:
            os.replace(tmp, dest)
        except OSError:  # another run made it meanwhile
            shutil.rmtree(tmp, ignore_errors=True)
    os.utime(dest)
    return dest, sha


def compare(base: dict[str, str | None], head: dict[str, str | None]) -> dict[str, list[str]]:
    """The drafts by what a change did to them: `breaks` built at the base and do not here, `repairs` the other
    way, `still` fail on both sides, `new` are not at the base and do not build here."""
    return {"breaks": sorted(f for f, e in head.items() if e and f in base and not base[f]),
            "repairs": sorted(f for f, e in head.items() if not e and base.get(f)),
            "still": sorted(f for f, e in head.items() if e and base.get(f)),
            "new": sorted(f for f, e in head.items() if e and f not in base)}


def md_list(files: list[str], errors: dict[str, str | None], limit: int = 200) -> list[str]:
    out = [f"- `{f}`" + (f": `{errors[f].replace('`', chr(39))}`" if errors.get(f) else "") for f in files[:limit]]
    if len(files) > limit:
        out.append(f"- ... and {len(files) - limit} more (the job log has them all)")
    return out


def summary_markdown(result: dict) -> str:
    """The job summary: what the check found, the drafts a change breaks first."""
    head = result["head"]
    lines = ["### Drafts that build (`tools/drafts.py build-check`)", ""]
    fails = sorted(f for f, e in head.items() if e)
    if "base" not in result:
        lines.append(f"{len(head) - len(fails)} of {len(head)} drafts build; **{len(fails)} do not**.")
        if fails:
            lines += ["", "<details><summary>The drafts that do not build</summary>", "",
                      *md_list(fails, head), "", "</details>"]
        return "\n".join(lines) + "\n"
    c, base = result["changes"], result["base"]
    sha = result["base_commit"][:9]
    lines.append(f"**This pull request breaks {len(c['breaks'])} draft{'' if len(c['breaks']) == 1 else 's'}**: "
                 f"they build at the base ({sha}) and do not build here. It repairs {len(c['repairs'])}; "
                 f"{len(c['still'])} do not build on either side, {len(c['new'])} new drafts do not build. "
                 f"{len(head) - len(fails)} of {len(head)} drafts build here. A report, not a gate: "
                 "drafts/README.md says how to repair a draft.")
    if c["breaks"]:
        lines += ["", "Broken by this pull request (the first error of each):", "", *md_list(c["breaks"], head)]
    if c["new"]:
        lines += ["", "New drafts that do not build:", "", *md_list(c["new"], head)]
    if c["repairs"]:
        lines += ["", "<details><summary>Repaired</summary>", "", *md_list(c["repairs"], base), "", "</details>"]
    if c["still"]:
        lines += ["", "<details><summary>Not building on either side</summary>", "", *md_list(c["still"], head),
                  "", "</details>"]
    return "\n".join(lines) + "\n"


def cmd_build_check(args) -> int:
    import time
    import buildcfg
    import fetch_toolchains
    clang = fetch_toolchains.clang_path(buildcfg.COMPILER)
    if not clang.is_file():
        raise SystemExit(f"drafts: no project compiler at {clang}: python tools/fetch_toolchains.py "
                         f"{buildcfg.COMPILER} and python tools/fetch_sources.py libcxx-9.0.1.src")
    result: dict = {"compiler": buildcfg.COMPILER, "jobs": args.jobs}
    t = time.monotonic()
    deps: dict[str, set[str]] | None = {} if args.base and not args.full_base else None
    result["head"] = head = build_errors(ROOT, draft_sources(ROOT), args.jobs, deps)
    result["seconds"] = round(time.monotonic() - t, 1)
    fails = sorted(f for f, e in head.items() if e)
    if args.base:
        t = time.monotonic()
        sha = git("rev-parse", "--verify", f"{args.base}^{{commit}}").strip()
        if deps is None:
            todo = None
        else:
            changed, deleted = changed_since(sha)
            todo = [f for f in head if needs_base(f, head[f], deps, changed, deleted)]
        tree, sha = base_tree(sha)
        at_base = draft_sources(tree)
        if todo is not None:  # the rest read only files the branch leaves as they are: they build there too
            mine = set(at_base)
            compiled_ = build_errors(tree, [f for f in todo if f in mine], args.jobs)
            base = {f: compiled_.get(f) for f in at_base if f in head}
        else:
            compiled_ = base = build_errors(tree, at_base, args.jobs)
        result["base"] = base
        result["base_compiled"] = len(compiled_)
        result["base_seconds"] = round(time.monotonic() - t, 1)
        result["base_commit"] = sha
        result["changes"] = c = compare(base, head)
        for kind, label, errors in (("breaks", "BREAKS ", head), ("new", "NEW    ", head),
                                    ("repairs", "REPAIRS", base)):
            for f in c[kind]:
                print(f"{label}  {f}  {errors[f]}")
        print(f"drafts: this branch breaks {len(c['breaks'])} drafts and repairs {len(c['repairs'])} against "
              f"{args.base} ({sha[:9]}); {len(c['still'])} do not build on either side, {len(c['new'])} new "
              f"drafts do not build; {len(head) - len(fails)} of {len(head)} build here "
              f"({result['seconds']} s here; {len(compiled_)} compiled at the base in {result['base_seconds']} s"
              + (", the others read no file the branch changes" if len(compiled_) < len(base) else "")
              + f"; {args.jobs} jobs)")
    else:
        for f in fails:
            print(f"FAILS  {f}  {head[f]}")
        print(f"drafts: {len(head) - len(fails)} of {len(head)} build, {len(fails)} do not "
              f"({result['seconds']} s, {args.jobs} jobs, clang {buildcfg.COMPILER}, syntax only)")
    if args.json:
        args.json.parent.mkdir(parents=True, exist_ok=True)
        args.json.write_text(json.dumps(result, indent=1, sort_keys=True), encoding="utf-8")
    if args.summary:
        with open(args.summary, "a", encoding="utf-8", newline="\n") as fh:
            fh.write(summary_markdown(result))
    return 0


# ---- index: the rows as one table, and a table of the old form carried into the row files --------------------

VIEW = OUT / "INDEX.csv"


def legacy_rows(text: str, where: str) -> list[dict]:
    try:
        return drafts_index.parse_table(text, where)
    except drafts_index.Malformed as e:
        raise SystemExit(f"drafts: {e}") from None


def cmd_index(args) -> int:
    if args.base and not args.import_:
        raise SystemExit("drafts: --base goes with --import")
    if not args.import_:
        rows = read_index()
        out = args.out or VIEW
        out.parent.mkdir(parents=True, exist_ok=True)
        out.write_text(drafts_index.table_text(rows), encoding="utf-8", newline="\n")
        print(f"drafts: {len(rows)} rows written to {out.as_posix()} (a view: drafts/index/ holds the rows)")
        return 0
    mine = legacy_rows(args.import_.read_text(encoding="utf-8"), args.import_.as_posix())
    base = None
    if args.base:
        r = subprocess.run(["git", "show", f"{args.base}:{drafts_index.LEGACY}"], cwd=ROOT, capture_output=True,
                           text=True, encoding="utf-8")
        if r.returncode:
            raise SystemExit(f"drafts: git show {args.base}:{drafts_index.LEGACY} failed: "
                             f"{r.stderr.strip()[-300:]}")
        base = legacy_rows(r.stdout, f"{args.base}:{drafts_index.LEGACY}")
    put, removed = drafts_index.legacy_changes(mine, base)
    current = read_index()
    both = drafts_index.legacy_conflicts(put, removed, base, current) if base is not None else []
    if both:
        # as tools/table_merge.py conflicts on a row both sides changed: never one side's row over the other's
        for line in both:
            print(f"CONFLICT  {line}")
        raise SystemExit(
            f"drafts: {len(both)} row{'s' if len(both) > 1 else ''} of {args.import_.as_posix()} changed on main too "
            f"since {args.base} (above); nothing was written. In {args.import_.as_posix()}, make each such row "
            "main's (drafts/index/<address>.csv as it is now, or no row where main removed it), run this again, and "
            "then make the branch's own change to that row in its file under drafts/index/ (or with tools/drafts.py "
            "grade --write)")
    rows = {drafts_index.file_name(r["address"]): r for r in current}
    for r in put:
        rows[drafts_index.file_name(r["address"])] = r
    gone = [a for a in removed if rows.pop(drafts_index.file_name(a), None) is not None]
    changed = drafts_index.write(list(rows.values()), INDEX) if (put or gone) else 0
    print(f"drafts: {len(put)} rows of {args.import_.as_posix()} written into drafts/index/"
          + (f" (what it changes against {args.base})" if args.base else "")
          + f", {len(gone)} removed; {changed} files changed. Next: git add drafts/index, and git rm "
          f"{drafts_index.LEGACY} while git still tracks it")
    return 0


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--version", help="the dump's version (every command but absorb)")
    ap.add_argument("--compile-timeout", type=float, default=limited.COMPILE_TIMEOUT,
                    help="seconds one compile may take before its process tree is killed and the draft counts as "
                         f"not building (default {limited.COMPILE_TIMEOUT:g}; tools/dread/limited.py)")
    ap.add_argument("--compile-memory", type=int, default=limited.COMPILE_MEMORY, metavar="MIB",
                    help="MiB each process of one compile may take before the draft counts as not building "
                         f"(default {limited.COMPILE_MEMORY}; 0: no limit; tools/dread/limited.py)")
    sub = ap.add_subparsers(dest="command", required=True)
    a = sub.add_parser("add", help="file a source as the draft of one function")
    a.add_argument("file", type=Path)
    a.add_argument("address", help="the function's address (hex)")
    a.add_argument("--from", dest="tag", required=True, help="the run or piece of work it comes from")
    a.add_argument("--note", default="", help="what holds it back, in a few words")
    a.add_argument("--replace", action="store_true", help="in place of the draft the function has")
    a.add_argument("--remove", action="store_true", help="delete FILE once it is filed")
    g = sub.add_parser("grade", help="what separates each draft from the original now")
    g.add_argument("files", nargs="*", type=Path)
    g.add_argument("--from", dest="tag", help="only the rows of this run")
    g.add_argument("--write", action="store_true", help="record the grades in the drafts' rows (drafts/index/)")
    g.add_argument("--jobs", type=int, default=8)
    p = sub.add_parser("promote", help="move drafts that match or are verified equivalent to src/")
    p.add_argument("files", nargs="+", type=Path)
    p.add_argument("--write", action="store_true", help="keep the moves and write the reasons of the held ones")
    p.add_argument("--verdicts", type=Path, nargs="+", metavar="JSON",
                   help="take the verdicts from these tools/equiv_test.py --json files instead of running it; a "
                        "verdict counts only when its digest is of the code the draft compiles to now")
    p.add_argument("--functional", action="store_true",
                   help="also move functions of any difference that tools/equiv_test.py --any-kind says behave")
    p.add_argument("--jobs", type=int, default=8, help="compiles at once when the drafts are first graded")
    b = sub.add_parser("absorb", help="retire drafts whose function another source of src/ now defines (no dump)")
    b.add_argument("files", nargs="+", type=Path, help="the drafts (their files under drafts/)")
    b.add_argument("--into", type=Path, required=True, help="the source of src/ that defines their functions now")
    b.add_argument("--write", action="store_true", help="delete the drafts and their rows (default: say what would go)")
    c = sub.add_parser("build-check", help="which drafts do not compile, and with --base which a branch breaks (no dump)")
    c.add_argument("--base", metavar="REF", help="also compile REF's drafts and say which this tree breaks and repairs")
    c.add_argument("--full-base", action="store_true",
                   help="compile every draft at the base, not only those that fail here or read a file the branch "
                        "changes")
    c.add_argument("--jobs", type=int, default=os.cpu_count() or 4)
    c.add_argument("--json", type=Path, metavar="OUT", help="write the result (every draft's first error) here")
    c.add_argument("--summary", metavar="FILE", help="append the report as Markdown (CI: $GITHUB_STEP_SUMMARY)")
    x = sub.add_parser("index", help="the rows as one table (a view, never tracked), or a table of the old form "
                                     "carried into drafts/index/ (no dump)")
    x.add_argument("--out", type=Path, help=f"where the view goes (default {VIEW.relative_to(ROOT).as_posix()})")
    x.add_argument("--import", dest="import_", type=Path, metavar="FILE",
                   help="write the rows of this table of the old one-file form (drafts/INDEX.csv) into drafts/index/")
    x.add_argument("--base", metavar="REF",
                   help="with --import: only what FILE changes against REF's drafts/INDEX.csv (a merge base); a row "
                        "main changed too since REF stops it, naming the rows, and nothing is written")
    args = ap.parse_args()
    _state["compile_timeout"] = args.compile_timeout
    _state["compile_memory"] = args.compile_memory
    os.chdir(ROOT)
    if args.command == "index":
        return cmd_index(args)
    if args.command in ("absorb", "build-check"):
        sys.path.insert(0, str(ROOT / "tools"))
        return cmd_absorb(args) if args.command == "absorb" else cmd_build_check(args)
    if not args.version:
        ap.error("--version is needed for " + args.command)
    init(args.version)
    return {"add": cmd_add, "grade": cmd_grade, "promote": cmd_promote}[args.command](args)


if __name__ == "__main__":
    sys.exit(main())
