#!/usr/bin/env python3
"""One-command gate: regenerate, check, report progress and the content rules, in a few lines.

Runs, in order:
  1. the generators named with --regen, in the order CLAUDE.md lists them
     (gen_class_getters, gen_fields, gen_classes, gen_reflection, gen_types, gen_statics, gen_clones,
     gen_tables, gen_lift; gen_class_getters writes include/base/reflection/UnkClassGetters.h from
     data/functions/ alone; gen_fields writes data/reflection_fields.csv, which gen_classes reads;
     gen_classes writes include/reflected/, which gen_reflection reads, and without --regen
     gen_classes `gen_classes.py --check` (after gen_fields, when that runs) fails the gate when those
     headers are stale);
     without gen_lift, `gen_lift.py --prune` instead (seconds), which
     drops lifted copies of functions that other sources now define. gen_types brings the rest of
     its chain: gen_functions_csv (its named forms' names into data/functions/), gen_types again
     (the named forms are compared through those names) and gen_clones (the clones of slots that
     now have names drop out);
  2. tools/check.py --update (build src/, write O/m/M/W into data/functions/);
  3. tools/progress.py;
  4. the tools/policy_check.py rules, on tracked and untracked (not ignored) files;
  5. tools/decl_check.py in report mode: how many fn_/g_unk_ symbols the hand-written sources
     declare in more than one file or with conflicting signatures (informational: the counts never
     fail this gate; CI fails a pull request on a new conflict with `decl_check.py --conflicts --base`
     and reports new copies; the tool exiting non-zero does);
  6. tools/name_check.py --strict: every name that is not an address points to one address of the
     original in all the matching functions that use it.

Prints PASS/FAIL per step, the O count before -> after, regressions (count and up to 5
addresses), game-code progress and, on failure, the next action. Exit status 0 only if every
step passes, no function that was O is lost and no function is defined in two files. A step
passes only when its tool exits 0: check.py's lines (BUILD FAILED, REGRESSION, DUPLICATE, EQUIV,
UNCHECKED) name why it failed, and a failing exit that none of them explains fails too. check.py's
warnings (REFS, EQUIV-STALE, EQUIV-DEMOTE; since 2026-12-15) fail nothing and print as NOTE lines by
address: a row --update wrote `stale` changed data/equivalence.csv, and the NOTE says to commit it.

"Before" is the set of O functions from the last passing run, kept in
build/verify/<version>/baseline.txt; the first run builds it with tools/check.py (no --update)
before anything else. A function counts as a regression when it was O there and is not O now
(it no longer matches, or nothing in src/ defines it any more).

verify.py holds check.py's lock (build/check/<version>/check.lock, or under DREAD_CHECK_CACHE as check.py's;
tools/dread/runlock.py) for its whole run, so
no other check.py or verify.py, from this checkout or one sharing build/, runs between its steps; the check.py it
starts runs under that lock. --wait is how long to wait for another run that holds it (minutes, default 30).

Usage: python tools/verify.py --version 2.1.0 [--regen gen_statics,gen_clones] [--wait 30]
"""

from __future__ import annotations

import argparse
import json
import os
import re
import subprocess
import sys
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import policy_check  # noqa: E402
import changed_paths  # noqa: E402  (unquoted file lists)
from dread import runlock  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
GENERATORS = ["gen_class_getters", "gen_fields", "gen_classes", "gen_reflection", "gen_types", "gen_statics",
              "gen_clones", "gen_tables", "gen_lift"]
STATUS_LINE = re.compile(r"^([OmMW])  (0x[0-9a-f]+)  ")
SUMMARY_LINE = re.compile(r"^\d+ functions in src/: (.*)$")
PROGRESS_LINE = re.compile(r"^matching \(O\): (\d+) functions, ([\d.]+)% of code")
# The other kinds of line check.py fails on, beside BUILD FAILED, REGRESSION and DUPLICATE: (what one is, what to do).
# check.py's exit status decides whether it failed; these only name why. A failing exit with none of the lines
# known here fails too, so a kind check.py learns later needs no change in this file to stop the gate.
CHECK_KINDS = {
    "EQUIV": ("rows of data/equivalence.csv that still say `pass` or carry an older digest format",
              "restamp them (`python tools/equiv_test.py --version <ver> --restamp --write`), judge those functions "
              "again (`python tools/equiv_test.py --version <ver> <file.cpp> --write`) or take their rows out of "
              "data/equivalence.csv"),
    "UNCHECKED": ("references check.py cannot check, above their ceiling",
                  "see the UNCHECKED lines of `python tools/check.py --version <ver>`"),
}


