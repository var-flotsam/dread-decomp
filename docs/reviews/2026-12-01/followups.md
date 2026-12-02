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
| Tier policy | Owner, 2026-12-01: only a proof (the renaming walk or the symbolic proof) grants "verified equivalent". A pass of the emulator test alone no longer does; those rows become a tested figure reported as tier 3. **Applied in #856 (2026-12-02):** verdicts `proved` (detail names `walk` or `symbolic`) and `tested` replace `pass`; both proofs run by default, with the emulator test as a cross-check that a proof never overrides; rules version 6, every row re-judged. The one contradiction it found (0x7100d55920) was the emulator test's fault, fixed in #858 (rules 7, every row re-judged). The proved drafts are promoted (B4, #860; item 7). Rehashing digests (#798) is unaffected: it judges nothing |
| S4, deny rules that depend on argument order | **Done in #849 (2026-12-02):** contains-style deny rules for the Bash and PowerShell tools and a PreToolUse hook, `tools/hooks/bash_guard.py`, that reads the whole command; a convenience against mistakes, not a security boundary (`docs/maintaining.md`) |
| The effort sweep | **Done in #853 (2026-12-02):** 12 functions at low, medium and high effort; medium kept the most, and 7 of 12 high requests were cut off at `max_tokens`. `match_batch.py` now defaults to medium and reports truncation |
| The batch tools' default model | **Decided and done in #875 (2026-12-02):** owner: not Fable. `match_batch.py` defaults to `claude-opus-5-5`. On the same 12 clean-pool functions (K=4, medium effort) Fable 5.2 kept 3 for $0.81, Opus 5.5 kept 3 for $0.29, Sonnet 5.5 kept 1 for $0.09; `--model` still takes the others |
| Recording any-kind passes as functional; the emulator test's rules D and H | **Approved and done (owner, 2026-12-02):** the 71 rules-8 passes are recorded and marked functional (#874); rules D and H are implemented as RULES 9 (#876). Classes B, G and J stay strict |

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
   earlier call), while all 10 real verdicts it spot-checked were right. **#838 and #844** closed those holes
   and the next round's (alias offsets from traced accesses, directly addressed globals, void results
   compared; rules 4, then 5, every `pass` and `behaves` row re-judged: tested passes 137 to 97 to 126,
   proved 21 throughout), but the emulator test broke in every round. **#846** added a static proof for
   `order` pairs (`tools/dread/symbolic.py`) behind `equiv_test.py --symbolic`, off by default, with
   `--prove-only` as a dry run; it proved 78 of the 126 tested passes and no `fail` row. Round 4, by a fresh
   reviewer, broke it four ways (a lane-indexed commutation, register post-index write-back, references into
   the function's own body, both edges of a branch into one block) and found that unknown instructions were
   trusted; **#847** refuses all of them, with no real pair changing verdict. Round 5, by a fresh reviewer, is
   finished: the four breaks are closed, and two new ones are found: (a) the symbolic proof treats structure
   loads and stores with an immediate post-index as leaving the base unchanged, so overlapping stores can be
   swapped and proved; (b) in both proofs the self-reference check sees only the address an `adr`/`adrp`
   names, not one computed from it. It checked all 145,813 relocated pointers (none points into a function's
   interior) and 40 instruction-table entries. Its verdict: the walk can grant tier 2 now, with its
   assumption restated; the symbolic proof after fix (a). **V2 is done.** #851 closed round 5's two breaks
   (post-index structure accesses; addresses computed from an `adr`/`adrp`). Round 6 found a near address
   stored to memory and loaded back, and recursion through the function's own entry; #852 refuses both,
   fixed `ret_used` on cycles as a least fixed point, and stated the remaining assumptions. Round 7 found a
   result read by a virtual caller lost through a group answer; #854 applies the indirect-target floor across
   the group and added `abi_facts.py --check-result-used`. Both proofs held in round 7, and the tier policy
   is applied (#856). Its re-judging met one contradiction, a proof against the emulator test; **#858**
   found the test wrong (bytes the original copied from callee-saved save slots into a stack object passed to
   a call were not skipped as undefined) and re-judged every row under rules 7. **The re-judge-and-promote
   job is done:** #856 re-judged, #860 promoted 78 proved drafts (item 7). What remains is V3.
3. **S3.** Add `tools/equiv_test.py`, `tools/ref_check.py`, `data/equivalence.csv` and `data/global_names.csv`
   to `DECOMP_PATHS`, and `--no-renames` in both workflows, with a test that derives `check.py`'s import
   closure. The same rename blind spot is in `fakematch.py --base`: a file moved out of `drafts/` is skipped
   (seen on #807); fix it in the same pull request. **Done in #825** (2026-12-01): the closure test added 12
   more tools and 6 more data files to the list; of the `--base` tools only `fakematch.py` had the blind spot.
4. **V1.** Ratchet the unchecked relocation count (71,246 on 2026-12-01: 71,075 unresolved, 162 section,
   9 string); run `name_check.py --strict` on the runner; then shrink the set. **Done in part (2026-12-01):**
   the ratchet is in (#829: one ceiling per hand-written function and one total for generated code;
   `name_check --strict` runs on the runner and passes), and `__cxa_atexit` and `__dso_handle` now resolve
   (#837: 71,246 unchecked became 58,565; all 12,681 newly compared relocations matched). **#841** compares
   vtable references by class name where every reference agrees on one address, from at least 3 files, with
   a vtable's shape (`data/vtable_addresses.csv`, 7 classes, 17,707 references): 58,565 unchecked became
   40,872. Left: function-local statics and guards (about 34,200; no non-circular source yet), destructors
   through the GOT (about 4,950), the vtables of 105 classes (860 references: 76 referenced from too few
   files, and 29 placeholder class names that share 8 tables, which is a naming finding: two names for one
   class, or a class named where its base's table is used), and `switch` jump tables (an `adrp`/`add` to
   the function's own `.rodata` with no symbol; first met in #848, a ceiling raise for 0x710120ffc8).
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
   84 drafts did not build that day, 42 of them with stale rows). **B2 is done in #843**: four of the five
   byte-matching drafts held on a declaration reached `src/` as `O` (0x7100125a64, 0x7100662110,
   0x7100741aa8, 0x7100d36688) through one declaration or one layout each; 0x7100494c9c stays held (as the
   `bool` its caller shows it returns, it does not match). 47 drafts were repaired by spelling only, so the
   drafts that do not build went from 83 to 36. **B4 is done in #860** (2026-12-02): `drafts.py promote` is
   fast (a word lookup in place of `decl_check`'s alternation of every tracked name, and a per-file scan memo;
   about 0.6 s a draft); of 149 drafts proved by `equiv_test.py --drafts --prove-only`, 78 moved to `src/`
   with `proved` rows, 59 are held on their declarations and 9 were sent back to `drafts/` for declaration or
   layout reasons (each row's note says why). #862 then placed 12 of those; the rest are open (below, item (b)). On 2026-12-02
   `tools/drafts.py build-check` counts 2,262 drafts, 35 of which do not build.
8. The rest of the remediation plan in its own order (T2, T4, P1, S4 done in #849, S6; steps 3 and 4), and the
   speed plan's
   measurement table (A).
   **Done in #845:** V4 (`verify.py` fails on `check.py`'s exit status, not only on the lines it knows), T4
   (`setup.py` resolves links and refuses a source inside a destination, so it can no longer delete the dump
   it copies from) and S6 (no `${{ }}` inside a workflow's `run:` script; every action pinned by commit SHA).

## Open items from the 2026-11-28 to 12-01 session

- **Every matching pull request must commit its status rows.** Run `check.py --version 2.1.0 --update` and
  commit what it changes in `data/functions/`; CI fails "data/functions differs" otherwise. Several near-miss
  pull requests stalled on this on 2026-12-01 because their brief said to skip `check.py`.
- **The parked reflection work landed:** `CFilter`'s and `CEvaluator`'s names with the base trailing-pad rule
  (#840, `reflection-declared` 4,172 to 4,368) and `CComponent`'s members (#842).
- **Reflection blockers** (`refl_families.py --census`, first placeholder in reach). Two runs differed until
  #855 made the attribution independent of the hash seed; its stable counts, each function counted once under
  its first placeholder: `CActorComponent: pad_0x10` 1,520, `CBehavior: UnkRefCounted` 1,282,
  `CCharClassComponent: UnkCharClassEntry_ovb0127` 1,076, `name: UnkStrId` 612 (the engine's `CStrId` with a
  different destructor, kept as a placeholder by decision; notes in `build/reflread/RESUME.md`), and at the
  declaration level `attrs_0x70` (`CVariable`) 252.
- **Inlining attributes kept for now** (#818 to #821): 12 unneeded attributes stay because removing them
  exposes a declaration mismatch (`fn_71000875d0`, `fn_71000e0524`, `fn_71006cae2c`, `fn_710070d188`,
  `fn_7100719444`, `fn_7100c7ce14`, `fn_7100dfb050`, `fn_7100eeac18`, `fn_71010396a8`, `fn_710103a414`,
  `fn_710112d438`, `fn_71005bdf1c`); fix the declarations, then remove them. 52 stay inside types written out
  in several files. `fakematch`'s helper propagation does not pass on a helper's callees' kinds when the
  helper has a direct hit of its own (a small #810 defect).
- **Equivalence test:** 23 local-static drafts passed the emulator test since #809; under the tier policy a
  draft moves only on `proved` (#860 promoted those its proofs reached).
  Five inconclusive drafts contain code the original can never run; they need an unreachability proof.
  #844 judged 15 drafts (sent there by #838) as behaving, without writing them; their promotion as functional
  is a separate `drafts.py promote`. 2 rows in `src/` stay `inconclusive` on a differing result register
  (0x7100ed6448, 0x7101110e18), and `ret_used` over-counts for a caller of unknown result use (#838).
- **`drafts.py promote` took over an hour in #843.** Done in #860: about 0.6 s a draft (item 7).
- **New open items (2026-12-02):**
  - (a) **Done in #863 (2026-12-02):** `check.py` prints an `EQUIV-UNJUDGED` warning for a
    `NON_MATCHING(minor)` function with no row in `data/equivalence.csv` (330 functions on `main` when it
    merged; the first 10 are listed). A warning, not a failure. What to do with the functions it names: the
    new item below.
  - (b) #862 placed 12 of the 71 proved drafts #860 left. 59 remain in `drafts/`: 40 need a layout batch, 3
    are not ready, 7 have other declaration problems (the list is in #862's description), and the 9 sent back
    in #860 are untouched. 0x7100fc39b0 went back because its draft file is a copy of its whole unit; since
    #863 `drafts.py promote` holds such a draft. Open: the 59.
  - (c) **Done in #863 (2026-12-02):** the worst case stays at every request's whole output cap, the only hard
    bound (a lower figure by effort would not be a bound); the "likely" figure now depends on effort (low 5%,
    medium 25%, high 65% of the cap, measured from past runs; xhigh and max count the whole cap), and
    `build` and `submit` print the assumption.
  - (d) **Done in #867 (2026-12-02):** `fakematch.py`, the batch screen and `progress.py` now report an offset
    cast disguised as a member's address cast to a pointer type and then indexed or offset by a constant (an
    `offset-form` entry in `tools/dread/forms.py`; 13 functions newly flagged, headline 18.23% to 18.21%).
    Limits kept: arithmetic inside the cast's operand and a variable index are not flagged.
  - (e) **Done in #869 (2026-12-02):** `abi_facts.py --check-result-used` (#854) runs as a step of the
    self-hosted `check` job when a pull request changes the modules it loads (`ABI_PATHS`), and on every nightly
    and manual run: 0 differences on main over 102,993 functions; about six minutes locally, 8 min 24 s on the
    runner. Known gap: an address or size change in `data/functions/` does not trigger it on the pull request;
    the nightly does.
  - (f) **Done in #864 (2026-12-02):** the permuter pass over the minor functions tried 319 functions and
    matched 32; 17 are kept as byte matches, and 15 were declined because they matched only as steering text
    and stay minor. The 10 functions the tool skipped ("no body found") are **resolved in #867**: it now finds
    constructors by alias or declared address and one-line bodies, and says why it skips one. **Tried in #870
    (2026-12-02):** the four functions the body finder reads since #867 (0x710007fe68, 0x7101213858, 0x7100d42e94,
    0x7100d43390) got 20,000 tries each; none matched and none came closer. Six stay skipped with a printed
    reason (five aliases of the vendored sort; one empty body after an initializer list). Caveat kept: the
    alias write-back was not exercised, and for the alias case it would leave the note above the alias
    declaration.
  - (g) **Decided (owner, 2026-12-02) and done in #875:** the batch tools' default model is `claude-opus-5-5`
    (table above).
  - (h) The 338 minor functions with no verdict row have no registers-or-order difference (by kind:
    operations 183, control 110, conditions 24, calls 21), so they cannot reach `proved` under today's rules.
    **Tools done in #865** (`--shard` with `--minor`, a `.jsonl` written as verdicts are reached, `--resume`).
    A dry run on 2026-12-02 (`--any-kind`, four parts, 1 h 58 min, nothing recorded) gave 65 `behaves`
    (15,360 bytes), 54 `fail` and 219 that could not be judged (108 too little of the original's code ran; 24
    branches went one way only; 21 no definition in the IR; 17 too many memory accesses; about 40 unresolved
    symbols, mostly `std::__sort3`/`__sort4` instances and vtables), with no contradictions. By kind: behaves
    operations 42, control 14, conditions 5, calls 4; fail operations 24, control 24, calls 6; not judged
    operations 117, control 72, conditions 19, calls 11. Recording the 65 as functional means changing their
    mark and status `m` to `M`, which waits for the owner.
    **Triage of the 54 fails (2026-12-02):** 13 were real differences, fixed in #871 (two now match, ten stay
    minor and unjudged, one, 0x71000f4ebc, is marked major); 38 were faults of the test; 3 are unclear
    (0x7101103080, and two functions already marked major, 0x7100e0fc00 and 0x7100ed5a04). Three of the 54 were
    major functions in files with a minor mark (those two and 0x7100ee6d00): `--minor --unjudged` judges every
    non-matching function in such a file. The test's fault classes:
    - A. a recursive call is not recognised as a call to the same function, so its callee facts are unknown;
    - B. vector registers are compared as arguments of an unknown indirect callee that takes none;
    - C. a stack object's extent runs to the next address taken so far, so a neighbouring local is compared
      and overwritten;
    - D. the contents of an object are compared before the callee constructs or fills it;
    - E. the x8 result buffer's contents are compared before the call;
    - F. read-only data (UTF-32 literals, `static const` locals) is compared by address where the bytes are
      equal;
    - G. the callees-write model lets a callee rewrite memory it provably does not write (byte-matched
      helpers, values the original keeps in a register across the call);
    - H. a store to the x8 result moved across a call;
    - I. an overload resolved by bare name (the nothrow `operator new` taken for the plain one);
    - J. inputs C++ rules out (a bool holding a byte other than 0 or 1) and a helper the original inlines
      where ours calls it.

    State (2026-12-02): A, C, E, F, I, and the two parsing gaps behind about 40 "not judged" results
    (address-named aliases of template and sort instances the tool could not find in the IR; sort instances
    defined under a mangled name) are **fixed in #872** (RULES 8, every row judged again; 0x71001d48cc became
    inconclusive, a mutant passes too, and is marked major). **Rules-8 dry run** over the 336 minors with no
    registers-or-order difference: 71 `behaves` (19,044 bytes), 32 `fail`, 233 inconclusive. By kind
    (behaves/fail/inconclusive): operations 47/15/121, control 15/12/81, conditions 5/0/19, calls 4/5/12. No
    earlier pass was lost. Inconclusive: coverage 123, unresolved name 43 (mostly handle `operator=` helpers and
    `std::function` vtables), one-way branches 25, aliasing limits 24, other 12, a mutant also passes 6. Of the
    32 fails, 18 are an event before the original's fault; two are new and not yet read (0x710006deac, a stack
    argument differs at a call into nn::hid; 0x710010e470, a recursive call with a vector register differing).
    The 71 are **recorded as functional in #874** (owner approved, 2026-12-02). **D and H are implemented in
    #876** (owner approved): RULES 9, every row judged again, no verdict changed and no row needed either rule.
    None of the 32 fails passes; in six the first objection moved to a later one (0x7100d55484, 0x710023b580,
    0x71002b3828, 0x7100ec32c0, 0x71001cb604, 0x710086697c). The rest are mostly B (virtual-call callee sets,
    vector-register arguments) and G (the callee-write model). Limits of H: it rarely applies at a function's
    first call (the incoming result pointer is still in its register, which counts as visible), and a spilled
    result pointer counts as stored. **B, G and J stay strict;** sound versions of B and G are worth building
    only if the owner wants more functions through the emulator test. Next, in order: harness reach for the 233
    that cannot be judged (handle `operator=` helpers, `std::function` vtables, coverage); a layout batch for the
    40 held proved drafts; B and G as above; V3. Other "not judged" causes the triage noted: vtables not paired
    with the original's, local statics with no original guard or shared across units, our out-of-line helpers
    with no original address.
  - `journal_sync.py --dry-run` crashed on a cp1252 console (`UnicodeEncodeError`) when a description held a
    character that code page lacks. **Done in #863:** the tool prints UTF-8 on any console.
- **Held on a declaration:** 0x7100dccd90 (is `g_unk_71727bd298` a property name or an id? #843) and
  `fn_7100e711dc` (byte-matches, but its callee's `UnkIdWords4` is move-only and local to a `.cpp`; needs one
  shared copyable record type, #848). `name_check.py` reports one `INLINE-STATIC` case, `StaticZero_b152()`,
  defined in two files with different statics (#841; not failing `--strict` yet).
- **Lean kit (#848):** `declfile.py` runs past the shell's 120-second limit, so workers do not read its
  output; `prepare.py` does not read `drafts/INDEX.csv` (it queued 94 functions that already had drafts,
  without them); workers sometimes keep their last attempt rather than their best; some globals that should
  go through the GOT come out PC-relative (hidden visibility on a shared declaration is the likely cause);
  `test_batch_lean.py` reads the live `build/lean/config.json`; `worktree_setup.py`'s proof step runs under
  the system Python and the Ghidra project is not linked into a new worktree.
- **Near-miss tools** (#811 idiom search, #812 unit assembly, #813 permuter rewrites): both permuter hits came
  from moving a load, so a "move one load" rewrite is the likeliest next gain. Most remaining near-misses
  differ in block order, scheduling or commutative operand order, which source spelling does not decide.
- **Second machine:** setup and an overnight brief are in the main checkout's `build/coord/second-machine/`
  (local notes). The brief judges equivalence only and promotes nothing until V2.
- **API credit:** about $164 of the December $200 is spent (ledger `build/name_batch/ledger.csv`). The
  effort sweep (approved 2026-12-01) is done in #853: 12 functions at three levels for $7.47 in all (xhigh
  did not fit the pool's cap); medium is the default now.
- **Token-cost plan:** landed in #834 and measured in #848, the first lean run on it: a worker starts at
  about 8,400 tokens (about 70,000 before), the starts are 11% of the dollars, about 2.3 requests per graded
  attempt, $2.06 per matched KB and $0.61 a match (16 matches, $10.39 in all); the $5.00 stop line did not
  fire. Next: hand each worker its function's existing draft and make `declfile.py` fit the shell's limit.
