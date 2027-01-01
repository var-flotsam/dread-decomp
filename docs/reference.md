# Project reference

Stable facts about the binary, the tree and the tools: where things are, how to rebuild from scratch, the
decisions in force with their reasons, the detail behind each rule of `CLAUDE.md`, and the known gotchas. Current
state and next steps are in `docs/HANDOFF.md`; older and superseded decisions in `docs/decisions-history.md`.

## Repository map

```
tools/setup.py, verify_dump.py   import + hash-verify a dump into orig/<ver>/; check it against the game's records
tools/nso.py, nso2elf.py         NSO parsing; NSO -> AArch64 ELF
tools/recon/                     Python-only recon: eh_frame bounds, RTTI, Lua tables, build strings, reflection
tools/ghidra/                    PyGhidra headless driver (analyze.py), exporter (export.py), decompile.py (read only)
tools/gen_functions_csv.py       data/functions/main_XX.csv + data/reflection_types.csv
tools/fetch_toolchains.py, fetch_sources.py   upstream LLVM candidates + objdiff; Lua, libc++, dlmalloc sources (hash-pinned)
tools/libcheck_lua.py            Phase 3 evidence (docs/compiler.md; compiler_matrix.py is in git history, #1267)
tools/buildcfg.py, hostenv.py    the one place that defines compiler, flags, include paths; platform details
tools/asmdiff.py                 per-function diff vs the original; relocation targets checked (check_relocs)
tools/trymatch.py                build + diff one source, RELOC lines included
tools/check.py                   build src/, derive O/m/M/W, regressions, duplicates, relocation targets; --update demotes stale verdicts
tools/verify.py                  one-command gate: generators, check --update, progress, policy, decl_check (info)
tools/progress.py                whole-binary progress: done, the headline, read and right, U left; --status, --quality, --subsystems, --slice boot
tools/gen_commands.py            docs/commands.md, every tool's usage (local; the file is gitignored)
tools/dashboard_export.py        daily record, subsystems and port rows as CSVs for the private dashboard (build/dashboard/)
tools/status_card.py             README's status card (docs/status.svg) from tracked files; --write, --check, --summary (PR job summary)
tools/callgraph.py, hubs.py      direct-call graph (Ghidra export); hubs by unmatched callers, --ready, --callers (listings)
tools/decl_check.py              fn_/g_unk_ declarations: conflicting signatures fail (--base, --conflicts --base); copies are reported
tools/struct_check.py            struct/class/union names defined in several files, same text or different; --list, --name, --base
tools/struct_migrate.py          move a type's identical copies into one header; a source keeps the edit only if its code is unchanged
tools/equiv_test.py              tier 2: proves a registers-or-order non-match (walk, symbolic), else tests it; data/equivalence.csv
tools/equiv_audit.py             judges again every claim row a pull request adds or changes (no cap), and fails a worse verdict
tools/ref_check.py               wrong addresses in non-matching functions: what each calls and refers to, against the original
tools/permute.py                 cheap permuter: reorders a registers-only near-match's source until it matches; --write
tools/drafts.py                  drafts/ (a row each in drafts/index/<address>.csv): add, grade, promote; index writes build/drafts/INDEX.csv
tools/drafts_regrade.py, nearcopy.py   held drafts that would land now; exact copies of matched functions (--land)
tools/sample_review.py           the week's seeded sample of newly decompiled functions to read (docs/maintaining.md)
tools/baseline.py                trymatch output snapshot, compare and restore for a file set (headers expand to includers)
tools/hub_migrate.py             mechanical canonical-header migration on top of baseline.py; LEFT lines list what it left
tools/rename.py                  give a function a readable name: data/names.csv, data/functions/, every hand-written use; --check (CI)
tools/name_uses.py               what may lean on a corrected member name or note, in the naming tables, headers and sources
tools/refl_families.py, family_read.py   reflection sub-families and their keys; sampled reads: draw, record, check, status
tools/tu_map.py                  translation-unit map from .init_array + reflection groups -> data/tu_map.csv; --function
tools/vtables.py                 function-pointer tables and their slot families -> build/vtables/<ver>/slots.csv; --function (siblings), --family
tools/tu_status.py               status per translation unit (matched, done, partial, untouched) -> data/tu_status.csv; --list, --unit, --summary (PR job summary)
tools/objdiff_gen.py             objdiff targets + objdiff.json (gitignored) for every src/ unit
tools/sigmatch.py                names vendored-library functions in main -> data/library_symbols.csv
tools/gen_reflection.py, refl_attrs.py, gen_types.py, gen_statics.py, gen_clones.py, gen_tables.py, gen_lift.py
                                 generators; regenerate, never hand-edit their output
tools/policy_check.py, hooks/    content rules (CI, pre-commit and pre-push); the agents' denied commands are rules in .claude/settings.json (#1270)
tools/merge_ready.py, merge_main.py, train.py   the merge decision; main merged into a branch locally, the main checkout fast-forwarded; trains
tools/batch/                     lean/: the batch kit (COORDINATOR.md, worker.md; runs in place); tips.md; README.md
.github/                         CI: policy (content, declaration conflicts, layouts ...), compile + tool tests (hosted); check-local.yml (self-hosted check.py: "Known issues")
src/compiler_id/, flag_id/, atk_id/   Phase 3 samples (frozen)
src/reflection/, reflection_types/, reflection_statics/, clones/, lifted/, tables/   GENERATED
src/base/                        hand-written engine code: string ids, pool, CRC64, allocator, reflected functions
src/game/<unit>/, src/base/...    hand-written files moved by unit from the address slices (tools/unit_move.py, 2026-10-28)
src/game_*/                      the address-slice files whose unit is not known yet, and their shared local headers (no new ones)
src/lua/                         game-side Lua changes (luaB_print)
include/types.h                  u8..f64 without a standard library
include/base/                    engine headers: reflection (CClass.h, UnkReflCast.h ...), containers, string ids, clone templates
include/base/reflection/UnkClassGetters.h   GENERATED by tools/gen_class_getters.py (from data/functions/, no game data): every class getter
include/reflected/               GENERATED by tools/gen_classes.py: reflected classes' declarations (see "Key facts")
include/game/                    game headers shared by several files (UnkActor, UnkGameManager, transforms, TU init, graphics state ...)
tools/gen_class_getters.py, tools/port_sweep.py   class-getter header generator; host compile sweep of src/ for the port
tools/one_definition.py          one linker name, one body, one type: src/ at -O0 for x86-64 Linux, IR and objects read back (CI)
tools/source_debt.py             placeholder types, fn_<addr> files and address-named directories in src/, include/, drafts/; --base --enforce: narrow gate (CI)
drafts/                          functions that neither match nor are verified; one index row a file under drafts/index/; not built or counted
port/                            the PC port layer: CMake project, runtime stubs (see docs/PORT_PLAN.md)
lib/lua/, lib/dlmalloc/, lib/libcxx/   vendored upstream code with READMEs; lib/nnsdk, lib/musl submodules (headers only)
data/                            metadata only, never code bytes: functions/ CSVs, names.csv, reflection_types.csv, reflection_fields.csv, tu_map.csv, tu_status.csv, equivalence.csv, data_map.csv, library_symbols.csv, hashes, pins
docs/                            this page, decisions-history.md, HANDOFF.md, PORT_PLAN.md, JOURNAL.md (older parts: JOURNAL_through_2026-11-22.md, JOURNAL_through_2026-11-24.md, JOURNAL_through_2026-12-02.md, JOURNAL_through_2026-12-04.md, JOURNAL_through_2026-12-07.md), recon.md, compiler.md, references.md, maintaining.md; systems/ (what the code proves about the systems that mods build on, one page each); commands.md (local, gitignored)
```

## Rebuilding everything from scratch (Windows)

