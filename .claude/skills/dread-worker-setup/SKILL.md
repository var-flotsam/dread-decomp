---
name: dread-worker-setup
description: Use when starting any delegated job in var-flotsam/dread-decomp that edits the repository or opens a pull request (a matching batch step, a tool change, a family read, a layout batch), before the first edit, and again before pushing.
user-invocable: false
---

# Worker setup and gates

The standing rules every worker job in dread-decomp follows, so a brief need not repeat them. CLAUDE.md's hard
rules apply on top; where your brief says otherwise, the brief wins, except on a hard rule. Command usage is in
`docs/commands.md` (generated from each tool's docstring): check flags there, not from memory.

`PY` below stands for the main checkout's venv python, `<main checkout>/.venv/Scripts/python`: it is a name for
this document only. In a command, type the path itself, never a `PY=` variable.

## Commands that never wait for approval

The command guard (`tools/hooks/bash_guard.py`; `docs/maintaining.md`, the guard section) asks the owner about the
shapes in the left column, and an unattended session then stops until someone answers. Type the right column.

| Asks (never type) | Type instead |
|---|---|
| a variable, `$( )`, backtick or `~` path in a git command or a gh command that writes (`pr merge/create/edit/update-branch`, `issue comment`, `run rerun`), quoted or not: `git push -u origin "$B"`, `gh pr merge $N ... $SHA` | the literal branch, number, sha and path: `git push -u origin claude/<topic>`, `gh pr merge 123 --merge --match-head-commit <40-hex sha>` (read a value with a read-only command first, then type it) |
| a variable as the command word: `$PY tools/x.py` | the path itself: `.venv/Scripts/python tools/x.py` (variables as its arguments are fine) |
| inline code or a script on standard input: `python -c`, `python - <<EOF`, `node -e`, `bash -c`, `bash "$VAR"`, `cat x.sh \| bash` | write the script with the Write tool under `build/<job>/` and run it by literal path |
| `awk`, `xargs`, `find -exec`, `eval` | the Grep and Glob tools, or one plain command |
| a file written by a here-document, `cat > x.py <<'EOF'` (the guard reads each body line as a command line, so `sys.argv[1] = ...` asks); a shell loop that runs commands (`for t in ...; do $P $t; done`, `for p in ...; do cmd //c "rmdir $p"; done`); `<( )`; an `until`/`sleep` loop polling a file; `powershell -Command "..."` from Bash | the Write tool for the file; one literal command per step, or a script written with Write and run by literal path; for a background command, wait for its completion notification; the PowerShell tool for PowerShell |
| `>` or `>>` into a path git does not ignore (`tee` is not read by the guard, but writes tracked files only through Edit and Write all the same) | the Write or Edit tool; `build/<job>/` is ignored and may be redirected into |
| a commit message, PR title or body, inline or in a here-document, that names a refused command (`git push`, `git reset --hard`, `git clean`, `gh pr merge`, `--admin`, `--no-verify`) | `git commit -F build/<job>/msg.txt` and `--body-file build/<job>/pr.md`, written with Write; describe the rule in other words |
| `gh api` with a field (`-f`, `-F`, `--input`), a method other than GET, or `graphql`; `git config` except `core.hooksPath tools/hooks` and the reads `--get <key>`, `--get-regexp`, `--list` | `gh pr` and `gh run` commands; or stop and report |

Never prompts: literal branch names, numbers and paths in git and gh commands; variables in read-only gh commands
(`pr view/checks/diff/list/status`, `run list/view/watch`, `issue view/list`); variables as arguments of a literal
script path; `out=$(<read-only command>)` assignments; the venv interpreter by literal path running a script file;
`git commit -F <file>` and `--body-file <file>`; scripts and message files written with Write under `build/<job>/`.

When a command is refused or needs approval, do not retry another spelling: rewrite it in a literal form, or stop
and report.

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
  headings (`.github/pull_request_template.md`: What this changes, Progress, Cost, Checklist). "What this changes" is
  the journal entry: what matched, what did not and why, anything reusable. "Cost" is the one line
  `PY tools/batch/lean/usage.py session <your transcript> --kind <kind>` prints, run from your worktree. A worker
  is a subagent: its shell carries the parent session's id, so the form with no transcript refuses; run
  `PY tools/batch/lean/usage.py session --list` first and pass the `subagents/agent-*.jsonl` path whose first
  line is your brief. The line is the branch's total: what you spent, plus what earlier workers on the same
  branch already priced (a ledger under the main checkout's `build/cost_line/`), and nothing another branch's
  line priced; so a fix worker's line replaces the earlier one in the body. Run it just before writing the body;
  running it again on the same branch gives the same line with anything new. Then
  `gh pr create --base main --title "<what changed>" --body-file build/<job>/pr.md`.
- Leave `docs/JOURNAL.md`, `docs/HANDOFF.md` and `data/tu_status.csv` alone: the merging session updates them.
- Never merge (the coordinator does), never force-push, never `--no-verify`, never `--admin`. If a hook or a
  check refuses, fix what it reports or stop and say so.

## 6. Report

Reply with: the pull request's number and head commit (or why there is none); the files changed; each gate and
its result (and any you could not run, with why); what matched, what did not and why; anything you left for the
coordinator (a `RELOC` ceiling, a generator rerun, a removed worktree or not).
