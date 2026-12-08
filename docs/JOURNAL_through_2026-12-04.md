# Journal: entries 2026-12-03 to 2026-12-04

The next part of `docs/JOURNAL.md`, moved here unchanged on 2026-12-08 because a tracked file may not pass
1 MB: the session log's entries dated 2026-12-03 and 2026-12-04 (newest first). Older entries are in
[`JOURNAL_through_2026-12-02.md`](JOURNAL_through_2026-12-02.md),
[`JOURNAL_through_2026-11-24.md`](JOURNAL_through_2026-11-24.md) and
[`JOURNAL_through_2026-11-22.md`](JOURNAL_through_2026-11-22.md); newer ones and the findings index are in
[`JOURNAL.md`](JOURNAL.md). Nothing here is edited after the fact except to fix a link.

## Session log (newest first)

**Lean kit fixes from lean-w1: filing grades includes as the worker did, LF registers.txt, land retires old drafts, worker.md in-src rules (#920, 2026-12-04).**

Four fixes to the lean matching kit (`tools/batch/lean/`), the kit problems found while landing lean-w1 (#914) and listed in `docs/reviews/2026-12-01/followups.md` item (r). No budget, stop line, model choice or other kit behaviour changes; no `src/` change.

1. **`coord.py file` graded a draft where the worker's includes do not resolve.** It graded `build/lean/drafts/<addr>.cpp` in place, but the worker's relative includes (`../../game_sN/...`) were written for its `src/<unit>/` folder, so the attempt failed to build or scored 0%, and `file_drafts` then treated that as "not closer" and kept the older draft. Now each such draft is first copied to `build/lean/filing/` with its relative includes rewritten (`drafts.rehome`, the code `drafts.py add` uses) from the folder the worker graded in (the result's `file`, else the job's target file); it is graded and filed from there, and the copy is removed. A text that does not compile is no longer silently skipped: it prints `FILING FAILED 0x<addr>` (the draft already filed stays), is counted in a final `FILING FAILED: N drafts` line, and `coord.py file` exits 1.
2. **`registers.txt` had CRLF ends on Windows.** `Path.write_text` translates newlines. It is now written with `newline="\n"`. `tools/permute.py` also strips each file argument (and skips an empty one), so a list that went through a shell with a trailing carriage return no longer fails with an OSError.
3. **`coord.py land` left the matched function's old draft.** After staging the matches it now retires each landed function's draft file and its `drafts/INDEX.csv` row through `drafts.absorb` (what `drafts.py absorb --write` runs), writes the index and stages the removals. A draft whose function the landed file does not define is left and named (`draft not retired`, exit 1).
4. **`worker.md`, "A target already in src/".** Two lines: read the target file with Read before the first Edit (it is not one of the 2 extra files), and never run try.py after a failed Edit (the file is unchanged, so the run measures nothing). `COORDINATOR.md` steps 5 and 6 and the `coord.py` docstring describe the new behaviour. `config.json` records verifier hashes only for the verifier files (`coord.py` is one): nothing to regenerate; a run already prepared keeps its old hash and must finish with the old `coord.py` (note added to step 6), and the next `prepare.py` records the new one. `worker.md` is not hashed.

**Land the 2026-12-04 bounded any-kind sweeps: large drafts and unjudged minors (#918, 2026-12-04).**

This runs two bounded `tools/equiv_test.py --any-kind` sweeps on 2026-12-04, with the per-function limits from #912 (`--max-memory-mb 6144 --max-seconds-per-function 1200`, three shards), and lands what they found.

- **Sweep A** judged the drafts that earlier sweeps had not: the drafts in `drafts/INDEX.csv` with no verdict from the 2026-12-03 or 2026-12-04 sweeps and no row in `data/equivalence.csv`. `build fails` and `registers or order` rows were skipped, as the earlier sweeps skipped them, and so were the three drafts that need more than 10 GB (0x7100d4db00, 0x71009ebbd8, 0x7100c8dde4). That leaves 304 drafts, 595,496 bytes.
- **Sweep B** judged the functions under `src/` marked `NON_MATCHING(minor)` that had no row in `data/equivalence.csv` (`--minor --unjudged`). Their difference is not registers or order, so no proof applies to them.

### Counts

| | behaves | fail | inconclusive | stopped at a limit | total |
|---|---|---|---|---|---|
| A (drafts) | 6 | 106 | 185 | 7 (4 memory, 3 time) | 304 |
| B (minors) | 4 | 35 | 218 | 8 (7 memory, 1 time) | 265 |

Sweep B judged 265 distinct functions. The list made beforehand from the `m` rows of `data/functions/` had 257, but the tool takes its set from the marks in the source, which is larger. One of the 265 (0x7100227448) is a byte match on main now, after #913 to #917. A limit verdict is never written.

### Landed

- **2 drafts promoted as functional** (`drafts.py promote --functional --write`; status U to M, tier 3): 0x71001e0820 (`src/game/UnkTU260/`) and 0x71009ca9fc (`src/game/CPhotoModeCameraCtrl/`). Both were judged again in place on their `src/` path. Both still behave, and their rows come from that run (`--write-from`). The earlier note on 0x71009ca9fc said `inconclusive` (a void result whose callers read one); today's rules compare it, and it behaves.
- **4 minors relabelled `NON_MATCHING(functional)`** (status m to M; rows `behaves`): 0x71001244ac, 0x71001b4aac, 0x71007f9f20, 0x7100e2d39c. Each keeps its old reason after the new mark.
- **31 minors relabelled `NON_MATCHING(major)`** because they fail. A minor mark claims the same behaviour, and the test found inputs where they differ. Their code is not changed; the bug list below has them.
- **`data/equivalence.csv`**: 259 rows written: 257 from sweep B and 2 from judging the promoted drafts in place (6 behaves, 35 fail, 218 inconclusive in all). `--prune --write` then took out one row: the sweep's inconclusive row for 0x7100227448, which is a byte match on main now. Every minor that was judged and could not be decided keeps its minor mark and now has an `inconclusive` row. 8 minors remain without a row; those are the ones stopped at a limit.
- `check.py --update`: 35 functions go from m to M and 2 from U to M. No function leaves O.

### Held (sweep A: 4 drafts that behave)

`drafts.py promote` held them on `decl_check`. The reason is in each one's note in `drafts/INDEX.csv`.
- 0x7100158130: declares g_unk_716e29bcd0 as an array of another element type than the tree's declaration (`UnkPool_1587f0`).
- 0x7100ab7774: its own definition has another parameter list than the tree's declaration of it.
- 0x7100b37c90: declares g_unk_7101a9cc50 as an array of pointers where the tree declares an array of bytes.
- 0x7100debf3c: its own definition takes `UnkTU2553Manager*` where the tree's declaration takes `UnkGameManager*`.

### Minor fail list (bugs, by address; not fixed)

Two kinds of failure. Most (18) differ only on an input where the original itself faults: our code makes a call, store or return before the point where the original faults, or makes one differently. That is most likely a load moved across a call or a store, and harmless on valid inputs, but no test or proof shows it. The other 13 differ in a value.

Differ before the original's fault (event number in brackets): 0x71000934b8 (1), 0x710013b0e0 (56), 0x71001b83f8 (0), 0x71001c9718 (8), 0x71001cb604 (13), 0x710027563c (13), 0x71002b3828 (13), 0x710086697c (7), 0x7100943118 (3), 0x7100b414f8 (4), 0x7100cfca0c (8), 0x7100d1f764 (8), 0x7100d64f70 (1), 0x7100d65410 (1), 0x7100d658e0 (1), 0x7100ea56f0 (5), 0x7100f44fd8 (16), 0x71011ed1e8 (7).

Differ in a value:
- 0x710007e7f8: ours returns where the original makes a call.
- 0x71011cf2a4: ours makes a call where the original returns.
- 0x7100129ff0, 0x710012a9a0: the stack object passed as the first argument of fn_7100125b1c holds other bytes.
- 0x710023b580: a byte of memory differs at a call.
- 0x7100b8b3bc: a float argument of a call through a pointer differs (zero where the original passes another value).
- 0x7100d54020: the third float argument of the first call through a pointer differs.
- 0x7100d54f28, 0x7100d551c8, 0x7100d55484: the first float argument of the fourth call through a pointer differs.
- 0x7100d668d4: the stack object passed as the third argument of fn_7100129910 holds other bytes.
- 0x7100e01680: the stack object passed to fn_7100000850 holds the original's bytes 8 bytes further on.
- 0x7100ec32c0: the stack object passed to fn_710007ecd4 differs in its first word.

Four more minors failed but were already relabelled major on main by #913 to #917. They keep main's text and are not in the counts of relabels above: 0x7100e0fc00, 0x7100ed5a04 and 0x7100ee6d00 (they differ before the original's fault), and 0x71000f4ebc (the stack object passed to fn_710120a274 differs). Their `fail` rows are recorded.

### Reusable

- `drafts.py promote --write` moves files while it runs. A sweep started at the same time died on a draft that promote had copied to `src/` and then moved back (`FileNotFoundError`). Start `--minor` sweeps only once the tree is settled.
- `--write-from` does not take a draft's verdict for the same function once it is in `src/` (a different file path). Judge promoted drafts again in place, as #909 did.
- A sweep run through a wrapper under `build/` must take the repository root from the worktree, not from `__file__`: `build/` is a junction to the main checkout, so `__file__` resolves to the main checkout's `tools/`.

**Land 48 drafts held by declaration or type conflicts (#917, 2026-12-04).**

This lands drafts that were held only because a declaration or type conflicted, from the #909 pool and the drafts #905 still held. Each conflict was settled from evidence:
- **An O definer** defines its own prototype.
- **`abi_facts`** gives argument counts and says whether the result is used.
- **The other callers** show what the function is passed and what they do with the result.

The losing side was then retyped:
- Usually the draft or a caller's local copy took the definer's signature exactly, with a cast at the call or inside the definition.
- The tree's header changed where the tree was wrong.

Every edit to an existing `src/` file or header was checked with `tools/baseline.py`, and every one came back UNCHANGED. That includes all 131 includers of `UnkGameManagerIdTable.h`, all 21 includers of `UnkTU2564.h`, and 68 includers of `CCollisionComponent.h` (through `hub_migrate.py`).

### Landed: 48 functions

| Tier | Functions | Bytes |
|---|---|---|
| O, matching | 2 | 1,072 |
| m, minor (equivalence `proved`) | 6 | 3,376 |
| M, `NON_MATCHING(functional)` (`behaves`) | 40 | 21,144 |
| **Total** | **48** | **25,592** |

**Matching:** 0x7100405854, 0x7100e711dc.

**Proved (minor):** 0x71001186d8, 0x710060ce44, 0x7100e71858, 0x7101066438, 0x710106bcfc, 0x71011b9a1c.

**Functional:** 0x7100117aa8, 0x71001932dc, 0x71001934e0, 0x710019d174, 0x71001c9550, 0x7100226104, 0x710024f71c, 0x71002d2aa0, 0x71003e3ab4, 0x71003e438c, 0x7100474d40, 0x7100498b30, 0x71005447a0, 0x710059b8d4, 0x7100661e24, 0x71006927ec, 0x71006b1228, 0x7100767ba0, 0x71007ff358, 0x71008d0a08, 0x710097a1fc, 0x710099bf20, 0x7100ad8550, 0x7100afa6ec, 0x7100c91878, 0x7100c91f48, 0x7100c99be8, 0x7100d56b08, 0x7100d570cc, 0x7100d5a990, 0x7100e71b88, 0x7101068c80, 0x710106cf74, 0x71010fa290, 0x7101105990, 0x710113c060, 0x710113cb74, 0x71011e1404, 0x71011e1e50, 0x710031ce68.

`data/equivalence.csv` gains one row for each non-matching function. They were judged with `equiv_test.py --any-kind --json` in batches of five and recorded with `--write-from`.

### Declarations changed in the tree

Each entry gives the symbol, the change, and the evidence.

- **`fn_71008d0a08`** (`include/game/UnkTU1376.h`): the result changes from void to bool.
  - `abi_facts` says callers use the result.
  - The definition returns a flag on every path.
  - The existing callers ignore it, which is harmless.
- **`fn_7101110964`** (the local copy in `CInPathPatrolAction/fn_710038ce9c.cpp`): the result changes from void to bool ("whether it could").
  - `abi_facts`: the result is used.
  - The BigFist callers test it.
- **`fn_71001932dc`** (the local copy in `UnkUnit285_UpdateActive_b46.cpp`): the f32 argument is dropped.
  - `abi_facts`: 1 integer and 0 float arguments.
- **`fn_71001934e0`** (`include/game/UnkTU211.h`): the result changes from void to bool, and the declaration moves into the header.
  - Its caller's local copy in `CHydrogigaPolypsAttack_Glow_ovb0090.cpp` is removed.
- **`fn_7100233910`** (`CAbilityMultiLockon_Targets_ovb0092.cpp`), **`fn_71003ad278`** (`CGoliathAIComponent_Hit_ovb0106.cpp`), **`fn_7100e71cc4`** (`UnkTU2564_Defs_ovb0234.cpp`, now in `UnkTU2564.h`):
  - Each caller's local copy now takes its matched definer's signature, with a cast at the call.
- **`fn_7100405854`** (`CCentralUnitAttackAction/fn_7100401a14.cpp`), **`fn_71001c9550`** (`UnkGraphicsSystem.cpp`), **`fn_71001186d8`** (`CSetClockwiseDirBlcValueAction_Run_ovb0113.cpp`):
  - Each caller's copy now takes the signature of the definition this PR lands, with a cast.
  - For 0x71001c9550 the definition keeps its own parameter type. Retyping that parameter in the definition changed its code (93% fell to 17.6%).
- **`fn_710015c250`** (`UnkTU179.h`): new header declaration taking `UnkHandle*`.
  - The `char*` copy in `UnkTU268_handlepool_ovb0169.cpp` is dropped, and so is its cast.
- **`fn_7100e71984`** and **`fn_7100e71e04`** (`UnkTU2564.h`): both now declared on `CRntSmallDictionary<CStrId, UnkIdWords4>`.
  - Their definitions in `CMinimapDef_ShrinkToFit_b49.cpp` spelled that same type through a local alias; the definitions now spell it out.
- **`fn_710019cf9c`** (`UnkTU224.h`, through `hub_migrate.py`).
- **`UnkGameManagerIdTable`**: six `CStrId` fields at 0x1d48 to 0x1d70 replace padding.
  - 0x7100c99be8 reads them.
  - All 131 includers are unchanged.
- **New layout headers for layouts that lived in `src/` files:**
  - `include/game/logic/collision/UnkShapeQuery_d56604.h`, from `src/game_hi/fn_7100d56604.cpp`.
  - `include/game/UnkChozoWarriorTuning.h`, holding `g_unk_71726d0e00`'s tuning block, from `CChozoWarriorAIComponent/fn_710049a178.cpp`.
- **Declarations the promoted files copied** went into unit headers with `decl_plan.py --grown origin/main` and `hub_migrate.py --plan`: 23 symbols, 47 copies.
  - New headers: `CNailongThornsAttack.h`, `CCharClassMushroomPlatformComponent.h`, and the two BigFist action headers.
  - `fn_7100233910` went into `UnkTU341.h` and `fn_7100a2bc3c` into `CTimelineComponent.h`.
  - Four more were placed by hand: `fn_7100e71cc4` in `UnkTU2564.h`, `g_unk_7101647788` in `base/math/UnkZeroVector3.h`, `g_unk_71016499d8` in `CChozoWarriorAIComponent.h`, and `CCollisionComponent_AddFlagsToFirstObjectWithId` in `CCollisionComponent.h`.
- **struct_check:**
  - `fn_710113c060` includes the existing `UnkStatics_710113f730.h` instead of its own copy.
  - `fn_710024f71c`'s local `UnkNamed` is renamed `UnkNamed_l24f71c`.
  - The cutscene drafts' shared placeholder names took per-file suffixes.

### Still held

**The tree side would change matched code, or needs a header move left for later:**
- **0x71005bb568:** the 16 local copies of `fn_7100ae986c` include one in `CGameBlackboard_Maps_ovb0064.cpp` that carries a load-bearing `noescape` attribute. A single header declaration would change either that file or the other callers.
- **0x7100b2aa4c:** its statics' member types live in a `src/` header (`src/game_s7/UnkStaticInitS7.h`) and need a layout move first.
- **0x7100de8ac4:** the tree declares it as `UnkLoadResult`'s asm-labelled destructor in `CGameManager.cpp`. Landing it needs a layout header and a real destructor.
- **0x7100d572f8:** its result type, an 8-byte record that only has a copy constructor, differs from the type the callers infer from their frames.

**Retyping changes code:**
- **0x7100494c9c:** it matches as it stands, but taking the callers' signature dropped it to an operations difference that `equiv_test` judges inconclusive. Its draft is restored.
- **0x7100e2eef8:** retyping its callee changes code, as #905 found.

**Declaration still unsettled:**
- **0x7100380a04:** its six u64 parameters are a steering form.
- **0x71004cee70:** the draft takes an `initializer_list`, while its callers pass a pointer and a count.

**Other:**
- **0x7100e948b4** and **0x7100eae988:** they now show no declaration problem, but they are held for the reasons in their `drafts/INDEX.csv` rows. These were not reworked here.
- **0x7100007320:** left alone, as asked.

### Reusable
- **Retyping a definition's parameter can change its code**, even with a `reinterpret_cast` straight back to the local layout. Re-grade after every draft-side retype. Where it does change the code, copy the definition's signature into the caller instead.
- **`drafts.py promote` keeps only its last `equiv.json`.** To record verdicts afterwards, re-judge the promoted `src/` files with `--any-kind --json` (five at a time) and use `--write-from`.
- **A full `baseline.py save --all` taken while editing mixes the states before and after the edits.** Baseline each edit on its own before making it, and for a header with many includers, save, revert, compare, and re-apply.

No function that is O on origin/main leaves O (`check.py --update`, compared row by row with origin/main).

**Land 0x71001922b0 and 0x7100594d5c: two matches held on the relocation ceiling (own jump tables) (#916, 2026-12-04).**

Lands two byte matches that #914 held in `drafts/` only because `check.py` counted unchecked relocations in them over a ceiling of 0. Both move to `src/` with `drafts.py promote` (no declaration changes were needed) and are `O`:

- 0x71001922b0 (1,764 bytes), `src/game/UnkTU211/fn_71001922b0.cpp`
- 0x7100594d5c (1,184 bytes), `src/game/CGooplotJumpAttack/fn_7100594d5c.cpp`

Every other relocation in the two functions is checked against the original and agrees. The owner approved raising the ceiling for these two jump-table cases on 2026-12-04.

### The unchecked relocations, and why each cannot carry an address

**0x71001922b0: 2 section-relative, both to the function's own switch jump tables.** Each is an ADRP + ADD pair whose target is the read-only data section the compiler emits for this function alone (`.rodata.<this function's mangled name>`), at offset 0 and offset 0x1c.
- The outer switch on the request's mode: 14 halfword entries (cases 0 to 13; the bound compare before the dispatch says 14). Each entry is scaled by 4 and added to an `adr` anchor inside the function; every target lands inside the function, cases 6 and 7 at the shared `return 0`.
- The inner switch on the slot (case 10): 11 byte entries (slots 1 to 11); every target lands inside the function, slots 7 to 10 at the shared null slot.

**0x7100594d5c: 1 section-relative and 28 unresolved.**
- Section-relative, 1: the switch on the new state, 4 byte entries (states 0 to 3) in the function's own read-only data section, offset 0; every target lands inside the function.
- Unresolved, 28, all GOT loads of the function-local statics of two inline helpers defined in `src/game_s2/UnkSpitSend.h` (`UnkAll_SpitSend()` initializes its static from `UnkNone_SpitSend()`, so both appear; they come in through the inlined send helper of each animation request):
  - `UnkAll_SpitSend()::s_value`, 5 loads, all through one GOT slot that points into .bss in the original.
  - The guard variable for `UnkAll_SpitSend()::s_value`, 9 loads (the tests, `__cxa_guard_acquire`, `__cxa_guard_release`), all through one GOT slot: .bss, just after the static.
  - `UnkNone_SpitSend()::s_value`, 5 loads, one GOT slot: .bss.
  - The guard variable for `UnkNone_SpitSend()::s_value`, 9 loads, one GOT slot: .bss, just after the static.
  These are the same four .bss variables #915 found for 0x7100a870ec. Such a symbol is emitted as a weak object in every unit that inlines the helper and has no name that can be bound to an address.

### How the jump tables were compared with the original's

For each table, a script outside the repository read the matched object's relocation records (the ADRP + ADD pair and the target section and offset) and the table's bytes in that section, then decoded the original's ADRP + ADD at the same instructions to find the original's table. In each case:
- the original's table lies in the module's .rodata (the two tables of 0x71001922b0 are adjacent there, as ours are in the function's section);
- the entry count from the bound compare (identical on both sides, since the code bytes match) equals the size of the table the compiler emitted, with nothing else in that section range;
- the original's bytes over that length are identical to ours, entry width included, and the `adr` anchor and dispatch instructions are part of the matched code, so the relative targets are the same;
- every decoded target lies inside the function.

No table bytes are recorded anywhere tracked.

### Gates (local)

- `check.py --version 2.1.0 --update`: both `O`; no REGRESSION, DUPLICATE, REFS or hand-written RELOC line. The only failures are the three expected `UNCHECKED` lines above (0x71001922b0: section 2 > 0; 0x7100594d5c: section 1 > 0 and unresolved 28 > 0). The coordinator then raised the ceilings with `check.py --version 2.1.0 --update --raise-reloc-ceiling 0x71001922b0,0x7100594d5c`, which passed with none of those lines; the second commit carries `data/reloc_ceiling.csv`.
- `decl_check.py --strict --base origin/main`: PASS (multi-file 166 -> 166).
- `struct_check.py --base origin/main`: PASS.
- `fakematch.py --unset --strict`: no new unset reads (the 5 already marked as the original's own).
- `policy_check.py --base origin/main`: 0 problems (5 files checked).

**Land 0x7100a870ec and 0x7100ee8838: two matches held on the relocation ceiling (#915, 2026-12-04).**

Lands two byte matches that #914 held in `drafts/` only because `check.py` counted unchecked relocations in them over a ceiling of 0. Both move to `src/` with `drafts.py promote` (no declaration changes were needed) and are `O`:

- 0x7100ee8838 (1,644 bytes), `src/game/UnkTU2577/fn_7100ee8838.cpp`
- 0x7100a870ec (1,152 bytes), `src/game/CMapAcquisitionComponent/fn_7100a870ec.cpp`

Every other relocation in the two functions is checked against the original and agrees.

### The unchecked relocations, and why each cannot carry an address

Each one is a GOT reference to a function-local static of an inline helper, or to that static's guard variable. Such a symbol has no name that can be bound to an address (it is emitted as a weak object in every unit that inlines the helper), so the ratchet allows it only by raising the function's own ceiling.

**0x7100ee8838: 2 unresolved.**
- `GameManagerIdTable()::s_table`, 1 GOT load: the static of the inline `GameManagerIdTable()`, defined in `include/game/UnkGameManagerIdTable.h`. In the original its GOT slot points into .bss, at a block exactly the size of `UnkGameManagerIdTable` (0x2578 bytes).
- The guard variable for `GameManagerIdTable()::s_table`, 1 GOT load. In the original it points into .bss immediately after the table, and the function passes it to `__cxa_guard_acquire` and `__cxa_guard_release` (both calls checked).

**0x7100a870ec: 8 unresolved.** Both helpers are defined in `src/game_s2/UnkSpitSend.h`; `UnkAll_SpitSend()` initializes its static from `UnkNone_SpitSend()`, which is why both appear. They come in through the default constructor of the function's local transition record.
- `UnkAll_SpitSend()::s_value`, 1 GOT load: .bss in the original.
- The guard variable for `UnkAll_SpitSend()::s_value`, 3 GOT loads (the test, `__cxa_guard_acquire`, `__cxa_guard_release`), all through one GOT slot: .bss, just after the static.
- `UnkNone_SpitSend()::s_value`, 1 GOT load: .bss.
- The guard variable for `UnkNone_SpitSend()::s_value`, 3 GOT loads, all through one GOT slot: .bss, just after the static.

Each target was read from the matched object's relocation records and from the original's GOT slot at the same instruction. Each symbol goes through one slot only, and each slot points at its own .bss address, so the 8 references name four distinct variables, no more.

### Gates (local)

- `check.py --version 2.1.0 --update`: both `O`; no REGRESSION, DUPLICATE, REFS or hand-written RELOC line. The only failures are the two expected `UNCHECKED` lines above (0x7100a870ec: 8 > 0; 0x7100ee8838: 2 > 0). The ceilings are raised with `check.py --version 2.1.0 --update --raise-reloc-ceiling 0x7100a870ec,0x7100ee8838` (not yet run on this branch).
- `decl_check.py --strict --base origin/main`: PASS (multi-file 166 -> 166).
- `struct_check.py --base origin/main`: PASS.
- `fakematch.py --unset --strict`: no new unset reads (the 5 already marked as the original's own).
- `policy_check.py --base origin/main`: 0 problems.

**lean-w1 (two arms): 1 match and 3 proved functions land, 4 matches held for ceilings (#914, 2026-12-04).**

Lean batch lean-w1 (2026-12-04): 40 one-function Sonnet jobs on 1-2.5 KB functions, queued by `--order nearest`, budget 3 graded attempts, in two arms for #899. The treatment arm (`lean-w1t-20261204`, 25 jobs) was shown each function's prior draft; the control arm (`lean-w1c-20261204`, 15 jobs) was not. The control arm's commits are cherry-picked onto this branch (the arms share no source file).

**Landed in `src/`: 4 functions, 5,528 bytes.**
- Matching (O): 0x7100505b60 (1,652 bytes, control), `src/game/CEmmyGrabSamusAttack/CEmmyGrabSamusAttack_InitStates_l505b60.cpp`. Its old draft is retired (`drafts.py absorb`).
- Verified equivalent (minor, `proved` by the symbolic proof, rows in `data/equivalence.csv`):
  - 0x710050e4dc (1,032 bytes, treatment): two loads of the second id search in the other order.
  - 0x71005a9a04 (1,192 bytes, treatment): after the permuter, 2 instructions in another order (5 before). The draft declared its callee 0x71005a9eac with its own struct; it now declares it with the type the callee's definition uses (`UnkHecathonAI_b60`) and casts at the call, which let `promote` take it.
  - 0x71005fb718 (1,652 bytes, control): vtable GOT load and offset adds in the prologue in another order.

**Byte matches held in `drafts/` (4, 5,744 bytes).** They match, but `check.py` counts unchecked relocations in them over a ceiling of 0, and this branch raises no ceiling. Each is filed as a `match` row whose note gives the reason; the owner decides whether to raise the ceilings:
- 0x71001922b0 (1,764 bytes, treatment): 2 section-relative references, both to the function's own switch jump tables.
- 0x7100594d5c (1,184 bytes, treatment): 1 section-relative reference (its switch jump table) and 28 unresolved: the local statics of the inline `UnkAll_SpitSend()` and `UnkNone_SpitSend()` (5 each) and their guard variables (9 each).
- 0x7100ee8838 (1,644 bytes, treatment): 2 unresolved: the static of the inline `GameManagerIdTable()` and its guard variable.
- 0x7100a870ec (1,152 bytes, control): 8 unresolved: the statics of `UnkAll_SpitSend()` and `UnkNone_SpitSend()` (1 each) and their guard variables (3 each).

**Registers/order results (5).** The permuter (`permute.py --write`, 1,500 tries each) matched none. It moved 0x71005a9a04 from 5 differing instructions to 2 and 0x7100a9ad48 from 6 to 5; 0x7100f8e1ac (8), 0x710050e4dc (2) and 0x71005fb718 (10) did not move. The symbolic proof proved 0x710050e4dc, 0x71005a9a04 and 0x71005fb718 (above). 0x7100f8e1ac and 0x7100a9ad48 came back inconclusive and stay drafts (`registers or order`).

**Drafts.** 32 jobs ended as drafts: 30 that differ and the 2 inconclusive registers/order results. A new attempt was filed where it is closer than the row already there (18: treatment 11, control 7). Where the earlier draft was closer, it was kept (14: treatment 9, control 5). Each has a graded row in `drafts/INDEX.csv`. `drafts.py build-check --base origin/main`: the branch breaks no draft and repairs 5.

**Declarations.** `decl_plan`/`hub_migrate` moved 0x710059531c into `include/game/CGooplotJumpAttack.h` and 0x710059d3ec into `include/game/UnkTU852.h`. `g_unk_710164b590` was not plannable (a global in no unit's data span). It is now declared once, by hand, in `include/game/CUsableComponent.h`, beside the callee that takes it.

### The two arms, apart

| | treatment (drafts shown) | control (no drafts) |
|---|---|---|
| jobs | 25 | 15 |
| byte matches | 3 (0x7100ee8838, 0x71001922b0, 0x7100594d5c) | 2 (0x7100505b60, 0x7100a870ec) |
| matched KB | 4.48 | 2.74 |
| registers/order | 4 (2 proved) | 1 (proved) |
| graded attempts | 69 | 38 |
| matched_on_attempt | 2: two, 3: one | 1: one, 2: one |
| API-equivalent $ | $4.96 | $3.56 |
| $ per matched KB | $1.11 | $1.30 |
| share on jobs with no match | 89% | 87% |
| median start | 8,072 tokens | 7,963 tokens |

**Contamination.** The control worker on 0x7100a870ec reported that it opened that function's prior draft in `drafts/`, which its arm was not meant to see. It says it did not reuse it. Count that job as contaminated: without it, the control arm has 14 jobs, 1 match, 1.61 KB and about $2.21 per matched KB.

**Conclusion.** With 3 matches against 2 (or 1 uncontaminated), this does not measure whether showing prior drafts makes a difference. The match rates are 12% and 13%. The dollars per matched KB are within the noise of one match either way. The treatment arm's longer contexts did not visibly raise its start (8.1k against 8.0k tokens). What the batch does show: in each arm, the function queued first (nearest score 0.99 and 0.97) matched. The other matches came at queue ranks 6 and 19 of 25 (treatment) and 5 of 15 (control). The registers/order results came at ranks 2, 3, 5 and 16 (treatment) and 12 (control). Against earlier runs: the pilot's top-sample Sonnet arm cost $1.86 per matched KB and #903 cost $2.61. Both arms here are cheaper per byte matched, but 4 of the 5 matches cannot land without a ceiling raise.

**Recommendation for the next batch.** Decide the ceiling policy for jump tables and the statics of inline helpers before running it: here they kept 4 of 5 byte matches out of `src/`.

### Reusable findings (from the workers' notes)

- The commonest blocker is a reload or re-check that the original keeps and Clang folds. Examples: a member reloaded and tested for null again before hiding an effect (0x710087aa74); a global string pool reloaded and null-checked before each of eight default inits (0x7100edb95c). The opposite also happens: the original reuses one pool load across several inits where ours reloads (0x71010f41a0). A stack vector is reloaded from memory after calls in the original but kept in registers in ours (0x71001e6cf4).
- Register choice around large member offsets: the original keeps an address formed from a large offset in a callee-saved register, where ours forms it again (0x7100844408) or hoists it where the original rematerializes it (0x7100899780).
- Tail duplication: in an inlined state request, Clang duplicates a tail and its bound test where the original shares one tail (0x7100a8a670).
- Stack-slot sharing and frame size (one temporary more or less) are the next commonest differences (0x7100a39310, 0x71004fb4ec, 0x710054efb0).

### Kit problems met while landing (for a kit pull request)

- `coord.py file` grades `build/lean/drafts/<addr>.cpp` in place. A worker's include written relative to its `src/` path (`../../game_sN/...`) does not resolve there, so the attempt grades as 0% or does not build, and the older draft is kept. Six were filed again from the path the worker graded, with `drafts.py add --replace` (which rewrites the includes): 0x710050e4dc, 0x7101191cc0 and 0x7100844408 (treatment); 0x7100448430, 0x71008bdd84 and 0x710054efb0 (control).
- `build/lean/registers.txt` is written with CRLF line ends. Under Git Bash, `$(cat build/lean/registers.txt)` passes each path with a trailing carriage return, and `permute.py` skips it with an OSError.
- `coord.py land` leaves the function's earlier draft in `drafts/` when the match goes to `src/`.

**Land the M last-mile pilot: two matches, one order-only text; line parked (#913, 2026-12-04).**

Lands the M last-mile pilot (lean kit, `prepare.py --from-src`, #911): one-function Sonnet jobs that start from a `NON_MATCHING(functional)` text already in `src/` and try to take it to a match. The kit's stop line ($5.00 API-equivalent per matched KB, applied once 20 functions were finished) ended the run after 24 of the 40 queued jobs; 16 stay queued and were not run.

**Outcome in numbers.** 24 jobs: 1 match, 5 registers-or-order results (4 `order`, 1 reported as `registers` that trymatch grades as operations), 18 failures. $3.27 API-equivalent, 95% of it on jobs where nothing matched; $8.22 per matched KB, over the $5.00 line, so **the M last-mile line is parked** (the plan's rule: fewer than 3 matches or over $5/KB). The one model match came on attempt 3, with a reference; it started at 76.5% closeness. Counting the permuter's match below, the run turned 772 bytes from M to O, about $4.3 per matched KB, still too few matches to reopen the line.

**Landed.**
- `fn_71001545d0` (408 B), **matching** (M -> O). The worker rewrote the inline identity-matrix helper as one zeroing loop over the sixteen elements from the second on, a stride-5 loop for the diagonal, then the first element, which is the store order the original has. Its `behaves` row is pruned.
- `fn_7100ac90a8` (364 B), **matching** (M -> O). The worker's text (an `order` result) split the 16-byte pair at 0x120 into two 64-bit fields and moved the vtable store at 0x130 first; `tools/permute.py` then matched it by moving one pair's reset one line up (65 tries). Its `behaves` row goes with the match.
- `fn_7100fee85c` (404 B), **order only, tested** (M -> m, tier 3). The worker's text drops a `__builtin_memcpy` used to store the previous-node pointer (now a plain assignment) and forms the source value's address before the null check; it is `order` (the original forms that address before touching the key's reference count). The permuter found nothing in 5000 tries; `equiv_test.py` says `tested` (the symbolic proof refuses: a register live into the loop's join block holds a value ours does not). Kept because it is no worse in tier than the committed functional text and reads better (no memcpy steering form); marked `NON_MATCHING(minor)`.

**Restored to the committed text.**
- `fn_71009a0984` (`order`, 99%): tested, not proved (the symbolic proof refuses on a guard variable's GOT slot); the text only traded a 4-byte-aligned 64-bit field for two 32-bit fields and a chained zeroing, no clearer than what is committed. Keeps its `behaves` verdict.
- `fn_7100fee9f0` (`order` with a node constructor that removes both of the committed text's barriers): tested, not proved; the constructor puts a second, different definition of `UnkIdMapNode_b0213` and `UnkIdMapValue_b0213` beside `fn_7100fee85c`'s (the two functions copy the value with different callees), so `struct_check` fails. Keeps its `behaves` verdict.
- `fn_710119780c`: the worker's "registers" result grades as operations (the section pointer and a GOT slot trade registers, plus a local alias); same tier, no clearer, so restored.
- The 18 failures: every edited text (and the locals some renamed) went back.

**Recurring causes in the failures (build/lean/results), for whoever picks this up:**
- Frame slot merging: the original keeps separate stack slots for ids or masks used on two branches, ours shares them (frames 0x80 vs 0x90, 0x30 vs 0x40), in three functions.
- Loop form: the original walks a pointer to base plus count times 8 where ours counts an index; another has loop strength reduction biasing the record base so offsets go negative; another a pre-index writeback load the original lacks.
- Hoisted address of a member: the compiler forms the address of a member once with a writeback load where the original reloads it from the object (a weak-handle release), and the reverse in the two hash-map copies (address formed before a reference-count compare in the original).
- Compare chains: guard polarity, a `kind == N && ptr` test emitted as a null check first, an `fccmp` chain in another order, a bool tested with `cbnz` instead of a bit test.
- Store order of adjacent fields: two of the five near results were only this; the permuter fixed one.

Reusable: a pilot of this kind matched about one job in 24 at about $0.14 a job; the permuter on the `order` results was worth one match in five for no model tokens, so it should run on every registers-or-order result before a model retry.

**equiv_test: per-function time and memory limits, by a supervised worker process (#912, 2026-12-04).**

`tools/equiv_test.py` gets per-function limits: `--max-seconds-per-function SECONDS` and `--max-memory-mb MB`. Both are off by default. Without them the run takes the same path as before and no committed verdict changes. Until now an unattended sweep needed an outside driver to kill a whole invocation when one function grew past what the machine could hold, and every other function in that invocation was lost with it (2026-12-04: three drafts went past a 10 GB cap).

**Mechanism: a supervised worker process.** With a limit set, the process judges nothing itself. It starts a worker, the same command line in a child process (a wrapper script that patches the module works too, since the worker reruns `sys.orig_argv`). The worker judges the functions in order. Before each one it writes that function's row to a "starts" file, and it appends each verdict to the progress `.jsonl`. The supervisor polls every second. It measures the worker's whole process tree (`tree_memory`; on Windows a venv's `python.exe` is a launcher, so the real interpreter is its child) and the current function's wall-clock time. When a limit is passed it kills the tree (`kill_tree`), gives that function a limit verdict, and starts a new worker. The new worker takes every verdict reached so far as resumed and goes on with the next function. A worker that crashes while judging a function gives that function a limit verdict too (`exit`). The summary, `--json` and `--write` happen once, in the supervisor (`finish()`, moved out of `main()`), from the last worker's complete list.

I chose a child process over in-process checks because a kill cannot leave shared state half updated. The worker's memory goes with it. Only the supervisor writes the table, and only at the end. The files a worker writes are either replaced whole (the P-code cache, through a temporary file and a rename) or rewritten by the next worker (objects, mutants). The other option was an asynchronous exception at a cooperative check, like `bounded()` for the cross-check. That can arrive between any two bytecodes of a cache update. It also could not have used an object count as its measure (see below).

**Limit verdict: `inconclusive`, never recorded.** Its detail reads `limit: memory (past N MB after T s)` or `limit: time (...)`, and `--json` gets a `"limit"` field. `--write` writes nothing for it. The row the function already had stays as it was, including under `--rejudge`, which would otherwise take it out. A limit describes what the machine could afford, not what the function does. `--resume` does not take a limit verdict either, so a later run with more headroom judges the function again. A proved function stopped during its cross-check also gets the limit verdict, and its detail says the proof holds. This differs from `cross_check()`'s own bound, which leaves the function proved. The new limits grant nothing; a `--cross-check-memory` below `--max-memory-mb` lets the old bound act first.

**Where the memory goes** (0x7100d4db00, profiled in one process). It is not the oracle's first inputs: 8 kept runs and about 1.16 GB of process memory after `more_inputs`. It is `hardened_rounds`. `hardened_inputs` plans 1,032 extra runs of the original for this function (512 alias shapes, the most `ALIAS_LIMIT` allows, plus a CLOBBER twin of each and of every kept input). Each run is appended to `oracle.orig_runs[a]` and kept alive until the comparison. Memory grew steadily with them: 2.2 GB at 415 runs, 8.6 GB at 737, and 9 GB (the profile's cap) at 754, which is 754 of the roughly 1,040 runs that would be kept. Later alias inputs make longer runs: about 3 MB of `events` per run (the per-byte memory deltas each checkpoint records, the tuple built in `pcode_emu.Machine`), then `stale_ev`, `traced` and `call_log`. tracemalloc saw much less live data than the process held (1.3 GB traced at 5 GB), so the rest is allocator retention around those runs. An in-process count of objects would have missed it, which is a second reason to measure the process. #904 already shows the memory comes back once the runs are released.

**No peak reduction is included.** The lever is clear: compare each hardened run against the lift as it is made and keep only what coverage, `LAST` and the mutant gate read, or store `events` deltas more compactly. Either changes what `check()` and `survivor()` see, so neither is cheap enough here to show unchanged verdicts. It is left for its own change.

**Measured** with `--max-memory-mb 6144 --max-seconds-per-function 1200`, on the three drafts last night's driver killed, in one invocation:

| draft | verdict | peak | time |
|---|---|---|---|
| 0x7100d4db00 (484 bytes) | inconclusive, limit: memory | 6.0 GB | 176 s |
| 0x71009ebbd8 (484 bytes) | inconclusive, limit: memory | 6.0 GB | 185 s |
| 0x7100c8dde4 (592 bytes) | inconclusive, limit: memory | 6.0 GB | 417 s |

The memory limit stopped all three, so the time limit never applied. Each stop took 3 to 7 minutes, against 7 to 10 minutes before last night's driver killed them at 10 GB. Each draft would need well over 10 GB to finish. The run ended normally, and its summary reads "3 stopped at a limit: 3 memory; not recorded".

All three in one invocation: without the limits, the driver lost the whole batch each time.

**Verdicts unchanged.** 30 random rows of `data/equivalence.csv` (seed 20261204: 16 behaves, 11 proved, 3 inconclusive), `--rejudge --only`, without `--write`:
- Supervised (`--max-memory-mb 8000 --max-seconds-per-function 1800`, no limit reached) against unsupervised: 30 of 30 identical verdicts. 29 of 30 have an identical detail and mutant record. The other one is an `inconclusive` row whose coverage figure was 35% in one run and 43% in the other; its search is cut by the 60 s wall-clock `--budget`.
- Against the committed rows: 28 of 28 judged functions have the same verdict. The other 2 are `inconclusive` rows whose difference is not registers or order, which `--rejudge` without `--any-kind` reports as `not registers`, as before.

A smoke run (3000 MB / 900 s) over a quick draft, 0x7100d4db00 and another quick draft gave `fail`, `limit: memory` after 120 s and `behaves`, with no worker left running.

**Sweep command line, now:**
`python tools/equiv_test.py --version 2.1.0 --all-drafts --work build/<run>/work --json build/<run>/out.json --max-memory-mb 6144 --max-seconds-per-function 1200` (add `--shard K/N` per process for parallel runs, each with its own `--work` and `--json`; `--resume build/<run>/out.jsonl` to continue a stopped one, which judges limit verdicts again).

Tests: `tools/tests/test_equiv_test.py`, `Limits`. A stand-in worker script covers the time limit, the memory limit (a mocked measure), a worker that crashes, and a run under its limits. Each run gives every function exactly one verdict and goes on after the limit. Other tests check that a limit verdict grants nothing and is not resumed, that `--write` (and `--rejudge --write`) leaves the table as it was, and that another process tree's memory is measured and the whole tree killed. None needs game files.

This is a change to the tools only. It touches no `src/` or `drafts/` file and no verdict.

**Lean kit: prepare.py --from-src for the last mile of functions already in src/ (#911, 2026-12-04).**

The lean kit can now take a function that is already in `src/` and does not match, for the "M last mile" pilot the owner approved on 2026-12-04 (40 jobs: functional `NON_MATCHING(functional)` texts brought to a byte match). Until now `prepare.py` queued only status-U functions not defined in `src/`, and the worker brief deleted the target file on a non-match, so the kit could not be pointed at an M function by configuration alone.

- `prepare.py --from-src` (with `--addrs`): queues functions of status M or m that are defined in exactly one `src/` file (others are listed as left out, with their status and file count). The target is that file. The context opens with `ALREADY IN src/`, then the file's text (cut at `--prior-draft-chars`, as a prior draft is) and its difference from the original, graded once at prepare time with `trymatch.py` into `build/lean/obj/prep_<stem>/`, outside any job's attempt count. Reference matches, `--order nearest` and `--ghidra` work as for U functions. `config.json` records `from_src`, and each queue entry `in_src` (status, score, KIND, whether it matches as it is).
- `worker.md`, "A target already in src/": edit the file in place, the target function only; start from the behaving text and change how it is written, not what it does; on a match delete the `NON_MATCHING` comment; otherwise never delete the file (the coordinator puts the committed text back), and write a `registers` or `order` result to `build/lean/drafts/<addr>.cpp` for the permuter and the proof.
- `coord.py file` never files such a function as a draft (it would otherwise move the file out of `src/` into `drafts/`). This is a verifier file of the kit (`verifiers.py`): a lean run prepared before this merge keeps working only in a worktree at its own commit, since `try.py` refuses when a verifier differs from the hash recorded at prepare time.
- `COORDINATOR.md`, step 2: how a last-mile batch lands: step 5 as written stages the matches, `git checkout -- src/` restores every other file from the index, step 6 files nothing, and after `check.py --update` `equiv_test.py --prune --write` takes out the matched functions' `behaves` rows.
- Tests: the defining-file map, the context's opening block and its cut, the brief's new section, and that `file` leaves a from-src function alone.

Tried on the pilot's 40 functions in a scratch worktree with its own `build/`: see the pilot's notes (not tracked). No `src/` or `drafts/` file changes here, so no `Verifier-Change` trailer is needed.

**Drafts: 53 land as functional after the 2026-12-04 any-kind sweep (#909, 2026-12-04).**

A verdict-only sweep on 2026-12-04 judged 1,138 drafts with `tools/equiv_test.py --any-kind`; 84 came back `behaves` (58,108 bytes). Nothing was recorded or promoted by the sweep. This pull request promotes them by the procedure of #901 and #905.

- 2 of the 84 had already landed as matching through #907 (0x7100d4a544, 0x7100a0350c): skipped.
- **Landed: 53 functions, 36,356 bytes, functional** (`// NON_MATCHING(functional)`, status M, tier 3). None turned out registers-or-order, so nothing landed as minor/proved. By kind: 39 operations, 6 control flow, 6 calls, 2 conditions.
- Every landed function was judged again on its `src/` path in this tree (`equiv_test.py --any-kind`, five files per process, one process at a time), and all 53 rows in `data/equivalence.csv` come from that run (`--write-from`), not from the sweep.
- `check.py --update`: 53 functions go from U to M. No function leaves O (the `data/functions` diff has only U -> M rows).

Landed: 0x71000127c8, 0x71000791a8, 0x71000949b0, 0x710027d180, 0x71002fc970, 0x710038ce9c, 0x710038dffc, 0x71004819c8, 0x71004869b4, 0x7100511be4, 0x71005bfe64, 0x71005cfdc0, 0x7100621adc, 0x710062ae30, 0x710063f6e8, 0x7100696984, 0x71006cea10, 0x71006fdba4, 0x7100701714, 0x7100736b6c, 0x71007477f8, 0x71008071bc, 0x710080c5d4, 0x7100846ec0, 0x710084b078, 0x7100887074, 0x71008fd5b0, 0x71009433ac, 0x710098cb6c, 0x710099d420, 0x71009a0984, 0x71009f5730, 0x7100a4c170, 0x7100ac4864, 0x7100aca09c, 0x7100d36e9c, 0x7100d7bea0, 0x7100de03e4, 0x7100e134a4, 0x7100e19f84, 0x7100e51258, 0x7100e90c28, 0x7100eae540, 0x7100fc1cd8, 0x71010d8590, 0x71010d9f88, 0x710110893c, 0x71011258e4, 0x7101180224, 0x71011902d4, 0x710119780c, 0x71011aeaf8, 0x71011af5e4.

### Fixes made while landing

- Two drafts had a local copy of a header's type and declarations, identical to the header's. They now include the header instead: 0x710110893c (`base/UnkMatrix44Words.h`) and 0x71006cea10 (`game/UnkTakumakuDir_b58.h`).
- 0x7100e19f84 includes `game/UnkCentralUnitEntry.h` instead of defining the same layout again (`struct_check`).
- `decl_plan.py --write --grown origin/main` and `hub_migrate.py --plan` moved the declarations the landed files copied into unit headers: 17 symbols. The new headers are `game/CAreaSoundComponent.h`, `game/CBillboardComponent.h` and `game/CShockWavePoolComponent.h`, and 12 headers were extended. One symbol, fn_7100ae986c, was undone by the tool because its header edit changed another function's code.
- By hand, through `hub_migrate.py --header`: the two GOT globals of unit 2689 went to `game/UnkTU2689.h`, and `CDoorEmmyFXComponent_SetEmmyChaseKey` went to `game/CDoorEmmyFXComponent.h`.
- hub_migrate rebuilt every file it edited to the same code. It also carried its edits into 8 drafts; 2 drafts keep their own text.
- One row of `drafts/INDEX.csv` (0x7100241440, from #905) had an unquoted note with commas, which made `drafts.py promote --write` fail on writing the index. The note is now quoted.
- A leftover `NON_MATCHING(major)` comment at the top of 0x71009a0984's file is now plain prose, so the file has one mark.

### Held as drafts (29, 20,600 bytes), by reason

Each is back in `drafts/INDEX.csv` with its reason in the note.

**Inconclusive when judged again** (the sweep said `behaves`):
- 0x7100007320: only 98% of the original's instructions ran. It also defines `UnkBlendSource13` differently from another file.

**A shared declaration that cannot go to a header yet** (decl_check):
- 0x710019d174: would add a copy of fn_710019cf9c, whose template element type lives in `src/game/UnkFrameSource.cpp`.
- 0x71005bb568: would add a 17th local copy of fn_7100ae986c. That symbol has no header, and moving it to one changes a CGameBlackboard function.
- 0x7100b2aa4c: would add a copy of g_unk_7172762d04, whose type is defined in a `src/` file. It needs a layout header first.

**The draft's own definition is typed differently from the tree's declaration of it:** 0x71001c9550, 0x710059b8d4, 0x71006b1228, 0x71008d0a08, 0x710097a1fc, 0x7100ad8550, 0x7100d56b08, 0x7100d570cc, 0x7100d572f8, 0x7100de8ac4, 0x710113c060, 0x710113cb74.
- 0x7100de8ac4: the tree declares this function as a destructor.
- 0x71008d0a08: the result is `bool` here and `void` in the tree.
- 0x7100d56b08, 0x7100d570cc, 0x7100d572f8: the result types differ.
- The rest differ in their placeholder pointer types.

**A callee's prototype differs from its definer's** (it needs the definer's placeholder type, or a cast with a layout): 0x71002d2aa0, 0x710031ce68, 0x71003e3ab4, 0x71003e438c (fn_7101110964: the tree has a different parameter list and result), 0x7100498b30 (also a tunable global of another type), 0x71006927ec, 0x71007ff358, 0x71010fa290.

**A local copy of a header's declaration whose types differ from the header's** (the header's types would have to replace the draft's local ones):
- 0x71005447a0: three callees, in `game/UnkTU811.h`, `game/UnkMeshListener.h` and `game/UnkTU1176.h`.
- 0x7100767ba0: `game/CCameraFX_Shake.h`.
- 0x710099bf20: two globals that `game/UnkTU1730.h` types as descriptors.
- 0x7100afa6ec: a constructor in `game/UnkEntryData_b0235.h`, and a callee whose definition has another result.
- 0x7100c99be8: a constructor and destructor in `game/UnkGameManagerIdTable.h`.

### Reusable

- `equiv_test.py --prune --write` reads statuses from `data/functions/`. Run before `check.py --update`, it takes out the rows of newly promoted functions, which are still U there. Write rows with `--write-from` after `check.py --update`, or prune only after it.
- The `behaves` verdict is not fully stable between runs: 1 of 57 came back inconclusive (coverage) when judged again in place.

**fakematch.py --duplicates: an advisory ranking of repeated statement blocks (#908, 2026-12-04).**

Adds an advisory duplicate-code detector to `tools/fakematch.py`: `--duplicates`. It lists hand-written sources under `src/` (the generated directories are skipped, as for every other mode) where the same run of statements is written two or more times, because such a repeat usually stands for a helper that was inlined and never written once (CLAUDE.md, "Readable source"). It reports and ranks; it never fails and always exits 0. No other mode's behaviour or exit code changes.

How it works:

- Each outermost function body (found with the mode's existing `blocks()` parser) is tokenised with comments, layout and preprocessor directives left out, and split into statements: a statement ends at a `;` outside parentheses or at a `{`, and a `}` is joined to the statement after it.
- Statements are compared within each directory under `src/` (`src/game`, `src/engine`, `src/game_s7`...). Candidates are indexed by runs of three statements; each bucket is sorted by what follows each position and its LCP intervals give the sets of copies (a suffix array over the bucket). Only left-maximal blocks are kept, copies in one function never overlap, and a block whose every copy lies inside a copy of a larger block found as often or more is dropped.
- `--normalize`: copies may rename their identifiers and literals, as long as the renaming is one-to-one across the whole block (positional renaming); near-copies with different variables, fields or constants are found and marked `renamed`.
- Ranked by (copies - 1) * tokens, in two sections: within one file (scope `function` or `file`) and across files of one directory (`unit`). Each block lists every copy as `path:first-last  function`.

Run it:

```
python tools/fakematch.py --duplicates [--normalize] [--limit N] [--json] [PATH...]
python tools/fakematch.py --duplicates --min-statements 6 --min-tokens 50   # the defaults
```

`--limit` caps each section; `--json` prints the blocks best first; `PATH...` and `--base` narrow the files as in the other modes.

Defaults: blocks of at least 6 statements and 50 tokens. On today's tree, 4 statements / 30 tokens gives 2,254 blocks (mostly short field-store runs), 8 / 80 gives 410; 6 / 50 (981) keeps the list readable while still finding the inlined constructors and release helpers.

Findings on today's tree (7,736 hand-written files):

- As written: 981 repeated blocks; 174 within one file (24 of them within one function), 807 across files of one directory.
- With `--normalize`: 2,314; 394 within one file (194 within one function), 1,920 across files.
- Top, as written: an inlined base-class constructor (27 statements, mostly member initialisation) written in 14 files of `src/game_s1`; a string-pool release sequence (7 statements) written as a local `Release()` or destructor in 37 files of `src/game`, with two more variants of it of 34 and 35 copies; a 12-statement block in 28 files of `src/game`; within one file, `src/game/UnkCollisionContacts.cpp` (an 8-statement block in five functions, a 6-statement block six times in one function), `src/game/CActorComponent/fn_7100251f78.cpp` (15 statements in three functions) and `src/game_s7/fn_7100020790.cpp` (15 statements in four functions).
- Top, normalized: static-initialiser reflection registrations (a 19-statement block, 58 copies across 12 files of `src/game_s7`, 51 across 31 files of `src/game`), and 6-statement registration steps with more than 100 copies each, the shape of a macro or template never written once.

Runtime: about 8 seconds over the whole of `src/` for either mode (measured on Windows).

What it does not catch:

- Repeats across directories (`src/game` against `src/engine`), or between `src/` and `include/`: the comparison stays within one directory under `src/`.
- Code outside function bodies (struct layouts, tables, declarations).
- Copies that differ by an inserted or removed statement, by reordered statements, or by an expression rewritten (a gap breaks the block into two smaller ones, each reported only if it reaches the minimum); `--normalize` covers renames only.
- Repeats a macro already writes once (the macro's uses are not expanded).
- Blocks longer than 400 statements are reported at 400.

Tests: `tools/tests/test_fakematch.py`, class `Duplicates` (ten cases: within one function, two functions of a file, across files of one directory and not across directories, comments and layout ignored, renamed copies only with `--normalize`, an inconsistent renaming rejected, thresholds, a part of a reported block not reported again, ranking, exit 0). The full tool suite passes (2,343 tests). `docs/commands.md` regenerated.

**Land 18 near-copies of matched functions from their twins (#907, 2026-12-04).**

A twin re-harvest. This PR lands 18 unmatched functions as copies of matched functions they nearly duplicate, adapting each twin's source: 8,536 bytes.

**How the list was built.** Every status-U function was ranked against every hand-written and clone-generated matched function, using `similar.Index.search`'s `lined` score. Pairs of different sizes were ranked as well. Each pair was put in one class, from what differs between its instructions:

- *same*: nothing differs
- *relocs*: only callees or globals differ
- *offsets*: only field offsets differ
- *constants*: only immediates differ
- *registers*: only registers differ
- *structure*: anything else

Each pair also notes whether the target already has a draft. The list has 4,183 rows. By score band:

| Band | Rows | Of which have a draft |
|---|---|---|
| ≥ 0.95 | 79: same 14, relocs 15, offsets 8, constants 7, registers 1, structure 34 | 47 |
| 0.90 to 0.95 | 49, all structure | 30 |
| 0.80 to 0.90 | 131, all structure | 85 |
| 0.70 to 0.80 | 220, all structure | 130 |
| 0.60 to 0.70 | 464, all structure | 282 |
| < 0.60 | 3,240, all structure | 1,661 |

The ranking and transplant scripts are untracked scratch; no tool changed.

**Landed: 18 functions, 8,536 bytes, all from the ≥ 0.95 band.**

| Class | Functions | Bytes |
|---|---|---|
| same | 8 | 2,912 |
| offsets | 3 | 996 |
| relocs | 1 | 488 |
| constants | 1 | 452 |
| registers | 1 | 716 |
| structure | 4 | 2,972 |

Fifteen of the 18 had drafts, now absorbed.

**How each was landed, so it can be reused.** I never copied a function body as a second static inline helper. Clang 9 stops inlining a helper once it has two callers in one TU, and the function then goes out of line. Each landing took one of these forms:

- **The shared helper moved into a header under `include/`, used once per TU:**
  - keyed-array equality (`include/base/UnkKeyedVals.h`)
  - the target array (`include/game/UnkTargetArray_l9f0c34.h`)
  - the weak-reference list, which gained `Remove` (`include/game/UnkRefList_l59cecc.h`)
  - the id array (`include/game/UnkIdArray_la749e4.h`)
  - the small dictionary's equality (`include/game/UnkNavElemMap_ovb0100.h`)
  - the prop-bag value writer (`src/game_s7/UnkPropBagWriterS7.h`), a `WriteValue<T>` used by the float, integer, bool and vector writers, each in its own unit's file
- **A template over the constant that differs:** the power-bomb hit list's capacity, 128 or 64.
- **A static inline helper with both callers in one TU,** where it inlined: the path-node erase and the collision filter's two virtuals.
- **The body written out a second time in the same file:** the smart object's first-name setter, the audio default constructor's neighbour, the polygon-pair vector insert, and the delete-slot button's second confirmation. The popup gained the flag it sets at 0x3a0.
- **A per-unit copy:** the remaining offsets and relocs pairs (the drop-reference reset, the attack component's mask-name setter, and the FX component's id-vector erase).

**Held out, all filed in `drafts/` with a note:**

- **The reloc ceiling would have to rise for three functions, so they stay out:**
  - fn_7100df63a4 matches as a template twin of fn_7100df60c0, but its "SCRIPT" id's function-local static guard is an unchecked relocation. New draft.
  - fn_710103693c matches, but has the same problem: its preset table's static guard. Its old draft stays.
  - fn_710109f610 matches as a copy of fn_71010a0190, but has a section relocation. Its old draft stays.
- **Readability:** fn_710078d524 matches as a copy of the bump-track Ids twin, but it keeps that twin's vtable offset form and its `for(;;)` hang. New draft.
- **No match:** fn_7100667c84, a 16-byte twin of fn_71011d1cf0; the original keeps a 36-bit mask. New draft.
- **The twin carries a steering form, so I skipped:** 7100147730 and 7100147454 (a barrier and an offset cast); 71007b70d8 (an offset form); the d87d90, 11312cc, d8a39c and 3f9d0c group (`disable_tail_calls`); 11320dc, 7b0e04 and 111a968 (an inlining attribute); fb0c18 (unions and fixed stores).
- **Twin structure differs, or the declaration conflicts, so I skipped:** 7100ee8838, 710001c340, 71011f3f88, and the two fade-quad creators 71011bd3b8 and 7100dde5d0. The fade quads differ from fn_710035d9e0 only in instance size and four callees, but that twin reaches its node through casts.

**Hit rate by score band:**

| Band | Tried | Landed | Notes |
|---|---|---|---|
| ≥ 0.95 | 25 by hand | 18 (72%) | All 79 rows were also machine-transplanted first. A further 3 matched but are held for the reloc ceiling and 1 for readability. |
| 0.80 to 0.95 | 180, by machine transplant only | 0 | The best reached 82.8% (71001e5284). The different-size pairs in this band do not transplant. |

Below 0.80 was not tried.

**What remains: 4,165 rows.**

| Band | Rows left |
|---|---|
| ≥ 0.95 | 61, of which about 15 were looked at and skipped above |
| 0.90 to 0.95 | 49 |
| 0.80 to 0.90 | 131 |
| 0.70 to 0.80 | 220 |
| 0.60 to 0.70 | 464 |
| < 0.60 | 3,240 |

The next pass should be sized for the ≥ 0.95 remainder whose twins are clean, plus the fade-quad pair once its twin is typed. The bands below 0.95 need a hand rewrite, not a transplant.

**Land 41 held drafts by reconciling their declarations with the tree (#905, 2026-12-04).**

Held drafts reconciled with the tree's declarations and types, and moved to `src/`: **41 functions, 16,168 bytes**.

**Landed by tier**

- Matching: none (no held draft that matched was promotable without a steering form; see 0x710031833c below).
- Verified equivalent (proved by `tools/equiv_test.py`, `NON_MATCHING(minor)`): 10 functions, 6,772 bytes: 0x7100087ddc, 0x7100088360, 0x71003ded50, 0x71004697e8, 0x7100644148, 0x71008194e8, 0x7100ac82c0, 0x7100ed6bc4, 0x710109dd6c, 0x710119a610 (one by the renaming walk, the rest by the symbolic proof).
- Functional (`NON_MATCHING(functional)`, `behaves` under `--any-kind`, re-judged in place with `--write`): 31 functions, 9,396 bytes, from the 2026-12-03 sweep (PR #901): 0x7100079584, 0x7100161800, 0x7100312ed4, 0x71003239e0, 0x7100323e10, 0x7100354b34, 0x71003fbe0c, 0x7100464fc4, 0x7100556c00, 0x7100703fec, 0x71007b1094, 0x7100947dc4, 0x710094dba0, 0x7100976468, 0x7100ac4ec0, 0x7100ac90a8, 0x7100b64a24, 0x7100b64b64, 0x7100b72380, 0x7100b8aff0, 0x7100ca1ecc, 0x7100e033c0, 0x7100e50c98, 0x7100eed85c, 0x7100fc6c14, 0x7100fca47c, 0x7100fee85c, 0x71010cd610, 0x71010e46cc, 0x71010fa790, 0x7101137c8c.

**How the drafts were reconciled (reusable)**

- A draft's prototype of a callee now copies the defining file's signature exactly, with the tree's placeholder types forward-declared and a cast at the call. Where the callers' declaration of the draft's own function is untyped (`void*`), the definition takes `void*` and casts inside, with a comment naming the header.
- Local layouts that duplicated a header's are replaced by the header (`game/UnkTimeline.h`, `game/UnkPath442.h`, `game/CAbilityGhostAura.h`'s weak reference, `game/UnkQueryObj.h`, `game/UnkTileGroup.h`, `game/CAimComponent.h`, `base/UnkMatrix44.h`, `game/UnkWeakRefAt.h`, `game/UnkGrappleAnswer_b50.h`).
- Two functional drafts lost their `goto` (0x7100323e10, 0x7100ac90a8: same code) and two lost an empty barrier that a non-matching text has no use for (0x71007b1094, 0x7100fee85c: re-judged `behaves`).
- Local type names that clashed with another definition were given the function's suffix (struct_check).

**Declarations and layouts corrected in the tree** (every touched source and every includer of a touched header rebuilds to the same per-function result: `tools/baseline.py compare`)

- `fn_7100556c00` returns `bool` (`include/game/UnkTU811.h`): the function returns a flag on every path and one caller already reads it through a cast; the caller that ignores it is unchanged.
- `fn_710016fa84` builds its rotation in `UnkMatrix44` (the type `MakeZRotationMatrix` is defined with) instead of a file-local 4x4.
- New shared layouts, each taken out of the `src/` file that defined it and reused by the landed draft: `include/game/UnkVertexLayout_l161fd0.h` (unit 182's vertex layout, merged from the two files' views), `include/game/UnkEntryData_b0235.h` (the profile entry fn_7100afa4c0 copies), `include/game/UnkTimelineKey2_b46a3.h` (CProjectileMovement's static timeline keys), `include/base/UnkPooledChainedMap.h` (unit 2669's map and pool), `include/game/UnkStruct_71003327a4_Value.h` (the value of the map at +0xd0 and its bucket lookup).
- Copies the moves added went to unit headers (`tools/decl_plan.py --grown` and `tools/hub_migrate.py`), and by hand: `fn_71010477f0` (`game/CBlackboard.h`), `g_unk_71729f01f0`/`f8` (`game/sound/SGUISoundEventsSelector.h`), `fn_710081b920` (`game/CGrappleBeamComponent.h`), and the disruption field's tunables object (a new `game/CCharClassChozoRobotSoldierDisruptionFieldAttack.h`, declared through `base::reflection` as the Kraid header does).

**Still held, and why** (for follow-up)

- Sent back after promotion: 0x710106ef8c (writes its index as a multiply-then-divide by 3 and its vtable as an offset cast; 9.3% similar), 0x710028e71c (would add a fourth struct-member copy of `fn_710011f1ec`, `Reserve` with an asm label: needs the polygon array types of unit 108 unified), 0x7100241440 (its own `UnkRcRef`, since the header's copy constructor compiles to other code, and an offset cast to form the element).
- 0x710031833c (a match): needs an asm-labelled static second definition of `g_unk_71726af980`, a steering form.
- 0x7100e2eef8: typing its callee as the definer's `(UnkPickable*, const f32*)` changes its code (registers or order becomes operations).
- 0x7100c91878, 0x7100c91f48: their element type's destructor is the free function fn_7100c8a490; an inline destructor would also destroy the members.
- 0x7100eae988: its 118-record header needs `UnkBufferString`, which lives under `src/game_aca57c/`.
- 0x7100e948b4: many minimap types clash with other definitions.
- 0x7100117aa8, 0x71001186d8: the polygon types (UnkPolygon109/108, UnkPath442) need unifying.
- Cutscene objects: 0x7101068c80, 0x710106cf74, 0x710106bcfc, 0x7101066438 (one layout for the class).
- KeyedArray templates: 0x7100e711dc, 0x7100e71858, 0x7100e71b88.
- Parameter-count mismatches with the tree's declarations: 0x71001932dc, 0x7100474d40, 0x7100380a04; 0x71004cee70 (an `initializer_list` against the callers' pointer and count).
- Callers declared with other placeholder types, needing a per-class layout: 0x7100226104, 0x710024f71c, 0x7100405854, 0x7100661e24, 0x7100d5a990, 0x7101105990, 0x71011e1404, 0x71001934e0, 0x710060ce44, 0x71011b9a1c; 0x7100494c9c (`bool` against `u32` changes a caller's code).
- Whole-unit copies with offset casts: 0x71006fda48, 0x7100702ec4, 0x710077b638.
- 0x71011e1e50: `unk_gui::UnkColor` lives in `src/game_s7/UnkGuiS7.h`.

**equiv_test: release each function's runs once its verdict is reached (#904, 2026-12-04).**

`tools/equiv_test.py` no longer grows in memory over a long list of functions. The 2026-12-03 `--any-kind` sweep of the drafts grew each process to 14 to 17 GB over a few hundred drafts and three drafts had to be skipped; 1,396 larger drafts still wait for a sweep, which needs a process whose memory holds steady.

**Cause.** `judge()` keeps the original's runs of the function it judged in `LAST[a]` (`survivor()` reads them for the targeted search, `kill()`). Each run is an emulator machine with its memory. `main()` never dropped them, so every function judged in a process kept its runs until the process ended. The same held, at smaller sizes, for `EXTRA`, `EQUIVALENT`, `ALIAS_STATS` and the oracle's `dicts`.

**Fix.** A new `release(oracle, a)` drops all of that for a function once its verdict is reached and recorded: `oracle.orig_runs[a]`, `oracle.retry_runs`, `oracle.dicts[a]`, `LAST[a]`, `EXTRA[a]`, `EQUIVALENT[a]` and `ALIAS_STATS[a]`. Nothing reads them for another function. An address listed twice in one run keeps its state until its last job. No flag was added, and no `--isolate` fallback was needed.

**Measured** on 32 drafts from `drafts/INDEX.csv` (150 to 420 bytes, chosen at random: 12 that behaved, 12 inconclusive and 8 failures in the 12-03 sweep), judged in one process with `--any-kind`, without `--write`. Private memory was read after each verdict, following a `gc.collect()`:

| | at start | highest | after the last function |
|---|---|---|---|
| before | 1,188 MB | 7,092 MB | 7,092 MB (it rose in steps and never fell) |
| after | 1,188 MB | 6,322 MB (while one function was being judged) | 1,249 MB |

Since the fix, memory goes back to about 1.25 GB after every function. The highest figure is one 220-byte function whose own runs hold about 5 GB while it is judged. That is the peak of a single function. It is not cumulative and it is freed as soon as the verdict is reached.

**Verdicts unchanged.** All 32 functions got the same verdict, detail (coverage included), mutant record and relaxed rules before and after: 32 of 32 identical (12 behaves, 8 fail, 12 inconclusive both times).

**Left open.** One function can still hold several GB while it is judged. That is probably what stopped the three skipped drafts (0x710006981c, 0x7100debf3c, 0x71006ebca4), and it may come up among the larger drafts. Bounding it, like the cross-check's `--cross-check-memory`, is separate work.

Test: `tools/tests/test_equiv_test.py`, `test_release_drops_one_function_s_state_and_no_other`. It checks that the released function's machine is freed and that the next function's state is left alone.

This is a change to the tools only. It touches no `src/` or `drafts/` file and no verdict.

**pilot14s: 4 matches and 35 drafts from the Sonnet arm of the 1-4 KB pilot (#903, 2026-12-04).**

The Sonnet arm of a two-arm pilot on 1-4 KB functions (run tag `pilot14s`). 39 functions went to the lean kit: a sample of the functions most similar to an existing hand-written match, plus a random sample. Budget: 3 graded attempts per function.

**Matched (4), now in `src/`:**
- 0x7100218ce0 `fn_7100218ce0` (`src/game/UnkTU315/UnkTU315_SetZoneParams_l218ce0.cpp`)
- 0x7100e01164 `fn_7100e01164` (`src/game/UnkTU2553/UnkTU2553_Shutdown_le01164.cpp`)
- 0x71011b2f58 `fn_71011b2f58` (`src/game/UnkTU2744/UnkTU2744_Init_l1b2f58.cpp`, the GUI manager's set-up)
- 0x7101148b6c `fn_7101148b6c` (`src/game/CInventoryComponent/CInventoryComponent_AppendMaxAmountRecords_l148b6c.cpp`)

**Drafts (35):** filed under `drafts/` with graded rows in `drafts/INDEX.csv`: 14 build fails, 9 calls, 7 operations, 5 control flow. None were registers-only, so the permuter had nothing to try and nothing was promoted. The most common differences: a different stack frame size or stack-slot sharing, one extra or missing call (a helper inlined in one and called out of line in the other), and one extra or missing branch. Two workers on the largest functions (0x710043f048 and 0x71006aab74) stopped after one skeleton attempt. A third large function (0x7100e2c5b0) has only a partial draft.

**Numbers:**
- 102 graded attempts.
- Matches came on attempt 1 (one) and attempt 3 (three).
- 3 of the 4 matches had a reference match in their context; 17 of the 35 failures did too.
- API-equivalent cost $12.10, which is $2.61 per matched KB. 92% of it went on jobs that matched nothing.

**Declarations:** `decl_plan` and `hub_migrate` moved 8 symbols copied by the new files (16 local copies) into 6 existing unit headers.

**Relocation ceilings:** raised with the owner's approval for 0x7100e01164 (8) and 0x71011b2f58 (10). Every unresolved target in them can't carry an address:
- 0x7100e01164: the local statics of the inline `UnkMaskOf<UnkMusicMaskTag>::All()` and `None()`, and their guard variables.
- 0x71011b2f58: the `refl_GetStrIdTable` static table, its guard variable and its destructor.

The functions beside them that use the same statics already carry such ceilings: 0x7100e00cc0, 0x7100df2b68 and 0x71011ffb8c.

**Draft fix:** one draft (0x7100887454) still called a callee by its placeholder name, which the name map has since replaced. It now uses the mapped name, so `rename.py --check` and the tool tests pass.

**pilot14o: Opus arm of the 1-4 KB pilot, 3 matched, 29 drafts (#902, 2026-12-04).**

Lean run `pilot14o`: the Opus arm of a two-arm pilot on 1-4 KB functions. 39 functions were queued, two
samples of the same size band: the ones most like an already-matched hand-written function (`similar.py`'s
best score) and a random sample. Opus 5.5, attempt budget 3, three reference matches each, prior drafts on.
32 were attempted; the run reached its stop line ($5.00 API-equivalent per matched KB, checked after 20
attempts) and the last 7 were never handed out. They stay queued in the run's worktree.

**Landed in `src/` (3 functions, 3.7 KB, all byte matches):**
- 0x7100a721e0 (CAccessPointComponent, unit 1581): takes the lut manager's current lut name when it differs
  from the component's and loads the lower-case `system/luts/<language>/<name>.blut` into its handle.
  `src/game/CAccessPointComponent/CAccessPointComponent_LoadLut_la721e0.cpp`. It keeps its own copies of the
  file-local inline-string type, the lower-casing helper and the language singleton accessor that
  `src/game/UnkTU2626/fn_7100fcd380.cpp` also has under its own names; neither is a shared symbol, so no gate
  objects, but a shared header for that inline string is still owed (many files spell it out).
- 0x7100140400 (unit 112's static initialiser). `src/game/UnkTU112/UnkTU112_StaticInit_l140400.cpp`. Its
  hidden unit-data struct at g_unk_710b3726e8 spans the hidden tunables-file pair that
  `src/base/UnkTunableRegistry.cpp` declares at g_unk_710b372708 (0x20 bytes in). The gates accept it as is
  (different names, no type defined twice); the two views of that block are to be reconciled when the unit's
  data gets one layout.
- 0x710102369c (sound::CSoundManager's set-up, unit 2646): came back from its worker as registers-only
  (99.3%). The worker found it matches once its callee fn_7100fc8024 takes the singleton it is called on.
  That callee's sibling fn_7100db256c already has this shape (its caller passes the singleton and it ignores
  it), so fn_7100fc8024 got the same unused `void*` parameter: it still matches, as does every other function
  in `src/game/UnkActorDefFactory.cpp`, and the caller then matched byte for byte and was promoted.
  `src/game/sound/CSoundManager/fn_710102369c.cpp`. Its four unchecked relocations are the guard and object
  of the function-local static in the inline `base::global::EnsureFilePathPool()`, which cannot carry an
  address, so this one function's unresolved-relocation ceiling was raised to 4
  (`check.py --raise-reloc-ceiling`, `data/reloc_ceiling.csv`).

**Matched but held in `drafts/`:** 0x7100103ef0 (unit 99's static initialiser, the sound system) matches,
but it registers the sub-allocator's destructor (fn_7100081328) with the atexit stub through a local free
function declared under that destructor's label; `include/base/UnkDefaultAllocator.h` declares the symbol only
as `~UnkSubAllocator`, so the copy is a second signature and `decl_check --strict` fails. A free declaration in
the header would be the same conflict, so it waits for an out-of-line destroy function of the
`CStrId_Destroy` kind or a decl_check rule for destructors.

**Drafts filed:** 29 under `drafts/` with graded rows tagged `pilot14o` (28 that differ plus the held match):
12 operations, 8 control flow, 7 build fails, 1 calls, 1 match. Some keep forms that would not be allowed in
`src/` (a reinterpret_cast of a u32 local, `alignas` on locals, a switch on a bool); drafts may.

**Declarations.** `decl_plan.py` and `hub_migrate.py` moved five symbols the new files shared with older
ones into unit headers (a new `include/game/UnkTU2624.h` for unit 2624's factory singleton; extended
`UnkTU112.h`, `UnkTU2527.h`, `UnkTU2733.h`, `sound/SGUISoundEventsSelector.h`), comments carried into the
headers. One older draft used a placeholder for a function the name map now names; its two uses were renamed
(the tool tests' rename check).

**Run figures** (`coord.py stats`, `usage.py`):
- 32 attempted, 91 graded attempts. The workers reported 3 matches, on attempt 1 (two) and 3 (one), and one
  registers-only result; two of the three matches had a reference match in their context.
- API-equivalent $26.62 for 32 jobs (no bill): $7.02 per matched KB on the workers' three matches (3.8 KB);
  on what the queue now counts as matched after landing (the held 0x7100103ef0 is out, 0x710102369c came in
  through the callee fix and is not a worker match) usage.py prints $10.42 per KB. About 92% of the spend went
  to jobs with no match (96% by the post-landing count). Median start 7,952 tokens; median 16 requests a job.
- All three matches came from the most-similar sample, none from the random one.
- Several workers edited files through the shell (copies and in-place rewrites) against `worker.md`, which
  asks for the Edit tool.

**Recommendation.** For functions of this size, queue by similarity (`--order nearest`) only: the random
sample matched nothing, and the run as a whole stayed over the stop line.

**Drafts: 70 land as functional after the any-kind sweep (#901, 2026-12-04).**

`equiv_test.py --any-kind` judged the drafts whose difference is not registers or order, under RULES 11 and the #886 mutation gate. 70 drafts that came out `behaves` land in `src/` as `// NON_MATCHING(functional)` (status M), each with a `behaves` row in `data/equivalence.csv`. The 78 that came out `fail` keep their code; each row's note now says in words what differs and that the draft is not to be promoted unchanged.

### The sweep

- **Scope:** 1,991 drafts of kind operations, control flow, calls or conditions. Build fails, match and registers-or-order rows were skipped.
- **Order:** smallest first, by size from `drafts/INDEX.csv`.
  - `--all-drafts` takes rows in address order, and `equiv_test.py` has no ordering option.
  - So the run went through a scratch wrapper under `build/`. The wrapper calls the tool's own `main()` and only sorts and filters its file list. No tool was changed.
- **Process:** one `equiv_test.py` process at a time, `--json` and `--resume` across restarts.
- **Budget:** 8 hours of wall time, 15:56 to 23:56 on 2026-12-03.

**How far it got:**
- 592 drafts judged, every one up to 452 bytes. 3 more were not judged (below).
- 1,396 drafts, the larger ones, were not reached.

**Memory stops (not judged):**
- The process grew to between 14 and 17 GB three times, and each time free memory fell under 2.5 GB.
- The guard stopped it and resumed in a fresh process. The draft in progress at each stop was set aside as not judged: 0x710006981c, 0x7100debf3c, 0x71006ebca4.
- After a restart the process started near 2 GB again, so the growth looks cumulative across functions more than due to those three.
- Peak: 17.1 GB in one process.

### Verdicts by draft kind

| kind | judged | behaves | fail | inconclusive |
|---|---|---|---|---|
| operations | 301 | 88 | 35 | 178 |
| control flow | 237 | 44 | 31 | 162 |
| calls | 33 | 1 | 9 | 23 |
| conditions | 21 | 6 | 4 | 11 |
| **all** | **592** | **139** | **79** | **374** |

Inconclusive, by reason:

| reason | drafts |
|---|---|
| coverage (instructions not run, or branches only one way) | 234 |
| a run's access bound, or aliasing not fully explored | 56 |
| a mutant also passes | 44 |
| a void result whose x0, s0 or d0 differs at the return, and other | 20 |
| a name with no known address | 18 |
| too few mutants rejected | 2 |

### Landed: 70 functions, 18,292 bytes, functional (tier 3, M)

- By kind: 43 operations, 25 control flow, 2 conditions.
- `drafts.py promote --functional --verdicts` moved 79. Nine of them went back with `drafts.py add --remove`, their notes saying why:
  - 5 define a local type under a name that has a different definition elsewhere (`struct_check`): 0x710106ef8c, 0x7100e948b4, 0x7100eae988, 0x7100ca1ecc, 0x7100312ed4.
  - 2 copy a shared declaration that `decl_plan` cannot move to a header (a struct-typed global array; a type that is not plain): 0x7100b64a24, 0x7100ac4ec0.
  - 2 carry an uncommented `goto` (`fakematch --ratchet`): 0x7100323e10, 0x7100ac90a8.
- `decl_plan.py --grown` and `hub_migrate.py --plan` moved the 12 declarations the landed files had copied into unit headers. `include/game/UnkTU1648.h` is new; 9 headers were extended. Every file hub_migrate edited rebuilt to the same code. 5 drafts kept their own text: `build-check` shows this branch breaks no draft.
- **The rows** were judged again on the files' `src/` paths, in one process, after merging main. 72 were judged, all `behaves`. The run was resumed once after a restart, from its own .jsonl. `--write-from` wrote them, and `--prune --write` took out the two whose files went back.
  - A verdict taken from the draft run by `--resume` keeps its `drafts/` path, and `--write-from` records only `src/` rows. So the draft run's own verdicts could not be recorded for the moved files.

### `behaves` that promote refused (60), by reason

Each refusal's reason is in its row's note, written by promote.
- The draft's definition has other types than the declaration the tree uses (26): 0x7100079584, 0x7100089754, 0x7100117aa8, 0x71001932dc, 0x71001934e0, 0x71001997c8, 0x7100226104, 0x710024f71c, 0x7100354b34, 0x71003ac9ec, 0x7100556c00, 0x7100661e24, 0x7100978aa8, 0x7100a1feac, 0x7100ca1e50, 0x7100d5a990, 0x7100e50c98, 0x7100eed85c, 0x7100f985d8, 0x7101068c80, 0x710106cf74, 0x71010e46cc, 0x71010fa790, 0x7101105990, 0x710110a0a4, 0x71011e1404.
- It declares a symbol with a signature no other declaration has (12): 0x7100295550, 0x71003239e0, 0x7100474d40, 0x7100703fec, 0x710094dba0, 0x7100e033c0, 0x7100e71b88, 0x7100e8f600, 0x7100fc6c14, 0x7100fca47c, 0x71011d968c, 0x710122f9e0.
- It declares a callee with other types than that callee's definition in `src/` (10): 0x7100161800, 0x71003fbe0c, 0x7100464fc4, 0x7100947dc4, 0x7100b1a1d0, 0x7100b64b64, 0x7100b72380, 0x7100d5be04, 0x7100fee85c, 0x7101137c8c.
- A header declares the symbol, and swapping the header in did not compile to the same code (6): 0x71007b1094, 0x7100b8aff0, 0x7100c91878, 0x7100c91f48, 0x71010cd610, 0x71011e1e50.
- Its file also defines functions that `src/` defines (3): 0x71006fda48, 0x7100702ec4, 0x710077b638.
- Two declaration problems with a callee's types (1): 0x7100976468.
- Not ready, because another function of its file differs and has no verdict (2): 0x7100f14b90, 0x71012129f0.

### Fails: notes in words (78 rows)

79 drafts failed; 0x7100079de0 already had its note. Each of the 78 notes says, in words, which output differs, by kind:
- an integer or float result;
- a byte the original writes and the draft does not, or the other way round, before a call or by the return;
- an argument of the n-th call;
- a different call target;
- a return where the original calls, or a fault where it returns;
- an input on which the original faults and the two runs part before that;
- a run that does not end where the original does.

The notes were set with `drafts.py add <draft> <addr> --from <its tag> --note ... --replace`, which files each draft in place. No draft's code changed.

### Figures

`check.py`: O 96,295, m 628, M 193 (was 123), W 1. Matching and done do not move: functional is tier 3.

### Gates

Run on the tree merged with origin/main (6f58de4bb):
- `check.py --version 2.1.0 --update`: exit 0. No REGRESSION, DUPLICATE, RELOC, REFS or EQUIV line, and it accepts every functional mark.
- `lost_matches.py --base origin/main`: no matched function lost.
- `decl_check.py --strict --base origin/main`: PASS (multi-file 166 -> 166).
- `struct_check.py --base origin/main`: PASS.
- `policy_check.py --base origin/main`: 0 problems.
- `fnlist_check.py --base origin/main`: same totals.
- `fakematch.py --unset --strict`: only the original's own.
- `fakematch.py --ratchet --base origin/main`: PASS.
- `rename.py --check`: 0 problems.
- `gen_commands.py --check`: current.
- `drafts.py build-check --base origin/main`: this branch breaks 0 drafts.
- Tool tests: 2,325, OK.

**Lean kit: --order nearest and explicit function lists (#900, 2026-12-04).**

This adds a second queue order to the lean kit (`tools/batch/lean/`) and lets a run take an explicit list of functions from a ranking's CSV. It changes tools only: no `src/`, `drafts/` or `data/` files.

**Why.** We analysed 10,063 recorded attempts. One number predicted whether a function matched: its best `lined` score against hand-written functions that already match (`similar.py`'s measure of how well the instructions line up once registers and constants are taken out). On its own it reached AUC 0.71, against 0.50 for size alone. Among functions of 1 to 4 KB, the top fifth by this score matched 49% of the time and the bottom fifth 3%. A pilot will compare a run on the top 40 by score with a run on 40 picked at random.

- **`similar.Index.search(addr, size, k)`** returns `(references, best)`. `nearest()` is now `search()[0]`, so the references a worker sees do not change. `best` is `{"lined", "ref"}`: the highest `lined` score among the first 12 shortlist candidates.
  - It counts every candidate, including ones whose file is never shown to a worker and ones under the 0.45 floor. Candidates with an identical instruction sequence are still counted once.
  - It is 0.0 with no `ref` when there is no candidate.
  - Each line-up is computed once and reused, so the score adds no line-ups beyond the ones the references already make.
  - Checked against the analysis on two of the top-ranked functions: same scores (0.84 and 0.79) and the same nearest function.
- **`prepare.py --order size|nearest`.**
  - `size` stays the default and its order is unchanged: small functions first, prior failures last within each tier, then by size.
  - `nearest` puts prior failures last, then sorts by the best `lined` score, highest first, with size breaking ties. The small/large tiers are dropped, since size alone did not predict a match.
  - The score is computed fresh on every prepare. It is recorded in each queue entry as `nearest: {lined, ref}` whenever the index is built, which includes the default `--refs 3`.
  - Each function is searched once, and its references are reused for its context.
  - `config.json` records the order.
- **Explicit lists.** `--addrs FILE` also reads a CSV whose header has an `address` column, such as the pilot's `top40.csv` and `random40.csv`. One hex address per line still works, now also with `0x` or `fn_` in front. As before, it keeps only functions that are status U and not defined in `src/`.
- **Not done: refreshing pending jobs' reference matches in `coord.py wave`.** This is not small:
  - `coord.py` would have to load the dump and capstone and rebuild the similar index on every wave.
  - It would have to count this run's matches as status O, which `data/functions/` only records after `check.py --update`.
  - It would have to rewrite the reference section of every pending context file.
- Docs: `tools/batch/README.md` (the `prepare.py` and `similar.py` rows) and `lean/COORDINATOR.md` step 2.

The self-hosted `check` job was skipped on #899 and will likely be skipped here too. The paths that trigger it (`DECOMP_PATHS` in `.github/workflows/check-local.yml`) cover only `src/`, `include/`, `lib/`, some `data/` files and check.py's own tool modules, and neither PR touches any of them.

**Lean kit: prior drafts by default, verifier hashes, duplicate submissions (#899, 2026-12-04).**

Three guards for the lean batch kit (`tools/batch/lean/`), and one test made hermetic. Tools only: no `src/`,
`drafts/` or `data/` file changes.

**1. Prior drafts are shown to workers by default.** In the run of 2026-12-01, 94 of the 98 queued functions
already had a draft in `drafts/INDEX.csv` that their workers never saw, because `prepare.py --drafts` was
opt-in. Now `prepare.py` puts each queued function's draft into its context by default. The draft comes with
its recorded difference (operations, control flow, calls, registers or order, build fails), its similarity,
its run and its note, between marker lines. The queue entry carries it as `draft`, and `coord.py`'s job prompt
says plainly that it is an earlier attempt that did not match, to improve on and not to use as a reference.
`worker.md` has a new section, "A prior attempt", with the rules. `--no-prior-drafts` turns this off. Size is
bounded by `--prior-draft-chars` (default 6000 characters, about 1,500 tokens). A longer draft is cut at a
line, and a note names the file for the rest. Among the drafts of functions of 400 bytes or less (the batch
shape), the median draft is 1,856 characters and 7 of 537 are over the cap. A function that `--drafts`
already starts from is not shown twice.

**2. Verifier integrity.** Agents in another project, told to make a check pass, edited the script that ran
the check. Here, a worker could edit `try.py`, `tools/trymatch.py` or something they import, and the "match"
would land. The new `tools/batch/lean/verifiers.py` builds the list of verifier files from the code: the
starts (`try.py`, `coord.py`, `verifiers.py`, `tools/trymatch.py`) plus every tools/ module they load at
import time, following folders a module puts on `sys.path`. Today that is 28 files: `check.py`,
`asmdiff.py`, `buildcfg.py`, `fetch_toolchains.py`, `fetch_sources.py`, `equiv_test.py`, `ref_check.py`,
`hostenv.py`, `recon/image.py`, `nso*.py`, the `dread/` helpers that check.py loads, `usage.py` and
`name_batch.py`. Imports inside functions are not followed. That keeps the generators (`gen_*.py`,
`port_lift.py`) out, since their pull requests legitimately change `src/` with them.
- `prepare.py` refuses to start when a verifier file differs from the commit. It records each file's
  sha256 in `build/lean/config.json` (`verifiers`).
- `try.py` (before it grades) and `coord.py land` (before it grades or stages anything) refuse when a verifier
  file differs from the recorded hash or from the committed version (`git status`). They also refuse when it
  is a new, unrecorded import. The message names each file. `try.py` exits 4. A run whose `config.json` lost
  its hashes is refused too, so deleting the config does not skip the check.
- `tools/policy_check.py --base` (already a step of the hosted `policy` job) now fails a change set that
  touches a verifier file together with anything under `src/` or `drafts/`, so tool PRs and content PRs
  stay separate.
- The one escape is visible. Some changes have to go together, e.g. #886 raised equiv_test's RULES and had to
  move `NON_MATCHING(functional)` marks in `src/` in the same PR. Such a change passes when a commit in the
  range carries a `Verifier-Change: <reason>` trailer with a non-empty reason. `policy_check` then prints the
  verifier files changed and each reason, and appends them to the job summary (`$GITHUB_STEP_SUMMARY`) for
  the reviewer. An empty reason does not count, and there is no other bypass. The trailer is documented in
  `CONTRIBUTING.md`, next to the policy rules, and in `tools/batch/README.md`.

**3. Duplicate submissions.** Within a run, `try.py` keeps a key for each text it graded for a function: the
source with comments and whitespace removed (C++ tokens, longest operator first, so `a + +b` and `a++b`
stay different), plus the extra compiler flags. If a worker submits the same text again, `try.py` does not
build it and does not count it against the budget. It prints `ALREADY GRADED: <score, KIND, job, attempt>`
and the output it showed the first time, with the same exit status. This also covers a retry job that grades
its starting draft first. Keys are stored per function in `build/lean/attempts/<addr>.seen.json`, tied to
the run's `started` stamp.

**Hermetic test.** `test_batch_lean.Cap.test_wave_writes_the_budget_try_py_enforces` read the checkout's
`build/lean/config.json`. It now reads a config from a temporary directory (new `coord.load_config`).

Docs: `tools/batch/README.md` (the file table and the "what changed" table), `lean/COORDINATOR.md` (step 2,
step 5, the policy gate in step 11), `lean/worker.md`.

**Drafts: 6 matched by the permuter, 0 proved (#898, 2026-12-03).**

A tools-only pass over the drafts whose difference is registers or order. No function was rewritten by hand.

### 1. Regrade

`drafts.py grade --write` over all 2,242 drafts. 20 rows had drifted from what the drafts compile to now:
- 10 registers-or-order rows are now control flow, conditions or operations.
- 6 drafts that built at the last grade no longer build. Their first error is an unknown type name (`UnkHolder` or `UnkGooplotAI_b55...`), so they appear to be broken by a header change.
- 1 calls row (0x710031833c) now matches.
- 3 calls rows improved.

Counts after the regrade: 998 operations, 738 control flow, 215 registers or order, 194 calls, 51 conditions, 43 build fails, 3 match.

### 2. Permuter

`permute.py --drafts --jobs 6 --write`, 1,500 tries each:
- 213 tried, 2 skipped. 11 matched and 67 got closer. 40 min.
- 31 drafts of other kinds that are one or two instructions off, named by file with `--drafts`: 1 matched in the first pass, 0 in the second.

I read every match before keeping it (the tool asks for that). Four were steering forms, so I restored their drafts to the committed text and kept none of the four:
- 0x71007af5cc: one member stored twice, through a temporary.
- 0x71009da234: a chain of `tmp` booleans standing in for one test.
- 0x7100b23090: a dead reassignment of a pointer.
- 0x710035d5c4: a chain of `tmp` negations.

Eight matches were kept. Each is the original text with one line moved, two operands or tests exchanged, two case groups exchanged, a compound assignment written out, or an if/else inverted: 0x71003b6338, 0x7100405854, 0x7100454a0c, 0x71006db88c, 0x71007c4538, 0x7101104d58, 0x71011c06a4, 0x710122cf1c.

One of the eight needs a reader's eye: 0x710122cf1c (still a draft) matches with its null test after the member read. The bytes say the original does the same.

### 3. Proofs

`equiv_test.py --drafts --prove-only` gave 42 proved (28,304 bytes; walk 7, symbolic 35) and 166 not proved. These are the same 42 that were held before.

### 4. Promote

`drafts.py promote --write --verdicts prove.json` on the 11 matching drafts and the 42 proved: 15 moved, 37 held, 1 not ready.

**Landed: 6 matching functions, 3,160 bytes, now `O`:**
- 0x71003b6338 (CAutclastChargeAttack)
- 0x7100454a0c (CChozoCommanderAIComponent)
- 0x71006db88c (CVulkranAIComponent)
- 0x71007c4538 (CDropComponent)
- 0x7101104d58 (UnkTU2702)
- 0x71011c06a4 (GUI/CButton)

**No proved function lands.** The 8 proved drafts that promote moved are the ones #860 sent back, and they fail the gates again for the same reasons. Each went back with `drafts.py add --remove` and its old note:
- `struct_check`:
  - 0x7100087ddc and 0x7100088360: their registry structs.
  - 0x7100241440: its own `UnkRcRef`.
- `decl_check`:
  - 0x710028e71c and 0x710119a610: struct-member copies with asm labels, which `decl_plan` cannot plan.
  - 0x71004697e8 (g_unk_71726cb3f8), 0x71008194e8 (fn_710081b920) and 0x710109dd6c (fn_710109e290): `hub_migrate` left each file with its own declaration.

**One match went back too.** 0x710031833c defines the global g_unk_71726af980 a second time, as an asm-labelled static. That is what its note held it for, and promote does not read notes.

**Held by promote (37), by reason:**
- The draft's definition has other types than the declaration the tree uses (16): 0x71001186d8, 0x7100215ef4, 0x71003f50d0, 0x7100405854 (match), 0x7100426de4, 0x7100494c9c (match), 0x71004cee70, 0x710073f888, 0x71009f5d50, 0x7100c7edec, 0x7100e13abc, 0x7101053850, 0x7101053968, 0x7101066438, 0x710106bcfc, 0x7101171fcc.
- It declares a callee with other types than that callee's definition in `src/` (9): 0x71003ded50, 0x7100644148, 0x710094293c, 0x7100e2eef8, 0x7100e711dc (match), 0x7100e71858, 0x7100ed6bc4, 0x7101136bb4, 0x71011b9a1c.
- A header declares the symbol, and swapping the header in did not compile to the same code (6): 0x71001d70b8, 0x710035d5c4, 0x710054b4b0, 0x7100ac82c0, 0x7100dca36c, 0x71011320dc.
- A signature no other declaration has (4): 0x71004d048c, 0x710060ce44, 0x710074a6b8, 0x7100b203ec.
- No definition line promote can annotate (2): 0x71009f3bf8, 0x7100f5d270.
- Not ready (1): 0x710122cf1c, whose file's other two functions differ in control flow.

### Other changes

- `hub_migrate` moved the shared declaration of fn_7100d7c7a0 into `include/game/UnkTU2523.h`. It was used by `UnkTU1442_Steps_ovb0243.cpp`, the landed 0x71003b6338 and a draft. The tool rebuilt each to the same code.
- I reverted its additions for the three symbols it left (`UnkTU2669.h`, and a new header that nothing would include) with `git checkout` and `rm`. Those were tool edits that the send-backs made dead.
- **Unchecked-relocation ceilings raised** (`check.py --raise-reloc-ceiling`) for 0x71003b6338, 0x7100454a0c, 0x71006db88c, 0x7101104d58 and 0x71011c06a4:
  - Their unresolved targets are function-local statics and guard variables of inline helpers: the spit-send flags, the reflection type id, the channel masks and the string-pool holder. They cannot carry an address.
  - 0x71011c06a4 also has one section-relative reference.

### Figures

`check.py`: O 96,295, m 628, M 123, W 1 on the merged tree. The 6 matches add 6 to `O`.

### Gates

Run on the tree merged with origin/main (dae84715e):
- `check.py --version 2.1.0 --update`: exit 0, no REGRESSION, DUPLICATE, RELOC, REFS or EQUIV line.
- `lost_matches.py --base origin/main`: no matched function lost.
- `decl_check.py --strict --base origin/main`: PASS (multi-file 166 -> 166).
- `struct_check.py --base origin/main`: PASS.
- `policy_check.py --base origin/main`: 19 files, 0 problems.
- `fnlist_check.py --base origin/main`: same totals.
- `fakematch.py --unset --strict`: only the original's own.
- `fakematch.py --ratchet --base origin/main`: PASS.
- `rename.py --check`: 0 problems.
- `gen_commands.py --check`: current.
- Tool tests: 2,291, OK.

**lean7: 7 matches and 3 proved from a small-tier lean batch stopped at its line (#897, 2026-12-03).**

Lean batch run `lean7` (Sonnet workers, attempt budget 3, up to 3 references a function, 10 functions a worker, the
small tier: functions of 400 bytes or less). The run stopped at its stop line after 22 of its 100 queued functions:
$11.62 API-equivalent per matched KB against a line of $5.00, because the matches were small (12 to 60 bytes).
78 functions are still queued in the kit's state; going on is the owner's call.

**Into `src/` (10 functions, 484 bytes):**

- 7 byte matches (`O`): `fn_7101178aec` (CAnimationComponent, a mask test), `fn_7100b7b4f0` (GUI::CSlotInfoComposition,
  a forward to slot 0x20 with a false flag), `fn_71002263b0` (media::CMovieStreamNx, pops the front of a ring of 64
  entries), `fn_71003809ec` and `fn_7100380a10` (the navigation query's side filter and cell check, see below), and
  `fn_7100688378` / `fn_7100688f48` (CScorpiusMovingPoisonousGasAttack's constructor and its `refl_Construct`; the
  workers left them registers-or-order, `permute.py` matched both by reordering two stores).
- 3 verified equivalent (`m`, `proved` by the register-renaming walk): `fn_710019fcf0` (UnkTU227),
  `fn_7100d4ddb0` (UnkTU2508), `fn_710117ad18` (CAnimationComponent; its draft was held on its declaration and
  was given `include/game/CAnimationComponent.h`'s parameter order and type before it moved).

**The three 12-byte forwards of the CGoToPointAction unit.** The worker matched them by giving each 7, 6 or 2 unused
`u64` parameters, which only steers the scratch register the tail call uses, while `CAIComponent.cpp` declared them
with none. The register does say how many arguments the original passes on, and the tree already knows two of
the three types: they are the callbacks `fn_7101103080` binds on a navigation query with the actor's navigation
component as their context, and each calls one virtual of that component.

- `fn_71003809ec` is the query's side filter: `UnkNavSideFilter` already types it (7 arguments after the context),
  and slot 0x568's matched overrides (`fn_710110f3cc`, `fn_71005575c4`) and the call in `fn_710055749c` take the
  same 7. Written as the filter it is, it matches.
- `fn_7100380a10` forwards to slot 0x578, whose matched overrides `fn_710110fbb4` and `fn_71005576e4` take
  (candidate, cell). Written with that signature, it matches.
- Both slots are now typed members of `UnkNavComponentVtbl` (`vf_0x568`, `vf_0x578`), and `CAIComponent.cpp`
  declares the two with their real signatures and binds them with a cast, as it already did for `fn_7100708034`.
  `fn_7101103080`'s code does not change.
- `fn_7100380a04` (slot 0x570) stays a draft: it matches only with six parameters, and slot 0x570's base
  `fn_710110f4f4` is written with five integer arguments, so the real parameter list is not settled.

**Drafts (12, `drafts/INDEX.csv`, tag `lean7`):** `fn_7100380a04` (matches, held as above); control flow:
`fn_71006d6144`, `fn_710097a610`, `fn_71006a2444`, `fn_71001bc0b4`, `fn_71001c32bc`, `fn_71001b39c4`,
`fn_7100226104`; operations: `fn_710112f368`, `fn_71001ea098`, `fn_7100f047c8`, `fn_71001ea0ec`. Each row says
what is left.

**Declarations.** `g_unk_7101a60790` (CScorpiusMovingPoisonousGasAttack's vtable) is now declared once in a new
`include/game/CScorpiusMovingPoisonousGasAttack.h`, used by both constructors and the destructor's file;
`decl_plan.py` and `hub_migrate.py` put `fn_7100689a80` into a new unit header
`include/game/CScorpiusPoisonousGasAttack.h`. Symbols declared in more than one file: 166 (251 extra copies) before
and after.

**The run's numbers (`usage.py`, `coord.py stats`):**

- Matches: 6 from the workers (on attempts 1, 2, 2, 2, 2 and 3: one on the first, four on the second, one on the
  third; of the five still counted as matches, 4 had a reference and 1 had none). 5 survived steps 5 to 9;
  `fn_7100380a04` was held as above.
- Registers or order: 5 (all 5 had a reference). The permuter
  matched 2 (`fn_7100688378`, `fn_7100688f48`), and the other 3 were proved and moved to `src/` as minor.
- 16 worker jobs, 56 graded attempts, $1.54 API-equivalent in all (cache writes 57%, output 30%, cache reads 13%),
  a median start of 7,909 tokens (median last context 24,490). Per matched function $0.31; per matched KB $11.62
  at the stop line with six matches, $12.74 as `usage.py` counts it now (five, after the held forward). Earlier
  lean runs came to $2.06 to $5.07 per matched KB.
- On jobs where nothing matched: $1.12, 72% of the spend.

**Recommendation for the next batch.** Do not run another small-tier batch on this queue. 467 of the 714 ready
functions of 400 bytes or less already had drafts, so this queue was the leftover, spread one or two functions a
unit, and its matches were too small (12 to 60 bytes) to come in under the line at any match rate. The next batch
should take whole units of larger functions (`select_large.py`), where a match is worth enough bytes to pay for
the jobs that match nothing.

**Found on the way.** `tools/tests/test_batch_lean.py`'s `Cap.test_wave_writes_the_budget_try_py_enforces` fails in
a worktree with a batch in progress: `coord.py` reads `build/lean/config.json` at import, so the run's own budget
(3) overrides the test's expected default. CI has no such file and is not affected; the test is not hermetic.

**Review follow-ups: orphaned check results, table lock, constant masking, refresh command, pre-push hook (#896, 2026-12-03).**

Five small items from the review follow-ups (docs/reviews/2026-12-01/followups.md). Tools only: no source, no function status changes.

**V7, orphaned check results: done.**
- `check.py` now cleans up the cache after a run in which every source compiled. It deletes each `build/check/<version>/**/*.o.diff.json` whose source is gone, along with the `.o`, `.o.inputs.json` and `.d` files next to it, and prints `orphans: <n> cached results pruned`. The new module is `tools/dread/check_orphans.py`.
- The cache is keyed by the source's path under `src/`, and every worktree whose `build/` is the same folder writes to it. So a result counts as an orphan only when its source is in none of these places:
  - this checkout;
  - `origin/main`;
  - any worktree that `git worktree list` names.
- Nothing is pruned when git cannot list the worktrees or read `origin/main`. Nothing outside the cache directory is ever deleted; `prune()` refuses a path outside it.
- `progress.py` now counts a cached result only when this checkout has its source (`cached_diffs()`). This applies to the origin, quality, names and fuzzy figures.
- Measured on this machine with full runs before and after. The shared cache held 44 results whose source is not in this tree:
  - 4 were true orphans (in no worktree and not on `origin/main`), and the run after pruned them;
  - the other 40 belong to other worktrees' branches and were kept.
- What moved in `progress.py --origin --quality --fuzzy`:
  - The origin and completeness tables did not move.
  - In the names table:
    - `reflection-other` went from 2,930 to 3,870 functions (1.09 to 1.19 MB);
    - `reflection-undeclared` went from 11,878 to 11,887;
    - "its own name is a placeholder" went from 8,417 to 8,422.
  - Near misses at 95% or more went from 259 to 258.
  - Those figures had been taking some functions from other branches' objects or from removed ones.

**`equiv_test.py` rewrites `data/equivalence.csv` with no lock: done (the lock half).**
- `table_lock()` holds `data/equivalence.csv.lock` while the table is read, changed and rewritten. It covers `--write`, `--write-from`, `--prune --write` and `--restamp --write`.
- `--restamp --write` compiles with the table unlocked. Under the lock it reads the table again and stamps only the rows that still have the digest it judged.
- The lock reuses `tools/dread/runlock.py`, which gains a lock-file name and `export=False`: the table lock puts no token in `DREAD_RUN_LOCK` and is separate from `check.lock`.
- A second writer waits up to 10 minutes and prints who holds the lock every 30 seconds. After that it exits with status 3 and a message naming the holder. `*.lock` is already gitignored.
- The "objects named by stem collide" half of that row is not touched.

**`pcode_emu.py` `read` returns a constant unmasked: done; changes no recorded verdict.**
- Checked against the cached P-code (`build/port/pcode_cache.pickle`: 406,427 instruction words, 1,086,517 constant inputs):
  - No constant is larger than its size allows.
  - 16,767 are negative: Ghidra hands an 8-byte constant over as a signed Java long.
- For every op but one, `write()` masks the result, so the sign changes nothing.
- The exception is `INT_RIGHT` of the constant -1. It occurs in 5 words, all 64-bit `bfxil #0`. The emulator built that instruction's mask as all ones, so it copied the whole source register.
- So the fix does change behaviour for that instruction. It changes no recorded verdict:
  - none of the 478 rows' original functions contains a 64-bit `bfxil #0`;
  - none of the 10,928 objects in the check cache contains one.
- So there is no RULES raise. `read()` and `read_quiet()` now mask, with a test.

**Q8, one refresh command: done.**
- `tools/refresh.py` runs, in order:
  1. `journal_sync.py`
  2. `progress.py --slice boot --handoff`
  3. `status_card.py --write`
  4. `tu_status.py --write`
- It stops at the first step that fails and says which steps were not run.
- After each step it prints the files that step changed, with `+added -removed` against HEAD, by comparing git's changed-file contents before and after the step.
- `--check` changes nothing:
  - the journal is checked with `journal_sync.py --dry-run`;
  - the handoff by running `progress.py --handoff` on a temporary copy, compared without the generation date;
  - the card and the unit table with their own `--check`.
- `docs/maintaining.md` and `docs/commands.md` are updated.
- On this branch it was run only with `--check`. The journal and the handoff came out behind (#894 and #895 merged since the marker); the card and the unit table came out current. Nothing was written.

**S5, the pre-push hook: done, including the hosted step.**
- `policy_check.py` gains two modes:
  - `--push REMOTE` reads git's pre-push input;
  - `--commits BASE..HEAD` takes a range of commits.
- Both apply the same rules (path, type, size and content) to every blob the pushed commits add. With `--push`, "add" means not reachable from any remote-tracking ref or the remote's old tip. Contents are read with one `git cat-file --batch`.
- `tools/hooks/pre-push` (POSIX sh) runs `policy_check.py --push`. It finds Python from `$DREAD_PYTHON`, then the main checkout's `.venv`, then `python3`/`python`. If there is no Python it warns and lets the push through.
- A push that only deletes reads no blob. Checking this branch's push took 0.3 s.
- The `policy` job gains "Content policy (every commit)": `policy_check.py --commits origin/<base>..HEAD`. Content added in one commit and removed in a later one is now caught.
- `CONTRIBUTING.md` and `docs/reference.md` mention the hook.

**Tests** (no game files):
- `test_check_orphans.py`
- `test_equiv_table_lock.py`
- `test_refresh.py`
- `test_policy_history.py`: git itself runs the hook against a throwaway bare repository. It covers a clean push, a home path added and then removed (refused), and a push that only deletes.
- A new class in `test_pcode_emu.py`.
- `test_tu_status.py`'s cache fixture now has its sources.

The same dry run was done by hand against a bare repository under `build/small2/`. `.github/workflows/check-local.yml`'s `ABI_PATHS` gains `tools/dread/runlock.py`, which `equiv_test.py` now imports.

**Untested:**
- The new `policy` workflow step cannot run before this is opened; it is the same code the unit test runs.
- The `refresh.py` write mode has only been run in tests with stand-in steps, because feature branches leave the journal, handoff and unit table alone.
- No two real `equiv_test.py --write` processes were run against each other; the test contends within one process.

**Unneeded barriers removed; uncommented barriers and gotos can no longer grow (#895, 2026-12-03).**

Review item Q7: unneeded barriers out, a comment for the barriers that stay where one could be said from a compile with and without, and a ratchet so that uncommented barriers and `goto`s cannot grow.

### Counts

Two ways of counting. `fakematch.py`'s table counts every hit, including the call of a helper that carries a barrier (a `via` hit, at the call's line); the review's 283 uncommented barriers were counted that way. The new `--ratchet` counts only the forms written in each file, which is what a comment can be put on.

| | before (origin/main e70642ab2) | after |
|---|---|---|
| barriers written (src/ and include/, hand-written) | 236 in 191 files | 234 in 189 files |
| of those without their comment | 144 in 117 files | 56 in 53 files |
| `goto`s written | 244 in 155 files | 244 in 155 files |
| of those without their comment | 206 in 124 files | 206 in 124 files |
| `fakematch.py` table: barrier hits / without comment (with `via` hits) | 414 / 283 (132 files) | 412 / 145 (69 files) |
| `fakematch.py` table: goto-no-comment hits (with `via` hits) | 466 | 466 |

### Barriers removed: 2

`fakematch.py --unneeded-barriers` compiles each file without each barrier and keeps the removal only when every function of the file compiles to the same code (bytes and relocation targets). Over the tree: 2 not needed, 226 needed, 6 not tried (3 in headers under `src/`, 3 inside a macro or beside other code; the 2 under `include/` are outside its scan). The two: `fn_7100f97d90` and `fn_7101005fcc` (the latter's comment went with it). Proof that nothing moved: `check.py --version 2.1.0 --update` exits 0 with no `REGRESSION`, `DUPLICATE`, `RELOC`, `REFS` or `EQUIV` line, and `data/functions/` and `data/equivalence.csv` are unchanged against `origin/main`.

Fixed in the tool on the way: it tried the line of each `barrier` hit, including `via` hits, whose line is a call of a helper, not a barrier. Those 178 lines came out as "not alone on its line"; it now tries only barriers written in the file.

### Comments written: 87

Each says what the barrier keeps, from a compile without it (diffed function by function); none was written where the difference was not plain. Comments change no code (check above). The families:

- the byte size of an array (count times the element size), not the count, is tested for zero, and in the loops that count it down, counted down (30);
- `&self->handle` is computed at the attach call, not carried in a register from the release above (23);
- a pointer is loaded again after its null test, not reused from it (13);
- a state machine's states address comes from the owner's base, not from the machine's address (5);
- one each or two: load order around a vtable slot (3), a copy loop storing through `dst` itself (3), store order, a product computed in its branch, an address formed before a loop, paired stores.

### The ratchet

`python tools/fakematch.py --ratchet --base origin/main`, in the hosted `policy` job beside `decl_check` and `struct_check`. It reads the hand-written sources (`src/` and `include/`, not the generated directories, `include/reflected/` or `UnkClassGetters.h`) at the base and in the working tree, counts the barriers and `goto`s written in each file whose text differs, and fails when the **total** of uncommented barriers or the total of uncommented `goto`s is higher than at the base.

Total rather than per file: a function moved from one file to another (unit moves, `tools/unit_move.py`) carries its barrier with it and must not fail; per file it would. When any file's count rose, every file whose count changed is listed, so a move shows as one down and one up, and a real addition is named. Generated sources are left out: their forms are their generator's, fixed there (the lifts alone hold 8,698 `goto`s). Calls of a helper carrying a barrier are not counted, so editing a helper's comment fixes all its callers at once and a new call adds nothing. On this branch: `barrier-no-comment -88, goto-no-comment +0`, PASS.

`--ratchet` alone prints the counts above. 11 unit tests (`tools/tests/test_fakematch.py`, `Ratchet`, `RatchetFiles`); `docs/commands.md` regenerated; three lines in `CONTRIBUTING.md`, rule 7.

### What is left

- 56 uncommented barriers (55 under `src/`, 1 in `include/base/file/UnkFileDevice.h`). Some are in families whose effect differs function by function (`Launder`/`Pin` template parameters, the patrol `ends` pairs, `ok`/`none`/`null` placeholders); 6 are in headers or macros, which `--unneeded-barriers` does not try.
- 206 uncommented `goto`s, untouched: a comment there has to say why the original plausibly had the `goto`, which is reading each function, not a compile.
- `--strict` (exit 1 on any uncommented barrier) is still not in CI; the ratchet takes its place until the count reaches zero.

**CGooplotAIComponent's layout takes the jump views: 1 promoted (#893, 2026-12-03).**

This is a layout batch for one class, CGooplotAIComponent (`include/game/CGooplotAIComponentLayout.h`, from #890). The held draft of 0x71005958b4, CGooplotJumpAttack's leap, had its own views of the AI component and its owner. It now uses the class layout and is promoted as `NON_MATCHING(minor)`, proved by `tools/equiv_test.py` (symbolic) on its final text.

The CWeaponMovement draft (0x7100ac82c0), planned for this pull request too, is not in it. Why is below.

### The layout

- **`UnkGooplotAI`** gains:
  - the navigation source at +0x10;
  - the jump count at +0x147f8 (named `jumps`, as the jump attack's check reads it);
  - the flag at +0x14871.

  The list of jump points at +0x14808 was already there. The draft's list of directions is that list: a 12-byte vector and the next pointer at +0x10. So the draft's push of the reverse direction is now a push of a `UnkGooplotPoint`.
- **`UnkGooplotOwner`** (the actor) gains:
  - the movement component at +0x1f0;
  - the object at +0x218;
  - the AI component at +0x240;
  - the move and turn flags at +0x3b0 and +0x3c0.
- **`include/game/CGooplotAIComponent.h`** declares fn_710059ae78 once, over `UnkGooplotAI`. Before, the draft and fn_7100596bd0 each had a copy over their own view. fn_710059aa2c is declared there over `UnkGooplotAI` too, instead of the jump attack's `UnkGooplotAI_b55`. Its three other callers cast to the new type.

### Views moved onto it

- `src/game/CGooplotUndoJumpAttack/fn_7100596bd0.cpp`: the undo jump's leap, the draft's twin. Its AI and owner views are gone. Its code is unchanged, so its `proved` row still holds.
- `src/game/CGooplotJumpAttack/CGooplotJumpAttack_Start_b55.cpp` (fn_7100595ca4, still matching): its AI and owner views are gone.

`tools/baseline.py compare` over the 11 sources that include the two headers (plus fn_7100596bd0.cpp): 0 changed.

These views stay for now, each with fields the layout does not have yet:
- the component's own sources (`CGooplotAIComponent_Message_l59c04c.cpp`, `_Reset_b49.cpp`, `_Stop_A3_b68.cpp`);
- `CGooplotJumpAttack_Check_ovb0123.cpp`: the flag at +0x121e, the class at +0x1610, and the start position and angle.

No barrier or other steering form was added.

### Why CWeaponMovement is not here

0x7100ac82c0 is held on its callees' types, not on CWeaponMovement's layout:
- The setter it calls is declared over `UnkWeakRefAt<0>`.
- fn_710092f0b4 takes `UnkWeakTargetSlot_A5_b63`, local to the CMeleeComponent source: a 0x40-byte slot with its handle at +0x8 and flags at +0x3c. The draft's 0x48-byte hit record has its 12-word parameter block over that space.

Making the record one type with that slot needs a layout of its own. Separately, the class's three existing views disagree in member types:
- the owner at +0x30 (a weak target in one, a damage-handler owner in the draft);
- +0x230 (a counted object, or a weak handle);
- the damage request at +0x348.

So one CWeaponMovement layout is a batch of its own, longer than this one had time for.

**Held drafts use their callees' container types: 3 promoted (#892, 2026-12-03).**

Four held drafts each viewed a keyed or pointer array under a type of their own, so their call to the array's reserve did not match the callee's declaration. Where the draft's view and the callee's type have the same layout, the draft now spells the callee's type, and the callers and the callee share one declaration in a header. Three of the four are promoted as `NON_MATCHING(minor)`, proved on their final text by `tools/equiv_test.py` (rows written with `--write-from`). The fourth stays a draft.

| Address | Promoted to | Container type now | Proof |
|---|---|---|---|
| 0x7100c8bd98 | `src/game/UnkTU2200/fn_7100c8bd98.cpp` | `UnkCutSceneRecordArrays_lc8bec8` (the reserve fn_7100c8bec8's) | symbolic |
| 0x710112fb38 | `src/game/UnkTU2704/fn_710112fb38.cpp` | `base::global::CRntVector<UnkReflValue>` | symbolic |
| 0x7100da2100 | `src/game/UnkTU2530/fn_7100da2100.cpp` | `UnkRefPtrArray` (the reserve fn_7100da2900's) | symbolic |
| 0x7100e71858 | stays in `drafts/` | | |

### How the layouts were checked

The member offsets come from the struct definitions, confirmed by `static_assert`s and by compiling. Each changed source was then compared before and after with `tools/baseline.py` (86 files: the sources touched and every includer of the edited headers). The only change is in the functions added.

- **0x7100c8bd98.** The draft's view had values at +0x0, keys at +0x8, count, capacity, step and flags at +0x10 to +0x1c, and the allocator at +0x20. That is `CRntSmallDictionary`'s layout. Its 0x18-byte record (two string ids and a word) has the size and offsets of `UnkCutSceneRecord_lc8bec8`, the reserve's element type. So the function takes `UnkCutSceneRecordArrays_lc8bec8`.
  - `include/game/UnkTU2200.h` now declares fn_7100c8bec8 and fn_7100c8bd98. The local copies are gone from `UnkTU2200_AppendEntry_lc904ac.cpp` and `UnkTU2200_Records_ovb0239.cpp`.
  - The 0xa0-byte record's map at +0x70 is now that type in `UnkTU2200_Records_ovb0239.cpp` and `UnkTU2200_Construct_lc8d58c.cpp`. Before, it was a dictionary of `UnkStrIdPair_b239`, the same layout. Changing both files keeps their two definitions of the record identical (struct_check).
- **0x710112fb38.** The reserve fn_7101130010 had a local view, `UnkReflValueArray`: data, count, capacity, two words, flags and the allocator, 0x28 bytes. That is `CRntVector`'s layout, so it now takes `base::global::CRntVector<UnkReflValue>`. Its only declaration is in `include/game/UnkTU2704.h`, and it still matches.
  - The draft uses the same type. Its fresh-element constructor became an `InitEmpty` helper over `UnkReflValue`.
- **0x7100da2100.** The draft's list had the layout of the reserve's `UnkRefPtrArray`: data, count, capacity, step, the flag at +0x14, flags and the allocator.
  - `UnkRefPtr` and `UnkRefPtrArray` move out of `src/game/GUI/CCustomMarkersDialog/fn_7100afe1d0.cpp` into `include/game/UnkRefPtrArray.h`.
  - fn_7100da2900 is declared once, in a new `include/game/UnkTU2530.h`.
  - The draft's entry type now derives from `UnkRefObject` (its pointer at +0x10 checked by a static_assert), so the entries are `UnkRefPtr`s cast down from the base.
  - fn_7100da27f4 (`src/game/UnkUnit2530_RefPtrPushBack_b46.cpp`) took the same array as `CRntVectorReloading<UnkRefObject*>`. It now takes `UnkRefPtrArray` with the same body and still matches: `UnkRefObject`'s reference count is a union member, which already makes the count reload. The example in `CRntVectorReloading.h`'s comment that cited it is dropped.
- **0x7100e71858 stays a draft.** The layouts agree: the reserve fn_7100e71984 takes `CRntSmallDictionary<CStrId, UnkIdWords4>`, and the 0x18-byte record has the id at +0 and words at +0x8 to +0x14. But `UnkIdWords4` is local to `src/game/CMinimapDef_ShrinkToFit_b49.cpp` and move-only: its id is an `UnkMovedStrId`, which has no copy, and its destructor releases the id by hand.
  - The draft copy-constructs records. Using the callee's type would need a copy constructor that copies the id as a `CStrId` through a cast, or a change to the id's type in that file's matched code.
  - Both belong to a layout batch for that record rather than to this respelling.

No new barrier or other steering form was added.

**Seven held drafts move into their units' files: 7 promoted (#891, 2026-12-03).**

Seven held drafts were each a copy of a unit's existing source plus one new function, so they could not be promoted as files (`drafts.py promote` would have defined the unit's matched functions twice). Each new function now goes into its unit's file in `src/`, written against that file's types, and the draft is removed with `drafts.py absorb --write`. All seven prove equivalent on their final text in their new files (`tools/equiv_test.py`: six by the symbolic proof, one by the register-renaming walk; rows written with `--write-from`), so all seven become `NON_MATCHING(minor)` (U -> m).

| Address | Into | Proof |
|---|---|---|
| 0x710002589c | `src/base/UnkUnit32/UnkTransformNode.cpp` | symbolic |
| 0x71001dea8c | `src/game/UnkTU260/UnkTU260_Render_ovb0237.cpp` | symbolic |
| 0x71001fca5c | `src/game/UnkTU280/UnkTU280_Scene_ovb0254.cpp` | symbolic |
| 0x7100f86fec | `src/game/UnkTU2601/UnkTU2601_Entries_ovb0224.cpp` | symbolic |
| 0x7100fc39b0 | `src/game/UnkTU2621/UnkTU2621_Save_ovb0235.cpp` | symbolic |
| 0x71011a5798 | `src/game/UnkTU2737/UnkTU2737_Scheduler_ovb0253.cpp` | symbolic |
| 0x7101238c14 | `src/game/UnkTU2772/UnkTU2772_voice_ovb0149.cpp` | walk |

Every other function in the touched files keeps its status (`tools/baseline.py compare` over the nine sources and the includers of the edited headers: the only change in each file is the added function; `check.py --update` changes exactly the seven rows).

### Changes to existing sources

- `UnkTransformNode.cpp`: the node's layout gains the 16-word local matrix at +0x84 and the flag at +0xcd that 0x710002589c reads; the existing two functions still match.
- `include/game/UnkTU32.h` now declares fn_7100025d10 (its local declaration in `UnkUnit32_SetFlag_b65a1.cpp` is gone); `include/game/UnkTU280.h` declares fn_71001fca5c (its local declaration in `CSceneManager.cpp` is gone).
- `UnkTU2601_Entries_ovb0224.cpp`: the shared `FindSlot_ovb0224` helper gains an empty barrier (commented) that keeps an empty table's null slot from being assumed away; without it 0x7100f86fec's control flow differs. fn_7100f87140, its other user, still matches.
- `UnkTU280_Scene_ovb0254.cpp`: a `Reallocate_ovb0254` helper with a commented barrier (the destination pointer stepped per entry).
- `include/game/UnkTU2737.h`: fn_71011a5798 takes its definition's types, `(UnkObj_71011a50cc*, bool only_flagged, f32 dt)` in place of `(…, u32 index, f32 value)`; the three callers pass 0 or a bool and compile unchanged (baseline compare). The definition views the constructor's type as the scheduler (said in its comment).
- The voice file gains the ring-of-queues types for 0x7101238c14 (a link base for the ring, typed entries in place of the draft's byte offsets).

### How the drafts' copies differed from `src/`

The drafts' copies of the already-defined functions were older texts, not other types, except where noted:
- 0x710002589c: the draft copied the transform unit and carried its own, smaller transform-node struct; the function went into `UnkTransformNode.cpp` and uses that file's struct, extended.
- 0x71001dea8c: local declarations instead of headers, a `noinline` attribute, a literal `true` where src passes `1`, and three extra unmatched functions not carried over.
- 0x71001fca5c: `may_alias` typedefs and an `always_inline` copy helper; an explicit growth expression where src has `GrownCapacity`.
- 0x7100f86fec: `always_inline` attributes, a memcpy link, a member-pointer allocation call and a different vector type for the records; none was needed in src's text.
- 0x7100fc39b0: `always_inline` destructors and path join, a `noinline` callee and an explicit growth expression.
- 0x71011a5798: another parameter order for fn_71011a5ac0 (the draft's would not compile against src's) and two extra functions not carried over.
- 0x7101238c14: its copies matched src's in text; its own declarations of the lock functions took `void*` where `include/game/UnkTU2772.h` has `UnkAtkLock*`.

**Callers take the typed declaration: 6 proved drafts promoted (#890, 2026-12-03).**

Six of the drafts that `tools/equiv_test.py` proves equivalent were held because their own definition is typed while every caller declared the function another way (`void*`, `void()`, or a caller-local struct). This is the shape #862 called "the other side was the weaker declaration". For each one, the function's self type now lives in a header under `include/`, the function's one declaration goes in its unit header, and each caller's local declaration is replaced by that header. Every draft was proved again on its final text (`--prove-only`) before `drafts.py promote --write`. All six are now in `src/` as `// NON_MATCHING(minor)`, tier 2, with a `proved` row (symbolic) in `data/equivalence.csv` from a full `equiv_test.py` run on the moved files, with no fail and no contradiction.

The survey behind this work: 59 drafts are proved (re-run today, the same 59 as #862). No single class holds more than 2 of the held ones, so no one-class layout batch frees 4 or more. These six were the cheapest group.

### Promoted (6, all tier 2, proved by symbolic)

| Function | Self type, header | Declaration | Callers changed |
|---|---|---|---|
| 0x7100ac6ed0 (CWeaponMovement, the part number a hit's collision object names) | `UnkActor` (its container at +0x2a0 is already `field_0x2a0`); new `game/UnkHitInfo.h` (`UnkHitInfo`: the weak handle of the object hit) | `game/CWeaponMovement.h` | `fn_7100ac79d8.cpp`: it now uses `UnkHitInfo` instead of its local copy and casts its local actor view at the call |
| 0x710059b7ec (CGooplotAIComponent, takes the last jump point) | new `game/CGooplotAIComponentLayout.h` (`UnkGooplotAI`: owner +0x30, point list +0x14808, with the list's `RemoveAt`) | `game/CGooplotAIComponent.h` | `CGooplotUndoJumpAttack_Start_l596914.cpp`: `static_cast` from the actor's AI-component slot (`void*`) |
| 0x7100b06c00 (GUI::CDisplayObjectDef, the case-insensitive tree search with a resume cursor) | new `game/GUI/CDisplayObjectDefLayout.h` (`UnkDisplayObjectDef`, 0x90 bytes) | `game/GUI/CDisplayObjectDef.h` (now includes `CRntString.h`) | `UnkUnit1717_FindFirst_A5_b69.cpp`: elements `static_cast` to the definition and the key read as a `CRntString` |
| 0x7101198978 (cutscene manager, lists the cutscenes not played yet) | new `game/UnkCutsceneManager.h` (`UnkCutsceneManager`: the unplayed list +0xae8, section id +0xb18) | `game/UnkTU2730.h` | `UnkTU2553_Registry_ovb0206.cpp`: `static_cast` of the manager singleton `g_unk_7101d47330` |
| 0x7100caacd0 (CBTObserverComponent, the observer's first callback) | new `game/UnkObserverSlotMap.h`: the map at +0x128 of deferred callback sets (`UnkObserverSlot` is `base::UnkDeferredSet<base::UnkDeferredCallback<const void*>>`, which is 0x80 bytes, as the slot is) | `game/CBTObserverComponent.h` | `CBTObserverComponent.cpp`: stores it as a `void()` callback through `reinterpret_cast`, the same way as its two siblings |
| 0x710115fe20 (CLifeComponent, the object a cached weak handle refers to) | new `game/UnkLifeHolder.h` (`UnkLifeHolder`: owner +0x30, weak handle +0x48) | `game/CLifeComponent.h` (it was `void(UnkHolder*)`; it returns the object) | four callers already cast to `UnkHolder*`: `CBossCameraCtrl_Targets_ovb0008.cpp`, `CDrop_Members_ovb0105.cpp`, `CElectrifyingAreaComponent_Shape_ovb0110.cpp` (their `struct UnkHolder;` lines dropped) and `CBossAIComponent/fn_71003ad8e4.cpp` (its local `UnkHolder` view stays) now cast to `UnkLifeHolder*` |

Bringing 0x7100caacd0 in made a second copy of `fn_7100ca0118` (the call into the breakable tiles' deferred set). Its one declaration is now in `game/CBreakableTileGroup.h`, spelled with the set's template type. `CBreakableTileGroup.cpp` keeps its `UnkTileEventSet` alias for that type and drops its prototype. The draft's cast of the slot to an opaque `UnkTileEventSet` is gone. A `struct UnkTileEventSet` forward declaration in the header could not be used: the unit's alias and `CBTObserverComponent_Containers_ovb0055.cpp`'s forward declaration conflict with it.

### Where the typed parameter is not the callers' own type

None of the callers contradicts a parameter. Their views place the same members at the same offsets. But they reach the object through views of their own, so they cast at the call:
- `fn_7100ac79d8` reads the actor's +0x2a0 as a reflected object.
- The life component's callers have a holder whose +0x48 child has the object at +0x10. That is the weak handle and its target, as `UnkLifeHolder` has it.
- The Gooplot, cutscene and display callers hold `void*`.

`UnkDisplayObjectDef` and `UnkObserverSlotMap` are second views of objects that a source in `src/` also lays out: `UnkDisplayObjectDef_ovb0108` in `CDisplayObjectDef_Lifecycle_ovb0108.cpp`, and `UnkBTObserver` in `CBTObserverComponent.cpp`. Each header says so. Moving those files onto the shared layout is a layout batch of its own: the item vector's element type and the untyped pair of arrays at +0x128 would change.

### Not promoted

- 0x7101053850 and 0x7101053968 (UnkTU2656, the effect player's fades) were in scope as the last pair and are dropped. The colour argument is a placeholder `UnkVec_710048a194` that the dozen callers build as packed `{xy, z}` words. Typing it as three floats would change how they build it. 0x7101053968's header declaration also orders its float and pointer arguments differently from the definition, so every call would have to be rewritten. The effect player is a `u8[1]` member of `UnkGameManager` at +0x1040. That pair needs a layout batch for the effect player and its colour.

### Reusable

- `equiv_test.py --drafts --prove-only --json` and then a dry `drafts.py promote --verdicts` gives the current held list in about two minutes. Placing each draft at its `src/` path and calling `decl_check.file_problems` lists every problem, not just the first one the note keeps.
- Since #862, promote refuses a draft whose file defines functions `src/` already defines. 0x710002589c and 0x7101238c14 are held on that check now, not on a layout.

### Gates

Run on the head commit's tree, with origin/main at c7e1f4359 (it has not moved since):
- `check.py --version 2.1.0 --update`: exit 0, with no `REGRESSION`, `DUPLICATE`, `RELOC` or `REFS` line. The six rows go `U` to `m` and nothing else changes in `data/functions` (no `O` lost). The 257 `EQUIV-UNJUDGED` warnings were already on main.
- `baseline.py compare` over every caller and every includer of `CWeaponMovement.h`, `CLifeComponent.h`, `UnkTU2656.h` and `UnkGameManager.h` (861 files, tag saved before any edit): 0 changed. `CBreakableTileGroup.cpp` and `CBTObserverComponent_Containers_ovb0055.cpp` compile as before (5/7 and 16/16, the same as main).
- `decl_check.py --strict --base origin/main`: PASS (multi-file 166 -> 166, extra copies 251 -> 251, no new definition-type difference).
- `struct_check.py --base origin/main`: PASS.
- `policy_check.py --base origin/main`: 0 problems. The whole tree: 0 problems.
- `fnlist_check.py --base origin/main`: exit 0.
- `fakematch.py --unset --strict`: exit 0 (only the original's own unset reads).
- `rename.py --check`: 0 problems.
- `gen_commands.py --check`: current.
- Tool tests: 2,252 OK.

**Verdicts are re-judged nightly and on change; the digest covers all read-only data (#889, 2026-12-03).**

Review item V3 (`docs/reviews/2026-12-01/followups.md`): the verdicts of `data/equivalence.csv` were committed claims (`check.py` checks only a row's verdict, rules and digest), and the digest left out read-only data other than strings and constant-pool entries. Now the committed verdicts are judged again by CI, and the digest covers all read-only data a function refers to.

### The digest ("a2")

- **Before ("a1"):** sha256 of the function's bytes in our object and, per relocation, what it names (a symbol as the original address it stands for, else as spelled, plus the addend). A section-relative reference counted by content only when it pointed into `.rodata.str*` (the string) or `.rodata.cst*` (that pool entry); any other section-relative reference (a jump table's `.LJTI` label, a switch lookup table, local constant data) counted as nothing at all, not even its offset, and a named constant object counted by its name only, not its bytes.
- **Now ("a2"):** the same, plus every other read-only range of our object the function's relocations point into, by its bytes, its own relocations (named as above) and how the function reaches it; then the ranges those ranges' relocations point into (a table of pointers to further tables), breadth first, each once. Read-only = allocated, not executable, not `NOBITS`, and not writable or `.data.rel.ro*`. Strings and pool entries stay as before. `asmdiff.read_object` lists the ranges (`ObjFunction.rodata`, `ObjData`).
- **How far a range reaches:** a named symbol that covers the target counts whole, by its `st_size`. An unnamed target (a jump table: a section symbol plus an addend, since `.L` labels are not in the symbol table) reaches from the target to the first of: the next named symbol in its section, the next offset any relocation of the whole object points at in that section (every other jump table and constant has one), or the section's end. This never cuts a referenced table short; at worst it takes in trailing bytes nothing else points at, which can only make the digest change more often, never less.
- Not covered: writable data (`.data`, `.bss`) and data outside our object (the original's, named by address, which the digest already records as the address).
- The mutation gate's "same code" test (`survivor()`) still compares code and relocations only (`code_identity()`, the old "a1"), so no verdict changes with the digest; `RULES` stays 11. The format change raises `DIGEST` to "a2" instead, and `current()` accepts only "a2" rows.

### Restamp

`equiv_test.py --restamp [--write]` replaces `--rehash`: for each row it compiles every `src/` file with a `NON_MATCHING` mark, and rewrites the row's digest as "a2" only when the row's digest is the "a1" (or legacy) digest of the code there is now; verdict, rules and detail stay. A row that matches no format of the current code is refused, listed and left alone (exit 1).

Result: **461 of 461 rows restamped, 0 refused**, 11 of them refer to read-only data the old digest left out (4 `tested`, 3 `behaves`, 4 `inconclusive`; none `proved`: both proofs already refuse a function with an unplaced section-relative reference). The first dry run refused one `inconclusive` row whose source is marked `NON_MATCHING(major)`: restamp then compiled only minor and functional files; it now compiles every marked file, and the row's old digest held. Only the digest column of the table changed.

### The nightly re-judge

New tool `tools/equiv_audit.py` (`changed`, `compare`, `run`). `run` has `equiv_test.py --rejudge` judge the claims again as a dry run, in sequential `--shard` parts (one process at a time), and compares:

- order: proved > tested = behaves > inconclusive > fail (`contradiction`, `not registers` rank with fail). `proved` with "cross-check not completed" is `proved`.
- a worse fresh verdict is a disagreement and fails the job; a better one is listed and passes.
- **not reproduced:** a `tested` or `behaves` row that comes back `inconclusive`, or any row with no fresh verdict (the process died). These are judged once more in the same job with twice the budget, and fail only if still not reproduced.
- a `proved` row has no such allowance: the renaming walk and the symbolic proof are deterministic, have no time bound and run before the bounded emulator, and a cross-check stopped at its bound keeps `proved`. So a `proved` row can only come back as something else if it lost its proof.
- a fresh digest other than the row's is a note, not a failure (that is `check.py`'s job).

`equiv_test.py --rejudge --only ADDR...` (new; `@FILE` reads them from a file) restricts a re-judge to given rows. The job `rejudge` in `check-local.yml` runs nightly after the check (and by hand with the new `rejudge` input of `workflow_dispatch`): `equiv_audit.py run --shards 4`, timeout 330 minutes. equiv_test.py works in its own `build\equiv-nightly` and the shared P-code cache (atomic replace); it takes no `check.py` lock and reads nothing of `build\check`, so the two never wait for each other. Nothing is uploaded: equiv_test.py's output (whose details may quote values the emulator saw) goes to files under `build\`; the log gets addresses, source paths, verdict words and counts.

### A pull request's run

The hosted `changes` job lists the claim rows the pull request adds or changes against the merge base (`equiv_audit.py changed`, standard library only) as an output; the self-hosted check job judges them again with `equiv_audit.py run --only`. **Cap:** more than 40 rows (a change of `RULES` or of the digest's format) judges a fixed sample of 40, ordered by the sha256 of the address, and says so in the log; the nightly covers the rest. This pull request changes 410 claim rows, so it would judge the sample of 40. A pull request that changes the proofs or the emulator test without changing a row is left to the nightly. The check job's timeout goes from 120 to 180 minutes for it.

### Inert until the runner has the oracle's caches

Both places are gated on a new repository variable, `SELF_HOSTED_EQUIV == 'true'`. The runner's checkout has the dump and the recon junctions but not the P-code oracle's caches (`build\port\abi_facts_v16.pickle`, `build\port\pcode_cache.pickle`) that equiv_test.py needs; without the complete ABI-facts table the facts would be computed lazily, in another order, and could judge otherwise. `equiv_audit.py run` checks both (and the dump) before it judges and fails naming what is missing. Setup steps are in `docs/maintaining.md`, "The nightly re-judge".

### Verified here

- Tool tests: `python -m unittest discover -s tools/tests -t .`: 2252 tests, OK. New: `test_equiv_digest_rodata.py` (hand-written ELF objects, no compiler: a changed jump table or named lookup table changes the digest while "a1" could not tell; another function's table, another section, writable data and strings do not; a table of pointers counts by what its entries name; restamp moves an old row of this code, refuses a stale one or a missing function, leaves an "a2" row) and `test_equiv_audit.py` (the order, not reproduced and the second pass with twice the budget, a stopped cross-check, the cap's fixed sample, a stopped run's `.jsonl`, a missing input fails before judging).
- `equiv_test.py --restamp` dry, then `--write`: 461 restamped, 0 refused (above).
- One part of a dry re-judge against the restamped table, `--rejudge --shard 1/4`: 54 proved, 22 tested, 26 behaves, 0 fail, 6 inconclusive, 8 not registers-only; `equiv_audit.py compare --json ... --shard 1/4`: **102 claims; 102 agree, 0 better, 0 not reproduced, 0 disagree**.
- `check.py --version 2.1.0 --update`: exit 0, no REGRESSION, DUPLICATE or RELOC line, no stale EQUIV line (the restamped digests are what `check.py` reads), `data/functions/` unchanged.
- `policy_check --base origin/main`, `fnlist_check --base origin/main`, `decl_check --strict --base origin/main`, `struct_check --base origin/main`, `fakematch --unset --strict`, `gen_commands --check`: all pass.
- `equiv_audit.py changed` against main's table: 410 claim rows changed, the sample of 40 listed. Running `equiv_audit.py run` on that sample locally was not done.

### Not tested before merge

- No workflow change can run before it is merged and the variable is set: the `changes` job's new step, the check job's new step and the `rejudge` job, its `if:`/`needs:` (traced by hand: schedule runs check then rejudge whatever check's result; dispatch runs rejudge only with the input ticked; a pull request never runs rejudge; push never runs either new step), the PowerShell quoting of `@build\equiv-ci\rows.txt`, and the 330-minute timeout against a real full night. YAML was checked by reading (PyYAML is not in the venv).
- A full four-part night was not run here; one part was (below).

### Docs

`docs/maintaining.md` ("The nightly re-judge": what it does, the rule, what to do when it fails, the digest, setup), `docs/reference.md` (the tier-2 row says verdicts are re-checked and what the digest covers; a decisions row for this design, which is the coordinator's, not the owner's), `docs/commands.md` regenerated.

**equiv_test: model six libc calls and fix four harness faults (RULES 11) (#888, 2026-12-03).**

The emulator test of `tools/equiv_test.py` and `tools/pcode_emu.py` had five faults that failed functions which behave as the original does, found in the triage of the RULES 10 fails. This fixes them, raises RULES once from 10 to 11, and judges every row of `data/equivalence.csv` again. The #886 mutation gate is unchanged.

### The changes (RULES 11)

1. **Six libc calls are modelled (class G, narrow).** The rule as the owner approved it on 2026-12-02: strcmp, strlen and memcmp write nothing; memcpy, memmove and memset write only their destination. Every other callee stays strict. Under `strict()` these six names (`LIBC_EFFECTS`, passed to `pcode_emu.KNOWN_EFFECTS`) now run as the C library does, on both sides, through the emulator's own model. They are no longer compared as unknown calls whose pointer arguments may write anything. A known call is not numbered among the calls, so the call indices of the two sides still line up when one side inlines it. Examples: 0x7100134a60 and 0x71001351b0 go from fail to "behaves; but no body of the function found to mutate" (inconclusive). 0x7100134eb0 goes from fail to inconclusive at 80% coverage.
2. **An out-parameter fill no wider than its object.** When a call takes a pointer into the stack, the test writes a pattern through it, as the callee might. The fill was at least 8 bytes and rounded up to whole words. It could run past a small object into the neighbouring one, which the lift and the original lay out differently. Under whole-object rules the fill now covers the object's extent and stops at the next stack object passed to the same call. A short last word writes only its own bytes. Example: 0x71001587f0 goes from fail to inconclusive (a run makes more than 4096 accesses).
3. **The extent a callee may write is the original's.** For an escaped stack object, the lift used its own extent, which an unrelated local had cut 8 bytes short. The original rewrote those 8 bytes and the lift left them alone. The original's run now records the extent it used for each escaped object in its call log, and the lift's run, guided by that log, uses the same one. Example: 0x710006deac goes from fail to inconclusive (93% coverage).
4. **An empty string literal placed where the original's is.** When our object's `""` matched several places in the original's string section, the anchor took the first. That was the tail of another table's string, so the two sides read different addresses. It now skips any place the object's undefined symbols resolve to (another unit's data). Among the rest, it prefers a place where one of our object's own literals ends. Example: 0x710013b0e0 passes the call that failed (call 12). It now fails later, at event 56, on the dead stack slot reuse that stays out of scope.
5. **A self-call compares only the arguments the function takes.** A recursive call compared every argument register, including vector registers the function never takes, which hold leftovers that differ between the two sides. A call from a function to itself now compares only the parameters its own IR signature declares. `_IR_SKIP` could not strip `dereferenceable(N)` (its trailing word boundary never matched after the closing parenthesis), so reference parameters went unparsed. A separate pattern, `_IR_SKIP_PARAMS`, reads them. Example: 0x710010e470 goes from fail to inconclusive (a run makes more than 4096 accesses).

Each change has unit tests in `tools/tests/test_equiv_harness_faults.py` (classes G, O, X, E2 and S), on hand-assembled code. Every new test was confirmed to fail on the code before the change. The full tool suite passes (2223 tests).

### Item 6: memory growth on 0x710014d9e8 (investigated, not fixed)

Time-boxed to 45 minutes. Its row reads "cross-check not completed (time limit; 300 s)". The last completed cross-check (an earlier rejudge log) was under RULES 8, not 9. #886 did not change the judging engine; it only added the bound. In a run of its file, the process grows about 0.5 GB every 15 s. Over the same span, the kept machines' events and stack sets stay small, the run makes no new stack references, and the event count stays flat. At 170 s, tracemalloc counts 1.1 GB of Python objects in a 4.5 GB process. So the growth is not live Python objects. It is transient allocations, fragmentation or native memory, and the cause was not found. Also noticed: `Machine.shrink` does not clear `stack_set`, which is small and not the cause. The bound added in #886 keeps the row `proved`.

### Out of scope, still strict

The rest of class G; classes B and J; the dead stack slot reuse (0x710013b0e0's second fault, 0x710027563c).

### Verdicts, before and after

The re-judge ran in four sequential shards, then `--any-kind` on the 25 rows a registers-only re-judge leaves unjudged (their kind is operations or control), and 0x71001d48cc alone with `--any-kind`.

| verdict | RULES 10 (main) | RULES 11 |
|---|---|---|
| proved | 234 | 234 |
| behaves | 111 | 109 |
| tested | 67 | 67 |
| inconclusive | 49 | 51 |
| fail | 0 | 0 |

All 461 rows are now RULES 11. Rows whose verdict changed:

- **0x71001323d0 (`realloc`), behaves to inconclusive:** "a run made more than 4096 accesses". Its memcpy is now run (change 1), and the length it copies is the return of the unknown allocation-size call. On some inputs that is large, and the run passes the access bound. This follows from the approved rule; it is not a harness fault.
- **0x7100ebc7f0, behaves to inconclusive:** "only 90% of the original's instructions ran on inputs that were compared". The inlined growth path of the index array copies its elements with memcpy, and the element count comes from memory the test fills at random. With memcpy now run, those inputs are cut off on both sides and are not compared. With the six names switched off, the same build says behaves again. This also follows from the approved rule.

Rows whose verdict stayed but whose detail changed: 0x710021f168 and 0x7100eeb498 stay `proved`, and their cross-check now stops at the 300 s time limit ("cross-check not completed"). The proof still grants the tier.

0x71001d48cc stays inconclusive, with the same surviving loop-bound mutant. No row rose: the functions in the triage that changed from fail went to inconclusive, and none of them had a row in the table.

### Marks

- `src/engine/SystemStartup.cpp`, 0x71001323d0, and `src/game/UnkDashedPathMesh.cpp`, 0x7100ebc7f0: `NON_MATCHING(functional)` back to `NON_MATCHING(minor)`, keeping their reasons. This follows #886's treatment of fallen rows in files that hold several functions. 0x7100ebc7f0's status goes from M to m. 0x71001323d0 is a library function (status L) and keeps it.
- No row became behaves, so nothing was promoted.
- No `O` function is lost (`git diff origin/main -- data/functions`).

### Wall time

Shards 1 to 4: 2 h 25 min (22, 55, 35 and 33 min). The `--any-kind` pass took 6 min and 0x71001d48cc about 3 min. The time limit stopped the cross-check of a few proved rows (above).

**equiv_test: the behaves mutation gate fails closed (RULES 10) (#886, 2026-12-03).**

The review's V6 found that the mutation gate behind a `behaves` verdict failed open: a function whose mutants could not be built, judged or even found still came out `behaves`. With this change the gate fails closed. It also makes mutants strong enough that closing it does not demote sound marks, and it stops a proved function's cross-check from blocking its verdict. `RULES` stays 10, since 10 has not landed yet.

### The gate's rule, and the data behind it

Only a **rejected** mutant counts as evidence. A mutant that does not build, builds to the same code, or that the compiler shows equivalent counts for nothing, and neither does one left unjudged (its reasons are now kept and printed). Any **survivor** (a mutant that passes, also after the targeted search) makes the verdict `inconclusive`, as before.

The verdict is `behaves` only with no survivor and either:
- at least **4** mutants rejected, or
- a *small body*: fewer than 4 distinct mutants build to other code, every one of them was rejected, and there are at least 2. The detail then says "a small body: every mutant that builds to other code rejected".

Data, from all 146 `behaves` rows of main:
- A body makes 1 to 64 mutants (median 17).
- 106 rows have no survivor and at least 4 buildable mutants. All 106 reached 4 rejections and 96 reached 8.
- The 13 survivors came after 0 to 7 rejections, 7 of them within the first 2 mutants tried.
- 27 bodies have fewer than 4 buildable mutants. In 6 of them every mutant was rejected (2 or 3 each); the other 21 had 0 or 1 rejected.

### Tool faults fixed

- **No body found.** The search for a mutant's body now goes through the function's own source, then headers under `include/`. For a function defined as an alias of a libc++ template's instance, it then goes through the libc++ headers, where the body is. A mutated system header is put on `-I` so it is found before the original.
- **Every mutant failing to build.** Mutants are built in batches of 8, the counts of no-builds and same-code builds are kept, and a gate that runs out of mutants says so (`exhausted`).
- **Every mutant unjudged.** This was the P-code cache. A mutant's new instruction words were not in `build/port/pcode_cache.pickle`, so every run of every mutant came back as "no P-code" and the gate had no evidence. `ensure_pcode()` now lifts the missing words before mutants are judged. For example, 0x710007966c went from all mutants unjudged to `behaves` with 8 of 8 rejected.

### Operators

`mutant_edits()` now makes these kinds of mutant, interleaved round-robin so each kind gets a turn early, spread over the body, deduplicated, at most 64:
- constant, skipping `case` labels so no duplicate label is made
- comparison
- whole-operand swaps
- arithmetic and logical operator
- statement: a store or call line becomes empty
- return: the value becomes 0, or its truth is inverted
- condition of `if`, `while` and `for` inverted
- `else`: a braced `else` or an `else if` dropped
- call argument: becomes 0, or trades places with the next

### The bounded cross-check

A proved function is still run through the emulator test as a cross-check. That check is now bounded:
- **Memory:** `--cross-check-memory`, default 12 GB of process memory.
- **Time:** 5 times `--budget`.

The time budget was checked only between runs, so a run that keeps growing never stopped by itself. A watchdog thread now measures the process and stops the check at the bound. When it is stopped, the verdict stays `proved`, because only a proof grants the tier, and the detail begins "cross-check not completed (memory limit ...)" or "(time limit ...)".

A cross-check that finishes and finds a difference is still a contradiction, exactly as before. Tests pin the memory stop, the time stop, a stop that reaches past a broad `except`, a contradiction, and an unchanged finished check.

It applies to one row: **0x710014d9e8**. Under RULES 9 its cross-check finished as inconclusive (a run made more than 4096 accesses). Under RULES 10 it grew past 18 GB in 8 minutes and was killed. Bounded, it stops at the 300 s time limit and the row is `proved`, rules 10, with the same digest and the note in its detail.

### Verdicts, before and after

Every `behaves` row was judged again; the other rows reuse their RULES 10 dry runs.

| | before (main) | after |
|---|---|---|
| proved | 234 | 234 |
| tested | 67 | 67 |
| behaves | 146 | 111 |
| inconclusive | 24 | 49 (58 before the 10 drafted rows were pruned) |
| fail | 0 | 0 (1 before pruning) |

No proved row changed, and no digest changed.

**35 rows fell.** 34 became inconclusive and 1 became fail.

**25 rows go back to `NON_MATCHING(minor)`.** Their marks came from #874, and the old text is restored from before it.
- Too few rejections (a body that makes only 1 to 4 mutants, with 0 or 1 rejected): 0x71000763c0, 0x7100ad1d40, 0x7100b3955c, 0x7100b395fc, 0x7100b39640, 0x7100b39714, 0x7100b4797c, 0x7100b479ec, 0x7100b47a38, 0x7100b47a84, 0x7100b47b2c, 0x7100b47eb8, 0x7100b47f30, 0x7100c45f60, 0x7100d1ee94, 0x7100e46b58, 0x7100e46f70, 0x7100e4eb8c, 0x7100ead774, 0x7100ead8d4.
- A survivor (a mutant that passes, also after the targeted search): 0x710015e1f0 and 0x7100b8deec (a call argument changed), 0x710027a33c, 0x710111f5e0 and 0x71011cde64 (a condition changed).

**10 rows go back to `drafts/`.** Their marks came from draft promotions, so `tools/drafts.py add --remove` moves them, and `--prune` takes their rows out.
- A survivor: 0x71006089ec, 0x7100608ee8 and 0x710115021c (a call argument zeroed), 0x7101068d04 and 0x7101165b50 (a condition changed), 0x71000764d0 and 0x7101105a94 (an arithmetic or logical operation changed), 0x7101230724 (a declaration's initial value changed).
- Too few rejections: 0x710098dd2c (1 of 3).
- **A real difference: 0x7100079de0.** On the inputs found for its mutants, its result's fourth float (in s3) is not the original's. Its draft comment and `drafts/INDEX.csv` note now say so, so it is not promoted unchanged.

Rows that now stand as `behaves` under the small-body exception: 0x7100437038, 0x71004370bc, 0x7100d1b8c4, 0x71011cc65c, 0x71011cca3c, and also 0x71003fa71c. 0x71001d48cc, judged alone, stays `behaves`.

`data/functions/`: 35 statuses go from M to 25 m and 10 U. No function that is `O` on main loses it.

### Cost

- The 146 rows ran as 4 shards, one after another, in about 86 minutes, with about 11 to 27 minutes per shard for 34 to 40 functions under test.
- 0x710014d9e8 alone took 5 minutes 10 seconds with the bound in place; unbounded it ran 8 minutes 11 seconds before it was killed.
- Peak memory: no shard was killed. The only judge that passed the session's 14 GB watch was 0x710014d9e8's unbounded cross-check, at 18 GB.

### Checks

- `check.py --version 2.1.0 --update` exits 0, with no REGRESSION, DUPLICATE or RELOC line. It warns that 257 functions marked minor have no row yet.
- With `--base origin/main`: `policy_check`, `fnlist_check`, `decl_check --strict` and `struct_check` pass.
- `fakematch --unset --strict` passes.
- The tool tests pass: 2,200 tests.
- `gen_commands` makes no change.
