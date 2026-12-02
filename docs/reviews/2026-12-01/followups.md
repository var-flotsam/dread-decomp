# Follow-ups to the independent review of 2026-12-01

The review itself is in pull request #822 (`remediation-plan.md`, `development-speed-plan.md`; a draft the
owner reviews, not to be merged by a session). This page is the maintainer's response: what is decided, the
order of work, and the open items from the session that ran 2026-11-28 to 2026-12-01, so they survive the end
of that session. Finding codes (S1, T1, V2, ...) are the review's. Update this page as items land; delete it
when the list is empty.

## Decided

| Item | Decision |
|---|---|
| S1, the runner's fork guard | **Done, 2026-12-01.** The owner set fork pull request workflows to "Require approval for all external contributors" (read back through the API); `docs/maintaining.md` and `check-local.yml` now agree that the setting is the boundary and the job's `if:` a convenience. The dedicated runner account is not adopted (owner, 2026-12-01): the runner stays the signed-in user |
| S5, a user name in public history | Accepted as it is (owner, 2026-12-01: the name is anonymous). No history rewrite. The pre-push hook that runs the policy patterns over every pushed blob is still worth adding |
| F3, a second runner | Allowed, but the second machine is rarely on; register it with the same `dread` label so `check` jobs go to whichever runner is free. Its setup is optional |
| F1, merge `main` only on a conflict | Not adopted as written: on 2026-12-01 two pull requests, each green against a different `main`, merged into a tree that did not build (#782 with #800, fixed by #814). Use GitHub's merge queue instead, which tests each pull request combined with those ahead of it and needs no manual branch updates |
| G1, read 8,017 reflection functions by text | Not adopted. Text alone failed a strict read 11 of 20 (#738): the placeholders sit in member types and inline helpers. The strict rule of `tools/refl_families.py` (#745, #775, #784) stays; under it `reflection-declared` holds about 4,172 functions and has no passing read yet |
| The merge queue, the admin bypass | Neither changes (owner, 2026-12-01): the repository stays on the user account, where GitHub offers no merge queue, and the ruleset keeps its admin bypass. Merging is by the procedure in item 5 below |
| Session start cost (token-cost plan) | Owner, 2026-12-01: `CLAUDE.md` drops its command list (`docs/commands.md` is the index) and the expired rule-freeze line; `.claude/settings.json` turns off the claude.ai connectors and the plugins this project does not use (`claude-code-setup`, `claude-security`, `desktop-commander`). Skills and plugins synced from claude.ai can only be turned off per checkout, in the untracked `.claude/settings.local.json` (`syncClaudeAiSkills`, `syncClaudeAiPlugins`). The token-cost plan's own work (a corrected `usage.py`, a lean worker definition) is another session's pull request |
| New tier-2 verdicts | Held until V2 lands: `equiv_test.py` sorts instructions before comparing, assumes callees write nothing and pointers never overlap, so a load moved across a call can pass. No draft is promoted to tier 2 on a new verdict until then. Rehashing digests (#798) is unaffected: it judges nothing |

## Order of work

1. **T1, `rename.py --revert`.** It replaces every whole-word occurrence of the name's last component; bytes do
   not show the damage. The review counted 18 reverts; about 400 landed this week (#685, #694, #708, #715,
   #718, #720, #743, #795). Fix the tool (scope-limited rewrite, compiler-driven completion, `objsame.py` on
   the symbol table, a test with the `attr::Name` shape), then audit every revert since #685 for collateral:
   for each reverted name, find occurrences changed in the revert commit that were not the function's own.
   **The audit is done (2026-12-01): no collateral.** 11 revert commits (the list above plus #701, #705 and
   #707), 416 names, 1,843 rewritten occurrences, each line its old text with only the reverted identifier
   swapped. None of the names had a scope or a short last component (the shortest has 14 characters), so the
   whole-word rewrite met nothing else. **The tool is fixed in #827** (2026-12-01): a revert, and a rename
   from a readable name, rewrite only the function's own occurrences, completed by a syntax-only build and
   proven by identical objects. `tools/rename_global.py --revert` has the same defect for globals; its fix
   and the audit of past global reverts are in progress. **Done in #827 and #833 (2026-12-01):** the globals'
   tool is fixed too, and both audits found no collateral.
2. **V2, then V3.** Split "registers" from "order" in `asmdiff.py`; prove pure register renamings by a block
   walk instead of the emulator; harden the emulator for the rest (callees write reachable memory, overlapping
   pointers, coverage only from compared inputs, result shape from the IR, whole stack objects); add
   statement-order mutants to the calibration; raise `RULES` and re-judge every `pass` and `behaves` row.
   Then V3: the nightly runner re-judges verdicts, and the digest covers referenced read-only bytes.
   **Done in part in #830 (2026-12-01):** rules version 3; 165 `pass` became 158, 21 of them proved by the
   block walk; 94 `behaves` became 90; 3 functions that had passed now fail and went to `drafts/`. An
   independent adversarial read on the same day broke the proof (an `svc` ends the walk; two vector instruction
   forms treated as write-only; a pointer to a differing save slot; argument and result registers taken from
   our declaration instead of the original) and the test (stores moved across loads that overlap at offsets
   other than 0 and 8; partial sub-word overlap; two equal pointers read from memory; a local escaped in an
   earlier call), while all 10 real verdicts it spot-checked were right. A follow-up is in progress on branch
   `claude/v2b-equiv-holes`; the hold on new tier-2 verdicts stays until it lands and a second read passes.
   V3 is not started.
3. **S3.** Add `tools/equiv_test.py`, `tools/ref_check.py`, `data/equivalence.csv` and `data/global_names.csv`
   to `DECOMP_PATHS`, and `--no-renames` in both workflows, with a test that derives `check.py`'s import
   closure. The same rename blind spot is in `fakematch.py --base`: a file moved out of `drafts/` is skipped
   (seen on #807); fix it in the same pull request. **Done in #825** (2026-12-01): the closure test added 12
   more tools and 6 more data files to the list; of the `--base` tools only `fakematch.py` had the blind spot.
4. **V1.** Ratchet the unchecked relocation count (71,246 on 2026-12-01: 71,075 unresolved, 162 section,
   9 string); run `name_check.py --strict` on the runner; then shrink the set. **Done in part (2026-12-01):**
   the ratchet is in (#829: one ceiling per hand-written function and one total for generated code;
   `name_check --strict` runs on the runner and passes), and `__cxa_atexit` and `__dso_handle` now resolve
   (#837: 71,246 unchecked became 58,565; all 12,681 newly compared relocations matched). Left: vtables by
   class name (about 18,550; the game has no RTTI for these classes; in progress: addresses derived from
   unanimous references), function-local statics and guards (about 34,200; no non-circular source yet), and
   destructors through the GOT (about 4,950).
5. **No merge queue; merge by procedure** (closed 2026-12-01), and the second runner when that machine is on
   (F3). GitHub offers merge queues only on repositories owned by an organization, and this one belongs to a
   user account; the owner keeps it there, and keeps the ruleset's admin bypass. That bypass applies silently
   to a plain `gh pr merge --merge`, which is how #782 and #800 merged while behind `main` (40 of the 88 most
   recent rule evaluations on `main` were bypasses). So the procedure is the safeguard: one pull request at a
   time, update the branch, wait for all three checks, and merge only when `mergeStateStatus` is `CLEAN`, with
   `--match-head-commit` (`CLAUDE.md`, "Pushing and merging"; `docs/maintaining.md`, "Bypass").
6. **Q2's missing kinds.** `fakematch.py` has gained `inlining` (#777), `union` (#784), inline-helper
   propagation (#810) and `tag` (#817); still missing are untyped stores (decide them explicitly), uncommented
   `goto`, and offset access through a helper such as `At<T>(self, 0x..)`. **Done in #831** (2026-12-01):
   `offset-form` 1,055 functions, `offset-helper` 69, `goto-no-comment` 279, `fixed-store` 738 (every
   fixed-size `__builtin_memcpy`, genuine bit casts included, behind `progress.COUNT_FIXED_STORES`;
   variable-size ones stay report-only); the #810 propagation defect is fixed. The headline went from 20.99% to
   18.16% as measured on that branch.
7. **Speed plan B1 to B3.** Promote the drafts graded as matching; clear the drafts held on a declaration
   (`drafts/INDEX.csv` names what holds each); repair the drafts that no longer build, grouped by first error.
   **B3 is done in #828** (2026-12-01): 212 of 254 build again; 42 need real rework (each row's note says
   why), one repaired draft byte-matches (`0x710094b548`, to promote) and 19 differ in registers or order only.
   Then B4 with the V2 proof. **B1 is done in #835** (2026-12-01): 1 promoted, 16 pruned; the review's 5
   "graded as matching" are all held on a declaration. **B3 is also done in #836** (`drafts.py build-check`;
   84 drafts did not build that day, 42 of them with stale rows). B2 is in progress on
   `claude/b2-held-drafts`.
8. The rest of the remediation plan in its own order (T2, T4, P1, S4 done in #849, S6; steps 3 and 4), and the speed plan's
   measurement table (A).

## Open items from the 2026-11-28 to 12-01 session

- **Every matching pull request must commit its status rows.** Run `check.py --version 2.1.0 --update` and
  commit what it changes in `data/functions/`; CI fails "data/functions differs" otherwise. Several near-miss
  pull requests stalled on this on 2026-12-01 because their brief said to skip `check.py`.
- **Parked, unpushed work** in two worktrees (verify before use; notes in `build/reflread/RESUME.md`):
  - `%USERPROFILE%/repos/dread-wt-reflread-e`, branch `claude/refl-component-members`: `CComponent`'s
    owner, last update time and debug flag. Frees nothing alone; the next blocker is `CActorComponent`'s pad.
  - `%USERPROFILE%/repos/dread-wt-reflread-f`, branch `claude/refl-filter-members`: `CFilter`'s name,
    and a `gen_classes.py` rule that stops padding a base's trailing gap when every derived class's first
    member lands there by alignment (17 pads removed, one blocking 95 functions). Needs `gen_reflection`,
    `verify.py` and the census.
  - Both are being verified (in progress, 2026-12-01).
- **Reflection blockers** (`refl_families.py --census`): `name: UnkStrId` (593; it is the engine's `CStrId`
  with a different destructor, kept as a placeholder by decision, investigation notes in RESUME.md),
  `CBehavior: field_0x10`, the `CCharClassComponent` entry type, `CParams: pad_0x8`, `CFilter: pad_0x8`.
- **Inlining attributes kept for now** (#818 to #821): 12 unneeded attributes stay because removing them
  exposes a declaration mismatch (`fn_71000875d0`, `fn_71000e0524`, `fn_71006cae2c`, `fn_710070d188`,
  `fn_7100719444`, `fn_7100c7ce14`, `fn_7100dfb050`, `fn_7100eeac18`, `fn_71010396a8`, `fn_710103a414`,
  `fn_710112d438`, `fn_71005bdf1c`); fix the declarations, then remove them. 52 stay inside types written out
  in several files. `fakematch`'s helper propagation does not pass on a helper's callees' kinds when the
  helper has a direct hit of its own (a small #810 defect).
- **Equivalence test:** 23 local-static drafts pass since #809, but are not promoted (tier-2 hold above).
  Five inconclusive drafts contain code the original can never run; they need an unreachability proof.
- **Near-miss tools** (#811 idiom search, #812 unit assembly, #813 permuter rewrites): both permuter hits came
  from moving a load, so a "move one load" rewrite is the likeliest next gain. Most remaining near-misses
  differ in block order, scheduling or commutative operand order, which source spelling does not decide.
- **Second machine:** setup and an overnight brief are in the main checkout's `build/coord/second-machine/`
  (local notes). The brief judges equivalence only and promotes nothing until V2.
- **API credit:** about $164 of the December $200 is spent (ledger `build/name_batch/ledger.csv`).
- **Token-cost plan:** its work is pull request #834 from another session (a corrected `usage.py`, which
  over-counted by about 1.8 times; a lean worker agent definition; a per-wave stop).