def run(*args: str) -> tuple[int, list[str], float]:
    start = time.time()
    r = subprocess.run([sys.executable, *args], cwd=ROOT, capture_output=True, text=True,
                       encoding="utf-8", errors="replace")
    return r.returncode, (r.stdout + r.stderr).splitlines(), time.time() - start


def check(version: str, update: bool) -> tuple[int, set[str], list[str], str, list[str]]:
    """Run check.py: (exit code, O addresses, BUILD FAILED sources, summary, all lines)."""
    # --all: the O addresses are read from the status lines, which check.py otherwise leaves out for matches
    rc, lines, _ = run("tools/check.py", "--version", version, "--all", *(["--update"] if update else []))
    o = {m.group(2) for m in map(STATUS_LINE.match, lines) if m and m.group(1) == "O"}
    failed = [ln.split(" ", 2)[2] for ln in lines if ln.startswith("BUILD FAILED ")]
    summary = next((m.group(1) for m in map(SUMMARY_LINE.match, lines) if m), "")
    return rc, o, failed, summary, lines


def short(text: str, width: int = 100) -> str:
    return text if len(text) <= width else text[:width - 3] + "..."


def check_kinds(lines: list[str]) -> dict[str, list[str]]:
    """check.py's EQUIV and UNCHECKED lines, by kind: the field after the kind (an address or a scope)."""
    found: dict[str, list[str]] = {}
    for ln in lines:
        kind, _, rest = ln.partition(" ")
        if kind in CHECK_KINDS:
            found.setdefault(kind, []).append(rest.split()[0] if rest.split() else "?")
    return found


def first_fields(lines: list[str], kind: str) -> list[str]:
    """The field after `kind` (an address) of each of its lines, once each, in order."""
    out: list[str] = []
    for ln in lines:
        f = ln.split()
        if len(f) > 1 and f[0] == kind and f[1] not in out:
            out.append(f[1])
    return out


def warning_notes(lines: list[str], version: str) -> list[str]:
    """NOTE lines for check.py's warnings, which no longer fail it (since 2026-12-15) and so would pass unseen: the
    rows --update wrote `stale` (EQUIV-DEMOTE ... written `stale`), which changed data/equivalence.csv; the
    REFS and EQUIV-STALE lines, by address."""
    notes = []
    demoted = first_fields([ln for ln in lines if ln.rstrip().endswith("written `stale`")], "EQUIV-DEMOTE")
    if demoted:
        notes.append(f"NOTE demoted: {len(demoted)} rows of data/equivalence.csv written `stale` (their code changed "
                     f"since it was judged; no figure counts them as done): {' '.join(demoted[:5])}"
                     + (f" and {len(demoted) - 5} more" if len(demoted) > 5 else "")
                     + ". data/equivalence.csv changed: commit it with the change; `python tools/equiv_test.py "
                     f"--version {version} --write <file.cpp>` judges one again")
    refs = first_fields(lines, "REFS")
    if refs:
        notes.append(f"NOTE references to check (REFS, a warning): {len(refs)} functions: {' '.join(refs[:5])}"
                     + (f" and {len(refs) - 5} more" if len(refs) > 5 else "")
                     + f"; `python tools/ref_check.py --version {version} <file.cpp>` shows each")
    stale = first_fields(lines, "EQUIV-STALE")
    if stale:
        notes.append(f"NOTE EQUIV-STALE (a warning): {len(stale)} verdict rows or functional marks do not describe "
                     f"the tree: {' '.join(stale[:5])}" + (f" and {len(stale) - 5} more" if len(stale) > 5 else ""))
    return notes


def policy_files() -> list[str]:
    """Tracked and untracked (not ignored) files: what the policy rules read. Both unquoted (policy_check.tracked,
    changed_paths.untracked), so an untracked non-ASCII name is checked as itself, not as git's quoted form."""
    return sorted(set(policy_check.tracked(None)) | set(changed_paths.untracked(ROOT)))


def check_cache_dir(version: str) -> Path:
    """The folder whose lock check.py takes (check.cache_dir): build/check/<version>, or
    <DREAD_CHECK_CACHE>/<version>, so that this run's lock guards the cache its check.py uses."""
    other = os.environ.get("DREAD_CHECK_CACHE")
    return ROOT / other / version if other else ROOT / "build" / "check" / version


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--version", required=True)
    ap.add_argument("--regen", default="", help="comma-separated generators to rerun first: " + ", ".join(GENERATORS))
    ap.add_argument("--wait", type=float, default=30, metavar="MINUTES",
                    help="how long to wait for another run that holds build/check/<version>/ (default 30)")
    args = ap.parse_args()
    try:
        with runlock.RunLock(check_cache_dir(args.version), "verify.py", wait=max(0.0, args.wait) * 60,
                             worktree=ROOT):
            return run_steps(args)
    except runlock.Busy as e:
        print(f"FAIL {e}")
        return runlock.EXIT_BUSY


