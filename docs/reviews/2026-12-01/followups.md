# Follow-ups to the independent review of 2026-12-01

The review (a remediation plan and a development-speed plan) was never merged: it is in pull request #822,
closed unmerged by the owner on 2026-12-02, and on its branch `claude/independent-review-2026-12-01`, kept for
reference. **This page carries everything still to change**, so it can be read without #822. Finding codes (S1,
T1, V2, ... in the remediation plan; A, B1 to G3 in the speed plan) are the review's; the review's "low items"
have no codes and are named here by file. Line numbers in the review were from commit `1a574c1f` (#815) and have
drifted; this page names files and behaviour instead. Update it as items land; delete it when "Still open" is
empty.

Audit of 2026-12-02: every finding and plan item of both documents was checked against `main` at 3e76b8f2c
(#877), by reading the cited code, not only this page's earlier wording. Sizes are rough: minutes, hours, a
pull request (a day or two), a batch (a run of several pull requests).

## Still open

In the review's own step order (remediation steps 1 to 5, its low items, then the speed plan). The speed plan
asked for T2, T3, T5 and T6 before the next large API run; all four are done but the IR check of T2 and the
memory limit of T6 (#881).

| Code | Finding (where, what) | State | What is left | Size |
|---|---|---|---|---|
| T2 | The model-output screen (`FORBIDDEN` in `tools/match_batch.py`) has no IR-level check: inline asm, volatile accesses and new inlining attributes are not recognisable in the object the tools hold | partly done: the spellings, directives, digraphs, trigraphs, raw strings, digit separators and a `// build-flags:` line are refused, one shared definition in `tools/dread/forms.py` (#881; "Closed") | The IR check: a second compile of each candidate with `-S -emit-llvm` (about doubling harvest compile time) and a scan for `asm sideeffect`, `module asm`, `volatile` loads and stores and `alwaysinline`/`noinline`/`optnone` attributes the replaced text's IR does not have; `progress.py` reading the shared spellings (it counts `fakematch`'s kinds, which do); `__builtin_expect` and `__builtin_unreachable` are not screened (not in the review's list) | a pull request |
| V1 | `tools/asmdiff.py` counts a relocation whose symbol resolves to no original address as unchecked, never a mismatch, so a matched function can name a wrong static, vtable or table | partly done: ratchet (#829), `name_check --strict` on the runner (#829), `__cxa_atexit`/`__dso_handle` (#837), vtables by agreement (#841); 71,246 unchecked became 40,872 | Function-local statics and their guards (about 34,200; no non-circular address source yet; #922 verifies a sound subset, item (p)); destructors through the GOT (about 4,950; the `CStrId` and `CFilePathStrId` destructors verify through `data/special_copies.csv` since #940 and #942, the rest are item (z)); 105 classes' vtables (860 references: 76 from too few files, 29 placeholder names sharing 8 tables, a naming finding); `switch` jump tables (an `adrp`/`add` into the function's own `.rodata` with no symbol, first met in #848 for 0x710120ffc8); one line per remaining unresolved name in hand-written code (`check.py` prints `UNCHECKED` only per function over its ceiling; the review's fallback to a unique last name component is in `check.target_resolver` already); the owner's rewording of `CLAUDE.md`'s "every callee, global and GOT slot ... must be the original's", which still reads as if all were checked | a batch |
| T6 | Model output is compiled with no memory limit (`match_batch.py` candidate compiles, `drafts.py` grading) | partly done: the time limit is done, with the process tree killed (#881; "Closed") | A memory limit: on POSIX one `setrlimit` in the child, on Windows a job object through the Win32 API; one system only would make a grade depend on where the harvest ran. Template-depth and constexpr flags were not added (Clang's defaults bound them; the time limit covers the rest) | hours |
| T9 | Generated output depends on tree state: `gen_clones.py` cuts `src/clones/` by count (one candidate more moves every later boundary); `gen_statics.py` reads its own previous output as input | open | Cut by address range as `gen_lift.py` does; compute statics' candidates from the binary and the function list only; a nightly regenerate-and-compare | a pull request |
| Q3 | Inline functions with conflicting definitions: compiled without inlining, about 21 inline symbols have different code in different objects (106 sources); at `-O2` nothing shows | open: no check exists | A nightly hosted check that compiles without inlining, hashes every weak function and ratchets the count; bring it down with internal linkage or one header definition, proved by `check.py` | a pull request |
| Q4 | `decl_check.py` scans hand-written files only; about 1,857 hand declarations of generated-defined functions differ in parameter count and 1,118 in return kind, 171 of them in files that call the function | open | Give `decl_check.py` the generated definitions as a second source, report the figure, fail a pull request that adds one; fix the 171 calling sites first | a pull request |
| Q6 | One layout per object holds only in name: most hand structs are `.cpp`-local views with batch or address suffixes (`CEmmyAIComponent`: 27 views over 39 functions); few have size or offset assertions | open | A freeze check (no new view struct in a class directory that has a class header); the reduction rides on class batches (C4) | hours for the freeze |
| Q7 | Barriers and `goto`s without their comment: `fakematch.py` counted 283 uncommented barriers in 132 files and 465 uncommented `goto`s (2026-12-02); `--strict` is not in CI | partly done, #895: 2 unneeded barriers removed, 87 comments written from a compile without the barrier, and `fakematch.py --ratchet --base` in the `policy` job fails a rise in the total of uncommented barriers or `goto`s written in hand-written sources | 56 uncommented barriers written (55 under `src/`, 1 in `include/base/file/UnkFileDevice.h`; 6 in headers or macros `--unneeded-barriers` does not try); 206 uncommented `goto`s, each needing a reading of why the original plausibly had it; `--strict` in CI once the count is zero | a pull request |
| Q8 | Stale derived files and files near the 1 MB limit | partly done: the journal is rolled over by hand (`docs/JOURNAL_through_2026-11-22.md`, `..._2026-11-24.md`, `..._2026-12-02.md`, the last on 2026-12-05 at 981 KB, which left `docs/JOURNAL.md` at about 300 KB before that round's entries); one refresh command, `tools/refresh.py` (#896, first used for the round of #895 to #905) | `journal_sync.py` rolling the journal by itself; `data/names.csv` (741 KB) split by address range. Over 600 KB on 2026-12-01: `data/names.csv`, `docs/JOURNAL.md` (688 KB then, larger after this round), `data/functions/main_0c.csv` (650 KB) and both rolled journals (809 and 745 KB) | a pull request |
| Q9 | Files by unit: 2,175 of 7,559 hand-written sources are still `fn_<addr>.cpp`; address-slice directories remain (`src/game_lo/`, `game_hi/`, `game_s*`, ...); units under both `UnkTU<N>` and `UnkUnit<N>` | open, no campaign | Each class batch moves its files with `tools/unit_move.py` | none of its own |
| Low: `tools/trymatch.py`, `tools/equiv_test.py` | Objects named by stem collide (`--obj-dir` is the workaround); `equiv_test.py --write` rewrote `data/equivalence.csv` with no lock | partly done: the table lock, #896 (`data/equivalence.csv.lock` around `--write`, `--write-from`, `--prune --write` and `--restamp --write`) | Take the run lock; name objects by path. (`port_addresses.py`'s part is on hold) | hours |
| Low: `tools/equiv_test.py`, one function's memory | Since #904 a process releases each function's runs once its verdict is recorded and returns to about 1.25 GB, but one function can still hold several GB while it is judged (5 GB for one 220-byte draft); the three drafts the 2026-12-03 sweep skipped (0x710006981c, 0x7100debf3c, 0x71006ebca4) probably stopped on this | done: per-function limits by a supervised worker process (#912, `--max-memory-mb`, `--max-seconds-per-function`; a limit verdict is `inconclusive` and never written); the 304 drafts no sweep had judged were swept with them (#918). Three drafts need more than 10 GB and were left out (0x7100d4db00, 0x71009ebbd8, 0x7100c8dde4) | A lower peak: compare each hardened run as it is made, or store its events more compactly (#912, "No peak reduction"); its own change | hours |
| Low: `drafts/` index | `drafts/base/global/CRntVector/AssetName_pilot.cpp` has no row in `drafts/INDEX.csv` (2,250 files, 2,249 rows) | partly done: the 16 rows of matched functions and the five matching drafts were settled in #835 and #843; #883 left the pilot unindexed on purpose: it is not one function's draft but a pilot instantiating six `CRntVector<AssetName>` members, five of which match in `src/` now, and the index holds one draft per address, so filing it would replace the draft of the sixth (`InsertMove`, 0x710001ead8), whose note already points at it | Delete the pilot once 0x710001ead8 is settled, or leave it; refresh `drafts/README.md` | minutes |
| Low: instruction quotes | Backticked instruction quotes in some sources and docs | open, ongoing | Reword in prose as each file is next edited (T7 covers new text) | none of its own |
| Low: `src/game/UnkTU2668/UnkTU2668_Lua_ovb0211.cpp` | The formatter writes past its 0x400-byte buffer into the bytes after it, as the original does | open | Keep the code; say at the buffer's declaration that the second buffer follows it | minutes |
| Low: `UnkNoArg` and `UnkLeftoverReg` | Two types for the same purpose (`include/base/UnkNoArg.h`, `include/UnkLeftoverReg.h`, named in 32 files); they differ on x86-64 | open | Keep one | hours |
| A | No weekly measurement of output: matched KB, clean points, pull requests by kind, drafts filed and resolved, merges of `main`, dollars per matched KB | open: `tools/daily.py` gives matched, clean, untouched and drafts by day; the rest is not built | Add the pull-request classification and the dollar column to `daily.py` (or a sibling) and print it in the merging session's refresh; the owner then sets a split of sessions | a pull request |
| B4 | Cash in the registers-or-order drafts and unverified minors with the V2 proof | partly done: proofs in place (V2), 78 proved drafts promoted (#860), 12 more placed (#862), 17 (#890 to #893); a regrade and permuter pass matched 6 drafts into `src/` and proved no new one (#898); 10 proved and 31 functional held drafts landed by reconciling declarations (#905) | The held groups #905 lists, item (b) below; the drafts still graded registers or order (215 after #898's regrade, less what has since landed); minors with no verdict (item (h) below) | a batch |
| B5 | Drafts that build but the equivalence test cannot judge | partly done: the histogram exists for the 336 minors (item (h)); harness faults A, C, E, F, I fixed (#872); #884 resolved the names of 43 of them (member `operator=` comments, clone instances, in-object helpers, crosswise statics: 28 now stop on coverage or alias limits instead of a name, none became `behaves`) and #885 triaged nine minor-marked fails (one real difference fixed, eight faults of the test); #888 (RULES 11) models the six libc calls (class G, narrow) and fixes four more faults (an out-parameter fill wider than its object, an escaped object's extent, an empty literal anchored to another table's string, a self-call's argument registers). It produced no new pass: of the seven functions triaged, six are now inconclusive on coverage or an access limit, and 0x710013b0e0 still fails on a stack slot reused for a second object, which stays strict. Two rows went from `behaves` to inconclusive as a result (0x71001323d0, 0x7100ebc7f0) | Eight still unresolved for want of a name or annotation (two `std::function` vtables, `UnkDefaultAllocator`, `UnkRecord58` and `UnkLocalQuery` vtables, the inline `CStrId` destructor, two declarations in `0x7100227448`'s file; a one-line annotation each would do); coverage and alias limits for the rest of the 233; the one fault class left of #885's (a stack slot reused for a second object: 0x710013b0e0, 0x710027563c); the same histogram over the 2,000-odd building drafts | a pull request |
| B6 | Near-miss drafts retried only with something new | open, ongoing: `idiom.py` (#811), unit assembly (#812), permuter rewrites (#813) exist | A "move one load" permuter rewrite (both permuter hits came from one); then retries with it | a pull request |
| C1 | The handoff's blocker callees (each the one unmatched callee of 15 to 38 functions), in whole-unit files with the strongest session | open | Do them | a batch |
| C2 | Sibling pools: rank virtual-slot families with a matched member by unmatched bytes, batch by family | open; measure first | The census, then batches | a batch |
| C3 | Finish units with one or two functions left (475 units, about 585 KB at review time) | open | Batch by unit, smallest remainder first | a batch |
| C4 | Class batches (one header first, then all of the class's functions), run as a comparison, ten units each way | open | The comparison; it also carries Q6 and Q9 | a batch |
| C5 | Helpers first for large functions: rank repeated windows among undecompiled functions | open; measure first | Run `idiom.py`'s abstraction over undecompiled code; write the top helpers once | a pull request |
| D | A recipe for functions of 512 bytes to 4 KB (model above 600 bytes, size-scaled budget, starting text, three per worker, whole-unit placement), then widen the standing batch shape | partly done: default effort medium (#853), default model `claude-opus-5-5` (#875); the 1-4 KB pilot ran (owner, 2026-12-04) as two lean arms, #902 (Opus) and #903 (Sonnet): 7 matched and 1 registers-only (later matched) of 71 attempted, 6 in 36 from the similarity sample against 1 in 35 at random; Sonnet $2.61 and Opus $7.02 per matched KB against the $5.00 line | Queue this size band by similarity only (`prepare.py --order nearest`); the Opus arm's 7 unattempted functions stay queued in its run; a starting-text pilot (from a draft against from the listing) not run. API batch runs are off for December (owner, 2026-12-04): subscription agents only | a batch |
| E1 | Workers' fixed start cost | partly done: the lean worker starts at about 8,400 tokens, was about 70,000 (#834, measured in #848) | The thin API loop with one grade tool and a cached prefix was not built; decide whether it is still worth it | a pull request |
| E2 | `match_batch.py` loses requests cut off at the output cap | partly done: truncation reported, medium effort default (#853); a cut-off request is asked again by the next build (the `asked_before` low item, #881) | Stream with a large cap and resend a cut-off request automatically | hours |
| F2 | One pull request per naming run; names files split by address range | open | Practice for naming runs; the split is Q8 | with Q8 |
| F4 | Hand out units, not functions, across sessions | partly done: lean workers take several functions of one unit | A coordinator that assigns whole units to sessions | a pull request |
| G2 | Finish the reflected class declarations the reflection family waits for | open, ongoing: `CFilter`/`CEvaluator` (#840), `CComponent` (#842); blockers below | The blockers under "Reflection blockers" | a batch |

### On hold with the port

The port is on hold until 95% of the code matches (owner, 2026-11-17); these are queued, not verified beyond
their files still existing.

| Code | Finding | Size |
|---|---|---|
| P1 | The original's spin-forever guard, written `if (cond) for (;;) {}` (about 200 places), is deleted by Clang 18 at `-O2`; `port/CMakeLists.txt` and `tools/port_sweep.py` lack `-fno-finite-loops -fno-delete-null-pointer-checks -fwrapv` (only `port_lift.py` has the last two). The review put it in step 1 because the sweep runs in CI; adding the flags and a canary is a few lines if the owner counts it as keeping the sweep honest rather than port work | hours |
| P2 | No job builds `port/runtime/src`, `port/nvn/src` or the check programs; `port_link.py` builds with `-w`; CMake and `port_link.py` disagree on flags and sources | a pull request |
| P3 | `port/runtime/src/loader.cpp`: a bounds check that wraps near 2^64, thunks counted and written in different passes | hours |
| P4 | `port/runtime/src/webm.cpp`: an element bounded by the file, not its parent | minutes |
| P5 | `port/nvn/src/texture.cpp`: a sampler destroyed at once when its pool slot is reused | hours |
| P6 | `port/runtime/src/fs.cpp`: a path component can hold `..\`, a drive or a share on Windows | hours |
| P7 | `tools/port_link.py`: a by-value aggregate matches anything; only one mismatch kind traps | a pull request |
| Port low items | Event lock after notify (`os.cpp`); texture sizes against device limits; mount-root deletion and `fclose` (`fs.cpp`); per-thread alternate signal stack (`fault.cpp`); operand count (`port/nvn/include/nvn_shim/spirv_scan.h`); the two BGRA mappings; the ready flag before device destruction; the container as non-root without network; `port_addresses.py`'s run lock; the Windows port-sweep target | each minutes to hours |
| G3 | A readable mode of the lifter for short lifted functions (the lifter is port work) | a pull request |

## Closed

| Code | How |
|---|---|
| S1 | Done, #826 (fork workflows need approval for all external contributors; documents agree). Dedicated runner account not adopted (owner, 2026-12-01) |
| S2, Q1 | Accepted as they are (owner, 2026-12-01: the gates defined by the pull request they gate; `src/lifted` stays public) |
| S3 | Done, #825 |
| S4 | Done, #849 |
| S6 | Done, #845 |
| T1 | Done, #827 and #833; the audits of past reverts found no collateral |
| T4 | Done, #845 |
| V2 | Done, #830, #838, #844, #846, #847, #851, #852, #854; tier policy applied in #856, #858 |
| V4 | Done, #845 |
| Q2 | Done, #831 (offset forms, offset helpers, uncommented `goto`, fixed-size stores counted) and #867 (member address cast then indexed); its sub-family read of reflection text is not adopted (G1) |
| Low: `CLAUDE.md`'s rule-freeze line | Done, #832 |
| Low: "36 frozen samples" in the docs | No longer in `docs/` (gone in passing) |
| B1 | Done, #835 |
| B2 | Done, #843 (0x7100494c9c, 0x7100dccd90 and `fn_7100e711dc` stay held, below) |
| B3 | Done, #828 and #836 (`drafts.py build-check`) |
| E3, E5 | No change needed (single-shot work stays on the batch API; reference matches stay at three) |
| E4 | Done: the lean coordinator reports dollars per matched KB with a stop line (#834, #848); `match_batch.py` per band |
| F1 | Not adopted (see "Decided") |
| F3 | Decided: allowed, optional (see "Decided") |
| G1 | Not adopted (see "Decided") |
| T2 (all but the IR check) | Done, #881: the screen refuses `__asm`, `__volatile__`, `__attribute(...)`, `_Pragma`, `__pragma`, every directive but a project `#include` (also as a digraph, trigraph or after a line continuation), digraphs and trigraphs, raw strings, digit separators and a `// build-flags:` line; one definition of the spellings in `tools/dread/forms.py`, used by the screen and `fakematch.py`; no new hit over `src/` and `drafts/`. The IR check stays open (see above) |
| T3 | Done, #881: a second harvest recognises a match an earlier one wrote, each draft is indexed with its row at once (`drafts.add`), a draft file without a row gets its row, and `drafts/INDEX.csv` is replaced whole by a rename; tests include the review's harvest-twice case |
| T5 | Done, #881: every kind's pool cap is one table (`name_batch.KIND_CAPS`) checked in `cmd_submit` under the submit lock whichever tool submits, and the already-submitted check is inside the lock. Left, a design point: the ledger stays per clone, `build/name_batch/ledger.csv`. Moving it to a per-user folder keyed by repository takes the path in `name_batch.STATE`/`LEDGER`, a one-time move of the ledger and run folders, `SubmitLock` beside it, the docs that name `build/name_batch/`, and a decision whether run folders are per user or per clone; reconciling with the API's batch list before a submit would cover a second machine as well |
| T6 (the time limit) | Done, #881: `tools/dread/limited.py` runs a compile with a time limit and kills the whole process tree past it, recorded as "did not compile in N s (killed)"; used by `match_batch.py` and `drafts.py` (`--compile-timeout`, default 60 s; measured median 0.12 s, longest 1.52 s over 2,444 candidate compiles). The memory limit stays open (see above) |
| T7 | Done, #879: `tools/policy_check.py` refuses even one line of a listing (an address in the game's range or a `0x` offset, optional encoding bytes, a known AArch64 mnemonic with an operand), also behind a comment marker; the whole tree has none. Not caught on purpose: a bare hex number in a comment, a single quoted instruction in prose with no address in front, prose that wraps after an address |
| T8 | Done, #879: `coord.py file` resolves the path a worker names (symlinks and `..` included) and accepts it only as a `.cpp` inside the folder of the job's own target file |
| V5 | Done, #880: `tools/fnlist_check.py`. Hosted (`--base`, `policy` job): the table's shape, and no row added, removed, resized or moved into or out of `L` against the base unless the pull request also changes the generator or its tracked inputs, or adds a row to `data/function_list_changes.csv`. Self-hosted (`--version`, every `check` run; `--derived` when the generator's paths change and nightly): every address and size is the one the generator derives from the dump, and every byte no row covers is padding, the module header or the PLT header. No disagreement on `main`; the history of 654 commits showed no address or size ever changed after the first generation |
| V6 | Done, #886 (RULES 10): the `behaves` gate fails closed. Only a rejected mutant is evidence; `behaves` needs no survivor and at least 4 rejected mutants, or a small body (fewer than 4 distinct mutants build to other code, all rejected, at least 2). Tool faults fixed (no body found, every mutant failing to build, every mutant unjudged for want of P-code) and stronger mutant kinds. Every `behaves` row judged again: 146 became 111, 35 fell, 25 marks went back to `NON_MATCHING(minor)` and 10 functions back to `drafts/` |
| V3 | Done, #889, but switched off until the owner says so: the digest is "a2" (every read-only range a function's relocations reach, by bytes and by how it reaches them; `equiv_test.py --restamp` moved all 461 rows, none refused) and `tools/equiv_audit.py` re-judges the committed verdicts nightly and on a pull request's changed rows (a worse fresh verdict fails; a `tested` or `behaves` row that comes back inconclusive gets one more pass at twice the budget; a `proved` row has no allowance). Both workflow parts run only when the repository variable `SELF_HOSTED_EQUIV` is `true` and two oracle cache files are in the runner checkout's `build\port` (`docs/maintaining.md`, "The nightly re-judge"); neither has run yet, and the owner kept it off on 2026-12-03. The design is the coordinator's (`docs/reference.md`, "Decisions made") |
| Q5 | Done, #883: `fakematch.py --unset` passes `-Wconditional-uninitialized`; a file that does not compile prints `UNSET-NOT-COMPILED` and fails `--strict`; `fn_710021e874` fixed (it was a real error), `fn_71000312c4` initialised, the inline `SlotOrNode` marked as unset in the original. Generated sources are still not scanned (28 reads in `src/lifted/`, 1 in `src/reflection_statics/own_00.cpp`: generator work) |
| Low: `tools/journal_sync.py` | Done, #882: inserts after the marker whatever follows it and exits with a message when entries were found but none inserted |
| Low: `tools/name_batch.py` apply, `make_client` | Done, #881: the name goes to `rename.py` after `--` and a name starting with `-` is refused; `make_client` removes every `ANTHROPIC_*` variable while the client is built and passes `base_url` explicitly |
| Low: `tools/match_batch.py` (`asked_before`) | Done, #881: a fetched run counts only answered requests as asked; errored, expired, cancelled and cut-off ones are asked again |
| Low: `tools/drafts.py promote --verdicts` | Done, #881: a verdict is taken only when its digest is one of the code the draft compiles to now |
| Low: `tools/verify_dump.py`; `tools/nso.py`, `tools/nso2elf.py`; `tools/setup.py` manifest; `tools/ref_check.py` | Done, #882: a missing module, an unreadable module or a segment with no hash flag fails; malformed headers are refused before allocation; the manifest is sorted by `manifest_order` (the order the committed `manifest_sha256` was computed in, which stays valid); a note names an import as a whole word |
| Low: documents | Done, #882: `CONTRIBUTING.md` (generated list, `claude/` prefix), `docs/reference.md` (compiler flags), `docs/references.md` (Lua vendored), the README card (the date of the last boot, through `status_card.py`) |
| Low: `tools/asmdiff.py` (`NAME_RE`) | Done, #883, narrower than the review asked: `fn_<addr>` must be a whole length-prefixed identifier of the mangled symbol in any scope, or a whole tag ending in `_fn_<addr>`; the strict last-component rule would have unmapped 9,717 matching functions (template instances named through a tag). It maps every one of 103,335 compiled functions as before. `port_link.py` (on hold) still uses the old search |
| Low: unsigned-long literals; headers that do not compile alone | Done, #883: the five files use `u64`; `UnkLanguageText.h` includes `CEvent.h`; the other two headers compile alone already |
| Low: `NON_MATCHING` notes on matching functions | Done, #883: `check.py` warns `NOTE-STALE` when the file carrying the note compiles the function to a match; the nine it found are removed |
| V7 | Done: the diff-cache key (#841), and orphans (#896): after a run in which every source compiled, `check.py` prunes each cached result whose source is in no worktree, not on `origin/main` and not in this checkout (`tools/dread/check_orphans.py`), and `progress.py` counts a cached result only when this checkout has its source |
| S5 (the hook) | Done, #896: `tools/hooks/pre-push` runs `policy_check.py --push` over every blob a push adds, and the `policy` job runs `policy_check.py --commits` over every commit of a pull request |
| F5, Q8's refresh command | Done, #896: `tools/refresh.py` (and `--check`); the rest of Q8 stays open |
| Low: `tools/pcode_emu.py` (`read`) | Done, #896: checked against the cached P-code (only `INT_RIGHT` of -1, a 64-bit `bfxil #0`, behaved differently, and no recorded verdict's function or cached object contains one, so no RULES raise); `read()` and `read_quiet()` mask |
| Low: `equiv_test.py`'s table lock | Done, #896 (the object-naming half stays open, above) |
| Lean kit (#848's items, part) | Done, #899: `prepare.py` puts each queued function's draft in its context by default; `test_batch_lean.py` no longer reads the live `build/lean/config.json`; verifier files are hashed and a changed one refuses to grade; a resubmitted text is not graded twice |

## Decided

| Item | Decision |
|---|---|
| S1, the runner's fork guard | Done, 2026-12-01: the owner set fork pull request workflows to "Require approval for all external contributors" (read back through the API); `docs/maintaining.md` and `check-local.yml` agree that the setting is the boundary and the job's `if:` a convenience. The dedicated runner account is not adopted (owner, 2026-12-01): the runner stays the signed-in user |
| S5, a user name in public history | Accepted as it is (owner, 2026-12-01: the name is anonymous). No history rewrite. The pre-push hook is still worth adding ("Still open") |
| F3, a second runner | Allowed, but the second machine is rarely on; register it with the same `dread` label so `check` jobs go to whichever runner is free. Its setup is optional |
| F1, merge `main` only on a conflict | Not adopted: on 2026-12-01 two pull requests, each green against a different `main`, merged into a tree that did not build (#782 with #800, fixed by #814). Merging is by procedure instead (item 5) |
| G1, read 8,017 reflection functions by text | Not adopted. Text alone failed a strict read 11 of 20 (#738): the placeholders sit in member types and inline helpers. The strict rule of `tools/refl_families.py` (#745, #775, #784) stays; under it `reflection-declared` holds about 4,368 functions (#840) and has no passing read yet |
| The merge queue, the admin bypass | Neither changes (owner, 2026-12-01): the repository stays on the user account, where GitHub offers no merge queue, and the ruleset keeps its admin bypass. Merging is by the procedure in item 5 |
| Session start cost (token-cost plan) | Owner, 2026-12-01, done in #832: `CLAUDE.md` drops its command list and the expired rule-freeze line; `.claude/settings.json` turns off the claude.ai connectors and the unused plugins. Skills and plugins synced from claude.ai can only be turned off per checkout, in the untracked `.claude/settings.local.json` (`syncClaudeAiSkills`, `syncClaudeAiPlugins`). The plan's own work landed in #834 |
| Tier policy | Owner, 2026-12-01: only a proof (the renaming walk or the symbolic proof) grants "verified equivalent"; an emulator pass alone is `tested`, tier 3. Applied in #856 (verdicts `proved` and `tested` replace `pass`), #858 (the one contradiction was the emulator test's); proved drafts promoted in #860 |
| S4, deny rules that depend on argument order | Done in #849: contains-style deny rules and the PreToolUse hook `tools/hooks/bash_guard.py`; a convenience against mistakes, not a security boundary (`docs/maintaining.md`) |
| The effort sweep | Done in #853: medium kept the most; `match_batch.py` defaults to medium and reports truncation |
| The batch tools' default model | Owner, 2026-12-02: "not Fable"; `match_batch.py` defaults to `claude-opus-5-5` (#875; `docs/reference.md`, "Decisions made") |
| Any-kind passes recorded as functional; the emulator test's rules D and H | Owner approved, 2026-12-02: the 71 rules-8 passes recorded (#874); D and H are RULES 9 (#876). Classes B, G and J stay strict (G's narrow version since approved, below) |
| #822, the review's draft pull request | Closed unmerged (owner, 2026-12-02); the branch `claude/independent-review-2026-12-01` is kept for reference to the points still to change |
| Emulator-test class G, narrow version | Approved (owner, 2026-12-02): `strcmp`, `strlen` and `memcmp` write nothing; `memcpy`, `memmove` and `memset` write only their destination. The rest of class G and classes B and J stay strict. Done in #888 (RULES 11; no new pass, two `behaves` rows became inconclusive) |
| P1 | Stays on hold with the port (owner, 2026-12-02) |
| The cross-check of a proved function is bounded | The coordinator's call, 2026-12-03, not the owner's: when the emulator cross-check of a function whose proof succeeds reaches its memory or time bound, the row stays `proved` on its proof with a note (#886; it applies to 0x710014d9e8). For the owner to confirm. Open: 14 proved rows stop on the cross-check's bound (counted in `data/equivalence.csv` on 2026-12-09: "cross-check not completed" in the detail; 0x710014d9e8 on memory, the other 13 on time, among them 0x710021f168 and 0x7100eeb498); for 0x710014d9e8 the memory growth is not live Python objects and its cause is not found (#888) |
| The nightly re-judge: its rule and its limits | The coordinator's choices in #889, 2026-12-03, not the owner's, kept as `docs/reference.md`, "Decisions made" has them (not repeated here): a worse fresh verdict fails the job; a `tested` or `behaves` row that comes back inconclusive, or has no verdict, is judged once more with twice the budget; a `proved` row has no allowance; a pull request's run judges at most a fixed sample of 40 changed claim rows, the nightly the rest. Switching it on (the variable `SELF_HOSTED_EQUIV`) is the owner's call: on 2026-12-03 the owner kept it off |
| The lean small-function line | Stopped at its stop line (owner, 2026-12-03; #897): effort goes to the existing drafts and the generated reflection families |
| The fall in "clean in form" on 2026-12-01 (22.63% to 18.18%) | Expected (owner, 2026-12-03: it "is expected based on tooling and definition changes") |
| Relocation ceilings for 0x7100e01164 and 0x71011b2f58 | Raised with the owner's approval (2026-12-04; #903): their unresolved targets are local statics of inline helpers |
| API batch tools in December | Unused for the rest of the month (owner, 2026-12-04); work runs on subscription agents |
| `UnkStrId` and the documented-unknown tier | Owner, 2026-12-05: "Merge #956, and yes to the documented unknown tier". #956 merged one `CStrId` in place of `UnkStrId`, replacing the 2026-12-01 decision to keep the placeholder (item (aa)); the tier landed in #960. Its reach into the name figures is the coordinator's reading, not confirmed (item (al)) |

## Order of work

1. **T1** (rename reverts): done, #827 and #833; both audits (416 names, 1,843 occurrences) found no collateral.
2. **V2, then V3.** V2 is done (seven adversarial rounds; #830 to #858, journal). The proofs' stated
   assumptions are in `docs/reference.md`, "Only a proof grants...". V3 is done, #889, and switched off until the owner enables it ("Closed").
3. **S3:** done, #825.
4. **V1:** partly done (#829, #837, #841); what is left is in "Still open".
5. **No merge queue; merge by procedure** (closed 2026-12-01), and the second runner when that machine is on
   (F3). GitHub offers merge queues only to organizations' repositories, and the owner keeps this one on a
   user account and keeps the ruleset's admin bypass, which applies silently to a plain `gh pr merge --merge`
   (how #782 and #800 merged while behind `main`). So: one pull request at a time, update the branch, wait for
   all three checks, merge only on `mergeStateStatus` `CLEAN` with `--match-head-commit` (`CLAUDE.md`,
   "Pushing and merging"; `docs/maintaining.md`, "Bypass").
6. **Q2's missing kinds:** done, #831 and #867.
7. **Speed plan B1 to B4:** B1 #835, B2 #843, B3 #828 and #836, B4 #860 and #862. On 2026-12-02
   `drafts.py build-check` counted 2,262 drafts, 35 not building. Left: item (b) below and B4's row above.
8. **The rest, in the review's order:** V4, T4 and S6 are done (#845), S4 is done (#849), V5 (#880), V6
   (#886), T3, T5, T7, T8 and most of T2 and T6 (#879, #881) are done, and V7, S5's hook, F5 and two low
   items (#896); Q7 is partly done (#895). The IR check of T2, the memory limit of T6, steps 3 and 4, the
   rest of Q7 and Q8, the low items left and A are in "Still open". P1 is with the port.

## Open items from the 2026-11-28 to 12-01 session

- **Every matching pull request must commit its status rows.** Run `check.py --version 2.1.0 --update` and
  commit what it changes in `data/functions/`; CI fails "data/functions differs" otherwise.
- **Needs the owner (as of 2026-12-06, after #1043):** whether the documented-unknown tier reaches the name
  figures, and the coordinator's calls of 2026-12-06 (both item (al)); #956 is merged (item (aa)); ceilings for a function's own local statics: 0x710049a664 (14 unchecked
  relocations since #940: 9 to its own local statics and their guards, outside the standing class, and 5 to an
  inline helper's guard; item (p)) and 0x71005c3160 (4, its own static and guard; item (ad)) (decided by the
  owner on 2026-12-08: a function's own local static and guard is a standing ceiling class; `docs/reference.md`,
  "Decisions made", "Relocation ceilings: two more standing classes"); whether
  `equiv_test.py` may ignore the return register of a function declared void (item (s); the coordinator
  recommends no). Also for the owner's notice: what is left of `flatten` (item (v)); 0x7100d54d78, a proved
  minor held by a file-local class's vtable (item (w)); the inline `NoContact()` in four files (item (x));
  #922's shared-address list, 345 addresses with 28 shared with a named global, unchanged (item (p)).
- **Reflection blockers:** as of 2026-12-06 after #1043, items (ac), (bh), (bl), (bm) and (bn)
  (`reflection-declared` failed its fourth read, #1036, and passed the fifth, #1044, and the sixth, #1059).
- **Inlining attributes kept for now** (#818 to #821): 12 unneeded attributes stay because removing them
  exposes a declaration mismatch (`fn_71000875d0`, `fn_71000e0524`, `fn_71006cae2c`, `fn_710070d188`,
  `fn_7100719444`, `fn_7100c7ce14`, `fn_7100dfb050`, `fn_7100eeac18`, `fn_71010396a8`, `fn_710103a414`,
  `fn_710112d438`, `fn_71005bdf1c`); fix the declarations, then remove them. 52 stay inside types written out
  in several files. `fakematch`'s helper propagation does not pass on a helper's callees' kinds when the
  helper has a direct hit of its own (a small #810 defect).
- **Equivalence test:** under the tier policy a draft moves only on `proved`. Five inconclusive drafts contain
  code the original can never run; they need an unreachability proof. #844 judged 15 drafts (sent there by
  #838) as behaving, without writing them; their promotion as functional is a separate `drafts.py promote
  --functional`. 2 rows in `src/` stayed `inconclusive` on a differing result register (0x7100ed6448,
  which matched in #953 once it returned its value, and 0x7101110e18), and `ret_used` over-counts for a caller of unknown result use (#838).
- **Items of 2026-12-02:**
  - (a) `EQUIV-UNJUDGED`: done in #863 (a warning; 257 minors with no row at #876).
  - (b) **Open:** 59 proved drafts were left in `drafts/` after #860 and #862; 17 were promoted on 2026-12-03
    (#890 six, #891 seven, #892 three, #893 one), so 42 remain (derived: 59 minus 17, not re-proved). The survey
    of #890 found that they do not cluster by class: no class frees four or more. What is left: 0x7100e71858
    (the callee's record type is move-only), the effect-player pair 0x7101053850 and 0x7101053968 (its colour
    argument and the layout of the effect player), CWeaponMovement's 0x7100ac82c0 (its three views disagree), the
    pair of `UnkRegistry_b0248`, and the rest at one draft per class or with many declaration problems. Since #863 `drafts.py promote` holds a draft that is a copy of its whole unit (0x7100fc39b0).
    **Since (#898, #905):** #898's proofs gave the same 42 and none landed; #905 landed 10 of them (among
    them 0x7100ac82c0 and the registry pair 0x7100087ddc and 0x7100088360) with 31 functional drafts
    by reconciling declarations. **Still held, by group (#905):** sent back after promotion (0x710106ef8c, an
    offset cast and a multiply-then-divide index; 0x710028e71c, the polygon array types of unit 108;
    0x7100241440, its own `UnkRcRef`); 0x710031833c, a match that needs a steering form (a second, asm-labelled
    definition of a global); 0x7100e2eef8 (typing its callee as defined changes its code); 0x7100c91878 and
    0x7100c91f48 (their element's destructor is a free function); 0x7100eae988 (`UnkBufferString` lives under
    `src/game_aca57c/`); 0x7100e948b4 (minimap type clashes); 0x7100117aa8 and 0x71001186d8 (the polygon
    types to unify); the cutscene objects 0x7101068c80, 0x710106cf74, 0x710106bcfc, 0x7101066438 (one layout
    for the class); the KeyedArray templates 0x7100e711dc, 0x7100e71858, 0x7100e71b88; parameter counts that
    differ from the tree's (0x71001932dc, 0x7100474d40, 0x7100380a04, and 0x71004cee70's `initializer_list`);
    callers declared with other placeholder types, needing a per-class layout (0x7100226104, 0x710024f71c,
    0x7100405854, 0x7100661e24, 0x7100d5a990, 0x7101105990, 0x71011e1404, 0x71001934e0, 0x710060ce44,
    0x71011b9a1c; 0x7100494c9c, `bool` against `u32`); whole-unit copies with offset casts (0x71006fda48,
    0x7100702ec4, 0x710077b638); 0x71011e1e50 (`unk_gui::UnkColor` lives in `src/game_s7/UnkGuiS7.h`).
    The effect-player pair and 0x7100e71858 are as above.
  - (i) **Open, from #901 and #904:** the any-kind sweep of the drafts reached every draft up to 452 bytes
    (592 judged); 1,396 larger drafts were not reached and wait for a sweep, now that a process's memory
    holds steady (#904); 60 drafts that `behaves` were refused by promote on declarations (each row's note
    says why; #905 landed 31 of them); the 78 fails keep a note in words of what differs.
  - (j) **Open, from #902:** 0x7100103ef0 (unit 99's static initialiser) matches but is held: it registers
    the sub-allocator's destructor with the exit handler through a free function declared under that
    destructor's label, which `include/base/UnkDefaultAllocator.h` declares only as `~UnkSubAllocator`, so
    `decl_check --strict` fails. It waits for an out-of-line destroy function of the `CStrId_Destroy` kind or
    a `decl_check` rule for destructors. Also from #902: a shared header for the file-local inline-string
    type many files spell out; the two views of unit 112's data block (0x7100140400 and
    `src/base/UnkTunableRegistry.cpp`) to reconcile into one layout.
  - (k) **Done, 2026-12-04:** a duplicate-code detector, `fakematch.py --duplicates [--normalize]` (#908;
    advisory, within one directory of `src/`); the GameLua cross-check against DreadGhidraPlugin (no renames
    came of it); a read of xc2-decomp's tooling (`docs/references.md`).
  - (l) **Open, from #909:** 29 drafts the any-kind sweep judged `behaves` were held back, each with its reason in
    its `drafts/INDEX.csv` note, in groups: one inconclusive when judged again (0x7100007320); three whose
    shared declaration cannot go to a header yet (0x710019d174, 0x71005bb568, 0x7100b2aa4c); twelve whose own
    definition is typed differently from the tree's declaration; eight whose callee's prototype differs from its
    definer's; five with a local copy of a header's declaration whose types differ (0x71005447a0, 0x7100767ba0,
    0x710099bf20, 0x7100afa6ec, 0x7100c99be8). They join the groups still held from #905 under (b).
    The sweep covered 1,138 drafts; the rest were swept under the per-function limits in #918 (item (q)).
    #917 landed 48 of the held drafts of (b) and (l) (2 matching, 6 proved, 40 functional) and lists what still
    holds the others by reason.
  - (m) **Trap, from #909:** `equiv_test.py --prune --write` reads statuses from `data/functions/`; run before
    `check.py --update` it removes the rows of newly promoted functions, which are still U there. Write rows with
    `--write-from` after `check.py --update` (or prune only after it). A `behaves` can also flip when judged
    again in place (1 of 57 came back inconclusive on coverage).
  - (n) **Open, from #907:** the twin re-harvest's remainder, 61 rows at or above 0.95 and 4,104 below it. Of the
    top band, 60 targets are left; about 9 wait on a twin's steering form (a barrier, an offset cast,
    `disable_tail_calls`, an inlining attribute, unions), and 3 on the reloc ceiling (0x7100df63a4, 0x710103693c,
    0x710109f610; **those three landed in #926, 2026-12-05**, the first two with ceilings of 7 and 3). Machine transplants of 180 twins between 0.80 and 0.95 matched none, so the lower bands need a
    hand rewrite.
  - (o) **Ideas from xc2-decomp, to weigh (2026-12-04; none adopted):** structured blocker records with a leads
    ranking (a fixed category per function given up on, ranked by functions and bytes held); judge scripts run
    from `main`'s copy, not the pull request's, so a pull request cannot weaken its own gate (`policy.yml`; a
    cheap start for `policy_check.py`, `fakematch.py`, `lost_matches.py`); a data-compare baseline in which each
    accepted problem has a written reason and a fixed one is announced; `clang-tidy` on added lines only,
    annotating and not blocking. The rest of the report's ideas are lower value or need an owner decision.
  - (p) **Partly done, from #914 to #916 and #922 (relocation ceilings):** the owner's standing approval of
    2026-12-04 covers inline-helper statics and guards, and a function's own jump tables once compared with the
    original's (`docs/reference.md`, "Decisions made"); #915 and #916 landed four matches under it, and #925,
    #926 and #928 more, and #937 and #941 four held byte matches (0x7100b23090, 0x7100d55920, 0x7100d55b80,
    0x710112a558; the ceilings are listed there). **Done 2026-12-05 (#922):** `check.py` verifies own jump
    tables and a sound subset of inline statics itself; a branch must record its statics (`data/inline_statics.csv`)
    or CI fails with `STATIC`. **Open from #922:** (1) 345 original addresses are named by several distinct guard
    or static symbols (25 by hand-written code only, 212 by generated code only, 108 by both); the worst four have
    91 symbols each (the id static and guard of the MOVEMENT and AI reflection kinds, named by a hand-written
    `Kind_...()` helper and by many `refl_GetStaticStrId<...>` instantiations), two more 49 (the LIFE kind). Most
    are one object written as several helpers or instantiations; one helper each would let them verify.
    (2) 28 addresses are both a static's and a named global's (string and file-path pool holders, id tables,
    action and bit masks, rumble channel guards, `StaticZero` guards, music-layer, camera and subarea masks).
    (3) About 7 of the 16 remaining `section` references are own-section tables whose address is hoisted out of a
    loop; following a register across branches is not attempted. (4) A function's own local statics (local
    binding) have no class: see 0x710049a664 in "Decisions made", held for the owner (14 unchecked since #940:
    9 to its own statics and their guards, 5 to an inline helper's guard; its `drafts/INDEX.csv` note still
    says 16; not re-verified in the docs round of #945 to #957, which found no check result for the draft).
    **Since (#952, #957):** 0x7100f8e1ac landed on a ceiling of 12 that the coordinator raised (all 12 are
    guards or statics of the inline pool helpers `EnsureStringPool()` and `EnsureFilePathPool()`); two more
    byte matches are held, item (ad). The first version of #922
    counted a shared or named address as verified; an independent review caught it and the counts above are the
    revised ones.
  - (q) **Partly done, from #918 and #923:** 13 functions marked minor failed with a difference in a value and
    were relabelled major. #923 fixed six (0x71011cf2a4 and 0x7100e01680 now O; 0x7100d54f28, 0x7100d551c8 and
    0x7100d53d24 proved minor; 0x7100ec32c0 still major, no longer failing, with 75% coverage). **Seven left**,
    each with its blocker in #923's entry: 0x710007e7f8 (an out-of-line string destructor where the original
    inlines it), 0x7100129ff0 and 0x710012a9a0 (the original's frame is 0x10 larger), 0x710023b580 (frame 0x10
    larger, one more saved register), 0x7100b8b3bc (register allocation of a float argument), 0x7100d54020 (the
    `MakeHit` statement order), 0x7100d668d4 (a stack slot shared with the hit). 18 more differ only before a
    point where the original faults. Sweep A's 4 held drafts that behave are held on `decl_check` (their notes say
    why). The band swept (unjudged drafts and minors) yielded 10 `behaves` of 569 and is not worth sweeping again.
  - (r) **Mostly done (#920, #929), from #913 and #914 (lean kit):** `coord.py file` rehomes the worker's includes,
    `registers.txt` has LF ends, `land` retires the old draft, `worker.md` says to read the target first (#920);
    `--ended` recovery, unit-named drafts, `--order given`, filed-grade lines, the coordinator's transcript
    (#929); 0x7100fee9f0's layout landed in #921. **Wave 5 (#931) reports:** `--order given` and unit-named
    filing held in a real run; `--ended` recovery and the filed-grade lines were not exercised (every worker
    wrote its result); `usage.py`'s coordinator line did not appear (the coordinating session was a subagent,
    so its transcript is not tied to the queue, and the stop line's figure is the workers' only, as in wave 4).
    **Kit problems wave 5 met, open:** `worktree_setup.py --oracle` does not link `build/ghidra` (only
    `build/ghidra_export`), so `prepare.py --ghidra` fails until it is added by hand (wave 4 too); try.py
    crashed on `FileNotFoundError` for one worker, on a file another worker had deleted, and counted the run
    against the budget; two workers wrote estimates as `best`; try.py's diff output is cut at about 30 to 35
    lines, so two workers stopped with attempts left; three drafts read id-table slots that
    `include/game/UnkGameManagerIdTable.h` does not name (0x948 and 0x968 for 0x710092a3ac, 0x1d80 for
    0x71009b3f40, the blackboard at +0xab0 for 0x71003b0300), and workers may not edit headers (a header batch
    could name them). From earlier waves, still open: `decl_plan` could not plan `fn_7100ec4454`;
    `fakematch.py --base` sees only committed changes; landed files come out with CRLF ends; filing grades a
    final text the worker had not (0x7100506370 filed at 81.6% against the worker's 68.7%); a count written by
    the older try.py is always `differs` on recovery; `drafts/README.md` still says every draft is
    `fn_<address>.cpp` (a `drafts/` change, which `policy_check.py` refuses together with a verifier file).
    `coord.py` and `try.py` are verifier files: a run prepared before a change must finish with the old ones.
    The lean line is parked below `lined` 0.4871 for the 1 to 4 KB band ("Decisions made").
  - (s) **Open, from #930 (a question for the owner):** may `equiv_test.py` ignore the return register of a
    function the IR declares void? Today 0x710080d4a0's draft stays inconclusive on "x0 differs at the return" of
    a function that returns nothing (#924 asked for the same). The design note (untracked scratch, outside git)
    says when ignoring x0 there would be sound and what the evidence costs: it would need whole-binary
    evidence that no caller reads the register. No code changed. Also from #930, not fixed: 0x710092f204 (inconclusive
    at 95%, behaved once under load; no functional mark to land on); the search is budgeted by wall clock (60 s
    by default), so coverage near a budget varies with machine load; `hardened_rounds()` and the oracle check
    have no time check of their own; 25 inconclusive and 6 fail rows among the 96 guarded functions stay under
    rules 11 and are not held to the rules; the four functions that lost `behaves` need inputs the search does
    not make. **Evidence since (#953, #957):** 0x7100ed6448, one of the two `src/` rows inconclusive on x0,
    matched once it returned the picked shot: its x0 difference was real (its lifted callers use the value),
    so ignoring x0 would have hidden a real difference. #957 tried the "not really void" reading on one
    state-machine template behind five minors (0x7100acb14c, 0x7100b2bb00, 0x7100b486dc, 0x7100dd1250,
    0x7100dd8f54) and found x0 there is scratch (the callers discard it). The coordinator's recommendation to
    the owner is no: the inconclusive-on-x0 rows are a to-do list for the "not really void" check, one function
    at a time, against its callers.
  - (t) **Partly done, from #932 (permuter):** `permute.py --write` aborted its write-back with "no body found"
    on a batch holding a special-member definition (0x710007cee4, 0x710007f050), so those matches were only in
    the batch's output directory; **open:** fix the write-back for special members. **Done (#934):** the 13
    matches not kept for needing unnatural forms were read as clues and all 13 matched in natural form: 7 `src/`
    minors and 2 drafts landed in #934, 0x7100e911c8 and 0x710035d5c4 in #936 (declarations settled),
    0x7100b23090 in #937 and 0x710112a558 in #941 (ceilings raised; the journal index has the clue recipes). A
    sweep of the same list should start at 9 differing instructions or fewer: the tail cost over half the wall
    time for no kept match.
  - (u) **Open, from #924 (large-function probe):** `build/bigprobe/scratch/bp4a0/opdiff.py` (SHAPE, an aligned
    opcode diff) could become a tool, since trymatch's percentage misleads at this size; `equiv_test.py --any-kind`
    needs reach into guarded-static slow paths (done in part by #930); drafts that still carry old local types
    rather than the headers settled there: fn_710080d024, fn_710080ca2c (unit 1271), UnkTU811/fn_7100543148,
    UnkTU818/fn_7100573f30, and fn_710098558c and fn_7100984e54 (unit 1454); fn_7100e68844 stays unplaceable
    until fn_7100e68f44 and the unit initialiser share a file with the statics struct split.
  - (v) **For the owner's notice, from #931:** 0x71007a7c40
    (`src/game/CCutsceneComponent/CCutsceneComponent_UpdateActorFlags_l7a7c40.cpp`) landed with
    `__attribute__((flatten))` so that `CRntVector::GrowAt` inlines. It is the documented precedent
    (`include/base/global/CRntVector.h` says Clang 9 will not inline `GrowAt` on its own; 122 sources follow it,
    and the function carries the one-line comment); `fakematch.py --list` reports it. Say if it should instead
    be reproduced some other way. **Partly answered (#955):** Clang 9 gives the inline hint only to a function
    with `inline` written on it (threshold 325 against 250); `CRntVector::GrowAt` now has it, and its cost
    separates the original's uses exactly (320, a constant index or a byte or bool array, inlines; 350 and up
    stays a call). 10 functions in 7 files, 0x71007a7c40 among them, lost `flatten` and still match. **Open:**
    the 32 files that are GrowAt's own out-of-line copies, written as a one-line wrapper named by address
    (about 40 functions): dropping `flatten` there needs `symbol_address` in `tools/asmdiff.py` to accept an
    explicit instantiation of a real element type (from a table, say), or one element type per copy (several
    share `UnkOwnedList`); a tool change plus a sweep. And about 75 other `flatten` files for other helpers
    (copy constructors, destructor chains, reflection helpers; `CEmmyAIComponent_DefCopy` is the same kind of
    out-of-line copy at cost 405) that nobody has examined: the same cost-window test could be run on them and
    on the `always_inline` helpers under `include/base/`. **Still open on 2026-12-05 after #964** (no pull
    request since #955 touched it): 108 sources under `src/` and `include/base/global/CRntVector.h` still
    write `__attribute__((flatten))` (counted by search); the 32 `GrowAt` wrapper files first need
    `tools/asmdiff.py` to map an explicit template instantiation to its address.
  - (w) **For the owner's notice, a tool change, from #941:** 0x7100d54d78 (`src/game/UnkCollisionContacts.cpp`)
    stays a proved minor although the `MoveBy` edit matches it: it references the vtable of the file-local
    class `UnkLocalQuery` through the GOT, and `data/vtable_addresses.csv` records a vtable only when three
    source files agree (only this file reaches it). Its matched siblings 0x7100d54a08 and 0x7100d54bc0 hold the
    same reference under older ceilings. A verifiable name for a file-local class's vtable would let it land.
  - (x) **Open, from #936 and #941 (one text where there are several):** the inline `NoContact()` is the same
    text in four files (`src/game/UnkCollisionContacts.cpp`,
    `src/game/logic/collision/CPolygonCollectionShape.cpp`, `src/game_s7/fn_7100d541c0.cpp`, and
    `src/game/UnkTU2509/UnkTU2509_BoxVsPolygons_ld52bd0.cpp`, where it is `static inline`); one header helper
    would be cleaner. From #936: `UnkRenderItemPair_b64a2` stays the release functions' view of the first 0x10
    bytes of `UnkFadeQuads_ovb0259`; merging the two (and the item and quad-node types) is a follow-up.
  - (y) **Open, from #935, #938 and #939 (the minors' last mile):** the band of 1 to 4 differing instructions is
    done (8 of 24 in #935; 8 of the other 104 in #938 and #939, 5 landed there, 2 more in #941, 0x7100d54d78 as
    (w)); the recipes and the classes not worth trying are in the journal's index and `docs/reference.md`,
    "Decisions made". Next: the three other minors of `src/game/UnkEnvironmentFade.cpp` (0x7100f98370,
    0x7100f98410, 0x7100f990e0), which #939's sibling recipe may match; then the minors with 5 to 9 differing
    instructions, untried. Closer but not kept: 0x710006cd9c, 0x7100b06c00, 0x7100f984ac (#935), 0x71001b387c
    (#938), 0x7100d5b720, 0x7100fbaeb0 (#939). **Since (#946, #947, #949, #953, #957):** `UnkEnvironmentFade.cpp`
    is done but 0x7100f990e0 (0x7100f98370 and 0x7100f98410 matched; permuter 5 to 5 on the third). The 5-to-9
    band is fully triaged (#946 8 of 47, #947 6 of 55), the 10-to-14 band too (#953, 1 matched of 32); the
    recipe sweep #949 landed 2; #953 matched 5 with three recipes, which then gave 0 of 31 further minors and
    majors in #957: that vein is spent. Two small recipes came of #957 (an FP quotient's dividend as its own
    local first; a pointer argument read into a local ahead of an unrelated global read). **Left:** 18 minors
    of the 15-to-19 band untried (6 of 24 triaged in #953); the recipes are in the journal's index.
  - (z) **Open, from #940 and #942 (inline special members):** `data/special_copies.csv` has two rows (the
    `CStrId` and `CFilePathStrId` destructors). The other candidates cannot take a row as they are: the objects
    reference the D1 of a destructor declared out of line and define no weak copy, so a row would change
    nothing. A declaration label plus a name would do for `CClass` (2,354 references, target 0x7100096604),
    `AttributeKey` (89, 0x7100005358), `UnkReflRegistry` (88, 0x71002eba40) and `CType` (39, 0x710009cc04);
    `CPointerType` (1,160) first needs its 4-byte target 0x710009c128 confirmed as the destructor; `UnkIdTable`,
    `UnkStrIdTable<...>` and `UnkReflSingleton` (153, 86, 81) share one slot and one unmatched target,
    0x71000407f0, listed at 95,944 bytes (a bound to fix first), and the table rightly refuses three classes at
    one address. Also unresolved: `lift_static::StrId::~StrId` (6) and a few local record destructors.
  - (aa) **Resolved, #956 (merged 2026-12-05):** "FOR THE OWNER: one string-id class (removes UnkStrId)". One
    `CStrId` with two move forms (`operator=` as on main, and `ReleaseAndTake`, which empties the id between
    release and take, at the 91 former `UnkStrId` sites and in the generators) reproduces every match on the
    whole tree: its check line was main's, with no status change. The owner answered on 2026-12-05 ("Merge
    #956, and yes to the documented unknown tier"), which replaces the decision of 2026-12-01 to keep
    `UnkStrId` as a placeholder (`docs/reference.md`, "Decisions made", and "Decided" below); #956 was merged
    at that direction. No `UnkStrId` class is left under `include/`, `src/` or `tools/`; the only name left is
    a local view of that name in `src/game_s7/UnkPropBagS7.h` (a bare pool-entry pointer, the element of the
    property bag's name list), which goes with the bag's own layout (item (ah)).
    **Corrected history** (the coordinator's account; no pull request body records it): an earlier probe's claim that "190 files still match" without `UnkStrId` was void:
    its script, saved under `build/`, took its repository root from its own path, which the junction resolves
    to the main checkout, so it measured the main checkout and not the probe's tree (item (ab)). #954's probe
    found that retyping `CFunction::name` alone moves no function out of `reflection-open` (item (ac)).
  - (ab) **A rule for workers and coordinators: no helper scripts under `build/`.** In a worktree `build/` is
    a junction to the main checkout's `build/`, so a script there that finds the repository root from its own
    path (`__file__`) reads and writes the main checkout. Twice on 2026-12-05: the void evidence of (aa), and
    the #954 worker's converter script, which changed 164 files in the main checkout before it reversed exactly
    its own patch. #918 had met the same trap with a sweep wrapper. Written as a batch rule in
    `tools/batch/README.md`, "Batches"; a brief should forbid it, and only a direct `trymatch.py` or `check.py`
    run is evidence.
  - (ac) **Open, the reflection family's read (#943, #945, #948, #950, #951, #954).** The independent read of
    `reflection-declared` on 2026-12-05 (seed 2026120501) failed: 5 of 20 passed, all 15 failures on the
    untyped descriptor dictionary (row in `data/family_reads.csv`, #945). The census
    (`tools/refl_families.py --census`, read-only, run for the docs round after #957): `reflection-declared`
    2,060 functions (32,172 bytes), `reflection-open` 8,193, `reflection-functions` 79,
    `reflection-undeclared` 11,888, `reflection-other` 3,870. First placeholder in reach, by where it is:
    `CFunction: UnkStrId` 2,943, `CActorComponent: pad_0x10` 1,520, `CBehavior: UnkRefCounted` 1,282,
    `CCharClassComponent: UnkCharClassEntry_ovb0127` 1,076, `CVariable: field_0xa9` 239, then `CAnimTreeElement:
    pad_0x10` 133 and `CParams: pad_0x48, pad_0x8` 128. #954's probe: retyping `CFunction::name` alone moves
    none of the 2,943 out; they fall to `CVariable::field_0xa9` next (3,178 functions in all), so that member
    is the one to settle with `UnkStrId`. Not done in #954: the destructor view and the move-constructor views
    of `CFunction` (item (af)). A new read is due only once those placeholders are clean.
    **Since (#956, #959 to #964):** `UnkStrId` is gone (item (aa)), the documented-unknown tier took
    `CVariable::field_0xa9`, `CFunction::field_0xb1` and `CFunction::vf_0x20` out of the placeholders (#960),
    and `CActorComponent`'s pad (#959), `CBehavior`'s three members (#961, #963) and `CCharClassComponent`'s
    table (#962) were described. **The second read of 2026-12-05** (seed 2026120502, generator commit
    56176909bf24, row in `data/family_reads.csv`, #964) **failed, 3 of 20**, on four shared members whose types
    their headers state but do not give: `base::BlockPool::vtable` (17 of the 20), `base::reflection::
    TypeConverter::from`/`to` (17; header still `UnkReflConverter.h`), `base::reflection::CTypedValue::type`
    (16) and `base::reflection::CFunction::invoker` (16). Under the reading that counts a member's type only
    where the code touches the member, or with those four not counted, all 20 pass. The reader's judgement call,
    not counted: `CPointerType`'s `SlotFn` accessor slots, which a stricter reader could count. A worker is on
    the four (in progress). Any pass must be read again after a commit that touches `tools/gen_reflection.py`,
    `tools/gen_classes.py` or `tools/refl_families.py`. **Census** (`tools/refl_families.py --version 2.1.0
    --census`, docs round after #964): `reflection-declared` 5,832 functions (736,904 bytes),
    `reflection-open` 4,421 (467,644), `reflection-functions` 79 (187,412), `reflection-undeclared` 11,888
    (1,979,464), `reflection-other` 3,870 (1,192,472); 26,090 in all. First placeholder in reach:
    `CActorComponentDef: pad_0x8` 688, `CWeaponMovement: pad_0x230` 218, `CAnimTreeElement: pad_0x10` 133,
    `CGrapplePointComponent: pad_0x3d` 132, `CParams: pad_0x48, pad_0x8` 128, `CCharClassMovementComponent:
    pad_0x59` 106, `CSceneComponent: pad_0x3d` 99, `CCharClassAIComponent: pad_0x58` 94. Documented unknowns in
    reach: 3,425 functions (3,260 `reflection-declared`, 165 `reflection-open`). None of the four members the read
    failed on is in the census's list (they have real names and an untyped `void*` or `char*` type, which the
    census, looking for placeholder names, does not flag), so `reflection-declared` grows while its read fails; `CActorComponentDef`'s +0x8 and +0x10
    are the component's name and type (#962, "Reusable").
    **Since (#966 to #999): passed.** The four members are typed (#966, #969; `BlockPool` is a `final` class on
    `IAllocator`); the third read of 2026-12-05 (#980, seed 2026120503) failed 18 of 20 on one member,
    `CEvent::props`, typed `TEventPropsFlags` in #983; **the read of 2026-12-06 (#985, seed 2026120601,
    population 6,706, generator commit 0f47c30aa299) passed, 20 of 20**, and the sub-family counts toward the
    headline. Its close calls, not counted: `StringPoolStorage`'s aligned byte storage, `CPointerType`'s three
    `SlotFn` accessors, the erasures earlier readers accepted (`CType`'s construct slot, `InlineValue`'s `u64`
    storage, `CFunction::invoker_data`, `TypedValueRef::value`), and outside the sample the animtree `void*`
    pointees (one, `CAnimTreeElement::owner`, typed since in #997); the stale comments it noted were fixed in #986.
    The pass holds until a commit touches `tools/gen_reflection.py`, `tools/gen_classes.py` or
    `tools/refl_families.py` (none has since 0f47c30aa); rows of `data/class_members.csv` and
    `data/class_member_types.csv` are data (#979). **Census** (`tools/refl_families.py --version 2.1.0 --census`,
    docs round after #999): `reflection-declared` 7,301 functions (880,728 bytes), `reflection-open` 3,235
    (357,004), `reflection-functions` 80 (189,236), `reflection-undeclared` 11,604 (1,944,456),
    `reflection-other` 3,870 (1,192,472); 26,090 in all. First placeholder in reach: `CWeaponMovement:
    pad_0x230` 218, `CParams: pad_0x48, pad_0x8` 128, `CCharClassAIComponent: pad_0x58` 94, `CCameraCtrl:
    pad_0x11` 68, `CBaseTriggerComponent: pad_0x80` 56, `equals: fn_71002b85e4, ...` 55, `CTunable: pad_0x20`
    55, `CBaseLightComponent: pad_0x3d` 52, `CMovablePlatformComponent: pad_0x230` 48, `CComposite: pad_0x2c`
    46. Documented unknowns in reach: 5,851 functions (5,452 `reflection-declared`, 399 `reflection-open`), ten
    rows. The big ones are item (au). After #1000 and #1001 `reflection-declared` is 7,311 (`progress.py
    --quality`, docs round after #1001), and `CMovablePlatformComponent` and `CComposite` leave the list (their
    descriptions; local views left: `fn_71009518d8.cpp`, and `CComposite`'s two, which wait for `CBehavior`'s
    slots 0x10, 0x48 and 0x50 to be declared).
    **Since (#1002 to #1021): failed once, passed again.** After about 785 functions joined through layout data
    alone, the read of seed 2026120602 failed 19 of 20 on `include/game/AnimTime.h` (members `s32` beside their
    own enums; #1011). #1014 typed them, #1015 typed `PropertyBlackboardIds`' dictionary and made the rule follow
    type aliases (a change to `refl_families.py`, so the earlier pass was stale by rule), #1016 named
    `bone_mask_id` and `GameBBPropDef`; the read of seed 2026120603 (#1021, population 7,562, generator commit
    8c656d92c40d) **passed, 20 of 20**. **Census** as #1019 and #1020 report it (not rerun for this round):
    `reflection-declared` 7,562 functions, `reflection-open` 3,018, `reflection-functions` 80,
    `reflection-undeclared` 11,560, `reflection-other` 3,870; 26,090 in all. After #1016 the first placeholders in
    reach were `CWeaponMovement: pad_0x230` (218), `CCharClassAIComponent: pad_0x58` (94, since laid out; its
    remaining placeholders gate 84, item (bb)), `CCameraCtrl: pad_0x11` (68) and `CBaseTriggerComponent:
    pad_0x80` (56). Documented-unknown rows: 10 (#1020). Open points from the readers: items (aw) to (ba); the
    process lesson: item (bg).
    **Since (#1046 to #1059):** `tools/refl_families.py --version 2.1.0`: `reflection-declared` 9,285 functions
    (1,046,884 bytes), `reflection-open` 7,748 (1,025,820), `reflection-functions` 135 (433,900),
    `reflection-undeclared` 5,052 (864,820), `reflection-other` 3,996 (1,194,208); 26,216 in all. #1057
    gives these as the change from the previous handoff's 9,152 and 7,881 (declared +133, open -133), after both
    #1053's rule change (about 121 moved, by its own count from tracked files) and #1057's eight enums; the split
    between the two is not stated in either description. #1058's rename moved none. Items (bu), (bm).
    **Since (#1030 to #1043):** `tools/refl_families.py --version 2.1.0` on `main` after #1043:
    `reflection-declared` 9,152 functions (1,037,972 bytes), `reflection-open` 7,881 (1,034,732),
    `reflection-functions` 135 (433,900), `reflection-undeclared` 5,052 (864,820), `reflection-other` 3,996
    (1,194,208); 26,216 in all. The fourth read failed and the fifth passed (item (bn)); headline: see the
    handoff's progress block (`progress.py --quality`). Items (bl), (bm).
    **Since (#1023 to #1028): no change in the counts.** Three layouts and two renames moved the first
    placeholder in reach of the large groups without freeing any function (item (bh)); `reflection-declared`
    stays 7,562 and `reflection-open` 3,018 (each pull request's census, before and after). No commit touched
    `tools/gen_reflection.py`, `gen_classes.py` or `refl_families.py`, so #1021's pass holds. The readers' points
    (ax) to (ba) are settled (#1026). `reflection-undeclared` was surveyed by kind: item (bk).
  - (ad) **Held byte matches in `drafts/`, from #957** (the table is in the untracked
    `build/recipes2/reloc_held.md`): 0x71005c3160 (CHydrogigaAIComponent's unit) has 4 unchecked relocations,
    all to its own local static `s_rail` and that static's guard: the same class as 0x710049a664, outside the
    standing approvals, so it waits for the owner. When promoted, its two placeholder structs need file-local
    names (`struct_check` fails on a clash with `UnkTU883_Hydrogiga_ovb0166.cpp`). 0x71005f5c3c
    (CKraidShockerSplashAttack) has 1: the call to the generated `refl_FindTyped` specialization for
    0x71005f5f1c, which is `O`; the fix is for `check.py` to resolve that generated template name to its
    address, not a ceiling. **Still open on 2026-12-05 after #964:** `check.py` cannot tie the generated
    specialization `refl_FindTyped<UnkRefl_fn_71005f5f1c>` (the name the draft calls,
    `drafts/game/CKraidShockerSplashAttack/fn_71005f5c3c.cpp`) to 0x71005f5f1c; both drafts are still graded
    `match` and held in `drafts/INDEX.csv`. A tool change (in `check.py`'s target resolver or `asmdiff.py`'s
    symbol mapping), then the promotion.
  - (ae) **CI, two transient failures on 2026-12-05.** The optional "tool tests (Windows)" job on the hosted
    runner failed once on #951 with no failing test named and passed on a rerun (the full suite, 2,448 tests,
    passed locally on the same commit): a flaky test to find. One `check` run on #954 died when the
    self-hosted runner lost its connection (the machine restarted); a rerun fixed it.
  - (af) **Open from the string-pool and reflection layouts (#948, #950, #951, #954):** rerun `gen_clones.py`
    so `src/clones/` names `g_block_pool_vtable` instead of `g_unk_7101a1a4c8`; fold the files' local
    string-entry types into `StringPoolEntry` where they are that type; other copies of the pool layouts
    (`UnkVoicePool_b56`, `UnkMemoryBlock_7100075730`, `base::UnkChainMap`, and owner structs spelling a
    `BlockFreeList` out field by field); the pool's vtable slot functions (`fn_7100075684` allocate,
    `fn_71000756d4` free, `fn_7100075730` owns, ...) still named by address; `StringPoolSet_Destroy` defined
    only in `src/lifted/`. From #954: the destructor view of `CFunction` in
    `reflection_FunctionAttrs_ovb0102.cpp` (it stores the vtable pointer by hand) and the move-constructor views
    (`CClass/fn_7100096c80.cpp`, `fn_7100097550.cpp`, `CClass_ReserveFunctions_l097f80.cpp`,
    `UnkReflFunctionArrayInsert_b62a1.cpp`, `UnkReflFunctionIterMove_A1_b75.cpp`, `UnkTU83/fn_71000dded4.cpp`),
    which need a move constructor on `CFunction` and so on its `name`'s type (item (aa)). **Since (#956):**
    `name` is a `CStrId`, so that blocker is gone. **Still blocking the destructor view:** `fn_710009aae8`
    (defined in `reflection_FunctionAttrs_ovb0102.cpp`, declared in `include/base/reflection.h`) cannot become
    `~CFunction` (the header already declares `virtual ~CFunction();` with that address in a comment) until
    `CRntVector` has a destructor of its own (none in `include/base/global/CRntVector.h`; a hub change, every
    user of the vector is affected) and `Attributes` has one (`include/base/reflection/ReflectedAttributes.h`
    declares none; its destructor is `fn_710009abf8`, still called by address from the same file's local
    views).
    **Since (#969):** `base::BlockPool` is a real class and no `BlockPool` stores its vtable by hand, but the
    local copies of the pool layout still do: `g_block_pool_vtable` is named in 29 files besides its declaration
    in `include/base/BlockFreeList.h` (counted by search on 2026-12-06), among them `UnkTeamPool`
    (`CTunableTeamManager`), `UnkRefPool_l1b2cf0` (UnkTU2744), `UnkCountedPool_b260` (UnkTU1036),
    `UnkMissionLogPool_ovb0079`, `UnkNodeOwner`, `UnkStrIdSplit` and `UnkTunableRegistry`'s token list. Each can
    become `base::BlockPool` the way #969 did it (a constructor-as-function becomes `new (&member) T();`), unit by
    unit.
  - (ag) **Open, from #961 (a hub migration):** the ref-counted object behind weak handles has four
    declarations: `base::UnkRefCounted` (`include/base/UnkDestructors.h`), `::UnkRefCounted`
    (`include/game/UnkCallbackBase.h`), `UnkRefObject` (`include/game_s2/UnkRefObject.h`, the base of
    `WeakHandle`) and the local `UnkRefCounted` in `src/game_s7/UnkHandleS7.h`. Each has a vtable, a count at +8
    and release through slot 2 at zero, so they are one class; about 140 files name one of them. They differ in
    ways that change code (a virtual destructor through `delete` against a `Delete()` or `vf_0x10` slot; a
    count read through a union against a plain `s32`), so merging them is `tools/hub_migrate.py` verified with
    `tools/baseline.py`. Many more file-local views of the same shape (`UnkRefCounted_<addr>`,
    `UnkRefObject_<addr>`) exist under `src/`. No source names the class.
  - (ah) **Open, from #962 (`ComponentFunction`):** placeholders left: the property bag's type,
    `unk_prop_bag::UnkPropBag` (`src/game_s7/UnkPropBagS7.h`, with its own string-id view, item (aa)); the
    message's class name `UnkCommand_b0163` and its `field_0x78` (no reader known;
    `include/game/UnkCommand_b0163.h`). Two views not switched to the shared layouts: `UnkValueSet_b0225`
    (`src/game/UnkTU2685/UnkTU2685_ValueSet_ovb0225.cpp`, which wraps the two ids in unions to match) and
    `UnkEntry_0x98` (`src/game/CCharClassComponent/fn_71011ace00.cpp`, the destructor's view). The functions
    the old entry type gated now stop first at `CActorComponentDef: pad_0x8` (688 in the census after #964)
    and at each character-class component's own pads (`CCharClassMovementComponent: pad_0x59` 106,
    `CCharClassAIComponent: pad_0x58` 94, `CCharClassGrapplePointComponent: pad_0x58` 83); naming
    `CActorComponentDef`'s +0x8 and +0x10 (name and type) is the next step.
    **Mostly done (#968, #970, #971, #973):** `CActorComponentDef` has no placeholder left; the message is
    `ComponentMessage` with `set` at +0x78; the bag is `PropertyBag` (`include/game/PropertyBag.h`) and the local
    string-id view went with it. **Left:** the two views above (`UnkValueSet_b0225`, `UnkEntry_0x98`) and the
    property handlers' view `unk_prop::UnkProp` (`src/game_s7/UnkPropS7.h`, unions that steer the matches), all
    the same object as `ComponentMessage` or the entry; the bag's helpers keep placeholder names (`UnkBagName`,
    `UnkBagPair`; `BagKey` is inferred) and five drafts read `records.data` through local record structs
    (fn_71011715d0, fn_710116ed2c, fn_71003308b0, fn_7100b90740, fn_7100b8f764); the note for 0x7100dfb758 in
    `data/names.csv` still says "UnkPropBag" in prose.
  - (ai) **Open, from #959:** `fn_710024f918` (`src/game/CActorComponent/CActorComponent_KeyedMap_ovb0062.cpp`)
    stays on its local view `UnkToggle_ovb0062`: its active test reads the owner's +0x1a8, +0x1b0 and +0x1b4,
    and `CActor` has no layout to name them (no `CActor.h` under `include/`). Other units' views of a
    component's start (`UnkBaseComponent` in `include/game/UnkComponent.h`, `UnkDamageTriggerComponent_dtc`)
    are left for a sweep.
  - (aj) **Open, from #963:** `behaviortree::CBehaviorTree`'s own members are still one `u8 pad_0x10[0x90]`
    (`include/reflected/behaviortree/CBehaviorTree.h`; #963 found the entity at +0x10 and the root at +0x88).
    `tools/gen_classes.py`'s `"void*"` spelling is now unused and its comment, which still names
    `CBehavior`'s two members, is stale: remove both (a generator change; regenerate and check nothing moves).
    **Changed (#979, #981):** the spelling is now a row of `data/class_member_types.csv` and is used again
    (`CAnimTreeNode::blend_node`, `CAnimTreeControl::blend_control`); only its note, which still names
    `CBehavior`'s two, is stale (a data edit, not a generator change). `CBehaviorTree` is still one
    `pad_0x10[0x90]`.
  - (ak) **`tools/progress.py --version 2.1.0 --quality`, recorded for the first time since the
    documented-unknown tier (#960; run in the docs round after #964):** matching and clean in form **18.56%**
    (10,236 functions; hand-written, no steering form 18.56%, generated read and passed 0.00%); hand-written with
    a steering form 5.49% (3,060); generated, not yet read 48.81% (83,093). Names: loose 78 functions (0.07%),
    strict 56 (0.05%), touching a documented unknown 0; named 0.07% (76 = 25 from a source + 51 inferred).
    Generated `reflection-declared`, read and failed, not counted: 5,832 functions, 3.93% of code (2,060 and
    0.17% at the round after #957). Unchanged from that round but the last line.
    **Docs round after #1001 (2026-12-06):** matching and clean in form **23.32%** (17,585 functions;
    hand-written, no steering form 18.62%, 10,274; generated, read and passed 4.70%, the 7,311 of
    `reflection-declared`); hand-written with a steering form 5.43% (3,022); generated 48.81% (83,093), of it
    not yet read 44.11%; functional 0.62% (301); proved 0.62% (240). Names: loose 81 (0.08%), strict 58,
    touching a documented unknown 0; named 0.07% (79 = 26 from a source + 53 inferred).
    **Docs round after #1021 (2026-12-06):** matching and clean in form **23.44%** (17,836 functions;
    hand-written, no steering form 18.62%, 10,274; generated, read and passed 4.81%, the 7,562 of
    `reflection-declared`); hand-written with a steering form 5.43%; generated not yet read 43.99%; functional
    0.62% (301); proved 0.62% (240). Names unchanged: loose 81, strict 58, named 0.07% (79 = 26 + 53).
  - (al) **For the owner to confirm:** the documented-unknown tier is applied to the strict and loose name
    figures of `--quality` as well as to the generated family's read. That is the coordinator's reading of the
    option's words "the way inferred names are", labelled so in `docs/reference.md`, "Decisions made"; the
    owner approved the tier ("yes to the documented unknown tier") but has not said whether it reaches the name
    figures. Today it moves nothing there (0 functions touch one).
    **Also for the owner to confirm, the coordinator's calls of 2026-12-06 (not decisions):**
    (1) the tenth documented-unknown row, `CCharClassBaseTriggerComponent,field_0x58` (#991), was added on the
    coordinator's direction after a whole-binary search by #968's method found no reader; an eleventh, for
    `CTunable::field_0x20`, is open as #1003 on the same standard. (2) Inferred type names chosen without the
    engine's `C` prefix, because no source names the type: `PropertyBlackboardIds` (#990), `ActionInsertRequest`
    (#999), `animtree::AnimTreeInstance` (#997) (and earlier `PropertyBag`, `ComponentMessage`, `HeapBuffer`).
    (3) Layout work after the pass grows `reflection-declared` through `data/class_members.csv` and
    `data/class_member_types.csv` only (6,706 at the read, 7,311 in the census after #1001), which by the
    staleness rule (#979) does not void the pass; the coordinator intends another independent read after the
    current layout batches. (4) #986, #989, #993 to #997 and others were merged with `check` shown as skipped by
    the workflow's cache rule after the earlier passing run on the branch was confirmed (`docs/maintaining.md`,
    "Merging a pull request").
    **And the coordinator's calls of the later 2026-12-06 round (#1002 to #1021; not decisions):** (5)
    `tools/verify.py` gained a `gen_fields` step, so `data/reflection_fields.csv` is regenerated through
    `verify.py --regen gen_fields` rather than by a standalone generator run (#1017). (6) The eleventh
    documented-unknown row, `CTunable::field_0x20` (#1003), was removed again when the member took an inferred
    name from its writers, `reset_by_registry` (#1020), leaving 10 rows. (7) The rename of ten preset globals
    across 446 files (#1008) was treated as an ordinary pull request, not a sweeping revision for the owner.
    (8) #1019 and #1020 were merged with `check` skipped by the workflow's cache rule after an earlier pass on
    the same inputs.
    **And of the round #1023 to #1028 (not decisions):** (9) the type renames of #1027 (124 files) and #1028
    (299 files) went as ordinary pull requests, not as sweeping revisions for the owner; (10) a worker was
    allowed to edit the type spellings in `tools/gen_clones.py` for #1027 (the two names and the header path;
    `src/clones/` regenerated from it); (11) #1023 and #1026 were merged with `check` skipped by the cache rule
    after an earlier passing `check` on the branch (`gh pr checks` shows `check` skipping on both heads).
    **And of the round #1030 to #1043 (the coordinator's calls, made without the owner; not decisions):** (12)
    generator changes for deprecated field lines, nested enums, nested `CTunable*` classes, enum values and
    classes held by value were merged as ordinary pull requests (#1030, #1031, #1033, #1041, #1042), not as
    sweeping revisions for the owner. (13) Workers were authorised to edit `tools/gen_classes.py`,
    `tools/gen_reflection.py`, `tools/dread/declared_class.py`, `tools/gen_types.py` and `tools/gen_clones.py`
    for those changes, and one line of `tools/refl_attrs.py` (with its test) for #1037's rename. (14) The design
    call in #1033: no address in a header, and a declared class's statics declared at unit scope with asm labels.
    (15) Seven hold-back rows were added to `data/class_scope.csv` in #1035 (the E.M.M.I. AI subclasses) and
    removed again in #1042. (16) #1036 was merged with `check` skipped, its only file being
    `data/family_reads.csv`; #1040 and #1042 were merged with `check` skipped on the final head because CI
    reported that checks with the identical inputs had already passed (#1040: the identical tree; #1042: the
    earlier run had checked the merge with the same `main`). (17) The coordinator edited #1033's description to
    add an "After merging main" section. (18) `BehaviorKind` was chosen over leaving a placeholder name for
    `CBehavior`'s +0x28 (#1039). (19) #1041 added two inputs (`reflection_enum_values` and `gen_clones`) to
    `DECOMP_PATHS` in `.github/workflows/check-local.yml`, because a tool test requires it; it widens what
    triggers `check`. (20) Briefs K to O (#1043) were written for the Duet credit ending 2026-12-08 08:00 US
    Eastern, $340 of $360.
    **And of the round #1046 to #1059 (the coordinator's calls, made without the owner; not decisions; no
    description records them):** (21) #1055 was taken over locally and closed without merging, and its vector
    given a name of its own in a separate pull request (#1058, item (br)). (22) That type was named
    `base::math::Vector3` (inferred) rather than left as the placeholder `UnkVec3f`. (23) A merge of `main`
    was pushed to a cloud session's branches, as for #1040, for #1050: GitHub reported a conflict where a local
    merge was clean, and the result differed from `main` by the pull request's own three files. (24) #1046,
    #1050 and #1053 were merged with `check` skipped on the final head, because CI reported that a check with
    these exact inputs had already passed. (25) #1059 and #1044 were merged with `check` skipped, their only
    file being `data/family_reads.csv`. (26) #1053, a rule change to `tools/refl_families.py`, was merged as an
    ordinary pull request, and a fresh read followed (#1059). (27) Two prose edits under `tools/`
    (`tools/batch/tips.md` and a docstring in `tools/decl_plan.py`, the old type name's spelling only) were
    authorised in #1058.
  - (am) **Open, from #969, #972 and #982 (a class batch):** `base::UnkDefaultAllocator` and
    `base::UnkSubAllocator` (`include/base/UnkDefaultAllocator.h`) still do not derive from `IAllocator`. The
    batch: rename the `vf_0x..` calls in `src/base/UnkDefaultAllocator.cpp`, `UnkSubAllocator.cpp` and
    `UnkDefaultAllocatorGlobal.cpp` to the interface's names; reconcile three signatures (`vf_0x58(void*)`
    against `Contains(const void*)`, the default allocator's argument-less `vf_0x20` against
    `SetAllocationDisabled(bool)`; `vf_0x30` is typed `nn::os::ThreadType*` since #982); the destructor slots
    (plain `vf_0x0`/`vf_0x8`, the sub-allocator's constructor and destructor bound by asm labels), as
    `BlockPool` got in #969; names for the sub-allocator's own slots 25 to 27 (0xc8, called by the default
    allocator's Allocate; 0xd0, the chunk size; 0xd8, called before a free); then `GetDefaultAllocator`'s
    `reinterpret_cast` goes. #982 typed the sub-allocator's owner thread but kept its name `field_0x28` (a rename
    goes through `rename.py`). On the interface, `GetPeakUsedSize` (slot 19) is the weakest inferred name.
  - (an) **Open, from #966 and #967 (old-style invokers):** hand-written invokers still take
    `UnkReflValue* const* args`: 151 lines in 94 files under `src/` (none in `src/clones/`; a search on
    2026-12-06 that counts declarations and uses too, against #967's estimate of about 123 definitions). The four
    templates in `include/base/reflection/UnkReflValue.h` (`refl_SetFieldStrId`, `refl_SetFieldValue`,
    `refl_SetFieldMinNotify`, `refl_SetFieldApply`) need `tools/gen_clones.py`'s output regenerated with them
    (about 470 instantiations); `src/game_s1/fn_71001109c4.cpp`'s macro defines five. Converting one: the object
    through `static_cast<char*>(object)`, the arguments through `args->values`.
  - (ao) **Open, small leftovers of #966 to #973:** `base::HeapBuffer::vf_0x20` (slot 4, stores 3 through its
    argument; `include/base/HeapBuffer.h`); `fn_710007c080`'s declaration in `include/game/UnkTU56.h` still reads
    `(CRntFile*, void* data, u32 flags, u64 size)` where the second argument is the buffer and the fourth the
    allocator (its callers' views change with it); the registry view `UnkFileOpener_l07c1ac` and
    `UnkRegistry_0x70`; `CTypedValue::kind`'s name against what it holds (the allocation flags passed to the
    default allocator); `UnkReflTypedPtr::type` still `char*`, cast once where it meets the typed member. The
    property bag's leftovers are under (ah).
  - (ap) **Open, the documented-unknown tool's limits (#968, #974):** `tools/dread/documented_unknowns.py`'s
    `spans()` ties no name inside `offsetof(C, m)`, so `gen_classes.py` leaves a documented-unknown member's
    offset assert out; the fix is one more tie in `spans()` and the assert restored. The override rule's two
    documented limits: the preprocessor is not modelled, and `spans()` ties an override without reading its
    comment (the `--check` step does). Touching `gen_classes.py` or `refl_families.py` makes the passed read of
    `reflection-declared` stale by rule, so batch such changes and plan a re-read with them.
  - (aq) **Open, drafts that do not build:** `drafts.py build-check` builds 2,065 of 2,104 (#993, #999); #967
    fixed the 16 that #966 broke, and the 39 left fail for older reasons (missing headers, a renamed type, a
    missing id-table member, a redeclared global).
  - (ar) **Open, a one-function disagreement:** `refl_families.py --census` counts `reflection-undeclared` as
    11,604 and `progress.py --quality` as 11,603 (both run in the docs round after #999; 11,888 against 11,887
    when first seen). Find the function and which side is right.
  - (as) **Open, from #978, #981 and #997 (the animtree):** the hand-written views in
    `src/game/animtree/CAnimTreeNode/`, `CAnimTreeControl/`, `CLayerNode_Update.cpp` and `fn_71002dfb0c.cpp`
    cannot move onto the typed members until `data/class_methods.csv` has virtual rows for the animtree slots
    0x50 to 0x90; `AnimTreeInstance`'s local views listed in #997 (the destructor's `UnkTreeOwner_b0249`, which
    needs a layout of `CAnimTreeRes`'s count; the slot callers; the walkers of `animated_nodes`, whose keys
    `base::UnkPairArrays` spells `u64`; the reader of `CSkeletalAnimTree`'s listener). `blend_node` and
    `blend_control` stay `void*`: the engine graph objects behind them (nodes of 0xb0, 0x70, 0x40 and a game-side
    0x48 class; controls of 0x68 and 0x28; units 141 to 145) share no evidenced base. `AnimTreeInstance::field_0xf0`
    has no known filler; `CAnimTreeControl::time_left` has no writer of a positive value found.
  - (at) **Open, from #999 (`ActionInsertRequest`):** 47 draft files still hold copies;
    `CParams_EndSlide_l992c0c.cpp` keeps a local view (one unset request filled by two branches);
    `include/game/UnkTU1730.h` declares the 16-byte globals 0x710164b958 and 0x710164b968 as `UnkDesc_SpitSend`
    where `UnkS16` is meant; `UnkS12` is the same 12 bytes as `UnkTrackBlend`; `UnkRequest_7101176ea8` is the
    record without its mask, and `CAnimationComponent_SendActionRequestRecordToTrack` could take
    `const ActionInsertRequest*`, dropping a cast in every caller; `include/game/UnkTrackTiming.h` has no user left
    under `src/`, `include/` or `drafts/` (search, 2026-12-06). `CSamusMovementState::CParams` can now declare the
    record at +0x8.
    **Done since (#1006 to #1009):** `CSamusMovementState::CParams` declares the record at +0x8 with
    `offset_mode` and `offset` (#1006); the record's parts are `ActionBlendTime`, `AnimTimeRef` and `AnimTime`
    (`include/game/AnimTime.h`), `UnkTU1730.h` declares the two default times and the eight start presets with
    those types and inferred names, and `UnkS16`, `UnkS12`, `UnkAnimTime_ovb0009.h` and `UnkTrackBlend_ovb0082.h`
    are gone (#1007, #1008, #1009). **Still open:** `CParams_EndSlide_l992c0c.cpp` (fn_7100992c0c) keeps
    word-level local copies of the time and start (typed, its frame grows and it stops matching, #1009); the
    draft-only copies `UnkTrackTime_ovb0021`/`UnkTrackBlend_ovb0021` (eight movement-state drafts),
    `UnkBlendDesc_l45332c` and fn_710077b638's local struct; `UnkRequest_7101176ea8` and the unused
    `include/game/UnkTrackTiming.h` (both checked by search on 2026-12-06); the derived `CParams` views of #1006
    that set a derived vtable by hand.
  - (au) **Open, the census's large layouts and the header blockers (#984 to #998):** not started: `CWeaponMovement`
    (`pad_0x230`, 218 functions; the damage-request class of unit 1370), `CCameraCtrl` (`pad_0x11`, 68; its
    constructor lays out about 35 members over 0x11 to 0x1d8, six `CRntVector`s of unknown element types, so the
    whole class at once), `CAIAttackComponent` (`pad_0x138`, 0x210 bytes), `CBaseTriggerComponent` (`pad_0x80`,
    56; about 2.3 KB the constructor leaves unset); in progress: `CSamusMovementState::CParams` (128; **done**,
    #1006 to #1008, item (at)). **Since (#1023 to #1025):** `CWeaponMovement` (#1023), `CCameraCtrl` (#1024)
    and their base `CMovementComponent` (#1025) are laid out over their padding, with placeholders left (items
    (bh), (bi)); `CAIAttackComponent` and `CBaseTriggerComponent` are not started.
    `CCharClassAIComponent` (`pad_0x58`, 94): its 142 reflected fields live in a hand-written source the field
    tool does not read; a `gen_fields.py` change is parked on branch `claude/genfields-handwritten-20261206b` (no
    pull request), and twelve field types need spellings first (four enums, three 0x60-byte rule-set classes,
    `SDeathImpactDisplacement`, two collection globals), or the class and its 77 subclasses lose their headers.
    **Done (#1010, #1012, #1013, #1017, #1019):** `gen_fields.py` reads hand-written field functions, the
    spellings are rows (the rule sets laid out by hand), and the class is laid out to 0x500 with no padding left;
    what stays a placeholder there is item (bb).
    No header yet: `CCharClassTimelineComponent` until `CTimelineComponent::ENextPolicy` can be spelled;
    `CLogicActionTriggerComponent` until `CRntVector<std::unique_ptr<CTriggerLogicAction>>` can. `GameBBPropDef`
    (formerly `UnkIdSource`), the other half of `CGameBBPropID`, has an inferred name since #1016 but no sourced
    one (#993 lists what would give one). Local views left to
    move onto their classes: `CTriggerLogicAction`'s three (#984), the camera shake's and `CCameraFX`'s (#988,
    #992), the grapple point's (#995, which wait for a `CEntity` layout).
  - (av) **Open, a tool bug:** `python tools/tu_map.py --version 2.1.0 --function <addr>` rewrites
    `data/tu_map.csv` (356 lines changed when seen on 2026-12-06); a query must not write.
  - (aw) **Open, close calls the readers keep recording and nobody has decided (#985, #1011, #1021):**
    `StringPoolStorage`'s aligned storage (14 of #1021's functions), `CPointerType`'s `SlotFn` accessors,
    `behaviortree::CBehavior::status` (an `s32` with no enum and no values stated) and the placeholder file name
    `include/game/UnkTU1730.h` (its tokens are clean). Each is a judgement a stricter reader could count.
    **`CBehavior::status`, superseded (#1039):** #1026 kept the integer and the name `status`, with the row's
    evidence saying the name was doubtful (each base class's constructor stores its own constant, 7, 2, 3, 4, 6;
    no reader was found, so `SStatus::Enum`, which the statuses passed in arguments match, does not describe it).
    The fourth read (#1036) failed the name as claiming more than its evidence shows; #1039 renamed the member
    `kind`, typed it `behaviortree::BehaviorKind` (inferred; `include/game/behaviortree/BehaviorKind.h`) and
    says "no reader is known", not "none exists" (its reader search covered the constructors, the functions in
    their vtables and the tree's unit). Left: `include/game/UnkBehaviorTree.h`'s placeholder node struct still
    calls the word `field_0x28`. The other three stay open.
  - (ax) **Mostly done, #1026** (slot names inferred: the destructors, `GetSection`, `GetName`, `GetValueType`,
    `GetHash`; 0x10, 0x18 and 0x38 stay `vf_<slot>`, 0x18 being true in one table). **Left:** the three
    suffixed local types below, still in their sources (search, 2026-12-06). **Was open, from #1016 and
    #1021:** `GameBBPropDef` keeps its slots as `vf_0x0` to `vf_0x40` although its
    comment gives the roles of five (the section id, the name, the value's type, the word, a hash); the role of
    the `u32` word at slot 0x38 is unknown, and three suffixed local types remain (`UnkIdSource_b190`,
    `UnkIdSource_b239`, `UnkIdSource_b256`).
  - (ay) **Done, #1026** (`s64`, `kNoBoneMask` is -1; no reader orders it or does arithmetic on it). **Was
    open, from #1016 and #1021:** `ActionBlendTime::bone_mask_id` is a `u64` while the two transformers
    take it as an `s64`; make the signedness agree. The search behind the name could not see indirect calls to
    the skeleton transformer's slot 0x40.
  - (az) **Done, #1026** (renamed `maintain_frame_unit` through the member data). **Was open, from #1021:**
    `CCharClassTweakActionBaseTrack::maintain_frame_mode` holds an `AnimTimeUnit`
    (#1020), so a name ending in `_unit` would describe it better (a rename through the member data).
  - (ba) **Done, #1026** (it stays a documented unknown; the row now says its one write, in `CDaivoAIComponent`'s
    field registration, has no reader, so it cannot show what the flag records). **Was open, from #1011 and
    #1021:** `CVariable::field_0xa9`'s documented-unknown row has the thinnest
    evidence of the ten: its one true write, on a re-described inherited field, hints at a role. Two readers
    said so.
  - (bb) **Open, from #1012 and #1019 (`CCharClassAIComponent`):** 28 members keep `field_0x..` names (typed and
    initialised as refl_Construct sets them, `field_0x238` among them, beside the parsed id words) and
    `dynamic_smart_link_rules` and `dynamic_navigation_rules` stay `void*` until the navmesh registry
    (fn_7100ec0d20) is read; they gate the 84 functions the census counts through
    `CCharClassBehaviorTreeAIComponent`. `CPerceptionRuleSet::field_0x39` (copied, never registered) is the rule
    sets' one placeholder.
  - (bc) **Open, a generator limit (#1012):** `tools/gen_classes.py` cannot lay out a subclass that registers
    members inside its base's bytes (its rule puts a subclass's members after the base's), so the perception
    rule sets are hand-written in `include/game/CPerceptionRuleSetLayout.h`.
  - (bd) **Open, classes `gen_fields.py` still holds back (#1013, #1017):** `CBossRushManager::CTunableBossRushManager`
    (its configuration types `CBossRushSurvivalConfiguration` and `CBossRushDebugTime` have no spelling),
    `CCharClassCooldownXBossLavaDropsAttack`, `CChozoCommanderAIComponent`, `CCutsceneComponent` and
    `CDaivoAIComponent` (a member type not spelled yet); `CExplosionGfx`'s 17 rows stay out and it keeps its
    hand-written layout (`game/CExplosionGfxLayout.h`).
  - (be) **Open, from #1003 and #1020:** `include/game/UnkTunableEntry_b0235.h`, the registry's local view used
    by `UnkTU112_Tunables_ovb0235.cpp`, still names `CTunable::reset_by_registry` `field_0x20`.
  - (bf) **Open, local views the day's layouts left (as their descriptions list them):** the four light
    updates' views of `CBaseLightComponent` (#1002; they call slot 0x168 and read the render-light pointer and
    the entity's transform, none declared); `CEventPropComponent_b48.cpp`'s `UnkEventProp_b48` (#1004; the
    owner's ready state and slot 0x170); the derived `CParams` constructors' views (#1006; item (at));
    `fn_71009518d8.cpp` (#1000) and `CComposite`'s two (#1001, waiting for `CBehavior`'s slots 0x10, 0x48, 0x50).
    The `AnimTreeInstance` views and `Unk` member types are item (as).
  - (bg) **Process, from #1011 and #1021:** a passed sub-family that grows through layout data alone needs its
    own check: the read after about 785 such functions failed on one new shared type (`AnimTime.h`), fixed in
    #1014 and passed again in #1021. Layout briefs now carry the reader's quality bar (a new `include/game/`
    type a reflected class holds by value gets its enums used and no `Unk` alias), and a re-read follows each
    large layout batch.
  - (bh) **Open, the first placeholders in reach after #1028.** The layout batches #1023 to #1025 replaced
    padding but freed no function: each moved the first placeholder in reach of its group to a member or type
    further on (`CWeaponMovement: pad_0x230` 218, then `CMovementComponent: pad_0x3d` 241, then
    `CMovementComponent: UnkXform` 313, then `field_0x100` 313; `CCameraCtrl: pad_0x11` 68, then
    `UnkDeferredCallback`, then `field_0x18`). The ten largest groups, as the coordinator reported them from the
    pull requests' censuses (the four marked * are stated in a pull request body; the rest were not rerun for
    this round): `CMovementComponent: field_0x100` 313* (216 of them through `CWeaponMovement`);
    `CCharClassAIComponent: field_0x15c` 101*; `CCameraCtrl: field_0x18` 68*; `CBaseTriggerComponent: pad_0x80`
    56*; the `equals` group (`fn_71002b85e4` and five more) 55; `CAIAttackComponent: pad_0x138` 40; `CShape:
    pad_0x8` 35; `CDisplayObject: pad_0x10` 35; `CFilePathStrId::CFilePathStrId`, an `always_inline`, 31;
    `CBoneControl: pad_0x50` 27. Behind `CMovementComponent`'s and `CCameraCtrl`'s first placeholders stand
    their other placeholder members and `DamageRequest`'s fields (item (bi)), so naming one member frees
    nothing on its own.
  - (bi) **Open, leftovers of #1023 to #1028 (each checked in the tree on 2026-12-06):** `DamageRequest`
    (`include/game/DamageRequest.h`) keeps 43 typed `field_0x..` members and a 4-byte pad nothing touches;
    naming them means reading its some 80 hand-written consumers and their local layouts together; `WeaponHit`
    keeps `field_0xc` and `field_0x10`. `CollisionHit` keeps six typed placeholders; `CCameraCtrl` twelve
    (`field_0x18` to `field_0xc4`, each with what is known in #1024) and `CameraView` three; `CMovementComponent`
    twelve (#1025). The local views #1025 says its layout supersedes were not removed: thirteen movement views
    in `src/game/CMovementComponent/` (among them `include/game/UnkMovementComponent.h`), three 0x48-byte hit
    views that are `CollisionHit`, and the base part of subclass views such as `CSteeringMovement`'s and
    `CProjectileMovement`'s. `include/game/UnkXformNode.h` keeps its file name, and `UnkXformNode`, `UnkVec3f`
    and `UnkMatrix44` keep theirs (#1028); five notes in `data/names.csv` still say `UnkXform` (only
    `tools/rename.py` edits that file). `base::UnkDeferredInvokeTraits`, the out-of-line `Add` and `Remove`
    (`fn_71004f3cf0`, `fn_71004f3ea4`) and the local `UnkDeferredCallback_l76f344` remain (#1027).
  - (bj) **Process, lessons of 2026-12-06 (the coordinator's account; no pull request body records them):**
    run nothing else in a worktree while `tools/verify.py` runs there (a concurrent drafts build-check and
    `fakematch.py` broke a `gen_reflection` write with `OSError`); check a helper's bulk rename with a word-level
    diff (one dropped spaces in about 150 places and changed an include; #1028 records such a diff); run
    `git merge-tree` against a freshly fetched `main` before calling two open pull requests conflict-free
    (#1027 went `DIRTY` on adjacent `data/class_member_types.csv` rows); re-read a worker's stated facts first
    hand (#1024 was held, and two facts and one name were corrected before it merged).
  - (bk) **Open, a survey of `reflection-undeclared` (2026-12-06, read-only, the coordinator's; its script and
    output are not tracked):** 11,560 functions (1,934,000 bytes) in 1,334 classes; every class has at least
    one blocker and 870 have exactly one. By kind, as classes / functions / bytes held, then what fixing only
    that kind would free (upper bounds: the rule reports only a class's first layout error):

    | Kind | Held | Frees |
    |---|---|---|
    | a member type with no spelling (326 distinct types) | 675 / 6,188 / 1,012,316 | 322 / 3,035 / 442,760 |
    | names a nested type | 449 / 4,046 / 637,352 | 82 / 765 / 100,584 |
    | nested in another reflected class | 172 / 1,987 / 451,996 | 149 / 1,767 / 374,244 |
    | a hand-written type of its name | 201 / 1,722 / 197,524 | 125 / 1,039 / 90,860 |
    | does not convert | 110 / 957 / 226,004 | 36 / 304 / 50,708 |
    | of which deprecated field lines at offset 0xffffffff | 84 / 754 / 205,660 | |
    | a unit opens a namespace of its name | 19 / 228 / 99,884 | |
    | descriptor-only value classes | 163 / 503 / 64,936 | |
    | layout past the class data | 11 / 112 | |
    | wrong total size | 13 / 104 | |
    | overlap or misalignment | 7 / 42 | |
    | virtual table not pinned | 3 / 20 | |

    Together: the three nested kinds free 250 / 2,760 / 574,712; nested plus every spelling 849 / 8,295 /
    1,435,184; plus the hand-written types 1,027 / 9,822 / 1,586,360. For comparison, `tools/gen_classes.py
    --rule` (first reason per class, run for this round) leaves 1,177 of 2,355 reflected classes out: 537 for a
    member type, 254 naming a nested type, 171 nested, 125 a hand-written type, 42 not converting, 26 layout,
    19 a namespace, 3 a virtual table. The survey also said item (bd) is out of date for `CCutsceneComponent`
    (no unspelled member type left, held only by naming a nested type); this round could not confirm that from
    the data (its field registration names vectors through type objects that `data/class_member_types.csv`
    has no row for, and `gen_fields.py` reports its held classes only when it writes), so (bd) is unchanged.
    Three batches started from the survey on 2026-12-06: spellings, the `CAttack` hand layout, and generator
    support for deprecated field lines and nested types.
    **Since (#1030 to #1043), what the survey drove:** #1030, #1031, #1032, #1033, #1035 and #1042 (item (bl)).
    The class counts of this survey's rule table are no longer current; the sub-family counts are in item (bl).
  - (bl) **Done in part, the survey's batches (#1030 to #1042).** `reflection-undeclared` went from 11,560
    functions (1,934,000 bytes) to **5,052** (864,820 bytes), by `tools/refl_families.py --version 2.1.0` on
    `main` after #1043; `reflection-declared` from 7,562 to **9,152**, `reflection-open` from 3,018 to **7,881**,
    `reflection-functions` from 80 to **135**, `reflection-other` 3,870 to 3,996 (26,090 to 26,216 in all; the
    sources changed form, so the family grew by 126). Each pull request's own before and after for
    `reflection-undeclared`, as its description states it: #1030 (deprecated field lines) 11,560 to 11,460, with
    11 classes declared; #1031 (nested enums) 11,460 to 11,196, 31 classes; #1032 (`CAttack`'s layout from data,
    41 subclasses) 11,560 to 11,224 on its own base, all 336 freed functions landing in `reflection-open`;
    #1033 (nested reflected classes, the `CTunable*` pairs) 11,196 to 9,779, and 9,424 with #1032 merged in (133
    headers; 1,104 of its 1,417 freed functions went to `reflection-open`); #1035 (63 member spellings) 11,560 to
    9,246 on its own base and 5,564 at its head, merged with main through #1033; #1041 (enum values) 5,564 to
    5,492, 7 classes; #1042 (classes held by value) 5,492 to 5,052, 39 classes (`gen_classes.py --rule` 1800
    to 1839 of 2,355). #1034, #1038 and #1040 state that they did not move it. Most of what left
    `reflection-undeclared` landed in `reflection-open` (item (bm)), not in `reflection-declared`. Still out, as
    the PRs state them: 114 of 157 `CTunable*` hosts when #1033 merged (47 by `CCharClassAttack::tPresets`, which
    #1035 then spelled, 30 by a hand-written type of the host's name; other counts there are before #1035 and
    #1042, so stale); 62 of `CAttack`'s 103 descendants after #1032, 59 of them behind a hand-written subclass
    layout (`CChozoCommanderAttack` 19, `CKraidAttack` 10, `CScorpiusAttack` 9, `CHydrogigaAttack` 6); the
    nested `S*`/`T*` structs and the one-offs (`CSection`, `FloatingEntitiesInfo`, `CClass`, `CCollectionType`,
    `CPointerType`) that #1033 left for later. A fresh `gen_classes.py --rule` is the way to recount them.
  - (bm) **Open, a survey of `reflection-open` (the coordinator's, read-only, 2026-12-06, on the tree after
    #1035; not re-verified for this round).** 7,711 functions; 7,025 have a pad in reach; describing every pad
    would free 5,265; 140 leaf classes with only their own pads hold 1,377. **Lesson, confirmed by #1038 and
    #1040:** turning a pad into typed `field_0x..` members frees nothing. A placeholder member holds a function
    in `reflection-open` exactly as a pad does (`CCharClassAttack`'s six pads, #1038, became 22 rows of which 21
    are `field_0x..`; `CCharClassWeaponMovement`'s two pads, #1040, left `field_0x64`; the sub-family table was
    the same before and after in both). So `open` to `declared` needs names, or documented-unknown rows (only
    the owner's rule allows those, and the coordinator adds them), and names for `CCharClassAttack`'s 21
    remaining members need the AI-component members they are compared with named first (#1038 points to the AI
    component's floats at +0x13d4, +0x13d8, +0x13dc and +0x1110 and its slot 0x448 as the readers to start
    from). Also #1034: naming `CAttack::field_0x14` (`waiting_for_track`) freed 8 functions, not the hundreds
    expected, because each of the 41 declared subclasses has its own `pad_0x28`. **Candidates, largest first, the
    survey's estimates:** `CMovementComponent` and `CollisionHit` names about 489; the GUI classes under
    `CDisplayObject` about 468; `CCharClassAIComponent` with `CPerceptionRuleSet::field_0x39` about 346;
    `CLifeComponent` about 219; `CUsableComponent` about 192, with its subclasses. #1035's description lists the
    first placeholders it saw in reach at its head: `CCharClassAttack: pad_0x48`, `CMovementComponent:
    field_0x100`, `CDisplayObject: pad_0x10`, `CGameLink`'s `UnkGameLinkBase`, `CName`'s `UnkNameHash` (renamed
    `PrecomputedHash` in #1037), `CCharClassAIComponent: field_0x15c`, `CBaseTriggerComponent: pad_0x80`.
  - (bn) **Open, the read of `reflection-declared` (#1036 and after).** The fourth read of 2026-12-06 (seed
    2026120604, population 8,813, generator commit da4425280f4f, #1036) **failed, 18 of 20** on the strict
    reading (19 of 20 if an opaque enum fails only where `data/` itself records its values; 20 of 20 if a member
    counts only where the function's code touches it). The two failures were shared pieces, not placeholder
    tokens: (1) the 55 opaque enum rows of #1035 and the nested enums of #1031 were declared without values
    although the clone sources register them (`ICharClassFXCreateAndLinkEvent`'s `EFXType` and `ELinkType`);
    (2) `behaviortree::CBehavior::status`, a name its own evidence did not support, reaching every behaviour-tree
    class. **Fixes:** #1039 (the member is now `kind`, type `behaviortree::BehaviorKind`, inferred; this
    replaces #1026's note, item (aw)) and #1041 (all 238 named enums declared with registered values and
    descriptor types: `data/reflection_enum_values.csv`; 208 `s32`, 30 `u32`). **The fifth read passed
    (#1044): 20 of 20, seed 2026120605, population 9,152, generator commit 2dec55205c06** (an independent
    subagent; the tree after #1042). It judged both fixes sound. **Other readings it gives:** 14 of 20 if a
    member that only constructors write and nothing reads must be a documented unknown (`CBehavior::kind`,
    reached by 6 of the 20, would fail, as `CActorComponentDef::field_0x21` is treated); 0 of 20 if a generated
    source's own header comment counts against its functions; 20 of 20 if a member counts only where the
    function's code touches it. **Open from it, not counted by the reader:** (a) every `src/reflection/`
    file's opening comment says each class's functions sit in a namespace of its name with a getter and
    `T::refl_InitClass`, which is untrue for declared classes (their functions are the class's static members and
    the descriptor constructor is `CClass::CClass<T::refl_Description>`); the fix belongs in
    `tools/gen_reflection.py`, which also makes the pass stale by rule, so batch it with other generator changes.
    (b) The stricter reading above: a fix would make `kind` a documented unknown in `data/class_members.csv` and
    `data/documented_unknowns.csv` and drop `BehaviorKind.h` until a reader turns up (a call for the owner or the
    coordinator; #1044 judged distinct constants per class a meaning that supports the name). Its other notes:
    `behaviortree::SStatus` is a namespace holding `enum class Enum`; `StringPoolStorage`'s aligned storage; the
    generated headers' line about `pad_` arrays, present where a class has none; comments naming address-form
    functions or `Unk` paths in `ComponentFunction.h`, `ComponentMessage.h`, `CRntFile.h`, `StrIdVector.h`.
    `reflection-declared` counts toward the headline again while no generator commit follows 2dec55205c06
    (`progress.py --quality`). Close calls #1036 did not count: `CFilePathStrId.h` also
    declares `fn_710001a270` (not reached), `AnimTime.h`'s comment names `src/game/UnkAnimTime.cpp` and unit 1730,
    `StringPoolStorage`'s aligned storage; #1039 looked at the first two and left both (the function is matched
    and about 30 sources and 15 drafts call it through that header; the file and unit exist).
    **The sixth read passed (#1059): 20 of 20, seed 2026120701, population 9,285, generator commit
    242fd480a393**, the first since #1053 changed `tools/refl_families.py` (item (bu)). Its other readings: 0 of 20
    if comments that describe the old namespace form count against a function (the file comment of every
    `src/reflection/` file and the comment above `DREAD_REFL_GETTER_BODY_` in `include/base/reflection/
    ReflectedClass.h`, in reach of every `refl_GetClass` and descriptor constructor; the fifth reader noted the
    same without counting it; open point (a) above, **the fix in `tools/gen_reflection.py` is in progress as a
    separate pull request**); 19 of 20 if a placeholder anywhere in the source file counts
    (`CCharClassMushroomPlatformComponent::refl_MoveAssign` shares its file with `CMushroomPlatformComponent`,
    whose header has `pad_0x240`, `pad_0x3f8` and `pad_0x470`; its own text does not reach that class); 2 of 20
    if `StringPoolStorage`'s aligned byte storage counts (18 of the 20 reach it through `CStrId`); 20 of 20 if a
    member counts only where the function's code touches it. 18 of the 20 reach documented unknowns, each with
    its comment and row. None reaches `CountedRef`, `ErasedValueVector`, `CBaseGameLink`, `Matrix44` or `Vector3`
    or the eight newly valued enums. The reader judged the inferred names on their headers: `Vector3`'s
    word-by-word copies cast `this` to a `may_alias` `u32` array, a form a strict reader would question;
    `ErasedValueOps` still has `void* field_0x0[6]` and `ErasedValueVector` has `bool field_0x14`.
  - (bo) **Process, lessons of the round #1030 to #1043 (from the pull requests' own "Reusable" sections and
    descriptions):** (i) after merging main into a generator branch, regenerate and run `gen_classes.py
    --check`: two changes together can declare classes neither declares alone (#1033's description records two
    more classes declared once #1032 was merged in, 1,397 headers; that it failed `policy` this way is the
    coordinator's account, not in a description). (ii) `verify.py --regen` needs `gen_types` in its list or newly declared classes' pointer-type
    getters' named forms fall out of `data/functions` and those functions fall to `U` (#1035); and its lock wait
    wants `--wait 90`, because the default of 30 minutes timed out several times (the coordinator's account; no
    description records it). (iii) On Windows a regenerate can rewrite `src/reflection_types/` with line endings
    only: restore it from HEAD (#1038, #1040). (iv) A hand-written source that reads a generated member through
    a view of another type reads every use through the same accessor (#1032).
  - (bp) **Leftovers of #1030 to #1043 (each as the pull request states it):** an unrelated global `struct
    UnkNameHash` in `src/game/CAbilityEnergyWave/fn_7100305088.cpp` keeps its name (#1037).
    `include/game/UnkBehaviorTree.h` still calls the `CBehavior` word `field_0x28` (#1039). **Enums:** eight
    still opaque at namespace scope behind hand-written `: u32` declarations that generated units also include
    (`ELOSMode`, `ELOSCheckLevel`, `EInFrustumMode`, `EDamageType`, `EDamageStrength`, `EForcedDamageMode`,
    `base::serialization::EPersistence`, `gameeditor::EEditorModeDataFlow`; brief L, #1043, takes the
    hand-written declarations; **the eight are declared with their values since #1057**), 51 nested in undeclared classes, and hand-written forward declarations that no
    generated unit reaches still say `u32` (`EFXType`, `ELinkType` in `game/UnkTU2526.h`,
    `CCharClassToStateTrack::EMaintainFrameMode` in `src/base/reflection/fn_7100b04900.cpp`) (#1041).
    **Nested shapes:** #1033 left the nested `S*` and `T*` structs and the one-offs; #1031's table of shapes
    (182 classes whose first reason was a nested name, 155 of them only a nested `CTunable*`) is stale after
    #1033, #1035, #1041 and #1042, so recount with `gen_classes.py --rule`. **`CAttack`:** #1032's 59 hand-written
    subclass layouts, each a layout batch of its own, and `CRodomithonXSuckAttack` (reflected size 0x40 against
    its base's 0x190, a size mismatch in the reflection data); each declared subclass has its own `pad_0x28`
    (#1034). **Weapon movement:** `CCharClassWeaponMovement::field_0x64` has no reader (#1040).
    **Briefs (#1043):** K (`UnkVec3f` to `base::math::CVector3D`; `UnkMatrix44` and `UnkCopyMatrix` named), L
    (hand-written enum declarations take their descriptors' base and values), M (type names defined in more than
    one file: 234 today, 117 with different texts), N (`UnkRefHandle`, `UnkErasedVector`, `UnkGameLinkBase` and
    the two steering forms in `CGameLink.h`), O (`tools/refl_families.py` stops charging a function for a
    same-named declaration it does not use); K, M and N edit hand-written files, so each merges `origin/main`
    before every pull request and the maintainer regenerates what the sessions do not. **Settled by #1046 to
    #1059** (items (bq) to (bv)): the briefs are retired in `briefs/README.md`, and the eight opaque enums are
    declared (#1057).
  - (bq) **Done, the Duet credit of 2026-12-06 and 2026-12-07 (briefs K to O, #1043), pull request by pull
    request (each as its description states it):** **K** (vector and matrix names): #1055 (`UnkVec3f` folded
    into `base::math::CVector3D`) was closed without merging, item (br); #1056 named `UnkMatrix44` and
    `UnkCopyMatrix` `base::math::Matrix44` and `CopyMatrix` (inferred, no source names it; bytes compared with
    the system Clang 18 over 307 sources, `check` the proof of record). **L** (enum bases): #1051 gave 204
    hand-written declarations of 179 reflected enums the descriptors' `s32` with no byte change and left eight
    enums (24 declarations) for the regenerate. **M** (type names defined in more than one file): #1046, #1048
    and #1052 moved 35, 34 and 28 same-text definitions to one header each; #1054 included the SDK header in
    `malloc_init_ovb0042.cpp` and listed the layout disagreements, item (bt). `struct_check.py` now reads 136
    names in more than one file, 20 with the same text everywhere and 116 with different texts (61 with a
    function body in one file); it read 234, 117, 117 before the batches. **N** (handle and link names): #1047
    named `base::UnkRefHandle` `base::CountedRef` (inferred); #1049 named the type-erased array and its parts
    `ErasedValueVector`, `OwnedErasedValueVector`, `ErasedValue` and `ErasedValueOps` (inferred; kept a plain
    struct, not `CRntVector<ErasedValue>`, because `CRntVector`'s default member initialisers would change the
    constructors that build it field by field); #1050 named `UnkGameLinkBase` `CBaseGameLink` (reflection's name)
    and removed both steering unions, item (bs). **O** (`refl_families.py`): #1053, item (bu). **Local
    follow-ups:** #1057 regenerated `src/clones/` (it spells `base::CountedRef` and `base::math::Matrix44`, so
    the two aliases `UnkRefHandle` and `UnkMatrix44` are gone) and declared the eight enums with their registered
    values (their 24 hand-written declarations went to `s32`; six `data/class_member_types.csv` rows removed; no
    byte change, `verify.py` PASS with `O 96405 -> 96405`); #1058 named the second three-float vector
    `base::math::Vector3`, item (br), and the sub-family table did not move. Naming `UnkVec3f` freed no
    reflection function, so the open survey's estimate for that cluster (about 489, `CMovementComponent` and
    `CollisionHit`; item (bm)) depends on the other names in it, the coordinator's account.
  - (br) **Finding: two three-float vector types, not one (#1055's closing comment, #1058).** (1)
    `base::math::CVector3D` is trivially copied: eight compiler-generated copy, move and assignment operators
    of reflected structures that hold one (`CCooldownXBossLavaDropsMovementDef`,
    `KeyElementValue<TBigkranXSpitLaunchPattern>`, `CSamusMagnetGloveMovementState::CParams`,
    `minimap::CAnimatedValue::SAnimConfig`) match with a trivially copied member and fail with a user-provided
    word-by-word copy, and no source rewrite changes the compiler's operators. (2) The type #1055 renamed away
    needs its word-by-word copy: a trivial copy with an empty destructor breaks functions written against it
    (two of three in `src/game/UnkXformAngles.cpp`) and changes 273 files. (3) `src/game/UnkCollisionContacts.cpp`
    (six functions) fits neither single definition; only both types side by side reproduce it. On #1055's head
    merged with `main`, `check` showed 47 functions losing their match and 10 equivalence verdicts going stale.
    So `main` had the design right; the second type is `base::math::Vector3` in `include/base/math/Vector3.h`
    (inferred, so no `C` prefix; the header comment records the three pieces of evidence, and `CVector.h` points
    to it). Other names that start with the old one (`UnkVec3fR`, `UnkVec3f_<suffix>`, `UnkVec3fCopy_ovb0032`,
    `UnkVec3fOps.h`, `UnkVec3fVector`) are untouched. About 50 files define their own placeholder matrix or 2D or
    4D vector types (the coordinator's count) that could be folded into the named ones.
  - (bs) **Finding: a steering form recorded as needed can be retested cheaply (#1050).** Both one-member unions
    (around `CountedRef::ptr` and around `ErasedValue::ops`) had comments saying the original reloads the pointer
    after the count increment and reloads the array's fields after storing the table pointer. Made plain
    members, `check` on that head diffed all 10,264 objects with no `REGRESSION`, `DUPLICATE` or build failure and
    `data/functions/` came out unchanged: CI's `check` is enough proof, so a form's removal can be tried when its
    type is next touched. No new steering form was added. `fakematch.py`'s union count moves at its next run.
  - (bt) **Open: the layout disagreements of #1054.** Its step 3 table lists the types two or more files describe
    differently (from `UnkAtkLoaderObject_b0148` to `template UnkContactBuffer`), each with the
    offset and the two readings; **#1054 is the worklist, not copied here.** Merging any of them would mean
    guessing which file is right, so none was merged. Renaming the generic placeholders (`UnkSelf`, `UnkOwner`,
    `UnkNode`, `UnkEffect`, `UnkGraphicsSystem`) broke a compile or `decl_check` every time and was backed out:
    each file's copy goes to a function a header declares with the shared name, so they are one type seen
    differently. The same-text names left after #1046, #1048 and #1052 (20, each with its reason, in #1052's
    description) and the 61 with a function body in one file stay. `nn::mem::StandardAllocator` stays defined in
    `src/engine/SystemStartup.cpp` on purpose (the SDK header's `Initialize` takes `size_t` where the file has
    `u64`).
  - (bu) **Open: the rule change of #1053 is untested by a read.** #1053 made `tools/refl_families.py` look a
    name up for what the text means by it; a charge the text does not decide is marked `(by bare name)` in
    `--why` (40 open functions had such a first charge by its count from tracked files). About 121 of 9,285
    functions moved from `reflection-open` to `reflection-declared`. The sixth read (#1059) found that none of
    its 20 sampled functions is in the family only because of the new lookup (it ran the old rule on today's
    tree, in memory: all 20 are declared under the old rule too), so those cases are untested by a read and a
    random sample of 20 is expected to hold fewer than one. **Open: a targeted read of functions the rule change
    moved** (the functions in the old rule's `reflection-open` and the new rule's `reflection-declared`). The sixth reader's other readings are in item (bn).
  - (bv) **Leftovers of #1046 to #1059:** `data/names.csv` descriptions still mention the old type names
    (`UnkRefHandle`, `UnkErasedVector`, `UnkMatrix44`, `UnkVec3f`; changed only through `tools/rename.py`);
    `ErasedValueOps::field_0x0[6]` and `ErasedValueVector::field_0x14` keep their placeholders (nothing reads
    the first through this type, and the second sits where `CRntVector` keeps `grow_on_access`); `game_s2/
    WeakHandle.h`'s `UnkRefPtr` looks like the same counted reference as `base::CountedRef` (#1047; merging the
    two is a separate change); `UnkCallbackIdList` (anonymous namespace) and the `UnkValueHolder` template (a
    name shared with a struct) stay (#1046); the type-name conflicts left after brief M, for the reasons #1052
    and #1054 give; `drafts/game/UnkTU1376/fn_71008d1e1c.cpp` and `fn_71008d5200.cpp` still declare
    `CDoorLifeComponent::SState : u32` (#1051); `EXCellSpawnPositionMode` and `EDynamicSpawnPositionMode` are
    empty unscoped enums (filling both would declare `CSpawnPointComponent::Invalid` twice; #1051);
    `hand_enum_bases()` reads `EAttributeTarget` as a global enum (#1051). The `O` counts are still not
    reconciled: the function list holds 96,389 `O` and `check.py`'s summary reads 96,405 (#1057, #1058).
  - (c) Effort in the estimate: done in #863. (d) Member address cast as an offset form: done in #867.
    (e) `abi_facts.py --check-result-used` in the `check` job: done in #869; known gap: an address or size
    change in `data/functions/` does not trigger it on a pull request (the nightly does).
  - (f) Permuter pass over the minors: done in #864, #867, #870 (32 matched, 17 kept). Six functions stay
    skipped with a printed reason (five aliases of the vendored sort; one empty body after an initializer
    list). Caveat: the alias write-back was not exercised, and for an alias it would leave the note above the
    alias declaration.
  - (g) Default model: decided and done, #875.
  - (h) **The minors with no registers-or-order difference.** Tools in #865 (`--shard` with `--minor`,
    `.jsonl` as verdicts are reached, `--resume`). Triage of the first dry run's 54 fails: 13 real
    differences fixed in #871 (0x71000f4ebc marked major); 3 unclear (0x7101103080, and 0x7100e0fc00,
    0x7100ed5a04, already major); `--minor --unjudged` also judges every non-matching function in a file with a
    minor mark (0x7100ee6d00 was one). The test's fault classes:
    - A. a recursive call is not recognised as a call to the same function;
    - B. vector registers are compared as arguments of an unknown indirect callee that takes none;
    - C. a stack object's extent runs to the next address taken, so a neighbouring local is compared;
    - D. an object's contents are compared before the callee constructs or fills it;
    - E. the x8 result buffer's contents are compared before the call;
    - F. read-only data equal by bytes is compared by address;
    - G. the callees-write model lets a callee rewrite memory it provably does not write;
    - H. a store to the x8 result moved across a call;
    - I. an overload resolved by bare name (nothrow `operator new` for the plain one);
    - J. inputs C++ rules out (a bool other than 0 or 1) and a helper the original inlines where ours calls it.

    A, C, E, F, I and two parsing gaps are fixed in #872 (RULES 8; 0x71001d48cc became inconclusive and is
    marked major); D and H in #876 (RULES 9, no verdict changed). Rules-8 dry run over the 336: 71 `behaves`
    (recorded as functional in #874), 32 `fail`, 233 inconclusive (coverage 123, unresolved name 43, one-way
    branches 25, aliasing limits 24, other 12, a mutant also passes 6). **Open:** two new fails not yet read
    (0x710006deac, a stack argument differs at a call into nn::hid; 0x710010e470, a recursive call with a
    vector register differing); six fails whose first objection moved later (0x7100d55484, 0x710023b580,
    0x71002b3828, 0x7100ec32c0, 0x71001cb604, 0x710086697c); the rest are mostly B and G. **B, G and J stay
    strict;** sound versions of B and G only if the owner wants more functions through the emulator test.
    Next, in order: harness reach for the 233 (B5); the 42 held proved drafts (b), which no class batch frees; B
    and G as above. **Since (#884 to #886):** #884 resolved the names of 43 not-judged functions (none became
    `behaves`); #885 read nine fails: one real difference fixed (0x710013b0e0), eight faults of the test, among
    them the two new fails (0x710006deac an object's extent cut by an unrelated local; 0x710010e470 class B)
    and the class-G cases that the narrow version approved on 2026-12-02 will clear. #886 (RULES 10) made the
    `behaves` gate fail closed and judged every `behaves` row again: 461 rows in `data/equivalence.csv`, 234
    proved, 67 tested, 111 `behaves`, 49 `inconclusive`; 25 marks went back to minor and 10 functions back to
    `drafts/`. One of the 10, 0x7100079de0, was found to differ from the original (its result's fourth float
    is not the original's), so it is not promoted unchanged. Other "not judged" causes: vtables not paired with the original's, local statics with no
    original guard or shared across units, our out-of-line helpers with no original address.
- **Held on a declaration:** 0x7100dccd90 (is `g_unk_71727bd298` a property name or an id? #843),
  0x7100494c9c (matches as `u32`, but its caller tests a `bool`; as `bool` it does not match; #843) and
  `fn_7100e711dc` (byte-matches, but its callee's `UnkIdWords4` is move-only and local to a `.cpp`; needs one
  shared copyable record type, #848). `name_check.py` reports one `INLINE-STATIC` case, `StaticZero_b152()`,
  defined in two files with different statics (#841; not failing `--strict` yet).
- **Lean kit (#848):** `declfile.py` runs past the shell's 120-second limit, so workers do not read its
  output; `prepare.py` does not read `drafts/INDEX.csv` (it queued 94 functions that already had drafts,
  without them); workers sometimes keep their last attempt rather than their best; some globals that should
  go through the GOT come out PC-relative (hidden visibility on a shared declaration is the likely cause);
  `test_batch_lean.py` reads the live `build/lean/config.json`; `worktree_setup.py`'s proof step runs under
  the system Python and the Ghidra project is not linked into a new worktree. Next for the token cost: hand
  each worker its function's existing draft and make `declfile.py` fit the shell's limit. **Since:** #899
  hands each worker its draft by default and made the test hermetic; #900 added `--order nearest`. Still
  open: `declfile.py` and the shell's limit; refreshing pending jobs' reference matches in `coord.py wave`
  as a run matches more (#900: it needs the dump, capstone and the similar index on every wave, this run's
  matches counted as `O` before `check.py --update`, and every pending context file's reference section
  rewritten); workers that edit through the shell (copies, in-place rewrites) against `worker.md`, which asks
  for the Edit tool (#902), so `coord.py` or the worker's tool settings should refuse it.
- **Near-miss tools** (#811 idiom search, #812 unit assembly, #813 permuter rewrites): both permuter hits came
  from moving a load, so a "move one load" rewrite is the likeliest next gain (B6). Most remaining near-misses
  differ in block order, scheduling or commutative operand order, which source spelling does not decide.
- **Second machine:** setup and an overnight brief are in the main checkout's `build/coord/second-machine/`
  (local notes).
- **API credit:** about $164 of the December $200 was spent by 2026-12-01 (ledger `build/name_batch/ledger.csv`);
  the effort sweep (#853) and the model comparison (#875) came after. On 2026-12-04 the owner put the API
  batch tools aside for the rest of December; work runs on subscription agents.
- **Done, kept as a line:** `CFilter`/`CEvaluator` names and `CComponent` members (#840, #842); `drafts.py
  promote` at about 0.6 s a draft (#860); `journal_sync.py` prints UTF-8 on any console (#863); the token-cost
  plan (#834, measured in #848: start 8,400 tokens, $2.06 per matched KB).
