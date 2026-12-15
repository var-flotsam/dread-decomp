# Maintaining the public repository

For the maintainer (`@var-flotsam`) and anyone who becomes one. Contributors read
`CONTRIBUTING.md`; this page covers publication, the GitHub settings that protect `main`, and
what to do when something goes wrong.

## History and the archive

On 2026-10-18 the repository was recreated with a cleaned history, ready to publish: every commit's author email
was replaced by the GitHub noreply address, and local paths (a user name, where the
maintainer's dump, keys and game files live) were removed from every version of `CLAUDE.md`
and `docs/HANDOFF.md` (`git filter-repo --mailmap --replace-text`). An audit of every blob found
no game files, keys, firmware or assembly listings, and no file over 1 MB.

The original repository, with its unmodified history and pull requests #1–#19, was renamed to
**`var-flotsam/dread-decomp-archive`** and stays private. It is a rollback copy only: never push
to it, and never make it public (its history contains the personal data removed here).

Keep personal data out from now on:
- Commit with the noreply address (`git config user.email <id>+var-flotsam@users.noreply.github.com`)
  and keep "Keep my email addresses private" and "Block command line pushes that expose my
  email" on in GitHub's email settings.
- Machine-specific paths go in the gitignored `CLAUDE.local.md`.
- `tools/policy_check.py` (and CI) rejects home-directory paths with a user name and personal
  email addresses.

**Current state: public** (the owner's decision: the project needs outside help; one fork on
2026-11-11). The `main` ruleset is active and requires `policy`, `compile` and `check`
(`gh api repos/var-flotsam/dread-decomp/rulesets`); if the repository is ever made private and
public again, check that the ruleset is still there and re-create it by hand if not (below). The settings
in the next section are applied. Because it is public, every push to a `claude/*` branch and every
Actions log is published.

## Repository settings

Rulesets need a public repository (or a paid plan):

| Setting | Value | Why |
|---|---|---|
| Default branch | `main` | |
| Merge methods | Merge commits only | The history so far uses merge commits; the ruleset allows only `merge` |
| Automatically delete head branches | On | Keeps upstream to `main` plus open work |
| Actions: fork pull request workflows | Require approval for all external contributors (set by the owner and read back through the API on 2026-12-01: `approval_policy` is `all_external_contributors`) | The boundary between a fork and the self-hosted runner (below). "First-time contributors", the value until that day, stops asking once one commit of theirs is merged |
| Actions: workflow permissions | Read repository contents | The only workflow needs nothing more |
| Private vulnerability reporting | On | A private channel to report leaked data |
| Wiki / Projects | Off (unless wanted) | Fewer places for data to leak into |

Apply the merge and branch-deletion settings with the GitHub CLI; the ruleset is set by hand in GitHub's settings
(Settings > Rules > Rulesets):

```sh
gh repo edit var-flotsam/dread-decomp --enable-merge-commit --enable-squash-merge=false \
    --enable-rebase-merge=false --delete-branch-on-merge
```

## The `main` ruleset

The live ruleset is the only authority: its tracked copy (`.github/rulesets/main.json`) and the nightly job that
compared the two were deleted on 2026-12-15 (#1266). Read it with `gh api repos/var-flotsam/dread-decomp/rulesets`.

| Rule | Effect |
|---|---|
| Restrict deletions | `main` can't be deleted |
| Block force pushes | History on `main` can't be rewritten |
| Require a pull request | No direct pushes; no approving review required (every PR is opened under the maintainer's account, so a code-owner approval could never be given); all review threads resolved; merge commits only |
| Require status checks | `policy` (`.github/workflows/policy.yml`), `compile` (`build.yml`) and `check` (`check-local.yml`, self-hosted: it stays pending while the runner is offline) must pass. GitHub counts a skipped required check as passing; the merge script counts a skip only by its own rule ("Merging a pull request", below). **The branch need not be up to date with `main`** since 2026-12-15: "require branches to be up to date" is off (the owner's decision 4, once #1277 had split the drafts index into one file a row and given the merge script a local merge of `main`). In its place, the push checks on `main` test what merged, and a red one ("CI failure on main") is fixed or reverted before the next merge |
| Bypass | Repository admins, **through a pull request only**: the maintainer can merge their own PR without a second reviewer, but still can't push to `main` directly. The bypass also skips the required checks, so sessions never ask for it (`gh pr merge --admin`; `CLAUDE.md`, "Pushing and merging"): with the last-push approval off (2026-11-11) a green pull request merges without it. **It is also used without being asked for** (found 2026-12-01): a plain `gh pr merge <n> --merge` from the admin account merges a pull request whose required checks have not passed, and GitHub records it as a bypass; 40 of the 88 rule evaluations on `main` then were such bypasses, #782 and #800 among them, which merged into a tree that did not build. While the bypass actor stays in the ruleset, merge only through the merge script (below): `CLEAN`, the three checks finished green on the head, `--match-head-commit <sha>` |

When there are other maintainers, require one approving review again and remove the bypass, so every change gets a
second pair of eyes. Until then the required checks are the review, and the coordinator of a piece of work merges
it. Since 2026-12-15 that includes sweeping revisions of `main`: the coordinator decides and says so in the pull
request (the owner's decision 9; "The coordinator's practice", below). Change the ruleset in GitHub's settings.

Since nothing on GitHub stops the admin account's `--admin`, the agent sessions refuse it themselves. The deny
rules in `.claude/settings.json` (for the Bash and PowerShell tools) match the dangerous flag anywhere in a
command, not in one word order: `gh ... --admin`, `git ... --no-verify`, `git commit -n`, and `git push` with
`--force`, `-f`, `--mirror`, a `+refspec`, a `:main` destination or the `archive` remote
(`--force-with-lease` to a `claude/*` branch still works). A PreToolUse hook, `tools/hooks/bash_guard.py`,
reads each command line with two readers and returns the stricter decision (deny over ask over nothing). The
first is main's reader as it stood before the second review of #1177 (`tools/hooks/bash_guard_legacy.py`, kept
unchanged): a floor, so nothing it refused or asked about is let through. Main's hook runs first on the same
input, to its end as on main (odd input such as a cwd that is not a string included); the stricter of the two
is returned on every path, a timeout or an error in the new reader included. The hook process has one deadline,
16 seconds from the process's creation, inside the 20 seconds Claude Code allows a hook: the new reader gets 5
seconds or what is left of them, and when nothing is left the decision is main's raised to at least ask. Once
it has printed its decision the process ends at once, whatever a reader still running is doing. A line on which
main's own reader takes longer than the hook is allowed is cut off as it was on main. The second only adds strictness, and it refuses only a command it parsed as a command the shell runs
(on the line or inside a command substitution); text it does not run as a command (a here-document body, a
comment, quoted text, a form it does not read) can make it ask, never refuse. So a line is refused when main's
reader refuses it or when the new reader parsed a refused command in it. The new reader refuses `gh ... --admin`, `gh repo delete`, `git commit --no-verify`/`-n` (also in a cluster such as
`-anm`), `--no-verify` on any git subcommand, `git -c core.hooksPath=` (also `--config-env`, or `GIT_CONFIG_*`
variables naming it), `git push` with `--force`, `-f`, `--mirror`, a `+refspec`, `main` as the destination
(also `:main`, `HEAD` on main, `--delete main`) or the archive or MPT-Decomp repository, `git send-pack` with
`--force`, `--mirror`, a `+refspec` or `main`, and `git reset --hard` and `git clean`, in any word order and by
any prefix git accepts of a long option (`--mirr`, `--no-veri`, `--har`; `--f` and `--force-` too). It asks
about:

- a push of anything but a `claude/*` branch to `origin`; `--all`, `--tags`, `--branches`, `--prune`, a
  wildcard refspec, `--receive-pack`, `--exec` or `--repo` on a push; `git send-pack` otherwise;
  `git remote set-url`, `add` or `rename`; `git update-ref`; `git branch` deleting, moving or forcing `main`;
- `git config` with two or more words that are not options, with `--add`, `--replace-all`, `--unset*`,
  `--edit`, `--file`, `--global`, `--system` (or `-e`, `-f`), or naming an `alias.`, `remote.`, `url.`,
  `core.`, `include`, `push.` or `credential.` key in any other shape. Exactly these shapes have no opinion,
  whatever the key: the once-per-clone `git config core.hooksPath tools/hooks` (that value only), and the pure
  reads `git config --get <key>`, `--get-regexp <pattern>` and `--list`/`-l`, with optional `--local` and
  `--show-origin` and nothing else (so `git config --get core.hooksPath` has none); git configuration on the command line (`-c`, `--config-env`,
  `--exec-path`) or in the environment (`GIT_CONFIG*`, `GIT_SSH*`, `GIT_EXEC_PATH`); 200 or more git options
  before the subcommand;
- `gh api` with `-X`/`--method` other than GET, any `-f`, `-F`, `--field`, `--raw-field` or `--input`, or
  `graphql` at all (flag clusters such as `-iXDELETE` are read letter by letter);
- a variable (of any name, PowerShell's `$1` too), parameter expansion, substitution, tilde expansion (an
  unquoted word starting with `~`), PowerShell parenthesised expression, glob or brace expansion as the command
  word, anywhere in a git
  argument list, in a gh argument list (except gh's read-only `pr view/checks/diff/list/status`,
  `run view/list/watch`, `issue view/list`; quoted or not, and as an option's value too), in a wrapper's words (`timeout`, `env`, `sudo` and the like), in
  `find`'s arguments, or where a shell or an interpreter reads its options (`bash "$S"`). No variable is
  expanded, not even one the same line sets;
- what it does not read: a comment, a here-document or a `case` inside a command substitution, an escape inside
  a backtick substitution, an unclosed one, parentheses nested more than 64 deep in one, `<( )`, `>( )`,
  `$'...'` with a backslash in it, `find -exec` (`-execdir`, `-ok`,
  `fd -x`), `xargs`, `awk`, inline code (`python -c`, `node -e`, `perl -e`, `bash -c`, `pwsh -Command`, an
  encoded command, `cmd /c` unless its command line is a plain one), a shell or interpreter reading code from
  standard input (a pipe or here-document into it with no script named, or `-` or a path under `/dev/` or
  `/proc/` as its script, after `//`, `/./`, `..` and an fd number's leading zeros are normalised, as in
  `bash //dev/./fd/00`), `eval`, `source`, `.`, PowerShell's `$( )`, `@( )`,
  `Invoke-Expression`, `Start-Process`, `Invoke-Command` and `&` of an expression or a script block, `env -S`,
  and an unclosed quote. Such a line asks (main's reader may still refuse it);
- a command run through a wrapper whose options it does not read (`strace`, `gdb`, `watch`, `flock`, `su` and
  the like);
- a line whose raw text names a refused phrase more often than the parse found it in real git and gh commands
  (`git push`, `git commit`, `git reset`, `git clean`, `git config`, `git remote`, `git send-pack`,
  `gh pr merge`, `gh repo delete`, `gh api`, and the words `--admin`, `--no-verify` and its prefixes,
  `hooksPath`). Nothing is subtracted: a commit message or a pull request body naming one is asked about;
- a redirection into a path of the repository that git does not ignore, into a variable, and more than 8
  redirections on a line;
- a line the new reader does not finish in its time (above), an error in it, and hook input not in the
  expected form (main's hook may still refuse);
- a command it reads from text the shell does not run as that command (a here-document body, a comment) that
  would be refused as a real command;
- forms it reads and asks about all the same: `$'...'` with no backslash (read as the literal it is, so
  `git $'reset' --hard` is refused) and a command substitution in an unquoted here-document body (whose
  commands the shell runs, so they are judged as real ones and a refused one is refused).

How it reads: a lexer reads quotes, escapes, `$name`, `${...}`, `$((...))`, comments, here-documents and
redirections as bash does (PowerShell's quotes, here-strings, backtick escapes and `--%` for PowerShell),
splits simple commands at every operator, grouping and reserved word (braces, `if`, loops, `case`, `select`,
function bodies, `!`, `coproc`), and marks each word dynamic or not. A digit word is a file descriptor only
when it touches its operator (`2>`, not `2 >`). Nothing it sets aside is dropped: each line of a here-document
body, each comment and the inside of `(( ))` are also read as command lines, which can only ask. A command
substitution (`$( )` or backticks, nested, inside double quotes or in an unquoted here-document body) and a
PowerShell argument in parentheses are read strictly: every command in them is judged as a top-level one,
and the word holding it is dynamic, which is fine as an assignment's value or an `echo` argument and asks in a
git argument list. The raw text it counts and scans
has only quote characters and backslashes removed, and is read both with line continuations joined and as it
stands. The hook has no opinion on a line only when main's reader has none, the line and every command
substitution in it were read with no form the reader does not read (a line of a here-document body, a comment
or `(( ))` that does not tokenize is skipped and left to the raw phrase count), no check on any command it
found asked or refused, no redirection target asked, and the raw phrase count agrees with the parse.

Out of scope: what a script file runs (`bash x.sh`, `python x.py`), an alias or function defined in an earlier
command or in git's configuration files, a variable set in an earlier command, a program that runs a command
named in its own option (`tar --to-command`, `rsync -e`) when the text names no refused phrase, and words a
program builds at run time. `tools/tests/test_bash_guard.py` holds the commands each must refuse, ask about and
let through, and checks that no decision is weaker than main's reader, and over a sample of payloads, odd ones
included, than main's hook process. Both are a convenience against mistakes,
not a security boundary. Desktop worktree sessions read `.claude/` from the main checkout, so a change to
either takes effect only once the main checkout is fast-forwarded; if either script is missing there, the hook
lets every command through.

## Gate admission

Since 2026-12-14 (the CI cuts; docs/reference.md, "Decisions made": the owner delegated the call, the coordinator
chose) a check earns its place on every pull request by catching something:

- **A new gate starts on `main` and nightly**: a step with `if: github.event_name != 'pull_request'` in
  `policy.yml`, `build.yml` or `check-local.yml`, which run on a push to `main`, on their nightly schedule and by
  hand. A failure there opens or updates the issue "CI failure on main" (`.github/workflows/nightly.yml`); fix
  forward, then close the issue.
- **It gets a per-PR slot only after it catches something** there (a real problem, not its own bug): its pull
  request names the failure. A gate whose inputs are a few paths can run on a pull request only when they change
  (a paths filter, as `ABI_PATHS`, `COMPILE_PATHS` and `TOOL_TEST_PATHS` do).
- Never on this list: `check.py` (no lost match), the content policy (no game data, no home paths) and the compile.
  The required checks `policy`, `compile` and `check` report on every pull request head; a step may skip, the job
  may not where it should run (a skipped required job counts as passing).
- The batch kit's step 11 (`tools/batch/lean/finish.py`, `gates()`) runs the gates that keep a byte match honest
  (`check.py --update`, `lost_matches.py --base`, `policy_check.py --tree`) and the two declaration and layout
  gates the owner's decision 5 keeps (`decl_check.py --conflicts --base`, `struct_check.py --base`); every other
  gate is CI's, on the pushed commit (#1269; its test of the two gate lists went with it).

## Merging a pull request

Hosted CI. The `policy` job (`.github/workflows/policy.yml`) checks the content policy (the whole tree, the changed
files and every commit), conflicting declarations (`tools/decl_check.py --conflicts --base`: a symbol newly declared
or defined with other types than it has elsewhere fails; one more identical copy is reported, never failed, the
owner's decision 5 of 2026-12-15) and type definitions (`tools/struct_check.py --base`), blocks new source debt
narrowly (`tools/source_debt.py --base --enforce`: no new `fn_<addr>` file or address-named directory in `src/` or
`include/`, and no placeholder types added there without a new match), holds lost matches, the function list and
the relocation ceilings to the base, and checks the family reads and the name maps (the documented unknowns, the
vtable forms and the summaries only on a push to `main`, nightly and by hand). The `compile`
job (`.github/workflows/build.yml`) builds without game data: on a pull request that changes a compile input
(`COMPILE_PATHS`), the unset reads (`tools/fakematch.py --unset --strict`), every source with the project compiler
(`tools/check.py --compile-only`, upstream Clang 9.0.1 pinned in `data/toolchains.json`; only where the self-hosted
check does not run) and for x86-64 Linux (`tools/port_sweep.py`); the Linux tool tests when it changes a path they
read (`TOOL_TEST_PATHS`). On a push to `main`, the nightly run and a manual run it does all of that on the whole
tree, plus a third compile at -O0 that checks that each name the linker sees has one body and one type and each
function one signature (`tools/one_definition.py`; known cases in `data/one_definition_known.csv`, to be fixed and
deleted; on a push, `--base` against the commit before it fails a new row, listed units counted more ways, or a
count raised past what joining units bring: a unit may join a row) and the Windows tool tests. It can't diff or
match: that needs the dump. For any PR that touches `src/`, `include/`, `tools/` or `data/`, either the
self-hosted check job (next section) is green, or run it by hand:

```sh
gh pr checkout <number>
.venv/Scripts/python tools/check.py --version 2.1.0 --update   # no REGRESSION, DUPLICATE or RELOC lines on hand-written files
.venv/Scripts/python tools/decl_check.py --base origin/main     # PASS: no new conflicting declaration (copies are reported)
git status --short data/functions data/equivalence.csv          # should match what the PR committed
```

`RELOC` lines on generated files are the generator's bug, not the PR's, unless the PR changed that
generator. For generator changes, also rerun the generator and confirm its output is unchanged
(`git status` clean).

**The merge itself is the merge script** (`/dread-merge <n>`: `bash .claude/skills/dread-merge/merge.sh <n>`, as a
background command; `.claude/skills/dread-merge/SKILL.md` has the table of states). It decides with
`origin/main`'s copies of `tools/merge_ready.py` and `tools/merge_main.py`, never the branch's, and merges only
when `policy`, `compile` and `check` finished green on the head (or a skip that counts, below) and
`gh pr view <n> --json mergeStateStatus` says `CLEAN`, with `gh pr merge <n> --merge --match-head-commit <sha>`;
never `--admin`. Since #1277 (2026-12-15):

- **Updating a branch** is a local merge, not `gh pr update-branch`: `tools/merge_main.py update <n> --expect <sha>`
  merges `main` into the pull request's own `claude/*` branch in a scratch worktree with this clone's table driver
  (`merge.table.driver`; `tools/table_merge.py --check`) and pushes the merge without forcing, hooks run. A
  conflict the driver cannot settle stops it, naming the files, and nothing is pushed. A fork's branch, or any
  branch that is not one of ours, is never updated: ask the owner. The script updates a branch when GitHub
  reports it `BEHIND`, or `DIRTY` (a conflict by GitHub's line merge, which the table driver may settle).
- **Skips need no reading of logs.** `merge_ready.py` counts a skipped check only where neither the repository
  variable nor the pull request's own copy of a workflow can have caused it: a skipped `compile` when every path
  the pull request changes (GitHub's list, a rename's old path too) is documentation by the `docs-only` rule
  (`docs/`, `CLAUDE.md`, a `.md` under `port/`); a skipped `check` when the hosted job `check not needed` of
  `check-local.yml` succeeded on the head, the pull request is not a fork's, and it changes none of the files that
  decide that skip (`check-local.yml`, `tools/changed_paths.py` and what it loads); a skipped `policy` never. The
  script fetches the changed files (the files API, once per head) only when a skip needs them, and a list that is
  not whole decides no skip. For a fork's pull request, run the check by hand (`check-local.yml`,
  workflow_dispatch on its branch) or `check.py` locally.
- **After a merge** the script fast-forwards the main checkout to `origin/main` (`tools/merge_main.py
  fast-forward`) when it is on `main`, no tracked file in it is changed and no `check.py` of its own holds the
  check lock; otherwise it prints why and the command for later. It never resets or checks out anything.

**A pull request's description is its record.** It is read on GitHub (`gh pr view <n>`); nothing copies it into a
tracked file. `docs/JOURNAL.md` and the rolled `docs/JOURNAL_through_*.md` files are frozen history: search them for
what was found before 2026-12-15, and edit none of them. `tools/journal_sync.py`, the journal's rollovers and the
separate docs-sync pull requests ended that day (the friction audit's package 15); a finding that should change how
work is done goes into the brief, skill or tool it applies to, in the pull request that finds it.

**"Next" and "Needs the owner"** live in one pinned issue, which the coordinator keeps current as work lands;
`docs/HANDOFF.md` holds only the current state and its figures. The figures are generated: `docs/HANDOFF.md`'s table
(`tools/progress.py --slice boot --handoff`), the README's status card and `docs/status.svg`
(`tools/status_card.py --write`, which reads the handoff, so it runs second) and the per-unit table
`data/tu_status.csv` (`tools/tu_status.py --write`). `tools/refresh.py` runs the three in that order, stops at the
first that fails and prints the files each one changed; `tools/refresh.py --check` changes nothing and says which
are behind. The merging session refreshes them inside a pull request it lands anyway (a train's, or its own next
one), never in a pull request of their own; feature branches leave them alone. Each pull request's `policy` job
writes the same card to its job summary, with what the change does to the whole binary, and under it the
translation units by state with the units the change moves.
To refresh the private dashboard as well: `tools/dashboard_export.py --now`, then upload `build/dashboard/` (three CSVs).

**The main checkout holds the live `.claude/`.** Claude Desktop worktree sessions load `.claude/` (settings,
agents, skills, hooks) from the main checkout, not from their own worktree, so a merged change there takes effect
only once the main checkout has it: the merge script's fast-forward does that, or `git -C <main checkout> merge
--ff-only origin/main` on `main` by hand. On 2026-12-01 the main checkout was 1,864 commits behind, so nothing
merged under `.claude/` had been in effect.

**Landing several at once: a train (`tools/train.py`).** Until 2026-12-15 the ruleset wanted every branch up to
date with `main`, so each merge sent each waiting pull request back for a merge of `main` and another run: N waiting
pull requests cost about N * N / 2 runs (2026-12-14: 2.1 merges of `main` a pull request, 39 minutes from a branch's
last commit to its merge, against 1.3 and 9 over 2026-12-01 to 12-10). A train landed the ready ones with one run,
as a merge queue would (GitHub offers none on a user account). With "up to date" off, a train still saves runs
where several pull requests wait on one runner; the audit retires trains and lanes after one week with no push
failure on `main`. Until then:

```sh
python tools/train.py plan                            # what may board, by lane, and what stays behind and why
python tools/train.py build --lane matching --open    # cut claude/train-<date>-<k> from main, board, push, open its pull request (up to 15)
bash .claude/skills/dread-merge/merge.sh <its number> # the usual merge: policy, compile and check on the train, CLEAN
python tools/train.py status <its number>             # every member merged? (GitHub marks one merged when its head reaches main)
```

`build` works in a scratch worktree and merges each member's head with the subject GitHub itself writes, so
`main`'s history reads as it does today one level down; each member's own description stays its record (the
train's own pull request only lists them). A member that conflicts with the train so far is taken off again
and stays behind; the tables with `merge=table` merge row by row when the clone has the driver
(`tools/table_merge.py --check`). `build --push` and `build --open` push the branch and open its pull request from
inside Python (`git push` and `gh pr create` run by `tools/train.py` itself, not typed by the session), so the
session's command guard does not see those two commands; the branch is always a new `claude/train-*` and nothing
is forced. `build` refuses while `merge.sh`'s lock (`dread-merge.lock` in the git common directory) exists or
another train's pull request is open. The rules:

- **What boards:** open, not a draft, a `claude/*` branch of this repository based on `main`, no conflict with
  `main`, no unresolved review thread, no review requesting changes, and `policy` green on its current head; a
  `compile` or `check` that finished failing keeps it behind, one still running does not (the train runs both on
  its own head; #1277). It need not be up to date. A pull request whose head contains the head of another open
  pull request that is not boarding too (stacked on it, or a merge of its branch) stays behind: landing it would
  land the other's work unreviewed in this train. Board them together, or land the other first. A `DIRTY` member's
  reason names the `tools/merge_main.py update` command.
- **Verdict rows.** A member whose own check did not record its verdict rows (a check that failed or was cancelled
  before it judged them) has the train's check judge them, with the time that takes: there is no cap since
  2026-12-15 (the owner's decision 6, #1275).
- **One lane a train.** `tools`: the pull request changes a tool the check runs (a `tools/` or `.github/` file
  `DECOMP_PATHS` or `EQUIV_TOOLS` matches, or `EQUIV_TOOLS`' data files). `matching`: everything else. A changed
  check tool makes every recorded verdict stale (next section), so a mixed train judges every verdict row of its
  matching members again in one run, 12 minutes a row at worst. Land tool changes together and matching trains
  between them, on tools that stand still; `--lane all` only when the verdict rows are few.
- **Merging something else while a train is open** no longer sends the train back (up to date is off); the push
  check on `main` then tests the two together.
- **A train that fails:** close its pull request, leave out the member the failure names (`build` takes the
  numbers to board) and build the next; a train branch is never rewritten. The members' own pull requests are
  untouched either way.
- **The figures' refresh**, when due, may ride in the train (committed to its branch before its checks run) or in
  the merging session's next pull request (above).

**Size of a pull request.** One coherent piece of work per PR (a class, a hub cluster, a tool change), with
no minimum size: the checks and the merge take minutes (2026-11-14 audit; the old "about 30 functions" floor
did not match practice).

## The coordinator's practice

The owner's decisions of 2026-12-15 on the friction audit, as they bear on how the coordinator works. Decisions 1 to
8 answer the audit's questions 2.1 to 2.8 (decision 4 is "up to date" off, 5 the declaration gates, 6 the per-PR
re-judge, 7 the freeze, 8 the keyed family reads), and decision 9 accepts 2.9 to 2.14; the numbers below are the
audit's.

- **Matching first** (2.3). A matching batch runs whenever the coordinator is free, and each is pushed as soon as
  its `finish` passes, waiting on no other pull request. Tool work is frozen, except fixes for a failure of the
  kinds the audit calls L (game data or excerpts getting in), C (wrong bytes counting, or a match lost) or D (shared
  state lost or corrupted), fixes that unblock landing, and tool work that could yield new matches. A new gate starts
  on `main` and nightly ("Gate admission", above), with no review round.
- **The batch pool and pacing** (2.2). Any function not yet matched may enter a batch without asking, ranked by
  similarity to matched code. Spending is paced by a `/usage` check of the weekly allowance each round, not by a
  dollars-per-KB stop line or a cap on Opus sessions; a per-pool stop (tokens per matched KB) stops only the worst
  pool, and larger functions open one similarity slice at a time, each with its own stop. The model choices stand:
  an Opus coordinator, no Fable. Landing and `finish` jobs run on Sonnet.
- **The port** (2.1). The hold lifts once every fix package of the audit has landed: then at most one port session
  at a time, on 10-15% of the weekly allowance, with port fixes only in `port/` or `build/`. Matching keeps priority.
- **Reviews.** One independent review round (`.claude/agents/adversarial-reviewer.md`), only for a change to
  `tools/check.py` and its comparers, the relocation and statics verification, the provers, the counting code
  (`tools/progress.py` and what its figures read), `tools/table_merge.py`, `tools/policy_check.py` or the git hooks
  (`tools/hooks/`). New tests are required only for those. Everything else merges on green checks.
- **The owner's checkpoints, handed to the coordinator** (2.9). The coordinator decides these and reports each in
  the pull request: the admission line (0.35 stays the default), the stop line, a re-judged row that needs more than
  480 seconds, carry predicates after a rise of `RULES`, a regeneration that reaches a static with a registered
  destructor, a batch's shape, and the merge of a sweeping pull request. What stays the owner's: game data and other
  L matters, S matters (the owner's own machine: hooks, guards, permission mode, deny lists), new relocation ceiling
  classes, and a review of every pull request that touches `.claude/settings.json` or `tools/hooks/` (the main
  checkout's settings take effect as soon as it is fast-forwarded).
- **Steer by done** (2.10): matching, plus the minors proved equivalent. The default report is three figures
  (`tools/progress.py`): done, the headline (matching and clean in form) and U left. Readability is read at
  milestones, not as a gate on progress.
- **State between sessions** is one file under the main checkout's `build/`, overwritten each time; there are no
  handover notes.
- **Jobs for a cloud session** go through comments on an issue, not through the owner relaying messages.
- **"Next" and "Needs the owner"** are the pinned issue ("Merging a pull request", above). Briefs name the job and
  its inputs and carry no process rules: those live in the skills, the kit's documents and this page.

## Claude Code automations

Tracked under `.claude/` (since 2026-12-10), beside the `lean-worker` agent, the earlier skills and the `bash_guard.py`
hook above:

- `.claude/agents/adversarial-reviewer.md`: a read-only, independent reviewer of one pull request (Opus), on a
  `git archive` copy in a scratch folder; reports a verdict and numbered findings, fixes nothing.
- `.claude/agents/family-reader.md`: the sampled read of a generated family with `tools/family_read.py` (Sonnet):
  draws on a clean, committed tree, reads, records one row, opens the pull request, never merges. A read is keyed
  on the family's text and membership and stands until either changes (the owner's decision 8, #1276).
- `.claude/skills/dread-worker-setup/`: the standing rules a worker job otherwise repeats (worktree, junctions,
  editing, `check.py`'s lock, the gates, the pull request); loaded by Claude only.
- `.claude/skills/dread-merge/`: `/dread-merge <n>`, this page's merge procedure as `merge.sh`, deciding with
  `origin/main`'s copies of `tools/merge_ready.py` and `tools/merge_main.py`; run by the operator only (a trailing
  `allowskip` is accepted and changes nothing).
- A PostToolUse hook on Write and Edit (`tools/hooks/home_path_hook.py`): warns the model when an edited file
  that git does not ignore holds a home path `tools/policy_check.py` rejects; never blocks.

Desktop worktree sessions load `.claude/` from the main checkout, so none of these takes effect until the main
checkout is fast-forwarded after the merge (above).

## The self-hosted check job

`.github/workflows/check-local.yml` runs `tools/check.py --update` on a runner you host on the PC
that holds the dump, so merges can rely on a green check instead of a local run. It runs only
while the repository variable `SELF_HOSTED_CHECK` is `true` (set on 2026-10-24). The job never
uploads artifacts or logs; only `check.py`'s own status lines reach GitHub.

**Forks and the runner (review finding S1, 2026-12-01).** The job's `if:` skips pull requests
from forks, but that is a convenience so an honest fork does not wait on a job it cannot run:
for a `pull_request` event the workflow file comes from the pull request, so a fork can delete
the condition or add a job of its own that asks for the runner. The boundary is the Actions
setting in the table above: no workflow of an external contributor's pull request runs until the
maintainer approves that run, every time. **Approving a fork's run executes whatever its
`.github/` holds on the PC that holds the dump, so read the pull request's workflow diff before
approving**, and approve nothing that changes `.github/` without a reason you can state. The
review also recommended moving the runner to a dedicated Windows account with nothing of the
owner's in reach; the owner decided against it on 2026-12-01, so the runner stays the signed-in
user (below) and the approval setting is the only thing between a fork and that account.

**When it runs (since 2026-10-28).** A pull request runs it only when it changes an input of the
matching build: `src/`, `include/`, `lib/`, `data/functions/`, the toolchain pins, `check.py` and
the tools it imports, or the workflow itself (`DECOMP_PATHS` in the workflow; a hosted `changes`
job decides). Any other pull request (docs, `port/`, most of `tools/`) shows `check` as skipped,
which the required check counts as passing, and the hosted job `check not needed` succeeds in its place (the
witness the merge script reads); if `changes` fails, the check runs. A push to main is
filtered the same way over the pushed range (since 2026-11-16: a merge of a pull request that changed no
input needs no second check), and since 2026-12-15 (#1268) a push skips the check when the merged pull request's
own check already passed on exactly the same inputs. Manual runs always run it, and a nightly run at 02:17 UTC (or a
manual run with `nightly` ticked, which a Windows scheduled task can start, since GitHub starts the cron run hours
late) runs `check.py --no-cache`, rebuilding and rediffing every source, so a fault in `check.py`'s caches
(`build/check/2.1.0/*.inputs.json`, `*.diff.json`) shows up within a day; the nightly run also writes the daily
progress figures. The `check.py` step stops at two hours. `tools/tests/test_decomp_paths.py` derives what `check.py`
depends on (every `tools/` module it imports, transitively, and the `data/` files they name) and
fails when one is missing from `DECOMP_PATHS`; a file `check.py` reads some other way still has to be
added by hand. Both path filters diff with `--no-renames`, so a move out of a watched path counts
(since 2026-12-01). To force a full check on a pull request, run the workflow by hand on its branch.
The job's `tools/abi_facts.py --check-result-used` step (since 2026-12-02, review follow-up (e): the
result-used facts `equiv_test.py` relies on agree with a whole-graph fixed point; about six minutes; it reads the
dump and `build\ghidra_export`, a junction in the runner's checkout), runs only when the changed paths match the
narrower `ABI_PATHS` (the modules that step loads, but not the workflow, `tools/dread/paths.py` or
`tools/dread/runlock.py`, since 2026-12-15; `data/functions/` is left out, since matches change statuses there), and
on every nightly and manual run. `test_decomp_paths.py` fails when a module it loads is missing from `ABI_PATHS` or
`DECOMP_PATHS`.
The job's last check, `tools/fnlist_check.py --version 2.1.0` (since 2026-12-02, review of 2026-12-01, V5), holds
the function list, the denominator of every progress figure, to the dump: every row's address and size is the one
`.eh_frame` or the Ghidra export gives (`gen_functions_csv.extents`), rows lie in the text section (import
placeholders past the module's end), the rows the generator classes as PLT stubs or padding are exactly the
`linker` rows, and the bytes no row covers are padding, the module header or the PLT's header. It takes about a
second and runs on every check. With `--derived` it also regenerates the list into `build\fnlist` and fails a row
whose presence, size or `L` flag differs (about two minutes; names and subsystems are counted, not failed); since
2026-12-15 (#1268) that runs on the nightly and manual runs only, as does `tools/unflippable.py --check`. Its hosted
half is the `policy` job's `fnlist_check.py --base`, against the merge base: a pull request may add, remove or
resize a row, or move one into or out of `L`, only together with a change to a generator input
(`GENERATOR_INPUTS` in `tools/fnlist_check.py`: the generator, the modules it loads and the data files they name;
`--regenerated`, which the job passes for a pull request from this repository only; since 2026-12-10, the second
review's R2-5), or with a row per address that it adds to `data/function_list_changes.csv` (`address,change,reason`;
for a change no tracked file records, such as a new Ghidra export: the Ghidra scripts and the recon scripts the
generator does not load write untracked files, so a change to one waives nothing, while `tools/recon/image.py` and
`tools/recon/reflection.py`, which it loads, are generator inputs). `data/names.csv` is not a generator input since
2026-12-15 (a rename cannot flip `L`), so a rename-only pull request gets no waiver. With `--regenerated`, a change
to any generator input waives every address, size and `L` change in the list; what backs it is the nightly
regeneration, which fails a row that differs and opens the issue "CI failure on main". A fork's pull request that
changes the list is compared by hand: `python tools/fnlist_check.py --version 2.1.0 --derived` on its branch.
`test_decomp_paths.py` fails when `GENERATOR_INPUTS` differs from the generator's derived inputs. A status letter
other than the six fails too.
The hosted `compile` job (`build.yml`) is skipped only on pull requests that change nothing but documentation
(`docs/`, `CLAUDE.md`, a `.md` under `port/`; its `docs-only` job decides); otherwise it always reports, and its
compile steps run when a compile input changed (`COMPILE_PATHS`), its Linux tool tests when a path they read did.

**The runner as set up on 2026-10-24** (runner `dread-pc`, label `dread`, in
`%USERPROFILE%\actions-runner`, outside the repository):
- The runner package `actions-runner-win-x64-2.338.1.zip` was verified against GitHub's
  published SHA-256 before extraction and registered with a short-lived token from `gh api`.
- It runs as the signed-in user, not as a service: a hidden process started by the logon
  scheduled task `GitHub Actions runner (dread-decomp)` (Task Scheduler), so it has the user's
  `%LOCALAPPDATA%\dread-decomp` toolchain cache and sees `C:\Program Files\LLVM`. If it is not
  running, start the task or run `run.cmd` in that folder; `_diag\` holds its logs.
- Its checkout, `_work\dread-decomp\dread-decomp`, holds junctions `orig` and `build\recon` to
  this clone's copies. They were added *after* the first job: `actions/checkout` deletes the
  contents of a work folder it did not create itself (a pre-clone with a different remote URL
  counts as foreign; it removed the junction links, not their targets), and only fetches into a
  checkout it made (`clean: false` keeps the ignored junctions). If the checkout is ever
  recreated, let one job run, then add the junctions again. Never remove them with a recursive
  delete; `rmdir` removes only the link.
- `.env` in the runner folder sets `DREAD_PYTHON` to this clone's `.venv\Scripts\python.exe`
  and pins `LOCALAPPDATA`, `APPDATA` and `USERPROFILE` (restart the runner after changing it).
- **The toolchain cache must exist in the real profile.** Shells run by the Claude desktop app
  are sandboxed and virtualize `%LOCALAPPDATA%`: a `tools/fetch_toolchains.py` run from such a
  shell writes to a redirected copy that only those shells see (the folder's ACL carries an
  app-container SID), while the runner, started by Task Scheduler, sees the real profile where
  the folder did not exist. The repository folder is not virtualized. The real
  `%LOCALAPPDATA%\dread-decomp` was populated on 2026-10-24 by staging `toolchains\llvm-9.0.1`
  and `sources\libcxx-9.0.1.src` through `build\cache_export\` and copying from a scheduled task.
  Run `fetch_toolchains.py` and `fetch_sources.py` from a normal terminal to refresh it. The workflow's steps are Windows PowerShell: Git for
  Windows puts only `Git\cmd` on PATH, so `git` works in jobs but `bash` does not; the logon task
  also prepends `C:\Program Files\Git\bin` to the runner's PATH for any future `shell: bash` step
  (the runner's `.path` file is not honoured on Windows).
- **Priority.** Task Scheduler starts a task at priority 7 (`BELOW_NORMAL`), which every child process
  inherits, so the check got only the CPU nothing else wanted (the job prints its class to confirm): 3 minutes at night, 62 in the day (run
  832, 2026-11-16). Since then the build step raises itself to `Normal` before it starts `check.py`, and
  the first step prints the class the job started at. To start the runner itself at normal priority:
  `$t = Get-ScheduledTask -TaskName 'GitHub Actions runner (dread-decomp)'; $t.Settings.Priority = 4;
  Set-ScheduledTask -InputObject $t`, then restart the task while no job runs.
- **A second runner** on the same PC lets short checks pass while a long one runs: `dread-pc-2`, label `heavy`.
  Since 2026-12-15 (#1268) either runner takes a pull request's or a push's check (the job asks for
  `[self-hosted]`), and the nightly and manual runs, and the nightly drafts regrade (`nightly.yml`), ask for
  `heavy`. Each runner has its own checkout and its own `build\check` cache (never share one between runners: two
  `check.py` runs would write the same cache files). Steps: GitHub, Settings > Actions > Runners > New self-hosted
  runner, Windows x64; run its download commands in `%USERPROFILE%\actions-runner-2`, then
  `.\config.cmd --url https://github.com/var-flotsam/dread-decomp --token <token> --name dread-pc-2 --labels heavy --work _work --unattended`;
  copy `.env` from the first runner's folder; register a copy of the logon task pointing at the new folder
  (`$x = (Export-ScheduledTask -TaskName 'GitHub Actions runner (dread-decomp)') -replace 'actions-runner(?!-)', 'actions-runner-2' -replace '<Priority>\d+</Priority>', '<Priority>4</Priority>';
  Register-ScheduledTask -TaskName 'GitHub Actions runner 2 (dread-decomp)' -Xml $x; Start-ScheduledTask -TaskName 'GitHub Actions runner 2 (dread-decomp)'`).
  Its first job fails at "Toolchain and dump present"; then add the junctions `orig` and `build\recon` in
  `%USERPROFILE%\actions-runner-2\_work\dread-decomp\dread-decomp` as for the first runner, and re-run that job.
- To retire it: `config.cmd remove --token <token from gh api ... /actions/runners/remove-token>`,
  delete the scheduled task, then the folder.

The ruleset makes `check` a required status check now that the repository is public. A skipped
`check` (a fork's pull request, or one that changes nothing the matching build reads) counts as
passing, so for a fork's pull request still run `check.py` locally, and re-run the job after
merging `main` into a branch. `workflow_dispatch` lets you start a run by hand
from the Actions tab.

For a stacked PR (based on another PR's branch), change its base to `main` *before* merging and
deleting the lower branch; otherwise GitHub closes it. After changing a base, start new runs of `policy`,
`compile` and `check` (push a commit, such as a merge of `main`, or re-run the three workflows from the Actions
tab) and merge only when they are green: the earlier runs checked the branch against the old base. Since
2026-12-14 no workflow runs on `edited` (a base change, a title or a description edit), so nothing starts them by
itself; a title or description edit no longer re-runs anything.

A push run of `check` on `main` decides from the tree, not from the push: it runs unless a check with exactly
that tree's inputs already passed, and it is never cancelled by a later push (a newer one waits). A merge that
lands while the previous push run is still going is therefore checked by the next run that finishes.

**Steps that already passed (`tools/ci_records.py`, 2026-12-14).** The whole check is skipped only when every
`DECOMP_PATHS` file is as it was in a run that passed, so a branch that merges `main` after a tool changed there
runs again, and its slow steps used to run again with it whatever they read: the result-used facts (about six
minutes) and the re-judge of the verdict rows the pull request changes (the function list's regeneration, once a
third, runs on the nightly and manual runs only since 2026-12-15). Each now writes a record when it passes, keyed
by the hash of its own inputs at the commit under test, into a ledger on the runner (`build\ci-records\passed.tsv`
in the runner's checkout: hashes, addresses and times; never uploaded), and a pull request or push run whose step
has that key skips it. A verdict row's key is the proof tools, its address and the whole row (and for a `tested` or
`behaves` row the blob of the source file it was judged from, since its mutation gate reads the source text), so a
row judged in a pull request's own run is not judged again in a later push's run or in the run of a train that
carries it. A recorded row of the sample keeps its place in it
unjudged (`pr-rows --recorded`), so records never leave the sample short of rows. The nightly and manual runs read no record, a
record older than 14 days does not count, and a changed copy of `tools/ci_records.py` or of the workflow reads
none of the other copy's records. On the runner, `python tools/ci_records.py list` shows what the ledger holds;
deleting the file makes every step run once more, which is always safe. What a record leaves out is in the tool's
docstring: a row reproduced once is not tried again when a header changes and its code stays the same, which the
project already treats as the same row (its digest).

## The re-judge of a pull request's verdict rows

Since 2026-12-03 (review item V3) the verdicts of `data/equivalence.csv` are judged again, not taken on trust.
`tools/equiv_audit.py` runs `tools/equiv_test.py --rejudge` as a dry run (nothing is written) and compares each
fresh verdict with the committed one. Since 2026-12-15 (the owner's decision 6, #1275) it runs in one place: the
self-hosted check of a pull request, the check job's last step but one, while the repository variable
`SELF_HOSTED_EQUIV_PR` is `true` (it stays on). No run judges the whole table again, nightly or by hand: the nightly
rotation, the full re-judge by hand, the cap of 12 rows, the label `equiv-full-rejudge-read` that let a pull
request past it and the older-head rule are gone, and the variable `SELF_HOSTED_EQUIV_NIGHTLY` and the label are no
longer read (the owner may delete both). `equiv_audit.py run` with no `--only` still judges every claim, for a
person on their own machine.

- **Which rows:** every claim row (`proved`, `tested`, `behaves`) the pull request adds or changes against its
  merge base (`equiv_audit.py changed`, then `pr-rows`), with no cap. A row whose verdict, rules and detail are
  unchanged and whose digest format alone changed (`format_only()`) is not counted when `pr-rows` verifies, on the
  code `src/` compiles to, that its old digest is an older format's digest of that code and its new digest today's
  (`restamp_verified()`); otherwise it counts as changed. When the pull request also changes a proof tool
  (`EQUIV_TOOLS` in the workflow: `equiv_test.py`, `abi_facts.py`, `pcode_emu.py`, `renaming.py`, `symbolic.py`
  and the modules that feed them), 4 more of the claim rows it did not change, a sample seeded by its merge base
  and number (pushing more commits does not draw it anew).
- **Time:** each function is stopped at 240 seconds (480 in pass 2), with `--budget 40`: 12 minutes a row at
  worst. `equiv_audit.py changed --timeouts-out` sets the verdicts step's timeout to 30 minutes plus 12 a row and
  the check job's to that plus 180 (never under 390).
- **A row stopped at the limit** is TIMED OUT, never DISAGREES (#1248). Still stopped in pass 2, a row the pull
  request changed fails the step, and since no run judges it with a larger limit it does not land: its row comes
  out of the pull request (its function stays unproved), or the proof tool that makes rows time out is fixed first.
  A changed row that needs more than 480 seconds is the coordinator's call, reported in the pull request (the
  owner's decision 9). A sampled row only warns while at least half of the sampled rows agree, and at least one
  does; with fewer, every sampled time-out fails, since the changed proof tool may hang. Each run adds its time
  per row to the history in `build\equiv-times.csv` (never tracked; the `heavy` runner's `.env` points
  `DREAD_EQUIV_TIMES` at the `dread` runner's file, so both keep one history), each entry marked with the run's
  ref and event. A row with a disagreement or a "not reproduced" in its last 14 days, recorded by the same pull
  request's earlier runs (another pull request's never count, so one broken pull request cannot fail the others),
  is never passed over, and its time-out fails, whatever came after it; in one run, a row not reproduced in pass 1
  and stopped in pass 2 is a disagreement.
- **A row whose code changed** since it was judged is not the re-judge's: `tools/check.py --update` writes it
  `stale` (an `EQUIV-DEMOTE` warning line), which no figure counts, and the self-hosted check fails a branch that
  does not commit the demotion (#1275). `REFS` and `EQUIV-STALE` lines are warnings.
- **Frozen** (the owner's decision 7): the proof engines, `RULES` and the tier-3 machinery change only to fix a
  failure that would let wrong bytes count; the known gaps are recorded in `tools/equiv_test.py`'s docstring,
  "Accepted gaps".

**The judgment cache** (2026-12-13; `equiv_audit.py run --cache`, `equiv_test.py --cache`; the rules are in
`tools/equiv_audit.py`'s docstring) keeps each successful judgment under the runner's `build\equiv-cache\` and lets
a later run take one whose fingerprint is unchanged. A run takes only judgments written by a scheduled or dispatched
run on `main`, and since 2026-12-15 no run on `main` judges verdicts, so on the runner it is inert. On your own
machine, `--cache-local` uses a store of its own (`build/equiv-cache/local.json`) that any local run may take from.

*A known limit: order.* Some facts `equiv_test.py` uses are computed lazily during a run and kept for the rest of it
(the ABI facts' `_ret`, `_shape` and `_main` tables, filled as functions are judged), so what a function sees can
depend on which functions were judged before it in the same process. A cached run skips rows, which changes that
order. No verdict is known to depend on it, but nothing proves that none does. To check, judge the same head once
from scratch and once with half the claims taken from the cache, and compare the final verdicts:

```
python tools/equiv_audit.py run --version 2.1.0 --shards 4 --cache --cache-local --refresh --work build/rj-scratch
python tools/equiv_audit.py run --version 2.1.0 --shards 4 --cache --cache-local --cache-take 50 --work build/rj-cached
python tools/equiv_audit.py same build/rj-scratch build/rj-cached
```

The first run judges everything and fills the local store; the second takes half the claims (the same half each
time, by address) from it and judges the rest; `same` lists every claim whose verdict, proof or cross-check differs
and exits 1 if any does. Run it again after a change to how `equiv_test.py` computes facts.

**Judging several at once** (`run --parallel-gb GB --jobs N`, after the memory peaks `equiv_test.py --cache`
records) served the full pass by hand, which is gone; `tools/equiv_audit.py`'s docstring keeps the rule for a
person's own long run.

**The rule.** proved > tested = behaves > inconclusive > fail (a `contradiction` or `not registers` ranks with
fail). A fresh verdict worse than the committed one is a `DISAGREES` line and fails the job; a better one is listed
(`better`) and does not. Two cases are "not reproduced" instead and are judged once more in the same job with twice
the budget, failing only if still not reproduced: a `tested` or `behaves` row that comes back
`inconclusive` (the emulator test's inputs, coverage and mutants are bounded by its budget), and any row with no
fresh verdict (the process died or the source no longer builds). A `proved` row has no such allowance: the renaming
walk and the symbolic proof are deterministic, run before the emulator and have no time bound, and a cross-check
stopped at its bound keeps the verdict `proved`, so a `proved` row that comes back as anything else lost its proof.
A fresh digest other than the row's is printed as a note; demoting a stale row is `check.py --update`'s job.

**When it fails.** Each `DISAGREES` line names the address, the source, the committed and the fresh verdict. The
details are in the runner's checkout, never in the log (they may quote values the emulator saw):
`build\equiv-ci\pass1_<k>.json` and `pass2.json`, with `equiv_test.py`'s own output beside them in `.log` files. Reproduce it locally with
`python tools/equiv_test.py --version 2.1.0 --rejudge --only <address> --json build/x.json`. Then either the row is
wrong (record the fresh verdict: `python tools/equiv_test.py --version 2.1.0 <file> --write`, with `--any-kind` for a
`behaves` row, and move the function's mark as `CONTRIBUTING.md` says) or the tool changed (a fix to the proofs or
the emulator test that should have raised `RULES`: raise it and judge every row again, `--rejudge --write`; the
tools are frozen, so only for a fix that keeps wrong bytes from counting). A `not reproduced` row that keeps failing
on budget alone can be judged with a larger `--budget` by hand; say so in the pull request that records it.

**The digest** (`equiv_test.digest`, format "a3" since 2026-12-10) covers the function's bytes, what its
relocations name, strings and constant-pool entries by content, every other read-only range of our object it
refers to (jump tables, lookup tables, constant objects, tables of pointers; `asmdiff.read_object`), and the
initial bytes of each function-local static and guard of ours it names ("a3", the second review's R2-16). A change of
the digest's format raises `DIGEST`, not `RULES`: `python tools/equiv_test.py --version 2.1.0 --restamp` lists the
rows whose old digest is of the code there is now and those it refuses; `--restamp --write` rewrites the former and
leaves the latter.

**Setup** (once per runner checkout; the step is inert until `SELF_HOSTED_EQUIV_PR` is `true`): copy the P-code
oracle's caches, `build\port\abi_facts_v<N>.pickle` (N is `tools/abi_facts.py`'s
`CACHE_VERSION`) and `build\port\pcode_cache.pickle`, from this clone into the runner's checkout
(`_work\dread-decomp\dread-decomp\build\port\`; copies, not junctions, since a run adds words to the P-code cache;
copy the facts again when `CACHE_VERSION` is raised). Ghidra must be installed for words the cache lacks
(`tools/ghidra/pcode.py`). `equiv_audit.py` names any missing input and fails before it judges anything. Then set
the variable (Settings > Secrets and variables > Actions > Variables) and watch the next pull request's check
finish.

**After a rise of `RULES`.** When only some functions' runs change, `python tools/equiv_test.py --version 2.1.0
--carry --write` writes `data/equivalence_kept.csv`: the rows under the previous rules that the rise cannot change
(`carried()`), so only the others need judging again. `carried()` encodes one rise only, 13 to 14
(`CARRY_FROM`, `CARRY_TO`): `--carry` refuses any other, so a new rise writes its own predicate (the coordinator
decides on it and reports it in the pull request, the owner's decision 9) and sets the two anew, or judges every
row again (`--rejudge --only ... --json X.json`, then `--write-from X.json`). `--write-from` and `--resume` take
only entries of today's rules, with a `proved` entry's proof and cross-check outcome, and never the output of
`--prove-only` (`evidence_ok()`).

The verdict-run ledger of #1171 (`data/verdict_runs.csv`, `tools/verdict_runs.py` and the policy step that read
it) was deleted on 2026-12-15 (#1275): the re-judge of each pull request's rows is the check.

## Branch outcomes no input can take

The emulator test passes a function only when every instruction of the original ran and every conditional branch
of it went both ways (`equiv_test.coverage_verdict`). Some outcomes cannot happen on any input: a field loaded again
and tested for null again with nothing between that could change it, a value compared with a constant that an
earlier compare already ruled out. A draft with one can never pass. The owner's rule (2026-12-12, `docs/reference.md`,
"Decisions made"): such an outcome counts as covered only with a recorded proof that it cannot happen, one branch at
a time, never by pattern. The record is `data/unflippable_branches.csv`, one row per outcome: the function's
address, the branch's address in the original (coverage is measured on the original, so a row does not depend on
anyone's draft), the outcome that never happens (`taken` or `not taken`), the argument, which names the prover that
proved it (below), and a digest of the original's code for the function.

**Two provers** (owner, 2026-12-13: #1233 folded in "as prover 2"). A row's `argument` says which one proved it, and
every reader runs that one alone: the forms the first prover used (`value`, `bit`, `flags`, `contradiction`, joined
by `+`, with `loop` when it summed up a loop, `spill` when it kept the frame across a call and `callee` when a known
callee's result decided it), or `ranges` for the second. The two are independent; re-running only the recorded one
keeps each reader's work to one proof per row and its answer the one `add` saw. If the recorded prover stops proving
a row the other
proves, `add` it again (a new row, so the verdicts resting on it are judged again).

**The first proof** (`tools/dread/unflippable.py`, whose docstring has the rules and what they assume) follows every path
to the branch backwards from it and runs each path's suffix forward on terms, as `tools/dread/symbolic.py` runs a
block: what the branches on the suffix decided about a value, a bit or a compare's flags, with nothing in between
that could change it (a store that may reach the bytes, a call, a barrier), decides the branch. A few more facts
come from the instructions themselves: a `mov` of a constant, a register compared with itself, a value stored and
read back whole from the same address, and a pointer that a completed load or store already used (the emulator
maps nothing below `pcode_emu.NULL_PAGE`, so the run would have ended there had it been null). It refuses an
indirect jump, a function that forms an address in its own body, a path that reaches the function's entry or a
block with no way in undecided, a loop past 32 blocks, and more than 512 path suffixes. Where the paths refuse, it
tries again with each extension, each pass adding to the one before it. First each loop is summed up: a path that
reaches a loop's header from outside it passes the loop as one step that gives everything the loop may write a new
unknown (and forgets memory if the loop stores, calls or has a barrier), so a fact from before the loop that the loop
leaves alone still holds after it. A loop that a block the entry does not reach (a landing pad) jumps into is not
summed up: it may be entered there with any state. Then, where the function's frame never escapes (no value made
from `sp` is ever passed to a call or stored), the frame's stores are kept across calls too: a slot at or above `sp`
at the call still holds what was stored there, so a value spilled before a call and loaded back after it is the
value it was. Then, where the function calls an address, with loops summed up and spills kept as before, what each
such callee returns is used too: the second prover's analysis of the callee's own code in the original,
from its entry with any state, bounds x0 at each of its returns, and the union of those holds after the call. A callee
with a way out that is not its own return (a tail call, a jump it cannot follow, falling off its end) gives nothing,
and so does a call through a register. A proof's argument names `loop` only when a path through a loop's summary
decided it, `spill` only when a kept store decided a path and `callee` only when a callee's result decided a path; a proof an earlier pass gives is what it was, and
a refusal gives every pass's reason. The emulator does not run callees: it makes their results up. For a function with
a row that names `callee`, the made-up x0 of a call to such a callee is drawn from inside what its code can return
(`equiv_test.callee_bounds`, `pcode_emu.Machine.callee_results`), in the original's runs and the lift's alike, so the
runs keep to the model the row was proved under; inputs stay free, and every other function's runs are what they
were. Nothing is trusted: every reader proves each row again on the original's code
(`equiv_test.unflippable_exemption`), and a row whose digest is not that code's, whose proof fails, or whose argument
is not the proof's counts for nothing. Instructions that
only the proved outcomes lead to need not run either; an instruction no path from the entry reaches (a landing pad)
is still required.

**The second proof** (`tools/dread/branch_ranges.py`, from #1233, whose docstring has its rules and assumptions)
runs forward from the function's entry to a fixed point, keeping for each register a set of unsigned ranges and
known bits at 32 and 64 bits, cut on each way out of `cbz`/`cbnz`, `tbz`/`tbnz` and `b.<cc>` after a remembered
compare; a way whose set is empty is never taken. It follows Clang's jump tables, reading their targets from the
original's image (`AbiFacts.table_targets`, strict) and cutting the bounds-checked index per case, so it proves a
case block's test of what the table already decided, which the first refuses (`br`); and it carries facts through
loops. It keeps nothing of memory (a load is a new value), so a field reloaded and tested again is the first's. It
refuses the whole function when an instruction does not decode, a jump table cannot be read, a block is not reached
along the graph's edges, the analysis does not settle, or the code refers to its own body other than by a read
jump table's `adr`: the search for such references (`renaming.self_references` with the tables' targets) follows
each read table into its case blocks, and refuses any other `br` whose target was formed from `adr`/`adrp`, near
the function or not, and any instruction it cannot follow (review of #1235). For a function the first's graph
refuses, the instructions only the proved outcomes lead to come from the second's graph.
`tools/tests/test_unflippable_fuzz.py` runs both provers against a concrete interpreter on random functions, some
made to be refused (`python -m tools.tests.test_unflippable_fuzz 3000` for a long run).

**A run that contradicts a row.** When any compared run of a judgement takes an outcome a row proves impossible, or
runs an instruction only such outcomes lead to, the row or its prover is wrong: the verdict is `inconclusive`,
naming the branch or instruction, whatever the coverage would otherwise have been. Report it; never delete the
row to get a verdict without finding why.

**Adding a row.** The verdict's detail gives only a count (the share of instructions that ran, or how many branches
went one way), not which outcomes are missing. `python tools/unflippable.py --version 2.1.0 prove <function>` lists
the outcomes of the function either prover shows impossible, and which (`--all` also says why each other one is
not); record the ones the draft plausibly lacks and judge it again. For each one,
`python tools/unflippable.py --version 2.1.0 add <function> <branch> taken|not-taken` proves it, with the first
prover when it can and else the second, and writes the row with that prover's argument; it refuses and writes
nothing when neither proves it. Never write a row by hand. `add` takes no lock: two runs at once
in one checkout can lose a row (never add an unproved one), so run them one at a time. Then judge the draft again
(`equiv_test.py --any-kind`). A verdict that passes only because of rows notes `unflippable <key>` at the start of
its detail.

**The check** (`python tools/unflippable.py --version 2.1.0 --check`, the self-hosted check's nightly and manual
runs since 2026-12-15, #1268; it needs the dump): every row well formed, not listed twice, its digest the original's
code and its proof holding by the prover its argument names (with that argument, for the first); and every row of
`data/equivalence.csv` whose detail notes `unflippable <key>` still rests on exactly the function's proved rows. It is
a report since 2026-12-15 (the owner's decision 7, #1275): it exits 1 only when the table cannot be read, and what it
finds is the coordinator's to act on. The table, `tools/dread/unflippable.py` and `tools/dread/branch_ranges.py` are
verdict inputs (`DECOMP_PATHS` and `EQUIV_TOOLS`): a pull request that changes them takes the sample of unchanged
rows a proof-tool change takes.

## The nightly run

`.github/workflows/nightly.yml` runs at night and by hand, gated on `SELF_HOSTED_CHECK`: since 2026-12-15 (#1277) its
`regrade` job grades every draft again on the `heavy` runner (`tools/drafts_regrade.py --all`) and writes the drafts
that would land to its summary. The self-hosted check's own nightly run (above) rebuilds everything with no cache,
regenerates the function list, runs the result-used facts and `unflippable.py --check`, and writes the daily
progress figures. A nightly or push run on `main` that fails, times out or does not start opens or updates the issue
"CI failure on main"; fix or revert before the next merge, then close the issue.

The weekly sampled read (`tools/sample_review.py`) was removed on 2026-12-15 (the friction audit's package 15):
readability is read at milestones and by the family reads (`tools/family_read.py`), not each week.

## If game data, keys or listings get in

1. Don't quote or copy it anywhere, including the issue that reports it.
2. If it's in an open PR: close the PR and ask the author to delete the branch.
3. If it reached `main`: temporarily disable the ruleset's force-push block, remove the content
   from history with `git filter-repo`, force-push, re-enable the rule, and ask GitHub Support
   to purge cached views of the affected commits and PRs. Tell contributors to re-clone.
4. Rotate nothing: there are no secrets in this repository. If someone posted keys, they are
   not ours to rotate; removal is all we can do.

## Takedown requests

Reply promptly, keep the repository's history intact unless removal is needed, and keep a
private record of the request and what was changed.
