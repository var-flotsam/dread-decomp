---
name: dread-worker-setup
description: Use when starting any delegated job in var-flotsam/dread-decomp that edits the repository or opens a pull request (a matching batch step, a tool change, a family read, a layout batch), before the first edit, and again before pushing.
user-invocable: false
---

# Worker setup and gates

The standing rules every worker job in dread-decomp follows, so a brief need not repeat them. CLAUDE.md's hard
rules apply on top; where your brief says otherwise, the brief wins, except on a hard rule. Command usage is in each
tool's docstring (`--help`; `PY tools/gen_commands.py` writes them all into `docs/commands.md`, which is no longer
tracked): check flags there, not from memory.

`PY` below stands for the main checkout's venv python, `<main checkout>/.venv/Scripts/python`: it is a name for
this document only. In a command, type the path itself, never a `PY=` variable.

## Commands that never wait for approval

There is no command guard any more: the owner deleted `tools/hooks/bash_guard.py`, its older reader and the
home-path edit hook on 2026-12-15 (#1270), and `tools/hooks/` holds only the git hooks `pre-commit` and
`pre-push`. A command now meets `.claude/settings.json` (a user-level or `.claude/settings.local.json` rule
overrides it) and the session's permission mode. In a mode that asks, a command no rule allows waits for the
owner, and an unattended session stops there.

- **Refused in every mode**, by the `deny` list (Bash and PowerShell alike): `--no-verify` and `commit -n`, a
  forced push (`--force`, `-f`, a `+` refspec), a push to a `:main` refspec, `--mirror` or the archive remote,
  `--admin`, `gh repo delete`, `git reset --hard` and `git clean`. A rule such as `git *--no-verify*` matches
  anywhere in the command, a message typed inline included: write commit messages and pull request bodies with
  Write under `build/<job>/`, pass `git commit -F <file>` and `--body-file <file>`, and describe a refused
  command in other words.
- **Run without asking**, by the `allow` list: read-only git and gh commands, a push of a `claude/*` branch,
  `gh pr create` and `gh pr edit`, and the everyday tools by their path (`.venv/Scripts/python tools/check.py ...`
  and others). A rule matches the command as typed, so text built at run time matches none: type the literal
  branch, number and sha (`git push -u origin claude/<topic>`, never `"$B"`; read a value with a read-only
  command first, then type it), and the interpreter's path as the command word, never a `$PY` variable.
- **Anything else** asks or not by the mode, so keep it plain: one literal command per step, not a shell loop
  running commands; a script written with Write in the session's scratchpad (never under a junctioned `build/`,
  section 1) and run by its literal path, not `python -c`, `python - <<EOF` or `node -e`; the Grep and Glob tools
  for searching; a long command in the background, then its completion notification, not a `sleep` or `until`
  loop.

When a command is refused or waits for approval, do not retry another spelling to get around it: rewrite it in a
literal form, or stop and report.

## 1. Your worktree

Work in a worktree of your own, in a sibling folder of the main checkout (`<repos>/dread-wt-<topic>`), never
under `.claude/` (tools that resolve paths from their own location misbehave there) and never in the main
checkout or another session's worktree. `git -C <main checkout> fetch origin` first, then one of two layouts:

- **A lean run** (`tools/batch/lean/`): from the main checkout,
  `PY tools/worktree_setup.py <repos>/dread-wt-<topic> --new claude/<topic> --oracle` (`COORDINATOR.md`, "Setup").
  It links `orig`, `.venv` and `build/ghidra_export`, copies `build/recon` and the oracle's caches, and grades one
  known match as proof. The worktree's `build/` is its own: a lean run never has a junctioned `build/`, because
  `drafts.py` and the kit resolve paths through it.
- **Any other job**: links made by hand, so that `check.py` shares the main checkout's warm cache:

```sh
git -C <main checkout> worktree add <repos>/dread-wt-<topic> -b claude/<topic> origin/main
cd <repos>/dread-wt-<topic>
git submodule update --init
cmd //c "mklink /J orig <main checkout>\orig"     # Windows path form; only if the job needs the dump
cmd //c "mklink /J build <main checkout>\build"   # only if the job runs check.py, trymatch or a draw
```

- Junctions only: Git Bash's `ln -s` copies the folder (12.6 GB).
- With `build` a junction, `build/` is the main checkout's: **never run a script that lives under `build/`**. It
  finds the repository root from its own path and so reads and writes the main checkout. Run only tracked tools.
- At the end, if the brief says to remove the worktree (the coordinator removes it once its pull request has
  merged): from the main checkout, `PY tools/worktree_setup.py <repos>/dread-wt-<topic> --remove`. It refuses a
  worktree with changes, unlinks every junction without following it, then removes the worktree; the branch
  stays. Never a recursive delete.

## 2. Editing

- Tracked files change only through the Edit and Write tools: no `sed -i`, no `>` or `>>` redirects, no
  heredocs into tracked files, no scripts that rewrite them. Tools whose job is to write tracked output
  (`check.py --update`, `rename.py`, `family_read.py record`, a generator through `verify.py`) are the exception.
