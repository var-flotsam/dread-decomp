# Project reference

Stable facts about the binary, the tree and the tools: where things are, how to rebuild from
scratch, decisions already made and the known gotchas. It changes rarely; current state and next
steps are in `docs/HANDOFF.md`, history in `docs/JOURNAL.md`. Moved here from the handoff on 2026-10-28.

## Repository map

```
tools/setup.py, verify_dump.py   import + hash-verify a dump into orig/<ver>/; check it against the game's records
tools/nso.py, nso2elf.py         NSO parsing; NSO -> AArch64 ELF
tools/recon/                     Python-only recon: eh_frame bounds, RTTI, Lua tables, build strings, reflection
tools/ghidra/                    PyGhidra headless driver (analyze.py), exporter (export.py), decompile.py (read only)
tools/gen_functions_csv.py       data/functions/main_XX.csv + data/reflection_types.csv
tools/fetch_toolchains.py, fetch_sources.py   upstream LLVM candidates + objdiff; Lua, libc++, dlmalloc sources (hash-pinned)
tools/compiler_matrix.py, libcheck_lua.py     Phase 3 evidence (docs/compiler.md)
tools/buildcfg.py, hostenv.py    the one place that defines compiler, flags, include paths; platform details
tools/asmdiff.py                 per-function diff vs the original; relocation targets checked (check_relocs)
tools/trymatch.py                build + diff one source, RELOC lines included
tools/check.py                   build src/, derive O/m/M/W, regressions, duplicates, relocation targets
tools/verify.py                  one-command gate: generators, check --update, progress, policy, decl_check (info)
tools/progress.py                whole-binary progress; --slice boot for the nnMain slice; --slice-from <fn>
tools/dashboard_export.py        daily record, subsystems and port rows as CSVs for the private dashboard (build/dashboard/)
tools/status_card.py             README's status card (docs/status.svg) from tracked files; --write, --check, --summary (PR job summary)
tools/callgraph.py, hubs.py      direct-call graph (Ghidra export); hubs by unmatched callers, --ready, --callers
tools/decl_check.py              fn_/g_unk_ declarations in several files or with conflicting signatures; --base enforces
tools/struct_check.py            struct/class/union names defined in several files, same text or different; --list, --name, --base
tools/struct_migrate.py          move a type's identical copies into one header; a source keeps the edit only if its code is unchanged
tools/equiv_test.py              tier 2: proves a registers-or-order non-match (walk, symbolic), else tests it; data/equivalence.csv
tools/equiv_audit.py             judges the committed verdicts again and fails a worse one (nightly; a PR's changed rows)
tools/ref_check.py               wrong addresses in non-matching functions: what each calls and refers to, against the original
tools/permute.py                 cheap permuter: reorders a registers-only near-match's source until it matches; --write
tools/drafts.py                  drafts/: add (file a non-match, graded), grade (regrade rows), promote (move to src/ when earned)
tools/sample_review.py           the week's seeded sample of newly decompiled functions to read (docs/maintaining.md)
tools/baseline.py                trymatch output snapshot, compare and restore for a file set (headers expand to includers)
tools/hub_migrate.py             mechanical canonical-header migration on top of baseline.py; LEFT lines are the hand work
tools/rename.py                  give a function a readable name: data/names.csv, data/functions/, every hand-written use; --check (CI)
tools/tu_map.py                  translation-unit map from .init_array + reflection groups -> data/tu_map.csv; --function
tools/vtables.py                 function-pointer tables and their slot families -> build/vtables/<ver>/slots.csv; --function (siblings), --family
tools/tu_status.py               status per translation unit (matched, done, partial, untouched) -> data/tu_status.csv; --list, --unit, --summary (PR job summary)
tools/objdiff_gen.py             objdiff targets + objdiff.json (gitignored) for every src/ unit
tools/shape_census.py            same-shape U families (maintenance)
tools/sigmatch.py                names vendored-library functions in main -> data/library_symbols.csv
tools/gen_reflection.py, refl_attrs.py, gen_types.py, gen_statics.py, gen_clones.py, gen_tables.py, gen_lift.py
                                 generators (maintenance); regenerate, never hand-edit their output
tools/policy_check.py, hooks/    content rules (CI, pre-commit and pre-push); hooks/bash_guard.py, the agents' command guard (PreToolUse)
tools/batch/                     lean/: the batch kit (COORDINATOR.md, worker.md; runs in place); tips.md; README.md
.github/                         CI: policy + decl_check, compile + tool tests (hosted); check-local.yml (self-hosted check.py, enabled: "Known issues")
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
port/                            the PC port layer: CMake project, runtime stubs (M0; see docs/PORT_PLAN.md)
lib/lua/, lib/dlmalloc/, lib/libcxx/   vendored upstream code with READMEs; lib/nnsdk, lib/musl submodules
data/                            functions/ CSVs, reflection_types.csv, reflection_fields.csv, tu_map.csv, tu_status.csv, data_map.csv, library_symbols.csv, hashes, pins
docs/                            this page, PORT_PLAN.md, JOURNAL.md (older parts: JOURNAL_through_2026-11-22.md, JOURNAL_through_2026-11-24.md, JOURNAL_through_2026-12-02.md, JOURNAL_through_2026-12-04.md, JOURNAL_through_2026-12-07.md), recon.md, compiler.md, references.md, maintaining.md
```

## Rebuilding everything from scratch (Windows)