Not in git, and must exist locally: the dump (Eden: `%APPDATA%\eden\dump\010093801237C000\`),
Ghidra 12.1.4 at `%LOCALAPPDATA%\Programs\`, JDK 21, LLVM 23 at `C:\Program Files\LLVM`, 7-Zip.
Downloaded toolchains and sources go to `%LOCALAPPDATA%\dread-decomp\`.

```sh
git config core.hooksPath tools/hooks
git config merge.table.name "keyed table merge"
git config merge.table.driver "<main checkout>/.venv/Scripts/python.exe tools/table_merge.py %O %A %B %P"   # row-by-row merge of the keyed data tables (.gitattributes); tools/merge_main.py uses it to merge main into a branch; an absolute path with forward slashes, since worktrees have no .venv
py -3.12 -m venv .venv
.venv/Scripts/python -m pip install lz4 mercury-engine-data-structures capstone==5.0.7 pyelftools
.venv/Scripts/python -m pip install --no-index --find-links "%LOCALAPPDATA%/Programs/ghidra_12.1.4_PUBLIC/Ghidra/Features/PyGhidra/pypkg/dist" pyghidra==3.1.0
.venv/Scripts/python tools/gen_commands.py                         # docs/commands.md, every tool's usage (gitignored)
.venv/Scripts/python tools/setup.py --version 2.1.0 --exefs <dump>/exefs --romfs <dump>/romfs
.venv/Scripts/python tools/verify_dump.py --version 2.1.0
.venv/Scripts/python tools/nso2elf.py orig/2.1.0/exefs/main orig/2.1.0/main.elf
.venv/Scripts/python tools/recon/run.py --version 2.1.0
.venv/Scripts/python tools/ghidra/analyze.py --version 2.1.0      # ~8 min, 16 GB heap
.venv/Scripts/python tools/gen_functions_csv.py --version 2.1.0
.venv/Scripts/python tools/fetch_toolchains.py                     # ~1.5 GB of LLVM releases + objdiff
.venv/Scripts/python tools/fetch_sources.py                        # Lua 5.1.x, libc++ 9.0.1 headers, dlmalloc
git submodule update --init                                       # lib/nnsdk, lib/musl
.venv/Scripts/python tools/sigmatch.py --version 2.1.0             # then rerun gen_functions_csv.py
.venv/Scripts/python tools/gen_reflection.py --version 2.1.0
.venv/Scripts/python tools/gen_types.py --version 2.1.0            # ~20 s
.venv/Scripts/python tools/gen_statics.py --version 2.1.0          # ~6 min
.venv/Scripts/python tools/gen_clones.py --version 2.1.0           # ~10 s
.venv/Scripts/python tools/gen_tables.py --version 2.1.0           # ~5 s
.venv/Scripts/python tools/gen_lift.py --version 2.1.0             # ~80 min; run after the other generators
.venv/Scripts/python tools/tu_map.py --version 2.1.0               # data/tu_map.csv, ~10 s
.venv/Scripts/python tools/gen_class_getters.py                    # include/base/reflection/UnkClassGetters.h, instant
.venv/Scripts/python tools/check.py --version 2.1.0 --update       # ~2 min, parallel
.venv/Scripts/python tools/objdiff_gen.py --version 2.1.0          # then open the repo in objdiff
.venv/Scripts/python tools/progress.py
```

The tools also run on Linux: `tools/fetch_toolchains.py 9.0.1` fetches the official x86_64 tarball
into `~/.cache/dread-decomp` (results identical to Windows; the hosted build job uses it), with
`.venv/bin/python` in place of `.venv/Scripts/python`.

### macOS (Apple Silicon, untested on hardware)

Clang 9.0.1 has no arm64 macOS build; the x86_64 build runs under Rosetta 2. Before relying on it,
`tools/check.py --version 2.1.0` must reproduce the PC's `O` count.

1. Install Xcode command line tools (`xcode-select --install`), Python 3.12
   (`brew install python@3.12`) and Rosetta 2 (`softwareupdate --install-rosetta --agree-to-license`).
2. Clone, `git config core.hooksPath tools/hooks`, `python3.12 -m venv .venv`, and install the
   packages above with `.venv/bin/python -m pip install ...`.
3. Keep the dump in a folder outside the repository (for example `~/dread-dump/` with `exefs/` and
   `romfs/`), then run `tools/setup.py`, `tools/verify_dump.py`, `tools/nso2elf.py`,
   `tools/fetch_toolchains.py` (into `~/Library/Caches/dread-decomp`), `tools/fetch_sources.py` and
   `tools/recon/run.py` as above.
4. If `git status` shows `data/toolchains.json` or `data/sources.json` changed, a download hash
   differs: stop and tell the owner.

## Key facts

- **Target:** version 2.1.0 (update v327680); `main` NSO build ID `646761F643AFEBB379EDD5E6A5151AF2CEF93DC1`;
  title ID `010093801237C000`. Project compiler: upstream Clang 9.0.1 with the flags in `tools/buildcfg.py`
  (`docs/compiler.md`).
- **Phases:** 1 to 3 (dump, recon, compiler) are done. Phase 4, a clean, readable tree that runs on PC by
  Route B, is in progress: `docs/HANDOFF.md`; its port half is `docs/PORT_PLAN.md`.
- **Modules:** `main` (game, 19.1 MB of code), `sdk` (NintendoSDK 11.4.3, NVN, libz), `subsdk0`
  (`nn::movie`), `rtld`. `main` imports 526 SDK symbols; by namespace: 152 libc, 149 `nn::audio`,
  55 `nn::os`, 37 libc++, 34 `nn::hid`, 26 `nn::nfp`, 22 `nn::fs`, 13 `nn::oe`, the rest small.
  NVN is reached through `nvnBootstrapLoader` and a function-pointer table.
- **Statically linked into `main`:** `nn::atk` (~1,900 functions from 0x71012046c0 to the end of
  `.text`, status `L`), **Lua 5.1.4** with `float` numbers built as C++ (0x71010a0880–0x71010bee20),
  dlmalloc 2.8.4 mspaces (0x71000815b0–0x7100082c38), about 1 KB of Dear ImGui.
- **Game code:** no RTTI, no C++ exceptions, unwind tables everywhere, PIC with GOT access to
  vtables and globals, no compiler-introduced SIMD. The linker folds identical bodies.
- **Translation units:** `.init_array` holds 2,760 static initialisers in address order, one per
  TU with dynamic initialisation, each emitted last in its TU. The reflection boilerplate (attribute
  helper, then the class getter) opens a TU. `data/tu_map.csv` has the resulting 2,773 units.
- **Mercury reflection** is the main naming source: every reflected type `T` has a guarded getter
  (`T::refl_GetClass`) and a descriptor constructor (`T::refl_InitClass`) storing `sizeof(T)` at
  `+0x18`. Layout in `include/base/reflection/CClass.h`. The getter's x3/x4 functions add class
  attributes and register member fields (`fn_7100096524`); an attribute is `attrs->Add<T>(KEY(), value)`.
  `UnkReflName` is `base::global::CStrId`. One string-id class, `CStrId` on `StrIdBase`, with two move
  forms (`operator=(CStrId&&)` and `ReleaseAndTake`; `UnkStrId` was removed in #956). `CRntVector<T>` (0x28 bytes) is the engine's
  growable array. Details and matching facts: `docs/JOURNAL.md` ("Key facts" of earlier sessions
  are kept there verbatim).
- **A reflected class has one declaration**, generated: `tools/gen_classes.py` writes
  `include/reflected/<Class>.h` from the reflection tables and merges two tracked tables, so what
  hand-written code learns about the class goes into data, never into a second `Unk...` view.
  `data/class_members.csv` holds the members the reflection lacks (placeholder `field_0x..` names until
  a real one is known; a row at a reflected member gives only its default initializer) and
  `data/class_methods.csv` the virtual table's address, constructors and destructors (with `// fn_`
  naming the original, or `default` for one the original inlines), other methods (declared plainly,
  no address: their names go through `tools/rename.py`) and new virtual slots. Each row names its
  evidence (`source`). A member type the generator does not yet spell (a pointer to a class with no header,
  a template instance) is a row in `data/class_member_types.csv` (`spelling,size,align,declaration,note`),
  not an edit of `gen_classes.py`; a family's sampled read goes stale only where the generated text it judged
  changes, whichever made the change (decision 8). An overlap, a misfit or a malformed or duplicate row is a generator error. The
  generator picks every class whose layout it can write and whose reflection source converts;
  `data/class_scope.csv` limits that while the family is brought over (`*` lifts the limit). A
  declared class's getter is its static `T::refl_GetClass`, which `UnkClassGetters.h` no longer
  names. A real constructor makes the compiler emit the implicit destructors of the classes it
  builds as weak functions that map to no address; they are not counted.
- **Memory:** 1.82 GB `.bss`; the engine reserves its memory statically. **Codename:** "cazadora".
- **Game data in RomFS:** 5,754 `.bctex` textures, 478 `.bshdat` shader packages (671 programs,
  each a vertex and a fragment stage whose debug section carries its GLSL source; parsed and
  extracted by `tools/bshdat.py`, compiled with glslang, `docs/PORT_PLAN.md`), 1,276
  `.bfstm` audio streams, 101 WebM videos, 72 `.pkg` packs; parsing in mercury-engine-data-structures.

## Decisions made (and why)

