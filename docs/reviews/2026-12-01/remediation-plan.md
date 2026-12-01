# Independent review, 2026-12-01: remediation plan

What to change after the independent review of commit `1a574c1f` (merge of #815), and why each change is
proposed in the form it is. The review read the tree and the full history, ran every check that needs no game
data, and tested the tools against synthetic originals; it had no dump, no Clang 9.0.1 and no Ghidra, so no
claim here comes from the real binary. Its companion is `development-speed-plan.md` in this folder.

Two findings are **accepted as they are by the owner (2026-12-01) and are not planned here**: the gates on
`main` being defined by the pull request they gate (S2), and `src/lifted` staying in the public tree (Q1).
Where another fix could have leaned on changing either, this plan picks an approach that does not.

Each item gives the finding in a line or two, the approach, why that approach and not another, and what shows
it is done. Effort is for one session: **S** half a day or less, **M** one or two days, **L** three or more.
Nothing here adds a rule to `CLAUDE.md`; every change is a tool fix, a test, or a ratchet in an existing check.

## Order of work

| Step | Items | Why this order |
|---|---|---|
| 0. Today, settings only | S1 | The only finding where someone else could act first |
| 1. Small fixes, each with a test | T1, T2, S3, V4, T4, P1, S4, S6 | Each is under a day and stops a way to damage the tree, the dump or a gate |
| 2. What "matched" and "done" prove | V1, V2, V3, V5, V6, V7, Q2 | They change numbers the project reports, so they go together and are announced once |
| 3. Batch tooling | T3, T5, T6, T7, T8, T9 | Before the next large batch, which the speed plan asks for |
| 4. Source ratchets | Q3, Q4, Q5, Q7, Q8 (Q6 and Q9 through the speed plan) | Stop the counts growing first; the clean-up rides on class batches |
| 5. Privacy | S5 | Needs the owner's decision on a history rewrite |
| 6. When the port resumes | P2 to P7 and the port's low items | The port is on hold; only P1 touches what CI runs today |

---

## Step 0: today

### S1. The self-hosted runner's fork guard is in a file a fork can edit

**Finding.** `.github/workflows/check-local.yml:36-43` relies on the job's `if:` (line 167) to keep pull
requests from forks off the runner. For a `pull_request` event the workflow file comes from the pull request,
so a fork can remove the condition or add a job of its own that asks for the self-hosted runner. What actually
stands between a fork and the runner is the repository's Actions setting for fork pull requests, and the two
places that record it disagree (`docs/maintaining.md:43` and `check-local.yml:42`). The runner runs as the
signed-in user on the PC that holds the dump (`docs/maintaining.md:132`).

**Approach.**
1. Owner, in Settings > Actions > General: set fork pull request workflows to require approval for **all**
   external contributors, and write the verified value and date into `docs/maintaining.md`.
2. Correct both documents: the `if:` is a convenience that keeps honest forks from waiting on a job; the
   boundary is the approval setting and the runner's isolation. Say that approving a fork's run executes
   whatever its `.github/` holds, so the workflow diff is read first.
3. Move the runner to a dedicated standard Windows account that has: read-only access to the dump, its own
   toolchain cache, and nothing else of the owner's (no GitHub CLI login, no SSH keys, no browser profile, no
   API key in its environment, no read access to the owner's profile or key folder).
4. Optional hardening: an outbound firewall rule for that account allowing GitHub only, so code under test
   cannot send the dump anywhere.

**Why this approach.** The setting is the control GitHub provides for this case and takes a minute. Isolation
is what bounds the damage when the setting, a reviewer or a session gets something wrong, and because S2 is
accepted, sessions will keep being able to change what runs there: the account's lack of anything worth
taking is what makes that acceptable. A separate account is chosen over a virtual machine because it needs no
second copy of the dump and no change to the junction layout `docs/maintaining.md` describes; a VM remains the
stronger option if the account proves awkward. Dropping the self-hosted check was not considered: it is the
only job that proves bytes.

**Done when.** The setting is verified and both documents agree; the runner process belongs to the dedicated
account; from that account the owner's profile is unreadable and `gh auth status` reports no login; a pull
request from a scratch fork waits for approval. **Effort:** S (owner) plus S.

---

## Step 1: small fixes

### T1. `rename.py --revert` rewrites unrelated identifiers

**Finding.** `tools/rename.py:224-287`: a revert replaces the name's last component in every hand-written
file; `rename()` checks scopes (lines 171-178), `revert()` does not. A dry run on `base::reflection::attr::Name`
reports 67 replacements in 21 files, of which 8 are that function; the rest are a `struct Name`, local helpers
and template parameters. Every file still compiles to the same bytes, so no check objects. The handoff plans
48 more reverts. A search of today's tree found no collateral from the 18 reverts already landed.

**Approach.**
1. Now: revert rewrites only an occurrence that is qualified with the function's scope, sits inside a
   namespace or class body of that scope, or is on a declaration carrying the function's address. Every other
   occurrence is listed and the command stops unless `--by-hand` is given.
2. Then let the compiler finish the job: after the limited rewrite, a syntax-only build of the touched files
   names each use that no longer resolves; rewrite exactly those tokens and repeat until it is clean.
3. Accept the result only when every touched object is byte-identical and its symbol table differs in that one
   symbol (`tools/objsame.py`).
4. A tool test with the `attr::Name` shape: a type, a local helper and a template parameter of the same name
   must survive.

**Why this approach.** A forward rename is safe because `fn_<addr>` is unique; a revert is ambiguous because a
readable name can collide with anything, and no text rule decides which occurrences mean the function. The
compiler does. Checking the symbol table follows the rule the project already has ("a rename changes no
code") one step further: it changes no name but the one asked for. Step 1 alone is safe to ship the same day.

**Done when.** The dry run above reports 8 replacements and lists the other 59 as skipped; the test passes.
**Effort:** S for step 1, M for the rest.

### T2. The model-output screen misses several spellings of forbidden forms

**Finding.** `tools/match_batch.py:258` forbids `asm` and `__asm__` as words; `__asm(...)` is neither.
`_Pragma(...)`, digraph directives, keywords built by token pasting and `#define VIEW union` also pass,
because preprocessor lines are blanked before the screen runs (`tools/name_batch.py:291-307`).
`tools/fakematch.py:108` has the same gap, so the form metric does not see it either. A first-draft candidate
written as inline assembly would compile to the original's instructions and be harvested as a match. The tree
has none of these spellings today.

**Approach.**
1. Refuse, in candidates, every preprocessor directive except an `#include` of a project header, plus
   `_Pragma`, digraphs and trigraphs. Add `__asm`, `__volatile__` and `__attribute` to the patterns.
2. Screen what the compiler saw as well as what the text says: compile the candidate once more to LLVM IR and
   refuse inline-assembly call sites, volatile accesses and inlining attributes that the replaced text did not
   have.
3. Put the form patterns in one module that the screen, `fakematch.py` and `progress.py` all import (this is
   also the first step of Q2).
4. Tests from the review's probes: each spelling is refused; the tree-wide count of the new spellings is zero.

**Why this approach.** Text patterns will always be one spelling behind; the IR is where an inline-assembly
call or a volatile access cannot hide, and the candidate is being compiled anyway. Refusing directives outright
is cheaper and safer than trying to expand macros in a screen, and a candidate has no reason to define one.
One shared module ends the drift between "what the screen refuses" and "what the metric counts".

**Done when.** The review's `screen_probe` cases are refused, and a test fails if a pattern is added to one
consumer and not the others. **Effort:** M.

### S3. The path filter skips the real check for files it depends on

**Finding.** `check-local.yml:89-90` (`DECOMP_PATHS`) omits `tools/equiv_test.py` and `tools/ref_check.py`,
which `tools/check.py:100-105` imports, and `data/equivalence.csv` and `data/global_names.csv`, which it
reads. Line 122 runs `git diff --name-only` with rename detection on, so a source moved from `src/` to
`drafts/` lists only its new path and the check is skipped; `build.yml:54` has the same flaw for the docs-only
test.

**Approach.** Add the four paths and `--no-renames` in both workflows. Add a tool test that reads the regular
expression out of the workflow, computes `check.py`'s import closure with `ast`, and fails when a module of the
closure is not matched.

**Why this approach.** `docs/maintaining.md` already says to add a path whenever `check.py` reads a new file;
a rule that depends on remembering has now failed twice, so the test replaces the memory. `--no-renames` is
the smallest change that makes a move look like the deletion it is.

**Done when.** The test passes, and a pull request that only moves a matched source out of `src/` runs the
check. **Effort:** S.

### V4. `verify.py` ignores `check.py`'s exit status

**Finding.** `tools/verify.py:67-75, 156-185` fails only on REGRESSION, DUPLICATE and BUILD FAILED lines and
on tracebacks. `check.py` exits 1 on `EQUIV` and `REFS` lines (`tools/check.py:714`), and `verify.py` still
prints PASS. CI calls `check.py` directly; this is the local gate sessions use.

**Approach.** Fail on any non-zero exit that the parsed lines do not explain, and parse `EQUIV` and `REFS`
lines so the message names them. Add the test the review ran: a `check.py` that exits 1 with only `EQUIV`
lines.

**Why this approach.** The exit code is the contract; line parsing is for the message. Keying the gate on the
contract means the next kind of failure `check.py` learns needs no change here.

**Done when.** The test passes. **Effort:** S.

### T4. `setup.py` deletes the dump when source and destination are the same

**Finding.** `tools/setup.py:139-142`: `copy_tree` removes the destination, then copies. With
`--exefs orig/<ver>/exefs` it deletes the ExeFS and stops. `worktree_setup.py` links `orig` into every
worktree, so the same mistake made in a worktree deletes the main checkout's dump.

**Approach.** Resolve both paths and refuse when they are equal or one contains the other. Copy into a sibling
temporary directory and swap it in only after the copy and its hash check succeed.

**Why this approach.** The refusal fixes the reported case; the copy-then-swap also covers an interrupted or
failed copy, which today leaves no dump at all. Both are a few lines.

**Done when.** A test for same-path and nested-path arguments passes, and a copy that fails half-way leaves
the old tree in place. **Effort:** S.

### P1. The port's compiler deletes the original's "hang on failure" guards

**Finding.** The tree writes the original's spin-forever assertion as `if (cond) for (;;) {}`. Clang 18 at
`-O2` treats the loop as unreachable and removes it with its check; the review reproduced this. The form is in
`include/base/global/CRntVector.h:133` and seven more places there, and in 198 statements across 174
hand-written files. `port/CMakeLists.txt:179` and `tools/port_sweep.py:69` pass neither `-fno-finite-loops`
nor the two flags `tools/port_lift.py:97` already gives the lifts. The matching build is unaffected.

**Approach.**
1. Add `-fno-finite-loops -fno-delete-null-pointer-checks -fwrapv` to both flag lists.
2. Add a canary to the sweep: one small source whose guard must survive, checked in the object.
3. Later, and only with the class batches of the speed plan: name the idiom once (an inline, non-returning
   helper in a base header) where `check.py` shows the bytes unchanged.

**Why this approach.** The original was built by a compiler that kept these checks, so the port's compiler
must be told to keep them; that is a property of the build, not of 198 call sites, and the flags fix all of
them at once. The canary makes a future compiler upgrade fail loudly. The helper is optional readability work
and is not needed for correctness, so it waits for work that touches those files anyway.

**Done when.** The canary passes in the sweep, and a sampled recompile shows the guards present.
**Effort:** S.

### S4. The agent permission deny rules depend on argument order

**Finding.** `.claude/settings.json:129-136`. `gh pr merge --admin 815`, `git commit -m x --no-verify`,
`git commit -n`, `git push origin claude/x --force` and `git push origin claude/x:main` match no deny rule,
and the first, fourth and fifth match an allow rule. The ruleset and the policy job back most of them up;
`--admin` has no backstop.

**Approach.** Replace the positional rules with contains-style ones (`Bash(*--admin*)`, `Bash(*--no-verify*)`,
`Bash(git push*--force)`, `Bash(git push*--force *)`, `Bash(git push* -f*)`, `Bash(git push* +*)`,
`Bash(git push*:main*)`, `Bash(git commit* -n*)`), and add a PreToolUse hook that reads the whole command for
the same flags. Keep a list of commands that must be refused and must be allowed, and run it as a tool test
against the patterns.

**Why this approach.** The permission documentation says argument-constraining rules are not a boundary; a
pattern that matches the flag anywhere removes the ordering gaps without a new mechanism, and the hook covers
the forms a pattern cannot (a flag inside a compound command). Since S2 is accepted, `--admin` stays possible
for the account, so the session-side refusal is the only guard and should not depend on word order.

**Done when.** The refuse list is refused and the allow list (including `--force-with-lease` on `claude/*`)
still runs. **Effort:** S.

### S6. Smaller CI items

**Finding.** `policy.yml:30,37,42,49` interpolate `${{ github.base_ref }}` into shell where lines 66 and 75
pass it through `env:`; actions are pinned by tag, including on the self-hosted runner.

**Approach.** Pass the ref through `env:` everywhere; pin `actions/checkout`, `actions/cache` and
`actions/setup-python` by commit SHA with the tag in a comment.

**Why this approach.** Both are mechanical and remove a class of problem. The ruleset's "branch need not be
up to date" setting is left alone: the post-merge check on `main` already catches two green pull requests that
break together, and requiring up-to-date branches would add a merge of `main` to every pull request, which
the speed plan is trying to remove.

**Done when.** No `${{ }}` expression is left inside a `run:` script. **Effort:** S.

---

## Step 2: what "matched" and "done" prove

These change reported numbers. Land them together, re-derive every figure once, and say so in one journal
entry, so the series has a single step and not six.

### V1. About 92,000 relocation targets are never compared

**Finding.** `tools/asmdiff.py:536-566`: a relocation whose symbol resolves to no original address is counted
as `unchecked`, never as a mismatch, and so is section data outside the string and constant pools. A matched
function can therefore name a wrong callee, global or table. `docs/reference.md:251-255` documents it;
`CLAUDE.md:171-172` reads as if it were checked; nothing stops the count growing. Renaming adds to it: a
placeholder resolves in any scope, the readable name does not, and ten references are unchecked today for that
reason (`src/game/GUI/CIngameMenu/CIngameMenu_States_lb2f6b0.cpp:29-53`).

**Approach.**
1. **Ratchet.** `check.py --update` writes the unchecked counts by kind, hand-written and generated apart, to a
   small tracked file. The self-hosted job already fails when committed data differs from what it derives;
   `lost_matches.py` gains the comparison with the base branch: the hand-written `unresolved` and `section`
   counts may not rise unless the same pull request adds a row to an allow file saying why.
2. **Run `name_check.py --strict` on the runner.** It already finds a name that stands for two addresses and
   runs only from `verify.py`.
3. **Shrink the set.** (a) Let the resolver fall back to a name's last component when the qualified name
   misses and that component is unique among inferred names; have `rename.py --check` keep it unique.
   (b) Compare relocation-free section data (lookup tables) at the address the instructions encode, as strings
   and constants already are; then jump tables, whose entries are label differences that can be computed from
   our object. (c) Print one `UNRESOLVED` line per remaining undefined name in hand-written code, so each can
   be given an address or a labelled declaration.
4. Reword the sentence in `CLAUDE.md` so it states what is verified (the owner's edit).

**Why this approach.** The ratchet reuses the pattern the project already trusts for statuses (derive on the
runner, commit, compare with the base on hosted CI) and stops the growth this week without solving the whole
problem. Steps 3a and 3b turn unchecked references into checked ones without touching a source file and
without sending readable names back to placeholders, which would undo the naming work. An allow file, not a
hard ban, because some references cannot carry an address (a function-local static and its guard) and the
reason should be visible in review.

**Done when.** The total is printed and ratcheted; the ten renamed references are checked; a synthetic test in
which a matched function calls a made-up name fails the ratchet. **Effort:** S for 1 and 2, L for 3.

### V2. Tier 2 passes real behaviour differences

**Finding.** `tools/asmdiff.py:732-758` sorts the instructions before comparing, so any reordering is classed
"registers". `tools/pcode_emu.py:1040-1235` does not run callees and gives each pointer argument its own
object, so a load moved across a call, or across a store through another pointer, passes. The review ran the
project's own `judge()` on synthetic functions and got `pass` for both. Also: coverage counts inputs whose
comparison was skipped (`tools/port_lift.py:816-862`), the return value is not compared for types outside a
19-name table (`tools/equiv_test.py:114-116, 195-207`), stack objects are compared only within 256 bytes of a
pointer argument, and the mutation calibration (`tools/equiv_test.py:238-266`) never reorders statements.
About 165 functions (0.23% of code) count as done on these verdicts.

**Approach.**
1. **Split the class.** "Registers" becomes: the same instructions in the same order under a consistent
   renaming. "Order" becomes its own kind.
2. **Prove the first class instead of testing it.** Walk both functions block by block carrying a map between
   their registers; every operand must agree under the map, the map must agree where blocks join, and the
   registers the calling convention fixes (arguments, results, saved registers, the stack and frame pointers)
   must map to themselves. A function that passes is equivalent by construction and needs no emulator.
3. **Harden the test for everything else.**
   - Treat a call as writing to everything it could reach: in at least half the input rounds, memory reachable
     from a call's pointer arguments and from globals takes new values after the call, the same in both runs.
   - Add rounds in which pointer arguments are equal or overlap.
   - Count an input toward coverage only when its comparison reached a verdict; require a minimum number of
     compared inputs.
   - Take the result's shape from the compiler (the IR signature of our own function), not from a table of type
     names; an unknown shape is `inconclusive`.
   - Compare the whole of any stack object whose address leaves the function.
4. **Calibrate against the class that was missed.** Add statement-order mutants, and require the test to
   reject a fixed share of all mutants on a fixed synthetic corpus before `RULES` may be raised.
5. Raise `RULES`, re-judge the 165 `pass` and 94 `behaves` rows, and report how many held.

**Why this approach.** The owner's rule is that tier 2 counts, so the tier has to mean equivalence. A renaming
is the one difference that can be proved in milliseconds, and it is the difference the tier was created for;
proving it takes the emulator, and its assumptions, out of the common case and makes those verdicts free to
re-derive. For reorderings no cheap proof exists, so the test is kept and its two unsound assumptions (callees
write nothing, pointers never alias) are replaced by the conservative ones every equivalence checker uses.
Reading the result's shape from the compiler removes a table that fails open on every type it does not list.
The synthetic corpus needs no game data, so the calibration can run in hosted CI.

**Done when.** The review's four scenarios (load across a call, aliasing store, skipped-input coverage, an
enum result) no longer pass; proved verdicts run without the emulator; the mutation gate is a tool test.
**Effort:** L.

### V3. Tier-2 verdicts are committed claims that nothing re-derives

**Finding.** `tools/check.py:521-563` checks a row's status, its `RULES` number and a digest. No workflow runs
`equiv_test.py`. The digest (`tools/equiv_test.py:123-136`) covers our object's code and what its relocations
name; it can be computed without the game, and it does not cover read-only data, so changing a value in a
switch's table leaves a stale `pass` current.

**Approach.** The nightly self-hosted run re-judges every `pass` and `behaves` row (proved rows cost nothing
after V2) and fails on a disagreement. The pull-request run re-judges the rows a pull request adds or changes
(with S3, a change to `data/equivalence.csv` runs the check). Add the referenced read-only bytes to the digest.

**Why this approach.** A verdict should be a cached result the runner can reproduce, not a statement a
contributor makes. A digest cannot be the proof, because anyone with the compiler can compute it. Re-judging
only changed rows keeps the pull-request check fast; the nightly run covers drift in the tools.

**Done when.** A hand-written `pass` row for a function that is not equivalent fails its pull request's check.
**Effort:** M, after V2.

### V5. Progress denominators are unverified committed data

**Finding.** `size` and the `L` (library) exclusion come from the function list; `check.py` rewrites only
`O/m/M/W/U`. Turning `U` rows into `L`, deleting rows or editing a size moves every percentage and passes
every check.

**Approach.** On the runner, compare the list's addresses, sizes and `L` flags with what
`gen_functions_csv.py` derives from the dump, and fail on a difference. On hosted CI, extend
`lost_matches.py`: a row's address or size may not change, a row may not disappear, and a status may not move
to or from `L`, unless the pull request also changes the generator or `data/library_symbols.csv`.

**Why this approach.** Addresses, sizes and library membership are facts of the binary; only statuses are
derived from `src/`. Each kind of fact gets checked where its source of truth is: the dump on the runner, the
base branch on hosted CI.

**Done when.** A pull request that flips one `U` row to `L` fails. **Effort:** S.

### V6. The functional (`behaves`) mutation gate fails open

**Finding.** `tools/equiv_test.py:277-299`: when no function body is found (a member defined in a header) the
mutation check is skipped; a body with nothing to mutate yields no mutants; an `inconclusive` mutant counts as
rejected, and mutants get half the function's time.

**Approach.** No mutants, or no body, gives `inconclusive`. An inconclusive mutant counts as not rejected.
Mutants get the function's own time limit. Pass header-defined bodies to the mutator.

**Why this approach.** The gate exists to show the test can tell this function from a wrong one. Every path on
which it could not show that should end where the tool already ends when it cannot decide.

**Done when.** A test for each of the four paths expects `inconclusive`. **Effort:** S.

### V7. Caches keyed too loosely

**Finding.** `tools/check.py:436-444`: the diff cache's key omits `data/global_names.csv`, which the resolver
reads. `tools/progress.py` reads every `*.o.diff.json` under `build/check/`, and nothing prunes one whose
source is gone, so an orphan moves a function between rows; the runner's checkout keeps them from every
branch.

**Approach.** Add the digests of the two name maps to the key. At the end of a full run, delete cache files
whose source no longer exists, and have `progress.py` ignore a diff whose source is missing.

**Why this approach.** The key should list everything the resolver reads; pruning at the writer and tolerance
at the reader fix the orphan from both ends at no cost.

**Done when.** The review's two cache probes report a miss and no orphan. **Effort:** S.

### Q2. The headline over-counts, and under-counts

**Finding.** `tools/progress.py:221` lists the steering forms; `untyped-store` is not among them and there is
no `goto` kind. Offset access through a helper is invisible:
`src/game/CRotationalPlatformComponent/CRotationalPlatformComponent_Ctor_ovb0074.cpp:22-49` is 18 stores
through a local `At<T>(self, 0x..)` and scans clean. A text reconstruction of the clean set found at least 629
such functions (186,672 bytes, about one point of the 22.63% headline), 104 with `goto` and 409 using
`__builtin_memcpy` to steer. In the other direction, 8,017 `src/reflection` functions (2.62% of code) have
placeholder-free text and count as zero because a family read is all or nothing.

**Approach.**
1. Use the one shared module from T2: the offset forms `tools/dread/first_draft.py` already detects for the
   batch screen (through a byte array, arithmetic on a cast, a byte-pointer `self`, a helper that adds a
   variable offset) become kinds `fakematch.py` reports and `progress.py` counts. Add `goto` (uncommented) and
   decide `untyped-store` explicitly.
2. Re-derive the headline once, with the Step 2 changes, and record the step in the journal.
3. Read the reflection functions with placeholder-free text as a sub-family defined by that mechanical rule
   (`tools/refl_families.py` supports this).

**Why this approach.** The batch screen already refuses these forms in new code; the metric should not count
as clean what the screen would refuse. One definition used by both ends the gap. The sub-family read applies
the rule the project already has for generated code and is the cheapest honest gain available to the
headline (see the speed plan).

**Done when.** The example file reports an offset form; the sub-family has a row in `data/family_reads.csv`.
**Effort:** M.

---

## Step 3: batch tooling

### T3. First-draft harvest is not idempotent

**Finding.** `tools/match_batch.py:1599-1712`: a second `harvest --run R` writes an already-appended match
again as a file of its own (a duplicate definition), files an already-filed match as a draft, and writes the
index only at the end, so an interrupted run leaves drafts without rows.

**Approach.** Keep a per-run ledger of what each candidate became; a second harvest reads it and skips.
Before writing, ask the tree whether a source already defines the address. Write each index row with its
draft.

**Why this approach.** Harvests get re-run after any interruption, so "run it again" has to be safe. The
ledger answers the cheap case and the tree check answers the case where the ledger is lost.

**Done when.** The review's `harvest_twice` test shows no change on the second run. **Effort:** S.

### T5. Batch budget guards

**Finding.** The ledger lives in untracked `build/name_batch/`, per checkout, so a new worktree starts at zero
of the 180-dollar stop. `name_batch.py submit --run match-...` bypasses the pool caps. The already-submitted
check runs before the lock.

**Approach.** Move the ledger to the per-user cache folder the tools already use for downloads, keyed by
repository. Take the lock first. Route every submit through one function that applies the caps. Before a
submit, reconcile the ledger with the batches the API lists for the key.

**Why this approach.** A budget is a property of the key, not of a checkout; the per-user folder is the
smallest change that makes all worktrees see one number, and the API's own list is the ground truth when the
ledger and reality disagree.

**Done when.** Two worktrees report the same spend, and two simultaneous submits create one batch.
**Effort:** S.

### T6. Model output is compiled with no time or memory limit

**Finding.** `tools/match_batch.py:569` and `tools/drafts.py:155` run the compiler on candidate text with no
limit; a three-line template fan-out kept it busy until it was killed.

**Approach.** A timeout on every candidate compile, with the process tree killed; template-depth and
constant-evaluation limits on the candidate command line; a memory limit where the platform offers one. A
timeout is a recorded outcome ("did not compile in time"), not a crash.

**Why this approach.** No candidate needs more than a few seconds, so a generous timeout costs nothing and
bounds a whole harvest. Compiler limits stop the cheap bombs before the timeout does.

**Done when.** The review's three bomb files each end in the recorded outcome within the limit. **Effort:** S.

### T7. A candidate's comments can carry a listing into a tracked file

**Finding.** `match_batch.py` sends disassembly to the API (an owner decision, noted here for the record).
Nothing stops a candidate's comments from repeating it: address-prefixed instruction lines behind `//` pass
the screen, and `tools/policy_check.py:41-42` matches only lines that start with the address.

**Approach.** Let the listing pattern in `policy_check.py` accept a comment marker before the address, and add
a second pattern for instruction-shaped lines without an address. Apply the same patterns to candidates in the
screen.

**Why this approach.** The hard rule is about tracked files, so the check that guards tracked files is where
the pattern belongs; the screen reuses it so a candidate is refused before it is written. The review ran the
wider patterns over all 90,885 historical file versions and they matched nothing, so they are safe to enforce.

**Done when.** A file with four commented instruction lines fails the policy check. **Effort:** S.

### T8. `coord.py file` trusts the path in a worker's result

**Finding.** `tools/batch/lean/coord.py:223-258` copies to `drafts/` and unlinks whatever existing file a
worker's result names.

**Approach.** Resolve the path and accept it only under the run's own draft folder, and only for an address
the job was given.

**Why this approach.** The coordinator knows what it handed out; a result that names anything else is wrong by
definition, whatever the reason.

**Done when.** A result naming a file outside the run folder is refused. **Effort:** S.

### T9. Generated output depends on tree state

**Finding.** `tools/gen_clones.py:45, 3137-3140` cuts its output into files by count, so one candidate gained
or lost moves a block across every later file boundary (the handoff's "stale `src/clones`").
`tools/gen_statics.py:677-681` takes its own previous output as input, so a run from an empty directory yields
less.

**Approach.** Cut `gen_clones.py`'s output by address range, as `gen_lift.py` does. Make `gen_statics.py`
compute its candidates from the binary and the function list only. Add a determinism check to the nightly run:
regenerate into a scratch directory and compare.

**Why this approach.** A generator whose output depends on history cannot be "regenerated, never edited"; with
ranges, a change touches one file, which also shrinks diffs and merge conflicts.

**Done when.** A rerun on `main` changes nothing, and adding one candidate changes one file. **Effort:** M.

---

## Step 4: source ratchets

For each of these the count is frozen first, by a check that compares with the base branch, and brought down
by work that is happening anyway. None asks for a clean-up campaign.

### Q3. Inline functions with conflicting definitions

**Finding.** Compiled without inlining, 21 inline symbols have different code in different objects, across
106 sources (`Normalized(const UnkVec3f&)`, `Position(const UnkActor*)` with two return types, `UnkRef` with
five definitions). At `-O2` everything inlines and nothing shows. `struct_check.py` reports 118 type names with
differing texts.

**Approach.** Turn the review's two scripts into a nightly check on hosted CI: compile without inlining, hash
every weak function, and fail when the number of symbols with more than one body exceeds the committed count.
Bring it down by giving file-local helpers internal linkage, or one definition in a header, proving each
change with `check.py`.

**Why this approach.** A linker keeps one definition of a weak symbol and silently drops the others, so each
of these is a wrong-code bug waiting for the first build that does not inline. `struct_check.py` compares
texts and cannot see two functions with one name and different bodies; comparing compiled bodies can.

**Done when.** The check exists with the count at 21 or lower. **Effort:** M.

### Q4. Hand-written declarations that disagree with generated definitions

**Finding.** `decl_check.py` scans hand-written files only. Of 4,152 generated-defined functions that hand
code also declares, 1,857 have a different parameter count and 1,118 a different return kind; 171 of the
mismatching declarations are in files that call the function (`src/engine/nnMain.cpp:19-25` against
`src/lifted/lifted_013.cpp:360`).

**Approach.** Give `decl_check.py` the generated definitions' parameter counts and return kinds as a second
source, report mismatches as their own figure, and fail a pull request that adds one. Fix the 171 calling
sites first; record any that turn out to be the generated side's error as generator bugs.

**Why this approach.** The matching build never links, so a wrong prototype costs nothing there; in the port
it is the wrong number of arguments at a real call, which `docs/known_declaration_faults.md` already describes
as a crash. The calling sites are the ones that can crash, so they go first; address-only uses can wait.

**Done when.** The figure is reported and frozen, and the 171 are resolved. **Effort:** M.

### Q5. A read of an unset value that CI misses

**Finding.** `src/game/UnkTU324/fn_710021e874.cpp:58-61` reads `first` before it is set, in a matched function
with no "unset in the original" mark. CI's flags (`tools/fakematch.py:1067`) do not include
`-Wconditional-uninitialized`, the only warning that sees it. Generated code is not scanned: 26 sites.

**Approach.** Add the flag. Fix or mark the one site. Report generated sites separately, as generator work.
Make `fakematch.py:1128-1137` fail when a file does not compile.

**Why this approach.** One flag closes the gap in the rule the project already enforces; treating a compile
failure as "no warnings" is the same kind of fail-open the rest of this plan removes.

**Done when.** The site is fixed or marked and CI runs with the flag. **Effort:** S.

### Q6. One layout per object holds only in name

**Finding.** Of 22,609 hand-written structs, 20,873 are defined inside `.cpp` files and 15,869 carry a batch or
address suffix, which makes each unique to `struct_check.py`. `CEmmyAIComponent` has 27 `self` views over 39
functions. 85% of layout structs have no size or offset assertion.

**Approach.** Freeze it: a pull request may not raise the number of view structs in a class directory that
already has a class header. Bring it down through the class batches of the speed plan (part C), which replace
a class's views with its one header and its assertions.

**Why this approach.** This is the largest single cause of both unreadable matches and failed attempts, and it
is too big to fix as a clean-up; it is fixed as a by-product of matching a class at a time, which the speed
plan argues is also the faster way to match.

**Done when.** The freeze is a check; the trend is reported per class batch. **Effort:** S for the freeze.

### Q7. Barriers and `goto` without their comment

**Finding.** `fakematch.py --strict` reports 183 uncommented barriers in 122 files and is not in CI; 212 of 244
`goto`s in `src` have no adjacent comment.

**Approach.** Run `fakematch.py --unneeded-barriers --write` over the tree first and keep what `check.py`
shows unchanged. Then put the strict check in CI against the base branch (no new uncommented barrier or
`goto`), not against the whole tree.

**Why this approach.** Removing a barrier that changes nothing is better than commenting it, and the tool
exists. A base-branch ratchet respects the rule that older `goto`s stay until their function is next worked
on.

**Done when.** The ratchet is in the policy job. **Effort:** S.

### Q8. Stale derived files, and three files near the 1 MB limit

**Finding.** `status_card.py --check` and `tu_status.py --check` report stale output three days after the
last refresh (the README card says 72.00%, the function list gives 72.33%). `docs/JOURNAL.md` is 785 KB and
`data/names.csv` 741 KB at about 407 bytes a row, so roughly 755 more names fit.

**Approach.** One command for the merging session that runs the four refresh steps in order. Move the
`reason` column of `data/names.csv` to a file per megabyte of address space, as `data/functions/` is split.
Have `journal_sync.py` start a new journal file by month.

**Why this approach.** Four manual steps after every round is where staleness comes from; one command is
cheaper than a reminder. Splitting by address range gives files that grow slowly and conflict rarely, the same
reasoning as T9.

**Done when.** One command leaves all four checks green; no tracked file is over 600 KB. **Effort:** S.

### Q9. Files by unit

**Finding.** 531 sources remain in address-slice directories; 2,094 of 7,460 hand-written sources are named
`fn_<addr>.cpp`; 143 units appear under both `UnkTU<N>` and `UnkUnit<N>`.

**Approach.** No campaign. A class batch (speed plan, part C) moves its files to the unit's folder with
`tools/unit_move.py` as it goes; the two spellings are merged by the same tool when either is touched.

**Why this approach.** A file move changes no code but conflicts with every open branch that touches the file;
doing it inside the batch that already owns those files costs nothing extra.

**Done when.** The counts fall with each class batch. **Effort:** none of its own.

---

## Step 5: privacy

### S5. A Windows user name is in public history

**Finding.** A version of `.claude/settings.json` committed on 2026-11-23 and replaced the same day holds 21
allow rules with a home-directory path. It is in `main`'s history through a merged pull request (the commit is
with the maintainer). `policy_check.py` looks at a pull request's final tree; merge commits publish every
intermediate commit, and a push to `claude/*` is public at once.

**Approach.**
1. Owner decides whether to rewrite history. If yes, follow `docs/maintaining.md`, "If game data, keys or
   listings get in", at a moment with no open pull requests.
2. Prevention either way: a `pre-push` hook in `tools/hooks/` that runs the policy patterns over every blob
   the push adds, and a policy step that does the same over every commit of a pull request.

**Why this approach.** The rewrite is the owner's call: it removes the name and breaks every clone and link.
Prevention has to sit before the push, because for a public repository CI runs after publication; the
pull-request step is the backstop for a clone without the hook.

**Done when.** The decision is recorded; a commit that adds and then removes a home path fails before it is
pushed. **Effort:** S, plus the rewrite if chosen.

---

## Step 6: when the port resumes

The port is on hold, so these are queued. Only P1 (Step 1) touches what CI runs today. P2 is small enough to
do during the hold if the owner wants the port's own code kept compiling.

| Item | Finding | Approach | Why this approach |
|---|---|---|---|
| **P2** | No automatic job compiles `port/runtime/src`, `port/nvn/src` or the check programs; `tools/port_link.py:1759` builds them with `-w`; CMake and `port_link.py` disagree on flags and sources | A hosted job that configures and builds the CMake project and runs the no-data checks; one flag list that both CMake and `port_link.py` read; warnings on for the port's own code | Code that no job compiles rots during a hold; one list ends the disagreement instead of fixing today's instance of it |
| **P3** | `port/runtime/src/loader.cpp:202`: a bounds check wraps for offsets near 2^64 and a later line writes below the image; thunks are counted in one pass and written in another | Overflow-safe range checks (compare against `end - 8`), validate every table range once before use, count and write thunks from one snapshot; keep the review's fuzzer as a check program | The loader's input is a file a mod can replace; checking once, up front, is simpler to reason about than checking at each use |
| **P4** | `port/runtime/src/webm.cpp:108-112`: an element header is bounded by the file, not its parent, so sizes wrap | Bound by the parent; keep the fuzzer | One comparison; 400,000 inputs were clean with it |
| **P5** | `port/nvn/src/texture.cpp:663-667` destroys a sampler at once when its pool slot is reused | Send it through the deferred-destroy queue textures and buffers already use | The queue exists for exactly this lifetime problem |
| **P6** | `port/runtime/src/fs.cpp:59-73` splits on `/` only, so on Windows one component can hold `..\`, a drive or a share | Reject a component containing a backslash or a colon, then verify the resolved path is inside the mount root | Checking the result, not only the parts, also covers symbolic links |
| **P7** | `tools/port_link.py:726-727, 1137, 1930`: a by-value aggregate matches anything, and only one mismatch kind is trapped | Classify aggregates by the target's calling convention; trap every verdict that is not "same"; exit non-zero | An alias the tool calls safe and that is not becomes wrong registers at run time with nothing to see |

Port low items, each a line when its file is next opened: drop the event lock after the notify in
`os.cpp:214-225`; validate texture sizes against device limits and mip count in `texture.cpp`; refuse to
delete a mount root and check `fclose` in `fs.cpp`; install an alternate signal stack per thread in
`fault.cpp`; check the operand count in `spirv_scan.h:86-87`; confirm the two BGRA mappings with a frame dump;
clear the ready flag before destroying the device; run the container as a non-root user without network.

---

## Low items

Each is a line or two in a file that other work will open; none needs scheduling of its own.

**Tools**

| Where | Fix |
|---|---|
| `tools/journal_sync.py:131-138` | Insert after the marker whatever follows it, and fail when nothing was inserted |
| `tools/name_batch.py:1622-1624` | Pass `--` before the model's name so it cannot be read as an option; refuse a name that starts with `-` |
| `tools/match_batch.py:717-727` | Record errored, expired and truncated requests as not asked, so the next build retries them |
| `tools/verify_dump.py:41-44` | A missing module or an unhashed segment is a failure, not a skip |
| `tools/nso.py:78-83`, `tools/nso2elf.py:74-76` | Bound sizes by the file's length; report malformed input as an error message |
| `tools/setup.py:83` | Sort manifest paths the same way on every platform |
| `tools/ref_check.py:301-310` | Match an import's name as a whole word |
| `tools/drafts.py:373-375` | `promote --verdicts` requires the digest as well as the address |
| `tools/asmdiff.py:401` | Map a symbol to an address only when `fn_<addr>` is its whole last component |
| `tools/port_addresses.py:60-64`, `tools/trymatch.py:59`, `tools/equiv_test.py:1710-1717` | Take the run lock; name objects by path, not stem; lock the table while rewriting it |
| `tools/pcode_emu.py:952-953` | Mask a constant to its size on read (confirm against real P-code first) |
| `tools/name_batch.py:1181-1200` | Clear the SDK's other credential variables when building the client |

**Source**

| Where | Fix |
|---|---|
| `~0ul`, `1ul << bit`, `& ~3UL` in four files | Use the project's fixed-width types; add the port sweep's Windows target to catch new ones |
| `include/base/reflection/ValueOps.h:53`, `include/game/CEmmyGrabSamusAttackStatics.h:48`, `include/game/UnkLanguageText.h:12`, `port/runtime/include/movie.h` | Add the missing include or guard; a nightly job that compiles each header alone |
| Five `NON_MATCHING` notes on functions that now match | Remove them; have `check.py` report a note on an `O` function |
| `drafts/INDEX.csv`: 16 rows for matched functions, one unindexed draft, five rows graded `match` | `drafts.py grade --write`, then promote the five and drop the 16; refresh `drafts/README.md` |
| 14 backticked instruction quotes in 8 sources, 109 in the docs | Reword in prose as each file is next edited (covered for new text by T7) |
| `src/game/UnkTU2668/UnkTU2668_Lua_ovb0211.cpp:128` | Keep, as faithful to the original; note at the declaration that the second buffer follows the first |
| `UnkNoArg` and `UnkLeftoverReg` | Keep one; they differ on x86-64 |

**Documents**

Refresh `docs/HANDOFF.md` with the merging session's one command (Q8), which fixes its counts and the two
header names that no longer exist. Remove the expired rule-freeze line from `CLAUDE.md:145`. Bring
`CONTRIBUTING.md:19-21` and `:147` in line with the generated-directory list and the `claude/*` prefix. Correct
"36 frozen samples" (48 exist) and add `-fno-strict-aliasing` to the compiler summary in `docs/reference.md`.
Mark Lua as vendored in `docs/references.md`. Date the README card's "Boots into gameplay".

---

## What this plan leaves alone

- S2 and Q1, accepted by the owner.
- The byte comparison itself, `check.py`'s object cache, `lost_matches.py`, the download pins, the batch
  tools' key handling and the port's gzip and manifest parsers: the review tested them and found them sound.
- The history: no game data, key, listing or credential in any of 90,885 file versions or 4,114 commit
  messages. S5 is the one exception.