Not in git, and must exist locally: the dump (Eden: `%APPDATA%\eden\dump\010093801237C000\`),
Ghidra 12.1.4 at `%LOCALAPPDATA%\Programs\`, JDK 21, LLVM 23 at `C:\Program Files\LLVM`, 7-Zip.
Downloaded toolchains and sources go to `%LOCALAPPDATA%\dread-decomp\`.

```sh
git config core.hooksPath tools/hooks
py -3.12 -m venv .venv
.venv/Scripts/python -m pip install lz4 mercury-engine-data-structures capstone==5.0.7 pyelftools
.venv/Scripts/python -m pip install --no-index --find-links "%LOCALAPPDATA%/Programs/ghidra_12.1.4_PUBLIC/Ghidra/Features/PyGhidra/pypkg/dist" pyghidra==3.1.0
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
.venv/Scripts/python tools/progress.py --slice boot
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
  not an edit of `gen_classes.py`: a data row does not make a sampled read of the reflection family stale,
  as a change of the generator does. An overlap, a misfit or a malformed or duplicate row is a generator error. The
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

| Decision | Reason |
|---|---|
| Upstream Clang **9.0.1** with the flags in `tools/buildcfg.py` | Each flag is backed by a fingerprint and matching results (`docs/compiler.md`); the SDK compiler is off-limits |
| **The port gate counts functional code, with a proven floor** (owner, 2026-11-19) | The port resumes when matched + verified equivalent + functional reach 95% of code and matched + verified equivalent alone reach 85%. The port needs source that compiles and behaves; with functional-first classes a matched-only gate could become unreachable for reasons unrelated to port readiness. The floor keeps matching the main road, since the behaviour test samples inputs. Only functional code with a current mutation-checked `behaves` verdict counts; the three figures are reported apart and "done" is unchanged (thread "Plan the path to 100%") |
| **The headline is matching and clean in form; names are a second figure** (owner, 2026-11-23, approving the maintainer's proposal) | The headline counts a function that byte-matches, has no steering form, and is hand-written or comes from a generated family that passed its sampled read (`data/family_reads.csv`). Before, generated code could never count, so the figure could not move when a generator improved; applying the name rule to it instead would have put it near zero with every function failing for one reason, which measures nothing. The named share is reported beside it, sourced and inferred apart, and the headline is no longer called "finished": *complete* keeps its strict meaning (matching, readable, real names) |
| **The reflection family is read as sub-families** (owner, 2026-11-29: "Split the reflection family for the read.") | A generated family counts toward the headline only after a sampled read of 20 random functions passes, pass or fail for the family, and `src/reflection/` had failed three (`data/family_reads.csv`). It is several shapes of very different difficulty: one-line value operations of a class its header declares read as source today, while a registration names its invokers by address, a class with no header has its helpers and fields by address, and the pointer types are still under `UnkRefl_fn_<addr>` tags; read whole, the easy part could never count and the hard part hid behind no figure of its own. What changes: `tools/refl_families.py` puts every function of a `src/reflection/` object in exactly one sub-family, by a rule on the generated text (per function, the first that applies: `reflection-other`, `reflection-undeclared`, `reflection-functions`, `reflection-open`, `reflection-declared`; its docstring is the rule). A row of `data/family_reads.csv` whose `family` is a sub-family is a read of the functions the rule puts there; `tools/progress.py --quality` counts a sub-family only while its latest read is a pass for the current release (the rule's module and `tools/gen_classes.py` are among the directory's generators, so a change to either makes a pass stale), prints each sub-family with its functions, bytes and read state, and treats the rows about the whole directory as history that counts for nothing. The split must not hide placeholders, so `reflection-declared` is defined by what a strict reader would open: a function is in it only when no placeholder (`fn_<addr>`, `Unk...`, `field_`/`unk_`/`g_unk_`/`vf_` names, any name carrying an offset such as `pad_0x40`, an `asm(...)` label, an offset cast) is in its own text, in a declaration its text names, in a type such a declaration names, or in a base class of any type reached, all the way up (a class's inherited members are its members). Since 2026-11-30, when a read failed on what the rule did not follow, reach also takes in the types of the members held by value, transitively, and the inline code the text names or implies (a function a header defines, a reached type's constructors and destructor) with what that code names, `asm` labels included; since 2026-12-06 (#1015) it also follows a `using` or `typedef` alias declared in a reached block to the types the alias names. On the day of the split that left the one-line operations and empty registrations of the 25 classes whose own header and whole base chain have no undescribed member (131 functions, 0.04% of the family's bytes); the rest of the declared classes' functions are `reflection-open`, most of their bytes behind `CStrId`'s `UnkStrIdBase` base and the `pad_` arrays of `CTrack`, `CEvent` and the component bases (`refl_families.py --census`) |
| **Inferred names count as named, as their own tier** (owner, 2026-11-23: "Inferred names can count as their own tier") | The binary has no symbols; RTTI, reflection and strings name classes, members and a minority of functions, and 12,363 of the 12,422 finished functions failed the name rule on their own `fn_<addr>` name (`progress.py --quality`, #634). Without inferred names the named figure has a ceiling far below 100%. A wrong name is worse than a placeholder, so the maintainer's practice for a naming batch (not the owner's words): matched functions only, a class or unit at a time through `tools/rename.py` with the evidence in `--reason`, unsure stays a placeholder, and an independent sampled review of 20 names per batch |
| **A documented-unknown tier for members the binary gives no meaning for** (owner, 2026-12-05: "yes to the documented unknown tier") | The option put to the owner: a member keeps a neutral name with a comment recording the exhaustive search, counts as clean for the read, and is reported as its own figure, the way inferred names are. Why: some real members have no evidence of meaning anywhere in the binary (a whole-binary scan of every load and store finds writers and no reader, or one reader nothing calls), so no honest name exists, and under the placeholder rule everything that reaches them would fail the sampled read of a generated family forever. How to apply (the coordinator's design, not the owner's words; applying the tier to the strict and loose name figures as well as to the read is the coordinator's reading of the option's words "the way inferred names are", not the owner's own words): one row per data member or virtual slot in `data/documented_unknowns.csv` (class, neutral member name: `field_0x..`, `unk_0x..`, `vf_0x..` or `vf_<n>`, header, date, one sentence of evidence, the files where a use through a variable was checked); the source keeps the name with a "Documented unknown" comment directly above it; `tools/dread/documented_unknowns.py` ties a listed name to its class only where the text plainly shows that class (a direct declaration in its block within its namespaces, a qualification that resolves to it, a bare use in its own out-of-line function's body, a plain variable whose nearest declaration in scope has that type, in a function that spells the name in no declarator the pattern cannot read, and only in a file the row's `uses` lists), and an override of a listed virtual slot in a derived class is covered by the base's row (the coordinator's reading of the owner's 2026-12-05 decision, 2026-12-05, not the owner's words: the derived class's declaration, marked `override`, in a class that reaches the listed class through single bases the tree's own declarations show, with a "Documented unknown (`Class::vf_..`)" comment directly above it), and refuses otherwise, since a missed tie costs nothing and a false one corrupts the figure (the two independent reviews of #960; no pattern parses C++, so the uses through a variable are pinned to files a person has checked rather than trusted to the pattern); `tools/refl_families.py` (every piece's ties worked out up front, so none depends on which function comes first) and `tools/progress.py --quality` run it on the whole file a piece comes from and do not count the name as a placeholder there, while the same name on any other class still is; the census, `--why` and `--sample` show it, and `--quality` reports the loose functions touching one as their own figure. Guards: `tools/documented_unknowns.py --check` in the policy job (a row whose class, namespace or direct member declaration is gone, whose name is not a neutral member or slot form, whose evidence is empty, or whose comment is missing fails, and so does any source under `src/`, `include/`, `drafts/` or `lib/` that defines, aliases or uses as a template parameter another type with a listed class's short name, or defines the class outside its listed header, and any use through a variable the rule would tie in a file the row's `uses` does not list, or a listed file with no such use left); a data member or a virtual slot of a class, never a function's own name in the function list, a type or a `pad_` array; a row needs a whole-binary search for readers and writers recorded in its pull request and is deleted when a source for a name turns up. First rows: `CVariable::field_0xa9`, `CFunction::field_0xb1` and `CFunction::vf_0x20` |
| **One string-id class: `UnkStrId` is removed** (owner, 2026-12-05: "Merge #956, and yes to the documented unknown tier"; replaces the owner's decision of 2026-12-01 that `UnkStrId` stays a placeholder, which had no row here and was recorded only in journal entries) | On 2026-12-01 the owner kept `UnkStrId`, a second string-id class beside `base::global::CStrId` with a different move, because no single class then reproduced every match. #956 showed that one `CStrId` with two move forms does: `operator=(CStrId&&)` releases and then takes (SAlpha's `fn_71001a6f54` matches only this way), and `ReleaseAndTake` releases, leaves the id empty and then takes, so a moved-from temporary's destructor folds away. Every former `UnkStrId` site (91 hand-written, two drafts) calls `ReleaseAndTake`, which gained an rvalue overload; there is no alias. `CFunction::name` is a `CStrId`, and `tools/refl_attrs.py`, `tools/gen_reflection.py` and `tools/gen_tables.py` emit or parse `ReleaseAndTake`. Its check line was main's, with no status change. It was merged at the owner's direction, in the same answer that approved the documented-unknown tier (row above) |
| **The batch tools' default model is not Fable** (owner, 2026-12-02: "not Fable") | `tools/match_batch.py` defaults to `claude-opus-5-5` (#875). On the same 12 clean-pool functions at medium effort, Fable 5.2 kept 3 rewrites for $0.81, Opus 5.5 kept 3 for $0.29 and Sonnet 5.5 kept 1 for $0.09; Sonnet's lead per dollar rests on one function, and what it fails to keep has to be asked again. N=12 shows a direction, not a rate |
| **Any-kind passes are recorded as functional; the emulator test gains rules D and H** (owner, 2026-12-02, approving both) | A function whose draft `equiv_test.py --any-kind` says `behaves` is tier 3 and counts as none of matching, done or the headline, so recording it costs nothing: 71 were recorded and marked `NON_MATCHING(functional)` (#874). Rules D (unset bytes of the function's own stack frame are not compared at a call) and H (stores to the returned object may sit either side of a call that cannot see it) were implemented as RULES 9 (#876): every row was judged again and none changed. Classes B, G and J of the triage stay strict, since relaxing them would let the test accept a real difference (`docs/reviews/2026-12-01/followups.md`, (h)) |
| **The independent review's draft pull request is closed unmerged** (owner, 2026-12-02) | #822 holds the review's two documents and was never merged; `docs/reviews/2026-12-01/followups.md` carries everything still to change, so it reads without #822. The branch `claude/independent-review-2026-12-01` is kept for reference to the points still to change |
| **Emulator-test class G, narrow version, approved** (owner, 2026-12-02) | In the emulator test's strict mode `strcmp`, `strlen` and `memcmp` are treated as writing nothing, and `memcpy`, `memmove` and `memset` as writing only their destination. The original's compiler knows this and reuses a pointer it loaded before such a call, while the strict test lets the call rewrite all memory, which failed three `std::__sort` helpers of the tunables (#885). The rest of class G and classes B and J stay strict. Approved, not yet done: the implementation is in progress in another pull request |
| **Review item P1 stays on hold with the port** (owner, 2026-12-02) | The spin-forever guard that Clang 18 deletes at `-O2`, and the flags that keep it, are port work (`docs/reviews/2026-12-01/followups.md`, "On hold with the port"); it waits with the port until 95% of the code matches |
| **The emulator cross-check of a proved function is bounded in memory and time** (the coordinator's call, 2026-12-03; not the owner's) | Only a proof grants the tier, and a function whose proof succeeds also runs through the emulator test as a cross-check. One row, 0x710014d9e8, grew past 18 GB in 8 minutes under RULES 10, so the cross-check now stops at `--cross-check-memory` (default 12 GB) or 5 times `--budget` (#886). When the bound is hit the row stays `proved` on its proof, with "cross-check not completed" in its detail; a cross-check that finishes and finds a difference is still a contradiction. For the owner to confirm or reverse |
| **Committed verdicts are judged again; the digest covers all read-only data** (review of 2026-12-01, V3; the design is the coordinator's, 2026-12-03, not the owner's) | `check.py` checked a row's verdict, rules and digest only, and the digest ("a1") left out read-only data other than strings and constant-pool entries, so a changed jump or lookup table kept a row current. The digest is now "a2": `asmdiff.read_object` lists every read-only range of our object a function's relocations reach (`ObjFunction.rodata`; a named object by its symbol's size, an unnamed one such as a jump table up to the next symbol, the next place any relocation points at, or the section's end; then what those ranges' own relocations reach), and `equiv_test.digest` takes their bytes and relocations in. A format change raises `DIGEST`, not `RULES`: `equiv_test.py --restamp` rewrites a row only when its old digest is of the code there is now, and refuses the rest (on 2026-12-03 all 461 rows restamped, 11 of them with read-only data, none refused). Every night the self-hosted check judges every `proved`, `tested` and `behaves` row again (`tools/equiv_audit.py run --shards 4`, about 2.5 hours) and fails on a worse verdict; a `tested` or `behaves` row that comes back inconclusive, or any row with no fresh verdict, is judged again with twice the budget before it counts. A pull request's run judges the claim rows it adds or changes, at most a fixed sample of 40. Inert until the repository variable `SELF_HOSTED_EQUIV` is `true` |
| **The nightly re-judge stays off** (owner, 2026-12-03) | The workflow merged in #889 (`tools/equiv_audit.py`, `docs/maintaining.md`, "The nightly re-judge") is not enabled: the repository variable `SELF_HOSTED_EQUIV` is not set, so neither the nightly run nor a pull request's run of it judges anything. Committed verdicts are checked by `check.py` (verdict, rules and digest) as before. Since 2026-12-09 the pull-request half is decided apart (below); the nightly half's variable is `SELF_HOSTED_EQUIV_NIGHTLY` since 2026-12-10, unset |
| **The lean small-function line stops at its stop line** (owner, 2026-12-03) | The small-tier lean batch `lean7` (functions of 400 bytes or less) stopped after 22 of 100 queued functions at $11.62 API-equivalent per matched KB against a line of $5.00, because its matches were 12 to 60 bytes (#897). It is not resumed; effort goes to the existing drafts and to the generated reflection families |
| **The fall in "clean in form" on 2026-12-01 is expected** (owner, 2026-12-03: it "is expected based on tooling and definition changes") | The headline went from 22.63% to 18.18% on 2026-12-01. The owner reads the fall as the effect of that day's changes to the tools and the definitions behind the figure, not as lost work; no further action is taken on it |
| **A 1-4 KB pilot, two arms** (owner, 2026-12-04: "Yes on the 40 function pilot") | Two lean runs on functions of 1 to 4 KB, each half the functions most similar to a matched hand-written function (`similar.py`'s best `lined` score, `prepare.py --order nearest`, #900) and half at random: #902 (Opus, `pilot14o`) and #903 (Sonnet, `pilot14s`). Result: 7 matched and 1 registers-only (later matched) of 71 attempted; the similarity sample gave 6 matches in 36, the random sample 1 in 35; Sonnet $2.61 and Opus $7.02 API-equivalent per matched KB against the $5.00 stop line. The Opus arm stopped at the line with 7 functions unattempted. For this size band, queue by similarity only |
| **Two relocation ceilings raised** (owner, 2026-12-04, approving) | 0x7100e01164 and 0x71011b2f58 (#903) name only unaddressable targets: the function-local statics and guards of inline helpers (`UnkMaskOf<UnkMusicMaskTag>::All()` and `None()`; the `refl_GetStrIdTable` static table, its guard and its destructor). Their neighbours that use the same statics already carry such ceilings |
| **No Claude API batch tools for the rest of December** (owner, 2026-12-04: "If we are out of api credits for the month let's go back to using subscription bandwidth") | The API credit for the month is spent, so `match_batch.py`, `name_batch.py`, `member_batch.py` and other API-billed runs (no Message Batches jobs) stay unused until January 2027; matching and draft work runs on subscription agents (the lean kit's workers are subscription agents; its dollar figures are API-equivalent, not a bill) |
| **The lean line is reopened in similarity-ordered Sonnet form; its stop line stays** (owner, 2026-12-04: "Reopening the lean line with similarity-ordered Sonnet form is a good start. Pervious testing suggested that we were nearly out of lean matches.") | The 1-4 KB pilot (#902, #903) found its matches among the functions most similar to a matched hand-written function and almost none among the random ones, and the small-tier run had already stopped at its line (#897). The reopened line queues by similarity (`prepare.py --order nearest`) and runs Sonnet workers on the subscription. The stop line of 2026-12-03 ($5.00 per matched KB, API-equivalent) is unchanged |
| **The coordinator session moves to Opus from the next thread** (2026-12-04) | Which model coordinates changes; the model of a batch's workers is chosen per batch as before |
| **Relocation ceilings: a standing, narrow approval for two classes** (owner, 2026-12-04: "Yes to pilot and narrow ceiling"; for jump tables, "Yes, make it a standing class with that condition") | The coordinator, never a worker, may run `check.py --update --raise-reloc-ceiling <addr>` for a matched function when every unchecked relocation in it targets (i) a guard variable or a function-local static of an inline helper, or (ii) the function's own switch jump table, on the condition that each such table has been compared with the original's and agrees: the same entry count, the same relative targets, every entry inside the function. The worker lists the relocations with their evidence; anything else goes to the owner. Used in #915 (0x7100a870ec, 0x7100ee8838: inline-helper statics and guards) and #916 (0x71001922b0, 0x7100594d5c: own jump tables, with statics and guards in the second). Since 2026-12-05 `check.py` verifies own jump tables whose dispatch it decodes (kind `jumptable`) and, of the inline-function statics and guards, those that two or more matching functions name at one address that no other symbol and no named global has (kind `static`; "Relocation check limits" below). The rest (a table it does not decode; a static or guard at a shared address, at a named global's address or with one user) stay under the ceiling, and this approval still covers them. Two more classes since 2026-12-08 (next row) |
| **Relocation ceilings: two more standing classes** (owner, 2026-12-08, approving the class of #1125's four raised rows and the review's question on lookup tables) | The same narrow approval as the row above, for two more classes: (iii) a function's **own** local static and its guard, on per-site checks: the original's address is in writable data, no other symbol of the tree and no named global is at that address, and each guard is paired with its static; (iv) a function's **own** switch value lookup table, on the conditions that it is the compiler's private table for that function, the original's bytes at the address the function encodes equal ours over the whole table, and no other function of the original reaches it. Still not approved, and so the owner's: calls to template instances, and the static of a string-id table helper that registers a destructor. As before, only the coordinator runs `check.py --update --raise-reloc-ceiling <addr>`, never a worker; the worker lists each relocation with its evidence, and the pull request names the class of each. This supersedes the earlier record that a function's own local static waits for the owner (#1125's four rows stand) |
| **A pair is not `proved` under an estimate of what a callee reads** (owner, 2026-12-09, the second review's R2-21) | `tools/abi_facts.py` estimates the registers a function reads at an indirect call (from its callers) and at a variadic import (the named parameters only), and the proofs took that estimate as the complete list of call registers to compare, so a pair that differs in a register the estimate leaves out came out `proved`. A pair counts as `proved` only when its call registers are compared by an upper bound; a pair that passes only under the estimate is not `proved`. The tools enforce it from rules 13 (pull request #1158): `Facts.bound` in `tools/abi_facts.py`, compared by both proofs and by the emulator test, which is inconclusive where the runs differ only in a register the bound holds and the estimate does not |
| **The verdict re-judge is switched on for pull requests only** (owner, 2026-12-09, R2-4; changes the 2026-12-03 "off" for that half) | The re-judge runs when a pull request changes verdict rows (`data/equivalence.csv`) or the proof tools, on the rows it adds or changes. The nightly re-judge stays off. Not switched on yet: it follows the proof fixes (R2-21 and the rest of the second review's proof step), so that it judges under the corrected rules. Since 2026-12-10 (the step-4 pull request of the second review) each half has its own repository variable: `SELF_HOSTED_EQUIV_PR` (the rows a pull request adds or changes, failing closed past 12, when a full re-judge by hand is required; and 4 unchanged rows, sampled by its merge base and number, when it changes a proof tool; never the whole table) and `SELF_HOSTED_EQUIV_NIGHTLY` (a seventh of the table each night); setting the first to `true` carries out this decision. The variable `SELF_HOSTED_EQUIV` is no longer read |
| **A `proved` row may stand with a cross-check that did not complete** (owner, 2026-12-09, R2-18) | The proof alone grants `proved`; the emulator cross-check can only withdraw it, and a bounded emulation that ran out of time or memory measures the machine, not the code. Such rows are listed apart in reports, so they can be run again with a larger budget. Since 2026-12-10 the table says it in two columns, `proof` and `crosscheck` (`pass`, `inconclusive` or `not completed (<why>)`), and `tools/progress.py` lists the rows whose cross-check did not complete |
| **Two rejected mutants suffice for a small function body, where it calls no helper of its own file** (owner, 2026-12-09, R2-17) | The emulator's coverage requirement for a `behaves` verdict takes two rejected mutants instead of four for a small body, only when the body calls no helper defined in its own file; a body that is a call to such a helper keeps the full requirement, because the helper holds the logic the inputs must notice. Since 2026-12-10, RULES 14: `Gate.small_body()` requires that `own_file_helpers()` can show the function uses nothing its file defines. The test is fail-closed by construction: any word of the function's declarator or body that the file defines (a function, function template, macro, class, struct, union, enum, type alias or lambda variable) withholds the exception, and so does any `operator` defined in the file. It may withhold the exception from a body that deserves it, never the reverse. Helpers in included headers are not looked at yet |
| **A generated family's sampled reads are counted all together** (owner, 2026-12-09, R2-6) | For each family and generator release, the functions sampled and failed over all reads are counted together and an upper bound on the failure rate is reported, in place of the latest read's verdict alone. After a failed read, no re-read counts until the generator or its data changes. Each read's seed is drawn once, so a read cannot be repeated until it passes |
| **The M last-mile line is parked** (2026-12-04, by the pilot's own stop rule) | The pilot (#911 the tool, `prepare.py --from-src`; #913 the landing) ran Sonnet jobs from `NON_MATCHING(functional)` texts already in `src/`. It stopped at the stop line after 24 of 40 jobs: 1 model match, $8.22 API-equivalent per matched KB against the $5.00 line (the permuter matched one more `order` result). Recurring causes: stack slots merged that the original keeps apart, an index loop where the original walks a pointer, a member's address kept in a register, compare-chain order, the store order of adjacent fields |
| **The first similarity-ordered Sonnet wave, and what the kit owes before the next** (2026-12-04) | Wave 1 (#914, 40 jobs on 1-2.5 KB functions by `prepare.py --order nearest`): 1 match and 3 verified equivalent landed, 5,528 bytes; 4 more byte matches were held for ceilings and landed in #915 and #916. Showing workers the prior draft made no measurable difference (treatment 3 matches of 25 jobs at $1.11 per matched KB, control 2 of 15 at $1.30). Kit fixes owed before the next wave: `coord.py file` grades drafts where the workers' relative includes do not resolve; `build/lean/registers.txt` is written with CRLF ends, so `permute.py` skips its entries; `coord.py land` leaves the matched function's old draft in `drafts/`; `worker.md` must say to read the target file before the first Edit |
| **A large-function probe is queued** (owner, 2026-12-04: "Queue a large-function probe for after this round of runs.") | After the current round: a $50 probe of functions of 4 KB and larger, their unmatched helpers first |
| **Bounded any-kind sweeps; that band is not swept again** (2026-12-04) | `equiv_test.py` gained per-function limits (#912), used at `--max-memory-mb 6144 --max-seconds-per-function 1200`; a function stopped at a limit gets an unrecorded `inconclusive`. #918 swept the 304 drafts no earlier sweep had judged (the largest; 6 `behaves`) and the 265 minors with no verdict row (4 `behaves`, 35 fail, of which 31 were relabelled major, 218 inconclusive). The yield is low and that band is not worth sweeping again; the 13 minor fails that differ in a value are real bugs to fix |
| **`check.py` verifies a function's own jump tables and a sound subset of inline-helper statics; every branch must record its statics** (2026-12-05, #922) | Done under the standing approval of 2026-12-04, with no ceiling raised: 151 jump-table references and 610 static references (83 objects) are verified, recorded in `data/inline_statics.csv`. A static stays unverified when several distinct symbols or a named global share its original address, or when one function names it (7,966 references to 2,674 objects with a single user; 15,232 to 1,642 objects at a shared address). **Consequence for every branch:** a branch whose matched functions name a function-local static must merge `main`, run `check.py --update` and commit `data/inline_statics.csv` (and `data/reloc_ceiling.csv`), or CI fails with a `STATIC` "not recorded" line. Open follow-ups: `followups.md`, item (p) |
| **Ceilings the coordinator raised under the standing approval** (2026-12-05; owner's approval of 2026-12-04) | All `unresolved`, all guards and statics of inline helpers, each reference at the address `data/inline_statics.csv` records and each unverified for `shared address` only. #925 (lean wave 2): 0x7100329f74 30, 0x7100403c5c 31, 0x71004ec714 25, 0x7100992c0c 50, 0x71009b2170 28, 0x71010d9a1c 38 (helpers `UnkAll_SpitSend`, `UnkNone_SpitSend`, `GameManagerIdTable`, `UnkMaskOf<UnkMusicMaskTag>::All` and `::None`). #926 (the held twins): 0x7100df63a4 7 (`ScriptId_7100df63a4()`), 0x710103693c 3 (`PresetIds_l036fb8()`); 0x710109f610 needed none, since its one jump table is verified. #928 (lean wave 4): 0x7100582680 47 (`UnkAll_SpitSend`, `UnkNone_SpitSend`, `RequestHash_l582680()`). #931 raised none. #937: 0x7100b23090 4 (guard 3 and static 1 of the inline `base::global::EnsureStringPool()`, guard 0x7101d471f8, static 0x7101d47110, shared with the lifted code's copy of the helper). #941: 0x7100d55920 4 and 0x7100d55b80 4 (guard 3 and static 1 of the inline `NoContact()`, guard 0x71726a4780, static 0x71726a4778), 0x710112a558 5 (guard 3 and static 2 of the inline `Kind_COLLISION()`, guard 0x71726a47c0, static 0x71726a47b8). #936 raised none: it landed two held drafts by settling their declarations |
| **Held for the owner: 0x710049a664** (2026-12-05, #928) | It byte-matches (CChozoWarriorAIComponent's melee camera, 1,104 bytes) but is filed in `drafts/` as a match, because 16 relocations are unchecked against a ceiling of 0. Only 5 of them (GOT references to the guard of the inline helper `MeleeCameraId_l49a664()`) are in the standing class. The other 11 are not: 9 references to the function's own two local `CStrId` statics and their guards (local binding, each at one consistent address, each guard 8 bytes after its variable), and 2 GOT references to `base::global::CStrId::~CStrId`, the destructor the two static initialisations register. Raising its ceiling needs the owner's word. Since #940 the two destructor references verify, so 14 are unchecked: 9 to its own local statics and their guards (outside the standing class) and 5 to the inline helper's guard; it stays held (#941). Since 2026-12-08 its own statics and guards are in standing class (iii) ("Relocation ceilings: two more standing classes", above): the coordinator may raise its ceiling once each site passes that class's checks |
| **0x7100d54d78 stays a proved minor** (2026-12-05, #941) | The `MoveBy` edit that matched its two siblings matches it too, but it also references the vtable of the file-local class `UnkLocalQuery` through the GOT, and `data/vtable_addresses.csv` records a vtable only when three source files agree; only this file reaches it. Its matched siblings 0x7100d54a08 and 0x7100d54bc0 hold the same reference under older ceilings (5 each). A verifiable name for a file-local class's vtable is a tool change, not a ceiling raise |
| **Inline special members are verified through a table, not a name** (2026-12-05, #940, #942) | `data/special_copies.csv` maps an inline constructor's or destructor's symbol (C1/C2/D1/D2 only) to the matched function that is its out-of-line copy; `check.py` resolves a reference to it only in an object that defines the weak copy, when that copy byte-matches the recorded function with all its own relocations checked and the function is `O` under the recorded name. A declaration label or a `data/names.csv` name would make every unit's weak copy a definition of the address (a `DUPLICATE` per object). Two rows: `CStrId`'s destructor (0x710000051c, #940: 63 hand-written ceilings lowered by 132 references, generated 28,089 to 27,372) and `CFilePathStrId`'s (0x7100000c7c, renamed `CFilePathStrId_Destroy`, #942: 35 references in 19 functions). Not added, since the objects reference the D1 of a destructor declared out of line and define no copy: `CClass`, `CPointerType`, `AttributeKey`, `UnkReflRegistry`, `CType`; and `UnkIdTable`, `UnkStrIdTable<...>` and `UnkReflSingleton` share one slot and one unmatched target, 0x71000407f0 (listed at 95,944 bytes). Each new row needs its own evidence |
| **The minors' last mile: clue recipes, a triage and a stop rule** (2026-12-05, #934, #935, #938, #939) | Reading the permuter's 13 unnatural matches as clues matched all 13 in natural form (#934). Without a permuter text, on the diff alone: 8 of 24 on the easiest minors (1 to 4 differing instructions; #935), then 8 of the other 104 in that band (2 of 52 in #938; 6 of 52 in #939, 3 landed and 3 held on relocations, 2 of those landed in #941). The method (#935's recommendation, used by #938 and #939): triage first and spend attempts only where a load, a select, a comparison, a parameter type or a store pair can move; skip a difference that is only a commutative op's operand order on register values, only the order of independent stores, or inside a shared inline (#938 and #939 also skipped loop-latch order, argument copies into callee-saved registers and register choice with nothing to move); at most 3 graded attempts a function (nothing in #935 matched after its third failed attempt); stop the pass after 15 tries in a row with no match. Minors with 5 to 9 differing instructions are untried |
| **The large-function probe: large functions are parked as model work** (2026-12-05, #924; owner queued it 2026-12-04) | Four Opus workers on the four status-U functions of 4 KB or more, $34.01 of the $50 cap; none reached matching or proved, and no large function landed functional (one 244-byte helper did). Two came within a junction of the original (0x710080d4a0 at 99.9% of opcodes in order, 0x7100e68f44 at 99.3%) for $7 to $9 each. By the probe's rule, large functions wait until the lean line is spent and generators have taken the table-shaped ones. The limit is the last mile (register allocation and block placement) plus `equiv_test.py`'s reach into guarded-static slow paths, not size |
| **The lean line, waves 2 to 5; ordering by `lined` rank, and the line is parked again below 0.4871** (2026-12-05, #925, #927, #928, #931) | Workers' dollars per matched KB: wave 2 (#925), 7 byte matches of 40 jobs, 9,716 bytes, $1.17 by the kit's count of 6 ($1.05 with the seventh, which `file` graded after the worker's budget ran out); wave 3 (#927), stopped after 20 jobs with no byte match and 1 proved (1,036 bytes), $3.40; wave 4 (#928), 4 of 40 (5,440 bytes; 3 landed, 1 held), $1.74; wave 5 (#931), 2 of 40 (2,196 bytes), $5.51. Wave 3 ordered by prior-draft similarity and matched nothing in 20: the coordinator's mistake, since a recorded similarity does not mark a near match (four of its top eight differ only in where the original lays out function-local statics, which no source form changes). Going down the `lined` ranking paid 7 of 40, then 4 of 40, then 2 of 40. Wave 5 ended over the $5.00-per-matched-KB stop line (the queue was already empty, so no job was withheld), so the line is parked again below the `lined` score where wave 5 stopped (0.4871) for the 1 to 4 KB band. The stop line itself is unchanged. Better uses named by wave 5: its near misses to `equiv_test.py --any-kind` and the permuter, or smaller bands |
| **Lean kit fixes of 2026-12-05, and what the stop line counts** (#920, #929) | #920: `coord.py file` rehomes the worker's relative includes before grading (a text that does not compile prints `FILING FAILED`), `registers.txt` has LF ends, `land` retires the matched function's draft, `worker.md` says to read the target first. #929: `--ended` rebuilds a missing result from try.py's count (requeue once, then give up); a unit-named draft keeps its name through filing and `promote`; `prepare.py --order given`; a malformed `drafts/INDEX.csv` row is refused at read; `permute.py` writes its best closer text to `build/permute/<addr>.closer.cpp`. The stop line counts exactly what it counted before: the numerator is the API-equivalent dollars of every transcript tied to the queue (the coordinator's included, when its transcript names the queue's functions), the denominator the KB of entries whose status is `matched`. A draft filed as a match but not landed, and a match rebuilt by `--ended` before `land` grades it again, are not added to the denominator; the new figures sit beside the line on labelled lines |
| **`equiv_test.py` models the guard runtime** (2026-12-05, #930) | `__cxa_guard_acquire`, `__cxa_guard_release`, `__cxa_guard_abort` and `__cxa_atexit` are modelled in the emulator, and the search gives each guard both states and a lost race. RULES is 12 only for the guarded addresses; `data/equivalence_kept.csv` is a fail-closed allowlist of the 852 addresses whose rules-11 rows stay current, and a rules-11 row anywhere else is stale. All 19 proved rows were re-confirmed (18 symbolic, 1 walk); of 45 `behaves`, 41 stayed and 4 lost `behaves` (inconclusive on coverage, not a difference) and went back to `drafts/`: 0x7100846ec0, 0x7100c99be8, 0x7100fc1cd8, 0x710038ce9c. 0x71009868dc's draft now fails (a real difference) and 0x7100e68f44's draft is inconclusive in under a second (unresolved static, where it ran to the 1,200 s limit) |
| **Permuter sweep over every registers-or-order near match** (2026-12-05, #932) | 554 tried (98 minutes, 12 jobs, 1,500 tries each): 17 matched (3.1%), 4 landed (0.7%). By differing instructions at the start (tried, matched, kept): 1 to 2 (116, 4, 2); 3 to 4 (75, 3, 1); 5 to 9 (141, 4, 1); 10 to 23 (134, 5, 0); 24 or more (88, 1, 0). Candidates starting at 10 or more differing instructions cost over half the wall time for no kept match; they match by adding temporaries. 13 matches were not kept (unnatural forms); their texts are untracked scratch. The follow-up read those 13 as clues and matched all 13 in natural form (#934; the row "The minors' last mile" above) |
| Status codes from **zeldaret/botw** (`O m M W U L`), derived by `tools/check.py` | No hand-edited outputs; `O` regressions fail the check; `L` is never overwritten |
| **No pull request loses a match** (owner, 2026-11-16, approved during the rule freeze) | #482, committed from a stale tree, reverted #477 and set `fn_7100e984a4` back to `U`; `check.py` passed because it compares a branch with its own statuses. `tools/lost_matches.py` (policy workflow, hosted, under a second) fails a pull request whose merge leaves any function that is `O` on the base branch not `O`. An intended demotion is a row the same pull request adds to `data/demotions.csv` |
| **A match includes its relocation targets** (2026-10-24) | `asmdiff` masks relocated fields, so a function was `O` with the wrong pool or callee; two such slips were found by hand. Generated files are reported only until their generators are fixed |
| `L` for `nn::atk`, SDK, runtime, Lua stdlib, dlmalloc | Library code isn't game progress. Until 2026-11-11 `nn::atk` was also to stay undecompiled; see the next row |
| **`nn::atk` is decompiled, as its own library** (owner, 2026-11-11; replaces "stays undecompiled") | The goal is no translation layer and every function hand-written, so lifting it could never be the end state, and a replacement player could only be tuned by ear where a decompiled library is checked byte for byte. It follows the MusyX precedent (`docs/references.md`). The port writes `nn::audio` (149 imports) over a PC mixer. Size on 2026-11-11: 1,152 `L` functions from 0x71012046c0, 0.17 MB, median 68 bytes; game code calls 188 of them directly. Its functions keep `L` and get their own progress line, apart from the game's. Not yet done: that line, a home for the sources (the batch files under `src/atk_id/` belong there), and names for the 872 unnamed functions |
| 30–60 minute time-box per function, except reflection boilerplate | Owner-approved matching standard |
| Function list split per MiB; CSV statuses regenerated, never hand-merged | 1 MB pre-commit limit; parallel streams |
| objdiff per `src/` unit with synthesized targets; whole-binary and boot-slice progress from the CSV | No byte-identical relink is possible on Switch |
| Lua, dlmalloc, one libc++ `__sort` from upstream source (approved) | Open source; identified by diffing |
| `nn::` declarations from **open-ead/nnsdk** as a submodule | Community headers, no license: referenced, never copied; the port must not depend on them without asking |
| Generated code (reflection, statics, clones, tables, lifted) is regenerated, never edited | Thousands of instances of one template; byte-identical by construction |
| **Hub-first work order, canonical headers, files by unit** (2026-10-24) | The remaining `U` is typed game logic; per-file declarations (382 conflicting signatures) can never link; the port needs one program |
| **Generators in maintenance** (2026-10-24) | `U` under 256 B is 0.9 MB; the lifter's byte-identical mode is at its limit (journal, item 1) |
| **Handoff split into state and journal; self-hosted check job** (2026-10-24) | Every session read a 28k-token log; 178 PRs in six days at a median of 10 functions and 3 minutes to merge |
| **No minimum pull request size; no phase prefix** (owner, 2026-11-14; replaces "PRs of 30+ functions") | The audit of 2026-11-14: most PRs merged within 90 minutes and nearly every one was "Phase 4.7"; the floor did not match one-class layout batches |
| **Class getters declared once in a generated header** (`UnkClassGetters.h`, 2026-10-24) | 243 hand files declared getters locally as `void*`; the CSV knows every getter, so the header needs no game data and never drifts |
| Route to a running build: **Route B** (`docs/PORT_PLAN.md`, 2026-10-24) | One program now, lifted code as a bridge that matching replaces; the port lives in `port/` on `main` |
| **Vulkan first; shaders compiled to SPIR-V at build time** from the user's dump (owner, 2026-10-26; `docs/PORT_PLAN.md` decision 3) | NVN's object model maps onto Vulkan, the binding layout is already worked out for it, and it runs on all three systems; the sources need the NVIDIA-only `GL_NV_gpu_shader5` under OpenGL. A build step (`tools/bshdat.py --compile`) keeps a compiler out of the executable; its output stays local game-derived data |

### The rules in `CLAUDE.md`, with their reasons

`CLAUDE.md` was cut to the rules on 2026-11-14 (owner, in the audit of what slows progress): it loads into every
session and every batch worker. Each rule's reason and the owner's words are here.

| Rule | Reason |
|---|---|
| **Purpose** (owner, 2026-11-05) | A tool for the community's understanding of a game they already own: speedrunners reading the real code to find new methods, developers making mods that would otherwise be impossible. Deliberately different from the static recompilation "Metroid Dread Recomp": no translation layer in the product. The project hosts no keys, ROM or filesystem and never hands them to a user, to stay clear of piracy |
| **Completion and the proof tiers** (owner, 2026-11-11) | Decompilation is complete when every function of the game is hand-written, readable and proven equivalent, measured over all the game's code (`L` excluded). Generated code is a stepping stone. Tier 2 counts because a permuter, not model attempts, is what turns a registers-only difference into a match; `tools/permute.py` matched about one in nine on 2026-11-12 |
| **Tool-written code counts; the metric is readable and matching** (owner, 2026-11-17, during the rule freeze; replaces "hand-typed" in the row above) | "Work written by a tool counts as 'hand written.' The goal is to translate the code to a readable format." Of the 79 points missing from complete, about 50 already match as generated code (reflection 4.56 MB, lifted 2.18 MB, clones 1.29 MB, tables and statics 1.14 MB), so the work on them is the generators' output, class layouts and names. Origin stops mattering and two tests do the work: the bytes are proven and the text reads as source. A tool-checked floor alone would be met by our own generators without the code reading any better, so a generated family also gets a sampled read (20 random functions per generator release). Strict and loose figures are kept apart because under the strict one every function waits on its hubs' names. `tools/progress.py --quality` reports both under its table, without changing it: the finished functions whose names are loose and strict, tested on each function's own text (by file where it cannot find the definition); per generated directory, the matching functions whose file has no placeholder ("clean, not yet read"); and those a family's passing read covers. Each sampled read is a row of `data/family_reads.csv` (`family,scope,generator_commit,date,sample_size,verdict,reader,notes`; `scope` is a path glob or a list file of globs and addresses; a family's latest row decides, pass or fail). The finished figure plus "read and passed" is printed as this metric, beside the finished figure, which keeps its label; which is the headline is the owner's choice |
| **Only a proof grants "verified equivalent"** (owner, 2026-12-01, answering yes to "only proofs grant verified equivalent") | Seven adversarial review rounds (2026-12-01 to 12-02, #830 to #854) attacked the emulator test and the two static proofs. The emulator test was broken in each of rounds 1 to 3 (a load moved across a call, stores moved across loads through pointers that overlap at other offsets, a local escaped in an earlier call, among others); after fixes, both proofs held in round 7. So tier 2 is a `proved` verdict of `tools/equiv_test.py`: the register-renaming walk (`tools/dread/renaming.py`) or the symbolic proof (`tools/dread/symbolic.py`), each cross-checked by the emulator test, which a proof never overrides. A pass of the emulator test alone is `tested`, tier 3 with a figure of its own, and does not count as done. The proofs assume, beyond their own checks, that capstone decodes operands rightly, that callees follow AAPCS64 and are deterministic, that `abi_facts` knows each function's argument and result registers, that no other thread observes the order of plain accesses, and that code is entered only at a function's entry with an address formed outside the body staying within the object it names (no pointer in data into a body: `tools/tests/test_renaming.py` `InteriorPointers` checks that on the dump); the modules' docstrings list every assumption. A change to either proof's logic raises `RULES`, so every row is judged again under it. Since 2026-12-03 (review item V3) a committed verdict is not taken on trust: the self-hosted check judges every `proved`, `tested` and `behaves` row again each night, and a pull request's run the rows it adds or changes, and fails on a worse verdict (`tools/equiv_audit.py`; `docs/maintaining.md`, "The nightly re-judge"); and a row's digest covers, besides the function's bytes and what its relocations name (strings and constant-pool entries by content), every other read-only range of our object it refers to: jump tables, lookup tables, constant objects, tables of pointers |
| **An oracle pass is not done** (owner, 2026-11-17) | A byte match proves the source has the original's structure (the same inlined helpers, templates, types and loops); the P-code oracle runs sampled inputs (median coverage 87% on the boot slice) and cannot see a path no input takes. A lift is machine code transliterated, and with better names it is cleaned decompiler output, which "our own code only" keeps out. So done stays a match or a verified registers-only difference, and oracle-verified is a separate figure that decides what the port runs: a readable draft that passes replaces its lift and still owes a match. Expect 5 to 10% of functions to end as tier 2 (an estimate, from how sensitive Clang's register allocation is), which is why the permuter and the equivalence test matter |
| **The port is on hold until 95% of the code matches** (owner, 2026-11-17, during the rule freeze; it removes work, it adds no gate) | The owner asked whether the port build slows the decompilation. Its checks do not: the port sweep is part of the hosted `compile` job (about 3.5 minutes, beside the other checks, not on the owner's runner) and the boot run has been by hand since 2026-11-12. What the port cost was the order of work (hubs along the boot path first, which is what the port needs, not what is cheapest or unlocks most), thread time on traps, graphics and Windows that moves neither matched nor finished, and the exception that kept a non-match in `src/` when the port needed it. The sweep stays because it proves every source compiles for a second compiler and target, and a port left to rot costs more to resume than three minutes a pull request. Given up until then: running the game as the one whole-program test of behaviour; a byte match is the stronger proof per function. 95% is the owner's threshold on the suggestion made in the thread |
| **Behaviour, then readability, then bytes** (owner, 2026-11-13) | "Byte matching and readable are two different qualities but both are needed. Identical behavior but byte mismatch are okay for a later date"; "The project will not be considered to be absolutely done until the decompilation functions identically and is human readable" |
| **Faithful first** (owner, 2026-11-13) | "We want faithful to original above our invented rules." Precedent: `src/game_lo/fn_7100219588.cpp` reads two locals the original also leaves unset rather than setting them |
| **No assembly in commit messages or PR descriptions** (owner, 2026-11-14) | They are as public and as permanent as a tracked file |
| **Inferred names** (owner, 2026-11-14) | Readable names are part of readable code. A real name from RTTI, reflection or strings replaces an inferred one when evidence turns up; `tools/rename.py` keeps the map, the function list and every hand-written use in step |
| **`REFS` notes on minor functions** (owner, 2026-11-12) | A minor function that calls something else is not the same behaviour unless the note says why it is harmless |
| **Drafts for unverified work** (owner, 2026-11-13) | A non-match in `src/` claimed behaviour nobody checked; the machine test's first run found four real bugs in functions marked minor by hand. The non-matching functions already in `src/` stay |
| **Code no developer would write; no `goto` to force a match** (owner, 2026-11-14) | From zeldaret/botw's `AGENTS.md`: a match whose text no developer would write still holds the compiler's work, and a helper found once repairs every caller |
| **No unset values** (owner, 2026-11-13) | A text that reads an unset local has no behaviour of its own; the compiler may make anything of it, the original's bytes included, so its match proves nothing |
| **One declaration per shared symbol; the type ratchet** (2026-10-24, 2026-11-12, 2026-11-13) | The port links one program, and per-file declarations (382 conflicting signatures once) can never link; the agent runs of 2026-11-09 to 11-11 doubled the copies in two days |
| **A layout batch is one class** (owner, 2026-11-13) | One layout per object, settled where the object's own code is; bulk moves of copied types were declined |
| **Bulk runs: the hold and its lifting** (owner, 2026-11-11; lifted 2026-11-14) | Held after the runs of 2026-11-09 to 11-11 doubled declaration copies; lifted once CI gates blocked that damage and the 40-function test showed shared headers gave no gain. Workers take several functions each because a worker's start-up of about 100,000 tokens made the pilot cost 736,000 a match |
| **Rule freeze** (owner, 2026-11-14, until 2026-11-28) | From 2026-11-12 to 11-14 about 52 PRs merged and 32 functions matched; 16 of those PRs changed no source. Most new rules brought a tool, a gate and doc text |
| **Who merges** (owner, 2026-11-11) | The coordinator merges on green checks; `--admin` also skips the required checks, and the last-push approval it once bypassed is off |

### Toolchain (the owner's machine)

Python 3.12 in `.venv` (`lz4`, `mercury-engine-data-structures`, `capstone` 5.0.7 (pinned: the proofs refuse
another version, `tools/dread/capstone_pin.py`), `pyelftools`, and `pyghidra` from
Ghidra's bundled wheels); JDK 21 (Temurin) with Ghidra 12.1.4 at `%LOCALAPPDATA%\Programs\ghidra_12.1.4_PUBLIC`
(headless: `support\analyzeHeadless.bat`); CMake 4.4, Ninja 1.13, LLVM/Clang + lld 23.1.3 for inspection; the
project compiler, upstream Clang 9.0.1, from `tools/fetch_toolchains.py` (`%LOCALAPPDATA%\dread-decomp\toolchains\llvm-9.0.1`;
on macOS the x86_64 build under Rosetta 2 in `~/Library/Caches/dread-decomp`, untested on hardware;
paths in `tools/hostenv.py`), flags `-O3 -mcpu=cortex-a57 -fPIC -fasynchronous-unwind-tables -mno-implicit-float
-ffunction-sections -fno-strict-aliasing -std=c++1z -fno-rtti -fno-exceptions` (`tools/buildcfg.py`, evidence in `docs/compiler.md`); objdiff 3.8.2 GUI and CLI in
`%LOCALAPPDATA%\dread-decomp\tools\`. Shells opened before an install may need PATH refreshed from the registry.

## Known issues and gotchas

- **Linux:** identical results with upstream clang+llvm 9.0.1 (see Rebuilding). **Windows PATH:**
  shells started before the toolchain install may not see `cmake`/`ninja`; use `.venv/Scripts/python`
  and absolute tool paths, as the scripts do.
- **Ghidra project lock:** only one process can open `build/ghidra/<ver>/dread.gpr` at a time.
  `tools/ghidra/decompile.py` fails from a worktree under `.claude/` (Ghidra rejects a path element
  starting with a dot): run it from the main checkout.
- **Worktrees:** `tools/worktree_setup.py <path> [--new <branch>] [--oracle]` gives a worktree the untracked
  inputs it needs (`.venv`, `orig`, `build/recon`, the Ghidra export, the submodules) and grades a known match.
  By hand on Windows: a new worktree needs `orig` and `build` linked to the main checkout's.
  Git Bash's `ln -s` silently copies them (12.6 GB, 2026-10-26) unless native symlinks are on; make
  junctions instead: `cmd //c mklink /J orig <main>\orig` (and `build`).
- **`.claude/` comes from the main checkout:** Claude Desktop worktree sessions load settings, agents, skills
  and hooks from the main checkout, not their worktree; fast-forward it after merging anything under
  `.claude/` (`docs/maintaining.md`, "Merging a pull request").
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
  their guards that fail the conditions above, vtables by class name, destructors referred to through the GOT,
  other names that are not address-based), lookup tables outside the constant pool and other local data, wide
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
  with `--write` after `check.py` when vtable references change). The unchecked count is a ratchet since 2026-12-01
  (`data/reloc_ceiling.csv`, per hand-written function and kind, generated sources as one total): a rise
  prints `UNCHECKED <addr> <name> <kind> <n> > ceiling <c>: <use> <target>, ...` and fails `check.py`;
  give each named target a name that resolves to its address. `check.py --update` only lowers the ceiling;
  `--raise-reloc-ceiling <addr>` raises it, for a target that cannot carry an address and that `check.py`
  does not verify, and only within the owner's standing classes ("Decisions made", relocation ceilings,
  2026-12-04 and 2026-12-08: an inline helper's static or guard, the function's own jump table, its own local
  static and guard, its own switch value lookup table, each on that row's checks): the coordinator runs it,
  never a worker, with the class and evidence of each reference in the pull request; anything else goes to the
  owner. Since 2026-12-09 the self-hosted check also fails when the committed `data/reloc_ceiling.csv` or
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
- **`check-local.yml`** runs `check.py` on the runner `dread-pc` for every PR from this
  repository (`SELF_HOSTED_CHECK` is set; `docs/maintaining.md`), and `abi_facts.py --check-result-used` when
  a PR changes the modules that check loads (`ABI_PATHS`). A fork's PR skips it (counts as
  passing), so fork PRs still need a local `check.py`. It also runs `fnlist_check.py --version`, the function
  list against the dump, and with `--derived` the list regenerated and compared when a PR changes the generator
  or its inputs (`FNLIST_PATHS`); the hosted `policy` job runs `fnlist_check.py --base` (`docs/maintaining.md`).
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
- `fn_710083ecf8` needs `fmin` + `b.lt` where Clang emits `fminnm` + `b.mi`; it may be a shared
  math helper.
- `tools/gen_reflection.py` needs the project compiler (it verifies candidates by compiling them);
  its output is deterministic. Generated sources contain the string literals the original uses.
- In the Windows Bash tool, heredocs can lose backslashes; write patches to Python sources with
  the Edit tool.