def stopped(rc: int, lines: list[str]) -> str | None:
    """Why check.py ended without a result (an exception, or it gave up waiting for the lock), None when it ran
    to the end: its statuses are then the tree's, not a fragment of them to count as lost."""
    if rc != runlock.EXIT_BUSY and not any(ln.startswith("Traceback (most recent call last)") for ln in lines):
        return None
    return f"check.py stopped before its summary (exit {rc}): {short(lines[-1] if lines else '(no output)')}"


def run_steps(args: argparse.Namespace) -> int:
    v = args.version
    wanted = {g.strip().removesuffix(".py") for g in args.regen.split(",") if g.strip()}
    unknown = wanted - set(GENERATORS)
    if unknown:
        print(f"FAIL --regen: unknown {', '.join(sorted(unknown))} (choose from {', '.join(GENERATORS)})")
        return 2

    ok = True
    nexts: list[str] = []
    base_file = ROOT / "build" / "verify" / v / "baseline.txt"
    if base_file.is_file():
        baseline = set(base_file.read_text(encoding="utf-8").split())
    else:
        rc, baseline, failed, summary, lines = check(v, update=False)
        why = stopped(rc, lines)
        if why:
            print(f"FAIL baseline: {why}")
            print(f"NEXT: run `python tools/check.py --version {v}` alone and read the end of its output")
            return 1
        if failed:
            print(f"FAIL baseline: {len(failed)} sources do not build before any regeneration: {', '.join(failed[:3])}")
            print("NEXT: fix the build first: python tools/check.py --version " + v + " | grep -A5 'BUILD FAILED'")
            return 1
        print(f"NOTE baseline: none saved; built one from the current tree (O {len(baseline)})")
        if rc != 0:
            # The O set is whole (check.py ran to its summary); whatever made it exit non-zero is still there when
            # step 2 runs it again, and fails the gate there.
            kinds = ", ".join(f"{k} {len(a)}" for k, a in check_kinds(lines).items()) or "no EQUIV or UNCHECKED"
            print(f"NOTE baseline: check.py exited {rc} ({kinds}); the check.py --update step below decides")

    if "gen_types" in wanted:
        wanted.add("gen_clones")
    steps = []
    for g in GENERATORS:
        if g in wanted:
            steps.append((g, ["--version", v]))
            if g == "gen_types":
                steps += [("gen_functions_csv", ["--version", v]), ("gen_types", ["--version", v])]
    if "gen_classes" not in wanted:
        # after gen_fields, when it runs: the headers are checked against the members it writes
        after = [i + 1 for i, (g, _a) in enumerate(steps) if g == "gen_fields"]
        steps.insert(after[0] if after else 0, ("gen_classes", ["--check"]))
    if "gen_lift" not in wanted:
        steps.append(("gen_lift", ["--prune"]))
    for g, gargs in steps:
        rc, lines, secs = run(f"tools/{g}.py", *gargs)
        last = lines[-1] if lines else ""
        if rc == 0:
            print(f"PASS {g} ({secs:.0f} s): {short(last)}")
        else:
            ok = False
            print(f"FAIL {g} (exit {rc}): {short(last)}")
            nexts.append(f"run `python tools/{g}.py --version {v}` alone and read the end of its error")
            break  # later steps would run on a half-regenerated tree

    if ok:
        rc, current, failed, summary, lines = check(v, update=True)
        # "REGRESSION (was O)", or "REGRESSION (was O, no source defines it: ...)" for a lost definition
        flagged = {ln.split()[1] for ln in lines if "REGRESSION (was O" in ln}
        why = stopped(rc, lines)
        lost = [] if why else sorted((baseline - current) | flagged)
        if why:
            ok = False
            print(f"FAIL check.py --update: {why}")
            nexts.append(f"run `python tools/check.py --version {v} --update` alone and read the end of its output")
        elif failed:
            ok = False
            print(f"FAIL check.py --update: {len(failed)} sources do not build: {', '.join(failed[:3])}")
            nexts.append(f"fix the build error: python tools/check.py --version {v} | grep -A5 'BUILD FAILED'")
        else:
            print(f"{'PASS' if not lost else 'FAIL'} check.py --update: O {len(baseline)} -> {len(current)} "
                  f"({len(current) - len(baseline):+d}); {summary}")
        if lost:
            ok = False
            print(f"FAIL regressions: {len(lost)} functions no longer O: {' '.join(lost[:5])}")
            nexts.append("undo the change that lost them (git diff; git checkout -- data/functions), or diff one with "
                         f"`python tools/trymatch.py --version {v} <file.cpp> -v`. If main removed them on purpose, "
                         f"delete {base_file.relative_to(ROOT).as_posix()} and rerun")
        elif not failed and not why:
            print("PASS regressions: 0")
        dups = [ln.split()[1] for ln in lines if ln.startswith("DUPLICATE ")]
        if dups:
            ok = False
            print(f"FAIL duplicates: {len(dups)} functions defined in two files: {' '.join(dups[:5])}")
            nexts.append(f"see the DUPLICATE lines of `python tools/check.py --version {v}`; rerun the generator "
                         "that should drop its copy, or remove the hand-written one")
        # The exit status is the contract: any failure the lines above did not already report fails here.
        if rc != 0 and not why:
            other = check_kinds(lines)
            for kind, keys in other.items():
                ok = False
                what, todo = CHECK_KINDS[kind]
                print(f"FAIL {kind}: {len(keys)} {what}: {' '.join(keys[:5])}")
                nexts.append(todo.replace("<ver>", v))
            if not (failed or lost or dups or other):
                ok = False
                print(f"FAIL check.py --update (exit {rc}) with no line saying why: "
                      f"{short(lines[-1] if lines else '(no output)')}")
                nexts.append(f"run `python tools/check.py --version {v} --update` alone and read the end of its output")
        for note in warning_notes(lines, v):
            print(note)

    rc, lines, _ = run("tools/progress.py", "--status", "--no-headline")
    m = next((m for m in map(PROGRESS_LINE.match, lines) if m), None)
    if rc == 0 and m:
        print(f"PASS progress: {m.group(2)}% of game code matching (O {m.group(1)} in data/functions/)")
    else:
        ok = False
        print(f"FAIL progress.py (exit {rc})")
        nexts.append("run `python tools/progress.py` and read its error")

    files = policy_files()
    bad = [(f, p) for f in files for p in policy_check.problems(f)]
    if bad:
        ok = False
        print(f"FAIL policy: {len(bad)} problems, first: {bad[0][0]}: {bad[0][1]}")
        nexts.append("fix or delete the files `python tools/policy_check.py` names (never commit them)")
    else:
        print(f"PASS policy: {len(files)} files, 0 problems")

    # Informational: declaration consistency of the hand-written sources. Its counts never fail this gate;
    # CI fails a pull request on a new conflict with `tools/decl_check.py --conflicts --base <ref>` and reports new
    # copies (the owner's decision 5, 2026-12-15). Without --base,
    # `decl_check.py --json` exits 0 whatever it counts, so a failing exit is the tool itself failing, and fails.
    rc, lines, _ = run("tools/decl_check.py", "--json")
    if rc != 0:
        ok = False
        print(f"FAIL decl_check.py (exit {rc}): {short(lines[-1] if lines else '(no output)')}")
        nexts.append("run `python tools/decl_check.py` and read its error")
    else:
        try:
            d = json.loads("\n".join(lines))
            print(f"PASS decl_check (info): {d['declared']} fn_/g_unk_ symbols declared in {d['files']} hand-written "
                  f"files, {d['multi_file']} in more than one file ({d['extra_files']} extra copies), "
                  f"{d['conflicting']} with conflicting signatures ({d['extra_signatures']} extra), "
                  f"{d['header_redeclared']} declared in include/ and again in src/ (a new conflict fails "
                  "`decl_check.py --conflicts --base <ref>`)")
        except (ValueError, KeyError):
            print(f"NOTE decl_check: no counts (exit {rc}): {short(lines[-1] if lines else '')}")

    rc, lines, _ = run("tools/name_check.py", "--version", v, "--strict")
    summary = next((ln for ln in lines if ln.startswith("name_check:")), lines[-1] if lines else "")
    if rc == 0:
        print(f"PASS {short(summary)}")
    else:
        ok = False
        print(f"FAIL {short(summary)}")
        nexts.append("`python tools/name_check.py --version <ver>` lists each name and where its references point")

    if ok:
        base_file.parent.mkdir(parents=True, exist_ok=True)
        base_file.write_text("\n".join(sorted(current)) + "\n", encoding="utf-8")
        print("RESULT: PASS")
        return 0
    print("RESULT: FAIL")
    print("NEXT: " + nexts[0] if nexts else "NEXT: read the FAIL lines above")
    return 1


if __name__ == "__main__":
    runlock.contain_children()   # its check.py and that one's compilers die with it (Windows), as check.py's do
    sys.exit(main())