The decisions in force on 2026-12-15, with the owner's words where they were given; a part marked as the
coordinator's is not the owner's. "Decision N" and "2.N" name the owner's answers of 2026-12-15 to the friction
audit (decisions 1 to 8, and 9 accepting its sections 2.9 to 2.14); "package N" names one of the audit's fix
packages. The audit and the owner's answers are not in the repository: each row below states what its decision
says, and the pull requests that carried the decisions out (#1266 to #1277) cite them by these numbers. Every
row as it stood before that day, superseded or condensed here, is kept unchanged in `docs/decisions-history.md`: a
pointer to a row whose title is not below is to that file.

| Decision | Reason |
|---|---|
| Upstream Clang **9.0.1** with the flags in `tools/buildcfg.py` | Each flag is backed by a fingerprint and matching results (`docs/compiler.md`); the SDK compiler is off-limits |
| **Status codes, the function list and `L`** (2026-10-24; zeldaret/botw's codes) | `O m M W U L`, derived by `tools/check.py` from `src/`: no hand-edited outputs, `O` regressions fail the check, `L` is never overwritten. `L` marks `nn::atk`, the SDK, the runtime, Lua's standard library and dlmalloc: library code isn't game progress. The list is split per MiB (the 1 MB pre-commit limit; parallel streams) and regenerated, never hand-merged; its addresses, sizes and `L` flags change only with a generator change ("Known issues") |
| **A match includes its relocation targets, and no pull request loses one** (2026-10-24; owner, 2026-11-16) | `asmdiff` masks relocated fields, so a function was `O` with the wrong pool or callee; two such slips were found by hand, so `check.py` verifies targets ("Known issues", "Relocation check limits"). #482, committed from a stale tree, reverted a match and `check.py` passed, because it compares a branch with its own statuses: `tools/lost_matches.py` (policy job) fails a pull request whose merge leaves a function that is `O` on the base not `O`. An intended demotion is a row the same pull request adds to `data/demotions.csv` |
| **Vendored and referenced code** (approved, 2026-10-22 to 10-24) | Lua, dlmalloc and one libc++ `__sort` from upstream source: open source, identified by diffing. `nn::` declarations from open-ead/nnsdk as a submodule: community headers with no license, referenced, never copied, and the port must not depend on them without asking. objdiff per `src/` unit with synthesized targets: no byte-identical relink is possible on Switch |
| **`nn::atk` is decompiled, as its own library** (owner, 2026-11-11; replaces "stays undecompiled") | The goal is no translation layer, so a lift could never be the end state, and a replacement player could only be tuned by ear where a decompiled library is checked byte for byte; the MusyX precedent (`docs/references.md`). The port writes `nn::audio` (149 imports) over a PC mixer. Its functions keep `L` and get their own progress line; that line, a home for its sources and names for its unnamed functions are not done yet |
| **Tool output counts on the same tests; generated code is regenerated, never edited** (owner, 2026-11-17: "Work written by a tool counts as 'hand written.' The goal is to translate the code to a readable format."; 2026-10-24) | A function counts when its bytes are proven and its text reads as source, whoever or whatever wrote it, so a generator is finished by making its output readable, not by retyping it. Generated families are thousands of instances of one template, byte-identical by construction, so their output is regenerated and a `RELOC` line in it is a generator regression. Class getters are declared once, in the generated `UnkClassGetters.h` (243 hand files had declared them locally as `void*`) |
| **Route B: one program now, lifts as scaffolding; Vulkan first** (owner, 2026-10-24, 2026-10-26, 2026-11-05, 2026-11-12) | `docs/PORT_PLAN.md`. The port lives in `port/` on `main`; lifted code is a bridge that matching replaces, generated and untracked (`build/port/lifted/`), never counted, and shrinks to zero: no translation layer in the product, unlike the static recompilation "Metroid Dread Recomp". NVN maps onto Vulkan; the shaders compile to SPIR-V at build time from the user's dump, and the output stays local |
| **The port waits for the owner's word, then runs with a cap** (owner, 2026-12-21; the cap 2026-12-15, decision 1; replaces the hold of 2026-11-17 until 95% of the code matched, and the 95/85 gate of 2026-11-19) | The port resumes when the owner says so: at most one port session at a time, using 10 to 15% of the weekly allowance; decompilation keeps priority until it nears a dead end. Why (the audit, 2.1): the port reached gameplay on lifted code on 2026-11-09, eight days before the hold; `docs/PORT_PLAN.md` rated "finish matching, then port" at over a year, and at the four weeks' rate before the audit 85% done comes around March 2027. Until the owner does, the hold applies: no port work (`port/`, the lifter, boot runs, graphics, Windows) and no work chosen because the port needs it. The port-only review item P1 (`docs/reviews/2026-12-01/followups.md`) waits with the port. Byte matching stays the decompilation's "done" |
| **Matching first; tools frozen; a new gate starts on `main`** (owner, 2026-12-15, decision 3; the CI cuts of 2026-12-14, the owner delegating and the coordinator choosing) | A matching batch runs whenever the coordinator is free and is pushed as soon as it lands; the fix-first hold is gone. Tool work is frozen except fixes for an L, C or D failure (game data in git; wrong bytes counted or a match lost; data loss or corrupted shared state), fixes that unblock landing, and tool work that could yield new matches; the audit's own simplifications counted as such fixes. Why: from 2026-12-09 to 12-13 no batch ran, and 31 of the last 40 pull requests were tool or process work. A new gate runs on a push to `main`, nightly and by hand, with no review round, and gets a per-pull-request slot only after it catches something there; a failure there opens or updates the issue "CI failure on main" (`docs/maintaining.md`, "Gate admission"). The required checks stay `policy`, `compile` and `check`: no lost match, the content policy, the compile |
| **The batch pool and its pacing** (owner, 2026-12-15, decision 2; replaces the ready pool, the 400-byte shape and the $5-per-KB stop line of 2026-12-03 to 12-05) | Any `U` function may enter a batch without a go-ahead, of any unit. Since 2026-12-24 (owner) the biggest functions and the boot path come first (`prepare.py --addrs FILE --order given`), with no fixed limit of tries on any function across rounds (a job's own budget stays); a retry needs something new to go on, and when a round lands fewer than one in ten, the owner is asked before the next. That replaces the ranking by similarity and the slices of large functions. Readiness did not predict a match: over 1,576 attempts functions not ready matched 24.4% and ready ones 13.5%. Spending is paced by `/usage`, the weekly allowance; `coord.py wave` prints dollars per matched KB beside a reference line and never stops (#1269). Workers are Sonnet or Opus, never Fable (owner, 2026-12-02: "not Fable"); the coordinator is Opus (2026-12-04); no Claude API batch tools in December 2026 (owner, 2026-12-04), and `match_batch.py` and its kin are frozen (#1267) |
| **The coordinator decides the ask-the-owner checkpoints** (owner, 2026-12-15, decision 9, 2.9) | The coordinator decides, and reports each in the pull request: the admission line (0.35 by default), the stop line, re-judged rows over 480 s, carry predicates for a rules rise, a regeneration that hits a static with a registered destructor, the batch shape, and the merge of a sweeping pull request. The owner keeps L and S (game data; machine security), new relocation classes, and the review of pull requests that touch `.claude/settings.json` or `tools/hooks/`: the main checkout's settings go live the moment it is fast-forwarded, which `merge.sh` does right after a merge, so such a pull request is not merged until the owner has reviewed it (neither `merge.sh` nor `tools/merge_ready.py` checks for these paths). Why: unattended runs waited on the owner (#1260 waited 1,012 minutes from green to merge) |
| **Merging without the up-to-date rule** (owner, 2026-12-15, decision 4: "require branches to be up to date" is off, after #1277; owner, 2026-11-11, who merges) | The coordinator merges on green checks with `.claude/skills/dread-merge/merge.sh`, one pull request at a time: `policy`, `compile` and `check` green on the current head (or a skip `tools/merge_ready.py` counts) and `CLEAN`, then `gh pr merge --merge --match-head-commit`. A `claude/*` branch that is behind or conflicted gets `main` merged in locally with the table driver (`tools/merge_main.py update`), and the main checkout is fast-forwarded when safe. A pull request that touches `.claude/settings.json` or `tools/hooks/` waits for the owner's review first (row above). Never `--admin`, which also skips the required checks. The drafts index is one file a row (`drafts/index/`), so independent pull requests no longer conflict. A red check on `main` is fixed or reverted before the next merge. Why: catch-up merges took 32% of the pull-request check minutes of 2026-12-01 to 12-15 and caught no conflict in 172. Up to 15 ready pull requests may land as one train with one run of the checks (`tools/train.py`; owner, 2026-12-14) |
| **Steer by done; three figures; names beside the headline** (owner, 2026-12-15, decision 9, 2.10; 2026-11-23, approving the headline; 2026-11-23: "Inferred names can count as their own tier") | Work is steered by done (`O`, and `m` with a `proved` verdict). `tools/progress.py` prints done, the headline, how much of it has no placeholder, "read and right" and `U` left (#1276). The headline is matched, clean code (its name since 2026-12-24): a function that byte-matches, has no steering form, and is hand-written or a generated class description (`reflection-declared`, which needed a sampled read until 2026-12-28; a member spelled `field_0x<offset>` is fine in both, since it says its name is unknown). Other generated code counts only by a sampled read. Readability is read at milestones, not as a gate on progress; names are proven as the code around them is finished, never in a pass of their own (owner, 2026-12-28; `rename.py --check` stays). Names are a second figure, sourced and inferred apart, strict (no placeholder anywhere) and loose (the function's own name, class and members real) apart; *complete* is defined in "The rules explained". Why: the headline swung on tool changes alone (22.63% to 18.18% on 2026-12-01, 26.75% to 19.73% on 2026-12-10). Without inferred names the named figure has a ceiling far below 100%: the binary has no symbols. "Read and right" (owner, 2026-12-24) is code whose names and comments someone other than its writer read against the original and found right; the headline doesn't look at them in hand-written code. It is not counted until a record says which functions were read |
| **A family's sampled read stands until its text or membership changes** (owner, 2026-12-15, decision 8, with 2.14's reach; 2026-11-29: "Split the reflection family for the read."; 2026-12-11, three reader rules) | `tools/refl_families.py` puts each function of `src/reflection/` in one sub-family by a rule on the generated text, and keys each sub-family on its members' addresses, names, files and the text a reader judges: the function's own text and what is in its reach one level deep (its class's and its bases' blocks; the declarations, bodies and macros its text names), comments included, the coverage the owner set on 2026-12-11. One read per key (`tools/family_read.py draw`, `record`, `check`, `status`), of 20 random functions drawn with the seed `derive_seed` takes from the family and its key, so a key has one sample whoever draws it (the policy job's `family_read.py check` holds the rows to it); a pass of 20, or of a smaller family whole, counts; any failure of the key holds until the key changes. Reads from before keys are history. Readable in a read: a type-erased callback slot, a null `T*` used only to deduce a template type, and placeholders outside the function's reach. `reflection-untyped-pointee` never counts by a read of its own (the coordinator, 2026-12-14). A registration with a placeholder in reach is `reflection-open`, like any other declared class's function, so `reflection-functions` holds the 127 clean registrations and not the 54 with gaps (owner, 2026-12-23: "Review the 127"). Replaces pooled reads per generator release (2026-12-09, 12-10), the cause rule (2026-12-12) and `tools/read_hash.py`'s side files (2026-12-11, 12-13): all removed by #1276 |
| **Readability of generated and lifted code** (owner, 2026-12-15, decision 9, 2.14; owner, 2026-12-07; replaces the hub-first work order and "Generators in maintenance" of 2026-10-24) | A generated function is judged by its own text and its own class's declaration, one level deep, bases included (`refl_families.DEPTH` 1; the reader's brief, `.claude/agents/family-reader.md`). For `src/lifted/` the owner's words of 2026-12-07 stand: "Lifted code as it stands is a blocker to the headline-complete figure, and may unblock remaining undecompiled functions. We should fix what we can there so long as it is cheaper and faster than our other processes." and, of the narrow `gen_lift` skip-set fix, "Yes to the [narrow] fix. Proceed with lifter maintenance." Since 2026-12-21 (owner) generated and lifted code is brought to readable form as fast as possible, beside matching and not after it; that replaces the coordinator's earlier application (after-matching work, no readable lifter mode). Still the coordinator's application: honest forms only, and a form that belongs to another generator is emitted by that generator |
| **Documented unknowns and recorded pointees** (owner, 2026-12-05: "yes to the documented unknown tier"; 2026-12-11) | Some real members have no evidence of meaning anywhere in the binary, so no honest name exists. Such a member keeps its neutral name (`field_0x..`, `unk_0x..`, `vf_0x..`, `vf_<n>`), a "Documented unknown" comment directly above it and a row in `data/documented_unknowns.csv` (kind `name`); it is not a placeholder in the read or in the strict and loose name figures (item (al), 2026-12-11), and is reported as its own figure. A row is a data member or a virtual slot of a class, never a function's own name, a type or a `pad_` array; the pull request that adds it records a whole-binary search for readers and writers (`decided_by`, `#<number>`), and it is deleted when a source for a name turns up. A derived class's `override` of a listed slot is covered by the base's row through single bases. A `void*` member whose pointee's class neither a source nor its use shows is a row of kind `pointee`, noted "Pointee's class not known yet" directly above it: it names nothing and keeps the member from counting as untyped. `tools/documented_unknowns.py --check` checks the rows. A use through a variable is tied only in a file the row's `uses` column lists (a person checked the variable's type there); since #1274 (the audit's package 14) a use in any other file is simply not tied, the name staying a placeholder there, and fails nothing, and `--uses` lists those uses and listed files that no longer have one |
| **One string-id class: `UnkStrId` is removed** (owner, 2026-12-05: "Merge #956, and yes to the documented unknown tier") | One `base::global::CStrId` with two move forms reproduces every match that once needed a second class: `operator=(CStrId&&)` releases and then takes, and `ReleaseAndTake` releases, leaves the id empty and then takes. Every former `UnkStrId` site calls `ReleaseAndTake`; there is no alias. The full row is in `docs/decisions-history.md` |
| **Only a proof grants tier 2** (owner, 2026-12-01, yes to "only proofs grant verified equivalent"; 2026-12-09, R2-21 and R2-18) | Seven adversarial review rounds (#830 to #854) broke the emulator test in each of the first three; both static proofs held. So tier 2 is a `proved` verdict of `tools/equiv_test.py`, the register-renaming walk or the symbolic proof, each cross-checked by the emulator test, which a proof never overrides; an emulator pass alone is `tested`, tier 3. A pair is not `proved` under an estimate of what a callee reads: call registers are compared by an upper bound (`Facts.bound`). The proof alone grants `proved`; a cross-check that ran out of time or memory leaves it standing, listed apart (`crosscheck`). The proofs' assumptions are in the modules' docstrings. Tier 2 counts as done because the permuter, not model attempts, turns such a difference into a match |
| **`equiv_test.py` keeps checking the result register of a void function** (owner, 2026-12-11, item (s) decided no, agreeing to the coordinator's recommendation) | A row inconclusive on x0 is a to-do list for the "not really void" check against the function's callers, one function at a time. Item (al) of the same answer: the documented-unknown tier applies to the strict and loose name figures, and the coordinator's calls in `docs/reviews/2026-12-01/items/al.md` stand |
| **The proof and tier-3 machinery is frozen** (owner, 2026-12-15, decision 7) | No new provers, no rule rises and no promotion rounds, unless a counted row is shown wrong. #1170's gaps are accepted, not fixed, and recorded in `tools/equiv_test.py`'s docstring ("Accepted gaps", #1275): result registers compared by estimate, self-recursive calls, bound-only mutants; #1183 is parked. Tier 3 keeps its figures, none of them done: *tested*; *oracle-verified* (the port's P-code oracle accepts the text; owner, 2026-11-17: an oracle pass is not done, and a readable draft that passes replaces its lift in the port and still owes a match); *functional* (`equiv_test.py --any-kind` says `behaves`, marked `// NON_MATCHING(functional)`; owner, 2026-11-19 and 2026-12-02). The rules already made stand as they are: two rejected mutants for a small body that calls no helper of its own file (R2-17), a mutant that changes only a local static's initial value is not counted rejected (2026-12-14), a rules rise carries rows unjudged only by a predicate written for it (2026-12-10; now the coordinator's call, 2.9), a branch no input can take counts as covered only with a recorded proof (`data/unflippable_branches.csv`, two provers; 2026-12-12, 12-13). Since #1275 `unflippable.py --check` and `check.py`'s lines on a `NON_MATCHING(functional)` mark without a current `behaves` row, or such a row without the mark (`EQUIV-STALE`), are reports, not gates: tier 3 counts in no done figure |
| **Every claim row a pull request adds or changes is re-judged, with no cap; no nightly or full re-judge** (owner, 2026-12-15, decision 6; replaces "off" of 2026-12-03, "pull requests only" of 2026-12-09 and the full re-judge of an earlier head of 2026-12-12/13) | `tools/equiv_audit.py pr-rows` judges every `proved`, `tested` or `behaves` row a pull request adds or changes, with no cap, and 4 unchanged rows besides when it changes a proof tool; `SELF_HOSTED_EQUIV_PR` stays `true`. Since #1275 the 12-row cap, the label `equiv-full-rejudge-read`, the full re-judge of a head or an earlier head and the nightly rotation are gone; `SELF_HOSTED_EQUIV_NIGHTLY` and the label are no longer read. A row still timed out after its second pass does not land. A row's digest covers the function's bytes and every read-only range of our object its relocations reach (format "a2", 2026-12-03). A claim whose code changed since it was judged prints `EQUIV-DEMOTE`, and `check.py --update` rewrites it `stale`, which counts in no figure; the self-hosted check fails a branch that does not commit that. Still failures (`EQUIV`): a row that says `pass`, and a claim whose digest is of an older format (`equiv_test.py --restamp --write`). The verdict-run records of issue #1171 (`data/verdict_runs.csv`, `tools/verdict_runs.py`) are deleted (#1275, the audit's package 13, the coordinator's) |
| **Relocation ceilings: what `check.py` verifies and the standing classes** (owner, 2026-12-04: "Yes to pilot and narrow ceiling"; 2026-12-08; 2026-12-10; 2026-12-11; 2026-12-15: "I approve the class") | `check.py` verifies a function's own jump tables and switch value tables; inline-helper statics and guards that two matching functions name at one address no other symbol has; a function's own local statics; statics registered for destruction whose registration it traces (`with_registrations`, 2026-12-10: such statics are verified, not a class); and calls to template instances whose definitions map to one address (`with_instances`, 2026-12-11: no class). A branch whose matched functions name a function-local static commits `data/inline_statics.csv` and `data/reloc_ceiling.csv` as `--update` derives them. What it cannot verify stays unchecked under a per-function ceiling. Only the coordinator raises one (`check.py --update --raise-reloc-ceiling`), never a worker, and only within the classes `data/reloc_classes.csv` approves: `inline-static`, `own-table` (each entry compared with the original's: the same count, the same relative targets, every entry inside the function), `own-static` (writable data, no other symbol or named global there, each guard paired with its static), and `inline-static-dtor` (an inline helper's static or guard in a function that registers a destructor `check.py` cannot verify; #1279). `template-call`, `destructor` and `other` are not approved; a new class is the owner's. Detail: "Known issues", "Relocation check limits" |
| **A byte match that needs a steering form lands as `O`, marked** (owner, 2026-12-15, decision 9, 2.12; #1273) | A steering form (an empty barrier, a union around a member, an inlining attribute, a `goto` with no comment) only forces the compiler's output. When nothing else reproduces the bytes the function lands as `O`, and every function that needs the form, wherever the form sits, carries `// CLEANUP(steering): <the form>: <what it reproduces>` in the comments directly above its definition. `tools/progress.py` counts it outside the clean headline; `tools/fakematch.py --cleanup` lists every hand-written function with a form or padding, marked or not, in `src/` and `include/`. Padding statics (the `unk_statics_*` statics and `refl_UnkStaticsUse_*` function `tools/gen_reflection.py` writes) may stand in a hand-written file for a unit's missing statics, only in that form and those names, each function of the file then carrying the mark. Replaces committing such a function readable, as tier 2 (2026-11-13). Open for the owner: whether a `goto` with its comment counts as a steering form |
| **Declarations: a conflict fails, a copy is reported** (owner, 2026-12-15, decision 5, "split"; 2026-10-24 to 11-13) | The port links one program, and per-file declarations (382 conflicting signatures once) can never link. `tools/decl_check.py --conflicts --base` (the policy job; plain `--base` the same) fails what a pull request newly declares with other types than elsewhere, symbol by symbol: a symbol's new signature, a declaration of a symbol `include/` declares with types other than the header's, a definition newly called or typed differently from a declaration in another file. An identical copy is reported, never failed; `--strict` names every symbol on a line and fails on nothing more (#1274). `tools/struct_check.py --base` still fails a type name that gains a second, different definition. `hub_migrate.py`'s `LEFT` files are a note in a batch's body, not a stop (#1273). `tools/one_definition.py` lets a unit join a known row of `data/one_definition_known.csv` (#1274) |
| **Source debt is blocked narrowly** (owner, "Block narrowly", posted on #1239 on 2026-12-13 and confirmed on 2026-12-14; R2-13 of #1169) | A strict ratchet would have failed 38 of the 120 merges of 2026-12-07 to 12-13, nearly all match batches. `tools/source_debt.py --base --enforce` (the policy job; the batch kit's `finish` leaves it to CI since #1269) counts placeholder type definitions, `fn_<addr>` files and address-named directories in `src/`, `include/` and `drafts/` against the merge base, and fails only a new address-named file or directory in hand-written code, or new placeholder types in a pull request that newly matches or verifies nothing; a matching pull request is never failed for them, only warned when its placeholders per new match exceed twice the trailing figure. The full row: `docs/decisions-history.md` |
| **Drafts hold new non-matches; `NON_MATCHING(major)` is a relabel** (owner, 2026-11-13; 2026-12-15, the audit's package 15, the coordinator's) | A non-match in `src/` claimed behaviour nobody checked: the machine test's first run found four real bugs in functions marked minor by hand. A new non-match goes to `drafts/` (`tools/drafts.py add`); only a `proved` registers-only difference stays in `src/`, as minor. `// NON_MATCHING(major)` is only an in-place relabel of a function already in `src/` (a minor whose proof fails, say), made without asking the owner. The non-matching functions already in `src/` stay |
| **The parked lines and the minors' last mile** (owner, 2026-12-15, decision 9, 2.11; 2026-12-04, 12-05) | The `M` last mile is open: `prepare.py --from-src` takes status-`M` functions outside the generated directories, in a file whose other functions all match, no two in one file, the pilot's 16 unrun jobs (#913) first (#1273). It was parked on 2026-12-04 at the pilot's stop line (1 model match in 24 jobs). The minors stay parked: the clue recipes (#934, #935, #938, #939) worked the band of 1 to 4 differing instructions; the 5-to-9 band was then triaged (#946, 8 matched of 47; #947, 6 of 55), the 10-to-14 band in full and 6 of the 15-to-19 band's 24 (#953, 5 matched in all), and the recipes gave 0 of 31 further (#957); 18 of the 15-to-19 band are untried. Their last mile stops at 3 attempts a function or 15 tries in a row without a match (#935). `--minors`, which never takes a proved minor, is the owner's call. Large functions (4 KB and more) were parked as model work after the probe (#924: none of four for $34); that parking ended with decision 2 (2026-12-15), and they now come first ("The batch pool and its pacing"). Bounded any-kind sweeps are not run again over the band #918 swept |
| **The port sweep stays on every pull request** (owner, 2026-12-15, decision 9, 2.13) | `tools/port_sweep.py` compiles every source for x86-64 Linux in the `compile` job (when a compile input changes, #1277), so every source keeps compiling for a second compiler and target. 2.13 would have made it a report while the hold stayed; with the hold lifted it stays per pull request |
| **A memory and time limit for compiling model output** (owner, 2026-12-10, the second review's T6) | `tools/dread/limited.py`: 4096 MiB on both systems (a job object on Windows, `setrlimit` on POSIX) for every tool that compiles text that may not be the tree's; a model's text 10 s, every other such compile 30 s. A compile over the limit is recorded as "exceeded the memory limit", not as a compile failure |
| **Pull requests: no minimum size; the description is the record; layout batches of several classes** (owner, 2026-11-14; 2026-12-15, the audit's package 15, the coordinator's) | No minimum size and no phase prefix: most pull requests merged within 90 minutes, and a 30-function floor did not fit layout batches. "What this changes" is a pull request's record. The audit's package 15 ends copying it into tracked files (the journal sync, separate docs-sync pull requests) and drops its "Cost" line (#1269 removed the ledger; `usage.py session` stays an on-demand report); #1282 carries this out, and until it lands `tools/refresh.py` still runs `tools/journal_sync.py` and the pull request template still has the "Cost" heading. A layout batch may cover several classes, each with its layout in a header of its own |

## The rules explained

The reason and detail behind each rule of `CLAUDE.md`, by its heading there.

| Rule | Reason and detail |
|---|---|
| **Purpose** (owner, 2026-11-05) | A tool for the community's understanding of a game they already own: speedrunners reading the real code to find new methods, developers making mods that would otherwise be impossible. Deliberately different from the static recompilation "Metroid Dread Recomp": no translation layer in the product. The project hosts no keys, ROM or filesystem and never hands them to a user, to stay clear of piracy. The lifts the port runs are reported in `docs/HANDOFF.md` as "lifted code still in the port" |
| **Done, complete, readable** (owner, 2026-11-11, 2026-11-17, 2026-11-23, 2026-12-28) | Complete, the project's scope, means that nothing in it is false: every function of the game matches and is real source, and each name is proven or plainly shown as unknown. Names the compiler threw away are not required. It is measured over all the game's code (`L` excluded); done is the interim figure. `tools/progress.py --quality` reports the qualities apart and the name figures: strict (no placeholder anywhere) and loose (the function's own name, class and members real, placeholder callees allowed), documented unknowns as their own figure; `--origin` reports who wrote what and is not the metric; `--fuzzy` adds closeness as partial credit, never completion. A template family (the reflection boilerplate) counts once the template reads as source: no `fn_<addr>` or `Unk` name in its interface, each use naming the class and its members with no addresses, one line per field. A semantic lift of a large function is machine code transliterated; renaming its variables does not make it read as source |
| **Proof tiers** (owner, 2026-11-11, 2026-12-01; frozen 2026-12-15) | Tier 2's difference is the one `trymatch.py`'s `KIND` line calls registers or order; `tools/permute.py` matched about one in nine on 2026-11-12. `tools/drafts.py promote --functional` landed a functional draft as `// NON_MATCHING(functional)` (status `M`); since #1275 `check.py` reports the mark without a current `behaves` verdict (`EQUIV-STALE`), and `--update` writes a claim whose code changed `stale` (`EQUIV-DEMOTE`): commit `data/equivalence.csv` with it, and judge the function again (`equiv_test.py --write`) to win the verdict back. Expect 5 to 10% of functions to end as tier 2 (an estimate, from how sensitive Clang's register allocation is) |
| **Behaviour, then readability, then bytes** (owner, 2026-11-13) | "Byte matching and readable are two different qualities but both are needed. Identical behavior but byte mismatch are okay for a later date"; "The project will not be considered to be absolutely done until the decompilation functions identically and is human readable". Since 2026-12-15 a byte match that needs only a steering form lands, marked ("Decisions made") |
| **Faithful first** (owner, 2026-11-13) | "We want faithful to original above our invented rules." Precedent: `src/game_lo/fn_7100219588.cpp` reads two locals the original also leaves unset rather than setting them |
| **No assembly in commit messages or PR descriptions** (owner, 2026-11-14) | They are as public and as permanent as a tracked file |
| **Working without the owner; State and handoffs** (owner, 2026-12-21) | The project is to run as autonomously as it can, handoffs and full contexts included. On the night of 2026-12-20 no matching worker ran for 224 of 328 minutes: slots stood empty while a batch landed, and two handovers waited 73 minutes for the owner's reply. Claude Code compacts a full context by itself, reloads `CLAUDE.md` and leaves background agents running, so one compaction needs no new session; a new session cannot receive the old one's worker notifications, so the old one passes them on. After a few compactions earlier Opus sessions drifted into more tooling and tests and undid finished work (owner, 2026-12-21), hence the handover; two is a proposal, not yet tried on Opus 5.6. Reading four documents at every start had cost about 159 KB |
| **Order of work** (owner, 2026-12-15, 2026-12-21) | "Decisions made": the port waiting for the owner's word, matching first, the batch pool, the coordinator's checkpoints, the parked lines. "What to match next" is any `U` function, the biggest and the boot path first, and the `M` last mile through `--from-src`; `tools/hubs.py --ready` and `tools/vtables.py --family N` remain listings. The shape a batch keeps without a go-ahead is in `tools/batch/README.md` ("Batches"); workers take several functions of one unit each, one job per unit per wave, because a worker's start-up of about 100,000 tokens made the pilot cost 736,000 a match |
| **Names** (owner, 2026-11-14, 2026-11-23, 2026-12-05, 2026-12-24, 2026-12-25, 2026-12-28) | Readable names are part of readable code. `name_source` is `symbol`, `library`, `rtti`, `reflection`, `string`, `inferred` or `unknown`. For `nn::atk` names also come from its Wii U predecessor and from games shipped with symbols, each listed in `docs/references.md`. `tools/rename.py` keeps `data/names.csv`, the function list and every hand-written use in step; a rename shows no `REGRESSION` under `check.py --update`, and CI runs `rename.py --check`. `refl_` and `vf_<slot>` mark inferred roles, not Mercury's names. A new name or comment goes in only when the game or the code proves it; when unsure, the placeholder stays, without a comment (owner, 2026-12-25, 2026-12-28). Proving is never a round or sweep of its own: whoever finishes the code around a name does it (owner, 2026-12-28). Inferred names count as named, as their own tier, and are replaced when a source turns up; those already in stay. A name the code shows to be wrong is corrected, or goes back to its placeholder; one nobody has checked stays and counts as uncertain (owner, 2026-12-24: "we shouldn't axe all of the uncertain names. We just need to note where they're uncertain"), except in the generated class descriptions (`reflection-declared`), where it goes back to a placeholder (owner, 2026-12-28). `data/guessed_names.csv` keeps those old names with what each was based on, as leads for whoever finishes the code; take a row out when its member is named. It is checked once its evidence (`source` in `data/class_members.csv`, `reason` in the name maps) ends in `(checked #N)`, the pull request in which a second reader read the name and its note, not all of the evidence, against the code; take the mark off when the name, note or evidence changes. The evidence names whatever else it rests on, so that `tools/name_uses.py` finds it when that is corrected. A function that doesn't match yet may have a name too, through `tools/rename.py`, on evidence that would do for a matched one. Comments in hand-written files are unchecked in the same way; one a second reader read ends in `(checked #N)`, and a header two readers read whole says so once, at the end of its first comment. Every other source file says at the end of its first comment that its names, layouts and comments are guesses (`GUESSES`, `tools/dread/names.py`; owner, 2026-12-24: every name not proved, or not "explicitly named by the code itself", is "to state that they are guesses"); the mark it speaks of may stand in the tables above, and a placeholder (`fn_<addr>`, `Unk...`) is no name. Look at every use of a member before naming it; give it a `note` (`data/class_members.csv`) only for what the name can't say. While functions are being matched, a second reader checks, before merge and against the code, only the new names, notes and comments that more than one source file uses. After a correction the second reader also checks what `tools/name_uses.py` lists. Documented unknowns: "Decisions made" |
| **Status codes and the function list** | `data/functions/main_XX.csv` (one per MiB) is generated by `tools/gen_functions_csv.py`: `address,size,name,name_source,subsystem,status`. `O` matching, `m` minor, `M` major, `W` in progress, `U` not decompiled, `L` library; `check.py --update` derives `O/m/M/W` from `src/`. A subsystem ending in `?` was inferred from neighbours |
| **`REFS` notes on minor functions** (owner, 2026-11-12) | A minor function that calls or refers to something else is not the same behaviour unless its note names it, by address or import, with why it is harmless. `check.py` prints a `REFS` line for such a function, and for a global named after a GOT slot, or a call or global the original never has, in a registers-only function. Since #1275 (the audit's package 13, the coordinator's) the line is a warning, not a failure: a non-matching function counts as done only by a `proved` verdict, whose proofs need each call and reference to name the original's. `verify.py` prints the lines as notes and the lean kit's finish puts them into the batch's body; `python tools/ref_check.py` lists the other differences |
| **Readable source** (owner, 2026-11-14; 2026-12-15) | From zeldaret/botw's `AGENTS.md`: a match whose text no developer would write still holds the compiler's work, and a helper found once repairs every caller. A barrier, offset cast, `volatile` or empty `if` usually stands for a missing helper, a wrong field type or two variables merged into one; `volatile`, an empty `if`, an untyped store, an offset cast and an unset local are taken out, not marked. Empty barriers are `asm("" : "+r"(x))` and `asm volatile("" ::: "memory")`; `tools/fakematch.py --unneeded-barriers` finds those that change nothing. The existing uncommented `goto`s stay until their functions are next worked on. The clean-up mark may sit above the definition line with only comments, an attribute, a `template <...>` head or specifiers and a return type between (#1273) |
| **No unset values** (owner, 2026-11-13) | A text that reads an unset local has no behaviour of its own; the compiler may make anything of it, the original's bytes included, so its match proves nothing. `UnkNoArg` is in `include/base/UnkNoArg.h`; `fakematch.py --unset --strict` runs in CI |
| **One declaration per shared symbol** (2026-10-24, 2026-11-12, 2026-11-13; 2026-12-15) | "Decisions made", declarations. The agent runs of 2026-11-09 to 11-11 doubled the copies in two days. Migrating a hub: `tools/hub_migrate.py`, then `CONTRIBUTING.md`, "Migrating a hub", verified with `tools/baseline.py` (`.claude/skills/dread-hubs`) |
| **Files by unit** | `tools/tu_map.py --function <addr>` names the unit; `tools/source_debt.py` blocks a new address-named file or directory in hand-written code |
| **A layout batch** (owner, 2026-11-13; several classes since 2026-12-15) | One layout per object, settled where the object's own code is; bulk moves of copied types were declined. Each class's layout goes in a header of its own; unit headers stay declarations only. Recipe: `include/game/UnkXParasiteAI.h` (journal, 2026-11-13) |
| **Pushing and merging** (owner, 2026-11-11; 2026-12-15) | "Decisions made", merging. `merge.sh` and its rules are in `.claude/skills/dread-merge/SKILL.md`; trains in `docs/maintaining.md`, "Landing several at once". `.claude/settings.json` allowlists the everyday commands; a user-level or `.claude/settings.local.json` rule overrides it |
| **Pull requests** (owner, 2026-11-14; 2026-12-15) | "What this changes": what matched, what did not and why, anything reusable. The merging session regenerates `docs/HANDOFF.md`, the status card and `data/tu_status.csv` (`tools/progress.py --slice boot --handoff`, `tools/status_card.py --write`, `tools/tu_status.py --write`); `docs/JOURNAL.md` holds the history and the findings index and takes no more descriptions (the journal sync ended with package 15, #1282) |
| **Generated sources** | Listed in `.gitattributes`. `prepare.py --from-src` never takes a function defined in them (#1273). `docs/commands.md` is generated too, and untracked since #1268 |
| **Commands** | `python -m tools <tool> [args]` runs any tool under the repository's venv |

### Toolchain (the owner's machine)

Python 3.12 in `.venv` (`lz4`, `mercury-engine-data-structures`, `capstone` 5.0.7 (pinned: the proofs refuse
another version, `tools/dread/capstone_pin.py`), `pyelftools`, and `pyghidra` from
Ghidra's bundled wheels); JDK 21 (Temurin) with Ghidra 12.1.4 at `%LOCALAPPDATA%\Programs\ghidra_12.1.4_PUBLIC`
(headless: `support\analyzeHeadless.bat`); CMake 4.4, Ninja 1.13, LLVM/Clang + lld 23.1.3 for inspection; the
project compiler, upstream Clang 9.0.1, from `tools/fetch_toolchains.py` (`%LOCALAPPDATA%\dread-decomp\toolchains\llvm-9.0.1`;
on macOS the x86_64 build under Rosetta 2 in `~/Library/Caches/dread-decomp`, untested on hardware;
paths in `tools/hostenv.py`), flags `-O3 -mcpu=cortex-a57 -fPIC -fasynchronous-unwind-tables -mno-implicit-float
-ffunction-sections -fno-strict-aliasing -mllvm -large-interval-freq-threshold=100000 -std=c++1z -fno-rtti -fno-exceptions`
(`tools/buildcfg.py`, evidence in `docs/compiler.md`); objdiff 3.8.2 GUI and CLI in
`%LOCALAPPDATA%\dread-decomp\tools\`. Shells opened before an install may need PATH refreshed from the registry.

## Known issues and gotchas

- **Linux:** identical results with upstream clang+llvm 9.0.1 (see Rebuilding). **Windows PATH:**
  shells started before the toolchain install may not see `cmake`/`ninja`; use `.venv/Scripts/python`
  and absolute tool paths, as the scripts do.
- **Ghidra project lock:** only one process can open `build/ghidra/<ver>/dread.gpr` at a time.
  `tools/ghidra/decompile.py` fails from a worktree under `.claude/` (Ghidra rejects a path element
  starting with a dot): run it from the main checkout.
- **Worktrees:** `tools/worktree_setup.py <path> [--new <branch>] [--oracle]` gives a worktree the untracked
  inputs it needs (`.venv`, `orig`, `build/recon`, the Ghidra export, the submodules) and grades a known match;
  `--remove` takes one away without following a link (#1265). A lean run needs such a worktree, with a real
  `build/`, never a junctioned one: `drafts.py` resolves paths through it. By hand on Windows: a new worktree
  needs `orig` and `build` linked to the main checkout's. Git Bash's `ln -s` silently copies them (12.6 GB,
  2026-10-26) unless native symlinks are on; make junctions instead: `cmd //c mklink /J orig <main>\orig` (and
  `build`).
- **`check.py`'s compile cache is shared across worktrees** (#1265): the key holds paths relative to the root,
  a digest of the compiler and where each include resolves, so a second worktree at the same commit compiles
  nothing. One run at a time holds its lock; `DREAD_CHECK_CACHE=<folder>` moves the cache and the lock.
- **`check.py`'s diff cache holds its code whole** (#1278): an object's diff is reused only under the same bytes of
  `check.py` and of every `tools/` module it imports (in functions too), with the same Python and packages, as the
  run imported them, so any edit of that code, a comment or the report included, diffs every object again once.
  Those modules run from the bytes keyed, never from `__pycache__` (`tools/dread/loaded_code.py`). Run as the program
  (and in its pool's workers), `check.py` and `name_check.py` refuse code of the repository the key cannot hold, with
  the file named, and keep no diff (`loaded_code.py`'s docstring says exactly what): at `loaded_code.install()`,
  another module of the repository imported by then that holds more than its docstring (the `dread` package holds
  its docstring alone), a module in a repository folder on `sys.path` named like one imported from elsewhere and not
  built in, and any statement of the program before the call but its docstring, its imports (no `as`) of the
  standard library and of `loaded_code`, and its `sys.path` line; a module file that is not a `.py` file (a stray
  `tools/<name>.pyc` would shadow the package of that name); code compiled from a file of the repository and run
  other than through the import statements (`runpy`, `spec_from_file_location`, `exec` of a code object); the
  opening, other than by `loaded_code`, of a file of the repository named `.pyc`, `.pyo`, `.pyd`, `.so`, `.dll`,
  `.zip`, `.egg`, `.whl` or `.pth`, as written or as Windows reads the name (`x.zip.`, `x.zip::$DATA`); an extension
  module loaded from the repository, or a `ctypes` library named by a path that resolves into it; a child process
  whose program, or the program after a shell's `/c` or `-c`, is a Python interpreter running a script (any file,
  folder or zip) or `-m` module of the repository, or is a file of the repository named `.py`, `.pyw`, `.pyc`, `.pyz`
  or `.zip`; and a module the key's import graph does not reach. Running again does not help until that file is
  taken out or changed. Outside the key, and refused by nothing: a data file a diff reads that `diff_inputs` does not
  list (add each new one there); code made from a file's text or bytes (`exec(Path(...).read_text())`); a
  zipimporter or a sourceless loader over a file named with another suffix; a `ctypes` library not named by a path
  into the repository (found by its bare name, through `os.add_dll_directory` on a folder of the repository or such
  a folder on `PATH`, or a handle from `LoadLibraryW` passed to `ctypes.CDLL`); a file of the repository named with
  a `\\?\` or `\\?\GLOBALROOT` prefix or through an admin share, which the refusals by a file's place do not take for
  the repository's; a module of the repository that an import before `install()` tries and that raises `ImportError`
  after doing its work (a stray `tools/fcntl.py`), or a `sitecustomize.py` doing so in a pool's worker; a child that
  runs code of the repository its command does not name so (`-c` text; an interpreter started through another
  program or a launcher prefix such as `env`, `nice`, `timeout` or `start`; a compound shell command such as
  `cd tools && python x.py`, or one behind a `VAR=1` prefix; a shell option form the reader does not follow, such as
  `bash -c --`, `bash -c -x`, `cmd /c` joined to its program, or PowerShell with a prefix of `-Command` or none; a
  Windows command line with a quote inside an option's value; a `-m` module found through `PYTHONPATH` given as a
  mapping other than a dict or under another case; a `.pyzw` file); the packages' bytes (keyed by version) and a
  package imported only by a name built at run time; and code that tampers with the process itself. The nightly
  `--no-cache` run is the backstop.
- **`.claude/` comes from the main checkout:** Claude Desktop worktree sessions load settings, agents, skills
  and hooks from the main checkout, not their worktree; `merge.sh` fast-forwards it after a merge when it is
  safe (`tools/merge_main.py fast-forward`; `docs/maintaining.md`, "Merging a pull request").
- `llvm-readelf` isn't in the LLVM Windows build; use `llvm-readobj --elf-output-style=GNU`.
- Constructors compile to two aliased symbols (C1/C2). `check.py` counts them once (by address);
  objdiff counts both.
- **Clang 9 ignores `asm("fn_<addr>")` on a constructor or destructor** (2026-11-14): the object calls and
  defines the mangled name (`_ZN10UnkHalf_cuC1EOS_`), never `fn_<addr>`. The declaration still names the
  address, by the label or by a comment that starts with it (`~CRntString();  // fn_710007ecd4`; a
  template's `// fn_<CTOR>`, `template <> X<0>::~X();  // fn_...` for one instantiation, a macro's
  `/* fn_##p */`; a class's vtable by `struct X : Base {  // vtable g_unk_<addr>`), and
  `tools/dread/asm_labels.py` reads it for `check.py`, `trymatch.py`, `drafts.py` and
  `equiv_test.py`. A matching function's call to a constructor or destructor that the object does not
  define and nothing names fails as `RELOC ... special`; a wrong address fails as any RELOC does.
- **Relocation check limits:** the content of string literals and constant-pool entries is compared
  with the original's since 2026-11-11 (a `RELOC ... string` or `const` line). Since 2026-12-05 two kinds
  of reference that cannot carry a name are verified too. A switch's jump table in the function's own
  `.rodata.<symbol>` section (kind `jumptable`, `asmdiff.jump_table`): the dispatch after the table's
  adrp + add is decoded (an `ldrb`/`ldrh` of the entry, an `adr` anchor, an add scaling it by 4, a `br`,
  with nothing scheduled among them that branches or names a register still in use), and the original's
  table, in its read-only data at the address its adrp + add encode, must hold our table's bytes over our
  table's whole length, the compare before the dispatch must allow no more entries than that, and every
  entry must lead inside the function; a disagreement is a `RELOC ... jumptable` line (the first run found
  one, cases permuted in a function that was `O`). A guard variable or function-local static of an inline
  function, weak in every unit that inlines it (kind `static`, `tools/dread/inline_statics.py`), is verified
  only when every matching function naming the symbol encodes the same address, the address agrees with
  `data/inline_statics.csv`, lies in writable data (a guard in .bss), is named by at least two matching
  functions, and is the address of no other symbol of the tree (no other guard or static is referenced at
  it; no `g_unk_`/`unk_`/`fn_<addr>` in `src/` or `include/` and no row of `data/global_names.csv` or
  `data/functions/` has it), and a guard lies after its variable. Two addresses for one symbol, an address
  other than the recorded one, or (without `--update`) an address the file does not record yet print
  `STATIC <name> <why>` and fail the run; `--update` adds rows (a single user's too, so a second user is
  checked against it), never changes one, and drops only rows no matching function names any more. A
  symbol that is consistent but shares its address with another symbol or a named global, has a single
  user, lies outside writable data or is out of order stays unchecked under the ceiling, as before, with a
  `STATIC-UNVERIFIED <name> <reason>` note (the first ten per reason, then counts). Since #1119 (2026-12-09) a
  reference to a function's own local static (local binding) is compared with the address that function's
  own matched code encodes for it, and counts as `static` under the same conditions but the record and the
  guard's order (at least two functions name it, writable data, no other symbol or named global there); a
  different address is a `RELOC ... static` line, and two addresses in the owner's own code fail the run
  (`STATIC <addr> <name>`, the second review's R2-15). Neither check covers a jump table whose address is computed away from its
  dispatch (hoisted out of a loop: following the register across branches is not attempted). What "checked"
  proves since the second review's step 3 (R2-14, R2-16): a GOT reference is read through a cell inside the
  original's `.got` only (`data/got_bounds.csv`), and a plain reference to an address in the GOT, paired or
  not, is a `RELOC ... got-direct` line; a string literal or constant must lie in the original's read-only
  segment, and an object our object defines in the same part as the original's (`asmdiff.REGIONS`: the
  segment map tells only the read-only segment from the writable one, whose initialized part holds
  `.data.rel.ro`, `.got`, `.init_array` and `.data` alike, and its zero-filled rest); the initial value of a
  static or guard our object defines is compared with the original's at the address the functions encode, over
  our static's length (`RELOC ... static-value`); and an address a tag (`<Tag>_fn_<addr>`, or an identifier
  `fn_<addr>` that is not the function's own last name) gives to two functions fails the run (`TAG`).
  Still not checked,
  29,426 relocations on 2026-12-09 (the sum of `data/reloc_ceiling.csv`: 4,494 hand-written, 24,932 generated;
  39,628 after #942, 40,236 on 2026-12-05, 58,565 on 2026-12-01): other unresolved symbols (local statics and
  their guards that fail the conditions above, except a static a matching function registers for destruction at
  exit whose registration verifies (`tools/dread/exit_registrations.py`, kind `registered`; "Decisions made",
  "Relocation ceilings"), vtables by class name, destructors referred to through the GOT,
  other names that are not address-based), lookup tables outside the constant pool that are not a function's
  own switch value table or 32-bit text verified as below, and other local data, 16-bit
  strings, and conditional branches. So a callee
  declared under a made-up name is not verified. `__cxa_atexit` and `__dso_handle` resolve to main's own
  (`tools/dread/runtime_symbols.py`), and a member whose last name component is a function name unique in
  `data/functions/` resolves to that function. An inline constructor's or destructor's out-of-line copy (the
  weak `_ZN...D2Ev` a unit emits to register a static's destructor with `__cxa_atexit`) resolves when
  `data/special_copies.csv` records it (`tools/dread/special_copies.py`, since 2026-12-05: `CStrId`'s
  destructor, 0x710000051c, #940, and `CFilePathStrId`'s, 0x7100000c7c, #942): only in an object that defines the copy itself, when the copy matches the
  recorded function byte for byte with every relocation of its own checked, and that function is `O` under
  the recorded name in `data/functions/` (the status recorded there as of the last `--update`, not this run's
  result; a row whose name is not the function's current one stops the run with the name to write); each reference is then compared with the original's target as any
  callee is. A label on the declaration would not do: it maps every unit's weak copy as a definition. A class's vtable resolves when `data/vtable_addresses.csv`
  records it: `tools/gen_vtable_addresses.py` derives it from the original's targets at every reference,
  only when all agree, from three source files or more, on a table no other class name reaches (rerun it
  with `--write` after `check.py` when a class comes or goes or its address, slots or check change; `--check`
  lists counts that moved alone and passes them, and reads the references `name_check.py` collected from the same
  objects when it can). The unchecked count is a ratchet since 2026-12-01
  (`data/reloc_ceiling.csv`, per function and kind; since 2026-12-10 a generated function has its own
  `generated:<addr>` row, so a rise in one generated function no longer nets against a fall in another): a rise
  prints `UNCHECKED <addr> <name> <kind> <n> > ceiling <c>: <use> <target>, ...` and fails `check.py`;
  give each named target a name that resolves to its address. `check.py --update` only lowers the ceiling;
  `--raise-reloc-ceiling <addr> --reloc-class <class>[,...] --raise-why <text>` raises it, for a target that
  cannot carry an address and that `check.py` does not verify, and only within the owner's standing classes
  ("Decisions made", "Relocation ceilings"), which `data/reloc_classes.csv`
  lists: `inline-static` (an inline helper's static or guard), `own-table` (a jump table in the function's own
  read-only section), `own-static` (its own local static and guard), `inline-static-dtor` (a helper's static or
  guard beside a destructor registration `check.py` could not verify; since 2026-12-15); `template-call`,
  `destructor` and `other` are not approved. The owner also approved a
  function's own switch value lookup table on 2026-12-08, on three conditions; such a table is a plain `.rodata`
  range (`switch.table.*`), and since #1172 `check.py` verifies it instead of a raise allowing it (kind
  `valuetable`, `asmdiff.value_table`): no symbol of our object covers it, it carries no relocation, only the
  function's own section points into it, and the dispatch that reads it is decoded (a compare, an out-of-range
  branch, an indexed load from the adrp + add's register, in straight-line code no branch lands in; a switch with
  holes also tests its cases' mask after the compare and loads in a block only that test leads to); the
  original's bytes at the address its instructions encode, in its read-only data, equal ours over every entry the
  compare allows (else a `RELOC ... valuetable` line); and nothing else of the original forms or holds an address
  in it: every `adrp` to its page in another function is followed through that function's code until the page
  register is overwritten (an address formed in the table, any other use of the page itself, or the page as an
  argument counts; code without an FDE is followed between the functions around it), and every `adr`, literal load
  and relocated data cell is compared. Since 2027-01-01 (owner: "Yes, teach it") a loop there runs the number of
  rounds that its counter says, when a constant starts it and adds or subtracts of immediates step it, and a switch
  goes where its jump table in the original says (`asmdiff.Reach`). Where a counter is not known, both ways of a
  branch count. Where a jump's table does not decode, the page live at it counts, and so does another address live at
  it when an instruction of that function adds to it or accesses at an offset from it into the table. A table that fails a condition the tool cannot settle (shared in our object
  or the original, a dispatch it does not decode) stays unchecked in `other`, refused as before; `asmdiff.py -v`
  and `check.py`'s `UNCHECKED` line say which condition (`not verified as a value table: ...`). A function's own 32-bit text in plain `.rodata`, a local array's or
  struct's initial value, is verified whole on the same three conditions since 2026-12-31 (owner; kind `text`,
  `asmdiff.plain_text`), where the code only loads from inside it. `tools/dread/reloc_ceiling.py`'s `classify` sorts each unchecked reference and
  runs the per-site checks it can make mechanically (the static's or guard's address problem from
  `inline_statics.py`: shared, named global, not writable data, guard order, a guard without its static); a raise
  whose references are not all in approved classes that `--reloc-class` names, or that fails a check, prints
  `REFUSED` and fails. What it cannot check, that a jump table is the original's, needs the coordinator's evidence
  (`--own-table-compared "<what was compared>"`, without which an `own-table` raise is refused), recorded in the
  reason. A raised row records the classes, any evidence, who, the date and the why in its `reason` column; every
  `check.py` run fails a row whose reason does not hold now (`CEILING-REASON`: an unreadable item, an unapproved
  class, other classes or counts than it finds; `--update` rewrites the classes of a row whose references only
  fell), and the hosted `policy` job's `tools/ceiling_check.py --base` prints every row a pull request adds or
  raises against the merge base and fails one with no reason, with a class the merge base's table does not approve,
  or a pooled `generated` row the merge base does not have. `ceiling_check.py` sees text only; the self-hosted
  check is what ties a reason to the references, and a fork's pull request skips it. The coordinator runs it, never
  a worker; anything else goes to the owner. Since 2026-12-09 the self-hosted check also fails when the committed `data/reloc_ceiling.csv` or
  `data/inline_statics.csv` differs from what its own `--update` derives, so a ceiling above its count fails
  as well. Every generator verifies targets itself
  (`asmdiff.diff_object(strict=True)`), so a `RELOC` line in a generated file means a generator
  regression: fix the generator, never the output.
- **`decl_check.py` is a brace-structure heuristic**, not a parser: a brace-init default argument
  drops that prototype, every `#if` branch is scanned, and only the first declarator of a
  multi-declarator prototype is recorded (none of these occur today). Attributes, `noexcept` and the
  `HIDDEN` macro are not part of a signature.
- **`tu_map.csv` confidence:** 13 initialisers register a class whose getter is in a neighbouring
  unit; 107 units are just their initialiser (their code was folded or inlined away); 38 units over
  64 KB certainly hold several TUs. Cite address ranges with unit indices, which renumber on
  regeneration.
- **`check-local.yml`** runs `check.py` on a self-hosted runner for every PR from this repository
  while `SELF_HOSTED_CHECK` is `true` (off while the project runs from the cloud; `docs/maintaining.md`): either runner takes a pull request or push check, the
  re-judge (`pr-rows`, a step of a pull request's check) included, and the nightly and manual runs stay on `heavy`
  (#1268), as does `nightly.yml`'s drafts regrade. It runs `abi_facts.py --check-result-used`
  when a PR changes the modules `abi_facts` reads (`ABI_PATHS`), and `fnlist_check.py --version` (the function
  list against the dump) on every check; the list regenerated and compared (`--derived`) and
  `unflippable.py --check` run only on nightly and manual runs. A push skips the check its merged pull request
  already passed on the same inputs. A fork's PR skips it, so fork PRs still need a local `check.py`. The hosted
  `policy` job runs `fnlist_check.py --base`, which waives a list change for a generator change only when that
  job regenerates the list (`docs/maintaining.md`).
- **The function list's addresses, sizes and `L` flags are generated, never edited.** Every progress figure
  divides by them. In the 654 commits that changed `data/functions/` up to 2026-12-02 no address or size changed
  after the first generation and no row came or went; every move into or out of `L` came with a change to
  `tools/gen_functions_csv.py` or `data/library_symbols.csv`. `tools/fnlist_check.py --base` holds pull requests
  to that; `data/function_list_changes.csv` (`address,change,reason`, added by the same pull request) is the
  escape for a change no tracked file records.
- objdiff targets: call targets are verified against the original, but data references are
  mirrored from our object without verification. String-literal relocations point at an undefined
  `.rodata.str1.1` symbol in the target.
- C/C++ headers are musl 1.2.2 (`lib/musl`) and libc++ 9.0.1 (fetched). musl's `BUFSIZ` (1024) sets
  Lua's `luaL_Buffer` size.
- `CRodomithonXSuckAttack`'s recovered `sizeof` (0x40) is smaller than its parent's (0x190); treat it
  as unreliable. 42 reflected types have no identified descriptor kind.
- Subsystems ending in `?` are guesses, and some `L` markings depend on them.
- `tools/gen_reflection.py` needs the project compiler (it verifies candidates by compiling them);
  its output is deterministic. Generated sources contain the string literals the original uses.
- In the Windows Bash tool, heredocs can lose backslashes; write patches to Python sources with
  the Edit tool.
