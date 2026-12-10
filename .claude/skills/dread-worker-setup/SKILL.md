---
name: dread-worker-setup
description: Use when starting any delegated job in var-flotsam/dread-decomp that edits the repository or opens a pull request (a matching batch step, a tool change, a family read, a layout batch), before the first edit, and again before pushing.
user-invocable: false
---

# Worker setup and gates

The standing rules every worker job in dread-decomp follows, so a brief need not repeat them. CLAUDE.md's hard
rules apply on top; where your brief says otherwise, the brief wins, except on a hard rule. Command usage is in
`docs/commands.md` (generated from each tool's docstring): check flags there, not from memory.

`PY` is the main checkout's venv python: `<main checkout>/.venv/Scripts/python`.

## 1. Your worktree

Work in a worktree of your own, in a sibling folder of the main checkout (`<repos>/dread-wt-<topic>`), never
under `.claude/` (tools that resolve paths from their own location misbehave there) and never in the main
checkout or another session's worktree.

```sh
git -C <main checkout> fetch origin
git -C <main checkout> worktree add <repos>/dread-wt-<topic> -b claude/<topic> origin/main
cd <repos>/dread-wt-<topic>
git submodule update --init
cmd //c "mklink /J orig <main checkout>\orig"     # Windows path form; only if the job needs the dump
cmd //c "mklink /J build <main checkout>\build"   # only if the job runs check.py, trymatch or a draw
```

- Junctions only: Git Bash's `ln -s` copies the folder (12.6 GB). (`tools/worktree_setup.py` is another layout,
  linking `orig`, `.venv` and `build/ghidra_export` and copying `build/recon`; use it only when the brief says.)
- With `build` a junction, `build/` is the main checkout's: **never run a script that lives under `build/`**. It
  finds the repository root from its own path and so reads and writes the main checkout. Run only tracked tools.
- At the end, if the brief says to remove the worktree: `cmd //c "rmdir orig"` and `cmd //c "rmdir build"` first
  (they remove the link, not the target), then `git worktree remove <path>`. Never a recursive delete.

## 2. Editing

- Tracked files change only through the Edit and Write tools: no `sed -i`, no `>` or `>>` redirects, no
  heredocs into tracked files, no scripts that rewrite them. Tools whose job is to write tracked output
  (`check.py --update`, `rename.py`, `family_read.py record`, a generator through `verify.py`) are the exception.
- No home path in a tracked file: write `<main checkout>`, `<repos>`, `%USERPROFILE%` or `$HOME`
  (`tools/policy_check.py` rejects a path with a user name; a PostToolUse hook warns at the edit).
- No game data, assembly listing, disassembly or decompiler output in a tracked file, a commit message or a pull
  request body. Describe a difference in words (the `KIND` line, the registers, the callee by address).

## 3. check.py and generators

- `check.py` holds a lock on `build/check/<version>/` that every worktree with a `build` junction shares: one
  run at a time. Run `PY tools/check.py --version 2.1.0 --update --wait 120`, and commit the
  `data/functions/` rows it changes whenever what matches changes. No `REGRESSION`, `DUPLICATE` or hand-written
  `RELOC` line.
- Never pass `--raise-reloc-ceiling`: raising a ceiling is the coordinator's step, never a worker's. Report the
  `RELOC` line instead.
- Generators run only through `PY tools/verify.py --version 2.1.0 --regen <generator>`, one at a time across
  every worktree, and only when the brief names the generator. Never hand-edit a generated file.

## 4. Gates before pushing

Run each from the worktree root against `origin/main` (fetch it first); each must pass or the report must say
why not. Flags per `docs/commands.md`. The policy job's gates (`.github/workflows/policy.yml`):

```sh
PY tools/policy_check.py
PY tools/policy_check.py --base origin/main
PY tools/policy_check.py --commits origin/main..HEAD
PY tools/decl_check.py --strict --base origin/main
PY tools/struct_check.py --base origin/main
PY tools/fakematch.py --ratchet --base origin/main
PY tools/lost_matches.py --base origin/main
PY tools/fnlist_check.py --base origin/main
PY tools/ceiling_check.py --base origin/main
PY tools/family_read.py check
PY tools/rename.py --check
PY tools/rename_global.py --check
PY tools/documented_unknowns.py --check
PY tools/gen_commands.py --check
PY tools/gen_classes.py --check
```

What the compile job (`.github/workflows/build.yml`) also runs: the tool tests
(`PY -m unittest discover -s tools/tests -t .`), `PY tools/fakematch.py --unset --strict`,
`PY tools/drafts.py build-check --base origin/main`, `PY tools/check.py --compile-only`, and separately the port
sweep, `PY tools/port_sweep.py --version 2.1.0` (every source compiled for x86-64 Linux; run it when the change
touches `src/` or `include/`).

Plus `check.py` (section 3) when the change touches `src/`, `include/`, `lib/`, `data/functions/` or a tool
check.py loads. A verifier file (`tools/batch/lean/verifiers.py` lists them) never goes in the same pull request
as `src/` or `drafts/` unless the brief gives a `Verifier-Change:` reason (CONTRIBUTING.md).

## 5. Commit, push, pull request

- Commit messages say what changed, with no phase prefix, and end with the attribution line the coordinator's
  brief gives (the repository states none of its own; do not invent one). A pull request body ends the same way
  with the brief's line.
- Push only your `claude/<topic>` branch: `git push -u origin claude/<topic>`.
- Write the body to a new file under `build/<job>/` (Write tool; `build/` is gitignored) with the template's
  headings (`.github/pull_request_template.md`: What this changes, Progress, Checklist). "What this changes" is the
  journal entry: what matched, what did not and why, anything reusable. Then
  `gh pr create --base main --title "<what changed>" --body-file build/<job>/pr.md`.
- Leave `docs/JOURNAL.md`, `docs/HANDOFF.md` and `data/tu_status.csv` alone: the merging session updates them.
- Never merge (the coordinator does), never force-push, never `--no-verify`, never `--admin`. If a hook or a
  check refuses, fix what it reports or stop and say so.

## 6. Report

Reply with: the pull request's number and head commit (or why there is none); the files changed; each gate and
its result (and any you could not run, with why); what matched, what did not and why; anything you left for the
coordinator (a `RELOC` ceiling, a generator rerun, a removed worktree or not).