- No home path in a tracked file: write `<main checkout>`, `<repos>`, `%USERPROFILE%` or `$HOME`
  (`tools/policy_check.py` rejects a path with a user name: CI's policy job, and the pre-push hook on every commit
  pushed; no hook warns at the edit since #1270).
- No game data, assembly listing, disassembly or decompiler output in a tracked file, a commit message or a pull
  request body. Describe a difference in words (the `KIND` line, the registers, the callee by address).

## 3. check.py and generators

- `check.py` holds a lock on `build/check/<version>/` that every worktree with a `build` junction shares: one
  run at a time. Run `PY tools/check.py --version 2.1.0 --update --wait 120`, and commit the
  `data/functions/` rows it changes whenever what matches changes. No `REGRESSION`, `DUPLICATE`, `EQUIV` (a row
  that still says `pass`, or an older digest format) or hand-written `RELOC` line. `REFS`, `EQUIV-STALE` and
  `EQUIV-DEMOTE` are warnings since #1275. When code under a verdict row changed, `--update` writes the row `stale`
  (the `EQUIV-DEMOTE` line): commit `data/equivalence.csv` with it, since the self-hosted check fails a branch that
  does not.
- Never pass `--raise-reloc-ceiling`: raising a ceiling is the coordinator's step, never a worker's. Report the
  `RELOC` line instead.
- Generators run only through `PY tools/verify.py --version 2.1.0 --regen <generator>`, one at a time across
  every worktree. Never hand-edit a generated file.

## 4. Before pushing

CI runs every gate on the pushed commit, so locally you run only what a failure there would cost most to learn
late (friction audit, package 7, 2026-12-15), from the worktree root after `git fetch origin`:

- `check.py` (section 3) when the change touches `src/`, `include/`, `lib/`, `data/functions/` or a tool check.py
  loads; for a few sources, `PY tools/trymatch.py --version 2.1.0 <file>` on each is enough.
- While CI fails on them, when the change touches `src/` or `include/`:
  `PY tools/decl_check.py --conflicts --base origin/main` (a new conflicting declaration fails; an identical copy is
  only reported, the owner's decision 5 of 2026-12-15, #1274; `--strict` names every symbol on each line and fails
  on nothing more) and `PY tools/struct_check.py --base origin/main`.
- A tool change: the tests of the modules it touches (`PY -m unittest tools.tests.test_<module>`), or the whole
  suite, `PY -m unittest discover -s tools/tests -t .`.
- What the brief adds. The pre-push hook runs the content policy by itself.

Then commit, push and open the pull request (section 5), and read CI's result on its head with `gh pr checks <n>`:
fix what fails. What CI runs, by job:

- `policy` (`.github/workflows/policy.yml`), on a pull request: `policy_check.py` (the tree, `--base`,
  `--commits`), `decl_check.py --conflicts --base`, `struct_check.py --base`, `source_debt.py --base --enforce`,
  `lost_matches.py --base`, `fnlist_check.py --base`, `ceiling_check.py --base`, `family_read.py check --base`,
  `rename.py --check`, `rename_global.py --check`. On a push to main, the nightly run and a manual run only:
  `documented_unknowns.py --check` and `gen_vtable_addresses.py --check-form`; on the nightly and manual runs,
  `gen_classes.py --check` as a warning.
- `compile` (`.github/workflows/build.yml`): the Linux tool tests when a path they read changes (any of `tools/`;
  the Windows ones run on main); when a compile input changes, `fakematch.py --unset --strict` on the sources the
  pull request changes, the port sweep, `port_sweep.py --version 2.1.0` (every source compiled for x86-64 Linux),
  and `check.py --compile-only` where the self-hosted check does not run (a fork's pull request, or while the
  variable `SELF_HOSTED_CHECK` is off).
- `check` (`.github/workflows/check-local.yml`, self-hosted): `check.py --update` against the dump,
  `name_check.py --strict`, the committed derived files (`data/functions/`, `data/inline_statics.csv`,
  `data/reloc_ceiling.csv` and `data/equivalence.csv` as `--update` writes them), and, while the repository
  variable `SELF_HOSTED_EQUIV_PR` is `true`, the re-judge of every verdict row the pull request adds or changes,
  with no cap and no nightly re-judge (decision 6, #1275).

## 5. Commit, push, pull request

- Commit messages say what changed, with no phase prefix, and end with the attribution line the coordinator's
  brief gives (the repository states none of its own; do not invent one). A pull request body ends the same way
  with the brief's line.
- Push only your `claude/<topic>` branch: `git push -u origin claude/<topic>`.
- Write the body to a new file under `build/<job>/` (Write tool; `build/` is gitignored) with the template's
  headings (`.github/pull_request_template.md`). "What this changes" is the pull request's record: what matched,
  what did not and why, anything reusable (until #1282 lands, `tools/journal_sync.py` also copies it into
  `docs/JOURNAL.md` after the merge). "Cost": CLAUDE.md ("Conventions") and the template still ask for it until
  #1283 and #1282 take it out, so give the one line `PY tools/batch/lean/usage.py session <your transcript>`
  prints (`--list` finds a subagent's own transcript, but not a workflow subagent's, which is under
  `<session>/subagents/workflows/`). Its ledger went with #1269, so the line prices only what you pass it (one
  subagent's transcript, or a session with its subagents), no longer the branch's total. Once both have landed,
  leave the heading out. Then `gh pr create --base main --title "<what changed>" --body-file build/<job>/pr.md`.
- Leave `docs/JOURNAL.md`, `docs/HANDOFF.md` and `data/tu_status.csv` alone: the merging session updates them.
- Never merge (the coordinator does), never force-push, never `--no-verify`, never `--admin`. If a hook or a
  check refuses, fix what it reports or stop and say so.

## 6. Report

Reply with: the pull request's number and head commit (or why there is none); the files changed; what you ran
before pushing and its result, and CI's state on the head (any check still running, or one you could not run, with
why); what matched, what did not and why; anything you left for the coordinator (a `RELOC` ceiling, a generator
rerun, a removed worktree or not).
