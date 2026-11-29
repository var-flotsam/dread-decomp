# Journal: session and batch log

History of the Phase 4 work, moved out of `docs/HANDOFF.md` on 2026-10-24 so that the handoff holds only
the current state. Since 2026-11-16 the entries come from pull request descriptions: a branch does not edit
this file; the merging session runs `tools/journal_sync.py`, which puts each merged pull request's "What this
changes" at the top of the "Session log" (newest first), and adds each matching finding worth reusing to the
index. Nothing here is edited after the fact except to fix a link.

**Two files.** A tracked file may not pass 1 MB, so on 2026-11-28 the entries through 2026-11-22 and the work
log by stream moved, unchanged, to [`JOURNAL_through_2026-11-22.md`](JOURNAL_through_2026-11-22.md). This file
keeps the findings index and the entries from 2026-11-23 on; search both.

## Findings index

Matching findings worth reusing, by topic. Each line links to the entry that records it. A link to the session
log, or a "work log item", whose entry is not in this file means the same section of the older file.

**String ids and pools**
- `UnkStrIdBase` with `CStrId`/`UnkStrId` on top; refcount as a union member so the decrement reloads: [work log item 0](JOURNAL_through_2026-11-22.md#work-log-by-stream-through-2026-10-23), "Matching notes".
- Which pool a file names must be checked, not assumed (`check.py` now does): [Matching does not check relocated targets](JOURNAL_through_2026-11-22.md#matching-does-not-check-relocated-targets).
- A move-assign re-reads the pool for the other's empty string; a file path id keeps the pool read: [batch 16](JOURNAL_through_2026-11-22.md#slice-1-near-copies-batch-16).
- Lazy id check must be a pointer compare (`data == &pool->empty`): [Inventory string and projectile models](JOURNAL_through_2026-11-22.md#inventory-string-and-projectile-models).
- Reading an id's text counts the read (`++data->reads` at +0x44, a union member so the id reloads): use `id.Text()` / `UnkStringData`, never a private view: [Pooled string data laid out once](#session-log-newest-first).

**Vectors, arrays, lists**
- `UnkVector`: trivially copyable elements by `memcpy`, others moved one by one, 32-bit counter; `Insert`'s append path is `PushBack`'s shape: work log item 0.
- `Reserve` must be `always_inline` or copies become 4-byte tail calls: [batch 12](JOURNAL_through_2026-11-22.md#slice-1-near-copies-batch-12).
- A list passed as a reference parameter lets the step load before the first capacity test; each branch pushes its own last value: [Hash lists by height](JOURNAL_through_2026-11-22.md#hash-lists-by-height).
- List fields as union members so they reload after node stores; `alignas(16)` for the stack slot: [Flag lists](JOURNAL_through_2026-11-22.md#flag-lists).
- An array of non-trivially-destructible members becomes a loop: declare separate members: [Link groups](JOURNAL_through_2026-11-22.md#link-groups).
- Owning-pointer arrays whose count reloads after each slot store: write the slots as raw words; grow loops walk by pointer with a 32-bit counter beside a 64-bit index: [port functions round 1](#session-log-newest-first).
- A parse context belongs in an inlined helper (its alloca takes the frame's top slot); per-branch `always_inline` copies give tail-merged duplicates: same entry.
- An empty-element loop that should widen its counter and compare it with a 64-bit `i + 1`: `s32` counter, `!=`, `u64 n = i + 1` shared with the reserve: [port functions round 3](#session-log-newest-first).

**Iterators and iterator values**
- Elements copied member by member need a user-written move constructor; `flatten` wrappers reproduce inlined template moves: [batch 15](JOURNAL_through_2026-11-22.md#slice-1-near-copies-batch-15).
- 64-bit keys only match through a key struct with its own `operator!=`: [batch 14](JOURNAL_through_2026-11-22.md#slice-1-near-copies-batch-14).
- Counted references copy as "null, then assign" with the count in a union: [batch 16](JOURNAL_through_2026-11-22.md#slice-1-near-copies-batch-16).

**libc++ sorts**
- Sort through a minimal class iterator (`UnkIter`) to fix pointer walks, inlining and unsigned halving; internal comparators inline `__insertion_sort_3`: [Sort through a class iterator](JOURNAL_through_2026-11-22.md#sort-through-a-class-iterator) and [Above 2 KB](JOURNAL_through_2026-11-22.md#above-2-kb-outside-the-six-hand-slices-srcgame_s7-2026-10-21).

**Copy constructors and assignment (record layouts)**
- A defaulted `operator=` shows the layout: memcpy runs are plain fields, interleaved copies are wrapper types, an uncopied 8-byte gap is a vptr: [Copy-assignment of property records](JOURNAL_through_2026-11-22.md#copy-assignment-of-property-records).
- Vptr stores of a middle base survive only when an untyped copy follows: same entry.

**Static initialisers and tables**
- A function-local static sits at a distance from its guard that depends on the unit's other statics, so such a function matches only in a file that defines them all in order; 7 of 18 near-miss failures were this (session log, #637).
- Why: GlobalMerge puts a unit's internal statics (function-local statics and their guards included) into one block sorted by size, same-size statics in source order, so a guard-to-object distance is the size of everything sorted between them. An unused placeholder static is dropped, so a static is reproduced only by writing the function that owns it; find owners by scanning main for every function that names an address in the block (`data_map.py`'s `named_addresses`, then base-plus-offset loads and stores). Statics that cannot share one block also show where a `tu_map.py` unit boundary is off (session log, #644).
- Each vector of ids built from a list sits in its own immediately called lambda; lists of one length in a unit need one element type; packed 4-byte-aligned struct when a u32 precedes the ids: [Above 2 KB](JOURNAL_through_2026-11-22.md#above-2-kb-outside-the-six-hand-slices-srcgame_s7-2026-10-21).
- Header ids built "sources first", enum converters local to the unit (`visibility("hidden")`): [batch 13](JOURNAL_through_2026-11-22.md#slice-1-static-initialisers-batch-13).
- Giant table functions are generated (`tools/gen_tables.py`); the id table's destructor still differs in register allocation: [Giant functions](JOURNAL_through_2026-11-22.md#giant-functions-probe-2026-10-21-cloud-thread-biggest-functions-probe).

**Reflection attributes and registration**
- `AddField` takes the name by value; `Add` by const reference as a {type, ptr} temporary; struct-typed defaults and `CVector2D` globals copied member by member: [Field registrations the reflection parser stopped at](JOURNAL_through_2026-11-22.md#field-registrations-the-reflection-parser-stopped-at).
- Collection types are globals built by static initialisers, all reached through the GOT: [Collection-type registration](JOURNAL_through_2026-11-22.md#collection-type-registration).
- A reflected field's attributes must each be their own statement, with the value's temporary materialized after the key call in the caller (no inlined setter, no chain): [One line per reflected field](#session-log-newest-first).
- A class's reflection functions can live in a namespace of the class's name: it mangles as the class's static members would, so they map to `T::refl_<role>` names with no address in the source: [Reflected classes in a namespace of their name](#session-log-newest-first).
- Generated class declarations (`tools/gen_classes.py`, `include/reflected/`): a reflected class is declared when the rule can spell every member type and nothing else defines or opens its name, and its reflection source then says `sizeof(T)` and `offsetof(T, member)`; every class but a root declares `~T() override;` out of line as its key function, so no unit emits a weak vtable. 1,068 classes, then 1,133, then 1,138; `gen_classes.py --rule` tallies what is left out and why, member types (`CRntVector<T>`, `CGameLink<T>`, enums) and nested types first (session log, #648, #706, #711).
- As a reflected member `base::global::CFilePathStrId` is 8 bytes with alignment 8: one line in `MEMBER_TYPES` declared 68 more classes (#648 had taken it for 0x10 and left its classes out) (session log, #706).
- The tunable manager, `base::tunable::CTunableManager`, is 0x58 bytes: the reflected dictionary `hashTunables` at +0x00 (allocator at +0x20), +0x28 unset by the constructor, a second dictionary of groups by name at +0x30 (allocator at +0x50). `base::tunable::CTunable` is 0x28 bytes with a `CStrId` category at +0x8 and `sName` at +0x10. Its constructor stays a plain function because one source passes it as a function pointer. A parent declared under a namespace-form subclass needs `DREAD_REFLECTED_CLASS_WITH_DECLARED_PARENT` (session log, #711).
- The reflection family's sampled reads (`data/family_reads.csv`): 12 of 20 failing, then 6 of 20 passing, then 14 of 20 after the shared pieces were named (the `CClass` constructor template and traits, `refl_TypeOf`, the attribute and field helpers); the allocator interface (`base::IAllocator`, inferred) and the tunable pair followed. Still failing: a pointer type getter under an `UnkRefl_fn_<addr>` tag, a reflected function registered through an `fn_<addr>` invoker with `CFunction`'s `field_0x..` members, and fields of a class not declared to its source, placed by bare offsets (session log, #684, #688, #695, #711).

**Transform nodes and math**
- `UnkXform` layout (4x4 matrix, angle 0x40, scale 0x4c, flags 0x58); the same memory viewed through two struct paths defeats alias analysis, so use one view per function: [hubs batch 2](JOURNAL_through_2026-11-22.md#slice-1-hubs-batch-2).
- Taking both ids by reference in a comparison keeps the owner load from being hoisted; a loop over a matrix becomes memcpy, so write `UnkCopyMatrix` out: [hubs batch 3](JOURNAL_through_2026-11-22.md#slice-1-hubs-batch-3).

**Switches and block layout**
- A clamp toward a target is two branches, each computing its own bound; every ternary form gives the wrong condition. A hand-written erase or lookup inside a body swaps compare operands that an inline helper with a matched sibling's text does not (session log, #637).
- Two calls to one callee on two paths: an early `return` after the first keeps them in separate blocks until the branch folder merges them (if/else merges them in the IR and the stores before them move): [port functions round 3](#session-log-newest-first).
- A 7 KB function compared block by block (per-block counts of loads, stores and arithmetic, then stored addresses and constants as sets) finds behaviour differences that a percentage hides: same entry.
- Write switch cases in the order of their bodies in the binary to get Clang's compare tree: [Above 2 KB](JOURNAL_through_2026-11-22.md#above-2-kb-outside-the-six-hand-slices-srcgame_s7-2026-10-21) (music volume overrides).
- `__builtin_expect`, `always_inline` and early returns do not change register allocation in long inlined destructor runs: [Exact copies of matched functions](JOURNAL_through_2026-11-22.md#exact-copies-of-matched-functions).

**Near copies**
- `tools/nearcopy.py` over the whole binary, then each original's definition compiled under the copy's name: 75 of 313 candidates at 80% or more matched as they were or with their own targets: [night round 1](#session-log-newest-first).
- A counter compared in 32 bits beside a 64-bit array index: a separate `u64` index for the destination: same entry.

**Lifter and generators**
- The reflection family's first sampled read failed (2026-11-23, 12 of 20, `data/family_reads.csv`): a token scan for placeholders is a floor, since placeholders reach a function through macros, inline helpers and `asm("...")` labels. Two worktrees' `check.py` runs collide in the shared `build/check` (session log, #634, #636).
- A lift the oracle can't judge because the original faults on every made-up input can be judged on a state the port captures at the trap (`port_link --capture`, `port/runtime/src/capture.cpp`, format "port-core"): [snapshots from the port](#session-log-newest-first).
- Alias, sort and copy rewrite rounds; "the generic lifter is near its limit": work log item 1.
- Semantic mode and its P-code oracle; four flat-mode bugs byte identity hid; the oracle's reach (mutation test): [port M1 step 3](#session-log-newest-first).
- Five hand-matching agents at once on address slices (about 15 functions per agent-hour); gen_lift must see macro, attribute and alias definitions: [round 27](#session-log-newest-first).
- Parallel agents in one checkout: file-disjoint steps, `trymatch.py --obj-dir`, one `check.py` at the end: [sixteenth session](#session-log-newest-first).
- Byte-mode argument pass-through (a lift names the registers its callee reads and it still holds); capstone 5.0.7's wrong register access for `cmp`/`tst` and shift/extend aliases: [lifter pass-through](#session-log-newest-first).
- The P-code oracle's inputs and rules: mutations placed where a word was read, a compare-constant sweep, out-parameter bounds, runs cut off, unknown callees; each rule's measured trade-off: [lifter oracle inputs](#session-log-newest-first).
- Multi-register results (x0:x1, s0-s3) and the result register, read off what callers do right after a call; a void lift of a function whose result is read; every `U` function's outcome: [lifter gaps round 3](#session-log-newest-first).

**Declarations and calling conventions**
- Renaming a type that appears in signatures: accept a file when its object is the same once symbol names are cut to their qualified names (session log, #632), and rename a whole group at once, the file plus every file that declares or defines a function with the name in its signature (#635). A rename can change a verified-equivalent function's text: re-judge it with `equiv_test.py --write`, and test `check.py`'s exit code, not its summary (#635).
- A callback that returns `u32`, declared `bool`, costs one mask on the result (session log, #637).
- A caller declared with fewer parameters can rely on an argument register the caller left set (six callers of `fn_7100216978` passed the vector in `x1` unawares); declaring the real signature keeps the bytes: [sixteenth session](#session-log-newest-first).
- A union-typed scoped reference adds a reload in its destructor; cast at the call instead. A cast that lets Clang tail-merge two paths can be undone by an anonymous-union member: [sixteenth session](#session-log-newest-first).
- A header type name must not be one that other files define locally (`UnkComponent` had 41 local definitions): the port links one program; a hidden-visibility attribute stays load-bearing in the header: [hub batch 6](#session-log-newest-first).
- A global the generated sources declare keeps their type in its header (`CType` for reflected type globals), or every generated includer stops compiling; a typed call that changes a minor function's code can go through a function-pointer view of the header's declaration: [hub batch 5](#session-log-newest-first).
- On the x86-64 port a mismatched declaration is a register mismatch only across argument classes (`float` vs integer or pointer); count and pointee differences are harmless for address-taking references: [sixteenth session](#session-log-newest-first).
- Clone kinds and the census method; families tried and left: work log items 0 and 2.
- A function passed as a template argument keeps its relocation target only if the template takes the function's own type (no inline wrapper): [hub batch 3](#session-log-newest-first).
- A callee without an address (`__cxa_atexit`) is an unchecked relocation; spell it by its `fn_` name (`fn_7100000250`). Compare the relocation totals before and after a header refactor: [TU helper fold](#session-log-newest-first).
- Store order between two distinct globals is the original's per unit, steered by source order: keep both orders as named helpers rather than one: [TU helper fold](#session-log-newest-first).
- A field's pointer type can be load-bearing (alias info): a hash kept in a `void*` word stays `void*`, cast at the store: [hub batch 4](#session-log-newest-first).
- Before an agent round, `baseline.py save --all` (every hand-written source, 2 minutes) is the cheapest complete evidence: [hub batch 4](#session-log-newest-first).
- A keyed array's lookup: `Find` returns `&values[i]` or `&values[count]`, the caller compares with `&values[count]`, ids compared as raw `u64`; a `u8` flag with `__builtin_expect(f & 1, 1)` gives `tbz`: [boot hubs, round 1](#session-log-newest-first).
- Clang 9 ignores an `asm` label on a constructor or destructor: alias the C1/D1 symbols to `fn_<addr>` under `__clang_major__ <= 9`: [boot hubs, round 1](#session-log-newest-first).
- A const global read as words: reading it through a `reinterpret_cast<const u32*>` of the const object kept the original's reloads, with no barrier: [boot hubs, round 2](#session-log-newest-first).
- Empty compiler barriers (`asm("" : "+r"(x))`, `asm volatile("" ::: "memory")`) are allowed when they are the only way to
  match, each with a comment saying what ordering it keeps: [barrier convention](#session-log-newest-first).
- An out-of-line hash-map or vector initialiser: a nested map-head struct makes the stores relative to the map base; an `asm("" : "+r"(p))` on a pointer to a far field hoists its `add` as the original does: [boot hubs, round 2](#session-log-newest-first).
- An agent's "behaviour identical" on a 10-45% minor is worth an adversarial check (decompile, `abi_facts.py`, the `-v` diff): round 2's ten all held, and the review found a `void` declaration that really returns its first argument: [boot hubs, round 2](#session-log-newest-first).
- When the callee is in the same unit the original compiler infers facts about it (nocapture, a by-value argument left alone, a constant result) that change the caller; `__attribute__((noescape))`, `inline __attribute__((noinline))` and definitions kept in address order (dead-argument elimination walks them in order) reproduce some: [port M1 boot-match](#session-log-newest-first).
- Reassociate ranks commutative float operands by IR order: loading values into locals first, or `Merge(a, b)` helpers, fix `fadd`/`orr` operand order; inlined templates are optimised before inlining and flip it again: same entry.
- Status L means "lib/ provides it" on the port: a game function marked L by name or by a neighbour's inferred subsystem becomes a trap stub; the Lua metamethods and lauxlib additions were: [game's own Lua functions](#session-log-newest-first).
- An empty struct passed by value for a leftover register takes x0 on AArch64 but no register on x86-64, which shifts every later argument; derive such tags from `UnkLeftoverReg` (`include/UnkLeftoverReg.h`): [empty leftover-register tags](#session-log-newest-first).
- A port hazard in matching code: AArch64 `udiv` by zero gives 0, x86-64 traps; guard the division only off `__aarch64__` so the Switch bytes stay: [boot hubs, round 2](#session-log-newest-first).
- A byte-identical plain lift that tail-calls a callee returning through x8 matches on the Switch (x8 passes through) but on x86-64 the callee's hidden result pointer is the caller's first argument; `gen_lift` now refuses such lifts: [the heap corruption](#session-log-newest-first).
- A semantic lift must take x8 as an incoming result only from the facts: a register read first in address order may be a loop's value (a block placed before the one that sets it), and an sret definition shifts every argument on x86-64: [the map menu and the first room](#session-log-newest-first).
- A `{f32, f32}` by value is s0/s1 on AArch64 but one packed xmm register on x86-64: where lifted code calls the function, or it calls lifted code, take the pair as two floats (same Switch bytes): same entry.
- `!` on a bool callee's result: the original's byte-wide NOT (`mvn`) against our 1-bit `eor #1` is codegen, out of the permuter's reach; the permuter's yield on 95%+ fuzzy near misses is about 2% (6 of 346): [overnight permuter run](#session-log-newest-first).
- A generated clone that declares an element assignment `void` while its definition must return the destination: list it in `gen_clones.py`'s `ASSIGN_RETURNS_DST`, not a cast: [two held drafts land](#session-log-newest-first).
- A placeholder byte array that moves the anchor register when split into flat fields can be an embedded object: the pooled map's +0x10..0x38 is a `CRntVector`, and that nested layout with typed stores matched: [scene registry layout](#session-log-newest-first).
- A function that a generated source reaches through a hand-written header's declaration cannot be renamed until that generator emits the name: grep `src/tables`, `src/clones` and `src/reflection*` before renaming a hub: [Name the CRntString functions](#session-log-newest-first) (#614).
- A header-only type move is safe when each edited source's object hashes the same before and after (Clang 9.0.1 with the project flags); partial views of one type merge into the union of their fields where they agree at every overlapping offset: [Reconcile differing copies of shared types](#session-log-newest-first) (#618).
- A `base::reflection` class whose header declares `refl_Description` and its reflection functions as members takes the generator's member form, not the namespace form; the mangled symbols are the same, so its matches stay: [Name the reflected field type base::reflection::CVariable](#session-log-newest-first) (#625).
- Inferred names (name_source `inferred`, through `rename.py` with the evidence in `data/names.csv`): pick classes whose functions are all `O`, none in `data/equivalence.csv`, and skip any placeholder a generated directory references; name only what the code shows (reflected char-class members by offset from `gen_fields.py`), keep a placeholder where a name would guess, and have a fresh reviewer that has not seen the reasoning judge each name right, vague or wrong, reverting all but the right ones. The pilot cost about $0.66 a landed name (16 of 22, two review rounds), later batches about 40k subagent tokens a name (session log, #649, #654, #655, #657, #658).
- Steering forms that come out for free: of 310 empty barriers only 8 left every object unchanged; offset casts often do (843 hits down to 473), replaced by a typed member at the offset, existing or a `field_0x..` split from padding. They stay where the byte pointer drops alias information, where users read different types at one offset, or where the base is a generic type. Accept each edit only when `tools/objsame.py compare` prints UNCHANGED for the file and every includer of an edited header (session log, #647, #650, #651).

**Names and batch runs**
- Inferred function names through the Message Batches API (`tools/name_batch.py`): one request proposes a name with one line of evidence or declines, a separate request that sees only the code, the name and that line judges it right, vague or wrong, and `apply` renames through `rename.py` only what was judged right on true evidence. Fixed role verbs (`_Destroy`, `_DestroyAndDelete`, `_InitStatics`); units without a class name take no prefix; a behavioural name for a function nothing under `src/` calls, with no string or reflected member in its evidence, is held. About 1,700 names at 2 to 7 cents a landed name (session log, #665, #678, #679, #683 to #707).
- Its guards for two workers on one ledger: an intent file before each create and `reconcile` for orphan batches, a lock around ledger, estimate and submit, verdicts recomputed before `apply`, the worst case priced at each request's own output limit (session log, #678, #687).
- What the audits of those names found: 1 of 80 sampled failed in the first rounds, 12 of 120 in a later one. A class prefix must be shown by `this`, the virtual table or reflection, never by the directory: a container's reserve, shrink, truncate, push-back or clear is not a method of the class whose unit instantiates it; a unit hinted `X::CParams` holds `X`'s methods; a helper called from several units belongs to none of them. A word the code does not show can still be right when it is the reflected member at the offset the function touches (session log, #694, #708).
- `tools/rename.py --revert <addr> --reason "..."` takes an inferred name back (the map row, the function list, every use in hand-written code); the reason lives in the commit and pull request, since the map keeps no history (session log, #685).
- View structs' placeholder members from reflection (`tools/member_batch.py`, `data/member_names.csv`): a member takes the reflected name only when the struct is a view of that class, the offset is exact and the type compatible, and `objsame` in exact mode proves every object unchanged. 759 members in 221 structs at about 2 cents a member; a 40-member sample all passed. About 170 members wait on their types, mostly string ids held as `UnkStrId`, `UnkStringData*` or `u64` (session log, #677, #680, #681, #682, #694).
- Candidate rewrites through the API (`tools/match_batch.py`), kept only when a local compile gives the original's bytes and relocation targets with every other function of the file unchanged: 67 matching functions lost a steering form (about 85 cents each) and 6 drafts matched into `src/` (about 4.40 dollars each), with 8 more matching drafts held on declarations. Thinking counts toward the output limit and a cut-off answer is lost whole (75 of 204 requests). The fixes that recur: a local view struct or an existing member for an offset cast, the unhook-and-release helper taking `(self, link)` for the barrier after it, a getter called twice for a "reload" barrier or `volatile` read on a lazily resolved handle; for registers-only drafts the loop index's type, where a value is first computed, a helper boundary, declaration order (session log, #689, #691, #700, #702).
- What the compile keeps is not what a reader keeps: about one matching candidate in five only moved the steering form. The screen must refuse, or the reader reject, a byte-array member with a made-up size, an empty struct invented as a member's type (not refused yet), the offset moved into integer or pointer arithmetic or an index on a cast pointer, a second view of a struct the file already defines, a `reinterpret_cast` hidden in a member function, signedness casts in place of a barrier, and invented descriptive names for new view members (session log, #691, #700, #702).

**Tools and checks**
- One `check.py` at a time per cache directory: `build/check/<version>/check.lock` (`tools/dread/runlock.py`); a second run waits and names the holder, exits 3 after `--wait` minutes, and takes over a dead holder's lock; `verify.py` holds the lock across its steps (session log, #646).
- `decl_check.py --base` reads the base tree with today's names for every function named, renamed or taken back since the base, so a rename or a revert alone is never a new symbol (the defect reached `main` with #708) (session log, #709).
- Drafts rot as headers move: a regrade of `drafts/INDEX.csv` found 235 rows that no longer build (43 before), mostly a callee or type the draft declared itself that has since moved to a shared header or been renamed; 11 drafts that pass `equiv_test.py` are held on a declaration with other types than the tree's. `permute.py --drafts --iterations 3000` over the registers-only drafts matched 0 of 308 tried (49 closer): a draft an earlier permuter run left does not yield to a longer one (session log and pull request, #710).

**Port: shaders**
- `.bshdat` layout, the GLSL in each stage's debug section, and the two rewrites glslang needs (block `location` to the compiler's binding, `GL_NV_explicit_typecast`): [shader packages parsed](#session-log-newest-first).
- NVN's compiler numbers a stage's active uniform blocks 0..n-1 in declaration order, whatever the source says; take bindings from the reflection, never from the source: same entry.
- `nvnProgramSetShaders` gets each stage's control section by pointer; key stages by FNV-1a 64 over its first 2,048 bytes. NVN block sizes are the SPIR-V span rounded to 16. The engine selects variants itself (`fn_71001b0f24`): [port M2](#session-log-newest-first).
- A source fix for one shader is a regular expression over the construct, never the shipped lines (those are game data): same entry.
- Vulkan rejects fragment inputs the vertex stage does not write (GL allows unread ones): drop those NVN found inactive and the vertex stage does not cover, never all inactive ones (code still names them); enable `maintenance4` for wider outputs: [binding layer against Vulkan](#session-log-newest-first).
- A check that compares generated data with the generator's own claims passes vacuously; compare with the artefact (the SPIR-V's decorations) and prove it fails on damaged input: same entry.
- What an NVN number of the drawing side means: find the engine wrapper that converts its own reflected enumeration (`msapi::api::types::*`, `idx::*`; value names in mercury-engine-data-structures' `dread_types.json`) to it; the game's deferred shaders give the depth range and window origin: [port M2 drawing](#session-log-newest-first).
- NVN's bound state is the queue's, not a command buffer's: the engine rebinds a state only when it changed and alternates two command buffers: same entry.
- The NVN globals `g_unk_716e29xxxx` are named by the loader's GOT slots and their relative relocations (`data/nvn_procs.csv`); count GOT-slot call sites with a short window, not adjacent pairs; never write into a game-owned NVN object's storage: [NVN shim's start-up path](#session-log-newest-first).

**Port: runtime and loader**
- A class with an inline constructor and no key function gets a weak vtable copy in each object that constructs it; its slots name placeholder methods no source defines. `port_link` binds a vtable `port_addresses` placed to the image's: [the boot's traps](#session-log-newest-first).
- A trapped class mismatch is often a false alarm: a lifted definition declares registers it only passes on. `port_link --abi-args` (from `abi_facts --export-json`) links a call that sets every register the original reads; aggregates and stack arguments stay trapped: [calls covered by the facts](#session-log-newest-first).
- A game thread can finalise an `nn::os` object after the game freed it and reused its memory (the movie worker's queued "off" entry); the runtime keeps a host-side table by address so finalise and unlink never read or write the game's memory there: [the movie worker's stale holders](#session-log-newest-first).
- Same-shaped library functions that differ only in what they point to (luaopen_table and luaopen_debug) need their referenced strings to be told apart, and two unique matches of one address are a conflict, not a match (`sigmatch.binary_strings`): [The in-game menu](#session-log-newest-first).
- A packaged texture's layout word gives the block height (bits 0-2); levels follow one another with MipBlockLog2, and a cube face rounds up to base-level blocks, which all 5,754 `.bctex` headers confirm. The game's `std::` imports bind to the host's libc++ by the dump's mangled names, and its own libc++ instances to the port's from libc++ 9's headers: [Into the first scene](#session-log-newest-first).
- An inferred subsystem can make game code `L` (no generator or lift covers it, so the port traps): `gen_functions_csv.is_library` keeps inferred `lua?` and `runtime?` library only when named. The console's `nn::os` finalise only marks the object, and the game finalises across threads after re-initialising: the port keeps events and holders: [Past the title on scripted input](#session-log-newest-first).
- The shim flips each viewport, so the game's winding (in its window coordinates, y down) reaches Vulkan reversed: invert the front face, or every CULL_CCW quad (all 2D and full-screen passes) is culled: [The title screen is visible](#session-log-newest-first).
- A member function pointer the game stored is in the ARM C++ ABI's encoding (virtual bit in `adj`), which an x86-64 `->*` reads as a call to the vtable offset; call one through `DREAD_CALL_MEMBER` (`include/UnkArmMemberFn.h`). An import's argument registers come from its mangled name, or lifted calls to it pass nothing on x86-64: [Imports get their arguments](#session-log-newest-first).
- One placeholder class name in two files that mean different classes gives its constructors, destructors and vtable two addresses, and `port_addresses.py` places none: name each file's class apart (by the address that differs). A copy file whose functions use different classes needs a file per class: [placeholder classes renamed apart](#session-log-newest-first).
- Another Dread project's addresses map to ours by one constant (the recomp: ours = theirs - 0x8005000 + 0x7100000000); the game's PC-side problems it found (a video wait under a lock, per-texel texture uploads, a deserializer growing 10 at a time, frame pacing): [Dread recomp findings](#session-log-newest-first).
- A function-local static of an ordinary (non-inline) function is a local symbol that its object reaches section-relative: no link step can redirect it. Make the function inline on the port (`inline __attribute__((used))`) so the static is weak and `--defsym` binds it: [port M1 round 4](#session-log-newest-first).
- Clang 17 stopped packing a packed struct's non-POD members (GCC's rule), so a newer Clang lays out the matching sources differently; `-fclang-abi-compat=9.0` restores the matching compiler's layouts: same entry.
- A bounds test `cmp #N; b.hs` before a table load is a `switch` turned into a lookup table (an array index gives `cmp #N-1; b.hi`): same entry.
- The game's static initialisers are plain `fn_<addr>` functions that `.init_array` calls; a port that links them as code runs none of them until something calls the table (`dread_port_initialisers`): [port M1 round 3](#session-log-newest-first).
- The game defines its own `operator new`/`delete` and `malloc` family over its allocator: route them by address to the game's code and the C++ names to a runtime heap that frees each pointer where it came from: same entry.
- A constructor or destructor under its mangled C1/D1 name has no address in its name; the byte-matching callers' relocation targets give it: same entry.
- The engine's thread object puts `ThreadType` at +0, light events at +0x1c0 and +0x1cc: the SDK's thread block is 0x1c0 bytes, a light event 12; event clear mode 1 is auto clear: [port M1 step 4](#session-log-newest-first).
- main's 146,684 dynamic relocations: every slot in `.data`, 128,576 relative ones into `.text` (vtables, callbacks), every symbol relocation an import; the game's vtables are used as they are, so the port needs the Itanium C++ ABI (not MSVC): same entry.
- A freestanding core builds into a Windows DLL with clang, `lld-link /noentry /nodefaultlib` and a `kernel32.lib` from `llvm-dlltool`: no SDK needed to test it from Python: same entry.
- The SDK runs the application's `nninitStartup` before the static initialisers (Dread's sets up the memory heap and the default allocator), so the port's loader calls it right after mapping the image: [port M1 boot-match](#session-log-newest-first).
- A game global a matched file defines itself (a `static`, a function-local static) is the executable's on the port, while lifted code and `g_unk_<addr>` users reach the image's: keep such state in the image off `__aarch64__`: same entry.
- A matched call to an import goes through a PLT stub, so harvesting addresses from matched code must skip those (`actual_name` set) or the import becomes an alias of itself: same entry.
- Newer Clang (the port's 18) calls an `asm` label on a constructor or destructor declaration, Clang 9 ignores it: a label binds a member to its `fn_<addr>` on the port with the Switch bytes unchanged: same entry.
- Clang 18 can hang on an `asm` label on an inline constructor: alias the complete-object symbol under `__clang_major__ <= 9` and define a function that runs the constructor otherwise: [port M1 round 2](#session-log-newest-first).
- Byte-identical lifts drop argument registers at call sites (the file's `namespace callee` declaration names fewer than the callee reads) as well as in definitions; AArch64 keeps them, x86-64 loses them. A lifted constructor call after an allocation is the common case: same entry.
- capstone 5.0.7's register access is wrong for aliases: `cmp`/`cmn`/`tst` write their first operand instead of reading it, and `fmov #imm`, `lsl #imm` and `sxtw` read their destination. Anything built on `regs_access()` (`tools/abi_facts.py`) under-counts arguments read first by a compare: same entry.
- The boot's run-time roots are function pointers (`nnMain`'s main, per-frame and shutdown callbacks, main's stored callbacks), and some traps are reached only through pointers: a static worklist from the roots is a lower bound, `DREAD_TRAP=log` gives the order: same entry.
- Function-local statics of header-inline functions are weak symbols in the executable on the port, while lifted code uses the image's: a split object unless the symbol is bound to the image address: same entry.
- x86-64 assumes 16-byte alignment for any global array of 16 bytes or more, even one only declared, while the image keeps AArch64 alignments: declare such image arrays unsized, or Clang 18 may store into them with `movdqa` (a SIGSEGV at address 0): [port M1 round 6](#session-log-newest-first).
- Integer and float arguments take separate register sequences on both AArch64 and x86-64: `(int, float, bool)` and `(ptr, ptr, float)` are the same call: same entry.
- A struct-returning function (x8 on AArch64) called through a pointer from lifted code needs its hidden result pointer passed explicitly on x86-64 (rdi), or every argument shifts by one: same entry.
- gen_lift byte mode can turn a data table into a string literal when its first bytes look like one (check.py does not check string relocations): on the port the literal is the executable's, and indexed reads walk into other strings. A scan of `src/lifted` for an indexed literal finds them: [port M1 round 7](#session-log-newest-first).
- A matched definition can declare fewer parameters than the original forwards untouched (x86-64 drops them): `tools/forwarded_args.py` lists them by evidence tier; `open`-only candidates (a virtual function, one implementation) cannot be settled from the bytes: [Forwarded arguments in matched functions](#session-log-newest-first).
- A matched function with the right parameter count can still drop an argument at a call (`fn_X(self)` where the original hands `arg` on untouched): `tools/forwarded_args.py --calls` lists them per call site, casts apart: [Calls that drop an argument](#session-log-newest-first).
- A hand-written call that leaves an argument in x0 (a constructor right after the allocation, a function given the previous call's result) is byte-identical on AArch64 and garbage on x86-64: declare and pass the argument. Conflicting declarations with different parameter counts point to them: [port M1 round 8](#session-log-newest-first).
- lld relaxes `add sym@GOTPCREL(%rip), %reg` to `add $imm32, %reg` in a non-PIE program, wrong above 2 GB: link the port with `--no-relax`: same entry.
- The static of a non-inline (or `static`) function is the executable's own copy on the port, while lifted code uses the image's: keep such state in the image off AArch64; `port_addresses.py` lists the unbindable ones: same entry.
- A lifted variadic function hands on an AArch64 va_list: a hand-written callee taking a va_list must not be called from one (write the variadic caller by hand): same entry.
- Several templates can carry one address's tag (`refl_GetPrimitiveType<G>` and its inline helper `refl_MakePrimitiveType<G>`, which Clang 18 keeps out of line); an alias to one that returns a class by value puts its hidden result pointer in the caller's rdi and writes the object over the caller's frame. A crash whose return address is a function's start, with a type's hook table on the stack, is the sign: [port M1 round 5](#session-log-newest-first).
- An import name the runtime overloads (`movie::Buffer::Buffer` four times) must resolve by the dump's mangled name (the PLT stub's GOT slot), not by the reference's argument classes: a lifted call passes `this` as an argument, and a copy constructor looks like `Buffer(u64)`: [movie VP9](#session-log-newest-first).

## Session log (newest first)

<!-- journal_sync: through a83fbd3375a00219d6550eaaa5832d003d4e6ed2 -->

**Name the tunable pair in the reflection family: base::tunable::CTunable and CTunableManager (#711, 2026-11-24).**

The reflection family's tunable pair gets its real names: the 183 units of `src/reflection/` that registered a
tunable through `UnkTunable`, `UnkTunableRegistry` and a bare `fn_<addr>` call now read

```cpp
refl_RegisterTunable(base::tunable::TunableManager(), &refl_tunable, "AI");
```

with `refl_tunable` a `base::tunable::CTunable` and the manager a `base::tunable::CTunableManager`. No `UnkTunable`
or `UnkTunableRegistry` is left in `src/reflection/`. Built on #706 (merged in here).

### Names given, and the evidence for each

| Was | Now | Evidence |
|---|---|---|
| `UnkTunable` (generated units) | `base::tunable::CTunable`, a declared class (`include/reflected/base/tunable/CTunable.h`) | the reflected parent of every `CTunable*` class (`data/reflection_types.csv`); its reflected size 0x28 and member `sName` at 0x10 |
| `UnkTunableRegistry` | `base::tunable::CTunableManager` (`include/base/tunable/CTunableManager.h`) | reflected class of 0x58 bytes with one member, `hashTunables` at 0x0, a `CRntSmallDictionary<CRntString, base::tunable::CTunable*>`; the constructor every user runs on a fresh 0x58-byte block builds exactly that |
| `fn_710013ac14` | `CTunableManager_Construct` (inferred, `tools/rename.py`) | zeroes a small dictionary at +0x00 (step 10, flags 0x3e, allocator at +0x20), leaves +0x28 unset, builds a second at +0x30 (step 10, flags 5, allocator at +0x50) and reserves ten entries in it (`fn_710013ec80`): 0x58 bytes, the reflected size |
| `base::reflection::TunableRegistry()` | `base::tunable::TunableManager()` | our inline helper for the create-on-first-use sequence, renamed with the class |
| per-class `fn_<addr>(registry, obj, name)` (174 units) | `refl_RegisterTunable(manager, tunable, category)` in the class's namespace, with the function's own label (`asm("fn_<addr>")`) | the 182 byte-identical copies `src/clones/` instantiates from `base::refl_RegisterNamed` (`include/base/UnkNamedRegistry.h`): it files the object under `"<category>|<short class name>"`, stores both ids in it and returns it. `refl_` marks an inferred role, as `refl_tunable` and `refl_fields_added` already do |
| `CTunable+0x8` | `field_0x8`, a `CStrId` (`data/class_members.csv`) | the same matched template stores `CStrId(category)` there, and the short class name in `sName` at +0x10 |

`CTunableManager_Construct` stays a plain function, not a constructor: `src/engine/HostArguments.cpp` passes it as a
function pointer to its `Singleton<T, size, ctor>` helper and ten hand-written callers call it on a raw allocation, so
a constructor would change their code. `CTunableManager`'s first member is typed as the reflected dictionary; the
header asserts the size and the second dictionary's offset.

### How

- **A declared parent under a namespace-form class.** `base::tunable::CTunable` could not be declared because each
  subclass's block opened `namespace base::tunable::CTunable` for the parent's getter (`DREAD_REFLECTED_CLASS`).
  New macro `DREAD_REFLECTED_CLASS_WITH_DECLARED_PARENT(T, PARENT)` (`ReflectedClass.h`): the namespace form for `T`,
  the getter of `PARENT` from its class. `tools/gen_reflection.py` writes it where the unit includes the parent's
  class: at first writing when a class's lines name the parent as a type (the tunable object and registration), so
  that every check before the final pass compiles; and in the final pass when a converted class of the unit brings
  the parent's header. `tools/gen_classes.py`'s clash rule no longer counts such a block as opening the parent's
  namespace, and `CLASS_BLOCK` (`tools/dread/declared_class.py`) reads the new macro as a namespace-form block.
- `tools/refl_attrs.py` writes the registration with the real types; `class_statics_by_name` names the registration
  function beside the two statics. The two `using base::reflection::UnkTunable...` prelude lines are gone from every
  unit (that is most of the 189 files' diff outside the tunable units).
- `gen_classes` now declares 5 more classes (1133 to 1138): `base::tunable::CTunable`, three of its subclasses
  whose units have no statics line in their namespace (`CBossRushManager::CTunableBossRushManager`,
  `CGameManager::CTunableEnemies`, `CGameManager::CTunableGraphicSettings`) and `GUI::IDisplayObjectTrack`, which
  the same clash rule had held back. The bucket "a unit opens a namespace of its name" goes from 24 to 19.
- Hand-written code: `include/base/reflection/UnkTunableRegistry.h` is now an alias header
  (`base::reflection::UnkTunableRegistry` = `base::tunable::CTunableManager`), so the ten hand-written users compile
  unchanged; five sources lose an unused `using base::reflection::UnkTunableRegistry;`;
  `src/base/UnkTunableRegistry.cpp`'s header comment now describes the whole manager, not only the groups at +0x30.

### What stayed a placeholder, and why

- `g_unk_7101d47350` (the manager's singleton pointer) and each class's `g_unk_` labels on `refl_fields_added` /
  `refl_tunable`: nothing names them. The registration's `asm("fn_<addr>")` label is the same kind of placeholder:
  the function is one instance of a template of the manager per tunable class, and the class is not declared, so
  the instance cannot be spelled; its address is its only handle.
- `CTunableManager::field_0x28` (unset by the constructor, no matched reader) and `field_0x30` (the groups by name:
  the layout comes from `fn_710013ec80` and its neighbours, no name does). `CTunable::field_0x8`.
- `base::tunable::CTunableManager` is declared by hand, not by `gen_classes` (its member is a dictionary type that
  generator does not spell), and its own reflection functions keep the namespace form.
- The 19 tunable classes still in the bucket are held by their own statics lines (`namespace X::CTunableY { extern
  bool refl_fields_added ... }`): declaring them needs the statics as static members of the class.
- Hand-written sources still say `UnkTunable` (a one-word view in `include/game/UnkTUProperty.h`, 54 forward
  declarations) and `UnkTunableRegistry` (through the alias, and a local view in `UnkTU112_Find_l13c5cc.cpp`). They
  are outside the generated family and each needs its matches re-checked; not swept here.

### Checks

- `verify.py --version 2.1.0 --regen gen_class_getters,gen_classes,gen_reflection,gen_statics`: PASS, O 96131 to
  96131, 0 regressions, on the head with `origin/main` merged in; the regeneration left the tree unchanged (the
  second pass's empty diff).
- `lost_matches.py --base origin/main`: nothing lost. Before the merge of `origin/main`, on the same sources:
  `struct_check.py --base origin/main`, `rename.py --check`, `gen_classes.py --check`, `gen_commands.py --check`,
  `policy_check.py`, `fakematch.py --base origin/main`, `fakematch.py --unset --strict` and the 1462 tool tests all
  passed. `decl_check.py --strict --base origin/main` was not rerun locally after the merge (its earlier run failed
  only on five definitions that #706 changed, against a base that did not have #706 yet); CI runs it.
- New tests: the clash rule under a declared parent, `with_declared_parents` and `declared_parent_header`, the
  registration's name in `class_statics_by_name`, the manager header's include, the registration's declarations
  in `refl_attrs`.

**Regrade the drafts index and note the drafts held on declarations (#710, 2026-11-24).**

`drafts/INDEX.csv` only: every draft regraded against the current headers (`tools/drafts.py grade --write`), before and after merging `main`.

- 193 rows changed grade. Registers-or-order rows went from 328 to 295; rows that no longer build went from 43 to 235, mostly because a callee or type they declared themselves has since moved to a shared header or been renamed.
- The rows of 11 drafts that pass `tools/equiv_test.py` but cannot move to `src/` now carry the reason in their note: each declares a shared function with other types than the tree's one declaration.

**decl_check: a name taken back is not a new symbol (#709, 2026-11-24).**

`tools/decl_check.py --base <ref>` now reads the base tree with today's names for every free function that `data/names.csv` has named, renamed or taken back since `<ref>`.

The defect (reached `main` with #708): the tool compares the two trees symbol by symbol, tracks the names of the current `data/names.csv` in both, and compares only `fn_<addr>` definitions with their declarations. A function whose inferred name is taken back with `rename.py --revert` is therefore another symbol than at the base, and its definition is checked where it was not before, so a local declaration with a different pointed-to type that had been there all along was reported as "definitions newly name a type differently". #708 had to change three caller files (a declaration with the definition's types and a cast at each call) to pass.

The fix: `renames_since()` pairs the base's `data/names.csv` (read with `git show <ref>:data/names.csv`) with the current one by address, and `as_renamed()` rewrites those identifiers in the base tree's texts, whole words, as `rename.py` does in the working tree. A rename or a revert by itself then adds and removes nothing; a real new difference still fails. Qualified (member) names are left alone, as before.

Tests: a revert of a function with a differing local declaration counts as new without the rewrite and not with it; names given, changed and kept since the base.

**Audit of #701's 120 names: 12 taken back (2 wrong, 10 vague) (#708, 2026-11-24).**

A full audit of the 120 inferred names that #701 added (pool 1, round 5), after its pre-merge sample of 15 came out 12 right, 2 vague, 1 wrong. Every name was judged from the function's source, its callers, the unit (`tools/tu_map.py`), the virtual table it sits in (`tools/vtables.py`) and the reflected fields (`tools/gen_fields.py`), without reading the proposals' reasons. None of the 120 had been changed since the merge.

**Tally: 108 right, 10 vague, 2 wrong of 120 (10% fail).** The 12 are reverted to `fn_<addr>` with `tools/rename.py --revert`.

Besides the renames, three caller files now declare four of the reverted functions with the types their definitions use (a cast at each call; every function in those files still matches): `fn_710092f0b4` in `UnkTU2510_Collision_ovb0175.cpp`, `fn_71009aefb8` in `CParams_Surface_ovb0082.cpp`, `fn_7101029ec8` and `fn_710102a344` in `CSoundManager_update_ovb0039.cpp`. `decl_check.py` reads the tracked names from the current `data/names.csv` for the base tree too, so a function that goes back to `fn_<addr>` is untracked on the base and its old declaration differences count as new; aligning the declarations was the fix that needed no tool change.

### Reverted

| Address | Name taken back | Verdict | Why |
|---|---|---|---|
| 0x71009aefb8 | `CParams_StartRumbleIfNotPlaying` | wrong | `this` is the magnet glove movement state (it holds the rumble handle), not its `CParams`; the prefix came from the directory |
| 0x71009b45a8 | `CParams_CanTransitionToMorphBall` | wrong | `this` is the stand movement state (owner and inventory), not its `CParams`; the prefix came from the directory |
| 0x710092f0b4 | `CMeleeComponent_SetSecondWeakTargetAndFlag` | vague | `this` is a weak-reference slot with flags, used from five units; not shown to be `CMeleeComponent`, and "Second" comes from one caller's member name |
| 0x71009c45d4 | `CNavMeshItemComponent_ShrinkStrIdArrayMapToCount` | vague | a container's shrink-to-fit on a key and value array pair, not a method of the component |
| 0x7100b593d0 | `CMissionLog_EntriesPushBack` | vague | a vector's push-back for 0x38-byte records; not shown to be `TMissionLogEntries` (which registers key and element iterators) or a `CMissionLog` method |
| 0x7100b607f0 | `CPopUpComposition_TruncateStrIdPairArray` | vague | a container's truncate, with the same body as `fn_7100ec4fd4` in another unit |
| 0x7100b73454 | `CScene3D_ClearStrIdMaps` | vague | `this` is a member struct holding two maps, not `CScene3D`; the function does not show the key type |
| 0x7101028988 | `CSoundManager_ConstructOwnedPtrVectorWithCapacity` | vague | a pointer vector's constructor with a reserve, also called from `sound::CSoundEventsDef`'s constructor |
| 0x7101029ec8 | `CSoundManager_ReserveStrIdRecordDictionary` | vague | a dictionary's reserve, declared in the sources for two different container types |
| 0x710102a344 | `CSoundManager_ShrinkIdResourceDictionaryToFit` | vague | the shrink-to-fit of the same container the reserve above serves, under a different element name |
| 0x71010d252c | `CMovementComponent_GetContactTangent` | vague | a free helper taking a flag and a contact, called only from other units; nothing shows it belongs to `CMovementComponent` |
| 0x71011a3234 | `CScenario_FindLayerValueByKey` | vague | a hash lookup in the indexed map at the scenario's start; that the index is a layer is guessed |

### Patterns

- **Container instantiations named for the unit they landed in** (7 of the 12): reserve, shrink, truncate, push-back and clear of a template container, given the prefix of the class whose directory holds the source. `this` is the container. The two sound dictionary helpers even describe one container under two element names.
- **`CParams_` for methods of a movement state** (2): the units are hinted `CSamus...MovementState::CParams` because only the parameter class is reflected, and the directory is named for it; the functions take the state itself.
- **A free or shared helper given the class of its unit** (2): a weak-reference setter used from five units, a contact helper with no class in its signature.
- **An identity read into an index** (1): "layer".

What held up: the virtual functions sit in tables whose other named slots belong to the same class or its bases, and in the class's unit; the 9 `InitStatics` are their units' initialisers (`data/tu_map.csv`); destructor pairs sit in slots 0 and 1 or 1 and 2 of their tables; and the names that mention a member agree with the reflected field at that offset (`fInitialSpeed`, `bDestroyOnImpactSpeedBooster`, `fVelocityHorizontalFriction`, `bSetHitPosOnCollisionProcessed`, `sCameraFXPresetOnImpact`, `sGrappleCollider`, `sOnPickCaption`, `fPursuitSpeed`/`fAttackSpeed`/`fRecoverySpeed`, `fPathRecalculationTime`/`fAttackCooldown`, `eInitialDir`, `vtexts`, `wpAccessPoint`, `fCurrentLife`).

Reusable: a proposal whose first parameter is a container layout (count, capacity, allocator) or whose callers sit in several units should not take the directory's class prefix; a unit hinted `X::CParams` holds `X`'s methods, not `CParams`'s.

At 10% the failure rate is under the 25% that would call for the same audit of #683, #686, #693 and #699.

**Name 27 functions in unnamed units from reviewed proposals (pool 3, round 3) (#707, 2026-11-24).**

Tier 3, round 3 of the wider naming pool: unit directories with no class name, functions with status `O` only. Names here carry no class prefix. This round is chunk 8 of the pool's remainder; #705 has chunks 1, 2, 6 and 7. Chunks 3, 4 and 5 (709 requests) stay unsent, because this work's share of the expiring credit is spent.

- **Proposals** (`prop-t3x-8`): 98 requests in 12 unit directories; 37 named, 61 declined.
- **Review** (`rev-t3x8`, a separate batch that sees only the code, the name and its one-line evidence): of 37, 35 right (4 of them with evidence not judged true), 1 vague, 1 wrong.
- **Applied: 28 names, 27 after the read below**, each through `tools/rename.py` (a rename changes no code). Held back by `apply`:
  - 3 unanchored names.
  - 6 rejected by the review.
- **Cost** (ledger, batch rate): proposals $1.11, review $0.51, $1.63 in all, $0.06 per landed name.

**Independent read before merge**: a fresh reader was given only addresses, names and the code on this branch; 15 names drawn with `random.Random(2708)`. Result: 14 right, 1 vague, 0 wrong. `0x710070f240` `RemoveU32ValueFromLinkedList` is too general: the same shape exists for another owner. It was taken back with `rename.py --revert` before merge, so this PR lands **27** names; the table below still lists it. The reader also noted that the three `InitSpinjump2attack...` string-id initialisers are worded inconsistently with one another, though each is accurate.

### Applied names

| Address | Name | Evidence (cut to 200 characters) |
|---|---|---|
| `0x7100d5b484` | `QueryCollisionTreeForTransformedShapeOverlaps` | Multiplies xf by shape->transform, takes the shape's bounds via shape->vf_0x28, walks the 2D node array (minX/maxX/minY/maxY, skip by index) when self->field_0x5c & mask, calls fn_7100d5cfb4 per leaf,... |
| `0x7100d5babc` | `SweepShapeAgainstCollisionTree` | Combines xf with shape->transform, offsets a copy of the matrix by the Vec2 delta, unions the shape's bounds (shape->vf_0x28) before and after the move, walks the tree's nodes (nodeCount, nodes[i], mi... |
| `0x7100e1bca4` | `ConstructBillboardManager` | Placement-constructs a 0xe0-byte object holding three CRntDictionary members (one keyed by u32, two by CStrId), each built with 0xe and then ResizeBuckets(11), and zeroes the word at +0x48. Its only c... |
| `0x7100ee7134` | `ClearSubAreaChangeIdLists` | Calls Clear() on all six CRntVector members of the set (+0x0, +0x28 string-id lists; +0x50, +0x78, +0xa0, +0xc8 file-path-id lists). CSubAreaManager_ChangeSubAreaResources and fn_7100ee8044 call it fi... |
| `0x71011b69d8` | `GetGuiCompositionHandleByName` | Resolves the name to a path (fn_71011b66fc). Lazily creates the registry g_unk_7101d4b5a0 (0x70 bytes) and tests the path against it (fn_7100087850). Fetches the source (fn_71011b6208) and its cached... |
| `0x7100105f94` | `SetSoundLevelOverTime` | Converts `level` through fn_710010aaa0 and returns early if +0x64 (current) already equals it; caps the result at 16000, with -1 also meaning 16000. With time == 0 it writes current, start and target... |
| `0x7100110664` | `SetOBox2DAngleAndRebuildAxes` | Takes a base::spatial::COBox2D*, stores angle wrapped through fn_710007a1d0 into ->angle, then writes axis_x = (cos, sin) and axis_y = (-sin, cos) of angle + ->offset. Collision callers (fn_7100d685c0... |
| `0x710015bf40` | `ScaleMatrixYByAspectRatioAndNegateElement7` | Multiplies the UnkMatrix44 by a scale matrix built by fn_7100079138(1.0f, scale, 1.0f), stores the product back with UnkCopyMatrix, then negates m[7]. A scale that is not positive is replaced by fn_71... |
| `0x710015f770` | `SetGraphicsSlotPointer` | Returns at once for index > 15. A non-null ptr is stored in g_unk_716e2a9730[group][index].ptr and its .dirty flag is set. A null ptr clears a slot that holds a pointer and calls the global callback g... |
| `0x71001cdd18` | `PopPairListStackAndReapplyTop` | Decrements the count of the CRntVector of 0x90-byte entries (count-prefixed lists of up to 16 u32 pairs) at +0x317a9e0 and clears the dropped entry's count. It then passes the new last entry to fn_710... |
| `0x710020a5a0` | `SetNode2DScale` | Builds a scale matrix via fn_7100079138(scale->x, scale->y, 1.0f) and copies it into +0x110, stores the scale at +0x154 and +0xec, and sets the flags at +0xf7 and +0xfa. Every caller passes it a node... |
| `0x7100219588` | `IsPositionOnScreen` | Calls fn_7100150d30 on the view's field_0x108 from fn_71001fce38(field_0x220, a, b) with pos, getting integer x/y. It returns x and y within [0, width*scale] and [0, height*scale]; width and height co... |
| `0x7100286798` | `InitNavQueryFromActor` | Stores `actor` at +0x50 and, when actor->component (+0x240) has a source at +0x1610, copies two computed ids (fn_7100413fd0/fn_7100413fd8), source fields 0x218/0x228/0x208/0x1f8/0x238/0xec/0xf0, the s... |
| `0x710070f240` | `RemoveU32ValueFromLinkedList` | Walks the singly linked list at +0x8 (count, head, tail, allocator) for the first node whose u32 value equals `value`. It unlinks that node, fixing head or tail, and decrements the count, clearing hea... |
| `0x71007455dc` | `GetPositionFromParentAndOffset` | Returns the vector at +0x2c as-is when the int at +0xd8 equals 1 or the pointer at +0x10 is null. Otherwise it returns fn_7100745e24(+0x10) plus the +0x2c vector, componentwise. The sibling fn_7100745... |
| `0x71002b1a3c` | `GrowOwnedListArrayAndGetListAt` | Returns &self->GrowAt(index) on a base::global::CRntVector<UnkOwnedList>*: the array is grown with new empty lists when index is past its end, then the element at index is returned. Its caller fn_7100... |
| `0x71002b2e9c` | `ConstructNavMeshItem` | Default-constructs a 0x208-byte record: +0x0 = 0, CStrId at +0x8 built from CStrId::Empty(), +0x10 = -1, sub-object at +0x18 via fn_710002f4e4, two CRntVectors at +0xc8/+0xf0 (flags 0x57), clears +0x1... |
| `0x71002cd854` | `ReserveListStrIdElementVector` | When capacity is below the request, allocates capacity*0x48 bytes through allocator vf_0x40 with the vector's flags, move-constructs each element (a CRntVector list at +0x0, a CStrId at +0x28, three w... |
| `0x71002ce520` | `InitLaunchPatternAndConfigStatics` | Unit static initialiser: InitHeaderIds on g_unk_71726a8900, then registers reflection types under the strings "SLaunchPatternStep", the CollectionTypeMapper<TLaunchPattern> iterator value_types, "TLau... |
| `0x7100359310` | `EInputAimDir_InitStatics` | Initialises the unit's statics: InitHeaderIds, InitId for "MELEE_COUNTER", "MELEE", "diss", "SPRCHARGE_WEAPON_BOOST", "SPRSHOT_WEAPON_BOOST" and "AutoLockOn", constructs the tunable g_unk_71726b1438 (... |
| `0x7100359b10` | `EAimDirection_InitStatics` | The function calls InitHeaderIds on the unit's statics (g_unk_71726b1c38). It then calls InitEnum on TypeObject<EAimDirection>::object with the string "EAimDirection", passing the enum's factory (fn_7... |
| `0x71003eed80` | `InitBigkranXSpitLaunchPatternStatics` | Unit static initialiser: InitHeaderIds(&g_unk_71726c2418.ids), then registers the reflected types "SBigkranXSpitLaunchPatternStep", the CollectionTypeMapper<TBigkranXSpitLaunchPattern> TKeyElementIter... |
| `0x7100464520` | `InitSpinjump2attackCannonshotIdOnce` | Under the guard g_unk_71726cb9b8 (__cxa_guard_acquire/__cxa_guard_release), it placement-constructs a CStrId from the string "spinjump2attack_cannonshot" at g_unk_71726cb9b0, then registers CStrId_Des... |
| `0x7100467e70` | `InitSpinjump2AttackDashslashStrId` | Under the guard g_unk_71726cbba0 (__cxa_guard_acquire/__cxa_guard_release), it placement-constructs a CStrId from the string "spinjump2attack_dashslash" in g_unk_71726cbb98 and registers CStrId_Destro... |
| `0x7100469df0` | `InitSpinjump2attackUppercutId` | Under the __cxa_guard on g_unk_71726cbe88, it constructs a CStrId from the string "spinjump2attack_uppercut" in g_unk_71726cbe80 once and registers CStrId_Destroy for it at exit through fn_7100000250. |
| `0x7100572360` | `InitStatics_EEmmyAlertLevel_EGrabEmmySamusQTEMode` | The unit's static initialiser: it calls InitHeaderIds on g_unk_71726e3390.ids, then InitEnum on TypeObject<EEmmyAlertLevel> with the string "EEmmyAlertLevel" and on TypeObject<EGrabEmmySamusQTEMode> w... |
| `0x710086e288` | `DestroyStrIdArrayOf5` | Runs ~UnkStrIdTwoStep on self->ids[4] down to ids[0], a 5-element array of two-step string ids in a 0x28-byte record. Its only caller, fn_710086e0ac, uses it to release self->ids78 before resetting id... |
| `0x7100964b64` | `DestroyThirteenStrIds` | Runs ~UnkStrIdTwoStep on ids[12] down to ids[0] of a 0x68-byte record (13 string ids, last to first, loop fully unrolled) and does nothing else. Its only shown caller, the destructor fn_7100964974 of... |

### Rejected (placeholder kept)

- `0x7100d5c518` `QueryBvhTreeAlongSegment`: right, evidence not true; The function orders the two input points into 2D bounds, walks the BVH nodes against them, passes the unsorted pair to the leaf test, and falls back to the first matching sub-tree'...
- `0x7101037bc0` `FillRandomizedSoundDescFromSoundDef`: right, evidence not true; The name fits: the function fills the caller's UnkInlineSoundDesc from the UnkSoundDef. It picks the file path with rand(), randomises +0x38, +0x44 and +0x48 around the bases at +0...
- `0x71010dde80` `Sort3EntriesBreakableTileGroupsLastAtSameDepth`: vague, evidence true; The code matches the evidence: a libc++ __sort3 that returns the swap count, with Less(a,b) true only when the field_0x38 floats are within 1e-5 and only b's chain field_0x0→field_...
- `0x7100286920` `SetQueryPointCellSideAndMode`: right, evidence not true; The code stores the point at +0x70, the cell at +0x78 and the side at +0x7a, and derives the u32 at +0x7c (1 for side 0xff, else 2 when cell != 0xffff, else unchanged), so the name...
- `0x71004a9c40` `InitCooldownXBossLavaCarpetStatics`: right, evidence not true; Calling it a static initialiser of the CooldownXBossLavaCarpet unit is right. It calls InitHeaderIds, InitEnum for "ELavaCarpetState", and registers the CRntVector<std::unique_ptr<...
- `0x7100569f34` `NavQueryFilter_ScaleValueByFiveForNavMeshEntry`: wrong, evidence true; The evidence is accurate: the function returns value*5.0f when fn_71002b005c(fn_710027a33c(global->navmesh, key)) is true, skips on (~key & 0xffff)==0 or the byte at +0x611 of the...

### Judged right, but held back: a behavioural name for a function nothing under src/ calls, with evidence that cites no string and no reflected member name

- `0x71010de570` `SortFiveEntriesBreakableTileGroupsLast`: Calls fn_71010de270 on the first four entries, then moves the fifth down past each entry it is Less than, counting swaps, and returns the swap count (libc++ __s...
- `0x71002b26fc` `InsertIdKindKeyNodeIntoHashSet`: Builds an UnkIdKindKey(id, kind), hashes it with fn_71002874e0, allocates a 0x10-byte node (hash, key, next) through the allocator at +0x50 (vf_0x40 with alloc_...
- `0x7100343c18` `CacheCharClassAimComponentAndCopyValues`: Calls the base step fn_71010c41bc(self, arg) and keeps its result; checks the object at +0x10 against the CCharClassAimComponent class (fn_710009d50c with fn_71...

Cost: $1.63 at the batch rate (ledger), $0.06 per landed name.

**Declare 68 more reflected classes: CFilePathStrId is an 8-byte member (#706, 2026-11-24).**

`tools/gen_classes.py` declares 68 more reflected classes (1,133, was 1,065), and their 68 reflection sources
are regenerated in the declared form: `sizeof(T)` and `offsetof(T, member)` in place of bare sizes and offsets.
Byte-identical: `verify.py --regen gen_classes,gen_reflection,gen_statics` passes with 0 regressions, and a
second pass in the same order leaves an empty diff.

The one hand-made change is a line in `MEMBER_TYPES`: `base::global::CFilePathStrId` is now a member type, 8
bytes with alignment 8, from `base/global/CFilePathStrId.h`.

**Name 210 functions in unnamed units from reviewed proposals (pool 3, round 2) (#705, 2026-11-24).**

Tier 3, round 2 of the wider naming pool: unit directories with no class name (`Unk...` directories and the address-named `src/game_*` folders), functions with status `O` only. Names here carry no class prefix and describe the function on their own. Round 1 is #690.

The pool's remainder (1,709 requests) was built in one go (`build-propose --pool 3 --max-tokens 2500`) and split into eight batches at unit boundaries. Four of them were sent: chunks 1, 2, 6 and 7, 902 requests in all. Chunk 8 is in its own PR. Chunks 3, 4 and 5 (709 requests) were left unsent: the shared ledger is near the $200 of credit, and this work's share of it is spent. Their functions are still unasked, and a later run will pick them up, because `--pool 3` skips only what has been answered.

- **Proposals** (`prop-t3x-1`, `-2`, `-6`, `-7`; reviewed together as `prop-t3x-all`): 902 requests in 303 unit directories; 320 named, 582 declined.
- **Review** (`rev-t3x`, a separate batch that sees only the code, the name and its one-line evidence): of 320, 296 right (22 of them with evidence not judged true), 23 vague, 1 wrong, 0 no verdict.
- **Applied: 211 names**, each through `tools/rename.py` (a rename changes no code). Held back by `apply`:
  - 63 unanchored names: a behavioural name, no caller under `src/`, evidence with no string and no reflected member name.
  - 46 rejected by the review.
- **The tier's survival test still holds**: 211 applied of 320 named.
- **Cost** (ledger, batch rate): proposals $1.91 + $2.59 + $2.22 + $2.19 = $8.91, review $4.14, $13.05 in all, $0.06 per landed name. The cost line below counts only the review, because the proposals were reviewed as one combined file.

**A person's read of 15 applied names** (`random.Random(1509)`), each against its source: 14 accurate, 1 possibly misleading. `ConstructTypeRegistry` builds the singleton its own source calls `UnkVersionRegistry`, and "type registry" is not shown. The tier continues: its stop is more than one wrong or misleading name in a read. `0x71000a4598` was taken back to its placeholder with `rename.py --revert` before merge, so this PR lands **210** names; the table below still lists it.

**Independent read before merge** (a fresh reader given only addresses, names and the code on this branch, not the pipeline's reasons or verdicts; 15 names drawn with `random.Random(2705)`): 15 right, 0 vague, 0 wrong. Nothing dropped. It noted that `CallScriptFunctionIntoPropBag` is byte-identical to its twin `CallScriptFunctionByName`, so nothing in the code says which twin should get which name.

### Applied names

| Address | Name | Evidence (cut to 120 characters) |
|---|---|---|
| `0x7100118be8` | `IsPolylineClockwiseXY` | Sums (b.x - a.x) * 0.5 * (a.y + b.y) over the 12-byte points (x and y only) and returns sum >= 0. The wrap-around edge c... |
| `0x7100119f3c` | `EraseTwelveByteEntryAtIndex` | For an index below the count at +0x8, the loop moves each 12-byte UnkEntry108 after the index down one slot in the array... |
| `0x7100119f98` | `SetPolylineClosed` | Stores the bool argument at +0x2c, the flag fn_7100118be8 in the same unit tests to decide whether the edge from the las... |
| `0x7100142504` | `EraseChainedMapNodeByU64Key` | Hashes the 64-bit *key by its low 32 bits modulo bucket_capacity (+0x1c). It walks the bucket's chain (+0x20) through At... |
| `0x7100146d0c` | `FindEntryIndexByKeyInHolderList` | Sets *out = -1, walks the list at self+0x160->+0x78 (count +0x24, entries +0x40), compares entries[i]->+0x10->+0x30 with... |
| `0x71001542f0` | `WriteBytesToEnabledBufferAtOffset` | Returns unless self is non-null, the bool at +0x34 is set and the data pointer at +0x0 is non-null; otherwise memcpy(sel... |
| `0x7100154538` | `ReleaseCountedResourceHandle` | Reads the handle's pointer and, when it is non-null, decrements its ref_count. It calls fn_710001737c on the resource wh... |
| `0x71001cb410` | `CreateModelInstanceInSceneRegistry` | Allocates 0x29d0 bytes via fn_71000839a0(0x29d0, flags) and constructs it with fn_7100198aac. If an owner is passed it c... |
| `0x71001ab3dc` | `ReadSevenU16RecordFieldsAtIndex` | Returns early unless the owner's table at +0x10 is non-null, its byte flag at +0x0 is set and index < table count at +0x... |
| `0x71001bb9c8` | `LoadAndSwapPartResourceByPath` | Calls fn_710019ffe8(g_unk_716e352450, path, true) and returns false if that yields null. Otherwise it stores the result... |
| `0x71002682e8` | `ReserveSmartLinkEntryVector` | Instantiates CRntVector Reserve over 16-byte (string id on pool g_unk_7101d47200, counted ref) elements: if capacity < r... |
| `0x71011939dc` | `CreateAndCacheResourceOnLookupMiss` | Called by fn_71011938bc only after its hash lookup (self->buckets +0x10, count +0x18, bucket_count +0x1c) misses. It pic... |
| `0x71001fe260` | `CopyConstructRntVectorOf28ByteEntries` | Placement-constructs a vector of 0x28-byte entries at dst from src: copies step, field_0x14, flags and allocator, reserv... |
| `0x7100217e50` | `AreAllMaskBitsSetInFlags` | The body is `return (mask & ~flags) == 0;`, which is true exactly when every bit of `mask` is also set in `flags`. Both... |
| `0x7100225550` | `ConvertToMovieDecoderType` | Maps 0..4 to 1..5 and anything else to 0; its only shown caller, the CMovieStreamNx constructor fn_710022586c, casts the... |
| `0x71002874e0` | `PackIdAndKindIntoHashKey` | Returns (u32(b) << 16) / a, with the u8 kind in bits 16-23 above the u16 id. fn_71002b26fc stores the result as node->ha... |
| `0x71000ed224` | `InitRntFileWriterAndWriteHeader` | Clears the u32 at +0x0, stores `file` at +0xc88, then, when fn_71000e6ce0(entry,&a,&b) returns true, writes three fields... |
| `0x71000ef9cc` | `WriteBoolAsTrueFalseText` | snprintf(self->text, sizeof(self->text) /*0x200 buffer at +0xc*/, "%s", *value ? "true" : "false") then returns true; si... |
| `0x71000efb50` | `FormatBgra8ColorAsRgbaText` | snprintf into the writer's 0x200-byte text buffer at +0xc with format "%d,%d,%d,%d", printing the four input bytes in or... |
| `0x7100d8ce3c` | `DestroyOpsEntryVector` | Casts self to base::global::CRntVector<16-byte entry> and calls Free(). Each entry's destructor calls ops->destroy (the... |
| `0x71000cce60` | `AssignFilePathStrIdFromRefCountedStringHandle` | If holder != self, it increments the holder object's ref count at +0x44. It then builds a new id from the CRntString at... |
| `0x71000ccf08` | `AssignCStrIdFromStringHolderHandle` | If holder != self, it increments the u32 refcount at +0x44 of *holder, builds a CStrId on the default pool with CStrId_C... |
| `0x71000e755c` | `GetReflectedFieldTypedPtr` | When the field's offset at +0x8 is not 0xffffffff, it returns {type +0x10 refined by fn_710009dcd8, owner->data(+0x8) +... |
| `0x710010f838` | `IsCapsuleCentreInsideCircle` | It reads circle centre x, y and radius (floats 0, 1, 2) and capsule centre x, y (floats 0, 1). It returns radius*radius... |
| `0x7100132c60` | `SampleClockAndUpdateElapsedSeconds` | Calls fn_7100080fb4(g_unk_7101d47328) and stores the s64 result in g_unk_710b371098. If it is greater than the start sta... |
| `0x710015f810` | `FillRenderTargetSlotByFormat` | Switches on `format`: case 2 calls fn_710015f880, case 5 calls fn_710015fd50 and case 6 calls fn_710015fff0(out, width,... |
| `0x71001622e0` | `GetBufferCapacityOrZero` | Returns the u32 at +0x1c of the buffer, or 0 when the buffer pointer is null. Both callers, fn_71001c01fc and fn_71001c0... |
| `0x71001d796c` | `CreateBlockArrayPoolOf0x3d0ByteBlocks` | The whole body is UnkBlockArrayPoolCreate<0x3d0>(self, n, flags, allocator) on a UnkBlockArrayPool* (base/UnkBlockArrayP... |
| `0x71007453a8` | `StartColorFadeFromToOverTime` | Writes time to +0x128 and +0x12c, the `from` colour to +0x140 and the `to` colour to +0x130, the flag argument to +0x150... |
| `0x7100104600` | `LoadUseCounterLimitsFromFile` | Opens the file at g_unk_7101a1bd30 with mode "rb", seeks to offset 8, reads a u32 shared limit into +0x0 and a u32 count... |
| `0x71001047e0` | `GrowCounterVectorAt` | Returns &v->GrowAt(index) on a CRntVector of 12-byte {key, limit, count} entries, the vector grown on demand. Its only c... |
| `0x7100105da8` | `SetSoundVoicePitchOverDuration` | If field_0x11e is clear and the target differs: when b > 0 it starts a ramp from field_0x3c (copied to 0x40) to target a... |
| `0x710010ba00` | `InitSndEnumTypesAndLowPassCutoffs` | Registers seven reflected enum types: fn_7100109230 etc. are called with CStrId "base::snd::ESndType", "EAttenuationCurv... |
| `0x710010c570` | `RegisterCAABoxReflection` | Calls InitClass on g_unk_7108b6d3d0 with the string "base::spatial::CAABox", passes it to fn_710009ec00, then calls Init... |
| `0x710010ddc4` | `ReadWordAndRectArrayFromFile` | Reads an s32 count with CRntFile_Read, reserves that many elements, then for each element reads a u32 word and four f32s... |
| `0x710010e15c` | `ComputeBoxCentersMeanSquaredDistanceToPoint` | For i in [begin, end) it reads each box (growing the array when `grows` is set), takes the centre ((Float0+Float2)/2, (F... |
| `0x710010e364` | `ResizeBoxVector` | Calls Reserve(n) on the vector (reallocating via allocator->vf_0x40 when capacity at +0xc is below n). Constructs each n... |
| `0x7100118124` | `FindNearestPolygonEdgeAndAdjacentEdgeAtVertex` | Calls fn_7100117ba0(polygon, point, edge, t, &found, distance, false, empty, empty) and copies found into *closest. If *... |
| `0x7100118788` | `PolygonHasAdjacentEdgeAlongDirection` | Computes dot of edge `vertex` (Edge(vertex), end - start) with dir->x/y. If dot > 0, returns true when the polygon is cl... |
| `0x7100118c78` | `ReversePolygonVertexXYOrder` | Takes the edge count (count minus one when the polygon at +0x2c is not closed) and, for i while i < (edges-1)*0.5, swaps... |
| `0x71001190a0` | `GetAdjacentPolygonEdgeAlongDirection` | Takes the polygon's edge at `vertex` (vertex to next vertex, wrapping) and stores the dot product of its direction with... |
| `0x7100119c1c` | `ResolvePendingPolygonWinding` | Returns unless the closed flag at +0x2c is set; when state at +0x40 is 4 it computes the shoelace signed area over the 1... |
| `0x7100119d3c` | `SetPolygonWindingDirection` | It returns early when state (+0x40) already equals the requested value (2 when flag is set, 1 otherwise). When the close... |
| `0x710011f95c` | `ErasePolygonArrayElementAt` | When index < count it destroys data[index] (~UnkPolygon48, which frees the vertex array), move-constructs each later 0x4... |
| `0x71006e75e8` | `SetXParasiteEffectAndBindingSlots` | Writes !on into the shape's byte at +0x114 when shape->field_0x11c is set. When on and field_0x14724 != 4, it calls fn_7... |
| `0x71006ea584` | `RebuildXParasiteEntriesFromList` | Releases every weak handle in self->entries (+0x14740) and sets count to 0. For each 0x40-byte element of the {data, cou... |
| `0x71006f8ca0` | `MoveConstructObjectRegistry` | Moves name (+0x8), records table (+0x18), objects array (+0x68), the array at +0x98 and graph (+0xc8) from `other` and e... |
| `0x71006f9368` | `CreateAndRegisterObjectByNameAndId` | Allocates a 0x70-byte object via fn_71000839a0, constructs it with the owner pointer, the CStrId at `data`, the id `mode... |
| `0x71006fa894` | `CountListsInAllRegistryRecords` | Loops i over records.count (+0x28 of the object: the keyed table at +0x18, count at +0x10). For each 0x30-byte record it... |
| `0x71006facbc` | `RefreshRegistryObjectGraphNodeIndices` | Sets +0x8 to CWorldGraph_FindNodeIndexById(owner(+0x68)->graph(+0xc8), &key at +0x10), clears the u32 vector at +0x18, t... |
| `0x71006fb514` | `AppendU32KeyU64ValueToSmallDictionary` | Treats `map` as a `CRntSmallDictionary<u32,u64>` (values +0x0, keys +0x8, count +0x10, capacity +0x14, step +0x18, flags... |
| `0x710013c2ac` | `AppendEmptyTunableGroupWithId` | When count == capacity it grows the parallel key/value arrays by step through fn_710013ec80. It copies the CStrId key in... |
| `0x710013c5cc` | `FindTunableObjectByName` | Takes a registry of two parallel arrays (objects, names, count) and a C-string name. When `qualified` is true it compare... |
| `0x710013c834` | `ReplaceAllSubstrings` | If str->length is 0, returns a copy of str. Otherwise it copies str, then loops on CRntString_Find(result, from, pos). F... |
| `0x710013d35c` | `WriteGroupedIdValueLinesToFile` | Iterates the list from fn_710013318c to fn_7100133194 (0x160-byte lines). Whenever a line's group (+0x8) differs from th... |
| `0x710013ef1c` | `MoveConstructTunableGroup` | Placement-constructs self as an UnkTunableGroup with three empty lists, copies other->field_0x78, and for each of other'... |
| `0x710070f098` | `SetKeyEntryInListSortedByValueDesc` | Walks self->head for a node whose low 32 bits equal key and Removes it. It then packs {key, value} into an 8-byte entry.... |
| `0x7100772eb0` | `ConstructResolvedLinkToTarget` | Sets the vtable to g_unk_7101a20998+2 and then g_unk_7101a33fa0+2 (base, then derived). Empties the callable array (data... |
| `0x710077a700` | `AppendCallbackSetPairVectorEntry` | Takes a CRntVector of 0x80-byte UnkSetPair_b0230 entries (two UnkCallbackSet_7101a20950) and an element. When count >= c... |
| `0x710077ae90` | `ResizeCallbackSetPairVector` | Calls CCentralUnitComponent_ReservePairEntryVector(self, n), then placement-default-constructs UnkSetPair_b0230 (two Unk... |
| `0x71007dacbc` | `UpdateCountdownCameraShake` | Computes elapsed(+0xc0)/total share, evaluates tunable curve_0x48 and lerps field_0x3c..field_0x40; looks up camera FX g... |
| `0x71007daf04` | `TriggerCountdownStagesByElapsedShare` | Returns early when the tunable total (+0x38) is zero; computes the share elapsed*100/total from +0xc0 and, for each of t... |
| `0x710086e0ac` | `DestroyHeatableShieldValueRecord` | Destroys a 0xd0-byte value record in place. It calls fn_710086e288 on the five-id record at +0x78, Resets the CStrId at... |
| `0x71008cdf84` | `BreakDoorVignettesAndNotifyDoorOpened` | It calls fn_71008d1944(door, true). For each part at +0xbd8 (count at +0xbe0) whose vf_0x20 returns false, it resolves t... |
| `0x71008cf9f4` | `ReadDoorOpenAndShieldFieldsFromFile` | Calls the base loader fn_710024fc0c(self, file), returns when file->position >= size, then reads with CRntFile_Read/CRnt... |
| `0x71008d0ef4` | `OpenDoorUnlessOpen` | Returns false when the state machine at +0x420 already has current->id == 1. Otherwise it requests state 1, starts fn_71... |
| `0x71008d5c1c` | `IsPlayerOutsideDoorBounds` | Takes the actor fetched from the game manager singleton via fn_7100dec788 and returns false when there is none. It proje... |
| `0x710097bb7c` | `ConstructStrIdVectorFromIdArray` | It zeroes data/count/capacity of a base::UnkStrIdVec, stores step and flags, takes the allocator or GetDefaultAllocator(... |
| `0x710097ecf0` | `InitMagnetGrappleTransitionIdStatics` | This is the unit's static initialiser. It calls InitHeaderIds on g_unk_717273ad40.ids, then builds four two-id string-id... |
| `0x7100985a08` | `IsCircleAtTargetPositionFreeOfCollision` | Takes the target's position (target->vf_0x188), builds a CCircleShape2D-style circle with radius = grapple movement tuna... |
| `0x71009e3188` | `ApplySamusForwardBackwardScaleOrReset` | When self+0x5258 is not 1.0f, it checks the actor's component at +0x220 against the CStrIds "forward" and "backward" via... |
| `0x71009e73cc` | `GetMovementSpeedLimitAndDecayRate` | Fills out {x=0, y=10} by default. If the fn_7100d2caa8 track query on actor+0x220 returns a record, it sets y = rec+0x18... |
| `0x71009ea664` | `IsCapsuleSweepAheadInFacingDirectionClear` | Returns false unless +0x3a8 is set. It fetches the collider named by g_unk_7172740fe0 from the actor's collision contain... |
| `0x71009eee34` | `SetSamusLegOverrideKeyActive` | If `active`, it adds `key` to the key list at self->timer (fn_710002fd10) and calls vf_0x78 on leg0 and leg1; otherwise... |
| `0x71009f12f0` | `InitSamusMovementStatics` | The function is the unit's static initialiser. It calls InitHeaderIds and sets ids for the strings "CharacterFloorSlide"... |
| `0x710014d838` | `ResizeStrIdEntryArray` | Reads the u32 count at +0 of an array of 0x20-byte entries starting at +4. When growing, it builds each new entry with f... |
| `0x7100a8e614` | `DisableAllModeTableIdsOnActorComponent` | Loops over all 8 entries of the mode table g_unk_7172751a60. For each entry it takes the key hash of the entry's id and... |
| `0x7100a95868` | `PushCopyOntoCallbackSetArray` | Computes the grown capacity from count, capacity and step (hanging if count still reaches it), calls CCharClassWaterPool... |
| `0x7100a96560` | `InitThermalDeviceComponentStatics` | Unit static initialiser: InitHeader(g_unk_7172752700), then registers the reflected types named by its strings "SDoorInf... |
| `0x710014f074` | `InitPpMixerShader` | Passes the string "pp_mixer" to fn_710014c890 on the object. It calls fn_710014cb78 three times and fn_710014cf94 six ti... |
| `0x7100ad0380` | `CollectRecordChildrenAcceptedByFilter` | fn_7100ad0380 sets out->count = 0, walks self->children (vector at +0x20, data/count), and calls out->PushBack(child) fo... |
| `0x7100ad2e20` | `GetPathRootIdValue` | Lazily builds a function-local static holder whose UnkValue is a CStrId taken from the id table g_unk_7101d552d0 at offs... |
| `0x7100ad3118` | `ConstructValueArrayFromSeparatedText` | Initialises the UnkErasedVector (step 10, field_0x14 true, flags 0xf, allocator from GetDefaultAllocator), then loops CR... |
| `0x7100ad32d0` | `ParseValueFromBracketedNumberOrStrId` | If text->data[0]=='[' and the last char is ']', it strtol's data+1 (base 10) into a u32 returned as a value typed refl_T... |
| `0x7100ad3404` | `ConstructErasedValueVectorFromArray` | Sets step=10, data/count/capacity=0, field_0x14=true, flags=0xf and allocator=GetDefaultAllocator(). Grows capacity to `... |
| `0x7100ad3614` | `JoinValueListIntoSeparatedString` | Takes a {data, count} list of 0x10-byte typed values (type at +0x8). An empty list yields an empty string via fn_710007e... |
| `0x7100ad370c` | `FormatValueAsTextPieceBracketingUnsigned` | Tests value->type == fn_7100005178() (the type the sibling parser fn_7100ad32d0 gives a "[number]" piece). If so, the re... |
| `0x7100b1e3fc` | `DispatchEventToHandlersForKey` | Returns early if event->handled (+0x1a) is set or event->source->field_0x10 is null. Otherwise looks up event->key (+0x8... |
| `0x7100b37b80` | `GetMinimapMarkerColorForKind` | Reads the first word of the kind argument, compares it with nine globals (g_unk_71727c7fe8..g_unk_71727c8028) and return... |
| `0x7100b44344` | `UpdateMapMenuTeleportButtonLabels` | Looks up the id at +0x4a8 in the list at +0x8f0/+0x8f8. It sets the label of the button at +0x338 to "#GUI_MAPMENU_LABEL... |
| `0x7100b4f074` | `CreateAndAttachEndingRewardsGalleryComposition` | If the pointer at +0x8 is null, it looks up the composition named by the string "EndingRewardsGalleryComposition" (fn_71... |
| `0x7100b4f408` | `SetFileMenuHardModeButtonTitleAndContentState` | Strings "Content", "ListComposition.Button3", "USER_DATA"/"HardModeUnlocked" (the blackboard value is passed to fn_71011... |
| `0x7100b51178` | `AttachCompositionRootAndSetListCompositionFlags` | Returns early when target mode (+0x280) is 5 or 8. Otherwise it writes self->root (+0x8) into target+0x270. It looks up... |
| `0x7100b51d40` | `SetUpFileMenuScreenAndSlotHeader` | Stores the owner's lazily resolved root at screen+0x268 and sets the timer at +0x10 to -1. When the screen's string at +... |
| `0x7100b5206c` | `TickFileMenuNewChozoMemoriesPromptTimer` | Returns unless the f32 at +0x10 is >= 0, adds dt and once it reaches 1.0 sets it to -1. It then stores false under Qid(g... |
| `0x7100b52284` | `SetUpFileMenuListComposition` | Copies the game manager's string at +0x7f0 into the screen's +0x288 via CRntString_Assign; returns if the screen's mode... |
| `0x7100b52460` | `DestroyMainMenuSoundMember` | The only caller is the always-inline destructor of CMainMenu's member at +0x2f8 (in CMainMenu_Dtor). The function sets t... |
| `0x7100b532a0` | `StepTitleScreenPhasesByState` | Switches on state (+0x10) to call the phase functions fn_7100b53448, fn_7100b538b0, fn_7100b53b44 and fn_7100b53d58 for... |
| `0x7100b8a428` | `ReadLengthPrefixedStrIdFromFile` | Reads a u16 length with CRntFile_Read(file,&length,2,1), then that many bytes into a 0x80 buffer, NUL-terminates it, has... |
| `0x7100b8ad14` | `GetTimeKeyAtGrowingWithDefaults` | It returns &data[index] of a CRntVector of 12-byte keys. When field_0x14 is set and index >= count, it grows the capacit... |
| `0x7100b8e430` | `InitActionEnumStatics` | Static initialiser of unit 1730: it calls InitHeaderIds(&g_unk_71727697a0) and then InitEnum for "EActionProps", "EActio... |
| `0x7100b93d70` | `AddButtonFromTemplateToList` | Creates a display object from the template via fn_71011b63c4 and returns null unless it is a GUI::CButton (type check fn... |
| `0x7100159660` | `ClearColorAndDepthStencilTargets` | If a: flushes a pending bind (g_unk_7101a1d7d8 → g_unk_716e29b7d8 with g_unk_716e29c680), then for each non-null entry o... |
| `0x7100159f90` | `DrawIndexedFromCurrentState` | Returns at once when the count argument is 0; a count of -1 is replaced by the value at +0x24 of the state from fn_71001... |
| `0x710015a8c0` | `SetDepthCompareFunc` | Returns at once if mode equals the cached g_unk_7101a1d7e8. Otherwise it sets the dirty flags g_unk_7101a1d7c5 and g_unk... |
| `0x710015afd0` | `SetStencilOpsIfChanged` | Returns early when (a,b,c) equal the cached g_unk_716e29c698/69c/6a0; otherwise stores them, remaps each 0-7 value throu... |
| `0x710015b650` | `PushStencilStateAndApply` | Clears g_unk_716e29c6d0.applied; returns false when count > 0x3e; otherwise copies *request into entries[count] and incr... |
| `0x710015b8a0` | `PopStateStackAndApplyNewTop` | It reads g_unk_716e29c6d0.count and clears .applied. When count >= 2 it decrements count and, if apply is true, re-appli... |
| `0x710015d900` | `BindProgramAndUniformBlocks` | Returns early when g_unk_716e2a3448 already holds the record and g_unk_7101a1d810 equals `second`. Otherwise it stores t... |
| `0x710015dc04` | `FindBlockHandleByName` | Copies `name` into a function-local scratch CRntString with CRntString_AssignCString. It then loops i over table->block_... |
| `0x710015ddc0` | `FindUniformLocationByName` | kind 0/1/2 selects self->tables[0..2] (null otherwise); the name is copied into a static scratch CRntString whose key is... |
| `0x710015ef10` | `InitBinariesSourcesStatics` | Takes no arguments and is called by no hand-written source. It builds the CStrIds "binaries" and "sources" in place insi... |
| `0x710015fff0` | `CreateRowStridedTextureRecord` | Takes the next record g_unk_716e2a3568[g_unk_716e2a7568] (fails while the count is >= 0x800) and sets format 0x37, width... |
| `0x710016ac04` | `ResetRefsMatchingIdAndAppendTargetEntry` | Behind the model's field_0xa9 and field_0xb0 flags, it walks target->refs (+0x38, count +0x34) and, for each ref whose k... |
| `0x710016b34c` | `EraseTargetIdEntryAt` | Takes a CRntVector<UnkEntry_u207>* and u32 index; if index < count it Resets data[index].id (CStrId), copy-constructs ea... |
| `0x71002b1270` | `ObjectKindMatchesFirstSetMaskBit` | For a non-null obj, takes the lowest set bit among mask bits 2..10 and returns true only if fn_7100c9e960(obj) equals bi... |
| `0x71002b2330` | `ConstructHashTableWithPrimeBucketCount` | Placement-news a table at the given address: bucket pointer vector (data/count/capacity, growth step 10, flags from the... |
| `0x71002b3524` | `ReadNavMeshItemCellIds` | Reads a u32 count with CRntFile_Read(file,&count,4,1), calls Reserve(count) on the CRntVector<u16> at +0xc8 and stores c... |
| `0x71002ce01c` | `EraseEntry48AtIndex` | Checks index < count, runs ~UnkElement on data[index] (releasing the CStrId at +0x28 through StringPool_Release), move-c... |
| `0x71002f7c08` | `ReserveStrIdCountedRefDictionaryCapacity` | If capacity is below the requested count, it allocates new value (UnkCountedRef_b53) and key (CStrId) arrays through all... |
| `0x7100349f28` | `TurnAimAngleTowardTargetWithBandSpeed` | Unwraps `target` near the angle at +0x2b8 (fn_710007a170). It then moves +0x2b8 toward the target by the tunable's speed... |
| `0x710034f374` | `CacheShotOrientationAxis` | Clears the byte at +0x990; queries the animation component of the actor at +0x30 (+0x220) via fn_710117b08c for the trac... |
| `0x710054095c` | `PassEmmyBarrierStrIdToManager` | Uses static CStrIds "emmy_barrier" and "emmy_no_barrier". When barrierFlag (+0x14c35) is set it passes one of them to fn... |
| `0x71000a4598` | `ConstructTypeRegistry` | fn_71000a4598 is passed to Singleton<UnkVersionRegistry, 0x1a8, fn_71000a4598> in fn_7100015c70, so it constructs that 0... |
| `0x71000a497c` | `SetUpTypeRegistry` | Runs every function in the start-hook list g_unk_7101d5bdd0 on the registry, calls fn_71000a4b60, then for each converte... |
| `0x71000cd338` | `AssignFilePathStrIdFromCString` | If other != self, builds a CFilePathStrId from other->str (the const char* at +0x0 of the source object) through the CFi... |
| `0x71000d8290` | `ShrinkReflValueStrIdTableToFit` | When count != capacity it allocates count-sized arrays through allocator vf_0x40 for UnkReflValue values and CStrId ids,... |
| `0x71000d9de8` | `SwapEraseStrIdValueKeyedByStrIdAt` | Takes a position into parallel arrays of string-id values and string-id keys (both over pool g_unk_7101d47108), shared c... |
| `0x71000db82c` | `EraseKeyedFilePathIdSwappingLast` | Erase(pos) on two parallel arrays with a shared count at +0x10: it releases the value id (pool g_unk_7101d47200, the fil... |
| `0x71000df750` | `EraseU32StrIdKeyedEntryBySwapWithLast` | It takes an iterator into the u32 values array (+0), releases the string id at the same index in the keys array (+8, poo... |
| `0x71000e23ac` | `AssignRntStringVectorFromCString` | If src != self, reads the const char* at *src, builds a CRntString from it, EmplaceBacks it into a temporary CRntVector<... |
| `0x71000e26f8` | `AssignRntStringVectorFromHeldString` | Takes a CRntVector<CRntString>* self and a holder pointer. It skips the work when the holder pointer equals self. Otherw... |
| `0x71000e6db0` | `IsLinkAttributeSet` | Returns false for a null holder. Otherwise it calls CType_GetAttributeValue(self, base::reflection::attr::IsLink()) and... |
| `0x71000e78e0` | `ReadReflectedFieldIntoTypedRef` | If field accessor (+0x18) is set: calls accessor->vf_0x10 with {fn_710009dcd8(obj->type, obj->ptr), obj->ptr} and empty... |
| `0x71000e7a80` | `SetReflectedFieldValue` | If the field's setter (+0x28) is set, it wraps the typed value in a UnkReflValue (fn_71000a1978) and calls setter->vf_0x... |
| `0x710059c970` | `AppendWeakRefIfAbsent` | Takes an owner and an actor and works on the weak-handle linked list at owner+0x80. It gets the actor's handle via GetWe... |
| `0x71000ea16c` | `ClearNamedListNodeBucketSet` | For each of buckets.count buckets it walks the node chain via next (+0x58), destroys each node's CRntVector list (+0x8,... |
| `0x71000eb7c4` | `EraseNamedSetNodeAtIterator` | Checks that the iterator's set and version still match, else clears it and uses bucket -1. It unlinks it->node from its... |
| `0x71005c0f2c` | `CountHydrogigaPartsWithValueAtOrAboveThreshold` | Reads parts[0] and parts[1] at +0x149a8 and their objects (part +0x10), counts how many have f32 +0x4bc >= f32 +0x4b0, a... |
| `0x71005c4630` | `ReserveHydrogigaKeyedTable` | Returns at once if capacity >= n. Otherwise it allocates n*0x58 bytes for values and n*8 bytes for keys through allocato... |
| `0x71000ee314` | `InitReflValueListWithRoot` | Sets self+0x0 to fn_710009dcd8(ref->type, ref->ptr), self+0x8 to ref->ptr and self+0x10 to arg. Clears list.count (+0x14... |
| `0x71000ee9fc` | `ReadReflListingTopEntryByKind` | After fn_71000ee4e8(reader, kind, arg, name) succeeds, it takes the last entry, entries[count-1], of the reader's listin... |
| `0x71000ef764` | `WriteFlagsetValueAsBitNamesText` | Checks the value's type against fn_710009a11c and casts it to CFlagsetType. It reads the bits from value->ptr as 4 or 8... |
| `0x710061c9ec` | `PushBackStrIdEntry` | The function grows the vector with GrownCapacity when count >= capacity and step != 0, and spins forever if count is sti... |
| `0x7100639f7c` | `AddWeakRefOnceAndSetCurrentIfOnlyEntry` | Returns early unless refl_FindTyped<UnkRefl_fn_710063a360>(item) matches. It walks the node list at +0x38 comparing each... |
| `0x710063c670` | `ZeroHeldOwnerCountIncrementOthersAndReleaseHandle` | Stores a u32 from g_unk_71726fa0f8+0x4c into +0xb4. If the weak handle at +0xa8 is set and its target's component at +0x... |
| `0x710063cb28` | `ReserveWeakRefPositionArrayCapacity` | If capacity (+0xc) < n, it allocates n*0x30 bytes via allocator->vf_0x40 with the array's flags. It then copy-constructs... |
| `0x71000f6770` | `AddElapsedTimeToSoundSystemClock` | Initialises a static last time from fn_7100080b7c(g_unk_7101d47328) once, reads the current time, converts the differenc... |
| `0x71000feff8` | `SetSoundChannelLevelsByMask` | Under the mutex at +0x400568 (skipped when g_unk_7108b6ab60 is set), it ORs the handle's bits into the mask at +0x348 an... |
| `0x7100104ae4` | `DecrementCountedKeyUse` | Linearly scans the 12-byte entries at +0x8 (count at +0x10) for the first one whose key equals *key, and if found decrem... |
| `0x71006a23c4` | `SetWeakTargetUnlessCurrentAlive` | Returns at once if target is null, and also returns if the weak handle at +0x2d0 is non-null and its target is still set... |
| `0x71006fadf0` | `HandleWorldGraphNodeAdded` | Both callers, CWorldGraph_InsertNodeAt and CWorldGraph_FindOrAddNodeById, call it on each entry of self->listeners right... |
| `0x71006fb3f4` | `CopyConstructNestedRntVector` | Zeroes data/count/capacity of self, copies step, field_0x14, flags and allocator from other, calls Reserve(other->capaci... |
| `0x71006fe35c` | `SetPoint2DFromSourceAndOffsetToOwner` | Returns false when source is null. Otherwise it saves the previous 2D point at +0xcc: the owner's matrix translation, re... |
| `0x710070df40` | `CanAnimationTrackAcceptRequest` | Returns false without req->entry (+0x0); with req flag 0x8000 refuses only when the player's (+0x28) current entry (+0x1... |
| `0x7100745f80` | `GetPositionPlusParentTranslationAndOffset` | Reads the local position at +0x30 and, when the parent pointer at +0x8 is non-null, adds the parent's translation column... |
| `0x71007df12c` | `ApplyDoorOpenState` | Looks up the collision object named CStrId("door") in the owner's (+0x30) collision container (+0x2a0) and passes !open... |
| `0x710080f9e0` | `AreKindedKeysEqual` | The function returns false when a->kind (+0x14) != b->kind. For kind 1 it compares only field_0x10. For kind 0 it also r... |
| `0x7100837220` | `GetGunModeParamsFromTunable` | A switch on kind 1..3 picks one of three static 12-byte records (g_unk_7101a77b98/ba4/bb0). It copies the float pair of... |
| `0x710086f394` | `DestroyStrIdKeyedListOfLists` | Sets the vtable to g_unk_7101a7a548+0x10 and walks the nodes through next (+0x48). For each node it resets the inner lis... |
| `0x71008e61f4` | `FadeCharClassLightScalarValue` | Takes a value `a` and a duration `b`. If `b` is within 0.001 of zero, it writes `a` to the fade's target, start and curr... |
| `0x7100195310` | `FindFirstDescendantWithPayload` | Walks node->children (data/count) recursively in depth-first preorder. It returns the first child whose payload pointer... |
| `0x71001995e8` | `SaveListFlagsToPreviousAndOptionallyClear` | Walks the node list headed at +0x160 (next at +0x10). For each node's object at +8, it copies the bool at +8 into the bo... |
| `0x710019c4fc` | `SetFadeLayerColor` | Copies the CColor4F argument to +0xf8, then stores it as four bytes at +0x17c (r, g, b, a, each multiplied by 255 and tr... |
| `0x710019db08` | `SetColorAndCacheRGBA8Bytes` | Copies the given CColor4F into +0x150, then writes r, g, b and a each times 255.0f, truncated to u8, into the four bytes... |
| `0x7100d9b128` | `ConstructCLightsDefLightEntry` | Sets +0x0 = 1, builds CStrId +0x8 from "Light" and +0x10 from "", zeroes +0x18..+0x38, +0x40..+0x58 and +0x5c, and sets... |
| `0x7100ddb768` | `GetFirstCentralUnitListObject` | Walks the list returned by fn_7100772c98 (data/count), skips null entries and entries whose object (+0x10) is null, and... |
| `0x7100ddb7bc` | `BroadcastSubAreaChangeToCentralUnits` | It walks the list from fn_7100772c98 and, for each non-empty entry, calls fn_7100773284(entry->object +0x10, a, b, c, d,... |
| `0x7100ddba14` | `GetHighestCentralUnitValueAndId` | Zeroes *best and *best_id, walks the list from fn_7100772c98 skipping empty entries, calls fn_71007724c4(object, &value,... |
| `0x7100ddbabc` | `SetStateAndSendValueToCentralUnitTargets` | Writes its argument to self->state (+0x0), then walks the list from fn_7100772c98. For each non-empty entry whose object... |
| `0x7100e78180` | `RecomputeLinkedCellNeighbourMask` | Zeroes the byte at +0x3f, then sets bits 1/2/4/8 for the four links at +0x18/+0x20/+0x28/+0x30 and bits 0x10/0x20/0x40/0... |
| `0x7100eb7f6c` | `IsMinimapItemDrawable` | Returns false when item+0x0 (icon) is null, or when the product of the alpha modifiers' factors (+0x60 list, factor at +... |
| `0x71010beee0` | `GetBoxedGameObjectFromLua` | Calls fn_7100fbc470(state, index) to fetch a box pointer, returns false if it is null, otherwise writes the box's held o... |
| `0x71011f5f54` | `SetStageItemEnabled` | Writes the bool argument to the flag at +0xc only when it changes. When the flag turns on and the pointer at +0x18 is no... |
| `0x7100215f60` | `ExtendBoundingBoxToContainPoint` | For each of three min/max ranges at +0x8, +0x10 and +0x18, an empty range (min not <= max) becomes [v,v]; otherwise min... |
| `0x71002869a8` | `ResetSearchQueryResult` | Clears the bool at +0x80, zeroes the 2D point at +0x84 and sets the u16 cell at +0x8c to 0xffff (invalid). It calls fn_7... |
| `0x710035e580` | `GetPathSegmentEntryOrFallback` | Checks index < self->SegmentCount() (point count at +0x8, one fewer when the closed flag at +0x2c is clear) and returns... |
| `0x710063b770` | `FindOffsetEntryByOwner` | Walks the 0x30-byte entries of the array at +0x8 (count at +0x10) and returns the first entry whose object at +0x20 has... |
| `0x710063c0bc` | `HasFreeActiveOffsetSlot` | Walks the 0x30-byte entries of the array at +0x8 (count at +0x10) and returns true for the first entry whose flag at +0x... |
| `0x710118b384` | `CallOnLuaLibrariesReloadedForScriptPath` | Returns if the path string at +0x58 is empty; takes the text between its last '/' and last '.' (or its end); appends ".O... |
| `0x710021fe0c` | `FinishMediaSeekAndRestoreSavedState` | Under the lock at self->lock it sets state 9 through the listener-notifying state change. It then reads the state saved... |
| `0x71002202d8` | `TimedWaitMediaTracksReadyEvent` | Calls fn_71000666a0(&self->ready, milliseconds), a wait with a time-out on the nn::os::LightEventType that fn_7100220140... |
| `0x7100222ab4` | `RunMovieDecoderEventHandlerThread` | The init function fn_7100222970 passes it as the thread entry to fn_7100744-style thread creation fn_7100066744 with the... |
| `0x7100222bb0` | `DestroyMovieDecoderEventHandler` | Releases the mutex at +0x338 (fn_7100066918) and finishes the worker thread at +0x0 (fn_710006686c). It unlinks the hold... |
| `0x7100222d94` | `ApplyQueuedEventHolderLinkRequests` | Holds the mutex at +0x338 and pops 16-byte entries from the 64-entry ring (+0x360 read, +0x370 count, wraps at +0x378+64... |
| `0x7100223014` | `DequeueMovieDecoderOutputBuffers` | Worker fn_7100222ab4 calls it for kind-1 events unless bit 1 of owner+0x40 is set. It calls the decoder at owner+0x50 th... |
| `0x7100223b8c` | `RunMovieInputHandlerThread` | Caller fn_71002236ac passes fn_7100223b8c with the string "MovieInputHandler" and the player to fn_7100066744 (thread cr... |
| `0x710061e940` | `InitShootDCBonesOffsetPatternCollectionTypeStatics` | Unit static initialiser: InitHeaderIds, then registers reflected types by name strings 'base::global::CRntVector<std::un... |
| `0x71006f3d00` | `InitENavigablePathTypeStatics` | Sole body: InitHeaderIds(&g_unk_717270c778.ids) then InitEnum on TypeObject<ENavigablePathType>::object (g_unk_717270c61... |
| `0x710070f4d0` | `InitAnimationPrefixEnumStatics` | The function calls InitHeaderIds on g_unk_717270e130.ids and then InitEnum on TypeObject<CAnimationPrefix::SPrefix::Enum... |
| `0x7100710350` | `InitEAnimationTagStatics` | It calls InitHeaderIds on g_unk_717270e480.ids, then InitEnum on TypeObject<EAnimationTag>::object with the string "EAni... |
| `0x710077cd60` | `InitEDarknessPresetStatics` | Calls InitHeaderIds(&g_unk_7172715900.ids), builds CStrId "darkness::EDarknessPreset", registers TypeObject<darkness::ED... |
| `0x710020dbd8` | `SyncSourceSettingsAndApplyBSphereRadius` | Hands the object at 0x78, cast via fn_710009d50c/fn_71001b122c, to fn_71001c09c4 with the source at 0x108. It then copie... |
| `0x7100f17b70` | `InitEndScreenStatics` | Static initialiser of g_unk_71729dc370: stores u32 6, constructs string ids "binaries", "sources", "BB_LIFE", "BB_MISSIL... |
| `0x7100fcfcdc` | `ConstructMusicChannelWithEightEntries` | Called only from fn_7100fd3804 in CMusicManager.cpp, the music manager's constructor, on its bank_3 member with kind 3,... |
| `0x71004f11f8` | `ClearStrIdKeyedRecord10Table` | Clear(self) on UnkIdRecordTable<UnkIdRecord10>: releases each string-id key in the key array at 8, then destroys each va... |
| `0x71006b16b0` | `SetWeakHandleRefAt0x18` | Takes `other`, gets its weak handle through GetWeakHandle (created on first use), or null when `other` is null, and stor... |
| `0x710092ef94` | `SetWeakRefAt0ToObjectHandle` | Takes the object pointer and writes, through AssignRef, to the weak reference at offset 0. The value written is GetWeakH... |
| `0x7100adc570` | `FormatValueAsString` | Builds a zeroed 0x200-char text buffer (vtable g_unk_7101a1b958+2), passes {self->field_0x8, self} and the buffer to fn_... |
| `0x7100d7ae80` | `CallVf150OnEachCComponent` | Loops over the component array at 0xa0 (count at 0xb0). Null entries are skipped. For each entry whose class (vf_0x0) pa... |
| `0x7100d7b964` | `AssignWeakHandleAt0x398` | Gets other's weak handle via GetWeakHandle (created on first use) or null when other is null, then AssignRef(&self->fiel... |
| `0x7100d86d30` | `ShrinkStrIdPointerDictionaryToFit` | if count == capacity it returns early; otherwise it allocates exactly count void* values and count CStrId keys through a... |
| `0x7100df5630` | `IsPlayerGhostAuraStateIn3To6` | Gets the ability through self+0x29b8 -> +0x10 -> ability set at +0x2e0 (fn_71003013ec with type id fn_7100308c74), keeps... |
| `0x7100df5740` | `IsOpticCamouflageAbilityInState6` | IsInState6<fn_7100323590, fn_7100320270>: looks up the ability with type id fn_7100323590 through 0x29b8 -> 0x10 -> abil... |
| `0x7100df57f4` | `GetPlayerOpticCamouflageAbility` | Through the player's holder at 0x29b8, its owner at 0x10 and the ability set at 0x2e0, it looks up the ability with type... |
| `0x7100dfb758` | `CallScriptFunctionByName` | Returns false for a null name, copies the name into a string with every ' ' removed, then looks it up on g_unk_7172a01d1... |
| `0x7100e03d78` | `CallScriptFunctionIntoPropBag` | Returns false for a null name. Copies the name with its spaces stripped into buf. Looks the function up with fn_71010c0b... |
| `0x7100e44f58` | `GetOrInsertDefaultRecord60ByU64Key` | Value-initialises a 0x60-byte UnkRecord60_7100e5493c: an empty UnkPart48 and u16 array, with field_0x50/0x54 set to FLT_... |
| `0x7100e52cf4` | `PushBackRecord60Copy` | Grows the capacity like PushBack (step rounding, hang when count >= capacity), reserves through fn_7100e52b58, copy-cons... |
| `0x7100e54ad8` | `ReserveRecord60AndPointerArrays` | Returns at once if capacity (+0x14) >= the requested capacity. Otherwise it allocates through allocator->vf_0x40 two blo... |
| `0x7100e7c0f0` | `SwapEraseKeyedString200ArrayElement` | It computes the index of pos in data (at 0), destroys that UnkBufferString<0x200> and, unless it is the last, copy-const... |

### Rejected (placeholder kept)

- `0x7100146c50` `ApplyColorToAllListEntries`: right, evidence not true; The code loops over the count at +0x24 of the list reached through +0x160->+0x78 and calls...
- `0x710016b0ec` `GetEntryObjectIfRegistered`: vague, evidence true; The evidence matches the code. The function bounds-checks index, returns entries[index].ob...
- `0x7100196338` `SetColor4FAndRgbaBytes`: vague, evidence true; The code does exactly what the evidence says: it copies the CColor4F into +0xe0 and stores...
- `0x71001d7b64` `ReserveStrIdCountedRefPairVector`: right, evidence not true; The code allocates capacity*sizeof(T), which is 16 bytes per element times the requested c...
- `0x71011934b0` `GetOrCreateCachedRefByKey`: vague, evidence true; The code does what the evidence says: it hashes key+0x30 ^ key+0x34 modulo +0xac, walks th...
- `0x71011938bc` `FindOrLoadCachedRefByIdWithPath`: right, evidence not true; The function hashes the key's id halves at +0x30 into the chained buckets (+0x10/+0x1c) an...
- `0x71000f0568` `InitReadTargetWithValue`: right, evidence not true; The code stores id at +0x0, clears +0x4 and sets +0x5468, then copies the value into the s...
- `0x71000e7e54` `ResolveRecordIndexSlotsToClassEntryPointers`: vague, evidence not true; The code turns the two slots at +0x18/+0x28 that hold the 8-byte index type into pointers...
- `0x71001329f0` `GetStoredUserUid`: right, evidence not true; fn_71001329f0 returns a copy of the 16-byte global g_unk_710b371030, and fn_7100fc3510 rei...
- `0x71006e9fcc` `AcquireLinkTargetOrFarthestEntry`: vague, evidence true; Every stated fact holds: the early return when self->link->target is set, the fallback to...
- `0x71006f8af4` `RemoveRegistryObjectNameAndId`: right, evidence not true; The code does search the CStrId array at +0x40 for the given name, erase the first match b...
- `0x71006fb820` `EraseKeyedIdListRecordBySwapWithLast`: vague, evidence true; The evidence is accurate. The function takes the index from `it - records`, destroys that...
- `0x71006ff330` `AdvanceAIStateSelectionByStepWithWrapOrBounce`: vague, evidence not true; The stepping, the negative-index count-up with the +0xb4 fallback, the wrap on mode 3 or n...
- `0x71008cec30` `ConstructFourListTripleSets`: right, evidence not true; fn_71008cec30 placement-constructs a UnkDoorVecSet_b0251: four UnkDoorVecs_b0251 groups, e...
- `0x7100149da4` `EvaluateTwoChildBlendByWeight`: vague, evidence true; The evidence is accurate: the function returns unless vf_0x18()==2, picks vf_0x28(true) or...
- `0x710097c268` `SetupGrappleMovementFacingTarget`: vague, evidence true; Every stated fact checks out: +0x278 is cleared, +0x230 gets fn_710097c53c(source, owner),...
- `0x71009ecf34` `FillMovementSampleFromRunInfo`: right, evidence not true; The code sets out->y from info->field_0xac and out->x from fn_7100796590(info), then scale...
- `0x7100a928ec` `ApplyThermalReactionToThermalDevice`: vague, evidence true; The evidence holds: link stride 0x48, field_0x408=0 and field_0x40c=2, fn_71008db4e4, the...
- `0x7100ad4c90` `InitGameModelQueryBoardStatics`: right, evidence not true; The function is the unit's static initialiser: it calls InitHeader, runs InitClass with "g...
- `0x7100ae2ef4` `ReserveStrIdDictionaryOfOwnedKeyedStrIds`: right, evidence not true; The name is right. fn_7100ae2ef4 grows a CRntSmallDictionary keyed by string ids whose val...
- `0x7100b53fa0` `FadeOutTitleSoundAndNotifyMainMenu`: vague, evidence not true; The function does fade out self->sound, look up "MAINMENU" and call fn_7101191198(menu, 0....
- `0x7100154020` `AcquirePooledBufferAndAllocateFromHeap`: right, evidence not true; The function takes the object at g_unk_716e27ab38[live] while the counter g_unk_716e29ab40...
- `0x710015acf0` `SetCurrentStateDescUnlessStackLocked`: vague, evidence true; The code matches the evidence: it returns unless the top entry's (or the base's) field_0x1...
- `0x710015b160` `ReapplyBlendStackTopState`: wrong, evidence not true; The function re-sends the top stack entry (or `.base` when the stack is empty) through cha...
- `0x710015e600` `LookupNamedValueByName`: vague, evidence true; The code copies `name` into a static scratch CRntString and compares it with each 0x38-byt...
- `0x71002b3328` `DestroyNavMeshItem`: right, evidence not true; fn_71002b3328 tears down every member of the item: it unlinks the list at +0x1f0, clears t...
- `0x7100353a40` `AppendRecordToFixedList64`: vague, evidence true; The code matches the evidence: count at +0x8 tested against 0x40, fn_7100331c7c initialise...
- `0x7100353b74` `AppendDefaultRecordToFixedList128`: vague, evidence true; The evidence is accurate. fn_7100353b74 is AddDefault<0x80>: the u32 count is at +0x8, and...
- `0x710035d7bc` `CreateWhiteBarQuadsIfMissing`: right, evidence not true; The code builds the guarded static "gui/textures/white.bctex" path, returns if either slot...
- `0x710035f500` `FindClosestPointOnMeetingPathLegs`: vague, evidence true; Every statement checks out: points at +0x0, the closed flag at +0x2c sets the leg count, c...
- `0x7100541e64` `ReleaseFourAISoundHandles`: vague, evidence true; The code does what the evidence says: it checks the four handles at +0x294e8 with the seri...
- `0x71000e7420` `DispatchClassEntryAttributesToHandlers`: right, evidence not true; The code matches the name: it loops i < count (+0x48), looks up a handler for each key (+0...
- `0x71000f29a0` `PopTypedRefWriterContext`: vague, evidence true; The code does drop the top 0xd8-byte entry: it sets count at +0x4 to count-1, destroys tha...
- `0x71000f44cc` `StartSoundVoiceCommand`: right, evidence not true; The evidence puts the entry list at +0x30, but in the layout +0x30 is the player and the l...
- `0x71000fd0cc` `SetVoiceGroupsMutedInFirstList`: vague, evidence true; The code does what the evidence says: under the system mutex it walks the list at +0x3f0 (...
- `0x7100714700` `StoreMatrixAndPerFrameTranslation`: right, evidence not true; The name fits the code: once frames > 0 and the mode word is nonzero, it stores the matrix...
- `0x7100b4d210` `SetUpCompanyNameScreen`: right, evidence not true; The code supports the name: it resets +0x10, registers a key in the list at +0xca8, builds...
- `0x7100b53b44` `UpdateTitleScreenState2`: vague, evidence true; The evidence matches the code: the caller dispatches here on state 2, and the function cou...
- `0x7100b53d58` `SetTitleLabelsToZeroAfterDelayAndNotifyMenu`: vague, evidence true; The evidence holds: the code finds the three labels under root, counts the delay down by d...
- `0x71001942b0` `AssignTripleToIndexedEntries`: vague, evidence not true; The loop does copy the three u32 words at +0x10/+0x14/+0x18 of the pass into the 12-byte e...
- `0x7100ddb938` `AllCentralUnitsHaveStateKind7`: right, evidence not true; The code walks the fn_7100772c98 list and skips empty entries or entries with no object at...
- `0x710063c10c` `ComputeMinSquaredDistance2DToOtherListedActors`: right, evidence not true; The code matches the name: it returns 0 for a null ref, projects positions at +0x44/+0x54/...
- `0x7100d69428` `LoadCornerSegmentFromRntFile`: right, evidence not true; The code reads two 8-byte CVector2D values through CRntFile_Read only when file->position...
- `0x7100222cc8` `QueueMovieEventSetLinkRequest`: right, evidence not true; Under the mutex at +0x338 the function writes {item, on} at the write pointer +0x368, wrap...
- `0x7100222f14` `DequeueMovieDecoderInputBuffers`: vague, evidence true; The stated facts hold: the function calls the decoder at owner+0x50 through vf_0x48(&index...
- `0x7100ae2df8` `FreeKeyedStrIdArrays`: right, evidence not true; The code destroys each `ids[i]` for `count` entries, zeroes `count`, then frees `ids` and...

### Judged right, but held back: a behavioural name for a function nothing under src/ calls, with evidence that cites no string and no reflected member name

- `0x7100110c54` `SetPlaneFromNormalAndPoint`: Copies the three words of `normal` into self->x/y/z (after zeroing them), then s...
- `0x7100122dc8` `MapPointXYThroughFunctionWithZeroZ`: Builds a CVector2D from the CVector3D argument via fn_710007b430. Passes it to t...
- `0x7100169494` `WriteCenteredOrthoProjectionFromWidthHeight`: Calls MakeOrthoProjectionMatrixZeroToOne with left/right = width*-0.5/+0.5, bott...
- `0x7100169604` `SetProjectionFromPerspectiveParams`: Calls MakePerspectiveFovMatrix(fmaxf(self->fov, 0), self->aspect, self->near_z,...
- `0x710016c83c` `RotateVec3AtIndexByMatrixStoringDelta`: Takes one u32 index; reads positions->values[index] (array at +0x20 of the objec...
- `0x710016c8e0` `RotateVectorsAtIndicesByMatrixStoringDeltas`: For each of `count` indices in `indices`, it reads the vector at `values[index]`...
- `0x7100216758` `OffsetThreeValidFloatRangesByVector`: Loops over three (min, max) float pairs starting at +0x8 and, for each pair wher...
- `0x71001106f8` `RotateVec2ByShapeAngle`: Computes the angle as the sum of the f32s at +0x20 and +0x24 of its first argume...
- `0x71006a15c8` `CopyConstructPooledRefCountedList`: Writes vtables g_unk_7101a4d918+0x10 then g_unk_7101a4d8f8+0x10 and initialises...
- `0x7100110cd4` `IntersectSegmentWithPlane`: It computes dir=b-a, denom=Dot(dir,normal) and num=-Dot(a-planePoint,normal). If...
- `0x710011884c` `GetPolygonNeighbourEdgeIndexAlongDirection`: Takes edge i's vector (vertex i to vertex i+1, wrapping to vertex 0 after the la...
- `0x71006fb648` `ReserveU32KeyedListOfListsDictionary`: Returns at once unless the requested capacity exceeds the current capacity at +0...
- `0x710013ab54` `GetObjectFieldValueAsText`: If field->accessor is set or fn_71000e750c(field) accepts the field, it refines...
- `0x71001420d8` `ConstructPooledChainedMapWithEntryVector`: Placement-constructs the UnkChainedMap at +0x0, calls pool.Init() on the UnkBloc...
- `0x71007da92c` `TickCountdownAndAdvanceElapsedTime`: Takes (self, dt). Calls fn_71010c424c on self, then copies the player's fields a...
- `0x71001437f8` `GetBoneOrOwnerXformByIndex`: For index >= 0 it fills an identity matrix, calls GetBoneWorldMatrixByIndex(self...
- `0x71008d2690` `ApplyStoredDoorLifeSState`: Switches on +0x40c, the value fn_71008d564c writes to the scenario blackboard ty...
- `0x71009500d8` `KeepFarthestTargetFromPoint`: Takes the candidate (UnkAimTarget, read with X()/Y()) when the flag at +0x50 is...
- `0x71009737e8` `GetStoredNavMeshSideNormalOrUp`: Reads the navmesh from the lazily created manager singleton g_unk_71726a4510 (fn...
- `0x710098202c` `PassFlagToPullableGrapplePointAndStoreStandParams`: It takes the object from fn_710097f1e0, keeps it only if its type (vf_0x0) match...
- `0x71009e9268` `ResetSamusMovementAndModes`: Calls CPlayerMovement_Reset(self, flag) first, then zeroes a long list of moveme...
- `0x71009ee384` `ProbeVerticalSegmentThroughPointForHitAndHeight`: Returns early unless g_unk_7101d47310->field_0x608->field_0x820 (the tree) exist...
- `0x7100a8e4c0` `EnableOnlyCurrentModeFxEntry`: Calls fn_7100a9f300(self), then fn_7100a8e614, which calls fn_71011738f8(actor->...
- `0x7100ae3834` `ReserveStrIdToOwnedObjectDictionary`: Runs only when self->capacity < capacity. It allocates capacity*8-byte value and...
- `0x7100b89f84` `ReadLengthPrefixedFilePathStrId`: It calls CRntFile_Read for a u16 length, then CRntFile_Read for that many bytes...
- `0x710015d5d8` `ReserveNamedEntryAndValueArrays`: Returns early when capacity (+0x14) >= newCapacity. Otherwise it allocates newCa...
- `0x710015d760` `CreatePooledProgramFromStages`: Returns early with *out = nullptr when all three stage pointers are null or the...
- `0x710016c1c8` `TransformSingleParticleByFrameMatrix`: For one id: replaces the +0x8 target's values[id] with TransformPointByMatrixWit...
- `0x710016c2cc` `TransformPointAndDirectionArraysByFrameForIdList`: For each id in ids[0..count): writes TransformPointByMatrixWithPerspectiveDivide...
- `0x71002aff5c` `ComputeBoundsOfIndexedNavMeshVertices`: For each u16 index in the array at +0x8, count at +0x10, it calls CNavMesh_GetVe...
- `0x71002c5514` `ScoreUnfilteredQueryEntriesAndReturnTopSubject`: Returns null without self->context (+0x10). Resets every entry (fn_71002b6920) a...
- `0x71002d5070` `InstantiateNodeFromDefinitionAndAppend`: Takes the class from def->vf_0x18. Checks it with fn_710009d50c against the type...
- `0x7100351fe0` `ComputeSpeedToCoverDistanceBeyond50Units`: Takes the length of a-b, subtracts 50 and clamps at 0, scales the unit direction...
- `0x71003523bc` `IsSegmentClearOrFirstHitIsTarget`: Returns false when game manager +0x608's tree (+0x820) is missing; runs fn_7100d...
- `0x71003530d4` `RemoveMeleeCameraCtrlsFromCameraList`: Walks the node list at +0x58 (count, head +0x60, tail +0x68, allocator +0x70) an...
- `0x7100358f64` `KeepNearestTargetExcludingIgnoredOwner`: Skips a candidate whose slot object's +0x10 equals the non-null pointer at +0x88...
- `0x710035f810` `InsertUnkElemIntoVectorAt`: Takes a CRntVector<UnkElem>*, a value and an index. If self->count == index it c...
- `0x71005499f8` `GrowRecord0x100VectorAt`: The function returns &self->GrowAt(index) on a base::global::CRntVector<UnkRecor...
- `0x71005551c0` `CopyAssignStrIdFixedList`: It returns self at once when self == other. Otherwise it assigns other's CStrId...
- `0x71005c0a3c` `RemoveAllHydrogigaGrabCameraCtrls`: Walks the camera list at +0x58 (count, head +0x60, tail +0x68, allocator +0x70)...
- `0x71000eef84` `ResizeReflValueListEntries`: Takes the list's count field (at offset 0) and a new count n. If the list is sho...
- `0x71000efb88` `WriteEnumValueNameToTextBuffer`: Takes a (type, value pointer) pair, checks the type against fn_710009921c via fn...
- `0x71000f21bc` `PopWriterContextAndInsertIntoParentCollection`: Takes the context at count-2 (parent) and, when parent+0xb8 and parent+0x98 are...
- `0x71000f2af4` `IsTypedRefWriterTopContextBinaryDumpable`: It reads the last entry of the writer's stack (entries()[count-1]) and checks vi...
- `0x710063cc8c` `PushBackPositionHandleFlagEntry`: Appends a 0x30-byte entry to the array: it grows capacity to the next multiple o...
- `0x71000fd778` `FindSoundVoiceHandleByFilePath`: Takes a CFilePathStrId and passes it through fn_71000f63b0 to get its key. It lo...
- `0x7100102310` `EraseSoundIdFromSecondMapAndFreeSound`: Returns early when the dictionary at +0x4007d0 (sounds_b) is empty or has no nod...
- `0x7100118b1c` `AnyVectorWithinXYSquareOfPoint`: Walks data[0..count) of CVector3D (12-byte entries) and returns true on the firs...
- `0x71001261e8` `ProjectPointOntoLine2D`: Computes d = end - start of the segment, t = dot(d, p - start) / dot(d, d) and r...
- `0x71007034e8` `MergeKind5OptionalParams`: Calls fn_71007038f4(self, params, reset), then only when params->kind (+0x34) is...
- `0x71008e62b8` `ZeroOrFlattenVec3ByMode`: Takes a const UnkVec3_b42* and an s32 mode; returns the zero vector g_unk_710164...
- `0x7100193e50` `AddPriorVec2ToEntriesAfterSourceCallAtIndices`: For each of count u32 indices it reads the 8-byte float pair at values[index] (t...
- `0x7100194508` `AddPreviousVec3ToIndexedEntriesAfterSourceCall`: For each u32 index in the list it reads the 3-float entry values->vectors[index]...
- `0x71001946c0` `MultiplyIndexedVec3EntriesByValueBeforeSourceCall`: For each u32 index in indices[0..count): copies the 3 floats of values(+0x8)->ve...
- `0x7100c77bcc` `ResizeRntVectorOf0x188ByteElements`: The function takes a base::global::CRntVector of 0x188-byte elements and a count...
- `0x710019b7e8` `ReserveKeyedRecord98Array`: Runs only when the stored capacity at +0x14 is below the argument. It allocates...
- `0x710021f1f8` `DrainMediaWorkerCommandQueue`: Reads the media object from worker+0x1f0, loops while self->commands.count != 0,...
- `0x71002202e0` `PopFrontOfWordRing64`: Reads the u32 at read (+0x8), advances read by one entry and wraps it back to en...
- `0x710022034c` `PopBackFromMovieWordRing64`: Steps the write pointer (+0x10) back one entry, wrapping from entries (+0x20) to...
- `0x7100b8a134` `ReservePtrKeyedRecord120SmallDictionary`: Returns early when capacity >= n. Otherwise it allocates n*0x120 bytes of record...
- `0x7100df5308` `GetShinesparkAbility`: Reads the holder at +0x29b8, its object at +0x10 and that object's ability set a...
- `0x7100df56c0` `GetPlayerGhostAuraAbility`: Follows owner at 0x29b8 -> object at 0x10 -> ability set at 0x2e0, looks up the...
- `0x7100df59cc` `GetMultiLockonAbility`: Follows +0x29b8 holder, its +0x10 owner and the owner's ability set at +0x2e0, f...

Cost: $4.14 at the batch rate (ledger), $0.02 per landed name.

**match_batch results 3: six more matching functions lose their steering form (#702, 2026-11-24).**

**Third and last results of `tools/match_batch.py` (#689, after #691 and #700): six more matching functions lose their offset cast or barrier.** One further clean-pool batch of 17 requests on the remaining credit, with the 32,000-token output cap from the start. Every text was a candidate the local compile kept (bytes and relocation targets the original's, every other function of the file unchanged), read by this session before landing.

### Landed: 6 functions, still `O`, no steering form left in them

- A view struct with placeholder members for an offset cast: `CChozoCommanderSentenceSphereMovementComponent_FillDamageParams`, `CCutsceneComponent_InvokeSetExtraActorStatus`, `fn_7100929298`, `fn_7100dca1bc`, `fn_71010ffc38`.
- `fn_7100d7b394`: two members read into locals, for two offset casts and the barrier that kept their order.

### Kept by the compile and rejected on reading: 4 functions

- `fn_7100866668`: the offset moved into an index on a cast pointer.
- `fn_7100b46e10`: a second view of an object whose struct the file already defines further down.
- `fn_7100e0b9a0` and `fn_7101179c3c`: an empty struct invented as the member's type, only so its address could be taken.

The empty-struct form is new; `tools/match_batch.py`'s screen does not refuse it yet (it refuses the byte-array form).

### Numbers

| Run | Requests | Answered | Kept by the compile | Landed | Dollars | Per landed function |
|---|---|---|---|---|---|---|
| this batch (clean) | 17 | 12 | 10 | 6 | 5.91 | 0.99 |
| clean pool, whole run | 150 | 101 | 85 | 67 | 56.85 | 0.85 |
| near pool, whole run | 71 | 40 | 17 | 6 in `src/`, 8 matching drafts held | 26.26 | 4.38 in `src/` |

Five of the 17 requests were cut off by the output cap. The match runs cost 83.11 dollars in all; the shared ledger stands at 191.01.

**Name 120 functions in 60 classes from reviewed proposals (pool 1, round 5) (#701, 2026-11-24).**

Tier 1, round 5 of the wider naming pool: real-named class directories under `src/game/`, functions with status `O` only. This is the third quarter of the pool's remainder; #693 and #699 have the first two. Excluded: functions in `data/equivalence.csv`, functions that generated code refers to, functions an earlier propose run had already answered, and the five addresses PR #685 reverted.

- **Proposals** (`prop-t1c`): 375 requests in 112 directories; 226 named, 149 declined.
- **Review** (`rev-t1c`, a separate batch that sees only the code, the reflected members, the name and its one-line evidence): of 226, 188 right (15 of them with evidence not judged true), 34 vague, 4 wrong, 0 no verdict.
- **Applied: 123 names in 60 classes, 120 after the read below**, each through `tools/rename.py` (a rename changes no code). Held back by `apply`:
  - 49 unanchored names: a behavioural name, no caller under `src/`, evidence with no string and no reflected member name.
  - 1 that `rename.py` refused: `CPopUpComposition_TruncateStrIdPairArray` already names `0x7100b607f0`, an identical copy, and a name must be unique.
  - 53 rejected by the review.
- **Cost** (ledger, batch rate): proposals $4.31, review $2.95, $7.26 in all, $0.06 per landed name.

**A person's read of 15 applied names** (`random.Random(1507)`), each against its source: 15 accurate, 0 wrong or misleading.

**Independent read before merge**: a fresh reader was given only addresses, names and the code on this branch, not the pipeline's reasons or verdicts; 15 names drawn with `random.Random(2701)`. Result: 12 right, 2 vague, 1 wrong. The three were taken back to their placeholders with `rename.py --revert` before merge, so this PR lands **120** names:
- `0x7100656238` `CRedenkiSwarmControllerComponent_SetStateIfTargetBeyondHareDistance` (vague): the test is 1.5 times fHareDistance, and the function also forces the state on another condition.
- `0x710065adec` `CRedenkiSwarmControllerComponent_UpdateChaseAndStartChargeInRange` (vague): nothing shows that the state is a charge.
- `0x7100931d54` `CMeleeComponent_SpawnBlockFXAtPosition` (wrong): nothing shows a block; the unit's comment calls it the hit effect.

The table below still lists the three.

### Applied names

| Address | Name | Evidence (cut to 150 characters) |
|---|---|---|
| `0x71011601b8` | `CLifeComponent_SubtractLifeAmount` | If amount > 0 and fCurrentLife (+0x54) > 0, it calls vtable slot 0x168 with (true, fCurrentLife - amount, fCurrentLife) and returns true; otherwise it... |
| `0x7101160214` | `CLifeComponent_RemoveLifePct` | Computes amount = (+0x50) * fraction; if amount > 0 and fCurrentLife (+0x54) > 0, it calls vtable slot 0x168 with (true, fCurrentLife - amount, old fC... |
| `0x71011608b4` | `CLifeComponent_ReadWriteProperty` | Dispatches on property keys from p: when getting, writes floats via CRntFile_WriteFormat (+0x50, fCurrentLife +0x54, and fCurrentLife/+0x50), and "b"... |
| `0x71011ff64c` | `CList_OnSelectionLost` | Calls base handler fn_71011cf630. Unless bDebugBehaviour (+0x260) is set, it calls fn_710002ffb4 on root+0xca8. It sets previous (+0x248) to -1 and bu... |
| `0x71011ff79c` | `CList_SelectPendingOrFirstAndNotifySelected` | Calls base fn_71011d9ab4 first, then fn_710002ffb4 on root+0xca8 unless bDebugBehaviour (0x260). If selected_name (+0x250) is set, it selects the chil... |
| `0x71011ffb8c` | `CList_ActivateSelectedItem` | After the base handler fn_71011cf70c, returns if count (+0x1c8) is 0 or event->handled (+0x1a). Otherwise it takes the node at selected (+0x244). Unle... |
| `0x71011ffe00` | `CList_SelectEventSourceItemAndSendActivation` | After the base handler fn_71011cf704, it returns if count (+0x1c8) is 0 or event->handled (+0x1a) is set. Otherwise it takes the entry at event->sourc... |
| `0x71012015a0` | `CList_SelectItemById` | Walks lstChildren (count +0x1c8, head +0x1d0) comparing each entry's CStrId at +0x130 with *id; on a match sets +0x248 to -1 and +0x244 to the entry's... |
| `0x7101201668` | `CList_CreateListComposition` | Allocates 0x268 bytes (the size of GUI::CList) via fn_71000839a0, runs the base constructor fn_71011d8d24 and the CList Init (vtable g_unk_7101cb6d08,... |
| `0x7100b33bcc` | `CLoadCheckPointButton_ShowLoadCheckpointPrompt` | Reads the game manager's +0x2258 and its +0x10 composition, builds CStrIds "#GUI_OPTIONS_PROMPT_LOAD_CHECKPOINT", "#GUI_A_ACCEPT" and "#GUI_B_BACK", a... |
| `0x7100da3374` | `CLockRoomLogicAction_LockAccessPointRoom` | Runs the base step (fn_7100a55ac8), then resolves wpAccessPoint (+0x10) and looks up its fn_7100da3630 component. If bInstantLock (+0xd8) is set, it c... |
| `0x7100910984` | `CLogicCameraComponent_Destroy` | Sets vtable to g_unk_7101a81540[2], resets the embedded rLogicCamera at +0x30 to its vtable g_unk_7101a81678[2], destroys its str-id members at +0x18... |
| `0x7100910a6c` | `CLogicCameraComponent_DestroyAndDelete` | fn_7100910a6c runs the inline Destroy (sets vtable g_unk_7101a81540[2], resets the rLogicCamera member at +0x30 to vtable g_unk_7101a81678[2], destroy... |
| `0x7100912674` | `CLogicPathComponent_FindById` | Gets the game manager's list for CLogicPathComponent's class id g_unk_7172735b90 (fn_7100de94cc) and looks up the object for the CStrId `key` in it (f... |
| `0x7100a50508` | `CLuaCallsLogicAction_Destroy` | fn_7100a50508 runs ~CLuaCallsLogicAction without delete: it resets the vtable to g_unk_7101a8f358+2, destroys the CRntStrings sCallback (+0x48) and sC... |
| `0x7100a5054c` | `CLuaCallsLogicAction_DestroyAndDelete` | fn_7100a5054c runs ~CLuaCallsLogicAction, which resets the vtable to g_unk_7101a8f358+2, destroys the CRntStrings sCallback (+0x48) and sCallbackEntit... |
| `0x7100a50598` | `CLuaCallsLogicAction_CallScriptCallback` | After the base call fn_7100a55ac8 it returns if sCallback (+0x48) is empty. If bCallbackEntity (+0x10) is set, it hashes sCallbackEntityName (+0x18) a... |
| `0x7100922e30` | `CMagnetSlidingBlockRailComponent_SetMaterialOnState` | Returns early if the bool at +0x3d already equals the argument. Otherwise it stores the argument there, looks up the model's material through g_unk_71... |
| `0x7100922f28` | `CMagnetSlidingBlockRailComponent_SetMaterialColorGreen` | Looks up the material through g_unk_710164b250 in the owner's model slots (+0x30 -> +0x228 -> +0x50 -> +0x138). It reads the material's colour at +0x1... |
| `0x7100925244` | `CMagnetSurfaceHuskComponent_ReadBreakableFromBlackboard` | Gets the blackboard's section for the current scenario (fn_71010472e0 on fn_71011a2fbc(g_unk_7101d47310->field_0x608)) and returns if there is none; f... |
| `0x7100b35b60` | `CMainMenu_HandleGuiEvent` | Takes an event, returns early if ev->handled (+0x1a) is set, the menu is inactive (+0x181) or lock->locked (+0x540 → +0xb4); switches on ev->kind (+0x... |
| `0x7100b36bf8` | `CMainMenuComposition_Destroy` | fn_7100b36bf8 is instantiated from base::refl_Dtor with the composition's vtable g_unk_7101a9c3a8: it drops the deferred-set registrations at +0x260,... |
| `0x7100b36c88` | `CMainMenuComposition_DestroyAndDelete` | fn_7100b36c88 instantiates base::refl_DeletingDtor with the composition's vtable g_unk_7101a9c3a8, drops the deferred-set registrations at +0x260, +0x... |
| `0x7100926aa0` | `CMaterialFXComponent_AddOrReplaceColorChange` | Binds the change's key to the component (fn_710080fb00) and returns unless the key is live (fn_710080fb08). It searches records[] at +0x50 (count at +... |
| `0x710092737c` | `CMaterialFXComponent_Destroy` | fn_710092737c sets the vtable to g_unk_7101a833b0+0x10, destroys the CStrId members of the 50 0x58-byte slots from +0x218 last to first, then calls th... |
| `0x7100927420` | `CMaterialFXComponent_DestroyAndDelete` | Sets the vtable to g_unk_7101a833b0+0x10, releases the ids of the 50 records at +0x218 (0x58 bytes each) from last to first, and calls the component b... |
| `0x710092f0b4` | `CMeleeComponent_SetSecondWeakTargetAndFlag` | Takes a struct and a target. With no target it calls ResetRef on the weak handle at +0x8 and returns. Otherwise it calls AssignRef(&handle at +0x8, Ge... |
| `0x7100931d54` | `CMeleeComponent_SpawnBlockFXAtPosition` | Takes the position at +0x14 of its second argument and gets the model manager (lazily created in g_unk_71726b0cd8). It asks the manager (fn_71003b7db0... |
| `0x7100932100` | `CMeleeComponent_InitStatics` | Constructs the unit's static CStrIds ("mb2", "climb2", "meleerun", "meleetrail", etc.) and the CFilePathStrId "system/fx/generic/block.bcptl" in g_unk... |
| `0x7100935cb8` | `CMetroidCameraCtrl_SetRequestedDistance` | Stores the argument at +0x3c0 (the value fn_710093484c and the constructor treat as a request, default -1). The targets at +0x258, and +0x254 when the... |
| `0x7100935d40` | `CMetroidCameraCtrl_ResetVectorsAndArmRerunCounter` | Sets +0x304 = 3 and +0x308 = the current time (fn_7100080eac of the clock g_unk_7101d47328), and sets both vectors at +0x2b8 and +0x2c4 to (0, 1e-5, 0... |
| `0x7100aba644` | `CMissileMovement_SetVelocityFromInitialSpeed` | Calls fn_7100ac3880 (the base movement call), then writes the vector at +0x4b8 as the vector at +0x40 scaled by the float at +0x134 of the object at +... |
| `0x7100abfa70` | `CMissileMovement_InitStatics` | The file comment calls it a copy of CCubeMapComponent's unit static initialiser. It calls InitHeaderIds(&g_unk_7172754e48.ids) and fn_7100ab9ae0 (CMis... |
| `0x7100b58428` | `CMissionLog_UpdatePageArrowsAndCloseLabel` | After the base call fn_71011d9050 and only when field_0xb4 is set, it hides the page counter at +0x2b8 and the arrows at +0x2f8 and +0x300. It sets th... |
| `0x7100b593d0` | `CMissionLog_EntriesPushBack` | Takes an array of 0x38-byte records (count, capacity, step) and grows capacity to the next multiple of step when full. It reserves through fn_7100b5c2... |
| `0x7100b59690` | `CMissionLog_StoreEntryListsInBlackboards` | Writes self->entries_0x248 and self->entries_0x270 (the two record arrays, typed by the TMissionLogEntries collection type g_unk_7172764a30) via fn_71... |
| `0x7100b599f0` | `CMissionLog_SetButtonNameAndText` | Returns early when `button` is null. Otherwise it builds a CRntString from "Button" and appends `index` with fn_710007f688. It turns the result into a... |
| `0x7100b59c10` | `CMissionLog_AddRecordAndStoreLists` | Takes a record whose first u32 is a kind; if kind == 2 it appends to the record array at +0x270, else to the one at +0x248, through fn_7100b593d0 (pus... |
| `0x7100b5d0c0` | `CMissionLog_InitStatics` | fn_7100b5d0c0 is the unit's static initialiser: it calls InitHeaderIds, sets the unit's statics (-1.0f, -1.0f, true), calls the class getter fn_7100b5... |
| `0x71011f3e0c` | `CModel3D_ResetDefaultsWithCustomCharClass` | Calls the display object's reset fn_71011cd4b4, then sets mode +0x198=3, spin_speed +0x18c=0, +0x190=100, +0x189=true, the range +0x22c/+0x230 to -FLT... |
| `0x71011f4590` | `CModel3D_CreateEntityByCharClassId` | Looks up a definition by the CStrId `type` via fn_71011938bc(g_unk_71726a0220, type, ...), returns nullptr if none; otherwise passes it, cast by refle... |
| `0x7100952a60` | `CMovablePlatformComponent_InitStatics` | Comment marks it the static initialiser of the unit; it initialises header ids into g_unk_7172739dd0, the class id "MOVABLE_PLATFORM" and the id "Mova... |
| `0x71010d252c` | `CMovementComponent_GetContactTangent` | It starts from up (0,1,0), and when contact is non-null, flag is false and contact->shape->field_0x10 is set, it uses the negated contact normal (+0x2... |
| `0x71010d32ec` | `CMovementComponent_HasOppositeSignToNamedEntity` | Builds a CStrId from the CRntString name, looks the entity up through the game manager (fn_7100debbc8 with the name hash and kind g_unk_71727bebb8), r... |
| `0x71010d3508` | `CMovementComponent_ReadWriteProperty` | Takes a UnkProp record and, by p->set and key or name, reads (CRntFile_ReadFormat) or writes (CRntFile_WriteFormat) the component's settings: "OriginP... |
| `0x71010d45b8` | `CMovementComponent_SetPositionAndAngleFromXform` | If bit 0 of *what is set, copies xform->GetTranslation() into +0x84, sets the vector at +0x10c from g_unk_7101647790 and stores its length at +0x118.... |
| `0x71008845fc` | `CMultiLockOnPointComponent_MarkLockedInBlockOnHit` | Returns false at once unless hit->flags (+0xb4) has bit 0x4 set and the byte at +0x3d is clear. Otherwise it lazily resolves the reflected link wpMult... |
| `0x71009c45d4` | `CNavMeshItemComponent_ShrinkStrIdArrayMapToCount` | Returns early when count == capacity; otherwise allocates new value and key arrays of exactly count entries via allocator->vf_0x40, moves each CRntVec... |
| `0x71009c4e10` | `CNavMeshItemComponent_InitStatics` | Static initialiser of the unit: InitHeader on the TU block, InitPropertyEx "NAVMESH_OCCLUDERS", constructs CStrId "NAVMESHITEM", properties "ColliderO... |
| `0x71009c5ab8` | `CNavMeshItemStage_AppendIdEntry` | Copies the CStrId argument (through a copy of CStrId::Empty()) into the next 16-byte entry of the array at +0x50, indexed by the count at +0x4c. It cl... |
| `0x7100b5d9a0` | `CNewGameButton_ShowFirstNewGameConfirmPrompt` | Gets the main menu via fn_7100e033a8, turns its display off (fn_71011cf2a4(menu,false)), clears the button's flag at +0x2a1, sets the pop-up's byte at... |
| `0x7100b5ddf0` | `CNewGameButton_UpdateAndCreatePendingNewGame` | Calls the base update fn_71011d8fe4(self, dt) and then, only when the flag at +0x2a1 is set and fn_7101053a98 does not veto, does the following: calls... |
| `0x7100d68484` | `COBoxShape2D_ReadFromRntFile` | Takes a CRntFile*, calls fn_7100d6c288 (the shape base read) first, then, if file->position < file->size, reads three 4-byte floats with CRntFile_Read... |
| `0x71009aefb8` | `CParams_StartRumbleIfNotPlaying` | Unless the rumble handle at +0x338 still resolves (not equal to g_unk_7101d586c0's target) to a rumble whose +0x9d stop flag is clear, it builds rumbl... |
| `0x71009b45a8` | `CParams_CanTransitionToMorphBall` | Zeroes *kind, *a and *b, tests fn_71011428bc(owner(+0x30)->inventory(+0x270), qualified id of g_unk_717275a8d8, which the unit's comments identify as... |
| `0x7100a5120c` | `CPerceptionModifierLogicAction_SendPerceivedActorToAIManagerByMode` | After calling the base routine fn_7100a55ac8, it switches on eMode (+0x10). It resolves the wpPerceivedPosition link (+0x18; lazy state +0x48, handle... |
| `0x71009ca94c` | `CPhotoModeCameraCtrl_Construct` | Calls base constructor fn_71010ed044 on self, stores the class vtable g_unk_7101a89018[2] at +0x0, placement-constructs the CRntVector at +0x1d8 with... |
| `0x71009ce12c` | `CPickableComponent_SendOnPickCaption` | Reads the definition pointer at +0x90; CCharClassPickableComponent's reflected sOnPickCaption (CStrId) sits at +0x60. If it is not the empty string id... |
| `0x710082bcf4` | `CPlatformTrapGrapplePointComponent_CheckPullFromGrappleCollider` | Returns false unless the base test fn_710082cb24(self, arg, msg) passes and fn_7100aca464(fn_710082bd74(owner +0x30)) is false. It then requires the s... |
| `0x7101165c40` | `CPlayerLifeComponent_GetCurrentLifeBand` | Reads fCurrentLife (+0x54, CLifeComponent) and returns 2 if it is <= 25.0, 1 if <= 50.0, else 0; takes no other input and has no side effects. |
| `0x7101169a18` | `CPlayerLifeComponent_ForceDeath` | Returns early if state at +0x70 is already 2. Otherwise it sets fCurrentLife (0x54) to 0 and builds the life message with field_0x48 = !flag. It calls... |
| `0x7100633ffc` | `CPoisonFlyChasePlayerAction_SendChase` | Hashes the string "chase" with StringCrc64 and passes it through UnkSpitSend, under kind 0xf4061ff25a2163d6 with mode 0, to the owner's (+0x18) sub-ob... |
| `0x7100d62b68` | `CPolygonCollectionShape_CopyConstruct` | Copies the base shape from `other` (fn_7100d6c0e4) and sets the vtable to g_unk_7101aa8b80+0x10, the same vtable the 0x120-byte clone fn_7100d6350c in... |
| `0x7100d63490` | `CPolygonCollectionShape_GetTranslatedBoundingBox` | If the stale flag at +0xe0 is set it first calls fn_71001243d4 on oPolyCollection (+0xa8, CPolygonCollection2D). It reads the 2D min (+0xd0) and max (... |
| `0x7100d6350c` | `CPolygonCollectionShape_Clone` | Allocates 0x120 bytes (operator new, matching the reflected class size 0x120), copies the base shape from `other` (fn_7100d6c0e4), sets the CPolygonCo... |
| `0x7100b5fde0` | `CPopUpComposition_ShowAcceptBackPrompt` | Finds four labels by path under the composition and hides one. Sets the text label to `text` and the accept and back labels to `accept` and `back`. Ca... |
| `0x7100b607f0` | `CPopUpComposition_TruncateStrIdPairArray` | For an array of 0x20-byte records {data, count}, the function runs each record's destructor for every index from n up to count; each record holds two... |
| `0x710114bd84` | `CPositionalSoundComponent_StopActiveSound` | Tests bLoop (0xa8): if set, resolves handle at +0x88 and calls fn_7100105a80(sound, fFadeOutTime (0xbc), 0.0f), then resets the handle to the empty g_... |
| `0x710114be28` | `CPositionalSoundComponent_PickRandomSoundPath` | Counts the non-empty CFilePathStrId paths at +0x50..+0x68 (up to path_count at +0x48; the property handler fills them from the sound-path key, matchin... |
| `0x710114c878` | `CPositionalSoundComponent_ReadProperty` | Matches property keys 0x1498/0x1ff0/0x1fe8/0x1fa8 when p->set and reads from p->stream with CRntFile_ReadFormat: "ffff" into fVol(0x7c), fPitch(0x80),... |
| `0x71008566f8` | `CPowerBombGun_TriggerBombEmptyPulseWhenEmpty` | If vtable slot 0x1e0 returns <= 0 and the inventory (fn_7100df55e4) lacks the item g_unk_717275a7d8 (line bomb per the unit comment), it calls fn_7100... |
| `0x7100b62a00` | `CPowerDescriptionButton_ApplyPowerDescription` | Reads the in-game menu slot at +0x488 and its composition at +0x10. It returns early unless the composition passes a class check (fn_710009d50c agains... |
| `0x7100b63bc4` | `CPowerDescriptionComposition_ResetScrollBarAndArrows` | After the base call fn_71011d9050, and only when +0xb4 is set and both the handle (+0x2d0) and the description label (+0x2d8) exist, it reads the labe... |
| `0x7100b63ca4` | `CPowerDescriptionComposition_Show` | Calls fn_71011cdce8(self,true) and fn_71011cdc30(self,true), stores the GUI root's focus handle (+0x230) as a weak handle at +0x2b8, sets the shown fl... |
| `0x7100b63ef4` | `CPowerDescriptionComposition_ScrollDescriptionOnInputEvent` | After the base handler fn_71011cf39c, when the scroll bar (+0x2c0) is visible it calls the description label's (+0x2d8) vf_0x150 on event kinds 7/15 a... |
| `0x7100b6404c` | `CPowerDescriptionComposition_SendOnHideAndResetMusic` | If the event's handled flag (+0x1a) is clear and the flag at +0x2b0 is not yet set, it sets that flag, hands the old music mode (+0x328) back via fn_7... |
| `0x7100b6503c` | `CProfileButton_UpdateAndCreatePendingNewGame` | Calls base update fn_71011d8fe4(self, dt). If the bool at +0x2ac (unreflected, just past iProfileIdx at 0x2a8) is set and fn_7101053a98(g_unk_7101d473... |
| `0x7100ac3ff4` | `CProjectileMovement_CheckDestroyOnImpactSpeedBooster` | Returns false unless the definition at +0x5c8 has bDestroyOnImpactSpeedBooster (CCharClassProjectileMovement 0x119) set. It then follows the hit handl... |
| `0x7100ac419c` | `CProjectileMovement_ComputeFrictionVelocityDelta` | Returns -(vel.x * min(def->fVelocityHorizontalFriction(+0x120) * t, 1)), -(vel.y * min(def->fVelocityVerticalFriction(+0x124) * t, 1)) and -vel.z, whe... |
| `0x7100ac44a4` | `CProjectileMovement_SpawnCollisionFXAndCameraFX` | Spawns the effect at +0x488 (sCollisionFX), or the passed path when it is set, through the model manager at `at` raised by 20. It adds +0x4a0 (fFXAngZ... |
| `0x7100ac4dc4` | `CProjectileMovement_AddTimelineEntriesAndSetHitPos` | Calls virtual slot 0x348, then, once (flag +0x524), adds three timeline entries via fn_7100a2cddc to the owner's timeline (+0x2e8), keyed by the strin... |
| `0x71006422e0` | `CQuetzoaMultiTargetProjectileMovementComponent_InitStatics` | Source comment marks it as the unit's static initialiser; it calls InitHeaderIds on g_unk_71726fae00.ids, InitClassId with the string "QuetzoaMultiTar... |
| `0x71009d63bc` | `CRailCameraCtrl_Construct` | Calls the base camera-controller constructor fn_7100763ed4 first, installs the CRailCameraCtrl vtable (g_unk_7101a89a80 + 0x10), zeroes the derived fi... |
| `0x710064f184` | `CRedenkiSwarmControllerComponent_ResetStateAndResizeGroupArrays` | Calls fn_710073807c, sets the state at +0x530 to 0, calls fn_710073f7bc(0), sets +0x534 to -1.0 and +0x538 to 0. It then resizes the lists at +0x488 a... |
| `0x7100652288` | `CRedenkiSwarmControllerComponent_InitTimersAndBuildPath` | Sets +0x318 to -1. Copies the tuning's (+0x560) fAttackCooldown (0x4b4) into +0x538 and fPathRecalculationTime (0x480) into +0x534. Calls vf_0x2c0 wit... |
| `0x7100656238` | `CRedenkiSwarmControllerComponent_SetStateIfTargetBeyondHareDistance` | Reads the target's path position (fn_7100739c64, +0x50) against the swarm's path index at +0x53c. When the target is further along, it measures the pa... |
| `0x7100656da8` | `CRedenkiSwarmControllerComponent_EnterState4` | fn_71006572f0 calls it only in `case 4` after setting state (+0x530) to 4, where the other states' entries go through vtable slots. It clears every gr... |
| `0x710065aa30` | `CRedenkiSwarmControllerComponent_GetSpeedForState` | Outside mode 2 (+0x390) it returns the float at +0x1a4. In mode 2 it switches on the state at +0x530 and returns a speed: state 0 gives the tuning's f... |
| `0x710065adec` | `CRedenkiSwarmControllerComponent_UpdateChaseAndStartChargeInRange` | Takes dt and counts down two timers: +0x538, which the entry function fn_7100652288 loads from tuning +0x4b4 (fAttackCooldown), and +0x534. When +0x53... |
| `0x710066369c` | `CRockDiverAIComponent_UpdateCloseWingsRatio` | Calls base update fn_7100369c44(self, dt). Returns unless the state at +0x146dc == 1. Computes the owner's squared distance to the point at +0x146d0 a... |
| `0x7100b65b94` | `CRumbleTunableButton_RefreshRumbleOnOffLabel` | Calls base step fn_71011bfd28, gets/creates the rumble manager g_unk_7101d47348 (fn_71000839a0 size 0x2210 + fn_71000733e4), stores fn_710007453c(mana... |
| `0x7100a5340c` | `CSPRTutoLogicAction_Construct` | Calls the logic-action base constructor fn_7100a55aa4, then sets the vtable g_unk_7101a8f458+0x10. It initialises the link objects at +0x10 (wpCentral... |
| `0x71009a2c58` | `CSamusHangMovementState_Destroy` | Writes both vtable pointers (g_unk_7101a87000+2 at +0x0 and +48 at the secondary vtable at +0x188), calls fn_71009a1f40(self), decrements ref_count of... |
| `0x7100b6f4d0` | `CSamusMenuComposition_SetPortraitFormFromFocusedName` | Stores the name (+0x130) of the global focus target (g_unk_717271e8f8->field_0x230) in +0x2d0. If that name equals "BombsListComposition" it sets the... |
| `0x7100a41680` | `CSaveGameLogicAction_SaveCheckpointForDestination` | After the base step fn_7100a55ac8 it returns if the mode flag (+0xb8 of g_unk_71726bc570) is set, if sCheckpointKey (0x18) is empty, or if fn_7100dfbe... |
| `0x71011a1e34` | `CScenario_ClearActorLists` | Sets +0x3f0 and walks the list at +0x2a0, calling fn_71002337d0(actor, nullptr) on each actor. For each actor whose +0x1b5 is clear, that is in none o... |
| `0x71011a28e8` | `CScenario_MoveObjectFromList380ToList310` | Removes the object's first node from the list at +0x380 and frees it (allocator vf_0x48), then pushes the object onto the list at +0x310 unless IndexO... |
| `0x71011a2e54` | `CScenario_FindNearestNonDebugActorToPoint` | Walks the scenario's actor list at +0x2a0, skips actors that fn_7100774014 rejects and those whose name (+0x30) starts with the string "ST_DEBUG_", an... |
| `0x71011a3234` | `CScenario_FindLayerValueByKey` | Takes the layer at layers[index] (0xc8-byte stride) and calls fn_710025bda0 on its +0x20 member. If bucket_count (+0xb8) is nonzero, it hashes the key... |
| `0x7100b73454` | `CScene3D_ClearStrIdMaps` | Takes the two chained maps at +0x3d0 (first, second). For each map with a nonzero count it walks the nodes, Resets each node's CStrId key, frees the n... |
| `0x7100b752b8` | `CScrollMenuEntryItemRenderer_Destroy` | Sets vtable to g_unk_7101a9ebd8+2 (the class vtable also used by the deleting destructor fn_7100b75394), destroys the node list at 0x238 (its vtable r... |
| `0x7100b75394` | `CScrollMenuEntryItemRenderer_DestroyAndDelete` | Sets the vtable to 0x7101a9ebd8+2 (the same vtable as the complete destructor fn_7100b752b8), destroys the node list at 0x238 (resets its vtable to 0x... |
| `0x7100b7544c` | `CScrollMenuEntryItemRenderer_BindChildrenAndValueLabels` | Calls the base binding fn_71011d9328, then looks up children by id via fn_71011d94d4. It stores a cast child at 0x230 and calls fn_71011cf2a4(child, f... |
| `0x71006aa9e0` | `CShakernautChaseTargetAction_StartAndSetChaseRange` | It calls base fn_7100394bd0, sets field_0x50 and the AI's +0x14518 to state 2, and zeroes field_0x4c and field_0x2c[0..6]. It sets the AI's +0x148a1 f... |
| `0x71006a515c` | `CShakernautDoubleGroundShockAttack_UpdateChargeTimerToShot` | After the base update fn_71003609a8(self, dt), and only in states 5 and 6, it adds dt to the timer at +0x60. The states are 5 and 6 because fn_71006a5... |
| `0x71006a5da0` | `CShakernautDoubleGroundShockAttack_InitStatics` | Unit static initialiser: InitHeaderIds(&g_unk_71727057a0.ids), calls the class getter fn_71006a3524, InitEnum for "CShakernautDoubleGroundShockAttack:... |
| `0x71009f92e4` | `CShotComponent_TryLaunchConfigsAndStoreLaunch` | Default-constructs a local 0x98-byte launch state via fn_71009f9d8c. It tries the definition's launch configs through vf_0x18 into that state: when ke... |
| `0x71009f9588` | `CShotComponent_TryLaunchShotConfigs` | Returns false when the def at +0x40 is null. When keys are given, it looks each one up with CCharClassShotComponent_FindLaunchShotConfig. Otherwise it... |
| `0x71009feb78` | `CShotVariableAngleLaunchConfig_SetUpLaunch` | Calls the base CShotLaunchConfig_SetUpLaunch first. It then copies fGravity (0x18) and fLaunchSpeed (0x1c) into the output. When bMakeLaunchSpeedPropo... |
| `0x7100a3fff4` | `CShowPopUpCompositionLogicAction_PassVTextsToComposition` | Calls the base action step fn_7100a55ac8, then loops over vtexts (+0x10, CRntVector<CStrId>), skips ids equal to the empty string, and for each remain... |
| `0x71009b601c` | `CSideEnemyMovement_ApplyInitialDir` | After calling the base fn_71010c903c it copies the owner's transform angles to +0x1c28. It maps eInitialDir (0x1c34) to (+1,0,0) or (-1,0,0) and store... |
| `0x7100b7cad8` | `CSlotSelectedComposition_RefreshNewContentIndicator` | Calls the base container's handler fn_71011d99e4(self, event) first. It returns early when +0x230 is non-null. It looks up the children "Content.NewCo... |
| `0x71006c0a4c` | `CSluggerSpitAttack_SelectAcidballInitAnim` | Returns one of g_unk_7172707bd0[0..3], which the unit's static initialiser fn_71006c4230 sets to "attack_acidball_fromwalk_init", "attack_acidball_ini... |
| `0x71006c4230` | `CSluggerSpitAttack_InitStatics` | Initialises the unit's header ids, calls the class getter fn_71006c01d4, registers the enum "CSluggerSpitAttack::EState" via InitEnum, sets string ids... |
| `0x7101023378` | `CSoundManager_Construct` | Callers pass it as the constructor of a 0x98-byte singleton, Singleton<UnkDropTarget, 0x98, 0xb, fn_7101023378>(g_unk_7101d47318), which matches sound... |
| `0x71010233ec` | `CSoundManager_Destroy` | Complete destructor: restores the vtables g_unk_7101cac5d8+2 and +12 that fn_7101023378 installs, clears the table at +0x68 (fn_710102bcf8) and frees... |
| `0x7101023544` | `CSoundManager_DestroyAndDelete` | fn_7101023544 runs ~UnkObject_71010233ec (vtables reset to g_unk_7101cac5d8+2/+12, table at 0x68 cleared by fn_710102bcf8 and its arrays freed, second... |
| `0x7101023c3c` | `CSoundManager_UpdateSoundSystemAndPruneDeadRefs` | Takes f32 dt. Sets two enable flags on the sound system g_unk_7101d4d820 (fn_7100108290 and fn_710010829c) from the negated results of fn_7100decc5c a... |
| `0x7101024e28` | `CSoundManager_PlayPresetFromIdPath` | Takes an id/path pair; when both the id and the path are non-empty it takes the resource behind them, but only if it is of the class fn_710102df18 ret... |
| `0x7101028988` | `CSoundManager_ConstructOwnedPtrVectorWithCapacity` | Placement-constructs a CRntVector<UnkSoundOwnedPtr_b0038> with the given flags, then calls self->Reserve(capacity). Its elements are owning pointers w... |
| `0x7101029ec8` | `CSoundManager_ReserveStrIdRecordDictionary` | Returns at once when capacity (+0x14) >= the requested count; otherwise allocates new values (n*0x18) and keys (n*8) arrays through allocator->vf_0x40... |
| `0x710102a344` | `CSoundManager_ShrinkIdResourceDictionaryToFit` | Returns early when count == capacity; otherwise allocates count*0x18 bytes for records and count*8 for CStrId keys via allocator->vf_0x40, copies each... |
| `0x710102c510` | `CSoundManager_InitStatics` | fn_710102c510 is the unit's static initialiser: it sets the unit statics g_unk_71729f9b70 (InitHeaderIds, the floats at +0x30/+0x34 set to -1.0f, the... |

### Rejected (placeholder kept)

- `0x71011603a4` `CLifeComponent_AddLifePct`: right, evidence not true; The name is right: fn_71011603a4 adds max*fraction to the life at +0x54 when it is below the maximum at +0x50,...
- `0x7101160f9c` `CLifeComponent_CallScriptDamageCallback`: vague, evidence true; The evidence matches the code: the call to fn_7100305088 with "sf", the source name and info+0xf8, the kind==2...
- `0x71012018cc` `CList_ResetVisibleItemRange`: vague, evidence true; Every statement checks out: the base call fn_71011d9b3c, the conditional reset of +0x244/+0x248 to -1 under !f...
- `0x710084d400` `CLockOnMissileGun_CanFire`: right, evidence not true; The function returns true only when CMissileBaseGun_CanFire(self) holds, vf_0x1e0 returns at least 3.0, the bo...
- `0x710092222c` `CMagnetSlidingBlockWithCollisionsComponent_CacheCollisionObjectHandle`: vague, evidence not true; The code does look up a collision container entry under the name id g_unk_7172737758, store its weak handle at...
- `0x71009228d4` `CMagnetSlidingBlockWithCollisionsComponent_KeepNearestNonIgnoredCandidate`: right, evidence not true; The code matches the name. It skips a target whose reflected-cast body (+0x30) equals the ignored body at +0x8...
- `0x7100b36d20` `CMainMenuComposition_CacheContentAndListComposition`: right, evidence not true; The name is anchored by the code: after the base set-up (fn_71011d9b3c), the function stores the "Content" chi...
- `0x7100934724` `CMetroidCameraCtrl_Construct`: right, evidence not true; fn_7100934724 placement-news an object that runs the base constructor fn_7100763ed4, stores the vtable and ini...
- `0x7100abaee8` `CMissileMovement_UpdateTrailFX`: wrong, evidence not true; The code loads a pointer from +0x5d8 and dereferences it to read a u64 at its +0x30. The reflected sTrailFX at...
- `0x7100b58054` `CMissionLog_HandleEventSetupDialogAndSelectEvents`: vague, evidence not true; The evidence wrongly says the found-or-loaded dialog is stored at +0x298: only the dialog found under g_unk_71...
- `0x7100b59b18` `CMissionLog_HasEntryWithId`: right, evidence not true; The code walks the 0x38-byte array at +0x248 (count at +0x250) from the back and returns true when a record's...
- `0x71010d1ca4` `CMovementComponent_ComputeFloorHeight`: wrong, evidence true; The stated facts hold: owner/hit object at +0x178, shape at +0x10, collection at +0x158, type 16, the polygon...
- `0x71010d2b08` `CMovementComponent_GetOwnerZAxisThroughAnimationMotion`: right, evidence not true; The code reads column 2 (m[2], m[6], m[10]) of the owner's transform at +0x38. When owner->animation (+0x220)...
- `0x7100629b14` `CObsydomithonAttack_InitStateAndHookAnimCallback`: wrong, evidence not true; The code types the owner's +0x220 only as an UnkWeakTarget, and no unit shown types it as an animation compone...
- `0x710062a768` `CObsydomithonAttack_ResetStateAndDetachCallback`: vague, evidence not true; The code does call fn_71003609b8, zero the u64 at +0x50, pass +0x30 to fn_710117b3f0 before releasing the hand...
- `0x7100992044` `CParams_EnterSlideSavingBodySize`: vague, evidence not true; The body checks out: fn_7100992044 calls fn_710099d6f0, sets +0x198 = 1, hands the kind-8 body's object to the...
- `0x71009921a8` `CParams_RestoreSlideBodyAndCollision`: vague, evidence true; Each stated fact matches the code: it calls fn_710099d734 and fn_710099230c, writes +0x190*0.5 and the +0x18c...
- `0x7100994a30` `CParams_CheckSlideMorphBallFallback`: vague, evidence true; The evidence matches the code: +0x2a8 is set from the settings' +0x34 when fn_71010d1598 holds, the shape kind...
- `0x71009a0c80` `CParams_RequestAnimationWhileGunInUse`: vague, evidence true; Every stated fact checks out: owner at +0x30, gun at +0x2a8 with busy at +0x178, the hyper beam test, fn_7100d...
- `0x71009a6310` `CParams_CanAttachToMagnetSurface`: vague, evidence not true; The function only returns a bool from tunable thresholds (+0x30, +0x34, +0x38, +0x40), fn_71009a64cc, a facing...
- `0x71009aadf4` `CParams_RequestAnimationWhileGunBusy`: vague, evidence true; Each stated fact matches fn_71009aadf4: the gun at owner+0x2a8, the +0x178 flag / hyper-beam / fn_7100df59a8 g...
- `0x71009ca384` `CPersistenceComponent_ApplyBlackboardPropertiesToEntity`: vague, evidence not true; The code does what the evidence describes: it tests the bool, int and float keys in a blackboard section and,...
- `0x7101164b24` `CPlayerLifeComponent_TakeOverLifeStateFromActor`: vague, evidence not true; The code matches the outline: Restart, moving g_unk_710164d050/58/60 from source->timeline (+0x2e8), fn_710116...
- `0x710114cc50` `CPositionalSoundComponent_ClearHandleOfSound`: vague, evidence true; The code matches the evidence: it returns at once on a null sound, walks the two 0x10-byte handles at +0x88/+0...
- `0x71008565a8` `CPowerBombGun_CanFire`: vague, evidence not true; The control flow is described correctly, but nothing shown ties g_unk_717275a418 to ITEM_HYPER_SUIT or shows t...
- `0x7100aae780` `CPowerBombMovement_MarkRingPointsWithinHitRadius`: vague, evidence true; The evidence matches the code: player check via fn_7100dec788 else vf_0x2c0, the movement class test, fn_7100a...
- `0x7100ab13c8` `CPowerBombMovement_DispatchShapeHitsOnColliderList`: right, evidence not true; The code walks the collider list at +0x530 (link at +0x8, owner at +0x10, collider at +0xd0), tests the shape...
- `0x7100b641cc` `CPowerDescriptionComposition_SetPowerId`: vague, evidence true; The code stores the argument at +0x328, hands the old value to fn_7100f011c4 on the lazily created g_unk_7101d...
- `0x7100ac397c` `CProjectileMovement_SetTargetAndStoreItsPosition`: vague, evidence true; The code does what the evidence says: it builds a weak handle via fn_7100d78378 (null for a null argument), st...
- `0x7100ac437c` `CProjectileMovement_ComputeAnglesFromVelocityXY`: vague, evidence not true; The code shown matches part of the evidence: it copies x and y from +0x4b8, sets z to 0, replaces x with 1e-5...
- `0x71010f0788` `CPureFollowCameraCtrl_EasePositionTowardsTarget`: vague, evidence true; The evidence matches the code: it calls fn_710076438c(self, dt, snap), takes the vtable +0x148 path and return...
- `0x7100645408` `CQuetzoaEnergyWaveAttack_AimFromSpawnOffset`: vague, evidence true; Every stated fact checks out: the base call fn_71003608ac(self), the kind-5 parameter block sent to owner +0x2...
- `0x710064fe44` `CRedenkiSwarmControllerComponent_TrackTimeInAreaAndStep`: vague, evidence true; The code does what the evidence says: the area comes from vf_0x1b8 or vf_0x1b0 depending on the mode at +0x390...
- `0x7100655390` `CRedenkiSwarmControllerComponent_HasRouteFromTargetToPoint`: vague, evidence true; The evidence matches the code: early false on player state 6 (sub-state at +0x20 in state 7) or an area from v...
- `0x71006572f0` `CRedenkiSwarmControllerComponent_SetState`: right, evidence not true; The code matches the description: it returns if +0x530 already equals `state`, resets +0x2bc, +0x1a4 and each...
- `0x710065b578` `CRedenkiSwarmControllerComponent_ResizeSlotVector`: vague, evidence true; The code matches the evidence: when capacity (+0xc) < n it allocates n*0x20 bytes via vf_0x40, copies the coun...
- `0x7100664bcc` `CRodomithonXSuckAttack_UpdateAlternatingStateTimers`: vague, evidence true; The evidence matches the code: the switch on +0x30, the countdowns of +0x38 (state 0 to 1) and +0x34 (state 1...
- `0x7100712fe4` `CSamusAlternativeActionPlayerComponent_IsActionAllowedByInventoryItem`: vague, evidence true; Every statement checks out: the id is read at def+0x30, the inventory at owner(+0x30)+0x270, and fn_71011428bc...
- `0x7100996c10` `CSamusFloorSlideMovementState_SendAnimHashResetAndRequestState3`: wrong, evidence not true; The steps the evidence lists are accurate: the three hashes chosen by fn_71010d1598/fn_71010d15b4, the +0x198....
- `0x7100b6fd18` `CSamusMenuComposition_DestroyNamedEntryList`: right, evidence not true; fn_7100b6fd18 frees the entries CRntVector at +0x8, whose 0x20-byte elements are destroyed through fn_7100b6d1...
- `0x71009b5460` `CSamusStandMovementState_SelectIdByMovementSpeed`: vague, evidence true; The evidence matches the code: speed at movement(+0x38)+0x7c > 0 yields 0xbca4fe615b9507ae unless settings byt...
- `0x71011a19a4` `CScenario_ClearActorListsAndLayers`: right, evidence not true; The name holds: fn_71011a19a4 calls fn_71011a1e34, which empties the actor lists at +0x2a0 and +0x310, then wa...
- `0x7100b72f64` `CScene3D_UnloadScene`: right, evidence not true; The evidence says the path is passed to fn_7100089ef4, but the code passes it to CPackManagerDevice_UnmountPac...
- `0x7100698ff4` `CScorpiusPoisonousSpitMovementComponent_CacheCharClass`: vague, evidence true; Every stated fact holds: the function returns fn_7100ac3108's result, stores the +0x10 object into +0x5d0 only...
- `0x710068ce30` `CScorpiusRegereratingMaskAction_OnStart`: vague, evidence true; The stated facts check out: base call fn_7100394bd0, link at +0x38 given callback fn_710068db84 and context se...
- `0x71006abe10` `CShakernautIsTargetDetectedPartiallyCondition_Check`: vague, evidence not true; Most of the evidence matches the code: no owner at +0x18 or a clear +0x148a0 returns false, fn_71010fc864 is c...
- `0x71006b8588` `CShelmitIsShelteredCondition_Evaluate`: vague, evidence true; The code does what the evidence says: it reads the owner at +0x18 and the owner's component at +0x240, checks...
- `0x7100b7b040` `CSlotInfoComposition_GetClass`: right, evidence not true; The function calls fn_7100b79b74, the reflected getter address listed for GUI::CSlotInfoComposition, and retur...
- `0x71006c79b4` `CSluggerAcidBallMovementComponent_CacheCharClass`: vague, evidence true; Every stated fact checks out: it calls fn_7100ac3108 and returns its result, stores +0x10 at +0x5d0 only when...
- `0x71006c25d0` `CSluggerSpitAttack_UpdateAimAndTurnAngle`: vague, evidence true; Every stated fact checks out: the base update call, the state check at +0x30 == 2, the call fn_71006c0e38(self...
- `0x710090eac4` `CSoundListenerComponent_SyncCachedOwnerTransform`: vague, evidence true; The evidence matches the code: the owner at +0x30 is read through GetTranslation/GetAngle, and each value is c...
- `0x7101022d54` `CSoundManager_ReadReflectedObjectFromFile`: right, evidence not true; The name fits the code: it opens the file named by self's path at +0x8 with mode "rb", builds a reflected valu...
- `0x710102849c` `CSoundManager_ConstructElevenBucketTable`: right, evidence not true; The code matches the name: fn_710102849c builds a pointer CRntVector (step 10, +0x14 true, given flags, given...

### Judged right, but held back: a behavioural name for a function nothing under src/ calls, with evidence that cites no string and no reflected member name

- `0x7100924684` `CMagnetSurfaceComponent_SwitchColliderAndFadeMaterialAlpha`: Writes the bool argument to +0x38. It looks up the owner's collision container (fn_710043acb4), find...
- `0x710092b648` `CMeleeComponent_OwnerHasMeleeCameraAllowedTrack`: Returns false without an owner (+0x30) or its animation component (+0x220); otherwise returns fn_710...
- `0x7100932b48` `CMenuAnimationChangeComponent_RebindLinkToOwnerTrackedObject`: Reads owner(+0x30)->field_0x220 and returns if null. Otherwise it sets link(+0x40).context=self and...
- `0x71010d432c` `CMovementComponent_ComputeVelocityToReachPosition`: Takes t = min(target->time at +0x6c, max_time) when t > 1.1920929e-7. It adds the vector fn_7100714d...
- `0x7100d685c0` `COBoxShape2D_GetTransformedOBox`: Copies the shape's oriented box at +0xa8, adds the transform's translation (xf->m[0][3], xf->m[1][3]...
- `0x7100d68734` `COBoxShape2D_ScaleSize`: Multiplies the box size floats at +0xc0 and +0xc4 (the width/height that fn_7100d68484 reads from th...
- `0x7100d6875c` `COBoxShape2D_Clone`: Allocates 0xd8 bytes (the reflected size of COBoxShape2D) and builds the shape base from the source'...
- `0x71009a8708` `CParams_OnCheckMagnetShotEndEvent`: Returns at once unless the event's class matches fn_7100cb0528 (the CCharClassCheckMagnetShotEndEven...
- `0x71009a9434` `CParams_RequestFallTransition`: Builds the 0x48-byte reflected params request with derived vtable g_unk_7101a22ce8+0x10. Its track i...
- `0x71009ab0cc` `CParams_StartOrFadeOutSurfaceRumble`: Returns unless the surface at +0x1e8 and its owner (+0x10) exist. If the owner's animation (+0x220)...
- `0x71009ab200` `CParams_LeaveMagnetSurface`: Notifies the surface owner at +0x1e8 that the actor at +0x30 has left, through vtable slot 0x170 of...
- `0x71009ac5f8` `CParams_BuildSurfaceTrackParamsWithToRelaxTrack`: Builds a 0x30-byte track request; when the surface kind at +0x1c0 is 0..2 it takes the id from table...
- `0x71009cb05c` `CPhotoModeCameraCtrl_Activate`: Mirrors fn_71009cb260 (the class's Deactivate) step for step. It saves fn_71010e537c/fn_71010e53ac o...
- `0x71009cb260` `CPhotoModeCameraCtrl_Deactivate`: Undoes what sibling fn_71009cb05c sets up. It writes the values saved at +0xbc8/+0xbd4 back to the s...
- `0x71009cd2c4` `CPickableComponent_ReadStrIdsFromRntFile`: Calls the base step fn_710024fc08, then twice, while stream->pos (+0x8) < stream->size (+0x20), call...
- `0x7100d62e3c` `CPolygonCollectionShape_ReadFromFile`: Takes a CRntFile*, calls fn_7100d6c288(self, file) and fn_7100d62ec0(self, file), reads one byte wit...
- `0x7100ab1638` `CPowerBombMovement_QueryTreeAndDispatchHits`: Returns at once if g_unk_7101d47310->field_0x608->field_0x820 (the collision tree) is null. Otherwis...
- `0x7100ab180c` `CPowerBombMovement_DestroyQueryHitList128`: Complete destructor for the 128-record list (vtable g_unk_7101a23c80, the hit list used by fn_7100ab...
- `0x7100ab1b6c` `CPowerBombMovement_DestroyHitList64`: Sets vtable g_unk_7101a23c58+2 and zeroes the component count at +0x1210. It then releases both intr...
- `0x7100ab1d20` `CPowerBombMovement_DestroyAndDeleteHitList128`: Resets the 0x2410 count to 0, restores vtable g_unk_7101a23c80, releases both counted references (co...
- `0x7100ab1de4` `CPowerBombMovement_AddHitSkippingListedCollision`: Takes a 0x48-byte hit record. When the record's owner->holder->object is a collision component (fn_7...
- `0x7100ab2084` `CPowerBombMovement_DestroyAndDeleteHitList64`: Resets field_end (+0x1210) to 0, sets the vtable to g_unk_7101a23c58+2, and walks the u32 count at +...
- `0x7100b63848` `CPowerDescriptionComposition_LookUpContentChildren`: Calls base set-up fn_71011d9b3c, then looks up 'PopUpComposition.Content.DescriptionLabel', '.Scroll...
- `0x7100650ce4` `CRedenkiSwarmControllerComponent_ReturnToState0`: Sets the byte at +0x25c, then if the state word at +0x530 is non-zero calls vf_0x2e8(0, 0), the stat...
- `0x7100650d20` `CRedenkiSwarmControllerComponent_DispatchStateUpdate`: Switches on the state word at +0x530 (also written by the state-change function fn_71006572f0) and f...
- `0x7100658310` `CRedenkiSwarmControllerComponent_ExtendPathToPoint`: Takes 2D points from the path's last point (path vf_0x30(vf_0x28()-1)->vf_0x18) and from `target`, t...
- `0x710065a7dc` `CRedenkiSwarmControllerComponent_GrowCellArrayToIndexAndGetCell`: Takes a CRntVector-layout array (data, count, capacity, step, growable flag, allocator) and an index...
- `0x710065ab50` `CRedenkiSwarmControllerComponent_HandleMemberMessage`: Calls the base fn_710074ddd8(self, member, message) first and returns true if it handled it; when me...
- `0x710065b01c` `CRedenkiSwarmControllerComponent_ComputeInverseSquaredDistanceWeight`: It returns 1000.0f / (dx*dx + dy*dy + dz*dz + 1.0f) for the two UnkVec3 arguments a and b. It reads...
- `0x710065b430` `CRedenkiSwarmControllerComponent_ReserveNamedIdListArray`: Returns early when capacity (+0xc) >= n. Otherwise it allocates n*0x38 bytes through allocator->vf_0...
- `0x7100b724a4` `CScene3D_ConstructMaps`: Takes the pair of chained maps the scene holds at +0x3d0 (UnkScene3DMaps_ovb0076), placement-constru...
- `0x7100b727c4` `CScene3D_ResetToDefaults`: Calls the base's matching routine fn_71011f3e0c first, then writes fixed constants to its own fields...
- `0x7100b72d44` `CScene3D_UnregisterAndReleaseModelAndObjects`: If field_0x469 (registered) is set, it clears the flag and removes item +0x470 from the item list g_...
- `0x710068cf4c` `CScorpiusRegereratingMaskAction_End`: Calls base fn_7100394bd4 (next to the base start fn_7100394bd0 that Start calls). If owner (+0x18) h...
- `0x7101139e08` `CScriptComponent_ReadWriteNameProperty`: For the id-table key Key(0x16a0) it writes the string at +0x68 (name_0x68) with CRntFile_WriteFormat...
- `0x710113a004` `CScriptComponent_ReadNamesFromFile`: Calls the base read fn_710024fc08. While file->position < file->size it reads two strings of up to 0...
- `0x71006ab8e4` `CShakernautChaseTargetAction_End`: Calls the base step fn_7100394bd4 (next to the base start fn_7100394bd0 that Start calls). When owne...
- `0x71006a4260` `CShakernautDoubleGroundShockAttack_GetAttackEntryAnimId`: If the owner's animation component (+0x220) has 'relax' (g_unk_7172705848, field_0xa8) under the usu...
- `0x71006a441c` `CShakernautDoubleGroundShockAttack_InitSideAndState`: After the base call fn_71003608ac it clears +0x30 and +0x34. It sets +0x34 to 2 when the facing at +...
- `0x71006a5258` `CShakernautDoubleGroundShockAttack_AdvanceStateAndPlayNextAnim`: Switches on the state at +0x30: state 1 plays the relaxtoattack id chosen by side (+0x34) and sets s...
- `0x71006b7350` `CShelmitChargeAction_Start`: Calls the base action's start fn_7100394bd0 first. If the owner (+0x18) has a navigation object at +...
- `0x71006b7508` `CShelmitChargeAction_UpdateChargeStages`: Takes dt. Switches on the stage at +0x50. Stage 1 sends track 0x884c8e254ba39908 through fn_71011766...
- `0x71009f922c` `CShotComponent_BindCharClassShotComponent`: Calls base fn_71010c41bc(self, arg) and returns false if it fails. Reads the owner pointer at unk_0x...
- `0x7100b7b8d0` `CSlotInfoComposition_PadAndOutput`: Writes [ob, op) through the streambuf's xsputn (vtable slot 0x60), then iob.width (+0x18) minus (oe-...
- `0x7101023490` `CSoundManager_DestroyViaSecondaryBase`: fn_7101023490 takes the secondary base at +0x8 and runs the complete destructor of the object behind...
- `0x71010235e8` `CSoundManager_DestroyAndDeleteViaSecondaryBase`: fn_71010235e8 takes the secondary base at +0x8 (vtable g_unk_7101cac5d8+12), adjusts to the full obj...
- `0x710102540c` `CSoundManager_PlayRequestMatchingPreset`: Resolves the preset from the id/path pair (both ids non-empty, resource cast-checked against fn_7101...
- `0x71010259b0` `CSoundManager_DestroySoundEventsDef`: Restores the vtable to g_unk_7101cac688+2, the same vtable the constructor fn_710102890c installs; t...
- `0x7101025f4c` `CSoundManager_CreateSoundEventsDef`: Calls fn_710101fb24, the getter that builds sound::CSoundEventsDef's class descriptor at g_unk_71729...

### Judged right, but tools/rename.py refused

- `0x7100ec4fd4` `CPopUpComposition_TruncateStrIdPairArray`: rename: CPopUpComposition_TruncateStrIdPairArray already names 0x7100b607f0: tools/check.py resolves...

Cost: $7.26 at the batch rate (ledger), $0.06 per landed name.

**Name the allocator interface base::IAllocator (reflection read, item 1) (#695, 2026-11-24).**

Before: the allocator interface every engine container allocates through was `base::UnkAllocator`. It is the type of the allocator member that `CClass`'s two dictionaries initialise in `refl_InitClass` (`include/base/reflection/CClass.h`), and it failed 2 of the 20 functions in the reflection family's third sampled read (`data/family_reads.csv`, PR #688).

After: it is `base::IAllocator`, tree-wide. No code changes, only the type's name, so no byte changes are expected; the self-hosted `check` job is the proof (this session has no game files).

**The name is inferred, not sourced.** I looked for a source first and found none:
- RTTI: `data/functions/` has no `rtti` row for any allocator class of the engine (only `nn::atk` and `nn::mem` ones).
- mercury-engine-data-structures 0.36.2 (`docs/references.md`): `dread_types.json` has no allocator, heap or memory type, and `dread_property_names.json` (strings and mangled names from the binary) has no `base::` allocator name. It names `nn::mem::StandardAllocator` and `nn::atk` allocators only.
- Strings: the heaps are named ("Default", "Main", "Secondary", "Extra", "Pack", "ATKHeap"), the class is not.

What matched code shows, which the name rests on: the type has no data and every user reaches it through three virtual slots only (0x40 allocates with size, alignment and flags; 0x48 frees; 0x50 is an allocation's usable size). Two different implementations share those slots, `base::UnkDefaultAllocator` (what `GetDefaultAllocator` returns) and its sub-allocators (`include/base/UnkDefaultAllocator.h`). So it is the engine's allocator interface, and `I` is the engine's prefix for one (`base::file::IDevice`, `base::animation::ISkeletalPoseProvider`). The header comment in `include/base/global/CRntVector.h` says the name is inferred. Its slots keep their `vf_0x..` names, since naming them was not part of this item.

**How it was renamed: by script, not by hand** (829 files: 583 in `src/`, 160 in `drafts/`, 67 in `include/`, 2 tools, 1 in `port/`):
- every `base::UnkAllocator` becomes `base::IAllocator`;
- `struct UnkAllocator;` inside `namespace base { ... }` (forward declarations) becomes `struct IAllocator;`;
- the bare spelling `UnkAllocator` becomes `IAllocator` only where it means base's type: files with `using base::UnkAllocator;`, headers under `include/base/` (inside `namespace base`), and `src/base/file/CPackManagerDevice.cpp` (inside `base::file`).

Left alone, because they are other types that share the spelling: the global `::UnkAllocator` in `include/game/UnkAllocator.h` (a second view of the same interface with `Alloc` / `Free` slot names, used by 5 sources) and two drafts' local `struct UnkAllocator` definitions. `docs/JOURNAL.md` and `data/family_reads.csv` keep the old name as history.

**Generators:** `tools/gen_clones.py` and `tools/gen_tables.py` write the type name as a literal; both now write `base::IAllocator`. Both read the binary, which this session does not have, so their 7 output files (`src/clones/` 6, `src/tables/` 1) carry the same one-token replacement the regenerated output would. A regeneration with the dump should leave them unchanged; please confirm with `verify.py --regen gen_clones,gen_tables` when you merge.

**Size: this regenerates or touches more than 300 files, so it is left open for the maintainer to merge**, as the brief asks. It will conflict with any open branch that adds a `base::UnkAllocator` use; rerunning the same replacement on that branch resolves it.

Checked here, without game data: `check.py --compile-only` (9,797 sources, 0 failed, the same as `main`), `policy_check.py`, `decl_check.py --strict --base origin/main` (pass, no new conflicts), `struct_check.py --base origin/main` (pass), `rename.py --check`, `gen_classes.py --check`, `gen_commands.py --check`. The tool tests could not run whole here (no capstone or pyelftools); the same 69 import errors appear on `main` and on this branch, and the `compile` job runs them in full.

Follow-up, not done: fold `include/game/UnkAllocator.h`'s global view into `base::IAllocator` (its 5 users would call `vf_0x40` / `vf_0x48`, or the interface's slots would get names).

**match_batch results 2: 31 more matching functions lose their steering form, 3 drafts match (#700, 2026-11-24).**

**Second results of `tools/match_batch.py` (#689, after #691): 31 more matching functions lose their steering form, 3 more drafts match and move to `src/`, and 8 more match as drafts.** As before, every text was a candidate from the Message Batches API that the local compile kept (bytes and relocation targets the original's, every other function of the file unchanged), read by this session before landing.

### Clean pool: 31 functions, still `O`, no steering form left in them

- Offset casts replaced by a typed access (19): an existing member or accessor in `fn_71005cb424` and `fn_7100bbb590` (`UnkStringData::Key()`) and `fn_7100ea585c` (the owner's existing `table`); a view struct with placeholder members in `fn_71004c2814`, `fn_71005f42c8`, `fn_7100606404`, `fn_710062ea78`, `fn_710064ab64`, `fn_71008615b4`, `fn_710117abfc`, `fn_71000eed30`, `fn_710045a8b4`, `fn_7100608cd4`, `fn_71006c6a78`, `fn_7100888aa8`, `fn_710083ed38`, `fn_71010dc968`; a helper for the test read through raw bytes in `fn_7101139cdc`; `offsetof` for the listener's enclosing object in `fn_71009a2b64`.
- Barriers and `volatile` reads removed by the helper the original inlined (7): the unhook-and-release helper in `fn_71007d723c`, `CBigkranXMagmaRainAttack_Start` and `CSabotoruTurnInDoorAttack_BeginAttack`; the lazily resolved handle's getter called twice in `fn_71007d73cc`, `fn_71008bdb50` and `fn_710091793c`; the typed argument read in `fn_71007ad6c0`.
- Barriers removed by the plain form (5): a declaration moved in `fn_71000eac38` and `fn_71006d5ba8`; a `for` loop over begin and end in `fn_7101109df4` and `fn_7100a601cc`; the global read directly in `fn_7100024e38`.

### Near pool

- **Matched and moved to `src/` (3):** `fn_710074d808` (the squared distance as an inlined helper, the float parameter first), `fn_7100e051b4` (the request as a base and a derived constructor), `fn_71010858c0` (the null test inside an inlined getter).
- **Match as drafts, held on their declarations (8):** all eight compile to the original's bytes and need their declarations reconciled, not more matching. Each row of `drafts/INDEX.csv` says what holds it.
  - `tools/drafts.py promote` holds `fn_7100125a64`, `fn_7100662110`, `fn_7100df34c8` and `fn_7100e9c06c`: a declaration elsewhere in the tree has other types for the function or for a callee.
  - `fn_710010df80` (a `u32` index and the centre computed first), `fn_71003b47bc` (the coordinate by value, no owner local), `fn_71007e9ee8` (the vector comparison as early returns) and `fn_7100891690` (the scaled volume as its own statement) were promoted and sent back: each declares a callee that one other source declares too, or defines a struct another source defines differently, so `decl_check.py --strict` and `struct_check.py` fail until the unit has a header for them.
- **Closer (1):** `fn_71011a5ac0` matches; two other functions of its draft file still differ in control flow.
- **Not taken (2):** `fn_7100426de4` matched only with its parameters reordered against the signature `src/` already calls it by; `fn_7101001f84` was refused by the screen when applied.

### What did not land from the clean pool, and why

Kept by the compile and rejected on reading (6 functions): `fn_71007cfb64` (a duplicate of a helper the file has, over an invented slot type), `fn_71010cc9fc` and `fn_710035d7bc` (the offset moved into integer or pointer arithmetic), `fn_7100e9867c` (a second view of an object whose struct the file defines), `fn_7101198348` (signedness casts on the index in place of the barrier), `fn_71006df684` (a `reinterpret_cast` hidden in a member function).

### Numbers for the whole run (model `claude-fable-5-2`, effort high, K=4)

| Pool | Requests | Functions asked | Kept by the compile | Landed | Dollars | Per landed function |
|---|---|---|---|---|---|---|
| clean | 133 | 117 | 75 | 61 | 50.94 | 0.84 |
| near | 71 | 50 | 17 | 6 in `src/`, 8 matching drafts held | 26.26 | 4.38 in `src/`; 1.88 per matching text |

Of 204 requests, 75 were cut off by the output cap with no answer (37 of the pilot's 59 at 12,000 tokens; 38 of 145 afterwards at 32,000 or more). None was refused.

Reusable findings:

- What the compile keeps is not yet what a reader keeps: about one clean candidate in five that still matched had only moved the steering form somewhere `tools/fakematch.py` does not look (a byte array with a made-up size, integer arithmetic on the pointer, a second view of a struct the file defines). The screen now refuses the first; the others are read for.
- A registers-only draft is most often fixed by the type of a loop index, by where a value is first computed, by a helper boundary, or by the order of declarations: the same list `dread-match` gives, found without a compile loop in 17 of the 40 drafts that got an answer.
- 14 of the 17 near-pool matches need no further matching, and 8 of those wait only on declarations: a draft's own copies of prototypes and structs are what keeps a matched draft out of `src/`, so the near pool pays off fully only together with the header work.

**match_batch results 1: 30 matching functions lose their steering form, 3 drafts match (#691, 2026-11-24).**

**First results of `tools/match_batch.py` (#689): 30 matching functions lose their steering form, and 3 drafts match and move to `src/`.** Every text here was a candidate from the Message Batches API that the local compile kept (the function's bytes and relocation targets are the original's, and every other function of its file compiles to the code it had), then read by this session before landing.

### Clean pool: 30 functions, still `O`, no steering form left in them

- Offset casts replaced by a typed access (15): `fn_71002adc8c` (the existing `UnkWeakHandle::target`), `fn_71003b1a18` (the scene object's existing member), `fn_710057a3ac` (the existing `UnkInfesterComponent` member behind a checked-cast helper, which also removes a `volatile`), and through a small view struct with placeholder members `fn_710043e880`, `fn_710045984c`, `fn_71004cc644`, `fn_71005abb48`, `fn_7100dcdc2c`, `fn_71000ed480`, `fn_7100830d38`, `fn_71009d377c`, `fn_7100639ec0`, `fn_710093aca8`, `fn_7100ee6ae4`, `fn_71011048c0`.
- Barriers removed by the helper the original inlined (9): the unhook-the-link-and-drop-the-handle helper in `fn_7100711e20`, `fn_71003e0aac`, `fn_71004954d4` and `fn_710068ce30`; a lazy-resolve getter called twice in `fn_71004d432c` (a `volatile` reload) and `fn_7100897f48`; a typed argument helper in `fn_7100b873b0`; a one-line setter in `fn_71001efa3c`; `refl_CastTo` with its traits in `fn_7100a2c13c`.
- Steering forms removed by the plain form (6): a begin/end pointer loop in `fn_71007519d8`; two member stores for one doubleword store through an offset cast in `fn_7100a20f64`; members read where they are used, without a merged local, in `fn_7100330c3c` and `fn_710094a43c`; a `for` loop in `fn_71002a5fe8`; a typed view with two word stores and a checked-cast helper in `fn_710062a768`.

### Near pool: 3 drafts now match

`fn_71000e9d60` (an element-wise move loop for a `memcpy` loop), `fn_71009f0c34` (a `u32` loop index), `fn_710108e6e0` (an `if`/`else` for a ternary in the inlined helper). Moved with `tools/drafts.py promote --write`.

### What did not land, and why

Kept by the compile and rejected on reading (8 functions): candidates that only disguised the offset cast or duplicated a struct the file already has.

- A member given a made-up size only so its address could be taken (`u8 x[8]` at the offset): `fn_7100a45cf0`, `fn_7100a23fd0`, `fn_71004ec294`, `fn_71009dffa8`, `fn_7100e99e18`, `fn_7100141f1c`.
- A second view of an object whose struct the file already defines, with other member types: `fn_71006b0e10`, `fn_71006d445c`. The real fix there is a member's type in the existing struct, which a function-level rewrite cannot make; it is hand work (for `fn_71006b0e10`: `field_0x14808` is an `f32`).

The tool's screen now refuses the first kind (a byte-array member that is not padding) and the rules tell the model about both.

The pilot's candidates invented descriptive names for new view members (the first screen refused new placeholders); they were renamed by hand to the tree's placeholder forms before landing, and the rules now ask for those forms.

### Numbers (pilot and round 2, model `claude-fable-5-2`, K=4)

| Pool | Requests | Functions asked | Kept by the compile | Landed here | Dollars | Per landed function |
|---|---|---|---|---|---|---|
| clean | 76 | 60 | 38 | 30 | 27.72 | 0.92 |
| near | 58 | 37 | 14 | 3 (10 more follow) | 21.14 | 1.63 over the 13 |

Requests include the retries of the pilot's truncated answers (the 12,000-token output cap). With the larger cap, 6 of 30 new clean requests and 6 of 21 near retries were still cut off.

Reusable findings:

- For an offset cast into another unit's object, the model's fix is a local view struct; where an existing type already has the member it used that instead.
- The barrier `asm("" : "+r"(self))` after the unhook-and-release block recurs across the attack and component `Start` functions; in each the fix is the same inlined helper taking `(self, link)`.
- The "reload after the test" barriers and `volatile` reads on lazily resolved handles are a getter the original called twice.

**Name 150 functions in 54 classes from reviewed proposals (pool 1, round 4) (#699, 2026-11-24).**

Tier 1, round 4 of the wider naming pool: real-named class directories under `src/game/`, functions with status `O` only. This is the second quarter of the pool's remainder, built in one go with `build-propose --pool 1 --max-tokens 4000` (#693 has the first). Excluded: functions in `data/equivalence.csv`, functions that generated code refers to, functions an earlier propose run had already answered, and the five addresses PR #685 reverted.

- **Proposals** (`prop-t1b`): 363 requests in 86 directories; 229 named, 134 declined.
- **Review** (`rev-t1b`, a separate batch that sees only the code, the reflected members, the name and its one-line evidence): of 229, 197 right (16 of them with evidence not judged true), 30 vague, 2 wrong, 0 no verdict.
- **Applied: 150 names in 54 classes**, each through `tools/rename.py` (a rename changes no code). Held back by `apply`:
  - 31 unanchored names: a behavioural name, no caller under `src/`, evidence with no string and no reflected member name.
  - 48 rejected by the review.
- **Cost** (ledger, batch rate): proposals $4.10, review $3.02, $7.12 in all, $0.05 per landed name.

**A person's read of 15 applied names** (`random.Random(1506)`), each against its source: 15 accurate, 0 wrong or misleading. Two are weak but not wrong:
- `CIngameMenu_EnterConfigMenuState` makes the config menu current only while a global flag is set; otherwise it uses another object.
- `CIngameMenu_EnterIconsHudState` is a state-table entry whose purpose comes from its callee's name.

### Applied names

| Address | Name | Evidence (cut to 150 characters) |
|---|---|---|
| `0x71008c2de8` | `CDamageSourceFactor_GetFactorForDamageFlags` | Tests damage flags in priority order and returns the matching reflected factor (fHyperBeamFactor 0x1c for 0x10000; fCharge*/fMeleeCharge*BeamFactor 0x... |
| `0x7101050570` | `CDefinition_InitStatics` | Static initialiser of the unit: InitHeaderIds on g_unk_71729fda70.ids, registers reflection types named by strings "base::reflection::CollectionTypeMa... |
| `0x7100b00970` | `CDeleteSlotButton_ShowDeleteConfirmPopUp` | Gets the main menu (fn_7100e033a8), switches its display off (fn_71011cf2a4), checks that its pop-up at +0x540 is a GUI::CPopUpComposition and sets it... |
| `0x71008c3dcc` | `CDemolitionBlockActivatableActorLifeComponent_PassActivatableObjAnimsToController` | On state 1 resolves the link data at +0x470 (inside oActivatableObjController at 0x468) via fn_7100353be8 into the handle at +0x4a0 and sets state 2.... |
| `0x7100a0f7b4` | `CDemolitionBlockSonarTargetComponent_Destroy` | Sets the vtable to g_unk_7101a8b8f0+0x10, frees the 0x20-byte polymorphic entry vector at +0x48, drops the counted reference at +0x40 (vf_0x10 when th... |
| `0x7100a0f888` | `CDemolitionBlockSonarTargetComponent_DestroyAndDelete` | Sets the vtable to g_unk_7101a8b8f0+0x10, frees the 0x20-byte entry vector at +0x48, drops the counted reference at +0x40 (vf_0x10 when ref_count reac... |
| `0x7100a0fff0` | `CDemolitionBlockSonarTargetComponent_LoadModelFromPath` | Returns UnkResHolderLoad<g_unk_716e453ff8>(self, path): a resource load from a CFilePathStrId into the holder's refs at +0x10/+0x98, using the flag at... |
| `0x7100b018fc` | `CDialogComposition_PassEventToLabelOrClosePage` | The function returns early if the event's handled flag (+0x1a) is set, or if self+0xb4 or owner(+0x30)+0x11 is false. For kind 0x12 it also requires t... |
| `0x7100b02404` | `CDialogComposition_ClosePage` | Caller fn_7100b018fc calls it once the progress label (g_unk_717275db70) has reached its end, right before firing the cancel (0x11) or confirm (0x12)... |
| `0x7100b033ac` | `CDifficultyButton_MarkMainMenuSlotAndStoreNewUuid` | It calls fn_7100fc9d78 with self. It compares the game manager's string at +0x7f0 against fn_7100df703c(0..2) to pick slot 1, 5 or 9. It sets that slo... |
| `0x71011cd4f8` | `CDisplayObject_GetFullName` | Builds a CRntString from the object's own id at +0x130 (CRntString_ConstructFromStrId), then walks the parent chain via +0x120, for each ancestor prep... |
| `0x71011d932c` | `CDisplayObjectContainer_RemoveChild` | Finds the first node of lstChildren (+0x1c0) whose value equals `child`, unlinks it (fixing head/tail, decrementing count, clearing head and tail when... |
| `0x71011d9780` | `CDisplayObjectContainer_CreateIndexedChildOfClass` | Instantiates the class `arg` via its m_fn_0x28 constructor when fn_710009d50c(cls, CDisplayObject getter fn_71011c3868) holds, calls its vf_0x30, sets... |
| `0x71011dc920` | `CDisplayObjectContainer_InitStatics` | fn_71011dc920 calls InitHeader(g_unk_7172a0f100), registers reflected types via fn_710009ec00 and InitClass with the strings "base::reflection::Collec... |
| `0x7100b0694c` | `CDisplayObjectDef_FindDescendantByIdIgnoreCase` | Lower-cases this object's sID (+0x8) and the given name into 0x100-byte buffers and compares them with fn_710007f120; if they are equal it returns sel... |
| `0x7100b0704c` | `CDisplayObjectDef_AddChildIfNameUnique` | It walks the vector at +0x60, reflected as lstpChildren (CRntVector<GUI::CDisplayObjectDef*>). For each entry it compares that entry's +0x8 (sID) with... |
| `0x71008295e0` | `CDoorGrapplePointComponent_CheckGrappleColliderAndMagnitude` | Returns false unless the base check fn_710082cb24 passes and the owner's (+0x30) door object (fn_71002af860) passes fn_71008d5e28. It then looks up ms... |
| `0x71008d3cb4` | `CDoorLifeComponent_SetFourMasksFromStrings` | Takes four string arguments. Each is parsed into a u32: when CRntString_Contains finds "/" it goes through fn_7100414070, otherwise through fn_71008a4... |
| `0x71008d8890` | `CDoorLifeComponent_SetControlledByUsable` | Stores the bool argument at +0xaef. Looks up the property g_unk_7172731188 (the unit notes give its name as "ControlledByUsable") in the key list at +... |
| `0x71008db4e4` | `CDoorShieldLifeComponent_WriteChangeWhenVisibleAndNextStateToBlackboard` | Takes the game manager's blackboard (g_unk_7101d47310+0x968) and the current scenario's section (fn_71011a2fbc(+0x608)), finds the property keys "Chan... |
| `0x71008de2fc` | `CDoorShieldLifeComponent_Construct` | Calls the base constructor fn_71008e04e8, sets the vtable to g_unk_7101a7ebf8[2], constructs sDamageSound (+0x388) as CRntString("") and sKillSound (+... |
| `0x71008dee60` | `CDoorShieldLifeComponent_InitStatics` | fn_71008dee60 initialises the unit header (InitHeader), registers the enums "CDoorShieldLifeComponent::EColor" and "CDoorShieldLifeComponent::EDoorsSh... |
| `0x7100a80930` | `CElevatorCommanderUsableComponent_ShowElevatorCommanderQuestion` | Reads the game manager's +0x2258 GUI ref and its +0x10 composition, returns if either is null, then calls fn_7100b5fde0 with the strings "#SKYBASE_ELE... |
| `0x71007d324c` | `CEmmyFloorSlideCameraCtrl_Construct` | Calls the base constructor fn_71010ed044 on self, then installs the vtable (g_unk_7101a72188 + 2), clears +0x1d8, zeroes 0x18 bytes at +0x1dc..+0x1f3,... |
| `0x7100a4d4e8` | `CEmmyStateOverrideLogicAction_ApplyModeToGlobalActorList` | Calls the base routine fn_7100a55ac8, copies the ref-counted entry list of g_unk_71726af0a8, then switches on eMode (+0x10) for each entry's actor: mo... |
| `0x7100b1ca40` | `CEndingRewardsComposition_InitGalleryFromProfileRewards` | Calls fn_7100af83e0 first, then sets field_0x248=6 and field_0x24c=3. It reads the hidden flags (+0x2b8) from the profile's rewards section, defaultin... |
| `0x7100b1d890` | `CEndingRewardsComposition_RevealSecretMemoryOnce` | Reads a bool for property g_unk_717275aef8 (the unit's "SecretVisited" property) from profile section IdTable+0x1be8 via fn_7101047270/fn_710006d11c.... |
| `0x7100b1db14` | `CEndingRewardsComposition_ClearRewardsAndStoreHiddenFlags` | Writes an empty CRntVector<CStrId> (type g_unk_7101d5c998) under property g_unk_717275ae78 in the profile's rewards section (id table +0x1bf0), then w... |
| `0x71010cd278` | `CEnemyMovement_ProbeHitAlongDirFromOwnerPos` | Takes the character movement from virtual slot 0x2a8 (returns false without one), uses the owner's matrix translation (+0x30 → +0x38 column 3) or the... |
| `0x71007d40a0` | `CEnhanceWeakSpotComponent_SetWeakSpotAimed` | Only when the byte at +0x3d is set and the flag at +0x3e differs from the argument, it stores the argument in +0x3e and calls fn_7100d7c828(actor at +... |
| `0x71007d5d8c` | `CEscapeSequenceExplosionComponent_GetObjectListForExplosionType` | Maps kind 0/1/2 to the unit's static CStrIds initialised as "SmallExplosion", "MidExplosion" and "BigExplosion" (g_unk_717271e2d0/2d8/2e0 = statics +0... |
| `0x71007d6070` | `CEscapeSequenceExplosionComponent_InitStatics` | Initialises header ids, registers the enum type object with the string "CEscapeSequenceExplosionComponent::EExplosionType", calls the class getter fn_... |
| `0x7100b1ebf0` | `CExitToMainMenuButton_ShowQuitPrompt` | Returns early unless fn_7100deac84(g_unk_7101d47310) yields a menu. Calls fn_71011cf2a4(menu, false). Then calls fn_7100b5fde0 on the GUI composition... |
| `0x7100de1388` | `CExplosionGfx_GetMaxOfLengthAndRandomDelay` | Returns max(fLength, vRandomDelay[0], vRandomDelay[1]) clamped to at least 0.0f. CShotManager_StartExplosionEffect stores the result in the effect slo... |
| `0x710114e8b4` | `CFXComponent_TickTimersAndPlayerDistanceBand` | Takes dt. Calls base fn_71010c424c and decrements +0xb0 by dt. Unless actor+0x1b5 is set, it does the rest. It ticks the two overlay timers (fn_710114... |
| `0x710114eaa4` | `CFXComponent_CountDownFirstOverlayTimer` | Called by the per-frame update fn_710114e8b4 with dt. It subtracts dt from the float at +0xcc while it is positive. Once that value is <= 0 it sets +0... |
| `0x710114eb28` | `CFXComponent_CountDownModel1DetachTimer` | Called with dt from the per-frame update fn_710114e8b4 right after fn_710114eaa4. It subtracts dt from the float at +0xd0 while it is positive. Once t... |
| `0x710114eeac` | `CFXComponent_SwitchEffectsOnRecordChange` | Resolves a record through fn_710117b08c on the owner's component at actor+0x220 and returns early when it equals the stored record at +0x138. Otherwis... |
| `0x7101152988` | `CFXComponent_AddNamedEffect` | If the CStrId name is the empty string it releases the effect through fn_710115596c. Otherwise it searches the keyed effect list at +0x50 for the name... |
| `0x7101152b24` | `CFXComponent_FindEffectEntryByHash` | Searches the parallel arrays at +0x50 (0x20-byte entries, keys whose hash is at +0x30, count at +0x60) for the key equal to `id` and returns that entr... |
| `0x7101152cc8` | `CFXComponent_OnPlayerChange` | Uses the string "fxcallbacks.OnPlayerChange" (passed to fn_7100000790 at the end). Takes a player actor and reads its FX component at +0x280. If that... |
| `0x7101152f88` | `CFXComponent_AttachFirstOverlayModelForDuration` | Returns early if owner +0x1b5 is set, if model +0xe0 has +0x119 set, or if the rider (+0x1b8) check fails or its state is 2. Otherwise stores `value`... |
| `0x710115635c` | `CFXComponent_ShowRandomNodeOfNamedEffect` | Looks up the effect named by the message id (+0x10) in the effect list at +0x50 and requires type 5. It picks index (rand() & 0x7fff) % model->parts->... |
| `0x7101156808` | `CFXComponent_SwitchMaterialEffectsOnMaterialChange` | Called from CCollisionMaterialCacheComponent's fn_7100798e98 only when the source's material id differs from the cached current one (current and previ... |
| `0x71011571f8` | `CFXComponent_ConstructIdList` | Calls refl_ParentPoolListCtor<0x18, unk_7101cb38e8, unk_7101cb38c8>(self, n, flags, a) on an UnkParentPoolList: it constructs a pool-backed list of 0x... |
| `0x7101157324` | `CFXComponent_EraseIdListNode` | On the unit's string-id list (UnkParentPoolList), fn_7101157324 unlinks `node` from the head, the tail or the middle (fixing prev and next) and decrem... |
| `0x71011579c8` | `CFXComponent_ReserveEffectListCapacity` | Returns at once when capacity (+0x14) already >= the request; otherwise allocates new 0x20-byte value and string-id name arrays through allocator->vf_... |
| `0x7100b1f80c` | `CFloatTunableButton_StepTunableValue` | Direction 1 adds fTunableIncrement (+0x2b4) to fTunableValue (+0x2b0) and clamps it to fTunableMax (+0x2bc). Direction 0 subtracts the increment and c... |
| `0x7100b1f960` | `CFloatTunableButton_CreateTunableLabel` | Calls the base setup fn_71011bfd28, then allocates a 0x340-byte label with CStrId "TunableLabel", stores it at +0x2a8, sets its font to "digital_mediu... |
| `0x710073807c` | `CFlockingSwarmControllerComponent_ResetAndResizeMemberLists` | Calls the base routine fn_7100748424 first. Sets +0x318 to -1. Resizes both lists at +0x340 and +0x368 with fn_7100738164 to the member count read thr... |
| `0x71007382ec` | `CFlockingSwarmControllerComponent_CollectInternalTileBlockers` | Returns early unless the list at +0x3e0 is empty and owner (+0x30)->+0x2a0 is non-null. It then loops i = 0..15, formats "internal_tileblocker_%u" int... |
| `0x7100739bdc` | `CFlockingSwarmControllerComponent_ComputePathPointValueIfUnset` | Checks index < list->vf_0x28() (count); if entry[index] (0x20-byte entries) has its f32 at +0x14 not > 0, projects entry->vf_0x18() position to 2D (fn... |
| `0x7100742440` | `CFlockingSwarmControllerComponent_UpdateMemberRotation` | Switches on +0x434 of the object at +0x328, the reflected eRotationMode of CCharClassFlockingSwarmControllerComponent. For member `index` (0x148-byte... |
| `0x7100a4fd80` | `CForceMovementLogicAction_ApplyToPlayer` | Gets the player via fn_7100dec788(g_unk_7101d47310) and returns unless both its components at +0x200 and +0x1d8 are set. If bMovePlayer (0x10) is set,... |
| `0x7100a3d920` | `CFreeAimTutoLogicAction_RegisterPlayerAndItemCallbacks` | Calls the base set-up fn_7100a55ac8. Stores {self, fn_7100a3dc44} in the delegate at +0x50 and, when the player object (fn_7100dec788(g_unk_7101d47310... |
| `0x71007f900c` | `CFrozenComponent_CacheCharClassAndRegisterStates` | Returns false unless the base step fn_71010c41bc succeeds. It then stores the owner at +0x10 into +0x2d8 when the owner casts to CCharClassFrozenCompo... |
| `0x71007f954c` | `CFrozenComponent_RelinkAndResetLayerWeight` | If owner(+0x30)->+0x1b8 is non-null, unlinks the node at +0x360 (fn_71002aeb9c) and relinks it into that object's list at +0x198 (fn_71002af070). It t... |
| `0x71007f95b8` | `CFrozenComponent_SetBlendLayerNodeWeight` | Gets two CStrIds from the virtual getter at vtable 0x200. When both are non-empty, it looks the second id up in the owner's (+0x30) animation componen... |
| `0x71007f9d7c` | `CFrozenComponent_TickLayerWeightLerp` | Called with dt by fn_71007f9910 after the state machine update at +0x228. When the vf_0x200 getter returns two non-empty ids and fn_7101179c3c(owner->... |
| `0x71007fa0c4` | `CFrozenComponent_BeginFreeze` | Sets +0x40 to def(+0x2d8)->fTotalFreezeTime(0x58) minus fThawingTime(0x5c) and passes it to fn_71007fa144, the freeze-animation starter. It passes the... |
| `0x71007fa144` | `CFrozenComponent_PlayFreezeInitAction` | Returns unless owner(+0x30)->+0x220 and the CCharClassFrozenComponent at +0x2d8 are set. Reads the track and blend ids through the virtual at 0x1f8. I... |
| `0x71011b5d3c` | `CGUIManager_FindDisplayObjectByPath` | Returns null when root->menu is null; returns root->menu itself when the path string equals "[Root]" (StringBuffer_Differs false); otherwise returns u... |
| `0x71011b882c` | `CGUIManager_GetOrLoadCachedByPath` | Builds a CFilePathStrId from `name` (fn_71011b85fc) and returns null when its data is the empty string's (&g_unk_7101d47200->empty). It looks the id u... |
| `0x71011b89dc` | `CGUIManager_TryGetGlyphMetrics` | The only caller, CLabel's fn_71011ed1e8, passes the glyph tag's font digit, the label's font_id, the hex code and an UnkGlyphMetrics, and uses metrics... |
| `0x71011b9fac` | `CGUIManager_FindInEntryListByKey` | Walks the node list at holder(+0x8)->head(+0x40), with each node's entry at +0x8 and next at +0x10. It calls fn_7100b7e994(entry, key) for each entry... |
| `0x7100aec000` | `CGameBlackboard_AssignPropIDFromStrId` | Builds a temporary handle from `id` via fn_7100ae986c, which copies the id and looks up the registry object (fn_7100ae09a4 on g_unk_71726ad550, or nul... |
| `0x7100b20130` | `CGammaAdjustComposition_FindContentAndGammaSliderParts` | Calls the base set-up fn_71011d9b3c. Then it caches child objects found by name through fn_71011d94d4 and checked by class. If +0x240 is still null, i... |
| `0x7100b22e50` | `CGlobalMapComposition_GetMapNameIdForId` | Compares the given id's data against nine global ids (g_unk_71727c7fe8..g_unk_71727c8028) and returns CStrId("MAP_CAV"/"MAP_MAG"/"MAP_LAB"/"MAP_AQUA"/... |
| `0x7100b262f4` | `CGlobalMapComposition_FreeRegionAreaLists` | Takes a 0x58-byte value of the id-keyed dictionary at +0x5b0 and frees its two entry lists, second (+0x28) then first (+0x0). Freeing each list destro... |
| `0x7100b2af40` | `CGlobalMapComposition_SetAreaPosition` | Finds the child named `name` in the "AreasComposition" container, which is looked up once and cached at +0x5e0. If that child is a display-object cont... |
| `0x7100b2b074` | `CGlobalMapComposition_GetAreaPosition` | Looks up the child named by its argument in the "AreasComposition" container (found once with fn_71011d94d4 and cached at +0x5e0). If that child is a... |
| `0x7100b2bc80` | `CGlobalMapComposition_InitStatics` | fn_7100b2bc80 is the unit's static initialiser: it runs InitHeaderIds on g_unk_7172762d04.ids, initialises the "#GUI_TRANSPORT_AQUA".."#GUI_TRANSPORT_... |
| `0x7100817ffc` | `CGrappleBeamComponent_LoadLightningModel` | Returns early if the slot array at +0x740 is already set. Otherwise it loads "actors/weapons/grapplebeam/models/grapplelightning_1.bcmdl" through the... |
| `0x7100818bc0` | `CGrappleBeamComponent_StoreTargetHandleAndNotifyTarget` | Gets the argument's weak handle (GetWeakHandle), stores it at +0x548 with AssignRef, and if the handle's target is still alive calls that target's vta... |
| `0x710081ba20` | `CGrappleBeamComponent_SpawnHitEffect` | Lazily creates the model manager g_unk_71726b0cd8, spawns an effect object from path id g_unk_7172723340 (fn_71003b7db0), and sets its position from `... |
| `0x7100839924` | `CGunComponent_ResetChargeAndMode` | Calls fn_71010c4228 on self, then zeroes +0x12c/+0x130, sets the tunable +0x98 to 1.0, sets mode +0x134 to 1, clears the charge state (+0x178 charging... |
| `0x7100839f68` | `CGunComponent_CancelPendingIdOrPopQueuedId` | Returns at once when the slot weapon at +0x118 is null. If the pending id at +0x168 equals the argument, it clears it to CStrId::Empty(). Otherwise, w... |
| `0x710083b83c` | `CGunComponent_CreateGunByTypeNameAndAddToSlot` | Hashes its second string with StringCrc64 and looks the type up in the registry (fn_71000a5118). It returns null unless the type passes two fn_710009d... |
| `0x7100841c4c` | `CGunComponent_EndListenerWalkApplyPending` | Decrements walk->set->lock and returns while it is still > 0. Once it reaches zero, it removes each pending_remove entry from items (via fn_7100841e10... |
| `0x71011dfeb0` | `CHUD_BindLayoutChildren` | Calls the base part fn_71011d9b3c, then for 18 name hashes ("LifeLabel", "MissileLabel", "BombLabel", "MissileIcon", "BombIcon", "EnergyTanksCompositi... |
| `0x71011e2950` | `CHUD_UpdateMissileCounterOnItemChange` | Returns early if +0x236 is set or any object in the array at +0x340/+0x348 is of the class fn_71011dd568 returns (GUI::CHUD::CMissileAnimation). It ac... |
| `0x71011e463c` | `CHUD_ResetAeionGaugeOnItemChange` | Returns false unless event.field_0xc is set; checks event.id against the id list built by fn_71011df1b0 (g_unk_7172a10040); if matched and the gauge h... |
| `0x71011e4a28` | `CHUD_SendAeionRechargeIfNotFull` | Reads the HUD handle at +0x2d8 and its target at +0x10, gets the player's special energy (components +0xe8 -> +0x10), and if /value/max - 1/ >= FLT_EP... |
| `0x71011e4cb0` | `CHUD_StepMissileCounterAnimation` | Reads an animation object (self->hud at +0x8, duration +0x10, elapsed +0x14, speed +0x18, done +0x1c, from +0x20, to +0x24, shown +0x28); advances ela... |
| `0x71011e4f8c` | `CHUD_AdvanceBombCounterAnimation` | Adds frame delta*speed (+0x18) to elapsed (+0x14) against duration (+0x10), interpolates the shown count from from (+0x20) to to (+0x24) and prints it... |
| `0x71011e7700` | `CHUD_EmplaceBackOwnedPtr` | Calls CRntVector::EmplaceBack with the moved UnkHudOwnedPtr: it takes the pointer over and nulls the source, and moved-from slots release what they st... |
| `0x71011e7d60` | `CHUD_ForwardChangeToAeionGaugeReset` | Copies the {CStrId id, u32, bool} event by value and returns fn_71011e463c(self, *event). That target sends "OnAeionDefault" to the HUD's item at +0x2... |
| `0x71011e7e8c` | `CHUD_SendMapBorderAlertEvent` | Takes the HUD child handle at +0x2c8 and, when its target exists, calls the target's vtable slot 0x1e8 with "OnMapBorderAlertChase" if the u32 argumen... |
| `0x71011e88e0` | `CHUD_InitStatics` | fn_71011e88e0 is the unit's static initialiser: InitHeaderIds on the unit data g_unk_7172a0ffd0, calls the class getters fn_71011dce90 (CHUD) and fn_7... |
| `0x7100824528` | `CHangableGrappleMagnetSlidingBlockComponent_SetMagnetIntensityByGrappleAllowed` | It looks up an object from the owner entity (+0x30) via fn_710054a2cc, then calls fn_710092103c(obj, value). When the bool is set, value is 1.0f. Othe... |
| `0x710086abb4` | `CHeatableShieldComponent_InitListSets` | Placement-constructs at +0x68 four 0x80-byte groups, each of three empty CRntVector<void*>{0xf} and a false flag. Its only caller, fn_710086cab8 (the... |
| `0x710086ae60` | `CHeatableShieldComponent_ReleaseListSets` | Called only from the destructor fn_710086ad24 on the block at +0x68. It walks the four 0x80-byte sets from last to first; for each it nulls every slot... |
| `0x710086c768` | `CHeatableShieldComponent_ResetAllEntries` | Loops over every 0xd0-byte entry of the array at +0x40 (count at +0x50) and calls fn_710086e410 on each. That callee zeroes the entry's +0x50, +0x58,... |
| `0x710086dbb0` | `CHeatableShieldComponent_CopyConstructEntry` | fn_710086dbb0 placement-news a 0xd0-byte UnkHeatableEntry_b0080 from *other, copying its CStrId fields (0x0, 0x10, 0x18, 0x48, 0x78–0x98), the string-... |
| `0x710086e410` | `CHeatableShieldComponent_ResetEntry` | Takes one 0xd0-byte entry and zeroes its fields +0xa0 (u16), +0x60, +0x50 and +0x58. For each of the two handles at +0xa8 and +0xb8 that is still live... |
| `0x71007d4d10` | `CHeatableShieldEnhanceWeakSpotComponent_SetWeakSpotAimed` | Returns early if flag +0x48 already equals the bool argument and refuses to turn it on unless fn_7100df5b00(game manager) allows; otherwise stores it.... |
| `0x710080c9bc` | `CHecathonPlanktonFXComponent_ClearModelParam` | Sets the float at +0x1294 to 0. If the model at +0x12c0 is set, it gets the instance with fn_71001be428(model->+0x130) and assigns the vector (value a... |
| `0x710091d2fc` | `CHydrogigaZiplineRailComponent_ApplyHydrogigaDeadFromBlackboard` | Reads the blackboard key "LUA:HYDROGIGA_DEAD" from the current scenario's section (fn_71011a2fbc, fn_7101047270, fn_710006d11c). When it is set, it se... |
| `0x710091d4bc` | `CHydrogigaZiplineRailComponent_ApplyDeadState` | Reads the +0x3d flag, which its caller fn_710091d2fc sets from the blackboard key "LUA:HYDROGIGA_DEAD" and which setter fn_710091d5c0 changes before c... |
| `0x710091d5c0` | `CHydrogigaZiplineRailComponent_SetHydrogigaDead` | Stores its bool argument in the byte at +0x3d. That is the same byte fn_710091d2fc sets to true when the scenario blackboard key "LUA:HYDROGIGA_DEAD"... |
| `0x7100b2c2bc` | `CIngameMenu_CreatePowerDescComposition` | Returns at once if the handle at +0x488 already holds an object. Otherwise it looks up "PowerDescComposition" through fn_71011b69d8 on g_unk_717271e8f... |
| `0x7100b2c58c` | `CIngameMenu_SetUpIconsHudComposition` | Looks up the string "IconsHudComposition" through fn_71011b69d8(g_unk_717271e8f8, ...). It keeps the object at +0x2d0 only if fn_710009d50c matches it... |
| `0x7100b2cd24` | `CIngameMenu_SetUpMissionMenuComposition` | Returns early when the handle at +0x490 already holds an object. Otherwise it looks up the string "MissionMenuComposition" through fn_71011b69d8 on g_... |
| `0x7100b2cebc` | `CIngameMenu_EnterIconsHudState` | State 1's enter function (second entry that fn_7100b2f6b0 puts in the state table at 0x380). It calls fn_7100219da4 on g_unk_7101d47300 to change one... |
| `0x7100b2d278` | `CIngameMenu_EnterConfigMenuState` | fn_7100b2f6b0 registers it as the enter function of state 2, paired with exit fn_7100b2d3e8. It makes current (+0x280) the menu at +0x2c8, created by... |
| `0x7100b2d3e8` | `CIngameMenu_ExitConfigMenuState` | fn_7100b2f6b0 registers it as the exit function of state 2, whose enter (fn_7100b2d278) makes the "ConfigMenuComposition" (0x290) or "ConfigMenuBossRu... |
| `0x7100b2d62c` | `CIngameMenu_EnterSystemMenuState` | First (enter) entry of state 4 in the table fn_7100b2f6b0 fills; sets 0x2e4 = 2, creates the object at 0x2a0 through fn_7100b2c964 ("SystemMenuComposi... |
| `0x7100b2d6d0` | `CIngameMenu_ExitSystemMenuState` | Registered by fn_7100b2f6b0 as the exit function of state 4, whose enter (fn_7100b2d62c) makes the object at +0x2a0 current. +0x2a0 is filled by fn_71... |
| `0x7100b2d754` | `CIngameMenu_EnterAmiiboMenuState` | Registered by fn_7100b2f6b0 as the enter function of state 5; sets 0x2e4 to 2, creates the composition at 0x2a8 via fn_7100b2ca48 (the "AmiiboComposit... |
| `0x7100b2de48` | `CIngameMenu_EnterSamusMenuState` | Enter function of state 8 in fn_7100b2f6b0's state table (entry 8: fn_7100b2de48, fn_7100b2dfc4, fn_7100b2e204). It creates the composition at +0x2c0... |
| `0x7100b2dfc4` | `CIngameMenu_ExitSamusMenuState` | Registered by fn_7100b2f6b0 as the exit function (second slot) of state 8, whose enter fn_7100b2de48 makes the 0x2c0 composition current. That slot is... |
| `0x7100b2e208` | `CIngameMenu_EnterMissionMenuState` | Enter slot of state 9 in fn_7100b2f6b0's state table, called through fn_7100b2eaac. It sets parameter 0xede73d1953baf654 of g_unk_7101d47300 to -1.0 a... |
| `0x7100b2e338` | `CIngameMenu_GetOrCreateMissionMenu` | Reads the handle at +0x490; when it or its object is null it calls fn_7100b2cd24, which looks up "MissionMenuComposition", stores it in that handle an... |
| `0x7100b2ed08` | `CIngameMenu_ToggleConfigMenuOnInput` | Returns if event+0x1a (handled) is set. In state 1 (+0x2e0), if the game manager's object at +0x498 exists and fn_710118a8d0 allows it, it calls fn_71... |
| `0x7100b2ed84` | `CIngameMenu_StepPageTowardSamusMenu` | Input handler (SwitchPage<9, 8>): returns if event+0x1a is handled, if the world's map menu at 0xd63f40 is missing or fn_7100b41e5c/fn_7100b44a3c hold... |
| `0x7100b2f250` | `CIngameMenu_InitStateTableAndPowerDescMissionMenus` | Calls the base init fn_71011d931c, then assigns four id pairs (0x2f0, 0x308, 0x368, 0x320). It fills the state table at 0x380 via fn_7100b2f6b0, sets... |
| `0x7100b2f6b0` | `CIngameMenu_BuildStateTable` | Clears the CRntVector at +0x380 and EmplaceBacks ten entries of three member-function pointers each, in state order (fn_7100b2ceb0/…ceb4/…ceb8 through... |
| `0x7100b30198` | `CIngameMenu_DispatchGuiEvent` | It returns early when ev->handled (+0x1a) is set, the menu is inactive (+0x181) or ev+0x20 == 1, then switches on ev->kind (+0x8). Kind 4 reads the in... |
| `0x7100b32404` | `CIntTunableButton_StepTunableValue` | Direction 1 adds iTunableIncrement (+0x2c0) to iTunableValue (+0x2b0), capped at iTunableMax (+0x2c8). Direction 0 subtracts it, floored at iTunableMi... |
| `0x710116e4b0` | `CInterpolationComponent_HandlePosAngProperty` | Compares the property name with the strings "Pos" and "Ang". When p->set is clear it writes the vector at +0x40 (Pos) or +0x4c (Ang) with CRntFile_Wri... |
| `0x710116e6d0` | `CInterpolationComponent_CopyMaskedPosAngFromXform` | If mask bit 1 is set it copies xform->GetTranslation() into +0x40; if bit 2 is set it copies xform->GetAngle() into +0x4c. The sibling property handle... |
| `0x710116ea80` | `CInterpolationComponent_InitStatics` | fn_710116ea80 is the unit's static initialiser: InitHeader(g_unk_7172a0ab88.header), calls the class getter fn_710116d338, registers enums "CInterpola... |
| `0x7100c94e8c` | `CItemDestructionLogicAction_RegisterWithItemAndObserver` | Calls the base step fn_7100a55ac8. Resolves the wpItemToDestroy link (0x10; source +0x18, state +0x40 set 1→2, handle +0x48) via fn_7100353be8. On the... |
| `0x71005f122c` | `CKraidAcidBlobsAttack_SetCharClassAndPickLaunchPattern` | Calls the base fn_71005f1fb4(self, def). It then checks def against the CCharClassKraidAcidBlobsAttack getter (fn_71005d6288) via fn_710009d50c and st... |
| `0x71005f12b0` | `CKraidAcidBlobsAttack_ResetAndPickDifferentLaunchPattern` | Calls the base fn_71005f2018, then clears the bool at +0x38 and the u32s at +0x40 and +0x48. It reads the count at owner(+0x30)+0x118, which lies insi... |
| `0x710060467c` | `CKraidAcidBlobsMovementComponent_InitCharClassAndDamageId` | After the base step fn_7100ac3108, it stores +0x10 at +0x5d0 only if it casts to CCharClassKraidAcidBlobsMovementComponent (getter fn_71006023c0). It... |
| `0x71006047d0` | `CKraidAcidBlobsMovementComponent_OnBeginPlay` | After calling the base step fn_7100ac3880 and registering self with the game manager under g_unk_71726f4060 (fn_7100de9540), it tests the definition a... |
| `0x7100604df0` | `CKraidAcidBlobsMovementComponent_InitStatics` | The source comments it as the static initialiser of the unit. It calls InitHeaderIds on g_unk_71726f4048, InitClassId with "CKraidAcidBlobsMovementCom... |
| `0x71005f2cf0` | `CKraidBouncingCreaturesAttack_StartAndPickPattern` | Calls the base attack routine fn_71005f2018 first. It hooks the callback fn_71005f3e4c into a link at +0x48 on the object the owner keeps at +0x220. I... |
| `0x71005f31e4` | `CKraidBouncingCreaturesAttack_LaunchNextPatternCreature` | Reads the launch entry at the current slot (+0x3c) of the current list (+0x38) in the char class's tPatterns (+0xf8, CRntVector<CRntVector<unique_ptr<... |
| `0x7100606404` | `CKraidNailMovementComponent_CacheCharClassAndSetSpinningNailsDamage` | Calls base fn_7100ac3108 and returns its result. Stores field_0x10 at +0x5d8 when fn_710009d50c matches it against the CCharClassKraidNailMovementComp... |
| `0x7100606c30` | `CKraidNailMovementComponent_InitStatics` | The file comment says it is the static initialiser of CKraidNailMovementComponent's unit. It calls InitHeaderIds on g_unk_71726f4320.ids, then InitId... |
| `0x7100608040` | `CKraidShockerSplashMovementComponent_InitStatics` | Initialises the unit's static StrIds (header ids, "floorshockwave", "fDamageKraidShockerSplash", class id "CKraidShockerSplashMovementComponent"), cal... |
| `0x7100608590` | `CKraidSpikeMovablePlatformComponent_AdvanceTimersAndSwitchToMotionSpeed` | Takes dt. Accumulates +0x26c while +0x269 is set (otherwise resets it to 0), then clears +0x269. In state 1 it adds dt to +0x27c; once that exceeds fP... |
| `0x7100608674` | `CKraidSpikeMovablePlatformComponent_OnStickedWallTimeElapsed` | Its only caller, fn_7100608590, calls it once the timer at +0x264 reaches the char class's fFlyingSpikeStickedWallTime (+0x94 of the config at +0x250,... |
| `0x710060887c` | `CKraidSpikeMovablePlatformComponent_ResetStateAndRecordOwnerPosition` | Zeroes +0x280 (the state word the per-frame update compares with 1 and 2). Copies the owner's (+0x30) translation (field_0x44/0x54/0x64) into +0x270..... |
| `0x7100608994` | `CKraidSpikeMovablePlatformComponent_ComputeMotionDisplacement` | Unless fn_7100deabe4(g_unk_7101d47310) holds, writes out = (-(speed*dt), 0, 0). The speed is +0x258, which the update fn_7100608590 fills from the cha... |
| `0x7100608bb4` | `CKraidSpikeMovablePlatformComponent_StickToWall` | It runs once, guarded by the flag at +0x260: it sets the flag, clears the timer at +0x264, and when the owner's (+0x30) timeline (+0x2e8) knows the id... |
| `0x7100608cd4` | `CKraidSpikeMovablePlatformComponent_TryDamagePlayer` | The function gets the player from fn_7100dec788(g_unk_7101d47310). It returns early when that player is grabbing a CCollisionComponent of this platfor... |
| `0x7100609090` | `CKraidSpikeMovablePlatformComponent_InitStatics` | The file's own header says 'Static initialiser of CKraidSpikeMovablePlatformComponent's unit'. It calls InitHeaderIds, InitId with "fDamageKraidSpikes... |
| `0x71005f668c` | `CKraidSpinningNailsAttack_StartAndSelectPattern` | Calls the base CKraidAttack restart fn_71005f2018, then links callback fn_71005f7968 at +0x30 to the owner's tracked object (+0x220) through the weak... |
| `0x71005f67cc` | `CKraidSpinningNailsAttack_TakeNextPatternNailsDef` | Takes the CCharClass at +0x60 and indexes tPatternsPhase1 (0xf0) or tPatternsPhase2 (0x118), choosing by the CKraidAIComponent's +0x1140 being zero or... |
| `0x71005ef820` | `CKraidSpinningNailsDef_InitStatics` | Calls InitHeaderIds, InitTunable, InitEnum for "ESpinningNailsState" and "ESpinningNailsSpeed", the CKraidSpinningNailsDef getter fn_71005e82b4, and r... |
| `0x71011ec1f4` | `CLabel_SetDefaults` | Calls the base display object's fn_71011cd4b4 first. It then assigns U"" to both texts at +0x218 and +0x238 through fn_7100066af0, which is not the te... |
| `0x71011ed150` | `CLabel_SetFont` | Compares the given CStrId with the CStrId at +0x260 (the id fn_71011b882c looks fonts up by in the GUI root's cache; reflected member Font is a CStrId... |
| `0x71011ee3b4` | `CLabel_AssignGlyphArray` | If self != other it clears self (each glyph's destructor returns its object via fn_71011bab80), reserves other->capacity with fn_71011f05d4, copy-cons... |
| `0x71011eedd0` | `CLabel_GetVisibleLineCount` | Returns the s32 at +0x304 when it is non-negative. Otherwise it gets the frame (fn_71011cde14) and the font, which is looked up once through fn_71011b... |
| `0x71011ef420` | `CLabel_DestroyRun` | If the run's text object (+0x68) is set it is handed to fn_71011baba0(g_unk_717271e8f8, object, frame at +0x0). It then frees the glyph vector at +0x4... |
| `0x71011ef738` | `CLabel_GetLineHeight` | Takes the label's font (cached at +0x298, looked up once by the font id at +0x260 through fn_71011b882c) and returns 0.0f without one. The height is +... |
| `0x71008a3288` | `CLandmarkComponent_FindById` | Gets the game manager's list for CLandmarkComponent's class id g_unk_717272dec0 (fn_7100de94cc on g_unk_7101d47310) and looks up `key` in it (fn_71002... |

### Rejected (placeholder kept)

- `0x7100aff9fc` `CDebugMenuEntryItemRenderer_LayoutEntryRowForSubmenuTag`: right, evidence not true; The code returns unless data and +0x230 are set and index < Count() (vf_0x38). It then reads the label (vf_0x40) and the...
- `0x7100b00398` `CDebugTunableButton_InitTunableLabel`: right, evidence not true; The code calls the base step fn_71011bfd28, then creates the "TunableLabel" label (CStrId id, a 0x340-byte object), stor...
- `0x7100b4c2e8` `CDialogComposition_AssignWeakRefIfClassMatches`: wrong, evidence true; The stated facts match the code: it reads other->handle->target, tests it with fn_710009d50c against fn_7100af4354(), pa...
- `0x7100b02ff8` `CDifficultyButton_FillPopUpComposition`: right, evidence not true; The code looks up "Content.PopUpComposition" under the menu root at +0x4f0. It sets the "DescriptionComposition.Descript...
- `0x71011cf0a8` `CDisplayObject_OffsetAndScalePoint`: right, evidence not true; The name holds: the function refreshes stale state when field_0x183 is set, adds the position at +0x40/+0x44 to the poin...
- `0x71011cf12c` `CDisplayObject_TransformPointToLocal`: right, evidence not true; The code subtracts the position at +0x40/+0x44, divides by the scale at +0x54/+0x58 and drops the result of rotating by...
- `0x71011da0c0` `CDisplayObjectContainer_SetFlag0x18aRecursively`: vague, evidence true; The function stores `flag` at +0x18a and walks the node chain whose head is at +0x1d0. It recurses only into non-null ch...
- `0x7100b09720` `CDisplayObjectDef_ReadObjectWithRegisteredType`: vague, evidence not true; The code reads a name id (flags 0) and calls fn_7100b09820 with the object's own type; only when the fn_710009d50c test...
- `0x71007ba484` `CDroppableComponent_ResetSoundHandleAndPath`: vague, evidence true; Every stated fact holds: the function calls fn_71010c4228 first, zeroes +0x44/+0x48/+0x50/+0x58/+0x70, clears the bools...
- `0x71007bd808` `CDroppablePowerBombComponent_AddFiveToOwnerItemCappedAtMax`: right, evidence not true; The code does read owner+0x270, add 5.0f to the amount of the id at +0xb8, clamp to [0, amount of the id at +0xa8], and...
- `0x71007d32d4` `CEmmyFloorSlideCameraCtrl_ResetPosesFromArgNode`: vague, evidence not true; The code does clear +0x1d8 and +0x1f4, copies fn_7100206154(&arg->node) and arg->def->dir (+0x130 → +0xb4) into the +0x6...
- `0x71010c9a1c` `CEnemyMovement_GetDirection2DOrUp`: vague, evidence true; The evidence checks out: the function returns fn_710096ee98(+0x8e8) when the owner's +0x1c18→+0x1b1 flag is clear and th...
- `0x71010c9ad0` `CEnemyMovement_GetUp3DFromSourceOrWorldUp`: vague, evidence true; The code returns fn_71009704c8(self+0x8e8) when owner+0x1c18's +0x1b1 flag is clear and the state at +0x848 has kind 1,...
- `0x71010cb1c4` `CEnemyMovement_SendMode6ActionHashToAnimation`: vague, evidence true; The code does call fn_71009765d8 first, then requires mode (+0x6f8) == 6 and a non-null action set (+0x710). It reads th...
- `0x71010cb304` `CEnemyMovement_FilterContactAndNotifyAI`: vague, evidence true; Each stated fact checks out: the 0x10/0x20/-0.6 skip test, the forward to fn_71009778e8, vf_0x2b0 when +0xf9 is set or /...
- `0x71010cc3d8` `CEnemyMovement_StepAndRequestTweakFallAnimation`: vague, evidence true; The stated facts match the code: vf_0x2b8 is run when +0xf9 and +0x3a8 are set, then state slot 0x88; the AI's slot 0x4f...
- `0x7101150294` `CFXComponent_SaveOrRestoreEffectStates`: vague, evidence true; Each stated fact checks out. The loop runs over the entries at +0x50 with the count at +0x60 and skips effects whose vf_...
- `0x7101152008` `CFXComponent_SetSelectedFXEnabled`: right, evidence not true; The name matches the only caller, the Lua binding SetActorSelectedFXEnabled, which passes its flag straight through, and...
- `0x710115388c` `CFXComponent_ReapplyEffectOnStates`: vague, evidence true; The evidence matches the code: fn_710114f780 is called first, then the loop skips entries with a null +0x10 or a false v...
- `0x7101156238` `CFXComponent_ApplyClampedVec4ParamToNamedModelEffect`: vague, evidence true; The evidence checks out: the empty-id guard on +0x10, the effect lookup requiring kind 5 (top byte of the word at +0x8,...
- `0x7101156a28` `CFXComponent_SetAllEffectsEnabled`: vague, evidence true; The code does loop over every entry of the effect array at +0x50 (count at +0x60), call vtable slot 0x40 with `on`, and...
- `0x71011576dc` `CFXComponent_SetUniformScaleOfAllEffects`: vague, evidence true; The code stores the float at +0x4c and calls vtable slot 0x20 with {v, v, v} on every non-null effect in the +0x50 array...
- `0x710104de9c` `CFXPool_GetDefinitionResourceKey`: right, evidence not true; The code reads (*(self+0x10))+0x10, keeps it only if fn_710009d50c(res->vf_0x0(), fn_71000e8a5c()) passes (the unit comm...
- `0x71010cf1e8` `CFakePhysicsMovement_Destroy`: wrong, evidence true; The code does what the evidence says: it sets the vtable to &g_unk_7101cb0740[2], resets and clears the node list at +0x...
- `0x7100739e4c` `CFlockingSwarmControllerComponent_IsNearerPlayer`: vague, evidence true; The code matches the evidence: it reads +0x44/+0x54/+0x64 of the actor that fn_7100dec788(g_unk_7101d47310) returns, get...
- `0x71007e6ce0` `CFloorShockWaveComponent_GetXDirectionFromLinkedAngle`: vague, evidence not true; The code does return (+1,0,0) or (-1,0,0) from the sign of the angle's y read through +0x1c8 → +0x10 → +0x38, with +1 as...
- `0x71011ba9dc` `CGUIManager_FindMappedObjectById`: vague, evidence true; Every stated fact checks out: the map pointer at +0x1b0, buckets at +0x10, the (hi ^ lo) % capacity hash, the chain at n...
- `0x7100ae986c` `CGameBlackboard_InitHandleFromStrId`: right, evidence not true; The code sets self->id to the pool's empty id, assigns the given CStrId, then sets field_0x8 to nullptr for the empty id...
- `0x7101043a04` `CGameObject_SetReflectedFieldFromLuaArg`: right, evidence not true; The code finds the field by StringCrc64 of the name in the table at +0xe8/+0xf0/+0xf8 and writes the Lua argument throug...
- `0x7100b22910` `CGlobalMapComposition_GetScenarioIdFromMapName`: vague, evidence true; The evidence is accurate. The function compares its argument with the nine "MAP_*" ids in order, returns the matching gl...
- `0x7100b2adfc` `CGlobalMapComposition_HandleInputSubmitCurrentArea`: vague, evidence true; The code matches the evidence: fn_71011cf70c(self) is called first, the rest is gated on base.field_0xb4, the +0x5e8 are...
- `0x7100835974` `CGun_HasRequiredInventoryItem`: vague, evidence not true; The code does return true when the id at +0x28 equals g_unk_7101d47108->empty. Otherwise it takes owner(+0x18)+0x270, fa...
- `0x71008366fc` `CGun_CreateGridItemInSlotIfEmpty`: vague, evidence not true; Most of the evidence holds: items[] sits at +0xc8, the slot is 2 when kind==2 and key.index otherwise, the function retu...
- `0x710083ed38` `CGunComponent_FireFullChargeOrCancelCharge`: vague, evidence true; The stated facts hold: fn_710034f374 runs on actor+0x2b0, a CSamusAnimationComponent's +0x530 is set to 3, and at full c...
- `0x71011e42cc` `CHUD_RefreshBombCounterOnItemChange`: right, evidence not true; The name fits the code: it bails if +0x236 is set or a bomb-animation entry is in the +0x340/+0x348 array, matches three...
- `0x7100f03818` `CHearingSensor_DestroySharedRefHolder`: right, evidence not true; The code stores g_unk_7101caa308+0x10 as the vtable, then decrements the s32 at +0x30 of the object at +0x10 and deletes...
- `0x710086b268` `CHeatableShieldComponent_SetEntriesOwnerAndReset`: right, evidence not true; The loop sets each 0xd0-byte entry's owner to the component's owner and then calls fn_710086e410, which zeroes the entry...
- `0x710080d3a8` `CHecathonPlanktonFXComponent_ClearEmitterPointsAndHideModels`: vague, evidence not true; The loop and the `points.Clear()` calls are shown, but 'HideModels' rests only on placeholder callees (`fn_7100219e18`,...
- `0x7100ab46ac` `CIceMissileMovement_ClearFlagIfPlayerInLavaPool`: vague, evidence true; The evidence matches the code: it fetches the player, gets a position via fn_710117364c, walks the fn_71008fbdb4 list, s...
- `0x7100b2e3b8` `CIngameMenu_ExitMissionMenuState`: right, evidence not true; fn_7100b2f6b0 registers fn_7100b2e3b8 as the exit of state 9, whose enter (fn_7100b2e208) makes the 0x490 menu current....
- `0x7100b2ee88` `CIngameMenu_SwitchState7To9Or8To7OnInput`: right, evidence not true; fn_7100b2ee88 is SwitchPage<8, 9>: after the handled, map-menu and boss-rush checks it requests state 9 from state 7 and...
- `0x7100b32578` `CIntTunableButton_CreateTunableLabelAndShowValue`: right, evidence not true; The code allocates a label, names it with CStrId "TunableLabel", stores it at +0x2a8, and shows iTunableValue (+0x2b0) i...
- `0x71005f5250` `CKraidFlyingSpikesAttack_LoadSpikeActorDefByCount`: vague, evidence true; Every stated fact holds: the function switches on +0x38 (cases 0–2, otherwise returns), bumps the use count of one of th...
- `0x71011ee87c` `CLabel_SkipScrollToLastPage`: vague, evidence true; The evidence matches the code: after fn_71011cf70c it returns if +0x314 < 1, sets +0x310 to +0x314 on a change (firing v...
- `0x71011ee8f8` `CLabel_StepShownIndexBackward`: vague, evidence true; The evidence is accurate: after fn_71011cf73c, when the count at +0x18c is at least 1, the function lowers +0x190 by the...
- `0x71011ee9e0` `CLabel_StepForwardOnInput`: vague, evidence true; The evidence is accurate: after fn_71011cf740, +0x190 is advanced by +0x2a4 and clamped to +0x18c, or wrapped to 0 when...
- `0x71011eeab4` `CLabel_UpdateWithScrollOrProgress`: vague, evidence true; The stated facts all hold: scroll at +0x318 advances by dt*33, floor gives the +0x310 value (bounded by +0x30c), at +0x3...
- `0x7100a29890` `CLavapumpThermalReactionComponent_SendRequestIfCooldownFinished`: vague, evidence true; The code does read the blackboard flag keyed by the "COOLDOWNFINISHED" property id and, when it is set and owner(+0x30)-...

### Judged right, but held back: a behavioural name for a function nothing under src/ calls, with evidence that cites no string and no reflected member name

- `0x7100b01c08` `CDialogComposition_SetText`: Looks up the CLabel child (fn_71011e8dfc type check via fn_71011d9508) at the path in g_unk_717275db90. It bui...
- `0x7100b06708` `CDisplayObjectDef_CreateFromReflectedObject`: Allocates 0x90 bytes (sizeof CDisplayObjectDef) and constructs it with fn_7100b064bc (the constructor). It pus...
- `0x71010cb488` `CEnemyMovement_GetUpVector`: Returns the stored vector at +0x19fc when the flag at +0x1a08 is set, otherwise the current state's (+0x848) v...
- `0x71010ce92c` `CEnemyMovement_UnlockListAndApplyPendingChanges`: Decrements the lock count (+0x78) of the list it points to; once the count is <= 0 it removes every entry of p...
- `0x710073ca30` `CFlockingSwarmControllerComponent_GrowPairVectorAt`: Takes a CRntVector of 8-byte two-word records and an index. When the vector's +0x14 word is set and count <= i...
- `0x71007e6d80` `CFloorShockWaveComponent_CanHitActor`: Takes the same (actor, direction, force) arguments as CShockWaveComponent_CanHitActor and calls it first. If t...
- `0x71007f9258` `CFrozenComponent_HookCallbackToOwnerAnimation`: Calls the base step fn_71010c4228 first. If owner (+0x30) has a non-null object at +0x220 (the animation compo...
- `0x71011bb98c` `CGUIManager_DestroyAndDeletePoolList`: It runs ~UnkWidePoolList_b44a3g: sets the vtable to g_unk_7101cb5888+0x10, sets pool.field_0x3c, frees each no...
- `0x7100aebc34` `CGameBlackboard_EraseSection`: Takes a CBlackboard::CSection** slot. Looks up (*slot)->key in the id-set map at +0xf0 (UnkParallelFindSlot)....
- `0x7100aeed64` `CGameBlackboard_ShrinkStrIdTableDictToFit`: Returns if count == capacity; otherwise allocates value and key arrays of exactly `count` entries through allo...
- `0x7100aef764` `CGameBlackboard_ReserveOwnedPtrDictionary`: The function returns at once when capacity >= the requested capacity. Otherwise it allocates new value and key...
- `0x7100b2b660` `CGlobalMapComposition_ReserveIdDictionaryCapacity`: Returns early if capacity >= n; otherwise allocates n*0x58 bytes of values and n*8 bytes of string-id keys thr...
- `0x710081bcd0` `CGrappleBeamComponent_DispatchHitByObjectClass`: It reads the hit object at hit->ref->ref->object (+0x10 of +0x10) and tests its class with fn_710009d50c again...
- `0x710081c15c` `CGrappleBeamComponent_DestroyRecordList`: It sets the u32 at +0x498 to 0 and the vtable to g_unk_7101a75548+0x10. For each of the count (+0x8) 0x48-byte...
- `0x710081c3b0` `CGrappleBeamComponent_IsTargetPosInReach`: Takes the origin's translation column (+0x38 transform), replaced by the point fn_710081b920 answers when that...
- `0x710081c770` `CGrappleBeamComponent_DestroyAndDeleteRecordList`: It runs the same inlined teardown as fn_710081c15c: clears +0x498, sets the vtable to g_unk_7101a75548+0x10, r...
- `0x71008350e0` `CGun_GetCheckBackDistance`: Writes *distance and *found. Through fn_710117b348 it asks the actor's +0x220 component for three track classe...
- `0x7100836e30` `CGun_LoadResHolderFromPath`: Takes an UnkResHolder2* and a CFilePathStrId path and returns the bool result of UnkResHolderLoad<g_unk_716e45...
- `0x71011df420` `CHUD_InitIdValueArrayFromList`: Zeroes data/count/capacity, stores step, sets field_0x14 = step != 0, flags and the allocator (GetDefaultAlloc...
- `0x7100f038f8` `CHearingSensor_ReserveHolderVector`: Only when self->capacity < n: allocates n*0x18 bytes through allocator->vf_0x40(size, 8, flags), copy-construc...
- `0x710086da20` `CHeatableShieldComponent_ReserveEntryArrays`: If self->capacity < capacity, allocates capacity*0xd0 bytes of values and capacity*sizeof(CStrId) ids through...
- `0x71005c804c` `CInfesterFleeFromTargetAction_OnStart`: Calls the base CBaseAction hook fn_7100394bd0, then caches owner+0x240 at +0x30 only if it casts to the fn_710...
- `0x7100b2dad0` `CIngameMenu_EnterState7`: fn_7100b2f6b0 puts fn_7100b2dad0 as the enter slot of the 8th entry (state 7) of the state table at 0x380, whi...
- `0x7100b2dcac` `CIngameMenu_ExitState7`: fn_7100b2f6b0 puts it as the exit slot of state 7 (enter fn_7100b2dad0, exit fn_7100b2dcac, third fn_7100b2de4...
- `0x7100b2e978` `CIngameMenu_ToggleBetweenState1AndStates7To9OnInput`: It takes an input event and returns if the event is already handled (+0x1a) or if the GUI root's pop-up at 0x2...
- `0x7100872d00` `CInputComponent_CollectActionsBoundToButtons`: For each action bit from 0x1 to 0x400000 (0x8 skipped), it calls CPlayerInfo_LookupBindingInSelectedSlot on th...
- `0x71005f2f5c` `CKraidBouncingCreaturesAttack_UpdateTimerAndSendOnExpiry`: Calls the base update fn_71005f201c(self, dt). It then counts the float at +0x40 down by dt. When that reaches...
- `0x7100607270` `CKraidShockerSplashMovementComponent_FaceVelocityAndPlacePartsAtEnds`: Calls fn_71010d1a90(self, dt), then normalises velocity at +0x4b8, sets the owner transform's z angle to atan2...
- `0x71005f7f40` `CKraidTripleFlyingSpikesAttack_CanStartAttack`: Returns false unless the base predicate fn_71005f2014(self,a,b) holds, returns false if any of fn_71005f2024/f...
- `0x7100b333cc` `CLegendMenuEntryItemRenderer_CacheLabelAndSpriteChildren`: Calls the base's fn_71011d9328 first, then looks up two children by id-table ids (+0x1588, +0x1390) via fn_710...
- `0x7100b33578` `CLegendMenuEntryItemRenderer_SetEntryFromDataIndex`: Takes (data, index). If data is null or index >= data->Count() (vf_0x38), it only applies the id table's style...

Cost: $7.12 at the batch rate (ledger), $0.05 per landed name.

**Merge or rename apart more conflicting view types (154 to 148) (#698, 2026-11-24).**

Before: after #696, 154 type names still had differing texts; most of the large groups were placeholder names (`UnkNode`, `UnkSelf`, `UnkWidget`) reused by unrelated files, plus a few small views of one object written out in each file.

After: those objects have one definition in a header, and the unrelated types under shared placeholder names are renamed apart.

| `tools/struct_check.py` | origin/main | this PR |
|---|---|---|
| names with differing texts | 154 | 148 |
| definitions beyond the first | 642 | 627 |

Merged into one header (same object, shown by a shared function, global or slot):
- **`UnkAbility`** (new `include/game/UnkAbility.h`, 5 sources): the ability object whose first virtual returns its reflected class.
- **`UnkTimeKey`, `UnkTimeKeys`** (into `include/game/UnkTimeline.h`): the key array `fn_7100b8ad14` indexes, now declared once there; `UnkTimeline`'s layout gains its key array, track pointer and event list, with offset asserts.
- **`UnkModeFlags`** (`include/game/UnkModeFlags.h`): the Button source's copy is the same object (the mode globals) with the word at +0x100.
- **`UnkAIComponent`** (`include/game/UnkAIComponent.h`): the CRinkaShootAction copy adds the virtual returning the class and the actor at +0x30.
- **`UnkLabelTextNode`** (new `include/game/UnkLabelTextNode.h`): `CLabel` and `CText_Refresh` read the same node, its colour at +0xe4.
- **`UnkEmmyAIComponent`** (new `include/game/UnkEmmyAIComponent.h`): the E.M.M.I. Proto, Sanc and Cave components passed it as `UnkComponent` to `fn_710053f510` (`game/UnkTU811.h`); the Cave file's wider layout is now a struct derived from it.

Renamed apart (different types under one name):
- `UnkNode`: the Chozo Warrior char class (now `UnkChozoWarriorCharClass`, with the X variant deriving from it), the hashed reflection type node (`UnkHashedTypeNode`; `UnkHashedNode` was taken) and the collision tree node (`UnkBvhNode`).

Backed out, with the reason:
- `UnkGuiItemState`: the full 0x40-byte view breaks the offset asserts of `UnkGuiDisplayObject.h`, which embeds the short one.
- `UnkQueryObj`: the copies hold different tile-group pointee types.
- `UnkOwner`: the pointee at +0x220 differs (attack against animation component); the nav-mesh copies are another object.
- `UnkReflValueArg` (0x10 against 0x18), `UnkArraysRecord` and `UnkPolyVector` (their `operator=` uses the storage view), `UnkElemA0_b42a3` (an id against a blob).
- `UnkSphere`, `UnkStruct_0x48`: frozen compiler samples.
- `UnkSelf` in `fn_71003b4718` and `fn_71003f14c4`, and `UnkWidget` in `fn_71002094dc`: renamed apart first, then put back, because `fn_71003606c8` and `fn_71002094dc` are declared in more than one file with those types, and the rename gave each two signatures (`decl_check --strict`).
- Renames of `UnkSelf` (6 more files), `UnkNode` (2), `UnkEffect`, `UnkS12`, `UnkPointSet_b61` and `UnkFlagged`: each copy is tied to a function declared in a shared header with that type in its signature (for `UnkNode`, `fn_7100023854` in `base/core/CBaseObject.h`, 136 callers), so the type has to be settled in the header first.

Acceptance test: every source that sees an edited file (148) compiles; `tools/objsame.py` against origin/main finds every object identical apart from mangled type names (`--modulo-names`: 0 changed).

Reusable: when a rename gives "no matching function", the copy is bound to a header declaration; back it out rather than add an overload.

**Hold 18 reflected string-id members as CStrId instead of raw pointers (#697, 2026-11-24).**

Before: 18 members that the game's reflection types as a string id (17 `CStrId`, one `CFilePathStrId`) were held in their view structs as `UnkStringData*`, the id's one word, so the constructors stored the empty id through a raw pointer and one destructor reset it through a cast.

After: those members are the id types themselves. The constructors still store `nullptr` and then the pool's empty entry, now into `.data`; the Scorpius char class's destructor calls `field_0x598.Reset()` instead of casting the member's address to a `CStrId*`.

How they were found: for each view struct that `data/member_names.csv` maps to a reflected class, the compiler's record layout was compared with `data/reflection_fields.csv` (bases included) at the same offset. 116 members of those structs sit at a reflected string id's offset under another type; this PR changes the 18 held as `UnkStringData*`, which have the same size and alignment, and whose every use is a store or read of the one word.

Files: the DemolitionBlock and Enemy life components, `CCharClassFXLinkEvent`, `fn_7100ac14f8` (projectile movement), the Scorpius char class, `CCharClassStopMusicEvent` (the file path), the timeline char class, `CFireComponent`'s can't-fire record, `CTutoEnterLogicAction`, and three behaviour-tree nodes (`fn_7100372788`, `fn_710037fe18`, `fn_7100388e20`).

Left as they are, with the reason:
- **`UnkStrId` members (24):** `UnkStrId`'s destructor releases differently from `CStrId`'s, and the code that matches depends on it (see its comment in `base/global/CStrId.h`).
- **`u8[8]`, `u64` and `CName` as `u64` (about 30):** the code reads the word as raw data or compares it as an integer; retyping would change what the expressions mean.
- **Helper templates (`UnkStrIdMemberOf<>`, `UnkTwoStepStrId<>`, `UnkCopiedId_ovb0121<>`, `UnkReleasedStrIdT<>`) and record pointers (about 30):** each exists to give the member a different constructor, destructor or move than `CStrId`'s, or the member is another record that holds the id.

Acceptance test: `tools/objsame.py` against origin/main, exact mode: 12 files, 0 changed.

Reusable: `member_batch.record_layouts` plus `Reflection.known(cls)` lines a view struct up with its reflected class in a few lines, so the same comparison works for any reflected type, not only string ids.

**Type batch 5: merge UnkStruct_71007142e8 and UnkSoundRef into their headers (156 to 154) (#696, 2026-11-24).**

Before: the two largest groups of type names with differing texts were `UnkStruct_71007142e8` (20 files, 4 texts) and `UnkSoundRef` (19 files, 4 texts), each defined locally in almost every file that used it.

After: each has one definition in a header and every user includes it.

| `tools/struct_check.py` | origin/main | this PR |
|---|---|---|
| names with differing texts | 156 | 154 |
| definitions beyond the first | 679 | 642 |

- **`UnkStruct_71007142e8` merged (19 sources, `include/game/UnkStruct_71007142e8.h`).** One object: the 0x70-byte motion that `fn_71007142e8` initialises and `fn_71007143c8` resets, an `UnkXform` (`game/UnkXformNode.h`), a mode word, a vector and a word. The other views were the transform's first 0x30 bytes as `f32 m[12]` or a lone `field_0x2c`; their reads become `xform.m[0..2][3]`, the matrix's translation column (`m[3]`, `m[7]`, `m[11]` and `field_0x2c` were those floats). `fn_71007142e8`'s four cleared words become `mode` and `vector`. The header had no includers before; it now holds the full layout with its size assert.
- **`UnkSoundRef` merged (18 sources onto `include/game/UnkSoundRef.h`).** The texts differed in the member's name (`sound` or `object`, now `object`) and its pointee (`UnkSound*`, `UnkSoundObject_b50*`, `void*`). `UnkSoundObject_b50` was the same sound object under another name (its one member, the bool at +0x124, lies past `UnkSound`'s last), so it is folded into `UnkSound` (`base/snd/UnkSound.h` gains `field_0x124`) in its 8 files, `game/UnkTU101.h` included.
- **Acceptance test.** Every source that sees an edited file (148) compiles with the project compiler and flags; `tools/objsame.py` against origin/main: 144 identical, 4 differ in names only (`UnkSoundObject_b50` to `UnkSound` in the mangled names of `fn_7100106024` and of two `CAudioComponent` functions' parameters), with the same bytes and relocations. None of the functions whose names changed has a row in `data/equivalence.csv`.
- **Backed out:** nothing.

Reusable: a merge whose views name the same bytes differently goes through the compiler, not regexes: drop the local copies, include the header, then let `-fsyntax-only` errors ("no member named X") point at each use to rename.

**Audit the API-batch names: revert one of 80 sampled; 40 member names pass (#694, 2026-11-24).**

Before: the about 1,000 inferred function names added by the API batches (#679, #683, #686, #690, #692) and the reflected member names of #680 to #682 had only their own pipeline's review.

After: an independent read of a random sample of each, judged from the source in the tree, its callers and the reflection tables before looking at the pipeline's reasons. One function name is reverted; no member name failed.

**1. Function names (80 of 1,029, seed 20261124).** The population is every inferred name `data/names.csv` gained between `667037e76` (#677) and `ecff3925b`, less the 3 reflection-family names of #688. The sample fell 51 in #679, 12 in #690, 8 in #683, 5 in #686, 4 in #692.

- **79 right, 1 vague, 0 wrong.** 1 of 80 is under the 10% line, so there is no batch cluster to report.
- Reverted with `rename.py --revert` (45 uses in 8 files rewritten back to the placeholder):

| Address | Name taken back | From | Reason given to the tool |
|---|---|---|---|
| `0x7100004578` | `CAnimationResource_ConstructResourceFormat` | #692 | audit 2026-11-24: a generic resource-format constructor (class name, extension, source extensions); called for CAnimTreeRes, CScenario, CMinimapDef and others, so the CAnimationResource prefix is guessed from a neighbour |

- **Pattern worth knowing.** On the code alone, three more names first read as vague: `CChozoWarriorAIComponent_IsTargetAboveMinDistanceToFloor` (0x710049cbd8), `CEmmySancAIComponent_WriteTunableIfOutsidePhase2HeatShape` (0x7100500048) and `CSPBTutoLogicAction_ResolveCentralUnitLinksAndRunSPRTuto` (0x7100a5264c). Each word the code did not show comes from a reflected member at the offset the function touches (`fTargetMinDistanceToFloorToForceGlaiveSpinAttack` at 0x7fc, `wpPhase2HeatEnabledLogicShape` at 0x2a770, `wpCentralUnitDoor`/`wpCentralUnit` at 0x20/0x60 with the embedded object matching `CSPRTutoLogicAction`'s 0x10/0x50 links), so they stand. The same held for the damage-request names (`fDamageChozoCommanderSentenceSphere`, `fDamageNailuggerSpit` in `CTunableCharClassAttackComponent`) and the Autsniper timers (`fTimeBefore/AfterBlockeableWarning`). The view structs in `src/` still say `field_0x..` at those offsets, so a reader of the source alone cannot see the evidence; naming those members would make these function names self-evident.

**2. Reflected member names (40 of 424, seed 20261124).** Rows of `data/member_names.csv` added by #680 to #682 and still on `main`; the sample fell 29 in #680, 9 in #681, 2 in #682.

- **40 pass, 0 fail.** Every one sits at a member of that name and offset in `gen_fields.py --class <Class>`, with a compatible view type (enums as `u32`/`s32`, an embedded attack definition as `u8[248]`, a string id as `u8[8]`). For each view struct, how it is reached shows it is that class's object: its constructor, destructor or copy assignment in the class's unit, a `refl_GetClass` test before a cast (Rodomithon X and Takumaku char classes), or the member set it touches (the Bigkran X launch-config picker reads `sLaunchConfig`..`sLaunchConfig3` and `fMaxDistance1/2`). `CBarelyFrozenIceInfo`'s 0x20-byte record is its own small constructor, not the large object built in the same file.
- One side note, not a naming failure: `UnkComponent_0x5b8` (`src/game/CProjectileMovement/fn_7100ac2c5c.cpp`, the constructor its 25 derived movements share) is asserted 0x5b8 bytes, while reflection gives `CProjectileMovement` 0x5d0.

**3. Sampled read of the reflection family:** not done. It waits for Brief A1's pull requests to be merged.

Checks run here: `rename.py --check` (1,436 names, 0 problems), `decl_check.py --strict --base origin/main` (PASS, nothing new), the tool tests (951 run; the same 45 errors with and without this change, from this container's environment). `check.py` needs the game files, which this session does not have; the `check` job runs it.

**Name 175 functions in 104 classes from reviewed proposals (pool 1, round 3) (#693, 2026-11-24).**

Tier 1, round 3 of the wider naming pool: real-named class directories under `src/game/`, functions with status `O` only. This round is the first quarter of the pool's whole remainder: 1,445 requests built in one go (`build-propose --pool 1 --max-tokens 4000`) and sent as four batches, so the pool is covered before the API credit runs out. Excluded: functions in `data/equivalence.csv`, functions that generated code refers to, functions an earlier propose run had already answered (#683 and #686 included), and the five addresses PR #685 reverted.

- **Proposals** (`prop-t1a`): 380 requests in 160 directories; 247 named, 133 declined.
- **Review** (`rev-t1a`, a separate batch that sees only the code, the reflected members, the name and its one-line evidence; `--max-tokens 2500`, enough for every answer): of 247, 220 right (27 of them with evidence not judged true), 23 vague, 4 wrong, 0 no verdict.
- **Applied: 175 names in 104 classes**, each through `tools/rename.py` (a rename changes no code). Held back by `apply`:
  - 18 unanchored names: a behavioural name, no caller under `src/`, evidence with no string and no reflected member name.
  - 54 rejected by the review.
- **Cost** (ledger, batch rate): proposals $4.09, review $3.03, $7.12 in all, $0.04 per landed name.

**A person's read of 15 applied names** (`random.Random(1505)`), each against its source: 14 accurate, 1 misleading. `CCharClassSteamJetComponent_RecreateInitFX` sits in the `CCharClassSteamJetComponent` directory, but it recreates the component's own effect and only reads the class description. That makes two such cases in this pool (#683 had the other): a pool takes its class from the directory, and a few directories hold another class's functions. The tier continues, since its stop is more than one wrong or misleading name in a read.

### Applied names

| Address | Name | Evidence (cut to 140 characters) |
|---|---|---|
| `0x7100d5e39c` | `CAABoxShape2D_GetBox3DTranslatedByTransform` | Reads the 2D corners at +0xa8 and +0xb0 (likely the reflected v2Min/v2Max; their reflected offsets are not given) and adds the transform's t... |
| `0x7100d5e3dc` | `CAABoxShape2D_ScaleUniformAboutCentre` | Computes centre = (v2Min@0xa8 + v2Max@0xb0)*0.5, multiplies both corners' offsets from the centre by a single f32 scale, stores them back in... |
| `0x7100d5e440` | `CAABoxShape2D_ScaleAboutCentreByVector2` | Computes centre = (min+max)*0.5 of the box at +0xa8/+0xb0 (v2Min/v2Max), offsets both corners by -centre, multiplies x by scale[0] and y by... |
| `0x7100d5e570` | `CAABoxShape2D_TranslateBox` | Adds delta[0] to v2Min.x (+0xa8) and v2Max.x (+0xb0) and delta[1] to v2Min.y (+0xac) and v2Max.y (+0xb4), then calls vtable slot 0x80; the o... |
| `0x7100b90594` | `CAIAimAngToFrameAction_ApplyAnglePropertyAsFrame` | Reads the float property "Angle" (CStrId, type 'f', 0 if NaN) from the owner's property bag (+0x18 -> +0x220 -> +0x80). It adds half the ran... |
| `0x71010fc31c` | `CAIComponent_GetPathFirstLegStartX` | Reads the path points at +0x68 (12-byte entries) and count at +0x70 with the loop flag at +0x94. It returns false when there is no first leg... |
| `0x7101111d88` | `CAIComponent_ResetTimeSinceLastFrozenUnlessMsgFlagSet` | Returns 0 at once when the message's byte at +0x8 is set. Otherwise it writes 0 to fTimeSinceLastFrozen (+0x113c, float), calls vtable slot... |
| `0x7100827978` | `CAIGrapplePointComponent_CheckMessageFromActiveGrappleCollider` | After the base test fn_710082cb24(self, arg, msg), it looks up the collision object named by the definition's (+0x90) sGrappleCollider (CStr... |
| `0x7100827a10` | `CAIGrapplePointComponent_IsGrappleColliderEnabled` | Looks up, in the owner's (+0x30) collision container (+0x2a0) via fn_71008640a4, the object named by the definition's (+0x90) CStrId at +0x7... |
| `0x7100b8c1a0` | `CActionSet_LoadFromFile` | Opens the asset path at +0x10 with mode string "rb" via fn_710007c1ac, returns false if that fails; otherwise CRntFile_Seek(8), reads the id... |
| `0x7100875d98` | `CActionSwitcherComponent_RestoreStateFromBlackboard` | Looks up the current scenario's blackboard section (fn_71011a2fbc(manager+0x608), fn_7101047270 on manager+0x968). It finds the property key... |
| `0x710087616c` | `CActionSwitcherComponent_SwitchOnWhenProgressReachesOne` | Reads def (+0x80) field +0x68 (reflected bScalePlayRate in CCharClassActionSwitcherComponent); if it is set, passes progress to fn_710117ad1... |
| `0x71008762d8` | `CActionSwitcherComponent_ApplyProgressAndSwitchOffBelowOne` | If the definition's bScalePlayRate (def +0x80, +0x68) is set, passes progress to fn_710117ad18 on the owner's (+0x30) object at +0x220. If t... |
| `0x7100826090` | `CActionSwitcherOnPullGrapplePointComponent_SendActionOnPullOnState1` | Calls the base handler fn_710082cacc(self, state). When state == 1 it sets the flag at +0x98. If the owner's (+0x30) sub-object at +0x220 is... |
| `0x7100826634` | `CActionSwitcherOnPullGrapplePointComponent_SendPullStartOrAbortAction` | Calls fn_710082cdb0(self, arg, state), then for state 1 reads the CStrId at +0x88 (sActionOnPullStart of CCharClassActionSwitcherOnPullGrapp... |
| `0x7100a77790` | `CAmmoRechargeComponent_PlayRechargeEffectsAndSound` | After calling the base step fn_7100aa2850(self), it calls fn_710114fe8c(owner->world (+0x30 -> +0x280), hash, 1, 1) once each for sEyeRFX (0... |
| `0x7101176690` | `CAnimationComponent_SendActionToTrack` | Resolves `arg` through fn_7101176d34, finds the track entry whose name hash is `key` in the parallel key/value map at +0x40 (+0xc8 values, +... |
| `0x7101176ea8` | `CAnimationComponent_SendActionRequestRecordToTrack` | Returns false when req->id == -1; otherwise resolves the action through fn_7101176d34(self, req->id), finds the track entry whose name hash... |
| `0x71011771e0` | `CAnimationComponent_FindTrackByNameHash` | Takes the object at +0x40, searches its parallel key/value map at +0xc8 (keys +0xd0, count +0xd8) for hash `key`, and returns the found entr... |
| `0x71011773e4` | `CAnimationComponent_SendActionToTrackByHash` | Looks up the entry whose name hash is `key` in the track map at +0x40 -> +0xc8 (TrackData, taking the entry's +0x70 track or null). It passe... |
| `0x7101177898` | `CAnimationComponent_SendActionByIdPairToMainTrack` | Reads the id at +0x30 of each of the two named objects and looks the pair up across the component's action sets (+0x48, count +0x50) with fn... |
| `0x7101178c88` | `CAnimationComponent_ResendActionsToAllTracks` | Loops over every track entry of the set at +0x40 (+0xc8). For each track it looks the action up by the track's own name hash (fn_710070d7f8... |
| `0x7101179cbc` | `CAnimationComponent_AnyPlayingTrackHasFlags` | Walks the playing-track list at +0x40 -> +0xf0 (count at +0x100) and returns true as soon as a track's object (+0x70) has any of `*bits` set... |
| `0x710117af10` | `CAnimationComponent_IsPlayingActionNameContaining` | Walks the playing-track list (+0x40 → +0xf0, count +0x100). For each track it takes the action name id from fn_710070d7f8, skipping the empt... |
| `0x710117b1c8` | `CAnimationComponent_ScriptTestPlayingTracksForClassName` | It reads a name with CRntFile_ReadFormat(stream, "s", ...) and hashes it (fn_710006663c). It looks the hash up in the registry g_unk_7101d4c... |
| `0x710117b3f8` | `CAnimationComponent_ScriptSendNamedActionToMainTrack` | Reads a name and a bool from the stream with CRntFile_ReadFormat("sb"), hashes the name (fn_710006663c), looks the action up (fn_7101176d34)... |
| `0x710117ecb0` | `CAnimationComponent_EndListenersWalk` | Decrements walk->set->lock; once the lock is back to 0, removes each item of pending_remove from items (fn_710117ee74), clears pending_remov... |
| `0x7100af25dc` | `CArchivesInspectorComposition_ToggleShowHide` | Returns early if the input's handled flag (+0x1a) is set or the object's enabled flag (+0xb4) is clear. Otherwise it flips the shown flag at... |
| `0x7100af27b0` | `CArchivesInspectorComposition_SetUpAndFindContentChildren` | Calls the base set-up fn_71011d9b3c, then only when +0x2f0 is still null looks up the child "Content" (cast to the container class fn_71011d... |
| `0x7100af2db4` | `CArchivesInspectorComposition_SetImageAndLabel` | Calls fn_71011f8bdc(sprite +0x2e0, image CStrId) then fn_71011cd5a0(sprite), and fn_71011ec468(label +0x2e8, text, false) then fn_71011cd5a0... |
| `0x7100715fa8` | `CAreaMusicComponent_SendExitFadeOutToMusicManager` | Calls base step fn_7100718388(self, arg); returns early if the owner's (+0x30) byte at +0x1b5 is set. Otherwise it gets the music manager si... |
| `0x71007f31d0` | `CBarelyFrozenIceInfo_InitStatics` | Static initialiser of the unit: calls InitHeaderIds on g_unk_7172720b20.ids, the class getter fn_71007eea64, and registers the reflected typ... |
| `0x7100a45e00` | `CBaseDamageTriggerComponent_RestartDamageAndAdvanceTime` | Returns unless state +0x9b8 <= 1, damage +0xbc4 > 0 and interval +0xbc8 > 0. It then resets +0xbdc to 0, copies the delay +0xbcc into +0xbd8... |
| `0x7101048588` | `CBlackboard_SwapRemoveSectionArrayEntry` | Takes a slot in the CStrId/CSection* parallel arrays (keys, values, count), computes index = slot - values, Reset()s keys[i], moves values[l... |
| `0x7101048820` | `CBlackboard_CreateGroupWithNames` | Calls fn_71010486bc(self, key), which allocates a 0x68-byte group {owner, name, names, sections} and inserts it into the group map at +0x30.... |
| `0x710104be40` | `CBlackboard_InitStatics` | fn_710104be40 is the unit's static initialiser: InitHeaderFns(g_unk_71729fd048), InitClass for "CBlackboard::CSection", the CollectionTypeMa... |
| `0x7100803ef4` | `CBoneToConstantComponent_InitFromCharClassDef` | Calls base fn_71010c41bc(self, arg), then reflection-casts the object at +0x10 to CCharClassBoneToConstantComponent (fn_710009d50c against g... |
| `0x7100803f84` | `CBoneToConstantComponent_ApplyBoneTranslationToMaterialConstant` | The function reads the transform of the bone named by +0x48 (copied from sNode, 0x58) through fn_71001c1694 and builds (m[3], m[7], m[11], 1... |
| `0x7100af3d60` | `CBoolTunableButton_ToggleValue` | Negates bTunableValue (+0x2b0), writes "true"/"false" into the label at +0x2a8 via fn_71011ec424 and refreshes it (fn_71011cd5a0), sets the... |
| `0x7100af3e70` | `CBoolTunableButton_InitTunableLabel` | Calls base step fn_71011bfd28. Allocates a label (0x340 bytes) with CStrId "TunableLabel" and stores it at +0x2a8. Sets its font to "digital... |
| `0x71005e4810` | `CBouncingCreaturesLaunchPattern_InitStatics` | Header comment marks it as the unit's static initialiser; it calls InitHeaderIds and the class getter fn_71005dcbcc, registers reflected col... |
| `0x71011c1530` | `CButton_InitStatics` | fn_71011c1530 initialises the unit's globals: InitHeader on g_unk_7172a0d320, registers the enum "GUI::CButton::TextAlign" via InitEnum/Init... |
| `0x71010e2278` | `CCameraComponent_CreateSceneObjectAndControllers` | The function creates a scene object through the render manager g_unk_7101d47300 (fn_7100e13928, fn_7100219ae0), stores it at +0x40 and sets... |
| `0x71010e3704` | `CCameraComponent_RemoveAllQueuedCameras` | Walks the list at +0x58 (count, head +0x60, tail +0x68, allocator +0x70), the same list whose head at +0x60 the property handler fn_71010e4a... |
| `0x71010e49c8` | `CCameraComponent_GetTargetDepthDistance` | Returns field +0x4c when it is >= 0 (an override). Returns 0 when there is no target. Otherwise it takes the target's position z (fn_7100d7c... |
| `0x71010e4ab8` | `CCameraComponent_HandleProperty` | Forwards the UnkProp to the front camera's OnProperty (vf_0x98, +0x60 list) and returns its result unless -1. Otherwise it dispatches on key... |
| `0x71010e655c` | `CCameraComponent_ReadControllerNameToStrIdValue` | Reads a string ("s") from the stream and builds a CStrId from it. It looks the controller up with fn_7100df2404(g_unk_7101d47310 game manage... |
| `0x71010ee180` | `CCameraCtrl_ReadWritePosDirProperty` | Compares the property name against the strings "Pos", "DestPos", "Dir" and "DestDir". When p->set is false it writes the vector at +0x38, +0... |
| `0x7100a4dd3c` | `CCameraToRailLogicAction_SwitchCameraToOrFromRail` | Calls the base action step fn_7100a55ac8, then branches on bCameraToRail (+0x10). If it is set, it checks whether the holder's controller fo... |
| `0x7100a4dffc` | `CCameraToRailLogicAction_RemoveRailCameras` | Walks the camera list at +0x58 (count, head, tail, allocator) and erases every node whose camera's vf_0x0 class equals fn_71009d6164() (the... |
| `0x7100d60094` | `CCapsuleShape2D_ReadFromFile` | Takes a CRntFile*, calls fn_7100d6c288 (the shared shape read used by CPolygonCollectionShape_Read) and, if file->position < file->size, rea... |
| `0x7100d60138` | `CCapsuleShape2D_GetTranslatedBoundingBox` | Returns a min/max CVector3D pair: the centre (+0xa8,+0xac) plus the transform's translation (m[0][3], m[1][3]), extended by the radius (+0xb... |
| `0x7100d601a0` | `CCapsuleShape2D_ScaleRadiusAndHalfHeight` | Multiplies the float at +0xb4 (fRadius, the radius the Read function fills from the file) by scale->x and the float at +0xb0 (fHalfHeight, w... |
| `0x7100a17628` | `CCaterzillaSpawnPointComponent_IsHomeLandmarkNotInLineWithDir` | Indexes aHomeLandmarks (0x438) via fn_7100247340(links, index) and resolves the landmark actor. If fn_71003f7fa0 gives a nonzero mode, it re... |
| `0x7100af587c` | `CChangeMenuStateButton_UpdatePageArrowsAndScroll` | Calls base update fn_71011d8fe4(self, dt); when the flag at +0x248 is set and list->page (+0x244) != -1, it hides the next arrow (+0x278) on... |
| `0x7100af59bc` | `CChangeMenuStateButton_CreateNumberedButtonInList` | Instantiates a GUI object from the template at +0x258 (fn_71011b63c4) and returns null unless its type passes the fn_710009d50c type check a... |
| `0x7100af65b4` | `CChangeMenuStateButton_SendNewStateIdxMessage` | Reads iNewStateIdx (+0x2a4), stores it under the key "StateIdx" in a property bag (fn_7100aa3b9c), builds a message of kind 4 around the tar... |
| `0x7100a37690` | `CChangeSetupLogicAction_SubmitSetupChange` | After the base step fn_7100a55ac8, returns if sSetupID (+0x10) is the empty CStrId. Otherwise it gets or creates the singleton g_unk_7101d47... |
| `0x71006f7e70` | `CCharClassAINavigationComponent_InitStatics` | Static initialiser of the unit: calls InitHeaderIds on g_unk_717270cbc8.ids, InitEnum for "EFollowPathRotationMode" and "EFollowInPathOrient... |
| `0x7100878e20` | `CCharClassActivatableComponent_InitStatics` | Static TU initialiser: InitHeader on the unit block g_unk_717272a488, constructs CStrId "ACTIVATABLE" with its destructor registered via fn_... |
| `0x7100b96b18` | `CCharClassActivatableEntitiesEvent_SendActivationIdToOwnerComponent` | Returns early if *owner is null or fn_7100b96bb8(*owner) finds no component; otherwise copies sIdActivation (+0x10, CStrId) and passes the c... |
| `0x7100a47e00` | `CCharClassBaseTriggerComponent_IsPointInColliderBounds` | Reads the collider at +0x88 (returns false when null), calls its vf_0x98 when its +0x60 flag is set, then returns true only if point.x and p... |
| `0x7100a48c3c` | `CCharClassBaseTriggerComponent_RecreateColliderFromShape` | If the collider at +0x88 is set it is returned to the collision manager (fn_7100d46c60) and cleared; a new one is created through fn_71007e4... |
| `0x7100cae608` | `CCharClassCameraFXPresetEvent_SendPresetWithDirection` | Returns early when sPreset (0x10) is the empty CStrId. Otherwise it copies fDirX/fDirY/fDirZ (0x18-0x20) into a vector and gets the player v... |
| `0x7100ba0d14` | `CCharClassCollisionMaterialFXCreateAndLinkEvent_PassToActorUnlessGroundLandingPath` | Returns early if *actor is null or the event's path id at +0x20 equals either static CFilePathStrId "actors/characters/samus/fx/groundlandin... |
| `0x7100cb1b84` | `CCharClassCutsceneOnInputCallbackEvent_ForwardInputActionAndLuaCallback` | Returns early if fn_7101198688(g_unk_7101d47330) is true. Otherwise it increments the +0x44 count on the CStrId sLuaCallback (0x10). It then... |
| `0x7100a4add0` | `CCharClassDamageTriggerComponent_InitAndCopyDamageSettings` | Calls the base init fn_7100a46e00 and returns its result. It refl-casts the character class at +0x10 to CCharClassDamageTriggerComponent and... |
| `0x7100a4b640` | `CCharClassDamageTriggerComponent_InitStatics` | fn_7100a4b640 initialises the unit's static block g_unk_717274b038 (InitHeader, range[0..1] = -1.0f, flag = true), calls the class getter fn... |
| `0x7100cb23c8` | `CCharClassDeleteEntityEvent_DeleteActorAfterTimeToDelete` | Reads context->actor and returns if null. It reads fTimeToDelete (+0xc): if the value is within 0.001 of zero it calls fn_7100232c68(actor),... |
| `0x7100cb5004` | `CCharClassDropItemCrazyEvent_BuildDropSpawnParams` | Returns a 0x90-byte params record copied from the event: iMinNumOfDroppedItems +0x10, iMaxNumOfDroppedItems +0x14, iMaxItemTypeMin +0x18 (tw... |
| `0x7100cb7f90` | `CCharClassDropItemOverwriteProbabilitiesEvent_BuildDropParams` | Returns a params struct filled from the event's reflected fields: iMinNumOfDroppedItems (0xc), iMaxNumOfDroppedItems (0x10), iMaxItemTypeMin... |
| `0x7100a7ff04` | `CCharClassElevatorUsableComponent_Construct` | Calls the base constructor fn_7100a7b494, stores vtable g_unk_7101a91170+0x10, and sets the four CStrId members sUsableUpAction (0x1b8), sUs... |
| `0x7100ba7f7c` | `CCharClassEmmyCheckSetSuccessActionEvent_SendActionToActor` | Returns unless *actor is set, its +0x240 component passes fn_710009d50c against the class from fn_710053b934, and +0x220 and +0x278 are set... |
| `0x7100cbb1a4` | `CCharClassFadeOutMusicEvent_FadeOutMusicOverTime` | Reads fTime (+0xc) and passes it, together with mask 2 and the all-layers mask, to fn_7100fd7b44 on the music manager g_unk_71726bc560, whic... |
| `0x710087ea38` | `CCharClassFanComponent_AddBombsInAreaToList` | Walks the list from fn_7100aa9ecc and keeps entries whose movement passes the reflection type check against fn_7100aa9174 (CBombMovement, pe... |
| `0x710087f138` | `CCharClassFanComponent_RecreateHurricaneFX` | Reads the file path at desc(+0xb00)+0x68, which is the reflected sFX_hurricane (CFilePathStrId) of CCharClassFanComponent. If an old effect... |
| `0x710087f22c` | `CCharClassFanComponent_RecreateWindEffect` | Reads the CStrId at +0x60 of the description at +0xb00, which matches CCharClassFanComponent's reflected sFX_wind (0x60, CFilePathStrId); th... |
| `0x7100732a50` | `CCharClassFlockingSwarmControllerComponent_InitStatics` | Initialises header ids (InitHeaderIds on g_unk_7172710500), registers the enum type object with the name string "CCharClassFlockingSwarmCont... |
| `0x7100badbf0` | `CCharClassForceDisableSubareaEvent_ApplyDisableSubareaMask` | Returns early when sSubareaID (0x10) is the empty CStrId. Otherwise it builds a 9-bit mask: the all-items mask when bAllSubareaItems (0x18)... |
| `0x7100baedc0` | `CCharClassForceEnableSubareaEvent_EnableSelectedSubareaItems` | Returns early if sSubareaID (+0x10) equals the empty CStrId. Otherwise it builds a 9-bit mask: the all-items mask when bAllSubareaItems (+0x... |
| `0x71007ee4c8` | `CCharClassFrozenComponent_ConstructBase` | Calls the CCharClassComponent base constructor fn_71011acd10, stores the vtable g_unk_7101a73dc0+0x10, clears fTotalFreezeTime and fThawingT... |
| `0x7100cc2fc8` | `CCharClassHideCutsceneActorEvent_HideNamedActorOrOwner` | Returns if *owner is null. If sActorNameLike (+0x10) is not the empty CStrId, calls fn_71011986c8(g_unk_7101d47330, &sActorNameLike, false,... |
| `0x7100cc4384` | `CCharClassHideScenarioItemByNameEvent_ApplyHideItem` | Reads sItemName (+0x10, uses the word at +0x30 of it), bHideItem (+0x18) and bResetMaterialAnimation (+0x19) and passes them, with a 0, to f... |
| `0x71005ca278` | `CCharClassInfesterAIComponent_Destroy` | fn_71005ca278 is base::refl_Dtor over the component's vtable g_unk_7101a51a08: it destroys oInfesterReloadAttackDef (+0x610) via fn_71005c4c... |
| `0x71005ca304` | `CCharClassInfesterAIComponent_DestroyAndDelete` | fn_71005ca304 is base::refl_DeletingDtor<UnkTag_71005ca278, UnkInfesterMembers_b44a2>: it releases the members at +0x610 (oInfesterReloadAtt... |
| `0x71005ca4c0` | `CCharClassInfesterAIComponent_InitStatics` | fn_71005ca4c0 initialises the unit's header ids (InitHeaderIds on g_unk_71726ec2b8), registers the enum type object with InitEnum and the st... |
| `0x7100cc52e4` | `CCharClassInvertRotationEvent_NegateTargetActorAngle` | Returns early if *target is null. Otherwise it reads the actor's transform angle (+0x38, GetAngle), negates x/y/z and writes it back with Se... |
| `0x71005dbe2c` | `CCharClassKraidAttack_GetBoolTunableForNameAsFloat` | Reads sName (0x38) and its CRC-64 key at +0x30. It looks that key up among the field name hashes of the global reflected object g_unk_71726f... |
| `0x7100ab6828` | `CCharClassLockOnMissileMovement_InitSpeedsAndTrailEffect` | Calls base initialiser fn_7100aba508; casts char_class (+0x10) to CCharClassLockOnMissileMovement (getter fn_7100ab4bc0) and copies fTimeInI... |
| `0x7100ab6bb8` | `CCharClassLockOnMissileMovement_HandLockToMultiLockonAbility` | Returns early when +0x858 is null. Otherwise it gets the player via fn_7100dec788 and the ability set at player+0x2e0, then looks up the abi... |
| `0x7100ab73c0` | `CCharClassLockOnMissileMovement_CheckMissileThenExplosionCollider` | Looks up the owner's collider (owner +0x30, collision +0x2a0) named "missile" and passes it to fn_7100abb448. If that returns false and the... |
| `0x7100ab95f0` | `CCharClassLockOnMissileMovement_InitStatics` | fn_7100ab95f0 is the unit's static initialiser: it calls InitHeaderIds on g_unk_7172754a38.ids, registers the three classes via fn_7100ab4bc... |
| `0x7100cc7a78` | `CCharClassLoopSoundEvent_PlayLoopSound` | Unless fn_7101198688(g_unk_7101d47330) or fn_7100deabe4(g_unk_7101d47310) returns true, it passes every reflected sound parameter (sSoundID... |
| `0x710079385c` | `CCharClassMultiModelUpdaterComponent_DestroyAndDelete` | Sets vtable to g_unk_7101a6f6b8+2, clears the dctModels table at 0x80 via fn_71000db40c, releases the handles at 0x88 and 0x80 through the r... |
| `0x710060a7b0` | `CCharClassNailongThornsAttack_InitStatics` | The source comments it as the static initialiser of the EDepthornAttackType enum's unit. It calls InitHeaderIds(&g_unk_71726f4a48.ids) and I... |
| `0x71009c7c80` | `CCharClassPerceptionComponent_Destroy` | Sets the vtable to g_unk_7101a88c60+2, destroys the owned list at +0x58 (each element released through its vtable slot +0x8, then the buffer... |
| `0x71009c7d24` | `CCharClassPerceptionComponent_DestroyAndDelete` | fn_71009c7d24 sets vtable to g_unk_7101a88c60+2, destroys the owned list at +0x58 (each element via vtable slot +0x8, then the storage freed... |
| `0x7100bc3164` | `CCharClassPlayAudioPresetEvent_ResolveAndPlayPresetOnOwner` | Returns early if ctx->owner is null or owner+0x1b5 is set. If the preset at +0x18 is unset and the name at +0x10 (sPresetUniqueID) is non-em... |
| `0x7100bc3de0` | `CCharClassPlayAudioPresetWithMaterialEvent_ResolveAndPlayPreset` | Returns early if ctx->owner is null or owner+0x1b5 is set. If the preset at +0x18 is unset and the name at +0x10 is not empty, it builds the... |
| `0x7100bc4d0c` | `CCharClassPlayCaptionVoiceEvent_PlayCaptionVoice` | Lazily creates the global object g_unk_7172758b20 (fn_71000839a0(0x40,0x3f), then fn_7101192628) if it is null. It then calls fn_7101192838(... |
| `0x7100bc57c0` | `CCharClassPlayEntityTimelineEvent_FindEntityAndPlayTimeline` | Returns early if sEntityId (+0x10) or sTimelineId (+0x18) equals the empty CStrId; otherwise looks up a target in the game manager g_unk_710... |
| `0x7100bc61c4` | `CCharClassPlayPlayerTimelineEvent_PlayTimelineOnPlayer` | Returns early if sName (+0x10) is the empty CStrId. Gets the player via fn_7100dec788(g_unk_7101d47310) and requires the component at player... |
| `0x7100bc8d50` | `CCharClassPlayTimelineEvent_PlayNamedTimelineOnActor` | Returns early when sName (+0x10) is the empty CStrId, when the target actor is null or lacks the component at actor+0x2e8, or when fn_7100bc... |
| `0x7100bc9d0c` | `CCharClassPlayTimelineEventByPlayerSuit_PlayTimelineOfBestOwnedSuit` | Returns early unless sNamePower (0x10), sNameVaria (0x18), sNameGravity (0x20) and sNameHyper (0x28) are all non-empty, the target actor has... |
| `0x7100ccc95c` | `CCharClassPlayVibrationEvent_PlayVibrationOnOwner` | Returns early if sPath (+0x10) is the pool's empty id or ctx->owner is null; otherwise copies sPath, eType (+0x20), fAttMaxRange..fGain..fPi... |
| `0x7100638950` | `CCharClassPoisonFlyAIComponent_InitStatics` | Unit static initialiser: calls InitHeaderIds, InitTunable, and InitEnum for "CCharClassPoisonFlyAIComponent::ESubspecies". It calls the clas... |
| `0x7100bcda3c` | `CCharClassRestoreFanMudEvent_SetRestoreOnFanCooldownTimeline` | Looks up the entity named by the CName "fan_cooldown_000" through fn_7100debbc8(g_unk_7101d47310, &key, &kind g_unk_71727bebb8) and returns... |
| `0x7100ccf664` | `CCharClassRotateToViewDirEvent_TurnActorToViewDirYaw` | Returns early unless the actor ref and its view direction (+0x1f0) are set. Takes atan2f(dir+0x58, dir+0x60) as a yaw and turns it into a fa... |
| `0x7100677670` | `CCharClassSabotoruAIComponent_InitStatics` | Initialises header ids in g_unk_7172700860, registers the enum type object with the string "CCharClassSabotoruAIComponent::ESubspecies" via... |
| `0x7100677b20` | `CCharClassSabotoruLifeComponent_GetDeadAnimOrSendDoorDeath` | Returns sDeadAnim (+0x70, reflected CStrId) unless actor's AI (+0x240) casts to the class of fn_7100677dd4 with state +0x14778 == 1 and acto... |
| `0x710067be80` | `CCharClassSclawkLifeComponent_GetDeathAnimId` | Returns one of three function-local static CStrIds, "death", "death_init" or "death_end". It reads the owner's animation component at +0x220... |
| `0x7100690990` | `CCharClassScorpiusAIComponent_InitStatics` | Initialises the unit's statics: InitHeaderIds, InitId for "Life/CTunableCharClassLifeComponent", "fLifeScorpiusStage1", "STAGE_1"/"STAGE_2"/... |
| `0x7100cd0278` | `CCharClassSetActionEvent_ApplyActionToActorByProbability` | Returns early if *target is null or sAction (+0x18) is the empty CStrId. Below certainty, it draws rand() against fProbability (+0x24) and r... |
| `0x7100bcfe4c` | `CCharClassSetActionToOtherEntityEvent_ApplyActionToEntityWithProbability` | It returns early when fn_7100deac04(g_unk_7101d47310) is true. It looks up an actor through fn_7100debbc8, using the key of sEntity (0x10) a... |
| `0x7100cd1bd4` | `CCharClassSetCameraNearEvent_ApplyToCameraIfDirMatches` | Gets the camera via fn_7100defcec(g_unk_7101d47310) and returns if there is none; if an actor is given, tests eDir (+0x18): 1 requires trans... |
| `0x7100bd28d0` | `CCharClassSetCutsceneActorVolumeOverrideEvent_ApplyVolumeOverride` | It takes sSoundGroupId (+0x20), falling back to the id table's default at +0xd90 when it is empty, and turns its text into a bit index with... |
| `0x7100bd52e0` | `CCharClassSetEmmyDoorNearSamusVisibilityEvent_SubmitVisibilityAtActorPosition` | Takes an actor pointer; returns if it is null. Otherwise it calls fn_7100daeb50(g_unk_71726af0a8, bVisible (+0xc, bool), &position, &axis).... |
| `0x7100bd6248` | `CCharClassSetEntityStateEvent_ApplyStateToNamedOrOwnerEntity` | If sEntityName (+0x10) is not -1, looks the entity up by that name via fn_7100debbc8 on the game manager g_unk_7101d47310 and passes bState... |
| `0x7100cd3c10` | `CCharClassSetLockEnvironmentEvent_ApplyLockFlags` | Reads the reflected flags bEnvironment (+0xd), bSound (+0xe) and bMusic (+0xc) and passes them to fn_7100d8efd0 on the global object g_unk_7... |
| `0x7100bdeb38` | `CCharClassSetSceneGroupEnabledEvent_ApplySceneGroupEnabled` | Returns early when sId (+0x10, CStrId) equals the empty string id (&g_unk_7101d47108->empty); otherwise calls fn_7100219c6c(g_unk_7101d47300... |
| `0x7100cd8d78` | `CCharClassSetSlomoCustomEvent_ForwardSlomoParams` | Reads fSlomo (+0xc) and fTime (+0x10), takes a reference on the sFunction CStrId (+0x18; its count is at +0x44), and passes its data (+0x10)... |
| `0x7100cd9814` | `CCharClassSetSubAreaSetupEvent_Apply` | Returns early when sSetup (+0x10) is empty. If sSubArea (+0x18) is empty it calls fn_7100eea3fc(manager, &sSetup, bPersistent (+0x20), false... |
| `0x71006b2d74` | `CCharClassShelmitPlasmaRayAttack_Construct` | Calls the CCharClassAttack base constructor fn_71003641fc, stores vtable g_unk_7101a63730+2, sets the six floats at +0xec..+0x100 (fDistance... |
| `0x7100cda490` | `CCharClassShowCutsceneActorEvent_ShowNamedActorOrOwner` | Returns if *owner is null. If sActorNameLike (+0x10) is not the empty CStrId, it calls fn_71011986c8(g_unk_7101d47330, &sActorNameLike, true... |
| `0x7100be02c8` | `CCharClassShowMessageEvent_ShowTextIfNotEmpty` | Reads sText (0x10) and returns early when it equals the empty CStrId or when game manager +0x2258 or its +0x10 composition is null. Otherwis... |
| `0x7100be0d3c` | `CCharClassShowTutorialMessageEvent_ShowTextAndLogMissionTuto` | If sText (+0x10) is not the empty CStrId and the game manager's +0x2270 holder has a composition at +0x10, it passes &sText to fn_7100b88f10... |
| `0x7100a30a9c` | `CCharClassSoundProofTriggerComponent_ConstructResolvedLinkToTarget` | Sets two vtables (g_unk_7101a20998, then g_unk_7101a20950) and an empty list (step 10, flags 0xf, GetDefaultAllocator()); takes GetWeakHandl... |
| `0x7100be1e0c` | `CCharClassStartCentralUnitProtoEvent_StartAllCentralUnitProtos` | Returns early if *context is null. Otherwise it walks the list from fn_7100772c98 (data/count), takes each entry's object at +0x10, compares... |
| `0x7100be27a0` | `CCharClassStartDarknessEvent_PassDarknessToCentralUnitComponents` | Returns early when sId (+0x10) is the empty CStrId; otherwise iterates the list from fn_7100772c98, casts each entry's object (+0x10) to CCe... |
| `0x7100be323c` | `CCharClassStartForceEmmyChasePulseEvent_StartForcedChasePulseById` | Returns if the actor argument is null or if sId (+0x10) equals the empty CStrId. Otherwise it lazily creates the registry g_unk_71726bee10 (... |
| `0x7100cdfa54` | `CCharClassStaticLUACallback1Event_CallLuaFunctionWithParam` | Reads sLUAFunction (+0x10) and sParam1 (+0x18); if sParam1 contains the static id "true" or the literal "false", it passes sLUAFunction's te... |
| `0x7100ce0858` | `CCharClassStaticLUACallback2Event_CallLuaFunctionWithBoolParams` | Reads sLUAFunction (+0x10) as text and tests whether sParam1 (+0x18) and sParam2 (+0x20) contain the function-local id "true"; passes the fu... |
| `0x710089e340` | `CCharClassSteamJetComponent_CacheCharClassAndApplyDefaults` | Calls the base step fn_7100a46e00, then stores the object at +0x10 cast to CCharClassSteamJetComponent (class g_unk_717272d7d0 via getter fn... |
| `0x710089f55c` | `CCharClassSteamJetComponent_RecreateInitFX` | If the effect object at +0xc50 exists: removes the old effect at +0xc60 (fn_7101153c6c), creates a new one from the class description's (+0x... |
| `0x710089f634` | `CCharClassSteamJetComponent_RecreateFXEndEffect` | Returns if the effect object at +0xc50 is null. Otherwise it drops the old effect at +0xc68 (fn_7101153c6c) and creates a new one with fn_71... |
| `0x710089f7a8` | `CCharClassSteamJetComponent_IsActiveUnlessPlayerHasVariaOrGravitySuit` | Returns the active byte at +0xbfc. When the class description at +0xc78 has bSteamOnly (0x98) set and the player (fn_7100dec788) has an inve... |
| `0x7100ce2228` | `CCharClassStopCameraFXPresetEvent_ForwardPresetToManagerIfSet` | Reads sPreset (+0x10, base::global::CStrId). If it is not the empty string id (&g_unk_7101d47108->empty), it calls fn_7100e03a78(g_unk_7101d... |
| `0x7100ce29e0` | `CCharClassStopChargeEvent_StopActorChargeWithShotIfCharged` | Reads the actor's component pointer at +0x2a8 and returns early if the actor or the component is null. It passes the event's bShot (0xc) onl... |
| `0x7100be54d4` | `CCharClassStopDarknessEvent_ApplyToCentralUnitComponents` | Returns early when sId (+0x10) is the empty CStrId (g_unk_7101d47108->empty); otherwise walks every entry of the list from fn_7100772c98, ca... |
| `0x7100be5f6c` | `CCharClassStopForceEmmyChasePulseEvent_StopForcedChasePulse` | Returns early when *actor is null or sId (+0x10) is the empty CStrId (g_unk_7101d47108->empty). Otherwise it lazily creates the registry g_u... |
| `0x7100ce4510` | `CCharClassStopMusicEvent_StopMusicWithFadeOut` | Reads sPath (+0x10), fFadeOut (+0x18) and bClearStack (+0x1c). Gets the music manager g_unk_71726bc560, creating it on first use with fn_710... |
| `0x71006d39c0` | `CCharClassTakumakuAIComponent_InitStatics` | Initialises the unit's header ids (InitHeaderIds on g_unk_71727099c8), calls the class getter fn_71006d2174, registers the reflected enum "C... |
| `0x71006eec40` | `CCharClassYamplotXAIComponent_PickPushOnairId` | Returns &g_unk_717270c328, which is g_unk_717270c300+0x28, the id initialised to "push_onair" in the unit's static initialiser fn_71006eee50... |
| `0x71006eee50` | `CCharClassYamplotXAIComponent_InitStatics` | fn_71006eee50 is the unit's static initialiser: it runs InitHeaderIds on g_unk_717270c300, InitEnum for "CCharClassYamplotXAIComponent::ESub... |
| `0x7100976ab8` | `CCharacterMovement_BuildRequestParamsFromRecordOfClass` | Resets *params to the defaults (id -1, g_unk_710164b958 time, g_unk_7172769740 blend, mask from refl_GetEnumNot8). It looks up a record of c... |
| `0x7100977c88` | `CCharacterMovement_GetNegatedShapeBoundsMinY` | Reads the shape at +0x158 of the collider argument (the first argument is unused) and calls its vf_0x28 with the shape's +0x8. In fn_7100978... |
| `0x71009786a8` | `CCharacterMovement_Reset` | It calls fn_71010d2f84(self, flag) first, then releases every counted reference in the 16-byte timed weak-ref list at +0x3f8 (count +0x400)... |
| `0x7100978f58` | `CCharacterMovement_SetOwnerPositionDroppedToGround` | Copies the three-float `arg` into a position. When the owner's animation is not in the track returned by fn_7100d0c7a8 and fn_71010d0e38 is... |
| `0x710097a58c` | `CCharacterMovement_SetWeakTarget` | Calls AssignRef on the single handle at +0x398 with fn_7100d78378(target) when target is non-null, otherwise null. The destructor fn_7100975... |
| `0x710097a850` | `CCharacterMovement_ReserveTimedRefList` | When capacity < requested, allocates requested*0x10 bytes through allocator vf_0x40 (align 8, list flags); copy-constructs each 16-byte entr... |
| `0x7100af79a0` | `CChozoArchivesComposition_RevealSecretMemoryOnce` | Reads a bool from the profile blackboard (g_unk_7101d47310+0x820, section IdTable+0x1be8, property g_unk_717275ae30) and returns if it is se... |
| `0x7100d6195c` | `CCircleShape2D_ContainsPoint2D` | Takes a CVector2D point p; projects the transform's translation (+0x8 matrix column 3, x/y/z) through fn_710007b430 into a CVector2D centre... |
| `0x7100d3678c` | `CCollider_MoveConstructBroadphaseObject` | Calls the base constructor fn_7101043904, then sets the vtable g_unk_7101aa84e0, which is not CCollider's g_unk_7101aa85b0. Copies sId (+0x1... |
| `0x7100d36da4` | `CCollider_SetShape` | Releases the object at +0x158 (calls its vtable slot 0x10 to delete it when the owned flag at +0x160 is set), calls the collider's vtable sl... |
| `0x7100d3b4c8` | `CCollider_Destroy` | Resets the vtable to g_unk_7101aa85b0+0x10 and releases the object at +0x158. If +0x160 marks it owned, it is deleted via its slot 0x10 and... |
| `0x7100d3b58c` | `CCollider_DestroyAndDelete` | Sets the vtable to g_unk_7101aa85b0+0x10, releases the shape at +0x158 (deleting it through slot 0x10 when +0x160 says it is owned, else unl... |
| `0x7100d43e70` | `CCollider_PushBackArrayCopy` | The body is self->PushBackCopy(*value) on a CRntVector of inner 8-byte-element arrays. fn_7100d44054 (copy-assignment) and fn_7100d43d50 (co... |
| `0x7100d44a60` | `CCollider_InitStatics` | fn_7100d44a60 is the unit's static initialiser: InitHeaderIds on g_unk_71727b2988.ids, calls the CCollider reflection getter fn_7100d361c0,... |
| `0x710086023c` | `CCollisionComponent_InitRecordVector` | It zeroes data/count/capacity of a CRntVector<UnkCollisionRecord>, stores step and step!=0, the allocation flags and GetDefaultAllocator(),... |
| `0x71008615b4` | `CCollisionComponent_SyncAnimationColliderTracks` | Reads the owner's animation component (owner+0x220) and looks up a track by class (fn_710117b130 with fn_7100d212c8). When the track changes... |
| `0x7100863814` | `CCollisionComponent_AddFlagsToFirstObjectWithId` | It scans the records (+0x48) for the first whose CStrId at +0x0 equals *id. It ORs *extra into that record's object's vf_0x58 value and writ... |
| `0x710086411c` | `CCollisionComponent_FindRecordByObject` | Walks records (+0x48, count +0x50) for the first whose object at +0x28 equals the argument. If that record's flag byte at +0x18 is set, it f... |
| `0x7100864654` | `CCollisionComponent_CollectObjectsByMask` | Reserves `out` to the record count (+0x50), then walks the records at +0x48. It skips a record whose object's enabled byte (+0x6a) is clear... |
| `0x71008651c8` | `CCollisionComponent_CollectRecordsBySecondaryId` | Walks the records at +0x48 (0x30-byte entries). For every record whose CStrId at +0x8 equals *key, it first refreshes the record through the... |
| `0x7100afdf5c` | `CCustomMarkersDialog_PromptDeleteAllOnInput` | Calls fn_71011cf754(self, input) first; then, if +0xb4 is set, +0x29c is set and +0x29e is clear, it writes -1 to +0x298, asks the game mana... |
| `0x71007a6214` | `CCutsceneComponent_ResetActorsAndReleaseRecords` | Called first by the component's destructor fn_71007a5e1c, before it frees the members. For each entry of the actors vector at +0xd0 it calls... |
| `0x71007a8724` | `CCutsceneComponent_SetEntryFlagAtCurrentListIndex` | Takes an entry index, a place index and a bool. It returns early if the entry's link (0x88-byte entry of the vector at +0xd0) answers true f... |
| `0x71007ab7d8` | `CCutsceneComponent_ConvertU32ToStrId` | It calls self->Reset(), builds a UnkStrId from std::to_string(*value).c_str() (value is a const u32*), moves that string into self and retur... |
| `0x71007acd14` | `CCutsceneComponent_PushBackActorEntryCopy` | Appends a copy of an 0x88-byte entry to a CRntVector of them. It grows the capacity with GrownCapacity when count >= capacity and step != 0,... |
| `0x71007ad4d0` | `CCutsceneComponent_InvokeCutsceneNameGetter` | fn_71007a2fb4 registers fn_71007ad4d0 as the invoker of the reflected function "_m_sCutsceneName_GetterFunction", whose return type is fn_71... |
| `0x71007ad814` | `CCutsceneComponent_InvokeSetupCurrentTakePositions` | fn_71007a2fb4 registers fn_71007ad814 as the invoker of the reflected function "SetupCurrentTakePositions" (void return). It takes the compo... |
| `0x71007ada28` | `CCutsceneComponent_InvokeHasCutsceneBeenPlayed` | fn_71007a2fb4 registers it as the invoker of the reflected function "HasCutsceneBeenPlayed" (return type fn_710000d228, bool). It reads the... |
| `0x71007ae2bc` | `CCutsceneComponent_InvokeSetExtraActorStatus` | fn_71007a2fb4 registers fn_71007ae2bc as the invoker of the reflected function "SetExtraActorStatus", with parameters _sTargetActorId, _bEna... |
| `0x71007ae4e8` | `CCutsceneComponent_InvokeOnExtraActorVisibilityPerTakeChanged` | fn_71007a2fb4 registers fn_71007ae4e8 as the invoker of the reflected function "OnExtraActorVisibilityPerTakeChanged", with parameters _uExt... |
| `0x71007ae5a0` | `CCutsceneComponent_InitStatics` | fn_71007ae5a0 is the unit's static initialiser. It calls InitHeaderIds and registers the reflected types "base::global::CRntVector<CCutscene... |

### Rejected (placeholder kept)

- `0x7100d5e2f0` `CAABoxShape2D_ReadFromRntFile`: right, evidence not true; The function calls fn_7100d6c288(self, file), reads width and height with CRntFile_Read only while file->posit...
- `0x7100674b28` `CAgitateInNervousnessAction_TickTimeToCalm`: vague, evidence not true; The timer facts check out: it adds dt to +0x34 under bKeepCalmAndGoPatrol (+0x2c), returns 5 at fTimeToCalm (+...
- `0x7100af05d0` `CAmiiboButton_ShowEffectsDisabledMessageOrForward`: right, evidence not true; The evidence says field_0x38 belongs to the player, but the code reads g_unk_7101d47310->field_0x38, a field o...
- `0x7101176e78` `CAnimationComponent_TryGetAction`: right, evidence not true; The code shows the name's claims. fn_7101176e78 returns false when fn_7101176d34(self, key) is null; otherwise...
- `0x7101177044` `CAnimationComponent_SendRequestToTrack`: right, evidence not true; The code matches the name: unless +0x4ba is set it builds a request record (action, mode, time, blend, index,...
- `0x710117774c` `CAnimationComponent_ApplyMainTrackActionToOtherTracks`: right, evidence not true; The code matches the description: it looks up kMainTrack (0xf4061ff25a2163d6) in +0x40/+0xc8 and returns unles...
- `0x7101177be0` `CAnimationComponent_GetTrackTimelineId`: right, evidence not true; fn_7101177be0 looks up the track for `key` in +0x40's map at +0xc8 and returns ~0 without one. Otherwise it re...
- `0x7100af2b94` `CArchivesInspectorComposition_ShowWithEntry`: right, evidence not true; The code makes the composition active, shown and enabled (fn_71011cdce8/fn_71011cdc30/fn_71011cf2a4 with true)...
- `0x7100e1480c` `CArenaManager_FreeArenaEntries`: vague, evidence not true; The code does call CRntVector::Free on a vector at +0x8 with 0x80-byte elements destroyed by CArenaManager_Des...
- `0x71010475d0` `CBlackboard_GetPropertyTypeLetter`: right, evidence not true; The code looks up the section by key (fn_71010472e0), finds the property `name` with UnkParallelFindSlot, and...
- `0x7101048af8` `CBlackboard_MarkAllSectionsDirty`: right, evidence not true; fn_7101048af8 walks self->sections/count, sets each section's data.field_0x38 = true and its group's field_0x6...
- `0x7100830d38` `CBombGun_CanFire`: vague, evidence true; The stated facts match the code: it requires the base check fn_7100857344, takes a fn_710119db04 count keyed b...
- `0x7100d35f14` `CBroadphaseObject_SetTransformSavingPrevious`: vague, evidence true; The code does copy the 16 f32 at +0x6c to +0xac, copy the argument's 16 f32 into +0x6c, and then call vf_0x38,...
- `0x71011bf558` `CButton_ReceiveFocus`: right, evidence not true; The name is right: the function calls the base handler fn_71011d9ab4, then tints the sprite at +0x278 to 0.6 g...
- `0x71011bf660` `CButton_OnFocusLost`: right, evidence not true; The name fits: fn_71011bf660 is the focus-loss path. It tints the +0x278 sprite to 0.4 grey with the alpha sav...
- `0x71010e7d30` `CCameraComponent_InitStatics`: right, evidence not true; The function is the unit's static initialiser: InitHeader, the "DefaultNear"/"DefaultFar" CStrIds with CStrId_...
- `0x7100d6025c` `CCapsuleShape2D_TranslateCenter`: vague, evidence true; The code does add delta->x/y to the floats at +0xa8/+0xac and then calls vtable slot 0x80; the sibling world-b...
- `0x71007d68ac` `CCharClassAimCameraEnabledVisibleOnlyComponent_SetVisibleFromAimCameraState`: vague, evidence not true; The code passes (camera controller passes the fn_71010e7f90 type check) / fn_71008598c0(gun) to placeholder fn...
- `0x7100789f5c` `CCharClassAttackComponent_GetFlooredTunableFloatByStrId`: right, evidence not true; The code reads a field key stored at data+0x30 of the CStrId, searches the global object's class fields (keys...
- `0x7100a4734c` `CCharClassBaseTriggerComponent_AddActorEntry`: vague, evidence true; The evidence is accurate. The code copies the actor's name (+0x30) into +0x9b0 when the actor equals fn_7100de...
- `0x7100bcce5c` `CCharClassDissolveFanMudEvent_Execute`: vague, evidence true; The evidence checks out: fn_7100debbc8 is called on g_unk_7101d47310 with key 0x75d0d6612fb124a7 and kind g_un...
- `0x7100cb948c` `CCharClassEnableScenarioItemByNameEvent_ApplyEnableToItem`: right, evidence not true; The code does read the word at +0x30 of the object at +0x10 (sItemName) and pass it, with bEnable (+0x18) and...
- `0x710087e2b4` `CCharClassFanComponent_UpdateEnsuringWindAndHurricaneFX`: right, evidence not true; The name fits the code: after the base update fn_7100a474f8, the function recreates whichever effect at +0xae8...
- `0x7100cbbf2c` `CCharClassForceUpdateEnvironmentEvent_ForceUpdateEnvironmentForCurrentSubArea`: vague, evidence true; The code does what the evidence says: it returns unless g_unk_7101d47360's entry at +0x3f0 is non-null, then c...
- `0x710081622c` `CCharClassGrappleBeamComponent_DestroyAndDelete`: wrong, evidence not true; The vtable g_unk_7101a4bcf8 is shared with the object fn_7100589b94 destroys in CCharClassGoliathXBurstProject...
- `0x71005ce70c` `CCharClassInfesterBallLifeComponent_GetDeathOrDeathNoDropId`: right, evidence not true; The code returns &s_no_drop ("death_nodrop") when actor+0x240 passes the fn_710009d50c(vf_0x0(), fn_71005ceda4...
- `0x7100cca4b8` `CCharClassPlayEnvironmentStreamEvent_PlayStream`: right, evidence not true; The function fills a group-5 sound description from the reflected sPath (+0x10), fVolume (+0xc), bLoop (+0x18,...
- `0x7100bcb03c` `CCharClassPopSetupEvent_ApplySetupIdToManager`: vague, evidence true; The code does what the evidence says: it returns when sId (+0x10) is the empty CStrId, otherwise creates or fe...
- `0x7100bd69d8` `CCharClassSetEntityVisibilityStateEvent_ApplyStateToNamedEntityOrOwner`: right, evidence not true; The code passes bState (+0x18) to fn_71002334fc for the entity looked up by sEntityName (+0x10), skips the cal...
- `0x7100cdb7bc` `CCharClassShowRandomNodeEvent_ApplyToActor`: vague, evidence true; The evidence holds: the function returns if *actor_ref is null, tests whether the CStrId at 0x10 (sFX) differs...
- `0x7100cdebcc` `CCharClassSoundEvent_ForwardAllSoundParams`: wrong, evidence not true; The evidence says fn_7100cdc2f0 receives every reflected field, but sNode at 0x50 is never passed: the struct...
- `0x710089e3f8` `CCharClassSteamJetComponent_CreateOrientedBoxCollider`: vague, evidence true; The stated facts check out: it returns early on +0xc08 or a null container at +0x2a0, creates the object throu...
- `0x7100be4760` `CCharClassStopAudioPresetEvent_ResolvePresetAndStopOnActor`: right, evidence not true; The code resolves the preset ids at +0x18 from "audiopreset:system/snd/presets/" plus the name when they are u...
- `0x7100ce39cc` `CCharClassStopLoopSoundEvent_StopLoopSoundOnTarget`: right, evidence not true; The code passes sSoundID (+0x10), fFadeOutTime (+0x18) and fStopInTime (+0x1c) to fn_7100d7c48c when the targe...
- `0x71006dae40` `CCharClassVulkranAIComponent_InitStatics`: right, evidence not true; The function is the unit's static initialiser: it calls InitHeaderIds on g_unk_717270a458.ids, then the reflec...
- `0x7100979c3c` `CCharacterMovement_GetNavMeshHitAtOwnerPosition`: right, evidence not true; The code matches the name: it returns an empty UnkNavMeshHit unless virtual 0x2d0 gives non-null, otherwise th...
- `0x7100af7ba8` `CChozoArchivesComposition_SaveFlagsToProfile`: vague, evidence true; The evidence checks out: the function writes an empty CRntVector<CStrId> under g_unk_717275adb0 and the bool v...
- `0x71007986ac` `CChozoCommanderDropCameraCtrl_UpdateBoundaryCtrlUntilProgressThreshold`: vague, evidence true; The evidence matches the code: it tests progress (+0x2c) >= 0.85f, delegates to fn_71007643c0(self, reset) bel...
- `0x7100d61884` `CCircleShape2D_Clone`: right, evidence not true; The code allocates a new 0xb0-byte object (the reflected CCircleShape2D size), runs base init fn_7100d6bfd8, i...
- `0x7100d4598c` `CColliderGroup_RecomputeMaskFromChildren`: vague, evidence true; The code matches every stated fact. It saves and zeroes +0x64, ORs each child's slot-0x58 result over the list...
- `0x7100d45af4` `CColliderGroup_RecomputeBoundsFromChildren`: vague, evidence true; Every stated fact checks out: the call to fn_7100d35aec, the copy of the +0x40 box to +0x50, the reset to FLT_...
- `0x7100a4ccf4` `CColliderTriggerComponent_AddEntryIfKeyAbsent`: vague, evidence true; The evidence is accurate. The code checks the count at +0x8 and records of 0x48 bytes from +0xc, compares oute...
- `0x710086068c` `CCollisionComponent_LoadCollisionFileFromCharClass`: right, evidence not true; The code casts the +0x10 object with CCharClassCollisionComponent's reflected getter fn_710079a218 and copies...
- `0x7100860ee0` `CCollisionComponent_CacheCharClassAndLinkAnimationTrack`: vague, evidence true; Every stated fact checks out: the function clears +0xca/+0xd0, casts +0x10 with getter fn_710079a218 into +0xc...
- `0x71008621d8` `CCollisionComponent_RefreshObjectRecordIfActiveOrForced`: vague, evidence true; The code matches the evidence: it returns unless `force` or the bool at +0xc8 is set, finds the first record a...
- `0x7100862278` `CCollisionComponent_UpdateRecordObjectTransform`: right, evidence not true; The name holds: guarded by the frame counter g_unk_7101d58e48 against record+0x1c (unless forced) and by +0x19...
- `0x7100862400` `CCollisionComponent_AddNamedGroup`: vague, evidence true; Every stated fact checks out: the manager singleton at g_unk_71726a4788 (built with fn_7100d46804), the call f...
- `0x7100798e98` `CCollisionMaterialCacheComponent_UpdateCachedMaterialIfChanged`: vague, evidence true; The evidence checks out: owner is at +0x30, the u32 at +0x1b8 of owner->+0x1f0 is used only while bit 0x40 of...
- `0x7100afa114` `CContinueGameButton_ShowLoadSavegamePromptIfConfirming`: vague, evidence true; The evidence checks out: the function tests bShowConfirmation at +0x2a1, calls fn_7100afa28c when it is false,...
- `0x7100da2774` `CCustomMarkersDialog_ClearRefPtrArray`: wrong, evidence true; The body is accurate: it releases each pointer up to count (+0x8) and sets count to 0 without freeing data or...
- `0x71007a9048` `CCutsceneComponent_FillFlagsTrueToRecordCount`: wrong, evidence not true; The code sets n from records->field_0x130 (the object at +0x200), resizes the byte array at +0x160 to n and se...
- `0x71007a941c` `CCutsceneComponent_InitActorInfosOnce`: right, evidence not true; The code matches the name. It returns at once when +0x20f is set and sets it at the end, so it runs once. For...
- `0x71007a9e60` `CCutsceneComponent_ReleaseRecordsUnlessEndgame`: vague, evidence true; The stated facts hold: the early return on the records' name "0112endgame", the one-time +0x215 deferral, the...
- `0x71007ade14` `CCutsceneComponent_InvokeSetTakePlayMode`: right, evidence not true; fn_71007a2fb4 registers fn_71007ade14 as the invoker of the reflected function "SetTakePlayMode" with a void r...

### Judged right, but held back: a behavioural name for a function nothing under src/ calls, with evidence that cites no string and no reflected member name

- `0x7100702564` `CAIGotoPointNavigationState_InvokeSTargetDelegate`: Checks that the reflected value at +0x120 is of STarget's class (g_unk_717270cde8 via fn_710009d50c) and reads...
- `0x710117617c` `CAnimationComponent_CreateTrackSetIfMissing`: Only when the owned object at +0x40 is null (the object whose +0xc8 map and +0xf0 list every track query of th...
- `0x7101178e74` `CAnimationComponent_FirstTrackTimelineHasInvertRotationEvent`: Takes the first track of the track set at +0x40 (field_0xc8.values[0]->field_0x70), gets its timeline via fn_7...
- `0x710117c2e4` `CAnimationComponent_ReserveResourceRefArray`: Runs only when self->capacity < capacity: allocates capacity*8 bytes through self->allocator->vf_0x40(size, 8,...
- `0x71011bb844` `CArenaManager_ReserveRefPtrArray`: When capacity (+0xC) < n, allocates n*8 bytes through allocator->vf_0x40 with flags (+0x18), moves each of cou...
- `0x710113831c` `CAttackComponent_UnlockDeferredSetAndApplyPending`: Decrements the set's counter (walk->set->lock) and returns if it is still > 0. Once it reaches zero, it remove...
- `0x71010489c4` `CBlackboard_AddSectionAndAssignGroup`: Sets section->blackboard to self, appends key and section to the parallel section arrays at +0x8 (growing them...
- `0x71010e1ef4` `CCameraComponent_TearDownSceneAndControllers`: Unregisters +0x280 from the lazily created singleton g_unk_7172729910 (fn_710119ae24); calls vf_0x38 on the fr...
- `0x71010ed5d4` `CCameraCtrl_InitTargetNameAndPose`: Stores the weak handle of the target at +0xb0 (AssignRef/GetWeakHandle) and the CStrId name at +0x20. It copie...
- `0x7100b9e1fc` `CCharClassChozoCommanderEvents_RunDestroySentenceSpheresEvent`: The file header maps units 1752/1753 to the reflected event types CCharClassChozoCommanderDestroySentenceSpher...
- `0x7100bd305c` `CCharClassSetDesiredViewDirToPlayerEvent_SetDesiredViewDirTowardsActor`: Takes the context's actor and the actor returned by fn_7100d7c990, sets the direction to +1 or -1 along x by c...
- `0x7100979144` `CCharacterMovement_AddOrExtendTimedTargetRef`: Searches the 16-byte entry list at +0x3f8 for an entry whose weak handle's target equals `target`; if found se...
- `0x7100979360` `CCharacterMovement_SwapEraseTimedRef`: Takes a CRntVector of 16-byte {UnkWeakHandle*, f32 time} entries and an iterator; if the index is below count,...
- `0x7100979b30` `CCharacterMovement_GetCurrentNavMeshCell`: Reads the nav mesh from the nav manager (g_unk_71726a4510 ->navmesh) and returns null when there is none. Once...
- `0x7100a4c780` `CColliderTriggerComponent_LoadFromFile`: Calls CTriggerComponent_LoadFromFile(self, file) first, then reads three 4-byte floats from the CRntFile with...
- `0x7100864374` `CCollisionComponent_CollectRecordsMatchingMask`: Reserves `out` to the record count at +0x48/+0x50. Walks the 0x30-byte records and skips any whose object (+0x...
- `0x7100866c74` `CCollisionComponent_ReserveKeyedEntryDictionary`: Returns early when capacity (+0x14) already holds the requested count. Otherwise it allocates new value storag...
- `0x71007a9d8c` `CCutsceneComponent_PlaceObjectAtActorPlusTakeOffset`: With the object at +0x200 present, it takes its current take's name (or CStrId::Empty()), looks up that take's...

Cost: $7.12 at the batch rate (ledger), $0.04 per landed name.

**Name the reflection family's shared pieces; third sampled read 14 of 20 (#688, 2026-11-24).**

The generated reflection family (`src/reflection/*.cpp`, 25,748 matching functions in 2,114 units) failed its
second sampled read (6 of 20) on three shared pieces: the `CClass` constructor template and its traits, the
`vf_0x0()` call in `refl_TypeOf`, and the attribute and field helper types with twelve `fn_<addr>` type getters.
This names those pieces in the shared headers and in the generators, and regenerates the family. No byte
changes: `check.py --update` passes with the same counts as before (96,829 functions in `src/`: O 96,125, m 596,
M 107, W 1), no `REGRESSION`, `DUPLICATE` or `RELOC` line, `lost_matches.py --base origin/main` reports none,
and `data/functions/` changes only in the three renamed rows.

The family's third read, mine and so not independent, is recorded in `data/family_reads.csv`: **14 of 20, still
a fail**. None of the six failures is on a piece the second read named; what they are is under "The read".

**The diff is large and almost all regenerated**: 1,195 files, of which 1,089 `src/reflection/`, 30
`include/reflected/` and 2 `src/reflection_statics/` are generator output. The hand-made part is 7 headers under
`include/base/reflection/` (2 new), 8 tool files, 36 hand-written sources and 20 drafts (member renames, one or
a few lines each), and 3 data files.

**Name 62 functions in 20 classes outside src/game from reviewed proposals (pool 2) (#692, 2026-11-24).**

Tier 2, the whole pool: real-named class directories outside `src/game/` (`src/base/`, `src/engine/` and the like), functions with status `O` only. Built with `tools/name_batch.py build-propose --pool 2 --max-tokens 4000` from `main`. Excluded: functions in `data/equivalence.csv`, functions that generated code refers to, and functions an earlier propose run had already answered.

- **Proposals** (`prop-t2`): 174 requests in 27 directories; 103 named, 71 declined.
- **Review** (`rev-t2`, a separate batch that sees only the code, the reflected members, the name and its one-line evidence): of 103, 91 right (7 of them with evidence not judged true), 11 vague, 1 wrong, 0 no verdict.
- **Applied: 62 names in 20 classes**, each through `tools/rename.py` (a rename changes no code). Held back by `apply`:
  - 22 unanchored names: a behavioural name, no caller under `src/`, evidence with no string and no reflected member name.
  - 19 rejected by the review.
- **Cost** (ledger, batch rate): proposals $1.75, review $1.30, $3.05 in all, $0.05 per landed name.

**A person's read of 15 applied names** (`random.Random(1504)`), each against its source: 15 accurate, 0 wrong or misleading. Two are generic helpers named for the unit they sit in, which is the project's convention for a free function of a class's unit: `CEvent_IsPrime` (the hash tables' prime test, in `base::global::timeline::CEvent`'s unit) and `CBlendSpaceResource_ReadReflectedValueFromFile`. This pool has no further rounds.

### Applied names

| Address | Name | Evidence (cut to 200 characters) |
|---|---|---|
| `0x7100003878` | `CAnimationBlendSkeletonTransformer_DestroyAndDelete` | fn_7100003878 runs the complete destructor body (vtable reset to g_unk_7101a19018+0x10, releases shared_ptr at +0xd0, fn_7100014e88 on members at +0x98 and +0x60, base fn_7100005ab0) then frees the ob... |
| `0x7100004578` | `CAnimationResource_ConstructResourceFormat` | Constructs, in place, a CStrId from class_name and one from extension, then a CRntVector of CStrId (step 10, default allocator, reserved to count) filled with one CStrId per entry in names. Callers pa... |
| `0x7100004698` | `CAnimationResource_ConstructResourceTypeFromFormats` | Builds a CStrId from the name argument (callers pass category strings such as "anim", "curve", "blendspace", "leveldef"). It sets up three CRntVector-layout arrays (step 10, default allocator) at 0x8,... |
| `0x7100005700` | `CAnimationResource_InitStatics` | Static initialiser of the unit: constructs the "sources"/"binaries" string ids with __cxa_atexit destructors, calls the class getter fn_710000430c, registers the class (fn_710009ec00), builds the reso... |
| `0x7100005b20` | `CAnimationSkeletonTransformer_DestroyAndDelete` | fn_7100005b20 runs the same body as the complete destructor fn_7100005ab0 (resets vtable to g_unk_7101a190e8+0x10, destroys member at 0x28 via fn_7100014e88, releases shared_ptr at 0x8) and then calls... |
| `0x7100005b9c` | `CAnimationSkeletonTransformer_SetSharedPtr` | Assigns the passed std::shared_ptr to the shared pointer at +0x8. If the new pointer is non-null, it calls the pointee's vf_0x48(0.0f) and sets the bool at +0x22. It always clears the bool at +0x21. T... |
| `0x7100016e14` | `CAsset_MoveAssign` | Assigns from other into self, field by field. It takes the word at +0x54, the flag at +0x50 and the pointer at +0x48, then clears them in other. It copy-assigns the id at +0x8, the path id at +0x10, t... |
| `0x7100017878` | `CAsset_GetResourceForIdAndPath` | Returns a counted reference (UnkAssetResRef) that is empty unless ids->id is not the empty string id (g_unk_7101d47108->empty) and ids->path is not the empty file path id (g_unk_7101d47200->empty); wh... |
| `0x7100017ba0` | `CAsset_CopyConstructRecord` | Copy-constructs a 0x80-byte record in place: fn_710001810c copies the two id-to-(id,path) maps at 0x0 and 0x28, placement-new copies the file-path-id list at 0x50 (reserve via fn_7100018450, add a ref... |
| `0x710001810c` | `CAsset_CopyConstructPathIdPairMap` | Clears keys/values/count/capacity, copies step, flags and allocator from other, reserves other->count via fn_7100018244, then copies each 0x10-byte value (a string id, ref-counted against g_unk_7101d4... |
| `0x7100018450` | `CAsset_ReserveFilePathIdVec` | When self->capacity < capacity it allocates capacity*sizeof(CFilePathStrId) through self->allocator->vf_0x40 with self->flags. It moves each of the count ids into the new array bitwise and leaves the... |
| `0x7100018558` | `CAsset_CopyAssignIdRecordMap` | When self != other it releases self's string-id keys and destroys each 0x80-byte value (fn_7100017ce8). If other->count != capacity it frees (fn_710001871c) and reserves (fn_7100017948). It copies eac... |
| `0x710001871c` | `CAsset_ShrinkIdRecordMapToCount` | If count != capacity, it allocates new value (0x80-byte records) and key arrays of count elements through allocator->vf_0x40. It moves each record into the new array and destroys the old one with fn_7... |
| `0x7100024140` | `CBaseObject_GetTypeCodeChar` | It compares the CType* argument against the type getters that callers pair with each letter: fn_710000d228 (bool) gives 'b', fn_7100014768 (s32) 'i', fn_710000abbc (f32) 'f', fn_71000246e4 (CVector3D)... |
| `0x7100006bc8` | `CBlendSpace1D_Construct` | Stores vtable &g_unk_7101a19158[2] at +0x0 (the same vtable the unit's destructor fn_7100006d50 stores), zeroes +0x8..+0x20 and +0x30/+0x38, sets the CStrId at +0x28 to the string pool's empty string,... |
| `0x710000e610` | `CBlendSpaceResource_ReserveTargets` | Returns early if the vector's capacity >= n. Otherwise it allocates n*0x18 bytes through allocator->vf_0x40(size, 8, flags), move-constructs each of the count entries into the new block and destroys t... |
| `0x710000e7a4` | `CBlendSpaceResource_PushBackTargetCopy` | It operates on a CRntVector of 0x18-byte entries, the same layout as vTargets (+0x60, CRntVector<SBlendTarget>). It grows capacity via GrownCapacity when count >= capacity and step != 0, reserves thro... |
| `0x710000ee20` | `CBlendSpaceResource_EraseBlendTargetAtIndex` | Takes a vector of 0x18-byte entries and a u32 index. If index < count, it destroys data[index], move-constructs each following entry one slot down and destroys the moved-from slot, then decrements cou... |
| `0x710000efe0` | `CBlendSpaceResource_GetTargetAtIndexGrowing` | It takes the 0x18-byte entry vector (the resource's entries at +0x60, which reflection names vTargets, CRntVector<SBlendTarget>) and an index. When field_0x14 is set and count <= index, it grows the c... |
| `0x710000f750` | `CBlendSpaceResource_ReadObjectAsStoredType` | Reads an id (kind 0) through fn_710000fbb0 into a CName-typed ref (fn_710000fd7c). If fn_710009d50c finds the object's type (obj->vf_0x0) derives from fn_710009bedc's type, it reads a second id (kind... |
| `0x710000fbb0` | `CBlendSpaceResource_ReadReflectedValueFromFile` | It dispatches on value->type and reads from a CRntFile. A CName type (fn_710000fd7c) is read via CRntFile_Read and assigned through fn_710009d7a8. A byte-buffer type (fn_710000ffd0) gets its size, the... |
| `0x71000113b0` | `CBlendSpaceResource_InitStatics` | fn_71000113b0 constructs the unit's static CStrIds "sources"/"binaries" and registers their CStrId_Destroy via fn_7100000250. It inits function records and reflection types for CRntVector<CBlendSpaceR... |
| `0x7100096b54` | `CClass_ShrinkKeyedB0ArrayToFit` | Returns early when count (+0x10) == capacity (+0x14); otherwise allocates count*0xb0 bytes for values and count*8 for keys through allocator->vf_0x40 with flags (+0x1c). It then move-constructs each 0... |
| `0x710002df80` | `CDeviceNX_BuildFullPath` | Prepends the root string at the start of the table (CRntString_Concat(root, &path)) unless CRntString_Contains finds it already in path, then if CRntString_FindChar finds '\' copies the text replacing... |
| `0x710002e168` | `CDeviceNX_CheckDirectoryExists` | Builds the full path via fn_710002df80, calls nn::fs::OpenDirectory on it, closes it with nn::fs::CloseDirectory and returns 0 on success, 1 when the result's low 22 bits are 0x202 (path not found), 4... |
| `0x710002ec40` | `CDeviceNX_IsFileMissingOrEmpty` | Calls fn_710002eb04(table, path, &info, &wanted) with an empty wanted mask. That callee sets info.exists only when nn::fs::OpenFile on the full path (fn_710002df80) succeeds and GetFileSize returns a... |
| `0x710002ecdc` | `CDeviceNX_CopyFile` | Reads the file at `path` into a new buffer with fn_710002ed98 (8-byte aligned, flags 0x16). On success it passes the buffer's data (vf_0x28) and size (vf_0x30) to fn_710002eec8 together with the `dest... |
| `0x710002ed98` | `CDeviceNX_ReadWholeFileIntoNewBuffer` | Calls fn_710002df80 to build the full path, nn::fs::OpenFile (mode 1), nn::fs::GetFileSize, then allocates a 0x28-byte buffer through fn_71000839a0/fn_71000810cc with the caller's allocator, align and... |
| `0x710002f210` | `CDeviceNX_DeleteFileAndCommit` | Counts a use on the handle's file (+0x44), builds the full path from its path at +0x10 via fn_710002df80, calls nn::fs::DeleteFile on it, and calls nn::fs::CommitSaveData("savedata") when the delete s... |
| `0x7100099468` | `CEnumType_Destroy` | Sets the vtable to unk_7101a1b3a0+0x10, frees the 16-byte name-id/value array at +0xf0 (m_values, the enumerator list CEnumType's lookups search), then calls the base destructor fn_710009cc04. Static... |
| `0x7100099550` | `CEnumType_DestroyAndDelete` | Sets the vtable to unk_7101a1b3a0+0x10, frees the array at +0xf0 (16-byte entries with a string id first, the same layout as CEnumType's m_values enumerator list), calls the base CType destructor fn_7... |
| `0x7100099724` | `CEnumType_TryGetValueByNameId` | Walks the 0x10-byte entries of m_values at +0xf0 (data, count), compares each entry's CStrId name.data to the given CStrId's data, and on a match writes the entry's s32 value to *out and returns true.... |
| `0x710009976c` | `CEnumType_GetValueByNameIdOrMinusOne` | Walks the enumerator list at +0xf0 (m_values.data/count, 0x10-byte entries of a CStrId name and an s32 value), compares each entry's name.data with the given CStrId's data, and returns the matching va... |
| `0x71000999cc` | `CEnumType_GetNameOfValue` | Walks the enumerator list at +0xf0 (m_values, 0x10-byte entries of a CStrId name and s32 value), returns the name of the first entry whose value equals the argument, else CStrId::Empty(); callers fn_7... |
| `0x7100066930` | `CEvent_GetNextPrimeAtOrAbove` | n += ~n & 1 makes an even n odd, then loops n += 2 until fn_71000669a0 (trial-division primality test) returns true, and returns n. Hash-table constructors (UnkPrimeTable_2b2330, UnkPrimeHashTable_b42... |
| `0x71000669a0` | `CEvent_IsPrime` | Returns true for 2 and 3, false for 1 and for even n past 2, true for odd n < 9, otherwise trial-divides by odd d while d*d <= n and returns false on n % d == 0. fn_7100066930 loops n += 2 until it re... |
| `0x7100067848` | `CEvent_ReadNewFromFile` | Reads an 8-byte type id via CRntFile_Read, resolves it in the type registry g_unk_7101d4c8d0 (fn_71000a5118), checks it derives from CEvent's class (fn_710009d50c against CEvent::refl_GetClass's stati... |
| `0x71000866dc` | `CFileCacheDevice_EraseCacheSetNodeAtIterator` | Checks the iterator's version against set+0x48 (else resets it to bucket -1), takes the bucket head via fn_7100086810, unlinks the node (next link at node+0x10) from the head or from it->prev, advance... |
| `0x7100086d7c` | `CFileCacheDevice_Destroy` | Sets the vtable to unk_7101a1aeb0+0x10, clears and destroys the member at +0xb0 (fn_7100085d8c, fn_7100085d68), destroys the member at +0x18 (fn_71000853b8) and releases the string id at +0x8. It does... |
| `0x7100086e1c` | `CFileCacheDevice_DestroyAndDelete` | Sets the vtable to unk_7101a1aeb0+0x10, clears and destroys the member at +0xb0 (fn_7100085d8c, fn_7100085d68), destroys the 0x98-byte member at +0x18 (fn_71000853b8), drops the string id at +8 throug... |
| `0x7100087124` | `CFileCacheDevice_LoadToc` | Opens the given path through the wrapped device at +0x10 (vtable slot 0x40, flags 3). On status 0 it hands the handle to fn_7100085688 together with the member at +0x18, then releases the handle. Any... |
| `0x7100089c1c` | `CPackManagerDevice_LoadPackSetsFile` | The function calls packs->device->vf_0x40(path, &file, 1, nullptr, 0, 3) on self->packs (+0x18 device) to open `path`. On status 0 it passes the opened file to fn_710008badc(self->base_0x8, file). Any... |
| `0x7100089ef4` | `CPackManagerDevice_UnmountPackSetPacks` | It builds a path list and fills it through fn_710008c3bc(self->base_0x8, path, &list). If that call succeeds, it calls fn_710008ad4c(self->packs, n->id, false) for every listed path, which the unit do... |
| `0x71000e9198` | `CRes_GetKindFromPathExtension` | Tests whether the path contains "_lookup.bctex" (returns 0x43), ".bctex" (0x14), ".bcmdl" (0x1e), ".bcptl" (0x1a), ".bcwav" or ".ogg " (0xb), and otherwise returns the `fallback` argument. Its only ca... |
| `0x71001082a8` | `CSoundSystem_SetGroupsMuted` | Sets (on) or clears (off) each of the 8 bits given in *mask in the group mask at +0x400918, then forwards on and the mask to the member at +0x8 (fn_71000fd0cc). Its caller is the Lua binding SetSFXMut... |
| `0x7100108620` | `CSoundSystem_PlayOrRestartSound` | Returns an invalid handle for an empty path (g_unk_7101d47200->empty) or when the group's flag at +0x400910 is off. Otherwise, holding the mutex at +0x400920, it finds the sound already playing for th... |
| `0x71000f86c0` | `CSoundSystemATK_CreateBlockPool0x128` | The body is a single call to UnkBlockArrayPoolCreate<0x128>(list, count, flags, allocator), which builds a block array pool with 0x128-byte blocks over the given sub-allocator. Its only caller, fn_710... |
| `0x71000fbaf8` | `CSoundSystemATK_PushCommandToSecondQueue` | Locks the mutex at +0x400548 and sleeps 1 ms while used bytes (+0x51c) + 4 + g_unk_7101647aa8[command] would reach 0x100000. It then writes the command word followed by the payload (size from that tab... |
| `0x710008c85c` | `CThreadSafeDevice_ClearChainedSetAndFlag` | Runs base::refl_ChainedSetClear (nodes linked at 0x18, trivially destroyed keys) on the set at self+8, writes false to the bool at self+0, then calls fn_710008c9d8(self+8); its one caller (UnkTU65 Des... |
| `0x710008d99c` | `CThreadSafeDevice_SplitDeviceFromPath` | strchr(Chars(*path), ':') on the CFilePathStrId; the text before the colon (CRntString_AssignPrefix of length colon-text) becomes a CStrId via CStrId_ConstructFromRntString into *id; CFilePathStrId(co... |
| `0x71001358e0` | `CTunable_ReserveIdToListMap` | Only when self->capacity < capacity, allocates new value and key arrays through allocator->vf_0x40 (capacity*sizeof each, align 8, self->flags). It move-constructs each UnkOwnedList and CStrId key int... |
| `0x71001392b0` | `CTunable_InitStatics` | Constructs the unit's static CStrIds "sources" and "binaries" and registers their destructors via fn_7100000250, calls the CTunable class getter fn_7100135a94, and registers the reflection types for C... |
| `0x7100074b38` | `CTunableRumbleManager_AllocateEffect` | Returns null when the free count (+0x21e0) is zero. Otherwise it decrements that count and takes a block from the pool at +0x2190 (fn_7100083804). If a block is returned, it builds it with fn_7100071d... |
| `0x7100075020` | `CTunableRumbleManager_SetChannelsPaused` | Sets (flag true) or clears (flag false) the given bits in the channel mask at +0x2204, then for every effect in the list at +0x2158 whose channel (+0x54) bit is in the bits calls fn_71000723cc(effect,... |
| `0x710009d020` | `CType_AppendParentType` | Pushes self->m_parent onto the CRntVector<const CType*> `out` (PushBack) only when m_parent is non-null; CCollectionType's fn_7100098944 calls it first and then pushes its m_key and m_element types on... |
| `0x710009d110` | `CType_ComputeBaseHash` | It opens a UnkScopedHashStream(0x16), puts tag 0x14, then three values: sName (+0x8) ->field_0x30, the same field of the name at +0x8 of the object at +0x78 (or -1 when that is null), and fn_7100093bb... |
| `0x710009d5d4` | `CType_AreValuesEqual` | Takes each ref's dynamic type through the type getter at CType+0x68 and requires both to be `type`, then returns the type's comparison function at CType+0x58 (a->ptr, b->ptr) when set, else a->ptr ==... |
| `0x710009d760` | `CType_ObjectIsKindOf` | Gets the object's class through vtable slot 0 (obj->vf_0x0()), then walks the parent chain via m_parent and returns true on a match with `type`, false once the chain ends. It does not null-check the f... |
| `0x710009d960` | `CType_AssignOrConvertValue` | Returns false unless src->type == type. If dst->type == type it calls the type's function at +0x48 as (dst->ptr, src->ptr). Otherwise it takes the key from dst->type's sName (0x8) via Key() and looks... |
| `0x710009dba0` | `CType_AddConversion` | Appends `value` under the 8-byte `key` to the keyed array at +0xb8 (values +0xb8, keys +0xc0, count +0xc8). It grows both arrays by the step at +0xd0 when count == capacity. fn_710009d960 and fn_71000... |
| `0x710009ddd4` | `CType_GetAttributeValue` | Looks up `key` among the keys of the type's attribute container at CType+0x80 and returns a copy of the stored UnkReflValue (built via fn_71000a18d4 from the entry's type and value); when the containe... |
| `0x710009ea3c` | `CType_AddAssetHashAttribute` | Takes the type's own hash (vtable slot 0x38, cached at +0x24) and XORs in the cached hash of every type gathered recursively by fn_710009d1ec(type, &refs, true). It then adds the result to the type's... |

### Rejected (placeholder kept)

- `0x7100004b94` `CAnimationResource_DestroyResourceType`: right, evidence not true; fn_7100004b94 destroys, in reverse order, the 0x80-byte object that fn_7100004698 constructs: the id vectors at 0x58 and 0x30, the 0x38-byte format vector at 0x8 (each element dest...
- `0x7100004f50` `CAnimationResource_GetMatrixOrIdentity`: vague, evidence true; The evidence checks out: the function tests the track pointer at +0x68 (set by fn_7100004db0 to the section keyed 0x6c164c71ad4ccaf4), scales t0 and t1 by the f32 at +0xc of the he...
- `0x71000967ec` `CClass_Finalize`: vague, evidence not true; The function calls fn_710009ce10, then fn_7100096884 only when m_parent is set, then the hooks at +0x70 and +0xe0. It shrinks m_array_0xe8 (fn_7100096b54 sets capacity = count) and...
- `0x7100098ae8` `CCollectionType_ComputeHash`: vague, evidence true; The code does what the evidence says: it opens an UnkScopedHashStream(0x16), Puts fn_710009d110(self), node_0xf0->inner_0x8->field_0x30 and field_0xe0, and returns Finish(). But th...
- `0x710002ddc0` `CDeviceNX_Destroy`: wrong, evidence not true; The code sets vtable unk_7101a19fc0+0x10 and destroys a CRntString at 0x10 and a string id at 8, but nothing ties that vtable to CDeviceNX; the file's own comment calls it 'a refle...
- `0x710027daa4` `CNavMesh_InvokeDeferredCallbacksByFlag`: right, evidence not true; The code does select the set at +0x190 when `first` is true and +0x210 otherwise, then passes `arg` through base::refl_DeferredInvokePtr<UnkClone_fn_7100280c9c>, so the name is acc...
- `0x710014bb58` `CSkeletalAnimTree_SetKeyFlag`: vague, evidence not true; The code does match the stated mechanics. It finds the key in the map at +0xa8, erases it through fn_710014bca8 when set is true, and otherwise adds a node with flag=false, linked...
- `0x710014bf68` `CSkeletalAnimTree_EvaluateIntoMatrixBufferAt8`: vague, evidence true; With Shift=8 every stated offset matches: holder at +0x70 to skeleton at +0x80, busy at +0x68, roots at +0x18 through slot 0x38, children at +0xf0 through slot 0x10 when weight (+0...
- `0x710014c0b8` `CSkeletalAnimTree_EvaluateToMatrixBuffer`: vague, evidence true; The evidence matches the Shift=0 copy: out->end reset at +0x30, fn_71000155cc fed each 0x98-byte bone's +0x8 from holder(+0x68)->skeleton(+0x80), busy +0x60 around roots[0] slot 0x...
- `0x71000139c0` `CSkeletalAnimation_Destroy`: right, evidence not true; The code sets the vtable to unk_7101a19380+0x10, decrements ref_count of the object at +0x8 and calls fn_710001737c at zero, and never frees self, while its sibling fn_71000139f0 a...
- `0x71000139f0` `CSkeletalAnimation_DestroyAndDelete`: right, evidence not true; The code matches the fixed deleting-destructor role: it runs the same inline Destroy as fn_71000139c0 (stores unk_7101a19380+0x10, decrements ref_count of the object at +0x8 and ca...
- `0x7100014174` `CSkeletalAnimation_CloneCallable`: right, evidence not true; The code does what the evidence says: fn_7100014174 allocates a 0x10-byte object with operator new, sets its vtable to g_unk_7101a19410+0x10, copies self's one captured word at +0x...
- `0x7100107bac` `CSoundSystem_UpdateAndSyncGroupFlagsFromGlobal`: vague, evidence true; The code does what the evidence says: it calls fn_71000fa028(member at +0x8, dt), then for groups 0,6,1-5,7 copies g_unk_7108b6c5f0.flags[i] into flags[i] at +0x400910, and for a f...
- `0x71000f8680` `CSoundSystemATK_AllocateFromAtkHeapWithHook`: vague, evidence not true; The code does store fn_71000813e4(&self->allocator, size, align, flags) at +0x48, call the +0x50 hook with (+0x58, self) when set, and return +0x48. But the claim that this struct...
- `0x7100103974` `CSoundSystemATK_AtkHeapAllocateViaSubAllocator`: vague, evidence true; The stated facts all hold: the heap is recovered as self - 8, fn_71000813e4(self, size, align, flags) is stored at +0x48, the hook at +0x50 is called with hook_arg (+0x58) and the...
- `0x71000741d4` `CTunableRumbleManager_EraseFileMapEntryByPath`: vague, evidence true; The code does hash the key's words at +0x30 and +0x34 modulo bucket_count, walk the chain, and unlink the node from its bucket, the head/tail list (+0x40/+0x38) and its prev/next l...
- `0x7100074354` `CTunableRumbleManager_StartRumbleFromParams`: right, evidence not true; The name fits: the function returns the null handle unless the manager is enabled and has a free effect. It loads the rumble file named by the params, builds an effect from a copy...
- `0x7100074c60` `CTunableRumbleManager_BuildRumbleParamsAndPlay`: vague, evidence true; The offsets are right: path +0x20, offset +0x28, kind +0x0 or +0x8 when it is 0x7fffffff through fn_7100071680, floats +0x38..+0x50 with +0x48*0.5+0.5, flags +0x6c/+0x6d, then fn_7...
- `0x710009d1ec` `CType_CollectReferencedTypesRecursive`: right, evidence not true; fn_710009d1ec calls vtable slot 0x30 to fill a local vector, appends each listed type to `out` only if not already present, and recurses with the same `out` and `flag`; its one cal...

### Judged right, but held back: a behavioural name for a function nothing under src/ calls, with evidence that cites no string and no reflected member name

- `0x7100004db0` `CAnimationResource_LoadObjectFromRegistry`: Creates the registry g_unk_7101d4b5a0 on first use (fn_71000839a0(0x70,0x3f) + fn_7100087388), builds a key from the path at +0x8 (fn_710001ab24) and calls the...
- `0x7100007638` `CBlendSpace1D_GetBlendedInputPose`: Calls fn_7100006e98(self, 0), then for inputs[0] and inputs[1] at +0x8, keeps only those with weight > 0 and a non-null track. Each kept input fills the out pos...
- `0x7100009114` `CBlendSpace1D_SharedFnCtrl2_OnZeroShared`: It uses the control-block vtable g_unk_7101a19268, the same one fn_7100008ea4 installs when it builds a shared_ptr<UnkSharedFnPointee2> from a unique_ptr with a...
- `0x7100097250` `CClass_ComputePersistentFieldsHash`: Opens a UnkScopedHashStream(0x16), puts fn_710009d110(self) (the type's own hash), then walks the 0xb0-byte field records at +0xe8 (count at +0xf8). For each fi...
- `0x71000979a0` `CClass_FindFunctionNamedByFieldAttribute`: Looks up `key` in the attribute set of `field` (CVariable::attrs); if the value's type matches fn_7100009658's type via fn_710009d50c, reads it as a CStrId. It...
- `0x7100098944` `CCollectionType_CollectReferencedTypes`: Calls the base CType collector fn_710009d020(self, out, flag) first, then PushBacks self->m_key and self->m_element (both const CType*) onto the out CRntVector<...
- `0x710002e0f8` `CDeviceNX_CheckDirectoryExists`: Increments the use count at +0x2c+0x18 (+0x44) of *handle, builds a CRntString from the path at +0x10 and returns fn_710002e168(self+0x10, &str). That callee ca...
- `0x710002f0dc` `CDeviceNX_ReadFileIntoNewBuffer`: Returns 1 at once when the byte flag at +0x41 is set. Otherwise it increments the use count of the *handle entry (+0x44), builds a CRntString from the entry's p...
- `0x7100099890` `CEnumType_TryGetValueByNameString`: Builds a CStrId from the const char* name and walks the enumerator list self->m_values at +0xf0, whose 0x10-byte entries hold a name id and an s32 value. On the...
- `0x710009996c` `CEnumType_StoreValueOfNameIdOrMinusOne`: It walks the 0x10-byte entries of the list at +0xf0 (self->m_values, count entries), compares each entry's name id (CStrId.data) with *name, and writes the matc...
- `0x7100067460` `CEvent_WideStringContains`: Returns false when the char32_t data pointer at +0x8 of self is null; otherwise returns whether char32_strstr(self->data, str) is non-null, i.e. whether the wid...
- `0x71000862c4` `CFileCacheDevice_InsertNewEntryForKey`: Allocates a 0x20-byte entry (fn_71000839a0(0x20,3)), sets vtable g_unk_7101a1ae78+0x10, owner, loaded=0 and flag=1 if flags&1. It allocates a 0x18 node through...
- `0x710009a430` `CFlagsetType_ReadFieldBitsFromFile`: Switches on the type's size at +0x18: for 4 it calls CRntFile_Read(file, &bits, 4, 1), for 8 CRntFile_Read(file, &bits, 8, 1). It then passes {type from fn_7100...
- `0x71000e8fa8` `CRes_LoadFromRegistry`: Sets +0x60 to the kind from fn_71000e9198 (the path's extension: .bctex/.bcmdl/.bcptl/.bcwav/.ogg, else request+0x10), and forces it to 12 when the request's ki...
- `0x7100103900` `CSoundSystemATK_InitHeapOverRange`: Calls fn_7100081330(&allocator, begin, end, name, arg) to set up the sub-allocator over [begin, end) and fn_710120b198(heap at +0x38, begin, end - begin) over t...
- `0x710008dd5c` `CThreadSafeDevice_JoinDeviceAndPath`: If the device CStrId at +0x0 is the pool's empty id it returns a copy of the CFilePathStrId at +0x8. Otherwise it builds a CRntString from the device text, call...
- `0x710008e374` `CThreadSafeDevice_SplitPathIntoDirNameExt`: Calls CRntString_FindChar(path, ':') and CRntString_FindLastChar(path, '/') and (path, '.'). It assigns the text from after the colon through the last slash to...
- `0x7100133054` `CTunable_MoveAssignIdsAndString`: Calls CStrId::ReleaseAndTake for the three string ids at +0x0, +0x8 and +0x10 (taken from other), then CRntString_Assign(&self->+0x18, &other->+0x18), and retur...
- `0x71001336f0` `CTunable_GetKeyedArrayEndIterator`: Returns an iterator built from keys(+8) + count(+0x10) and values(+0) + count, i.e. both pointers one past the last element (values 0x28 bytes, keys 8 bytes), w...
- `0x7100133a94` `CTunable_FindOrAddOwnedListById`: Calls self->Find(*key) and returns the hit unless it is End(); otherwise grows via fn_71001358e0 (reserve) when count == capacity, copy-constructs the CStrId ke...
- `0x7100133e28` `CTunable_ConstructEntry`: Sets three string ids at +0x0/+0x8/+0x10 to the pool's empty string (calling UnkEnsureStringPool when g_unk_7101d47108 is null). Calls CRntString_InitWithAlloca...
- `0x710009e1b0` `CType_DispatchValueToVisitorByKind`: Switches on ref->type->m_kind hash ids and calls one interface slot per kind with ref->ptr (vf_0x10..vf_0xc0); for the five string kinds (PrimitiveType<TRntStri...

Cost: $3.05 at the batch rate (ledger), $0.05 per landed name.

**Name 118 functions in unnamed units from reviewed proposals (pool 3, round 1) (#690, 2026-11-24).**

Tier 3, round 1 of the wider naming pool: unit directories with no class name (`Unk...` directories and the address-named `src/game_*` folders), functions with status `O` only. Built with `tools/name_batch.py build-propose --pool 3 --limit 350 --max-tokens 4000` from `main`. A name here has no class prefix and must describe the function on its own. Excluded: functions in `data/equivalence.csv`, functions that generated code refers to, functions an earlier propose run had already answered, and the five addresses PR #685 reverted.

- **Proposals** (`prop-t3a`): 345 requests in 40 unit directories; 190 named, 155 declined.
- **Review** (`rev-t3a`, a separate batch that sees only the code, the name and its one-line evidence): of 190, 179 right (14 of them with evidence not judged true), 9 vague, 2 wrong, 0 no verdict.
- **Applied: 118 names**, each through `tools/rename.py` (a rename changes no code). Held back by `apply`:
  - 44 unanchored names: a behavioural name, no caller under `src/`, evidence with no string and no reflected member name. The rule bites hardest in this tier, as expected.
  - 3 that `rename.py` refused:
    - `AssignStrIdFromRntString` and `FreeKeyedStrIdArrays` already name another address (identical copies). A name must be unique.
    - `0x71011bc0b0` is spelled in a string literal.
  - 25 rejected by the review.
- **The tier's survival test** (stop if fewer than a quarter of proposals survive review): 118 applied of 190 named (62%), or of 345 asked (34%). Passed.
- **Cost** (ledger, batch rate): proposals $4.75, review $3.11, $7.86 in all, $0.07 per landed name.

**A person's read of 15 applied names** (`random.Random(1503)`), each against its source: 15 accurate, 0 wrong or misleading. One is generic: `ResolveHandleToPoolSlot` is accurate but would fit other pools. The tier continues.

### Applied names

| Address | Name | Evidence (cut to 200 characters) |
|---|---|---|
| `0x7100015570` | `GetNextKeyedTableKeyAndEntry` | Sets *key=-1 and *entry=nullptr, then returns false if cursor (+0x30) equals entries (+0x8) + count (+0x18). Otherwise it writes keys[cursor-entries] (keys +0x10) to *key and the cursor to *entry, adv... |
| `0x710001ab24` | `MakePathPairFromRegistryCallback` | Looks the argument up in the global registry g_unk_7101d4bbc0 via fn_7100020320. If an entry is found, it returns entry->make(entry->context, key), the callback at +0x40 with its context at +0x38. Oth... |
| `0x710001e4e8` | `ReserveStrIdPairVectorCapacity` | When self->capacity (+0xc) is below the requested capacity, it allocates capacity*0x10 bytes (alignment 8, self->flags) through self->allocator->vf_0x40. It moves each of the count (+0x8) pairs of poo... |
| `0x71000231f4` | `ReserveCountedRefVector` | If capacity is below the requested count, it allocates (u64)capacity*sizeof(UnkCountedRef_b53) via allocator->vf_0x40(size, 8, flags). Each of the count old elements is move-constructed into the new b... |
| `0x710002572c` | `DetachTreeNodeFromParentAndChildren` | If parent (+0x0) is set, it unlinks the node from the prev/next sibling list (+0x10/+0x18) or sets parent->first (+0x8) to next, decrements parent->count (+0xc8) when slot (+0xc4) < 0, and clears pare... |
| `0x7100027418` | `CopyAssignAssetLink` | If self != other, it copies `other` into a temporary (fn_7100027464), moves the temporary into self (fn_7100027118), releases the temporary (fn_7100026f70) and returns self. fn_71000275b0 registers it... |
| `0x7100030770` | `AddVec4ClampedNonNegative` | Returns a new UnkV4_b47 whose x, y, z and w are a->x+b->x, a->y+b->y, a->z+b->z and a->w+b->w, each clamped to 0 when <= 0; four callers (CAbilityOpticCamouflage, CAbilityShinespark, CAbilitySpeedBoos... |
| `0x710003088c` | `LerpColor4FClampedNonNegative` | Component-wise Lerp of four floats from `from` to `to` by t (returns `to` when t >= 1, `from` when t < 0, else (1-t)*a + t*b), then each result component is clamped below at 0. Callers pass base::colo... |
| `0x7100069a04` | `MakeEntryRangeFromPositionToTableEnd` | Returns a {first, count} pair of (from, (self->entries@0x0 + self->count@0x10) - from), the span from the given entry to the end of the table's 8-byte entry array. Its caller fn_7100068bec iterates th... |
| `0x7100069a20` | `GetParallelFloatValueForKeyEntry` | Computes index = (key - self->keys at +0x0) as u32 and returns self->values[index] from the float array at +0x8; its only caller fn_71000686b8 passes the cursor's pos - 1 to read the value of the key... |
| `0x7100071dac` | `ConstructTunableRumbleEntry` | Placement-constructs the 0xa4-byte object: clears fields 0x0-0x38, 0x60, 0x68 and 0x98-0xa0, sets the default file-path id (g_unk_7101d470e8) at +0x40, the zero vector at +0x48, count 0x7fffffff at +0... |
| `0x7100076850` | `SmoothStepCubic` | Returns t*3*t + t*-2*t*t, i.e. the cubic 3t^2 - 2t^3 of its single float argument with no clamping; callers pass a normalised progress (elapsed/duration in fn_7100a68874, path parameter t in fn_710091... |
| `0x7100076dc4` | `CopyMatrixWithoutTranslation` | Returns a copy of a 4x4 matrix (16 words) with words 3, 7 and 11 (fourth column of the first three rows) set to 0 and the last row (12..15) kept. In this unit's convention (fn_7100079a9c's ortho matri... |
| `0x7100079a9c` | `MakeOrthoProjectionMatrixZeroToOne` | Starts from the identity, then sets m[0]=2/(right-left), m[5]=2/(top-bottom), m[10]=1/(near-far), m[3]=(l+r)/(l-r), m[7]=(b+t)/(b-t), m[11]=near/(near-far). That is an orthographic projection with tra... |
| `0x710007b4b0` | `RoundVector3ComponentsHalfAwayFromZero` | Writes back each of x, y, z (+0x0, +0x4, +0x8) of a 3-float vector as floorf(v+0.5) when v >= 0 and ceilf(v-0.5) otherwise; CDropterDiveAttack caller applies it to a position CVector3D before computin... |
| `0x71000a20f4` | `ConvertReflValueToType` | Takes a UnkReflValue (self) and a target CType* (to), reads self->type, builds an UnkTypedRef from the value via fn_71000a1710, and returns the UnkReflValue produced by fn_710009da40(type, &ref, to).... |
| `0x71000002f0` | `RunDsoAtExitHandlersInRange` | Walks the atexit table g_unk_7101d46060 backwards from min(last, capacity) down to first; for each entry whose dso (+0x10) equals the dso argument it calls field_0x0(field_0x8). It then recurses over... |
| `0x7100012b60` | `EvaluateAnimTrackMatrixAtTime` | Evaluates nine channels of the track at time t. For each channel it calls g_unk_7101a19088[(flags@+0x8 >> index) & 1] with the channel data at +0xc and the channel index. It groups the results into th... |
| `0x710001e62c` | `TruncateStrIdPathPairVector` | Takes a CRntVector<UnkStrIdPathPair>* and a u32 count, runs ~UnkStrIdPathPair() on data[i] for i from count up to self->count, then stores count into self->count. Its caller fn_710001e744 (the pair-ar... |
| `0x710001ef24` | `AssignAssetIdFromString` | The static initialiser fn_710001f460 registers it with InitConverterFrom for the type it named "base::core::AssetID" (&g_unk_7101d4dad8), converting from refl_TypeOf<fn_7100007f84>. The body casts the... |
| `0x710001f460` | `InitAssetNameAndAssetIdStatics` | This is the unit's static initialiser. It constructs the "sources" and "binaries" CStrIds and registers CStrId_Destroy for each through fn_7100000250. It calls InitClass for "base::core::AssetName", "... |
| `0x710002038c` | `MakeResourceFromRegistryFactory` | Searches the registry's flat map at +0x8 (keys at +0x10, count at +0x18, 0x48-byte values) for ids->id.data. If an entry is found and its factory at +0x8 is non-null, it returns that factory's vtable... |
| `0x7100025a98` | `ResetXformToIdentity` | Zeroes the 16-float matrix r->m and sets its diagonal m[0][0], m[1][1], m[2][2] and m[3][3] to 1.0. It copies angle from g_unk_7101647790 and scale from g_unk_71016477a8; the unit includes the UnkZero... |
| `0x71000269c4` | `SetStrIdPathResourceFromResource` | Reference-counted swap of self->resource: increments the new resource's ref_count and decrements the old one's, calling fn_710001737c when it reaches 0. It then copies the resource's CStrId at +8 and... |
| `0x71000272cc` | `AssignAssetLinkFromPathText` | Skips self-assignment; builds a temporary UnkStrIdPathResource from the path text via UnkPathIdsFromText and fn_71000267f8; copy-assigns it into self with fn_7100027118 (copies id/path, swaps the ref-... |
| `0x710002f588` | `ConstructIdListCopyingNodesAndMovingCallbacks` | Sets vtable to &g_unk_7101a1a090[2], zeroes count/head/tail and takes the source's allocator (+0x20) and tag. For each source node it allocates via allocator->vf_0x40(sizeof node, 8, tag), placement-c... |
| `0x710003017c` | `MoveConstructFloatCallbackSet` | Placement-constructs three CRntVectors (items, pending_add, pending_remove, flags 0xf) in self and copies other->locked. For each callback in other->items it sets cb->field_0x0 = self and calls self->... |
| `0x7100071b80` | `InitRumbleReflectionStatics` | Constructs the CStrIds "sources" and "binaries" in g_unk_7101d586b0 and registers their destructors via fn_7100000250. It registers the enum "base::input::ERumbleType" (InitEnum, InitEnumConverters on... |
| `0x71000772fc` | `MatrixToQuaternion` | Computes the trace m[0]+m[5]+m[10] and, by the trace > 0 test or the largest diagonal element, picks one of four branches with s = 2*sqrtf(...), q.* = s*0.25f and the off-diagonal differences and sums... |
| `0x7100078df0` | `MakeZRotationMatrix` | Zeroes the 4x4 matrix `out`, then writes cos(angle) to m[0] and m[5], -sin(angle) to m[1], sin(angle) to m[4], and 1.0 to m[10] and m[15]. This is the standard rotation about the z axis. The caller Bu... |
| `0x710007c9e8` | `ReadRntFileLine` | Zeroes `size` bytes of buffer, then copies bytes from file->data starting at file->position until n reaches size, the end of file->size, or a '\n'. A '\r' is stored as '\n' and the byte after it is sk... |
| `0x7100080cb8` | `AdvanceFrameTimer` | Sets inverse(+0x44)=1/divisor(+0x40) and last(+0x10)=current(+0x18). While limit_ms(+0x38)>=0 it busy-loops on nn::os::GetSystemTick converted to microseconds, storing current and elapsed(+0x20) until... |
| `0x71000878f0` | `AppendRegistryPathsListedBelowPath` | Looks up the handler stored under key->id in the registry's chained hash map (hash % capacity, walks node->next, compares node->key); calls fn_7100087b0c(self, handler, &key->path, flags, &found), whi... |
| `0x7100087b0c` | `ListRegistryHandlerPathsAtDepth` | At depth 0 it calls handler->vf_0x80(path, 0, true, 0, out) to fill `out` directly. Otherwise it fills a local UnkFilePathList_b0248 `children` through the same vf_0x80 call and recurses into each chi... |
| `0x710008c2cc` | `ClearStringKeyedListMapNodes` | Walks the node chain from head (+0x40) via next (+0x30). For each node it frees the list storage (+0x8) through the node allocator's vf_0x48, zeroing count (+0x10) and capacity (+0x14). It drops the s... |
| `0x7100093bb8` | `HashFlaggedAttributeKeysAndValues` | Opens an UnkScopedHashStream(0x16) and walks attrs->ids/values for attrs->count. For each key it looks up an entry in registry g_unk_7101d4c8d0 via refl_KeyedFind, and skips the key unless that entry... |
| `0x7100014c70` | `RegisterEBlendFunctionEnum` | Builds the enum info object named by the string "base::animation::EBlendFunction" (fn_71000145e8 with fn_710001449c), registers its destructor fn_7100099468 with atexit (fn_7100000250), adds it to the... |
| `0x71000155cc` | `TryAppendMatrix44ToFixedArray` | Compares end (+0x30) with begin (+0x8) + capacity (+0x18) in 64-byte elements and returns 0 when equal; otherwise copies 16 words of the element to *end, advances end by one and returns 1. Its only sh... |
| `0x71000275b0` | `InitCAssetLinkStatics` | Builds the "sources" and "binaries" CStrId globals and registers CStrId_Destroy for them with atexit (fn_7100000250). It then registers the class "base::core::CAssetLink" via InitClass(g_unk_7101d4ec5... |
| `0x71000296e0` | `RegisterBaseCurvesEnumTypes` | It builds enum info objects named by the strings "base::curves::EKeysType", "base::curves::ETimeType" and "base::curves::EInterpMode" (fn_7100028d58, fn_7100029084, fn_71000293b0). For each it registe... |
| `0x710002d840` | `RegisterEEditorModeDataFlowEnum` | Builds the enum info object named by the string "gameeditor::EEditorModeDataFlow" (fn_710002d62c with init fn_710002d420), registers its destructor fn_7100099468 with atexit (fn_7100000250), adds it t... |
| `0x7100066500` | `CLut_InitStatics` | Constructs the "sources" and "binaries" CStrId globals in g_unk_7101d57990 and registers CStrId_Destroy for each through fn_7100000250. It builds the class registrar g_unk_7101d57850 named "base::glob... |
| `0x710006a210` | `RegisterEEventPropsAndTEventPropsFlagsTypes` | Builds the enum info objects for "EEventProps" (fn_7100069e20) and "TEventPropsFlags" (fn_7100069fa0). It registers their destructors with atexit (fn_7100000250 with fn_7100099468 / fn_710009a368) and... |
| `0x710006ab40` | `InitStatics_TimelineLayerEnums` | Builds the enum info objects named by the strings "base::global::timeline::ELayer" (fn_710006a754) and "base::global::timeline::TLayers" (fn_710006a8d4). For each it registers the destructor with atex... |
| `0x7100077c04` | `TransformDirectionByMatrix3x3` | Returns r with r.x = v·(m[0],m[1],m[2]), r.y = v·(m[4],m[5],m[6]), r.z = v·(m[8],m[9],m[10]): the vector through the upper-left 3x3 block of a 4x4 matrix, with no translation (m[3], m[7], m[11]) and n... |
| `0x7100078170` | `TransformPointByMatrixWithPerspectiveDivide` | Computes, for each of the four rows of the 4x4 matrix m->m, the dot product of the row's first three elements with (v->x, v->y, v->z) plus the row's [3] element (the translation column). It then divid... |
| `0x7100078cd8` | `BuildTranslationMatrixFromVec3` | Reads t.x, t.y, t.z, zero-initialises a 4x4 matrix, sets the diagonal m[0], m[5], m[10], m[15] to 1.0 and puts x, y, z in m[3], m[7], m[11], then returns it. It is the vector-argument twin of fn_71000... |
| `0x7100078d8c` | `MakeRotationMatrixZ` | Computes sinf(angle) and cosf(angle) and returns a zeroed UnkMatrix44 with m[10] = m[15] = 1, m[0] = cos, m[1] = -sin, m[4] = sin, m[5] = cos. This is the 4x4 identity with a z-axis rotation in the up... |
| `0x7100079a04` | `MakePerspectiveFovMatrix` | Takes (fov, aspect, near_z, far_z): f = 1/tanf(fov*0.5); writes m[0][0]=f/aspect, m[1][1]=f, m[2][2]=far/(far-near), m[2][3]=-1, m[3][2]=near*far/(far-near), m[3][3]=0, all else zero. Its caller fn_71... |
| `0x710007a220` | `WrapAngles3ToPi` | For each of x, y, z it subtracts floor(v / 6.2831855) * 6.2831855, then adds -2pi when the remainder exceeds 3.141592653589793, and returns the new UnkVec3f. fn_7100079b18 applies it to both angle sol... |
| `0x710007a2c0` | `RotateVec2ByAngle` | Takes a 2D vector v and an angle, computes sinf/cosf of the angle and returns (c*v.x - s*v.y, s*v.x + c*v.y), the vector rotated in the plane. fn_71011f61bc and Transform_b53 call it with state->angle... |
| `0x710007a390` | `RotateVec3AboutZ` | Computes x' = cos(angle)*x - sin(angle)*y and y' = sin(angle)*x + cos(angle)*y via sinf/cosf, and copies v.z through unchanged. Its caller fn_71005f31e4 passes UnkVec3f(1,0,0) and an angle converted f... |
| `0x710007a400` | `RotateVec3ByAngles` | Builds a matrix from the `angles` vector (fn_7100078fc8) and passes it with `v` to fn_7100077c04, which multiplies v by the matrix's upper-left 3x3 rotation block. CPowerBombMovement's Rotate wrapper... |
| `0x710007b210` | `ETransformSpaceAndEMaxAxis_InitStatics` | The function builds the enum info objects for "base::math::ETransformSpace" (fn_710007aac8) and "base::math::EMaxAxis" (fn_710007af74). For each it registers the destructor fn_7100099468 with atexit (... |
| `0x710007e600` | `InitCRntFileTypeStatics` | Builds the registrar object g_unk_7101d58bd0 with CStrId "base::global::CRntFile" and factory fn_710007bb30 via fn_710007bc54, registers its destructor fn_7100096604 with atexit (fn_7100000250) and ad... |
| `0x7100080c40` | `ResetTimerAndStartStampToNow` | Zeroes the elapsed time at 0x20, sets 0x30 to 0.0f and 0x34 to -1.0f, then stores the current system time in microseconds (nn::os::GetSystemTick -> ConvertToTimeSpan, nanoseconds / 1000) into the stam... |
| `0x7100080f2c` | `GetMillisecondsSinceTimerStart` | Reads nn::os::GetSystemTick, converts it with ConvertToTimeSpan to microseconds (DivideBy1000 of the nanoseconds), subtracts the timer's start stamp at +0x8 (set by the reset fn_7100080c40) and divide... |
| `0x71000875d0` | `InsertObjectIntoStrIdMapByItsId` | Calls object->vf_0x18() to get a CStrId and passes it, with the object pointer as the 8-byte value, to base::refl_StrIdHashInsert on the string-id hash map held at +8 of self; its only shown caller, A... |
| `0x71000891c0` | `InitCPackRegistrationStatics` | Builds the reflection registrar at g_unk_7101d59410 for the string "base::file::CPack" through fn_7100088ca8 (factory fn_7100088c50), registers its destructor fn_7100096604 with atexit (fn_7100000250)... |
| `0x710008c710` | `RegisterCPackSetManagerClass` | Builds the class registrar object g_unk_7101d596a8 via fn_710008b72c with CStrId "base::file::CPackSetManager" and factory fn_710008b6d4. It then registers its destructor fn_7100096604 with atexit (fn... |
| `0x7100094300` | `RegisterEAttributeTargetEnumType` | Builds a CStrId from the string "base::reflection::EAttributeTarget", passes it with the type object g_unk_7101d5a038 and fn_7100093f60 to fn_710009410c, registers the destructor fn_7100099468 for tha... |
| `0x7100098610` | `RegisterECollectionAccessModeEnum` | Builds the enum info object at g_unk_7101d5a330 named by the string "base::reflection::ECollectionAccessMode" (fn_7100098410 with fn_71000982c4), registers its destructor fn_7100099468 with atexit (fn... |
| `0x71000cc800` | `AssignStrIdFromRntString` | Unless self (a base::UnkStrIdMember) is the same object as the CRntString argument, it builds a new id from the string with CStrId_ConstructFromRntString on the default pool. It then releases the old... |
| `0x71000cc890` | `AssignFilePathStrIdFromRntString` | Unless self aliases str, builds a new id from the CRntString via fn_710001a270 (the file-path string id builder, pool g_unk_7101d47200, include base/global/CFilePathStrId.h), releases the old id throu... |
| `0x71000ccd84` | `AssignDefaultPoolStrIdFromRntString` | Instantiates AssignFromString for the default pool: unless self == str, it builds a new id from the CRntString via CStrId_ConstructFromRntString(..., true), releases the old id (~UnkStrIdMember) and s... |
| `0x71000df5ec` | `ShrinkU32StrIdTableToFit` | When count != capacity, allocates new value (u32) and CStrId arrays of exactly count through allocator->vf_0x40, memcpy's the values, copy-constructs each id and releases the old one, frees both old a... |
| `0x71000e81e8` | `ComputeClassFieldChecksum` | Opens a UnkScopedHashStream(0x16), Begin(0xc), puts the u64 at +0x30 of the object at +0x0, fn_710009ebb4 of the pointer at +0x10 and fn_7100093bb8 of the sub-object at +0x38, and returns s.Finish().... |
| `0x71000ed100` | `RegisterEPersistenceEnumType` | Builds the enum info object named by the string "base::serialization::EPersistence" (fn_71000eceec with fn_71000ecda0), registers its destructor fn_7100099468 with atexit (fn_7100000250), adds it to t... |
| `0x71000ef410` | `RegisterEDeserializeCollectionElementModeEnum` | Builds the enum info object from the string "base::serialization::EDeserializeCollectionElementMode" (fn_71000ef204 with fn_71000ef058), registers its destructor fn_7100099468 with atexit (fn_71000002... |
| `0x71000f3150` | `InitTypedRefWriterStatics` | Builds the "sources" and "binaries" string-id globals at g_unk_7101d68140 and registers their destructors with atexit (fn_7100000250). It fills three function records (fn_710000cf00, fn_710000d470, fn... |
| `0x7100104e30` | `InitCSoundGroupManagerReflectionStatics` | Static initialiser: builds a CStrId from "base::snd::CSoundGroupManager", passes it to fn_710010443c to construct the registrar object g_unk_7108b6c320 with factory fn_71001043e4, registers fn_7100096... |
| `0x7100106a40` | `RegisterESoundGroupIdsEnumType` | Builds the enum info for the string "base::snd::ESoundGroupIds" (fn_71001066a0 with fn_71001061f4), registers its destructor fn_7100099468 with atexit (fn_7100000250) and adds it to the registry (fn_7... |
| `0x7100110b90` | `InitCOBox2DStatics` | Builds a CStrId from the string "base::spatial::COBox2D" and passes it with fn_710010f870 to fn_710010fe28 to build the registrar object g_unk_7108b6d670. It then registers fn_7100096604 as that objec... |
| `0x71001258b0` | `InitCPolygonCollection2DStatics` | Builds the reversed header ids ("sources", "binaries"; destructors registered via fn_7100000250 with CStrId_Destroy, word 6 stored), then calls InitClass on g_unk_7108b6fd78 with the string "base::spa... |
| `0x710019536c` | `ComputeSubtreeDepth` | Recursively calls itself on each element of the child-pointer array at +0x70 (count at +0x78), keeps the maximum result and returns it plus 1, so a leaf gives 1. Its caller's comparator in fn_7101072a... |
| `0x7100196674` | `GetCachedXformMatrixAdjustedByAspectRatio` | On the first call (bool at +0x134 clear) it sets the flag, copies the UnkXform at +0x30's GetMatrix() into the matrix at +0xbc, and calls fn_710015bf40(&matrix, (f32)size->width / (f32)size->height).... |
| `0x71001b10b0` | `InitCProgramResourceStatics` | Builds the header ids (InitHeader on g_unk_716e453ed8), registers reflection class "msapi::res::CProgramResource" via InitClass(g_unk_716e453d90, fn_71001afb7c, fn_71001afb24) and adds it to the regis... |
| `0x71001bc740` | `SetXformTranslationFacingNewPosition` | Writes the new position with xform.SetTranslation(*v) on the UnkXform at +0x84 and sets dirty at +0x82. When face_0x80 is set, it first normalises (v - GetTranslation()), turns that into angles with f... |
| `0x71001bc8a4` | `SetXformHolderAngleIfEnabled` | If the byte flag at +0x81 is set, calls UnkXform::SetAngle on the UnkXform at +0x84 with *v and sets the byte at +0x82 to 1; otherwise does nothing. Its caller fn_7100208a64 passes a node's GetAngle()... |
| `0x71001bfd5c` | `PassXformTranslationToSphereOnMatrixChange` | Compares x->GetMatrix() with the UnkMatrix44 copy at +0xa4 (memcmp) and returns if they are equal. Otherwise it passes x->GetTranslation() to the UnkSphere at +0x20 through fn_7100216978 and copies th... |
| `0x71001c1920` | `GetScaledBoneChainMatrixById` | Looks the bone up by u64 id in self->holder(+0x78)->bones (keyed array Find) and returns false if absent. Otherwise it sets out to identity and multiplies in each *bone->matrix up the parent chain (fn... |
| `0x71001c1b70` | `GetBoneWorldMatrixByIndex` | Updates the entry array reached through holder +0x78 (fn_710019b9c8), takes entry `index` (0x98-byte entries with a parent pointer and a matrix at +0x18), multiplies the owner's UnkXform matrix (+0x80... |
| `0x71001c1f9c` | `SetScaleRescalingSphereAndHolderMatrix` | It returns early when every component of the new scale is within 0.001 of xform.GetScale() (UnkXform at +0x80). Otherwise it records the largest old component and calls xform.SetScale. It then calls f... |
| `0x71001d7444` | `ClearStrIdKeyedCountedResourceTable` | Releases each string-id key in the keys array at +0x8 (pool g_unk_7101d47108, StringPool_Release when the count reaches 0). Then, for each 16-byte value in the array at +0x0, drops its counted resourc... |
| `0x71001fe540` | `InitCSceneManagerStatics` | Static initialiser: InitHeader(g_unk_716e598128), registers the type returned by fn_71001fb9ac via fn_710009ec00, then InitClass(&g_unk_716e597ec8, "engine::scene::CSceneManager", fn_71001fbc54, fn_71... |
| `0x7100264490` | `InitCActorSublayerStatics` | Calls InitHeader(g_unk_71726a2168) and InitClass(&g_unk_71726a1cd8, "CActorSublayer", fn_71002624c8, fn_7100261c94), then registers that type and the three types returned by fn_7100262878/fn_710026295... |
| `0x7100279ca0` | `PushBackNavMeshRecordCopy` | Body is base::global::CRntVector<UnkWordObject>::PushBackCopy(*value) for records of a u32 plus a 0x100-byte object (copied by fn_71002b58c0, destroyed by fn_71002b6094); growing copies each record in... |
| `0x7100280934` | `InvokeDeferredCallbacksU16` | Body is base::refl_DeferredInvoke<..., u16>(s, arg) on an UnkDeferredSet<UnkDeferredCallback<u16>>, with fn_7100280b4c as its slot accessor. Its sibling fn_71000303c0 does the same with a bool argumen... |
| `0x710079cb54` | `ShrinkU32StrIdTableToCount` | If count != capacity, allocates new u32 value and CStrId arrays of exactly `count` through allocator vf_0x40 (with the table's flags). It memcpys the values, copy-constructs each id and releases the o... |
| `0x71007adbe8` | `InvokeCutsceneComponentTryLaunchCutscene` | Registered as fn->invoker of the reflected function "TryLaunchCutscene" (return type fn_710000d228, bool) by fn_71007a2fb4, CCutsceneComponent's reflection setup. It calls fn_71007aa610 on the object... |
| `0x71007adc7c` | `PushSetTakePlayModeParamTypes` | refl_PushPair appends two descriptors to the array at +8 of its argument: the unsigned integer type (fn_7100005178), then TypeObject<cutscene::ETakePlayMode>::object. Its only caller, fn_71007a2fb4, c... |
| `0x71000e2800` | `InitBaseCollectionReflectionTypeStatics` | It constructs reflection type objects named by its strings "base::global::CRntVector<base::math::CVector3D>", "base::global::CRntVector<base::global::CStrId>", CName, CFilePathStrId, unsigned short, u... |
| `0x7100122e30` | `InitStaticsOfSpatialSegmentTypes` | Starts with InitHeaderIds(&g_unk_7108b6fd60.ids), then registers reflection types under the strings "base::spatial::CEditorSegment", "base::spatial::CPolygon2D" and "base::spatial::SSegmentData", plus... |
| `0x710012431c` | `ResolveHandleToPoolSlot` | Takes index = (handle >> 16) & 0x7fff. Returns &pool->slots[index] (0x48-byte slots) when index < pool->count, else nullptr. Callers pass a handle (self->polygon, ref->handle, LeafHandle(node)) and ca... |
| `0x7100168450` | `InitMsapiApiEnumTypeStatics` | Static initialiser of the unit: calls InitHeaderIds(&g_unk_716e34c1b0.ids), then InitEnum for "msapi::api::shdr::EShaderType" and, for each of the reflection TypeObjects named "msapi::api::rs::ERender... |
| `0x7100217bb0` | `InitMaterialConstantColorAndLightPresetStatics` | Static initialiser: InitHeaderIds(&g_unk_716e599400.ids), then InitEnum for the strings "engine::utils::EMaterialConstantColor" (fn_71002174c8, fn_710021701c) and "engine::utils::ELightPreset" (fn_710... |
| `0x710021c330` | `InitEMovieStatusStatics` | Calls InitHeaderIds(&g_unk_716e599aa8.ids), then InitEnum on TypeObject<media::EMovieStatus> with the string "media::EMovieStatus", its builder fn_710021c118 and factory fn_710021be4c, and the convers... |
| `0x710021c8dc` | `FreeKeyedStrIdArrays` | Over the self it is given: when ids and count are non-zero, it destroys each UnkStrIdMember in ids[0..count); it then sets count to 0 and frees the ids array and then the keys array through allocator-... |
| `0x710024cc40` | `InitActorCollectionTypeStatics` | Static initialiser: InitHeaderIds(&g_unk_717269f420.ids), then registers reflection types under the strings "base::global::CRntVector<CActor*>", "base::global::CPooledList<CActor*>", "base::global::CR... |
| `0x7100287de8` | `GetOrGrowOwnedListAt` | Returns &self->GrowAt(index) on a base::global::CRntVector<UnkOwnedList>: it grows the array with empty lists when index is past its end, then returns the list at index. Its caller fn_7100288950 (CNav... |
| `0x71005b9d70` | `InitCollisionCamera028StrIdOnce` | Under the guard g_unk_71726eb3d8 (__cxa_guard_acquire/__cxa_guard_release, acquire-load of its first byte) it placement-constructs CStrId("collision_camera_028", true) into g_unk_71726eb3d0, then regi... |
| `0x71006e0f90` | `GuardedInitV3WanderCenterStrId` | Behind the __cxa_guard_acquire/__cxa_guard_release guard at g_unk_717270aea8, it placement-constructs a CStrId("v3WanderCenter", true) in g_unk_717270aea0 once. It then registers CStrId_Destroy for th... |
| `0x710077bce0` | `InitCentralUnitComponentStatics` | Static initialiser: calls InitHeaderIds on g_unk_71727153d8, registers reflection types named "base::global::CRntVector<std::unique_ptr<CCentralUnitWeightedEdges>>", "CCentralUnitComponent::ECentralUn... |
| `0x7100898e80` | `InitFinishedStrIdOnce` | Under the __cxa_guard on g_unk_717272d618, constructs a CStrId("finished", true) in place at g_unk_717272d610 and registers CStrId_Destroy for it through fn_7100000250 (an at-exit registration), then... |
| `0x71008c18b0` | `InitEDamageTypeAndEForcedDamageModeStatics` | Static initialiser: InitHeaderIds(&g_unk_71727306e0.ids), then InitEnum registers the reflected enum types under the strings "EDamageType" and "EForcedDamageMode". Each call passes that enum's TypeObj... |
| `0x7100982ae0` | `InitESamusUsingGrapplePullPointStatePullStageStatics` | Calls InitHeaderIds(&g_unk_717273afa8.ids), then InitEnum(&TypeObject<ESamusUsingGrapplePullPointStatePullStage>::object, "ESamusUsingGrapplePullPointStatePullStage", fn_71009828d0, fn_71009826c4, g_u... |
| `0x7100a8e07c` | `ConstructEmptyStrIdPair` | Writes &g_unk_7101d47108->empty (the string pool's empty string) to field_0x0 and then field_0x8, calling base::global::UnkEnsureStringPool first whenever g_unk_7101d47108 is null. Its callers call it... |
| `0x7100b48ca0` | `InitMapMenuControllerStatics` | Calls InitHeaderIds, then InitEnum for "GUI::CMapMenuController::SState" and InitPropertyEx for "NavigationMenuOpen". It sets the -1.0f/-1.0f/true defaults and InitIds the unit's string ids ("IngameMe... |
| `0x7100d8a790` | `InitStatics_CEntityCollectionTypes` | The unit's static initialiser. It calls InitHeaderIds(&g_unk_71727b85d8.ids) and writes -1.0f/-1.0f/true to +0x28/+0x2c/+0x30. It then registers reflection types under the strings "base::global::CPool... |
| `0x7100dd14a0` | `InitBossRushManagerStatics` | Static initialiser: InitHeaderIds on g_unk_71727bdb68.ids, InitId "BossRushManager"/"BOSSRUSH", InitPropertyEx "BossRushRecord", "DreadRushRecord", "SurvivalRushRecord", "SurvivalRushTime", registers... |
| `0x7100e63280` | `InitMinimapDataStatics` | Static initialiser: InitHeaderIds(&g_unk_71727c7170.ids), registers reflection types named "SGeoData", "CMinimapData::SEntityData", "CMinimapData::SDoorData", "CMinimapData::SGeneratorData", "CMinimap... |
| `0x7100e72680` | `InitMinimapDefStatics` | It is a static initialiser: InitHeaderIds(&g_unk_71727c8d08.ids), then it registers reflection types named "S9PatchConfig", "SMapIconDef", "SMapLabelDef" and "CMinimapDef::TMapIconDefs"/"CMinimapDef::... |
| `0x7100ef2780` | `InitSubAreaManagerStatics` | Static initialiser: InitHeaderIds on g_unk_71729daec0.ids. It registers the enum "CSubAreaManager::ETransitionType" via InitEnum and the class type "CSubAreaManager" via fn_7100ee0df0 with __cxa_atexi... |
| `0x7101006110` | `InitSoundMusicTypeStatics` | Static initialiser: calls InitHeaderIds(&g_unk_71729f80d8.ids), then registers reflection types under the names "sound::TMusicFile", "sound::TMusicTrack", "sound::SStateFadeOut", "sound::TScenarioMusi... |
| `0x7101019158` | `SetMusicStreamVolumeOverrideIfUnset` | Switches on the CRC-64 of the id's string (cases include "streams/music/S_Boss_Commander_Outro.wav", "S_Boss_Commander_002.wav" and "S_Boss_Commander_003.wav"). In the matched float of the tunable g_u... |
| `0x71010e1d70` | `ReleaseKeyedStrIdsAndFreeArrays` | Inlined Free(UnkKeyedStrIds*): when ids and count are set it runs ~UnkStrIdMember on each ids[i] for i < count, sets count = 0, then frees the ids array (at 8) and the keys array (at 0) through alloca... |
| `0x7101116680` | `InitELOSModeAndSFallBackPathStatics` | Static initialiser (InitHeaderIds on g_unk_7172a062c0.ids). It registers the enums "ELOSMode", "ELOSCheckLevel" and "CAIComponent::PathLimitSelectionMode" via InitEnum. It registers the "SFallBackPath... |
| `0x7101132ba0` | `InitSpawnPointComponentStatics` | Calls InitHeaderIds(&g_unk_7172a08680.ids), then registers reflection types under the strings "CSpawnerActorBlueprint", "base::global::CRntVector<CSpawnerActorBlueprint>", "CGameLink<CSpawnPointCompon... |

### Rejected (placeholder kept)

- `0x71000758b0` `IsPointerWithinInline0x200ByteStorage`: vague, evidence true; The code does return `storage <= p && p < storage + 0x200`, with storage at +0x8 after the u64 at +0x0, the cursor at +0x208 and the count at +0x210, and the siblings test sizes 0x...
- `0x710002a600` `ResetNfpStateAndStartWorker`: vague, evidence true; The stated writes, the nn::nfp::GetState()==State_NonInitialized and +0x21c==1 test, InitializeEvent, the fn_710002cbec/fn_710002cc7c/fn_7100083b60(0x30)/fn_710002cf54/fn_710002d3e...
- `0x710002cbec` `CreateNfpWorkerInstance`: vague, evidence not true; The function constructs g_unk_7101d4fc30 in place (fn_710002cff8, then the vtable g_unk_7101a19f60+0x10), stores it in g_unk_7101d50288 and returns it, and its caller does call it...
- `0x7100071ef0` `InitRumbleEffectFromParams`: right, evidence not true; The name holds up: the only caller, CTunableRumbleManager's fn_7100074354, takes an effect from its free-effect pool and calls this with the rumble params, and the function copies...
- `0x7100076a5c` `IsMatrix44BitwiseIdentity`: vague, evidence true; The code does return memcmp(m, &g_unk_7101a1a680, sizeof(UnkMatrix44)) == 0, so the 'bitwise' comparison is shown. The 'Identity' claim rests only on a project comment about a plac...
- `0x710002b710` `CompareNfpAnswerIdWithStoredId`: vague, evidence true; Every stated fact checks out: the early TryWaitEvent return, the result from fn_710002d320(fn_710002cc34()), the 0x17/result error record with state 8, the length byte at +0xda aga...
- `0x710002bc50` `ReleaseNfpRequestAndResetMachine`: vague, evidence true; The evidence matches the code: the last_state != 0x16 gate, the fn_710002cc8c/fn_710002d3e0 calls, sleeping while vf_0x0 returns true, then on TryWaitEvent success fn_710002cc44, F...
- `0x710002f90c` `CopyAssignKeyedNodeList`: right, evidence not true; The code frees each of dst's nodes (id.Reset, allocator->vf_0x48), clears count/head/tail, calls fn_71000303c0(&on_change, false) if the list was non-empty, appends allocator-made...
- `0x710006daf0` `ConstructNpadInputGroup`: right, evidence not true; The name fits: the function sets a base vtable and then its own, stores GetDefaultAllocator() at +0x38, and calls nn::hid::InitializeNpad, SetSupportedNpadStyleSet and SetSupported...
- `0x71000774fc` `NormalizeMatrixRotationColumnsInPlace`: right, evidence not true; The function computes inv = 1/sqrtf(a0²+a4²+a8²) for each of the three columns (0,4,8), (1,5,9), (2,6,10) and multiplies the column by it, in place, leaving m[3], m[7], m[11] and r...
- `0x710007c1ac` `OpenRntFileWithMode`: right, evidence not true; The function bails out when is_open (+0x34) is set and sets in_place/binary from "w"/"a"/"b" in the mode string. It then opens the path through the lazily created registry's vf_0x2...
- `0x710007a7f0` `DirectionToYawPitchAngles`: right, evidence not true; fn_710007a7f0 returns z = 0, y = atan2f(dir.x, dir.z) (yaw) and x = atan2f(-dir.y, sqrtf(dir.x²+dir.z²)) (pitch), so DirectionToYawPitchAngles describes it accurately and specifica...
- `0x710010d540` `RegisterCAABox2DReflectionType`: wrong, evidence true; The stated facts hold: the function builds g_unk_7108b6d530 for "base::spatial::CAABox2D" through fn_710010cb80 with factory fn_710010c7a4, registers fn_7100096604 with fn_71000002...
- `0x71001f3964` `SetMatrixNodeTranslationAndForwardToTarget`: right, evidence not true; The code does what the name says. It compares x_0x24, y_0x34 and z_0x44 with *v through UNK_CHANGED, stores all three, sets dirty_0xfa, passes v to sphere_0x80 (fn_7100216978) and...
- `0x71001f8978` `SetMatrixNodeTranslationAndForwardToTarget`: vague, evidence true; The code does what the evidence says: it compares x_0x24/y_0x34/z_0x44 to v with UNK_CHANGED, stores all three, sets dirty_0xfa = 1, and calls fn_7100216978 on sphere_0x80 and fn_7...
- `0x71001fa720` `InitCSceneGroupStatics`: wrong, evidence true; The code is indeed the unit's static initialiser: it runs InitHeader, InitEnum for "engine::scene::sceneItems::EItemType" with its converters, InitClass for "…CSceneGroup::CItem" a...
- `0x71002063e8` `SetXformNodeAnglesIfChanged`: right, evidence not true; The code matches the name: it reads the current angles, returns unless one component differs by more than 0.001, caches the scale at +0x64 when (flags_0x70 & 0xc) == 8, stores *v i...
- `0x710020be48` `SetTransformNodeScaleIfChanged`: right, evidence not true; The code matches the name: it reads the current scale via GetScale(xf), acts only when UNK_CHANGED finds a component differing from *v, stores *v in scale_0x64 and sets dirty_0xfa...
- `0x71006e1010` `InitV3FleePosStrIdOnce`: vague, evidence true; The evidence is accurate: under the guard g_unk_717270aeb8 the function constructs CStrId("v3FleePos", true) in g_unk_717270aeb0, registers CStrId_Destroy through fn_7100000250, an...
- `0x71006e5a90` `InitGuardedV3FleePosStrId`: vague, evidence true; The evidence is accurate. fn_71006e5a90 takes the guard g_unk_717270b878 (after an acquire load of its byte), placement-constructs CStrId("v3FleePos", true) in g_unk_717270b870, re...
- `0x71008c36a0` `InitEDamageStrengthStatics`: right, evidence not true; fn_71008c36a0 only calls InitHeaderIds(&g_unk_71727309b8.ids) and then InitEnum on TypeObject<EDamageStrength>::object with the string "EDamageStrength". That makes it the static i...
- `0x71009547c0` `InitStaticsForEAIAnimationStates`: right, evidence not true; fn_71009547c0 only calls InitHeaderIds(&g_unk_717273a268.ids) and then InitEnum on TypeObject<EAIAnimationStates>::object with the string "EAIAnimationStates". It is the static ini...
- `0x7100d541c0` `DispatchShapePairCollisionTest`: right, evidence not true; The function switches on the sum of both shapes' GetType() (slot 0x18), orders each pair and its transforms, and calls one handler per sum, returning a static empty UnkColliderResu...
- `0x7100d96670` `InitResourceTypeDescriptorStatics`: right, evidence not true; The function is a static initialiser: it calls InitHeaderIds and then sets up 37 globals through fn_7100004698, each with a type key ("leveldef", "actordef", "pack", "gamesnds", …)...
- `0x7100f7b200` `InitCEnvironmentDataStatics`: right, evidence not true; The evidence's claim that the function ends with InitNamedValue "sID" is false: InitFromNamedValue(&g_unk_71729e0ab0, …) comes after it. The rest checks out: InitHeaderIds(&g_unk_7...

### Judged right, but held back: a behavioural name for a function nothing under src/ calls, with evidence that cites no string and no reflected member name

- `0x710001190c` `LerpFloatsViaPointers`: Ignores its first argument (context), reads three floats through pointers (from, to, t) and returns *to * *t + *from * (1.0f - *t), a linear interpolation of tw...
- `0x710001f3b0` `IsPointerInInlineStorage0x100`: Returns storage <= p && p < storage + 0x100, where storage is the 0x100-byte inline buffer at +0x8 of self; the same template is instantiated for the 0x200, 0x2...
- `0x710002c180` `IsNfpStateMachineStateJustEntered`: Returns true when the step counter (+0xc) of the state machine g_unk_7101a19948 equals the step on which it last entered a state (+0x10), or when the counter is...
- `0x710002c1b0` `StepNfpStateMachine`: Increments the step counter (+0xc) of g_unk_7101a19948, calls g_unk_7101a19c50[state].run(arg), stores the step in entered_step (+0x10) when the handler changed...
- `0x71000307d0` `MultiplyVec4ComponentwiseClampedNonNegative`: Takes two const UnkV4_b47* a, b; builds (a->x*b->x, a->y*b->y, a->z*b->z, a->w*b->w); clamps each component with pos() (v <= 0 ? 0 : v); returns the result by v...
- `0x7100076800` `EaseInOutQuad`: For t < 0.5 it returns (2t)^2 * 0.5; otherwise it returns 1 - (2(1-t))^2 * 0.5. This is the standard piecewise quadratic ease-in/ease-out curve on [0,1]. It tak...
- `0x710007b458` `RoundVec2ToNearestMultipleOf10`: Takes a 2-float struct, divides each of x (+0x0) and y (+0x4) by 10.0f, adds +0.5f or -0.5f by sign, truncates to s32 and multiplies by 10, then writes both res...
- `0x710007b590` `DotProductVector4D`: Takes two const CVector4D* (a, b) and returns b->x*a->x + b->y*a->y + b->z*a->z + b->w*a->w as f32; it reads only the four components and writes nothing. The un...
- `0x710007b690` `GetNormalizedCVector4D`: Computes len = sqrtf(x*x+y*y+z*z+w*w) of a const CVector4D*; if len != 0 it returns UnkVector4D(x/len, y/len, z/len, w/len), otherwise it returns a copy of *v....
- `0x7100002c00` `UnpackByte4ToNormalizedFloat4`: Takes a u32 and returns four f32 values: byte 0 (packed & 0xff), byte 1 (>>8 & 0xff), byte 2 (>>16 & 0xff) and byte 3 (>>24), each converted to float and multip...
- `0x7100000190` `RunAtExitHandlersForDso`: Calls fn_71000002f0(dso, 0, g_unk_7101d470d8) and returns 0. That callee walks the table g_unk_7101d46060 from the last registered entry down to the first, call...
- `0x71000001c0` `RegisterAtExitHandlerArgFirst`: Returns AddEntry(func, arg, dso): -1 if dso is null or the counter g_unk_7101d470d8 has reached the capacity of the table g_unk_7101d46060, otherwise atomically...
- `0x710001af30` `FindStrIdPathPairByNestedKeys`: Searches the outer keyed table's u64 keys for key->outer. On a hit it searches that entry's inner keyed table for key->inner. On a hit it copies the stored CStr...
- `0x710001e3b4` `CopyConstructStrIdPathPairVector`: Zeroes self->data/count/capacity, copies step, field_0x14, flags and allocator from other, reserves other->capacity via fn_710001e4e8, then placement-copies eac...
- `0x710001e744` `CopyAssignStrIdPathPairVector`: Returns self unchanged if self == other; otherwise empties self with fn_710001e62c(self, 0) (destroys pairs from index 0 and sets count to 0), then reserves oth...
- `0x7100023028` `EraseFactoryMapEntrySwappingLast`: Takes the array (values at +0x0, CStrId keys at +0x8, count at +0x10) and an entry pointer. It computes the index, destroys the 0x48-byte entry via fn_710002016...
- `0x710002bff0` `ClassifyNfpResultIntoErrorKind`: Reads the machine's result word at +0x8 (UnkUnit36GetMachine). It returns the stored +0x2fc unchanged when that word is 0. Otherwise it matches the word with ma...
- `0x7100070e64` `SetVibrationPlayerStoppedWithFade`: Returns early unless the flag at +0x1a6 differs from `value`. Otherwise it stores `value` there and sets the dirty byte at +0x1a3. When `value` is false it call...
- `0x7100076e30` `ExtractRotationMatrixWithoutScale`: It takes the lengths of the three axis columns (m[0],m[4],m[8]), (m[1],m[5],m[9]) and (m[2],m[6],m[10]), copies src, zeroes the translation m[3], m[7], m[11], a...
- `0x7100077620` `DecomposeMatrixToTranslationRotationScale`: Writes m[3],m[7],m[11] to *translation; writes the lengths of the three rotation columns (m[0],m[4],m[8] / m[1],m[5],m[9] / m[2],m[6],m[10]) to *scale; if the s...
- `0x7100077a60` `SetMatrixRotationFromEulerZYX`: Writes only the 3x3 block m[0..2], m[4..6], m[8..10] of the UnkMatrix44 with sin/cos of a, b and c: m[0]=cos c*cos b, m[8]=-sin b, m[9]=cos b*sin a, m[10]=cos b...
- `0x710007a050` `UnwrapVec3AnglesTowardTarget`: For x, y and z it compares /target - angle/, /target - (angle + 6.2831855)/ and /target - (angle - 6.2831855)/. When the +2π or -2π value is strictly closest, i...
- `0x7100094cf0` `GetReflectionTypeForTypeCode`: Switches on a u32 id over 12 values (0x49,0x55,0x61,0x62,0x63,0x66,0x69,0x73,0x75,0x76,0x77,0x79). Each case returns a const base::reflection::CType* from its o...
- `0x7100002c40` `PackColor4fToRgba8`: Takes four floats (r, g, b, a), clamps each to [0, 1], scales by 255, adds 0.5 and truncates. It packs them into a u32 with r in bits 0-7, g in 8-15, b in 16-23...
- `0x7100078218` `MultiplyMatrix44ByVec4`: Returns a 4-component float vector whose x, y, z, w are rows 0..3 of the 4x4 matrix m (m->m[i][0..3]) dotted with v->x, v->y, v->z, v->w; no translation add or...
- `0x7100078c9c` `MakeTranslationMatrixFromXYZ`: Returns a zeroed 4x4 matrix with 1.0f in elements [0],[5],[10],[15] and the float arguments x, y, z in elements [3],[7],[11]; fn_7100078cd8 builds the same matr...
- `0x7100080bd0` `GetProgramTotalActiveTimeMs`: Calls nn::oe::GetProgramTotalActiveTime(), divides the nanoseconds by 1000 (DivideBy1000) and then by 1000 again, returning the program's total active time in m...
- `0x7100105f1c` `SetInterpolatedIntCappedAt16000OverTime`: Returns early if current(+0x64) already equals value; clamps value to 16000 (-1 also becomes 16000). If time == 0 it sets current/start/target(+0x64/+0x68/+0x6c...
- `0x71001c1c70` `ComputeScaledBoneChainMatrixByIndex`: Sets out to identity, then walks bone = &holder(+0x78)->bones->bones[index] up its parent links, multiplying each *bone->matrix into out (fn_71000127c8), then m...
- `0x71001f2ddc` `SetTransformNodeAnglesIfChanged`: Reads the current angles through UnkXformNode::GetAngle and returns unless one component differs by more than 0.001 (UNK_CHANGED). If only the matrix is valid (...
- `0x71001f2f50` `SetTransformNodeScaleIfChanged`: Reads the node's cached scale through UnkXformNode::GetScale. It compares each component with *v using UNK_CHANGED (0.001). When the scale changed and (flags_0x...
- `0x71001f8bf8` `SetXformNodeScaleIfChanged`: Reads the node's current scale (GetScale over xform_0x18) and, only when a component differs by more than 0.001 (UNK_CHANGED), caches the angles from the matrix...
- `0x7100206294` `SetXformNodeMatrixAndMoveSphere`: Compares the given UnkMatrix44 with the node's UnkXform matrix via memcmp and returns if equal; otherwise copies the 16 floats in, sets matrix-valid bit 8 in fl...
- `0x710020aafc` `MultiplyXformNodeScale`: Returns early unless fn_7100217f60(1.0f, factor) reports a difference. Otherwise it reads the node's UnkXform scale (GetScale), multiplies x, y and z by factor,...
- `0x710020d744` `SetXformNodeMatrixAndForwardToTarget`: memcmp of the node's xform GetMatrix() with m and returns if equal; otherwise copies the 16 floats in, sets bit 8 of flags_0x70 and clears g_unk_716e598dd8 bits...
- `0x710023415c` `SetXformAnglesAndOptionallyNotifyChange`: Calls UnkXform::SetAngle(*v) on the transform at +0x38. When the bool argument `notify` is set, it calls the owner's virtual at vtable offset 0x118 with (self,...
- `0x7100022348` `CopyMapValuePathIdsToVector`: Takes the bucket map at self+8, reserves a CRntVector<CFilePathStrId> (flags 0xf) for map->node_count entries, walks every node across buckets, stops early once...
- `0x71002f742c` `CopyMapValueFilePathIdsToVector`: Takes the bucket map at self+8, reserves a CRntVector<CFilePathStrId> (flags 0xf) to the map's node_count, then walks every node (stopping if map->version chang...
- `0x7100ef1970` `ConstructEmptyStrIdPair`: Writes field_0x0 and then field_0x8 of the pair, each set to &g_unk_7101d47108->empty (the string pool's empty string). Before each write it calls base::global:...
- `0x7100fcbce8` `ReleaseStrIdsAndFreeKeyedIdArrays`: Free(UnkKeyedStrIds*): when ids and count are nonzero it runs ~UnkStrIdMember on ids[0..count), sets count = 0, then frees ids and then keys through allocator->...
- `0x7101025dd4` `CopyMapValueFilePathIdsToVector`: Returns a new CRntVector<CFilePathStrId> (flags 0xf): reserves the node_count of the UnkBucketSet hash map at self+0x8, walks its buckets and nodes, and appends...
- `0x71011bc9b0` `SortFourObjectPtrsByKey0x140Descending`: fn_71011bc9b0 is set by asm alias to std::__sort4<UnkCmp_71011bc0b0&, UnkIter<UnkObj_71011bc0b0*>>. It orders four iterators and returns the swap count. The com...
- `0x71011bcb20` `Sort5ObjectPtrsByKey140Else13CDescending`: It is defined as an alias of the libc++ instantiation std::__sort5<UnkCmp_71011bc0b0&, UnkIter<UnkObj_71011bc0b0*>>. It orders five object pointers in place and...
- `0x71011bcd00` `InsertionSortIncompleteObjectsByKey140DescendingAt0x13cFallback`: Alias of libc++ std::__insertion_sort_incomplete<UnkCmp_71011bc0b0&, UnkIter<UnkObj_71011bc0b0*>>: insertion-sorts a range of object pointers, largest key first...

### Judged right, but tools/rename.py refused

- `0x71000ccca8` `AssignStrIdFromRntString`: rename: AssignStrIdFromRntString already names 0x71000cc800: tools/check.py resolves a name only when it is unique
- `0x71002d5538` `FreeKeyedStrIdArrays`: rename: FreeKeyedStrIdArrays already names 0x710021c8dc: tools/check.py resolves a name only when it is unique
- `0x71011bc0b0` `SortGuiObjectsByKeyDescending`: rename: fn_71011bc0b0 is spelled in a string literal (an asm label?) in src/game_s7/fn_71011bc0b0.cpp: rename by hand

Cost: $7.86 at the batch rate (ledger), $0.07 per landed name.

**Add match_batch: batch candidate rewrites, kept only on a local byte match (#689, 2026-11-24).**

**`tools/match_batch.py`: candidate rewrites of functions through the Message Batches API, kept only when a local compile proves them.** The owner approved running matching candidates on the expiring API credit ("Run some matching on the agent", 2026-11-24). Model output is only ever a candidate: `harvest` splices each one into a scratch copy of the function's file, compiles it with the project compiler, and keeps it only when the function's bytes and relocation targets are the original's and every other function of the file compiles to the code it had.

Two pools, the same machinery:

- **clean**: functions that already match (`O`) whose text has a steering form `tools/fakematch.py` reports (an offset cast, `volatile`, an empty block, an empty asm barrier). A candidate is kept when the function still matches and fakematch reports nothing in it any more. For a barrier, the request also shows what the compiler does without it.
- **near**: drafts of `drafts/INDEX.csv` that differ in registers or instruction order only (`--min-similarity` widens it). A candidate is kept on a byte match; `apply` writes it over the draft and `tools/drafts.py promote` moves it.

A request carries the project's own C++ (the function's file whole, the headers it includes trimmed to the declarations the file uses), the readable-source rules, and for the one function the differing rows (near) or the original's listing (clean). Those excerpts stay in `build/` and in the request; nothing of them is written to a tracked file. The answer is JSON-schema output: K full replacement texts with one line each on what changed.

Before a candidate is compiled it is screened as text: it must define the function, add no `goto`, inline asm, attribute, union, `volatile`, pragma or `memcpy` store, name no `fn_`/`g_unk_` that nothing shown declares, define no type whose name the tree already has, and leave fakematch nothing to report (clean) or nothing new (near).

Subcommands: `build`, `submit`, `status`, `fetch`, `harvest`, `apply`, `cost`. State is in `build/name_batch/match-*/` beside the naming runs. The ledger, the submit lock and the budget check are `tools/name_batch.py`'s own, imported; `submit` also refuses when the match runs together would pass `--cap`.

**`tools/name_batch.py` now prices each request by its model** (`PRICES`, `price_of`): the estimate reads the request's model and a result's cost reads the model the result names, so a batch on another model is estimated and recorded at its own rates. An unlisted model is refused when estimating and billed at the dearest listed rates when accounting. Naming's own numbers are unchanged.

**Model.** `claude-fable-5-2`, the most capable model the Claude API reference lists, effort `high`, thinking on. Neither it nor `claude-opus-5-5` covers both whole pools at K=4 inside the share (about 400 clean functions and 325 registers-only drafts), so the pools are sampled and scaled by what the pilot keeps; `--model` switches.

**The first pilot** (30 clean, 29 near, spread through each pool, an output cap of 12,000 tokens):

| Pool | Requests | Answered | Candidates | Functions kept | Dollars | Per kept function |
|---|---|---|---|---|---|---|
| clean | 30 | 14 | 56 | 11 | 7.82 | 0.71 |
| near | 29 | 8 | 32 | 3 | 8.27 | 2.76 |

Reusable findings:

- Half of the requests were lost to the output cap: thinking counts toward `max_tokens`, and an answer cut off is lost whole. The answers that finished used 2,000 to 12,000 output tokens. The cap is now 32,000 to 48,000 and the rules tell the model to write its candidates once it has its hypotheses.
- Of the functions that got an answer, 11 of 14 (clean) and 3 of 8 (near) were kept, so both pools are worth scaling.
- The first screen refused any new placeholder name, and the model answered by inventing descriptive names for the members of new view structs. A guessed name is worse than a placeholder, so the rules now ask for the tree's own forms (`Unk<What>_<suffix>`, `field_0x<offset>`, `pad_0x<offset>`) and the screen refuses only an undeclared `fn_`/`g_unk_` and a type name the tree already has. The pilot's kept candidates are read and renamed by hand before they land.
- A batch request cannot set refusal fallbacks; none of the 59 requests was refused.

Unit tests (`tools/tests/test_match_batch.py`, no game data, no network, no compiler): request building and cache breakpoints, splicing, the screen, header trimming, reading results, per-model prices, the cap and budget refusals, the ledger row.

**Let name_batch builds set the output limit per request (#687, 2026-11-24).**

Adds `--max-tokens N` to `tools/name_batch.py build-review` and `build-propose`. It sets each request's output limit, thinking included; the default stays 16,000. The worst-case estimate that `submit` checks against the budget already reads each request's own limit, so a lower limit lowers the worst case that pending batches hold against the ledger.

Why: the remaining naming pools are to run at full width before the API credit ends. At 16,000 tokens a 350-request batch holds about $66 of worst case, so the $180 stop allows only one such batch in flight at a time. Output in the last six fetched name runs never passed 1,818 tokens; the 99th percentile was 1,086 to 1,568 and the mean 561 to 672. A run at `--max-tokens 6000` keeps more than three times the largest output seen. A truncated answer still counts as no verdict, so nothing is applied from one.

Test: a request carries the limit it was built with, and a lower limit gives a lower worst case. `gen_commands.py --check` and `policy_check.py` pass.

**Name 111 functions in 53 classes from reviewed proposals (pool 1, round 2) (#686, 2026-11-24).**

Tier 1, round 2 of the wider naming pool: real-named class directories under `src/game/`, functions with status `O` only, from `tools/name_batch.py build-propose --pool 1 --limit 350`. Excluded: functions in `data/equivalence.csv`, functions that generated code refers to, and functions an earlier propose run had already answered, round 1 (#683) included.

- **Proposals** (`prop-w2`): 350 requests in 103 directories; 156 named, 194 declined.
- **Review** (`rev-w2`, a separate batch that sees only the code, the reflected members, the name and its one-line evidence): of 156, 137 right (11 of them with evidence not judged true), 18 vague, 1 wrong, 0 no verdict.
- **Applied: 111 names in 53 classes**, each through `tools/rename.py` (a rename changes no code). Held back by `apply`:
  - 15 unanchored names: a behavioural name, no caller under `src/`, evidence with no string and no reflected member name.
  - 30 rejected by the review.
  - 0 for their verbs, 0 already named elsewhere, 0 refused by `rename.py`.
- **Cost** (ledger, batch rate): proposals $3.72, review $2.06, $5.78 in all, $0.05 per landed name.

The 15-name read the brief asks for after a tier's first round was done on round 1 (#683: 14 accurate, 1 misleading). This round has no read of its own.

### Applied names

| Address | Name | Evidence (cut to 200 characters) |
|---|---|---|
| `0x7100475564` | `CAIManager_FindLastActorBossAIComponent` | Walks the node list of unit 695's set (head/next). It skips actors whose state object at +0x1b8 has +0x70 == 2. For each remaining actor it takes the component at +0x240 and keeps it only if fn_710009... |
| `0x71003d6894` | `CAutsniperShootAttack_UpdateBlockeableWarningTimers` | Adds dt to +0xa4 while +0xcc is clear; once it reaches the char class's fTimeBeforeBlockeableWarning (0x124), it sets +0xcc and calls the AI's vf_0x668 (AI +0x179e = 1). While +0xcc is set, it adds dt... |
| `0x71003d69b0` | `CAutsniperShootAttack_TickBeforeShootTimerToState5` | Adds dt to the timer at +0x88 and, once it reaches +0xfc of the object at +0x28 (fTimeBeforeShoot in CCharClassAutsniperShootAttack's layout), clears it. Unless the state at +0x50 is already 5, it the... |
| `0x71003d6a84` | `CAutsniperShootAttack_AdvanceAfterShootTimer` | Adds dt to the timer at +0x94 and, once it reaches the limit at +0x100 of the object at +0x28, clears it, sends the character at owner+0x220 a zero (refl_EmitU32) and, unless state +0x50 is already 1,... |
| `0x71003d8100` | `CAutsniperShootAttack_SendLaserDamageRequest` | Builds a request (fn_71008c0c74) whose id at +0xb8 is g_unk_71726bf858, which the unit's static initialiser fn_71003d8910 sets to "AutsniperLaserDamageID" (statics base 0x71726bf7f8 + 0x60). It sets t... |
| `0x71003d8910` | `CAutsniperShootAttack_InitStatics` | Initialises the unit's statics: InitHeaderIds on g_unk_71726bf7f8, calls the reflection getter fn_71003d2cd4, registers the enums "CAutsniperShootAttack::ELaserState" and "CAutsniperShootAttack::EAuts... |
| `0x71003e5a70` | `CBaseBigFistAIComponent_ComputeSidewaysAnimationReach` | After calling the base step fn_71003ac9ec, and only when the owner's animation pointer (+0x220) is non-null, it sets +0x1499c to the owner's float at +0x37c. For each of the two ids returned by vf_0x8... |
| `0x71003e4dc4` | `CBigFistChaseAction_ComputeDesiredChaseDistance` | Starts from fDesiredChaseDistance (+0x30). If it is negative and the owner's AI component (+0x240) exists, it replaces it with (max+min)*0.5 from the character class's range query (vf_0x90). It adds 2... |
| `0x71003f13fc` | `CBigkranXSpitAttack_Construct` | Body is only UnkBigkranXSpitAttackInit(self) (the same code as fn_71003f3b30). Its only caller, fn_71003f543c, is the CBigkranXAIComponent constructor. That caller sets its vtable and builds its membe... |
| `0x71003f1538` | `CBigkranXSpitAttack_GetAttackInitAnimId` | Returns &g_unk_71726c2888[0] ("attack_magmarain_attack-init", set in fn_71003f4220 at statics+0x20) or [1] ("attack_magmarain_attack-init_fromrelax", +0x28). It returns [1] only when the owner's state... |
| `0x71003f24f4` | `CBigkranXSpitAttack_SetState` | Returns early when the requested state equals +0x34, else stores it there and runs per-state setup. States 0/1 copy the char class's fTargetBehindMaxTime (0xf0) into +0xe0. State 2 copies fTimeAttacki... |
| `0x71003f4220` | `CBigkranXSpitAttack_InitStatics` | fn_71003f4220 is a static initialiser with no callers. It calls InitHeaderIds on g_unk_71726c2868, calls the class getter fn_71003f0df4, and registers the enum "CBigkranXSpitAttack::EState" through In... |
| `0x7100401484` | `CCentralUnitActivateWeaponAction_ActivateWeaponAtSpawnPoint` | Reads iSpawnPointIndex (0x2c) and returns 6 when it is negative. Otherwise it takes the owner's (0x18) component at +0x240. If that component's class passes the fn_710009d50c check against fn_71004030... |
| `0x71003fc8f4` | `CCentralUnitCannonAIComponent_SetCannonBeamDamage` | After calling base step fn_7101105c90(self, arg, request), switches on the value at +0x146cc (0..4) to set request +0xb8 to the CStrId "fDamageCentralUnitCannonBeamCaves"/"Magma"/"Lab"/"Forest"/"Sanc"... |
| `0x71003fe930` | `CCentralUnitCannonAIComponent_InitStatics` | Header comment calls it the unit's static initialiser; it calls InitHeaderIds on g_unk_71726c30e0.ids, the class getter fn_71003fafa0, InitEnum for "CCentralUnitCannonAIComponent::EState", and InitId... |
| `0x7100414270` | `CCharClassAIComponent_GetRandomFleshImpactSound` | Builds three static CFilePathStrIds "weapons/singleshot_fleshimpact_01.wav".."_03.wav" once and returns one chosen by fn_71012395a0() % 3, else the global empty path id g_unk_7101d470e8. |
| `0x710041440c` | `CCharClassAIComponent_GetRandomShieldImpactSoundPath` | Builds three static CFilePathStrId once from "weapons/singleshot_shieldimpact_01.wav", "_02.wav", "_03.wav" and returns one chosen by fn_71012395a0() % 3 (the global empty path id g_unk_7101d470e8 oth... |
| `0x7100415050` | `CCharClassAIComponent_ParsePolyEdgeKindMask` | Splits the text at "/" (fn_71000730a0) and ORs the parts together: "Poly" gives 1, "Edge" gives 2, "All" gives -1. The list is freed by fn_71000732d4. Its only caller, setter fn_71004145a8, uses it fo... |
| `0x710041518c` | `CCharClassAIComponent_GetPolyEdgeKindByName` | Compares the string id's text key with "Poly" (returns 1), "Edge" (returns 2) and "All" (returns -1), and returns 0 otherwise. fn_71004145a8 calls it when the id at +0x1f0 has no "/" and stores the re... |
| `0x710041527c` | `CCharClassAIComponent_GetTunnelWaterKindByName` | Compares the CStrId's text key with "Tunnel" (returns 1), "Water" (returns 2) and "All" (returns -1), otherwise returns 0. It is called as the by-name fallback of the setter fn_71004146b4, which store... |
| `0x710041536c` | `CCharClassAIComponent_ParseItemKindMask` | Splits its text at "/" (fn_71000730a0) and ORs together the kind of each part from fn_71004157f4, with a part equal to "All" setting every bit (-1). The setters fn_71004147c0 (+0x210) and fn_71004148c... |
| `0x710041545c` | `CCharClassAIComponent_GetItemOrBreakableTileKindByName` | Compares the CStrId's text by key against "StaticItems"(1), "DynamicItems"(2), "BreakableTilesPowerBeam"(4) through "BreakableTilesSpeedBooster"(0x400), "DestructibleItems"(0x800), "All"(-1), else ret... |
| `0x71004159d0` | `CCharClassAIComponent_ParseDoorKindMask` | Splits the text at "/" via fn_71000730a0 into a string list, ORs bit 1 for each part equal to "OneWayDoor", sets every bit (-1) for a part "All", frees the list (fn_71000732d4) and returns the mask; i... |
| `0x7100415e18` | `CCharClassAIComponent_GetInFrustumModeReflValue` | Reads the u32 at +0xc8 of the object at argument+0x8, sets result.kind = 2 and calls fn_71000a18d4 with TypeObject<EInFrustumMode>::object (g_unk_71727952a8) to wrap that word as an UnkReflValue, whic... |
| `0x710041b2a4` | `CCharClassAIComponent_GetRandomMetalImpactSound` | Builds three static CFilePathStrIds "weapons/singleshot_metalimpact_01.wav", "_02.wav", "_03.wav" once and returns one picked by fn_71012395a0() % 3, falling back to g_unk_7101d470e8. Siblings fn_7100... |
| `0x71003f62a8` | `CCharClassBigkranXAIComponent_SelectLaunchConfigByDistance` | Returns &sLaunchConfig (0x530) when the squared distance from object->field_0x30's position (0x44/0x54/0x64) to the actor returned by fn_7100d7c990 is below fMaxDistance1 (0x608) squared, &sLaunchConf... |
| `0x71003f0bac` | `CCharClassBigkranXSpitAttack_Destroy` | Sets the vtable to g_unk_7101a312d0+2, destroys the CStrId at +0x170, frees the vector at +0x148 (oOffsetPatternConfig region), then calls the base destructor fn_7100364430 without freeing self. The s... |
| `0x71003f0c48` | `CCharClassBigkranXSpitAttack_DestroyAndDelete` | Sets vtable to 0x7101a312d0+2, releases the CStrId at +0x170, frees the vector at +0x148 (within oOffsetPatternConfig), calls base destructor fn_7100364430, then operator delete(self); sibling fn_7100... |
| `0x7100408770` | `CCharClassCentralUnitAIComponent_GetArmorLifeTunableValue` | Reads the CStrId at +0x510 (reflected sArmorLifeTunableId) and passes its text, with a fixed group string id (g_unk_717272fd38), to fn_710013c7e0 on the global registry g_unk_7101d47350, which it crea... |
| `0x710041cbe4` | `CCharClassChozoCommanderAttack_GetNamedTunableFlagAsFloat` | Takes the key (CRC-64 at +0x30 of the string data) of sName (0x38, CStrId, from CCharClassAttack) and looks up the reflected field with that name hash in the class of global object g_unk_71726c91d0 (f... |
| `0x71004a0af8` | `CCharClassCooldownXBossAttack_GetTunableBoolForAttackName` | Reads sName (+0x38) and its CRC-64 key (+0x30 of the string data). It looks up the field with that name hash among the reflected fields of global tunable object g_unk_71726d8260 (fields at +0xe8, keys... |
| `0x71004dea0c` | `CCharClassDaivoAIComponent_Destroy` | Sets the class vtable g_unk_7101a40860, destroys oDaivoSpitAttackDef at 0x650 via fn_71004dbc70, then runs the inlined CCharClassSluggerAIComponent destructor: base vtable g_unk_7101a64f60, the string... |
| `0x71004deaa8` | `CCharClassDaivoAIComponent_DestroyAndDelete` | fn_71004deaa8 runs base::refl_DeletingDtorInlineBase with the class vtable g_unk_7101a40860: destroys +0x650 oDaivoSpitAttackDef via fn_71004dbc70, then the inlined CCharClassSluggerAIComponent base (... |
| `0x71004e6db0` | `CCharClassDredhedAIComponent_InitStatics` | Initialises the unit's header ids (InitHeaderIds on g_unk_71726da5e0), registers the enum type object via InitEnum with the string "CCharClassDredhedAIComponent::ESubspecies", calls the class getter f... |
| `0x71004ebd30` | `CCharClassDropterAIComponent_InitStatics` | The function has no caller and no parameters. It calls InitHeaderIds(&g_unk_71726daf80.ids), registers the reflected enum type object via InitEnum with the string "CCharClassDropterAIComponent::ESubsp... |
| `0x7100589b94` | `CCharClassGoliathXBurstProjectionBombMovement_Destroy` | Stores vtable g_unk_7101a4bcf8[2], releases the CStrId at +0xd8 back to string pool g_unk_7101d47108 and resets it to the pool's empty entry, calls CRntString_Destroy on +0x98 and +0x68, then calls th... |
| `0x7100589c20` | `CCharClassGoliathXBurstProjectionBombMovement_DestroyAndDelete` | Sets vtable to g_unk_7101a4bcf8[2] (same as complete destructor fn_7100589b94), releases the CStrId at +0xd8 (fits sCollisionMask), CRntString_Destroy on +0x98 and +0x68 (fits sDamageID/sDamageSource)... |
| `0x71005994a0` | `CCharClassGooplotAIComponent_InitStatics` | fn_71005994a0 initialises header ids (InitHeaderIds on g_unk_71726e7480.ids) and a tunable (InitTunable), registers the "CCharClassGooplotAIComponent::ESubspecies" enum via InitEnum, calls the class g... |
| `0x71005a7870` | `CCharClassHecathonAIComponent_InitStatics` | The comment calls it the unit's static initialiser. It calls InitHeaderIds on g_unk_71726e8d70.ids, then InitEnum with the string "CCharClassHecathonAIComponent::ESubspecies", then fn_71005a6290 (the... |
| `0x71005acf10` | `CCharClassHydrogigaAttack_GetTunableEnabledByName` | Takes the CRC key of sName (0x38, key at +0x30 of its string data) and looks up the field with that name hash in the reflected class of the global tunable g_unk_71726eb108 (keys at +0xf0, fields at +0... |
| `0x710044fc38` | `CChozoCommanderAIComponent_InitAttacksFromCharClass` | Calls base step fn_71003ac8f4; casts +0x10 to the class from getter 0x710044d0c0 (CCharClassChozoCommanderAIComponent) and stores it at +0x149a0. It then appends sixteen members (+0x149a8 … +0x157f0)... |
| `0x7100453e80` | `CChozoCommanderAIComponent_ClearFlagIfTriComboAttackCurrent` | Reads the owner's (+0x30) attack slot at +0x278. If the slot exists, fn_7101136308(slot) returns true, and the slot's current entry at +0x1a0 equals this component's entry at +0x149a8, it writes false... |
| `0x710045488c` | `CChozoCommanderAIComponent_SetDirectionAndAngleParam` | Normalises the vector argument (1/(len+0.0001)) and stores it at +0x15ed4. Then, when the owner's (+0x30) object at +0x220 is present, it carries the vector into the owner's local frame through the in... |
| `0x7100454b90` | `CChozoCommanderAIComponent_StartGrab` | Clears +0x15d14 and owner flag +0x1c08[1], keys the owner's timeline, and stores at +0x15ebc how far short of 1250 units the owner is from the arena limit it faces (+0x15d1c/+0x15d24). It then sends a... |
| `0x71004554d8` | `CChozoCommanderAIComponent_StartKiGrabUnlessInUltimateGrab` | Returns early when the owner's (+0x30) +0x278 attack object's current entry (+0x1a0) is the entry at +0x150d0, which fn_710044fc38 initialises from oChozoCommanderUltimateGrabAttackDef (0x13c0). Other... |
| `0x7100455660` | `CChozoCommanderAIComponent_ForwardToActiveKiCounterAttack` | When the tunable flag (+0x2a of g_unk_71726c91d0) is set and the owner's (+0x30) +0x278 object has its +0x1a0 (current attack) equal to this+0x14bf0, it tail-calls fn_710042eb58(this+0x14bf0, arg). fn... |
| `0x7100455f7c` | `CChozoCommanderAIComponent_PrioritizeAttacksInList` | The function optionally clears other->list (+0x28) when +0x15d70 is set, then calls the base fn_710110bc0c(self, other, id, 2, 5). It then moves entries already in the list to its front. The entry at... |
| `0x7100456ac0` | `CChozoCommanderAIComponent_ConstructFilePathRecord` | Sets the first word to the file-path pool's empty string (g_unk_7101d47200->empty, creating the pool via UnkEnsureFilePathPool if it is null), i.e. a default CFilePathStrId, then sets +0x8=0, +0xc=-1,... |
| `0x710042bb48` | `CChozoCommanderGroundAttack_ComputeDesiredAttackPos` | It reads +0xf0 on self+0x48, which matches the reflected fDesiredDistanceToAttack of CCharClassChozoCommanderGroundAttack, and returns false if it is -1. It sets out.x to the target's x (from fn_7100d... |
| `0x710042c1f0` | `CChozoCommanderHyperDashAttack_CanStart` | Returns false unless the base test fn_710042bb38 holds. It then looks for a CChozoCommanderAIComponent through owner+0x240 (fn_710009d50c checked against fn_710044e708) and gets the target from fn_710... |
| `0x710042f13c` | `CChozoCommanderKiCounterAttack_UpdateAndSendLaunchRequests` | Calls the base update fn_710042bb44 first. It returns unless the owner's +0x240 component casts to the fn_710044e708 type, a target exists (fn_7100d7c990) and the owner has a class at +0x220. It count... |
| `0x7100434c90` | `CChozoCommanderKiGrabAttack_InitStatics` | Initialises the unit's statics: InitHeaderIds on g_unk_71726c7dd8, InitId of "fDamageChozoCommanderKiStrike" and "attack_aurascratch", InitEnum registering "CChozoCommanderKiGrabAttack::SState", calls... |
| `0x71004369b4` | `CChozoCommanderKiStrikeAttack_ComputeHyperDashPosition` | Reads def (+0x50) fields at 0xf4/0xf8, the reflected fMinHyperDashDistance/fMaxHyperDashDistance of CCharClassChozoCommanderGroundAttack. Writes *out from the owner position (field_0x44/0x54/0x64), st... |
| `0x7100439bd8` | `CChozoCommanderPowerPulseAttack_GetAttackPosKeepingMinDistToWall` | Reads the owner's x position (owner+0x44) and the facing sign from the owner's matrix (fn_710002614c(...).m[2]). It compares the gap to the commander's range edge (+0x15d1c left, +0x15d24 right) again... |
| `0x7100443b84` | `CChozoCommanderZeroLaserAttack_CheckMinXYDistToAttack` | Reads the char class at +0x50: requires owner y (+0x54) > target y + fMinYDistToAttack (0x10c) and /owner x (+0x44) - target x/ > fMinXDistToAttack (0x108); only then forwards (self, request, flag) to... |
| `0x710046f400` | `CChozoRobotSoldierAIComponent_InitAttacksAndQueriesFromCharClass` | Calls the base step fn_71003ac8f4. It casts the object at +0x10 against the CCharClassChozoRobotSoldierAIComponent getter (fn_710046d9e0) and stores the result at +0x149a0. It sets up three query bloc... |
| `0x71004712bc` | `CChozoRobotSoldierAIComponent_ApplyChargedCannonShotDamageToRequest` | After the base step fn_7101105c90, if the owner's target (+0x278 -> +0x1a0) is the component's entry at +0x14a18, it sets the request's direction from the owner's transform. It sets request+0xc8 to 1... |
| `0x7100471cb4` | `CChozoRobotSoldierAIComponent_GetDamageSourceFactor` | Through the charclass pointer at +0x149a0 it picks oDamageSourceFactorCrazyElite (0xb48) or oDamageSourceFactorCrazy (0xad8) when fn_71011057fc is true, by bAlternativeSkin (0x27790); otherwise oDamag... |
| `0x71004738e4` | `CChozoRobotSoldierAIComponent_SetCannonShotChargedOnce` | Returns at once when the bool at +0x14b20 is already set; otherwise sets it and, when the owner (+0x30) has a timeline (+0x2e8), calls fn_7100a2cb7c with id g_unk_7101649818 and the all-flags mask. In... |
| `0x7100475020` | `CChozoRobotSoldierAIComponent_InitStatics` | fn_7100475020 initialises header ids, the class id "CChozoRobotSoldierAIComponent" and the ids "shockwave", "fDamageChozoRobotSoldierExplosion", "fDamageChozoRobotSoldierExplosionElite" and "SP_ChozoR... |
| `0x71004936f8` | `CChozoWarriorAttack_UpdateSweptTriangleCollider` | Looks up a collider by name (g_unk_71726d0890) in actor->collision (+0x2a0) and removes it via fn_7100863a8c when the animation track query (fn_710117b08c) returns nothing. Otherwise it reads a node m... |
| `0x710047ad94` | `CChozoWarriorXEliteAIComponent_SendDefeatBossMlogMessage` | Builds a message with the string "#MLOG_DEFEAT_BOSS_CWXE_SHIP" and passes it to fn_7100456b7c on the game manager (g_unk_7101d47310) callback set at +0x2128, then calls the base handler fn_710048e708(... |
| `0x710048c384` | `CChozoWarriorXUltimateGrabAttack_OnEnterState6` | fn_7100486de8 binds it with BindEnterExit as the on_enter handler of states[6] (exit fn_710048c430) of the attack's state machine. The body resets the four floats at +0x138 to (0,-1,-1,-1). If the fla... |
| `0x710048c680` | `CChozoWarriorXUltimateGrabAttack_InitStatics` | Initialises the unit's statics: InitHeaderIds on g_unk_71726cf4d0, InitId with strings "ugrabsamuswarriorxintroground"/"ugrabsamuswarriorxintrowall", InitEnum of "CChozoWarriorXUltimateGrabAttack::SSt... |
| `0x710049fdc0` | `CChozoZombieXAIComponent_Destroy` | Sets the object's vtable to g_unk_7101a3d6b0+2, destroys the embedded CChozoZombieXPoisonClawsAttack at +0x146c8 (vtable g_unk_7101a3d4d0+2, its listener at +0x38, then fn_71003606c0), then calls the... |
| `0x710049fe64` | `CChozoZombieXAIComponent_DestroyAndDelete` | fn_710049fe64 sets the vtable to g_unk_7101a3d6b0+2, destroys the embedded CChozoZombieXPoisonClawsAttack at +0x146c8 (vtable g_unk_7101a3d4d0, listener at +0x38, then fn_71003606c0), calls the base d... |
| `0x71004cf1d4` | `CCooldownXBossAIComponent_ReleaseFourStrIdArray` | Calls CStrId::Reset on ids[3], ids[2], ids[1], ids[0] of a 4-entry CStrId array, last first. The static initialiser fn_71004d57f0 registers it with __cxa_atexit as the destructor of each 4-id static a... |
| `0x71004d0344` | `CCooldownXBossAIComponent_InitAttacksFromCharClass` | Calls base step fn_71003ac8f4. Casts the object at +0x10 to the class from getter fn_71004cde00 (CCharClassCooldownXBossAIComponent) and stores it at +0x149a0. Registers five embedded entries in the l... |
| `0x71004d0b00` | `CCooldownXBossAIComponent_DestroyRecordRefAndIds` | Drops a counted reference at +0x30, decrementing ref_count and calling vf_0x10 when it reaches 0, then Resets CStrId ids[5]..ids[0] in reverse order. It is called from ~UnkCooldownXRecordEntry_l4cfc28... |
| `0x71004d2cc4` | `CCooldownXBossAIComponent_UpdateHeadCollidersByLocatorHeight` | Reads the owner's (+0x30) entity (+0x228) and collision container (+0x2a0), gets the transform of locator g_unk_7101649bb8 (fn_71011735e8) and finds the collision object g_unk_71726d86f0 (static +0x18... |
| `0x71004d2e14` | `CCooldownXBossAIComponent_ScaleGrabDamageAndCheckSource` | Calls base fn_71003adaf8 first. While the owner's part at +0x260 passes fn_710113d83c, it scales the damage (+0xf8) by fn_71008c2de8 on the char class at +0x149a0 (set from CCharClassCooldownXBossAICo... |
| `0x71004d57f0` | `CCooldownXBossAIComponent_InitStatics` | fn_71004d57f0 initialises the unit's statics g_unk_71726d86d8: InitHeaderIds, string ids "head", "head_mlm", "head_grab", "CooldownXBoss", "Mixer01".."Mixer04", "ShootingGrabDamage" and similar, seven... |
| `0x71004c1f18` | `CCooldownXBossAttack_ActivateStartLavaTL` | If the bool at +0x60 is clear, it sets it and passes the id (+0x30) of the attack definition's (+0x28) entry at +0xf0 to fn_7100a2cb7c on owner->+0x2e8 with the all-flags mask. +0xf0 is the reflected... |
| `0x71004c3590` | `CCooldownXBossLavaCarpetAttack_Construct` | Calls the base-part routine fn_71004c1894, then stores the vtable g_unk_7101a3e5b8+2 (the same vtable the destructors fn_71004c55e0/fn_71004c5678 store), sets the +0x70 listener vtable g_unk_7101a22d4... |
| `0x71004c55e0` | `CCooldownXBossLavaCarpetAttack_Destroy` | Stores the class vtable g_unk_7101a3e5b8+2, clears the record count at +0x1d8, destroys the polygon-collection member at +0xa0 (fn_7100d62bd8) and the listener at +0x70, then calls the base destructor... |
| `0x71004c5678` | `CCooldownXBossLavaCarpetAttack_DestroyAndDelete` | fn_71004c5678 runs the same Destroy body as fn_71004c55e0: it stores vtable g_unk_7101a3e5b8+2 (the vtable fn_71004c3590 installs), clears the record count at +0x1d8, frees the shape at +0xa0 (fn_7100... |
| `0x71004c5c2c` | `CCooldownXBossLavaCarpetAttack_AssignRecordArray` | Self-check: returns early, then copy-assigns min(count) 0x30-byte records (flag, two triples, 20 bytes) from other, copy-constructs the rest in place, and sets count = other->count. The array has a u3... |
| `0x71004dc590` | `CDaivoSpitAttack_SetAIComponentSpitRef` | Stores GetWeakHandle(other), or null when other is null, into the UnkWeakHandle* at +0x14890 of its first argument through AssignRef, which releases the old reference. Its only caller, fn_71004dc204,... |
| `0x71004e081c` | `CDaivoSwarmControllerComponent_StartGroupColorFadesOverTimeAlive` | Calls fn_710064f42c(self, group) first. Then, for each of the group's members (+0xb8 array, count at +0xc0), it draws a random time between fMinTimeAlive (char class +0xf4) and fMaxTimeAlive (+0xf0),... |
| `0x71004e1f48` | `CDaivoSwarmControllerComponent_GetSpeedForMode` | Switches on the mode at +0x390: in mode 0, when the flag at +0x588 is set, it returns the char-class (+0x570) member at +0x828, the reflected fVomitSpeed of CCharClassDaivoSwarmControllerComponent. Ot... |
| `0x71004e2494` | `CDaivoSwarmControllerComponent_BuildAttackPathAlongTargetVelocity` | Normalises the velocity (+0x70) of the target returned by fn_7100739c64. It reads the class object at +0x570 (the same object whose +0x828 fVomitSpeed and +0xf0/+0xf4 fMaxTimeAlive/fMinTimeAlive the s... |
| `0x71004e7a4c` | `CDredhedAIComponent_GetTunableFloatForSubspecies` | Reads the character class (pointer at +0x14730) member eSubspecies (+0x600, CCharClassDredhedAIComponent::ESubspecies). When it is zero it returns the float tunable g_unk_71726c4890.field_0x40.value,... |
| `0x7100550e88` | `CEmmyAIComponent_IsCollisionHeadPart` | Returns true when `part` is non-null and its string id at +0x20 equals a function-local static CStrId built from the string "collision_head"; the first argument (self) is unused. |
| `0x710056041c` | `CEmmyAIComponent_PushBackInnerArrayCopy` | Calls self->PushBackCopy(*value) on a CRntVector<UnkInnerVec>, appending a copy of one inner array. Its only shown caller fn_71006fb3f4 is a copy constructor of the outer array: it reserves the other... |
| `0x7100563d8c` | `CEmmyAIComponent_CopyConstructObjectVector` | Zeroes data/count/capacity, copies the other vector's step, field_0x14, flags and allocator, calls Reserve(other->capacity), then PushBackCopy for each 0x100-byte UnkObject_0x100. Its only caller is t... |
| `0x7100505000` | `CEmmyGrabSamusAttack_InitInlineStrArray4FromList` | Placement-constructs four UnkInlineStr50 (0x20-byte inline storage) in `storage`. It returns early when the low half of `count` exceeds 4, and otherwise copy-constructs `strs[0..count)` into the slots... |
| `0x71005077f8` | `CEmmyGrabSamusAttack_BuildAnimationIdForKind` | Starts from fn_710050a8f8(kind), the per-kind id table ("impactemmy", "grabemmysamusprep1", "grabemmysamusqte1win"...). For kinds 7 and 13 it calls fn_71005096b4, which sets +0x7a0 to "_samus"/"_emmy"... |
| `0x710050816c` | `CEmmyGrabSamusAttack_NameHashToKnownNameIndex` | Compares the 64-bit hash at +0x0 with StringCrc64 of 19 literal names in turn ("water"->1, "speedbooster"->2, "speedbooster45up"->3, "left"->4, "right"->5, "patrol"->6, "search"->7, "chase"->8 ... "pr... |
| `0x710050a30c` | `CEmmyGrabSamusAttack_EndGrabAndCallOnEmmyGrabEnd` | Calls fn_71003609b8 on the attack, then state_machine.Request(1). If the weak handle at +0xf8 is set, it unlinks +0xe0 from its target and resets the handle. It calls vf_0xe0 on the object at +0x7a8 a... |
| `0x710050a8f8` | `CEmmyGrabSamusAttack_GetAnimIdOfGrabKind` | Builds a 14-entry table of string ids: two empty ids, then "impactemmy", "grabemmysamusnobarrierfar2", "grabemmysamusprep1", "grabemmysamusqte1" … "grabemmysamusqte2win". It returns ids[kind]. Its onl... |
| `0x710050c490` | `CEmmyGrabSamusAttack_UpdateEffectsFromCountdown` | If the start value at +0x6b8 > 0, it computes t = (+0x6c8 - 2) * (+0x6bc / +0x6b8) + 2. It stores 2.0 at +0x6d0, 0.9 at +0x6d4 and t at +0x6cc, then calls fn_710050f26c with the colours (0.3,0.3,0,0.9... |
| `0x710050ed80` | `CEmmyGrabSamusAttack_PlayGrabHandTwoRumble` | Builds a params struct whose path is the static CFilePathStrId "actors/emmy/grabhandtwo_emmy_01.bnvib" (field_0x10 = 3, field_0x28 = 2.0f). It passes the params with (false, true, true) to fn_7100d7c6... |
| `0x7100510fd8` | `CEmmyGrabSamusAttack_ResetTimersAndSendKindAnim` | Sets the timers +0x6b4 to 0 and +0x6b8, +0x6bc and +0x6c0 to -1. It takes the kind from +0x38's +0x10 (14 when there is none) and builds that kind's id with fn_71005077f8, which comes from fn_710050a8... |
| `0x71005113b0` | `CEmmyGrabSamusAttack_InitStatics` | Static initialiser of the unit: InitHeaderIds on g_unk_71726de558, calls fn_7100504d60 (the CEmmyGrabSamusAttack reflection getter), builds path ids/ids/strings ('EmmyGrabSamusAttack', '_samus', '_emm... |
| `0x7100518494` | `CEmmySearchingAction_ShouldDeferSearchStart` | Returns false when owner+0x218 is null. Returns true when the movement mode (fn_71010cc3a4) is 4 and the animation at +0x220 fails the fn_710117b348 class check, or when the E.M.M.I. AI's timer at +0x... |
| `0x7100519218` | `CEmmySearchingAction_TryStartSearch` | It calls fn_7100519cec(self,false), and if that fails retries with fn_7100519cec(self,true) after the AI's fn_71005472bc. On failure, or when +0x12b08 is zero, it calls the stop routine fn_710051857c,... |
| `0x710051cdd8` | `CEmmySearchingAction_ExpandSearchNode` | It frees the list's nodes through its allocator (vf_0x48) and zeroes count/head/tail. It then fills a CRntVector (flags 0xf) via fn_7100ad0380(self->source at +0x8, flag, mode). For each item it alloc... |
| `0x710051d56c` | `CEmmySearchingAction_OnMovementModeChanged` | The caller fn_7100519048 stores {self, fn_710051d56c} as the CEnemyMovement's listener at +0x19e0/+0x19e8. The function takes (from, to) and returns when from == to. Only on the change from mode 4 to... |
| `0x7100504534` | `CEmmyShipyardAIComponent_NotifyEmmyShipyardDead` | Builds a message from CStrId "#MLOG_DEFEAT_EMMY_SHIP" and passes it to fn_7100456b7c on g_unk_7101d47310+0x2128. It then calls fn_7100554740(self, arg) and runs the script function "CurrentScenario.On... |
| `0x71005026d0` | `CEmmyWaveMovementComponent_SetSizeAndRescaleShapeAndFX` | Writes the value to +0x5dc unless it is unchanged and bit 0 of mode is clear. It looks up the collider named g_unk_71726ddc40 in the owner's +0x2a0. If that collider's shape is of kind 2 (vf_0x18 retu... |
| `0x71005033d0` | `CEmmyWaveMovementComponent_InitStatics` | Initialises the unit's statics g_unk_71726ddc28: InitHeaderIds, the strings "damage", class id "EmmyWaveMovementComponent", the paths "actors/weapons/emmywave/fx/emmywave_explosion.bcptl" and "water_e... |
| `0x7100578c60` | `CEnemyPreset_InitStatics` | Header comment marks it as the unit's static initialiser: it calls InitHeaderIds on g_unk_71726e3ec8, registers reflection types named by strings "base::reflection::CollectionTypeMapper<base::global::... |
| `0x71005b4998` | `CHydrogigaMaelstormAttack_InitAndAddTentacleIds` | Calls InitHydrogigaAttack<fn_71005ad6a4> (the CCharClassHydrogigaMaelstormAttack getter) on self with the reflected class-data argument, then PushMove's CStrId "L01_Tentacle", "L02_Tentacle", "R01_Ten... |
| `0x71005b548c` | `CHydrogigaPolypsAttack_InitWaveCountAndTimer` | After calling the base routine fn_71005b2c58, it reads the settings object at +0x60, whose offsets match CCharClassHydrogigaPolypsAttack. It sets +0x68 to fTimeBetweenWaves (0xf0) minus 1.0. It sets +... |
| `0x71005b6e40` | `CHydrogigaTentacleBashAttack_InitFromCharClass` | Calls InitHydrogigaAttack<fn_71005b2164>(self, arg), the CHydrogigaAttack init templated on the CCharClassHydrogigaTentacleBashAttack getter 0x71005b2164. It then PushMoves CStrId("R02_Tentacle") and... |
| `0x71005b7910` | `CHydrogigaTongueSwirlAttack_InitFromCharClass` | Calls InitHydrogigaAttack<fn_71005b2544>(self, arg), where 0x71005b2544 is the reflected getter of CCharClassHydrogigaTongueSwirlAttack. It then pushes CStrId("C01_Tentacle") onto field_0x28 via PushM... |
| `0x71004496a8` | `CHyperDashAttackAction_Start` | Calls the base node's start fn_7100394bd0 first (End fn_710044a540 calls the paired fn_7100394bd4) and clears +0x69. It copies sAttack (0x30) and, when sAttackBlc (0x60) is not the empty id, overrides... |
| `0x7100449868` | `CHyperDashAttackAction_GetNamedOrCurrentAttack` | Casts the owner's component at actor+0x240 to the class from fn_710044e708. If sAttack (+0x30) is non-empty it looks the attack up by that name via fn_7101109df4; otherwise it takes the component's cu... |
| `0x7100402714` | `CRinkaRandomShootAction_PickRandomRinkaTypeForSpawnPoint` | Returns 6 if iSpawnPointIndex (+0x2c) < 0; otherwise draws rand()&0x7fff / 32767, scales it by fRinkaTypeAProbability (+0x30) + fRinkaTypeBProbability (+0x34) + fRinkaTypeCProbability (+0x38) and pick... |
| `0x7100402ee4` | `CRinkaShootAction_ForwardSpawnPointAndTypeToCentralUnitAI` | Returns 6 when iSpawnPointIndex (0x2c) < 0. Otherwise it reads the owner's component at owner+0x240 and keeps it only if its class (vf_0x0) matches fn_71004030f4, the CCentralUnitAIComponent class. It... |
| `0x71011a6ec8` | `CTunableTeamManager_InsertIntoSortedList` | Allocates a node of sizeof(UnkTeamSortedNode) through self->allocator->vf_0x40 with self->flags and copies the key into it. It walks the doubly linked list from head and keeps going while compare->vf_... |

### Rejected (placeholder kept)

- `0x71003d3a74` `CAutsniperShootAttack_OnStart`: right, evidence not true; The code supports the name: after the base attack step it sets state +0x50=1 and +0x54=0, seeds facing/target, clears the working fields, sets the angles to pi/2, stores min(fTimeC...
- `0x71003d58f8` `CAutsniperShootAttack_TryResetModeToZero`: vague, evidence not true; The control flow is described correctly: the vf_0x448 call with +0x58, early returns on !b, on hit && !a, on state 4..6 and on mode 0, then mode=0, and fn_710117abfc on the 0xf4061...
- `0x71003d82c4` `CAutsniperShootAttack_ClearTimelineIdsAndAIFlag`: vague, evidence not true; The code matches the evidence: it calls fn_71003609b8, removes two ids from the timeline at +0x2e8, sets a third to the all-flags mask, and zeroes +0x27248 on an autsniper AI, whic...
- `0x71003e6ccc` `CBaseBigFistAIComponent_SetRequestIdIfTargetWithin170`: vague, evidence true; The evidence matches the code. The target comes from fn_7100d7c990(self->owner at +0x30); the attack id is written only when fn_71010fc778 succeeds with reach < 250 and the squared...
- `0x71003dcf14` `CBatalloonGoToTargetAction_AdvanceTimersAndCheckPathTarget`: right, evidence not true; The name matches the code: it adds dt to +0x12aec, counts down +0x12af0, and returns 2/6 from the owner+0x298 → +0xb0 path's entry target kind (2 with +0x10 set, 4 with +0x20 set)....
- `0x71003f14c4` `CBigkranXSpitAttack_InitWithCharClass`: right, evidence not true; The code calls fn_71003606c8, stores the argument at +0x28 only if its class passes the check against fn_71003ef9b4 (the CCharClassBigkranXSpitAttack getter), and clears +0xd0 on s...
- `0x710044b9d4` `CCanUseHyperDashCondition_CheckCondition`: vague, evidence true; The evidence checks out: owner at +0x18, the fn_710117b348 test on animation +0x220, the type casts of ai +0x240 and attack +0x1148, the /owner+0x44 − vf_0xe8 value/ > field_0x15b8...
- `0x710058d9c4` `CCharClassGoliathAttack_GetEffectiveMaxDistance`: vague, evidence true; The evidence matches the code: fMaxDistance (+0x44) falls back to tunable field_0x28 when negative, and the function returns 0 without a Goliath AI or a value from fn_71010fc68c. W...
- `0x7100450ef0` `CChozoCommanderAIComponent_UpdateApplyingPendingTargetPush`: vague, evidence true; The evidence is accurate. The function calls fn_71010c424c, then, if the byte at +0x15d07 is set, clears it and moves the actor from fn_7100d7c990(+0x30) toward owner x ± 250 (sign...
- `0x71004280e0` `CChozoCommanderAuraScratchAttack_GetAttackPosFartherFromTarget`: right, evidence not true; The code sets out->x to `fabsf(x - first) > fabsf(x - second) ? first : second`, which picks the candidate farther from the target's x (the source comment's "nearer" is wrong). It...
- `0x710042eea8` `CChozoCommanderKiCounterAttack_ComputeHyperDashPosition`: right, evidence not true; The name fits: the function reads def+0xf4/+0xf8, which are the reflected fMinHyperDashDistance/fMaxHyperDashDistance, and writes a position into *out. That position is the owner p...
- `0x710048a070` `CChozoWarriorXUltimateGrabAttack_ApplyUltimateGrabDamageToPlayer`: right, evidence not true; The name fits: the function gets the player and its life component at +0x1c0 and builds a damage request from +0xec of the +0x710 object, which matches the reflected fUltimateGrabD...
- `0x71004d4208` `CCooldownXBossAIComponent_MoveOwnerToFixedPosition`: vague, evidence not true; The code does call fn_71010fa940, test the transform's m[3]/m[7]/m[11] within 5 of (2400, -7800, 0), and call the owner's slot 0xd0 with &pos and true when fn_7101196fd8 holds. But...
- `0x71004c3664` `CCooldownXBossLavaCarpetAttack_StartWithRandomPattern`: wrong, evidence not true; The pattern at +0x1c0 is the tunable's +0x24 (g_unk_71726d1f48) whenever that is not -1, and is chosen at random only otherwise, so "WithRandomPattern" misstates the function. "Sta...
- `0x71004df6b8` `CDaivoAIComponent_CountDownAttackTimer`: vague, evidence true; The offsets check out: the state block sits at +0x14880, the flag at +0x14884, the target at +0x14890 (non-null +0x10 sets the flag), the attack object at +0x148b8 is cast and its...
- `0x71004dc0d8` `CDaivoSpitAttack_CheckTargetOnFacingSide`: vague, evidence true; The stated facts match the code: base check fn_7100360b84, sign comparison of the target's and actor's +0x44 difference against the sign of matrix m[2] within 0.1, then fn_71004df9...
- `0x71004e997c` `CDropterDiveAttack_AimDiveAtTargetChest`: vague, evidence not true; The call to fn_71003608ac, the "Chest001" lookup in the target's collision container at +0x2a0, the +0x210/fn_71009e12d0(+0x208) fallback, the stores at +0x40/+0x58 and fn_71004e9b...
- `0x71005474f4` `CEmmyAIComponent_SendZeroToStopAndSearchAnimation`: vague, evidence true; The evidence matches the code: it returns unless fn_710117b348(owner+0x220, fn_7100c18138()) or `force` holds, then calls fn_7101176690 with a zero argument under one of three hash...
- `0x7100512b94` `CEmmyChaseAction_EndChase`: right, evidence not true; The code turns off every door's EMMY chase key (CDoorEmmyFXComponent_SetEmmyChaseKey(fx, false)), writes false to a blackboard property, releases the weak handle at +0x78 and ends...
- `0x7100507d24` `CEmmyGrabSamusAttack_ReleaseGrab`: right, evidence not true; The name fits the code: the function requests state 1, takes the "EmmyGrab" key off the registry with false, resets track 0xe on both actors, restores the player's +0x1c0 and input...
- `0x71005096b4` `CEmmyGrabSamusAttack_SetDistanceBandSuffix`: right, evidence not true; The name fits: the function sets the id at +0x7a0 to "_samus"/"_emmy" plus the first band name the chosen distance reaches, and its only caller, fn_71005077f8, appends that id as a...
- `0x710050a500` `CEmmyGrabSamusAttack_SendAnimIdToOwnerAndPlayer`: right, evidence not true; The code does send the id's hash through fn_7101176690 to the owner's +0x220 object under 0xf4061ff25a2163d6. It then sends again under 0x7c5476647f60cdaa, using either the same id...
- `0x7100511188` `CEmmyGrabSamusAttack_TickRedFadeEffectAndCountdown`: vague, evidence true; The stated mechanics match the code: the timer at +0x6b4 grows by dt, the level at +0x6d4 drops by 0.8·dt and is clamped at 0, fn_710050f26c gets +0x6d0, (0.8,0,0,level), +0x6cc, (...
- `0x7100515db8` `CEmmyPatrolBaseAction_ClearPatrolAndResetSteps`: vague, evidence true; Every stated fact checks out against the code. Behind the EmmyAI check of owner(+0x18)->ai(+0x240), it clears +0x11c, empties the list at +0x38, sets +0x2c=-1, +0xa8=0 and +0xd0=0,...
- `0x7100516964` `CEmmyPatrolSearchingAction_AccumulateTimeoutAndUpdate`: vague, evidence not true; The code does what the evidence says: it adds dt to +0x160, compares it against the AI's f32 at +0x14c10 (only when that is >0), calls fn_7100544a34(ai, g_unk_71726ded60, true), th...
- `0x7100596914` `CGooplotUndoJumpAttack_InitStateAndWriteDirectionAngle`: vague, evidence true; Every stated fact checks out: field_0x60 is cleared, the owner position goes to +0x70, fn_710059b7ec(owner->field_0x240) goes to +0x64, fn_7100594d5c(self, 1) is called, the signed...
- `0x710059f058` `CGooshockerAIComponent_SetTimelineOnOnce`: vague, evidence not true; The shown code only returns if the flag at +0x146db is set, otherwise zeroes +0x148e4, calls fn_710059e4f0(self, 1) and sets the flag; both callers (CGooplotJumpAttack_StartJump, f...
- `0x71005b63fc` `CHydrogigaPolypsAttack_SetModelMaterialColors`: vague, evidence true; The stated mechanics match the code. It looks up four fixed hashes with fn_7100146d0c, reads slot 3 of the first through fn_71001934e0, sets its alpha to 1 or 0 by the bool and wri...
- `0x710044a540` `CHyperDashAttackAction_End`: right, evidence not true; The function takes a status, calls the base hook fn_7100394bd4 (Start begins with fn_7100394bd0), lowers the commander flag at +0x15ed0 and, if the dash flag at +0x70 is set, undoe...
- `0x710044b060` `CHyperDashAttackAction_InitOwnerAndTimelineEnds`: vague, evidence true; The evidence is accurate. The function stores the owner at +0x18 and zeroes +0xbc/+0xc0. Only when owner+0x220 is set does it look up timelines 0xb6437005e0c512cf and 0xd895e97b027...

### Judged right, but held back: a behavioural name for a function nothing under src/ calls, with evidence that cites no string and no reflected member name

- `0x7100475aac` `CAIManager_NodeSetContainsOnlyValue`: It sets the result to IndexOf(v) >= 0 over unit 695's node list (head at Values()->head), then walks every node and keeps the result only while each n->value is...
- `0x71005cd094` `CAIManager_AddValueToSet893IfAbsent`: fn_71005cd094(self, v) walks unit 893's {value, next} list from head (the inlined IndexOf). It calls Values()->PushBack(v) only when no node already holds v. Th...
- `0x71003d3df0` `CAutsniperShootAttack_UpdateFacingAndMode`: Takes dt and first calls the attack base's per-frame step fn_71003609a8(self, dt). Unless fn_71010cab0c on the owner's +0x218 object says otherwise, it copies c...
- `0x71003f268c` `CBigkranXSpitAttack_UpdateStateMachine`: Takes a delta and calls the base fn_71003609a8(self, delta). It copies the requested state (+0x34) into the current state (+0x30), then dispatches on it. In sta...
- `0x7100450950` `CChozoCommanderAIComponent_RemoveAnimatedCameraCtrls`: Walks the camera-controller list at +0x58 (count/head/tail/allocator) and erases every node whose value's vf_0x0 class equals fn_71010e7f90() (the CAnimatedCame...
- `0x7100454fc8` `CChozoCommanderAIComponent_EndGrab`: Zeroes the offset at +0x15ebc that fn_7100454b90 (grab start) fills from the arena-edge distance. If the current attack (+0x1a0 of the attack holder at owner +0...
- `0x7100455554` `CChozoCommanderAIComponent_GetBoundsExtendedAroundListedEntries`: Calls the base routine fn_71011061d0(self, out) to fill an AABB (min/max CVector3D), then, when the list from fn_7100459f94 is not empty, for each entry with an...
- `0x7100471920` `CChozoRobotSoldierAIComponent_ReplaceAllOccurrencesInString`: Returns a copy of `text` (0x80-byte inline string) in which a loop of CRntString_Find(result, from, pos) splits at each match into head (first `at` chars) and t...
- `0x71004d4e18` `CCooldownXBossAIComponent_GetBoxAroundOwnerPosition`: Returns early unless fn_7100d7c990(owner at +0x30) is non-null (the target lookup used in fn_71004d4054 and fn_71004d3944). Otherwise it reads the owner's posit...
- `0x71004d559c` `CCooldownXBossAIComponent_ReserveRecordDictionary`: When self->capacity < capacity it allocates capacity*0x40 bytes of values and capacity*8 bytes of CStrId keys through allocator vf_0x40, move-constructs each 0x...
- `0x71004c4fac` `CCooldownXBossLavaCarpetAttack_End`: Undoes what the start routine fn_71004c3664 sets up: calls the base routine fn_71004c196c (the counterpart of fn_71004c1944, which Start calls), unlinks the lis...
- `0x71004c51e4` `CCooldownXBossLavaCarpetAttack_AddFlatSegmentToPolygonShape`: Builds a local outline (point vector of capacity 7, min/max bounds at ±FLT_MAX), appends `from` and `to` each flattened by fn_710007b430 to x,y with z = 0 (fn_7...
- `0x71004dc204` `CDaivoSpitAttack_SpawnAndLaunchSpit`: Spawns an actor through the factory g_unk_71726a0220 with the definition g_unk_71726d93f8 (fn_710119438c) and checks its type (fn_7100d70c20). It sets the done...
- `0x710051c9b0` `CEmmySearchingAction_StepBestFirstSearch`: It runs only while the state at +0x15f0 is 2. It takes open.nodes[0], which is kept as a min-heap. It sets the state to 3 or 4 when the open list is empty, or w...
- `0x710051cb3c` `CEmmySearchingAction_CopyRandomPathToNodeList`: Frees every node of the list through its allocator (vtable slot 9) and clears count/head/tail; takes rand() % the count at +0x12cc (the search's path list, UnkS...

Cost: $5.78 at the batch rate (ledger), $0.05 per landed name.

**Add rename.py --revert and take back five unsupported inferred names (#685, 2026-11-24).**

**`tools/rename.py --revert <addr> --reason "..."` (with `--dry-run`).** Until now an inferred name could not be
taken back: renaming to `fn_<addr>` is refused (an address placeholder is not a name) and there was no other way.
`--revert` is the exact inverse of a rename:

- drops the address's row from `data/names.csv`;
- restores `fn_<addr>` and `name_source` `unknown` in the function list (`data/functions/main_XX.csv`, through the
  same `functions.write` the rename uses);
- rewrites every use of the name in the code of the hand-written files (`src/`, `include/`, `drafts/`, `port/`,
  the set the forward rename rewrites) back to the placeholder. Comments and string literals are left alone, as
  in a rename.

It refuses an address that is not in the function list, a name the binary carries (`symbol`, `library`, `rtti`,
`reflection`, `string`, or status `L`), an address with no name (`unknown`), an inferred name the map has no row
for, an identifier another function also carries, a name spelled in a string literal, and a missing reason. The
map keeps reasons for the names it holds and no history, so a revert's reason is printed and belongs in the commit
and pull request that carry it (this one). `rename.py --check` is unchanged and passes.

The scan for tools that mention the old name moved into a helper (`tools_mentioning`) both directions share.
Tests (`tools/tests/test_rename.py`, no game data): a revert restores the map, the function list and the code; a
revert followed by the rename gives the original tree back; it refuses a name the binary carries, an address with
no name and an empty reason; a dry run changes nothing. `docs/commands.md` is regenerated.

**Five names reverted.** Two independent audits found each unsupported by the function's own code (reason given
to the tool: "audit 2026-11-24: name not supported by the function's code"):

| Address | Name taken back | Uses rewritten |
|---|---|---|
| `0x71005b3c00` | `CHydrogigaBraidAttack_CanStart` | 1 in 1 file |
| `0x7100a16a3c` | `CCaterzillaSpawnPointComponent_IncrementSpawnCount` | 1 in 1 file |
| `0x710007ecb4` | `StringBuffer_Construct` | 3 in 3 files |
| `0x71003dace0` | `CAutsniperAIComponent_SetMovementVelocity` | 3 in 1 file |
| `0x710062314c` | `CNailongThornMovementComponent_ImpactWhenOutOfRange` | 1 in 1 file |

Each is `fn_<addr>`, `unknown` again; all five stay `O`. Source files named after a reverted name keep their file
names (a rename never moved files either), and `docs/JOURNAL.md` still mentions two of the names in past entries.

**Audit clean-up: CRntFile's raw NUL byte, the reflection family's second read (#684, 2026-11-24).**

Two small clean-ups from the 2026-11-24 audit. A third (reverting five inferred names) is not here; see the end.

- **`src/base/global/CRntFile.cpp` no longer contains a raw NUL byte.** The char literal compared against in
  `CRntFile_ReadCString` (line 192, byte offset 6658) was written as a literal NUL between the quotes, which made
  search tools treat the file as binary and skip it. It is now the escape `'\0'`; the source means the same thing.
  `trymatch.py` gives the same result before and after (5 of 8 functions match, the same three non-matching with
  the same percentages), and `check.py --update` changes no status.
- **`data/family_reads.csv` records the second sampled read of the reflection family**, read at `667037e7695c` on
  2026-11-24: 20 sampled, fail (6 of 20 passed). Every failure comes from shared pieces rather than from the
  per-class text: the `CClass` constructor template and traits placeholders in
  `include/base/reflection/CClass.h`, `vf_0x0()` in `refl_TypeOf`, the attribute/field helper types and twelve
  `fn_<addr>` type getters. The row goes directly after the first read's.

**Name 133 functions in 67 classes from reviewed proposals (pool 1, round 1) (#683, 2026-11-24).**

Tier 1, round 1 of the wider naming pool. It names unnamed functions with status `O` in real-named class directories under `src/game/` that the first rule left out, either for their size (fewer than 4 or more than 40 placeholders) or because not every function in them was `O`. Run with `tools/name_batch.py build-propose --pool 1 --limit 350` from `main` (PR #678). Excluded: functions referred to by generated code, functions in `data/equivalence.csv`, and functions an earlier propose run had already answered.

- **Proposals** (`prop-w1`, 345 requests, 106 directories): 201 named, 144 declined.
- **Review** (`rev-w1`, a separate batch that sees only the code, the reflected members, the name and its one-line evidence): of 201, 176 right (16 of them with evidence not judged true), 24 vague, 1 wrong, 0 no verdict.
- **Applied: 133 names in 67 classes**, each through `tools/rename.py` (a rename changes no code). Held back by `apply`:
  - 26 unanchored names, under the rule from the 2026-11-24 audit: a behavioural name, no caller under `src/`, evidence with no string and no reflected member name.
  - 1 that `rename.py` refused: `0x7100221534` is spelled in a string in `port/`, which is on hold, so its placeholder stays.
  - 41 rejected by the review.
  - 0 for their verbs, 0 already named elsewhere.
- **Cost** (ledger, batch rate): proposals $3.55, review $2.36, $5.91 in all, $0.04 per landed name.

**A person's read of 15 applied names** (`random.Random(1501)`), each against its source: 14 accurate, 1 misleading. `0x7100301860` `CAbilityEnergyWave_EnableAbilitiesMatchingId` lives in the `CAbilityEnergyWave` directory, but it walks a `CAbilityComponent`'s ability list, so the class prefix misleads. A pool takes its class from the directory. One accurate name is weak: `CAbilityShinespark_RequestState2` names a raw state number. The tier continues: its stop is more than one wrong or misleading name.

### Applied names

| Address | Name | Evidence (cut to 200 characters) |
|---|---|---|
| `0x7100360130` | `CAISmartObjectComponent_GetUseOffsetPosition` | Returns the owner (+0x30) transform translation (m[3], m[7], m[11] of the matrix at owner+0x38) plus the up axis (column 1 via fn_710002614c) scaled by the float at +0x58 of the object at +0x40, which... |
| `0x71003601ac` | `CAISmartObjectComponent_GetSpawnDirectionAngles` | Builds a frame (fn_7100079c60) from the owner's up axis (column 1 of fn_710002614c on owner+0x38) and its side axis (column 0) scaled by -iSpawnDirection (0x54). It orthonormalises the frame with fn_7... |
| `0x71002fa2bc` | `CAbility_Destroy` | Sets the vtable to g_unk_7101a223f8[2], destroys the six value holders at +0xe8 (last first), resets the member at +0x10 (vtable g_unk_7101a22650[2], fields cleared), then calls the base destructor fn... |
| `0x71002fa3f4` | `CAbility_DestroyAndDelete` | fn_71002fa3f4 runs the same member teardown as CAbility's destructor fn_71002fa2bc (resets vtable to g_unk_7101a223f8, destroys the six value holders at +0xe8 last first, clears the member at +0x10, c... |
| `0x71002fd814` | `CAbilityEnergyWave_RefreshOwnerComponentHandle` | Only when *holder is null or (*holder)->target is null, it calls fn_7100303054(owner), a refl_FindTyped instantiation that finds a typed object in the owner, takes that object's weak handle (GetWeakHa... |
| `0x71003010e0` | `CAbilityEnergyWave_SelectAbilityByName` | Looks up the ability whose definition name (+0xc8) equals `id` in the ability array (+0x40/+0x48); if it is flagged selectable with state >= 2, it calls slot 0x90 on the previous selection at +0x68 an... |
| `0x7100301600` | `CAbilityEnergyWave_SetEffectEnabledByHash` | Takes a hash, an on flag and a world, defaulting to fn_7100defcd4's object +0x280. When off, it calls fn_710114fe8c(world, hash, 0, 0), the same call the Charge unit makes with effect-name hashes such... |
| `0x710030171c` | `CAbilityEnergyWave_ApplyClampedAmountToHandleTarget` | Reads the weak handle at +0xe8 (handle->target) and returns when either is null. Clamps `amount` to the target's f32 at +0x44. Calls fn_7100a1feac(target, value) only when the clamped value is above F... |
| `0x7100301860` | `CAbilityEnergyWave_EnableAbilitiesMatchingId` | Walks the ability list (+0x40, count +0x48). For each ability whose definition (+0xc8) has a string id at +0x20 that is non-empty and equal to `id`, it calls fn_71002f9694(ability, true); this is the... |
| `0x71003020f0` | `CAbilityEnergyWave_NotifyOtherAbilitiesInStateAtLeast3` | Walks abilities.data/count (+0x40/+0x48); for each ability != `except` whose State() >= 3 (state 7 defers to the holder), calls its vtable slot 0x138 with `except`. Caller fn_71002f9f18 passes the ent... |
| `0x71003052a0` | `CAbilityEnergyWave_EndAndNotifyScript` | Calls fn_71002fa068 on self. Unless reason == 2, fires the script event "OnAbilityEWEnd" (fn_7100305088) on the owner's script caller (+0x1e0). On the local player's gun (+0x2a8), cast to CSamusGunCom... |
| `0x7100305c24` | `CAbilityEnergyWave_GetWeaponBoostDamageMult` | Formats "fWeaponBoostDamageMult_%s" with the CStrId at offset 0 of its argument, hashes it (fn_710006663c), looks up that field in the reflected tunable object g_unk_71726af060 and reads it as an f32... |
| `0x7100308950` | `CAbilityGhostAura_ComputeTimelineTranslationLength` | Initialises a 3x4 matrix (fn_71007142e8), has fn_7100b8b3bc fill it for the timeline's tracks from frame 0.0 to timeline->frame_count with all flags set, then returns sqrtf(m[3]^2+m[7]^2+m[11]^2). Its... |
| `0x7100316018` | `CAbilityGhostAura_AssignWeakHandleToRef` | Calls GetWeakHandle(self), which creates the handle on first use, then AssignRef(&out->handle, ...), which releases the slot's previous handle. Callers (Attach, fn_710088b8d0, fn_7100932b48 and others... |
| `0x7100328b3c` | `CAbilityShinespark_RequestState2` | Reads the machine's current state at +0x6a0 (current at +0x6b0). If its id is 2, calls fn_710032dfdc(self) and returns. Otherwise stores 2 as the pending id and, when 2 <= 5 and the machine is not bus... |
| `0x7100328e68` | `CAbilityShinespark_UpdateModelUpdaterPulse` | Adds dt to the float at +0x750. Takes the component at +0x228 of the actor (+0x30 of +0xc0) when it passes the type check fn_710009d50c against fn_7100939af4. Computes t = sin(time * tunable+0x28) * 0... |
| `0x710032f4cc` | `CAbilityShinespark_SnapDirectionToTunableAngle` | Passes `out` to fn_710032f678 and looks the result up in the u32 flat map at +0x400 (values, keys, count). It reads the found entry as a direction 1-8. It then overwrites `out` with (cos a, sin a, 1),... |
| `0x710033140c` | `CAbilityShinespark_AppendU32DictionaryEntry` | On a CRntSmallDictionary<u32,u32>: when count == capacity calls Grow(step + count), writes *key to keys[count], copies *value into values[count], increments count and returns a pointer to the new valu... |
| `0x7100332dc4` | `CAbilityShinespark_SetOrAddSectionPropertyValue` | Looks up the CStrId key in the section's property arrays (props.ids/values/count of UnkSectionData from CBlackboard.h). If it finds an entry, it assigns the value through the entry's type with fn_7100... |
| `0x7100332f40` | `CAbilityShinespark_InitStatics` | Unit static initialiser: InitHeaderIds, InitTunable(&g_unk_71726b0378), registers reflected enums/flag sets "EShinesparkTravellingDirection", "TShinesparkTravellingDirectionFlagSet", "ECoolShinesparkS... |
| `0x7100336760` | `CAbilitySonar_CreateModelFromPath` | Creates the model manager on first use (g_unk_71726b0cd8), creates an object from `path` through the render pool's factory fn_7100339900 (render->field_0x218), passes its scene node at +0x8 to fn_7100... |
| `0x7100339900` | `CAbilitySonar_CreateModelInRenderPool` | Allocates a 0x248-byte object (fn_71000839a0), constructs it with `name` (fn_7100145bdc) and prepares its +0x130 member (fn_71001c08d8). If `path` is not the empty path and the load (fn_7100339a50) fa... |
| `0x7100339d48` | `CAbilitySonar_CreateSwitchObjectInRenderPool` | Allocates 0x248 bytes (fn_71000839a0), constructs a UnkSwitchObject with the name (fn_710014699c) and prepares field_0x28 (fn_71002084a8). If the path is not empty and fn_7100339ea0 fails to load it,... |
| `0x7100253988` | `CActorComponentDef_CreateByTypeId` | Looks up the registered class for `type` (fn_7100253834) and returns null unless it derives from CActorComponentDef's type (fn_710009d50c against the class getter fn_71002525c0) and has a constructor... |
| `0x7100253af0` | `CActorComponentDef_ReadFromFile` | Reads two s32 from the CRntFile via CRntFile_Read. It stores the first at +0x18 unless it is -1 and the second at +0x1c unless it is -2. It then returns the result of the object's virtual vf_0x38(self... |
| `0x71002d8274` | `CAnimTreeDef_GetNextNode` | Reads aNodes (0x18, CRntVector<unique_ptr<CAnimTreeElementDef>>), comparing a cursor at 0x40 (inside the vector's 0x30-byte span) against items + count (0x20). If the cursor is not at the end, it writ... |
| `0x71002d82b4` | `CAnimTreeDef_NextControl` | Walks aControls (0x48, data pointer +0x48, count +0x50) with the cursor at +0x70. While the cursor is not at the end it writes the pointed-to element to *out, advances the cursor and returns true. At... |
| `0x71002d82f4` | `CAnimTreeDef_GetNextLink` | Reads the reflected aLinks (CRntVector<TAnimTreeLinkDef>, +0x78, count at +0x80) and a cursor at +0xa0 inside that vector; if the cursor is not at entries+count it stores the current 16-byte entry in... |
| `0x71002db4a0` | `CAnimTreeDef_InitStatics` | Static initialiser of the unit: calls InitHeaderIds, the class getter fn_71002d6464, registers reflection types named by the strings "...CRntVector<animtree::CAnimTreeDef::TAnimTreeLinkDef>>::TKeyElem... |
| `0x71002df1a0` | `CAnimTreeElementDef_InitStatics` | Source comment identifies it as the unit's static initialiser; it calls InitHeaderIds on g_unk_71726aaa88.ids, the class getter fn_71002dbcf4, registers reflection types for the CollectionTypeMapper i... |
| `0x71002df91c` | `CAnimTreeNode_RecomputeGlobalWeightOptionallyRecursive` | Computes +0x60 times the parent's (+0x30) +0x64, or times 1.0 with no parent; if the result differs it stores it at +0x64. It sets/clears the bool at +0x20 and calls vtable slot 0x58 or 0x60 as the va... |
| `0x71002e0370` | `CAnimTreeRes_InitStatics` | Initialises the unit's statics: InitHeaderIds on g_unk_71726aadc8.ids, fills three UnkFnObj statics (fn_710000cf00, fn_710000d470, fn_710000d4f4), calls the class getter fn_71002dfda8, registers resou... |
| `0x71002d4770` | `CAnimatedNodeDef_InitStatics` | Initialises header ids in g_unk_71726a9100, calls the CAnimatedNodeDef getter fn_71002d32f8, and registers the enum TypeObject via InitEnum with the string "animtree::CAnimatedNodeDef::EAnimNodeType";... |
| `0x710021b09c` | `CAtkSoundStream_StartThreadAndPlaySound` | Calls fn_710021b7c4 on self, then fn_7100066744 to start a thread named "AtkSoundStream Thread" with entry fn_710021b2ac on the buffer at +0x50. It builds a sound desc with group 1, the path from sour... |
| `0x710021b2ac` | `CAtkSoundStream_ThreadWaitForState3` | Passed by fn_710021b09c to fn_7100066744 as the entry routine of the thread named "AtkSoundStream Thread", with the stream as its argument. Loops until the s32 at +0x1e4, read with acquire ordering, e... |
| `0x7100372864` | `CAttackAction_StartAttack` | Calls the base routine fn_7100394bd0, then clears the flag at +0x69. It copies sAttack (+0x30); if sAttackBlc (+0x60) is not the empty id, fn_7100395044 overrides that name with the value sAttackBlc n... |
| `0x7100372ba0` | `CAttackAction_Destroy` | Sets the vtable to g_unk_7101a25010[2] (the same vtable the deleting destructor fn_7100372c24 installs), releases the CStrId sAttackBlc at +0x60, destroys the CRntString sAttack at +0x30 via CRntStrin... |
| `0x7100372c24` | `CAttackAction_DestroyAndDelete` | fn_7100372c24 sets vtable to &g_unk_7101a25010[2] (same vtable as the complete destructor fn_7100372ba0), destroys the CStrId sAttackBlc at +0x60 and CRntString sAttack at +0x30, calls base destructor... |
| `0x7100368d80` | `CAttackPreset_InitStatics` | Comment marks it as the unit's static initialiser; it calls InitHeaderIds on g_unk_71726b30e0, registers the reflection types "...CRntVector<std::unique_ptr<CAttackPreset>>::TKeyElementIterator::value... |
| `0x71003b3800` | `CAutclastComputeAttackPositionAction_GetStatus` | Returns 5 when the bool at +0x38 is set and 6 otherwise; +0x38 is the flag the start function fn_71003b3188 sets once fn_71003b514c reports the segment between the positions keyed by sAttackPos (0x40)... |
| `0x71003c8cd8` | `CAutsharpAIComponent_Destroy` | Writes the class vtable g_unk_7101a2d9e8[2] into self, unlinks and clears the list link at +0x146f0 (fn_71002aeb9c), then calls the base destructor fn_7100661914; fn_71003c8d40 calls it and then opera... |
| `0x71003c8d40` | `CAutsharpAIComponent_DestroyAndDelete` | fn_71003c8d40 calls fn_71003c8cd8 (which sets the vtable to g_unk_7101a2d9e8[2], unlinks the list link at +0x146f0 and calls the base destructor fn_7100661914), then __builtin_operator_delete(self). |
| `0x7100394538` | `CBaseCondition_GetReturnStatusFromTest` | Calls virtual slot 20 (the condition test), compares its result with !bNegate (0x2c), and returns eReturnStatusSuccess (0x30) when they match, else eReturnStatusFailed (0x34). |
| `0x7100394588` | `CBaseCondition_BuildDescriptionText` | Calls vtable slot 0xa8 to get a CRntString, prefixes "NOT " when bNegate (0x2c) is set, appends "(OnSuccess=<name>)" when eReturnStatusSuccess (0x30) != 5 and "(OnFailed=<name>)" when eReturnStatusFai... |
| `0x7100394b30` | `CBehavior_AdvanceStatus` | For status 1 it calls vtable slot 0x78 and then slot 0x80(dt). For status 2 it calls slot 0x80(dt), and for status 3 it calls slot 0x88(dt). Each of these returns the new status. When the resulting st... |
| `0x7100395044` | `CBehavior_ReadStringProperty` | Reads the actor (+0x18) AI component (+0x240), looks `name` up in the blackboard (+0x1260) section g_unk_71726b7cb8 via fn_7101047270/fn_7100395c38. Falling back to the AI's class data (+0x10) and the... |
| `0x710039525c` | `CBehavior_LoadVector3DValue` | Takes the behaviour's actor (+0x18) and its AI component (+0x240), looks the name up in that component's blackboard (+0x1260) section g_unk_71726b7cb8 via fn_7101047270/fn_7100395d3c into a CVector3D*... |
| `0x71003ab270` | `CBehaviorTree_InitStatics` | Unit static initialiser: calls InitHeaderIds on g_unk_71726bc3f8, InitEnum for "behaviortree::SStatus::Enum" and "behaviortree::SCompareOperator::Enum" type objects, calls the CBehaviorTree reflection... |
| `0x710039b274` | `CBoolCondition_DescribeValueAsText` | Builds and returns a CRntString: starts from the C string g_unk_710162e2ed; if sValue (+0x40, CStrId) is not the empty id (g_unk_7101d47108->empty) it bumps that id's use count, appends its text via C... |
| `0x710039865c` | `CCanDoAttackCondition_CheckAttackCanBeDone` | If sAttack (0x38) is non-empty it resolves the attack by name via fn_7101109df4 on the actor's AI (+0x240), otherwise it takes the AI's current attack (+0x1148). It returns false without an AI, a targ... |
| `0x71002bab54` | `CCurrentEvaluator_ScoreCandidateIsCurrent` | Returns 1.0f when the object at actor+0x240 is non-null, passes the type check fn_710009d50c(vf_0x0(), fn_710046ea2c()), and its field at +0x27760 equals the candidate argument; otherwise returns 0.0f... |
| `0x71002bba34` | `CDistanceEvaluator_ScoreDistanceBetweenPositions` | Returns 0 unless the float at +0x20 is >= 0, the float at +0x24 is > 0 and +0x20 < +0x24. Otherwise it takes the Euclidean distance between the translations at +0x44/+0x54/+0x64 of the two argument ob... |
| `0x71002bca94` | `CDistanceToTargetEvaluator_ComputeNormalizedProximity` | Computes the Euclidean distance between the position (0x44/0x54/0x64) of the object returned by fn_7100d7c990(first) and the second object's position. It clamps that distance to [field_0x20, field_0x2... |
| `0x7100265e24` | `CDynamicSmartLinkGroup_LoadFromFileAndResolveLinks` | Opens its file with mode "rb" and parses the object's reflected type (vf_0x0) into self with the unit's parser callbacks (g_unk_71726a2a30). Only if the parse succeeds, it walks the links at +0x60 (vL... |
| `0x7100268c64` | `CDynamicSmartLinkGroup_GetLinkEntryGrowingToIndex` | Takes a CRntVector of 0x10-byte link entries (a file path plus a counted resource reference), the element type of the group's links at +0x60 (vLinkResources), and an index. If field_0x14 allows growth... |
| `0x71002693a0` | `CDynamicSmartLinkGroup_InitStatics` | fn_71002693a0 is the unit 351 static initialiser: InitHeaderFns(g_unk_71726a2a08), calls the class getter fn_7100264814, constructs the reflected CTypes for the strings "...CRntVector<navmesh::CDynami... |
| `0x710026c780` | `CDynamicSmartLinkRule_InitStatics` | Static initialiser of the unit: calls InitHeader(g_unk_71726a3680), the class getter fn_71002696e4, InitClass for the CollectionTypeMapper<CRntVector<navmesh::CDynamicSmartLinkRule*>> TKeyElementItera... |
| `0x710026d2e4` | `CDynamicSmartLinkRules_ParseSmartLinkKindMask` | Splits the text at "/" via fn_71000730a0 into a guarded static string list, then ORs a mask per part: "Tunnel" -> 1, "Water" -> 2, "All" -> -1, anything else 0, and returns the mask. Callers store the... |
| `0x71002b80ec` | `CEvaluator_ComputeWeightedScore` | Calls vtable slot 0x20 for the raw value; if sFunction (+0x18) is not the empty CStrId, passes the value and sFunction's text to fn_7100076020; returns the result times fWeight (+0x10). The caller fn_... |
| `0x71002ba560` | `CEvaluator_InitStatics` | Source comment marks it as the unit's static initialiser. It calls InitHeaderIds, registers the reflection types "...CRntVector<std::unique_ptr<querysystem::CEvaluator>>>::TKeyElementIterator::value_t... |
| `0x71002bedc8` | `CFilter_Construct` | Sets vtable to CFilter's vtable (g_unk_7101a21348+0x10), constructs the name at +0x8 as "XXXX" and clears bNegate (+0x10). Derived filter constructors (CMaxDistanceFilter, CMinDistanceFilter, CChozoRo... |
| `0x71002c0f70` | `CFilter_InitStatics` | Header comment marks it as the unit's static initialiser; it calls InitHeaderIds, registers reflection types named "base::global::CRntVector<std::unique_ptr<querysystem::CFilter>>" and its CollectionT... |
| `0x710026ea4c` | `CFixedDynamicSmartLinkRule_Destroy` | In the CFixedDynamicSmartLinkRule unit, it is paired with the deleting destructor fn_710026eb5c. It stores the vtable g_unk_7101a20da8+0x10 and releases the string id at +0x88, the same id the rule's... |
| `0x710026eb5c` | `CFixedDynamicSmartLinkRule_DestroyAndDelete` | fn_710026eb5c runs `delete &self` on the object whose destructor (fn_710026ea4c) restores the vtable g_unk_7101a20da8+0x10, releases the string id at +0x88, destroys the member at +0x20 via fn_710026e... |
| `0x710026ebe8` | `CFixedDynamicSmartLinkRule_ReadFromRntFile` | Reads a CRntFile in sequence (CRntFile_ReadCString for a kind, two cell-kind names and a name; CRntFile_Read into +0x70, +0x78, +0x80, +0x81, +0x90..+0x94). It stores the name as a string id at +0x88... |
| `0x710026f548` | `CFixedDynamicSmartLinkRule_ParseSolidPortalHoleKindName` | Compares its string argument with strcmp against "None", "Solid", "Portal", "Hole", "Stitched", "Forbidden" and "Any", returns 0..6 respectively and 7 for any other name. |
| `0x7100273ad4` | `CFixedDynamicSmartLinkRule_PushBackEntryByMove` | Grows the array {data, count, capacity, step} to the next multiple of step via fn_7100272474 when count >= capacity, move-constructs the 0x50-byte entry at data[count] (taking over its inner array and... |
| `0x71002740e0` | `CFixedDynamicSmartLinkRule_InitStatics` | The unit's static initialiser: it inits the TU header and twelve CVector2D unit directions at +0x18, then calls fn_710026d6d4 (the class getter) and registers reflection types by string: "navmesh::CFi... |
| `0x710039c074` | `CFloatCondition_EvaluateComparison` | Resolves fValueA (+0x38) and fValueB (+0x58), each overridden by a tunable when sTunableA/sTunableVarA (+0x48/+0x50) or sTunableB/sTunableVarB (+0x68/+0x70) are set (fn_710013c7e0), or else by a prope... |
| `0x7100380870` | `CGoToPointAction_Destroy` | Sets the vtable g_unk_7101a25e50, destroys the path member at +0x50 via fn_71002ad0dc and the CStrId sTargetPos at +0x30, then calls the base CBaseAction destructor fn_7100393ea0, all without freeing... |
| `0x71003808f0` | `CGoToPointAction_DestroyAndDelete` | fn_71003808f0 is base::refl_DeletingDtor over the CGoToPointAction tag: sets vtable g_unk_7101a25e50, destroys the path member at 0x50 (fn_71002ad0dc) and the CStrId sTargetPos at 0x30, calls base dto... |
| `0x71003972f4` | `CHasTrackAtCondition_Check` | Returns bool. It reads the owner at +0x18 and that owner's component at +0x220. It looks up the type registered under the id stored in sTrack (+0x38, id at +0x30) via fn_71000a5118 on g_unk_7101d4c8d0... |
| `0x7100389864` | `CInFuryPatrolAction_ClearFlagsAndReleaseListener` | Calls fn_7100394bd4 first. If bStopInAbort (+0x68) is set, builds an UnkParams and passes it to fn_71006f4b0c on +0x38. It then zeroes owner byte +0x13d2. If the owner's blackboard flag (section g_unk... |
| `0x710039d65c` | `CIsAtDistanceXCondition_IsSecondPosWithinXDistanceOfFirst` | Resolves sFirstPos (0x38) and sSecondPos (0x50) through fn_710039525c into vectors cached at +0x40 and +0x58. It returns false when both vectors equal g_unk_710164779c within 0.001 on every axis. Othe... |
| `0x71003a1014` | `CIsFacingToPos_IsPosInFront` | Resolves sPos (+0x38, CStrId) through fn_710039525c into a CVector3D, caches it at +0x40, and returns false if it matches g_unk_710164779c within 0.001 on every axis. Otherwise it subtracts the transl... |
| `0x710039dd34` | `CIsTargetAtDistanceCondition_IsTargetWithinDistance` | Returns false when fn_7100d7c990(self+0x18) yields null or when fDistance (0x38) is not > 0; otherwise returns whether the squared distance between the positions (0x44/0x54/0x64) of the actor at +0x18... |
| `0x710039ea88` | `CIsTargetInsideAreaOfInterestCondition_CheckTargetInsideArea` | Gets an area object via fn_7101102f3c(owner(+0x18)->field_0x240), gets the owner's target via fn_7100d7c990(owner), builds a CVector3D from the target's +0x44/+0x54/+0x64, converts it to a CVector2D (... |
| `0x71002e5c40` | `CLookAtEntityControlDef_DestroyAndDelete` | fn_71002e5c40 sets vtable to g_unk_7101a21ef0+2 and resets sEntity (0x40), then g_unk_7101a21af8+2 and resets sBone (0x10), then g_unk_7101a21718+2 and releases sName (0x8) via StringPool_Release, the... |
| `0x71002e6794` | `CLookAtPosControl_SetTargetPos` | Writes pos + the offset at +0x78 to the target at +0x58; stores the time argument at +0x94, or the default at +0x90 when the argument is <= 0; when fn_71002d603c(self) returns false it also copies the... |
| `0x71002c36d0` | `CMaxTargetDistanceFilter_IsNotWithinMaxTargetDistance` | Returns false only when fMaxTargetDistance (+0x14) > 0, fn_7100d7c990(first) is non-null and the squared distance from that object's position (+0x44/+0x54/+0x64) to second's position is <= fMaxTargetD... |
| `0x710021b860` | `CMediaStream_SetFlagBitNotifyOnChange` | Computes bit = 1 << index, sets or clears it in the u32 flags at +0x40 according to `on`, and only when the bit's previous state differs from `on` calls the object's virtual at vtable+0x60 with (self,... |
| `0x71002c45f8` | `CMinTargetDistanceFilter_Construct` | Calls the base constructor fn_71002bedc8, sets the vtable to &g_unk_7101a21498[2], zeroes fMinDistance (+0x14) and stores UnkStrId("MIN_TARGET_DIST") at +0x8. The derived CChozoRobotSoldierMinTargetDi... |
| `0x7100220d2c` | `CMovieAudioStreamNx_OpenAudioOut` | Calls nn::audio::InitializeAudioOutParameter, then OpenDefaultAudioOut at 48000 Hz with the requested channel count, and reads the output's channel count, sample format and rate. When the output rate... |
| `0x710022162c` | `CMovieAudioStreamNx_ThreadMain` | fn_7100221534 passes it as the entry function to fn_7100066744 for the thread at +0xa28 named "MovieAudioStreamNx Thread". It loops until the worker state at +0x1e4 reads 3 (acquire load). On each pas... |
| `0x7100221698` | `CMovieAudioStreamNx_AllocateBuffersAndOpenAudioOut` | Under the mutex at +0xcd8 it stores the rate and channel arguments at +0xc34, +0xc38 and +0xc30, and sets chunk sizes (0x8000) for 3+ channels. It allocates the staging movie::Buffer at +0xcc0 and the... |
| `0x7100225aac` | `CMovieStreamNx_DestroyAndDelete` | fn_7100225aac runs the inlined destructor body (sets vtable g_unk_7101a20650+2, empties the record ring at +0x408 and the word ring at +0x2c0, destroys the movie::Decoder at +0x50, calls the base dest... |
| `0x7100225ef8` | `CMovieStreamNx_ClearQueues` | Calls fn_7101239de0 on the movie::Decoder at +0x50. It then locks the mutex at +0x2a0, empties the ring of 64 words at +0x2c0 by resetting read, write and count, and unlocks. It does the same for the... |
| `0x7100226ab0` | `CMovieVideoStreamNx_ResizeFromDecoderFormatAndForward` | When state==0 and flags is true it calls movie::Decoder::GetOutputFormat on the decoder at +0x50. On a result of 0 it passes the MediaData to fn_71002268dc, which reads "width"/"height" into +0xc30/+0... |
| `0x710027497c` | `CNavMesh_ConstructLinkGroups` | Constructs five UnkLinkGroup objects in place over self->groups[0..4] (fully unrolled placement new). Its only caller, the navmesh::CNavMesh constructor fn_71002747f8, calls it on the member at +0x10... |
| `0x710027514c` | `CNavMesh_DestroyLinkGroups` | Runs ~UnkLinkGroup on groups[4] down to groups[0]. Per the file's comment, each group unlinks the objects of its first array (clearing their back-pointers), then empties and frees its three arrays. It... |
| `0x7100279600` | `CNavMesh_ReserveCellArray` | If the capacity is below the requested one, it allocates capacity*0x70 bytes through the vector's allocator (vf_0x40). It then moves each 0x70-byte cell record into the new block: the id, the vertex a... |
| `0x7100279dd4` | `CNavMesh_GrowItemArrayAt` | Calls GrowAt(index) on a CRntVector of 0x208-byte elements: new slots built by fn_71002b2e9c, moved by fn_71002b3114, destroyed by fn_71002b3328. It returns the element at `index`. Its only caller, CN... |
| `0x710027a410` | `CNavMesh_GetVertex` | Returns &array[index] of the 8-byte element array at +0x2b8 (the constructor builds it as the 'vertices' CRntVector). Callers (fn_71002afea8, SideDirection, fn_7100ebfa7c, fn_7100ebfd4c) pass a cell's... |
| `0x710027a41c` | `CNavMesh_FindCellIndexAtPoint` | Takes a 2D point; with no tree nodes (+0x408 count == 0) it tests each 0x70-byte cell at +0x290 (count +0x298) with fn_710027a5f0(mesh, point, i). Otherwise it walks the bounding-box tree at +0x400, w... |
| `0x710027da54` | `CNavMesh_NotifyCellFlagChanged` | Its only caller, fn_71002af93c, calls it with the cell's Id() and the new flag value only when the flag at +0x60 has changed. It copies the u16 and passes it to fn_7100280934 on the deferred callback... |
| `0x710027ebe4` | `CNavMesh_CopyConstructEdgeArray` | Zeroes dst data/count/capacity, copies src step, field_0x14, flags and allocator, calls Reserve(src->capacity), then PushBackCopy for each of src's count 0x38-byte UnkNavMeshEdge records. CopyCell in... |
| `0x710027f348` | `CNavMesh_ReserveCellRecordMapMap` | Reserve of the map stored at +0x360 (fn_710027563c calls it on m->field_0x360 when count == capacity, passing step + count). If capacity grows, it allocates capacity*0x28 bytes of inner maps and capac... |
| `0x710027f8ac` | `CNavMesh_ClearMapOfRecordListMaps` | For i < count it releases each string-id key (keys[i].~UnkStrIdMember). It then destroys each inner map: fn_710027fb10 empties it (releasing its keys and freeing each record array), and its keys and v... |
| `0x710027f9d0` | `CNavMesh_ReserveRecordMapArray` | Returns at once if capacity at +0xc is already >= `capacity`. Otherwise it allocates capacity*0x28 bytes through allocator vf_0x40. It move-constructs each of `count` 0x28-byte maps into the new block... |
| `0x71003a8274` | `CParallel_RemoveChildAndApplyResultPolicy` | Calls the base handler fn_7100394bd8(self, child, status). It then looks up the child in the running list (+0x70 count, +0x78 head, +0x80 tail) and erases it, freeing the entry via allocator vf_0x48.... |
| `0x71003a8a80` | `CParallel_InitStatics` | Takes no arguments and returns nothing; calls InitHeaderIds on the unit's statics (g_unk_71726bbd18), InitEnum on the TypeObject for "behaviortree::CParallel::EPolicy" (the type of the reflected eSucc... |
| `0x71003784d0` | `CParticleEnableEmission_FindFXAndSetEmission` | Calls the base routine fn_7100394bd0 and clears +0x3b. When sFX (0x30) is non-empty and the owner (+0x18) has a world (+0x280), it looks up the effect in that world by sFX's key (fn_7101152b90) and ch... |
| `0x7100378590` | `CParticleEnableEmission_GetStatusAwaitingEmissionStop` | Returns 6 when the flag at +0x3b (set by the Start routine fn_71003784d0 once it finds a live effect) is clear. Returns 2 when bEnable (+0x38) is false, bWaitEmissionStop (+0x3a) is true and fn_710020... |
| `0x710039f194` | `CRandomCondition_RollChanceAgainstValue` | Takes fValue (+0x38) as the threshold. If sValue (+0x40, CStrId) is not the empty id (g_unk_7101d47108->empty), it calls fn_7100394e2c(self, &sValue, &probability), which may replace the threshold. It... |
| `0x710038ff68` | `CScaredAction_StartAndSubscribeMessageHandler` | Calls the base routine fn_7100394bd0 and sets the state at +0x30 to 1. When owner (+0x18)->+0x220 (CAnimationComponent) is set, it points the link at +0x38 to (self, fn_7100390860), the message handle... |
| `0x7100390860` | `CScaredAction_SetStateFromMessageId` | Installed by fn_710038ff68 (the node's start) as the callback of the link at +0x38, which is registered on the owner's (+0x18) component at +0x220. It reads the message's string id, or CStrId::Empty,... |
| `0x7100390910` | `CScaredAction_InitStatics` | Initialises the unit's header ids (InitHeaderIds on g_unk_71726b71b8), calls the CScaredAction reflection getter fn_710038f7d4, and registers the enum type object via InitEnum with the string "behavio... |
| `0x710036d290` | `CSetAnimAction_WaitForAnimEnd` | Returns 6 unless the flag at +0x60 is set, and returns 5 immediately when bWaitAnimEnd (+0x42) is false. Otherwise it builds the animation name from sAnim (+0x30), overridden through fn_7100395044 by... |
| `0x710036de14` | `CSetAnimationForImpact_SelectFrontOrBackImpactAndSend` | Calls the base step fn_7100394bd0 and clears +0x4a. Reads owner(+0x18)->+0x1d0 vector (+0x100) and the result of owner->+0x1f0 vf_0x210. If the negated dot product of the two is >= 0 it copies sFrontI... |
| `0x71003746d8` | `CSetClockwiseDirBlcValueAction_SetPropToSignedMultiplierByTargetDir` | Takes the direction from the actor (+0x18) to its target (fn_7100d7c990) and tests it against the floor polygon (+0x1f0→+0x128→+0x10→+0x158, collection type 16, index +0x138) with fn_71001186d8, where... |
| `0x7100391268` | `CSetRotationAction_ApplyFlaggedAnglesToOwner` | Gets owner (+0x18) transform angle via GetAngle; replaces x/y/z with fXValue/fYValue/fZValue (0x30/0x34/0x38) when bSetX/bSetY/bSetZ (0x2c/0x2d/0x2e) are set; writes the result back with SetAngle; set... |
| `0x71003794f8` | `CSetTimelineAction_SetOrClearTimelineOnOwner` | It calls the base routine fn_7100394bd0 first. It returns early when sTimeline (+0x30) is the empty CStrId or the owner (+0x18) is null. It then takes the owner's component at +0x2e8. When bSet (+0x38... |
| `0x7100392648` | `CStopWatchAction_InitTimeLimitFromMinMax` | It calls fn_7100394bd0 on self first. It then reads sElapsedTime (0x30) through fn_7100394e2c. Only when that elapsed value lies within ±0.001 of zero does it go on: it reads fMinTime (0x3c), overridd... |
| `0x7100392704` | `CStopWatchAction_AccumulateElapsedTimeAndCheckLimit` | Reads the blackboard value named by sElapsedTime (+0x30) through fn_7100394e2c, adds the delta argument and writes it back through fn_71003954fc. It then compares the new value with the limit at +0x5c... |
| `0x7100375e84` | `CStorePosInBlcAction_StoreEntityPositionInProp` | Picks an actor: the owner (+0x18) by default; the owner's target (fn_7100d7c990) when sEntityNameBlc (+0x38) equals "Target"; otherwise the entity the game manager finds (fn_7100deba8c) by the value t... |
| `0x7100376104` | `CStorePosInBlcAction_BuildDebugText` | Starts from g_unk_710162e2ed and appends a source label: "Owner" when sEntityNameBlc (+0x38) is the empty id, otherwise the blackboard value fn_7100395044 resolves for it, or "Unknown" when that looku... |
| `0x7100377074` | `CStoreStringInBlcAction_Destroy` | Sets vtable g_unk_7101a25640, destroys the CRntString sValue at 0x38 and the CStrId sPropName at 0x30, then calls the CBaseAction base destructor fn_7100393ea0; no free, while the sibling fn_71003770f... |
| `0x71003770f4` | `CStoreStringInBlcAction_DestroyAndDelete` | Calls base::refl_DeletingDtor with the class's dtor tag: sets vtable g_unk_7101a25640, destroys sValue (CRntString at 0x38) and sPropName (CStrId at 0x30), calls base destructor fn_7100393ea0, then fr... |
| `0x71003a3b78` | `CStringEqualsCondition_Destroy` | Sets the vtable to g_unk_7101a28ac0[2], destroys sBlackboardValue (CStrId, +0x68), calls CRntString_Destroy on sRawValue (+0x38), then calls the base CBaseCondition teardown fn_7100394530(self); there... |
| `0x71003a3c88` | `CStringEqualsCondition_CheckBlackboardValueEqualsRawValue` | Returns false when sBlackboardValue (+0x68, CStrId) is the empty id; otherwise resolves sBlackboardValue through fn_7100395044(self, &sBlackboardValue, &str) into a local inline-storage string and ret... |
| `0x710036b578` | `CSwitchBetweenAIModesAction_Start` | It calls the base routine fn_7100394bd0, which pairs with fn_7100394bd4 at the top of the sibling exit function fn_710036bd8c. It caches the owner's +0x240/+0x220 into +0x80/+0x88 and returns if eithe... |
| `0x710036bd8c` | `CSwitchBetweenAIModesAction_End` | Calls the base routine fn_7100394bd4, the neighbour of fn_7100394bd0 that the start routine calls, and takes a result. On result 5 it does two things once, guarded by +0x7a: it passes ePrefixToRemove... |
| `0x71003a45a8` | `CTunableBoolCondition_GetTunableValueOrDefault` | Starts from bValue (0x38). When sCategory (0x40) and sVariable (0x48) are both non-empty, it finds the tunable object registered under sCategory in the lazily created global registry g_unk_7101d47350.... |
| `0x71003a3480` | `CWasImpacted_CheckImpactedWithinTime` | Reads the actor's AI last-impact time (+0x112c, -1 means none) and returns last < fTime (0x38); when bCheckTargetInTheBack (0x3c) is set it also requires the object at actor+0x218 to exist, its vf_0x1... |
| `0x71001a6418` | `SAlpha_UnregisterAndClearMaterial` | If the handle at +0x390 is set, it calls fn_7100169f34(unk_710b372d68, &key at +0x398) and nulls the handle. It then releases the counted resource at +0x388 and Clear()s the value-block vector at +0x3... |
| `0x71001a69a0` | `SAlpha_ReadReflectedFieldsFromFile` | Calls dst's virtual GetClass and walks the class's field array (+0xe8, count +0xf8, 0xb0-byte fields). It skips a field whose attribute (fn_710000cf10 with fn_710000bf80) is present and not 1. For a s... |
| `0x71001a7a2c` | `SAlpha_ReserveStageArray` | When v->capacity < n it allocates n*0x88 bytes through allocator->vf_0x40(size, 8, flags), move-constructs each of the count elements into the new block (vtable unk_7101a1e328), destroys each old elem... |
| `0x71001a7bfc` | `SAlpha_ApplyMaterialStateByFlags` | Takes (self, u32 flags). Each bit applies one part of the object's state. Bit 2 passes field_0x30, and when it is set field_0x34, field_0x38 and field_0x3c, to fn_710015a3e0/a680/a500. Bit 4 passes fi... |
| `0x71001a7f50` | `SAlpha_ApplyValueBlockUniforms` | Returns early unless the program at +0x390 is set and fn_71001aa028(program) gives a state. For each entry of the list it checks the three per-stage locations (+0x18/+0x20/+0x28). For each non-zero on... |
| `0x71001a9bd0` | `SAlpha_ResizeValueBlockArray` | Calls the inlined Reserve(n) (allocator vf_0x40 for n*0x38 bytes, copy-constructs each 0x38-byte block with vtable unk_7101a1e4d8 and destroys the old one through vtable slot 1, frees through vf_0x48)... |
| `0x71001a9d30` | `SAlpha_InitStatics` | fn_71001a9d30 calls InitHeader(g_unk_716e3528b0), InitEnum on the ETranslucencyType type object with the string "msapi::material::ETranslucencyType", then registers it and the ten class objects (SAlph... |
| `0x710035d230` | `SDeathImpactDisplacement_InitStatics` | Initialises header ids (g_unk_71726b2078), registers the enums "ECutPathMode" and "EXpawnAngPolicy" via InitEnum, calls fn_710035cb6c (the SDeathImpactDisplacement reflection getter at 0x710035cb6c),... |
| `0x71002adf48` | `SNavMeshPath_AddUniqueId` | Sets the byte at +0x8 to 1, returns if the s16 id is -1, scans the s16 array at +0x11984 (length u32 at +0x11980) for the id and appends it (count+1) only if absent. The caller fn_71002811b4 passes it... |

### Rejected (placeholder kept)

- `0x71002fd944` `CAbilityEnergyWave_ResetToDefaultAbility`: vague, evidence true; The stated calls all match the code. fn_71002fda50(self, true, true) and fn_71002f8848 run on each ability, the current ability is dropped through slot 0x90, and both owner compone...
- `0x71002fe82c` `CAbilityEnergyWave_UpdateHoldTimerAndAbilities`: vague, evidence not true; The evidence misstates a condition: fn_71002fe9c0(self, dt) is called when fn_710087238c(input) returns false (`if (!fn_710087238c(input))`), not when the input passes it. Also, fi...
- `0x7100300bd0` `CAbilityEnergyWave_PlayTimelineKeyAndClaimEffect`: vague, evidence true; The stated facts check out: the optional fn_71011e49fc call on the HUD's +0x2d0, fn_7100d7c828 with g_unk_7101648d40, and the lookup of hash 0x6923d83cbb01adc0 in the owner's world...
- `0x7100300ec0` `CAbilityEnergyWave_TryTriggerSelectedAbility`: vague, evidence not true; The evidence says any failure sets the hold mode to 1, but the code does not. When the energy (fn_7100a1ff18) is below the cost it calls GameManagerIdTable() and returns without to...
- `0x7100304bd4` `CAbilityEnergyWave_IsInState4WithCentralUnitEnergy`: vague, evidence not true; The code does test the effective state for 4 (7 defers to state_holder) and calls fn_71011428bc on the owner's inventory (+0x270) with g_unk_717275ac18's qualified id. That this it...
- `0x71003054c0` `CAbilityEnergyWave_UpdateRocketBallBurstEffects`: right, evidence not true; The name is anchored by the strings "specialburst_rocketball", "specialburst_rocketballcenter" and "specialburst_rocketballcharging": the function switches these on or off through...
- `0x71003327a4` `CAbilityShinespark_FindOrInsertValueByStrId`: right, evidence not true; The code hashes (*key)'s words at +0x30 and +0x34 modulo the capacity of the chained map at +0xd0, walks the bucket from fn_7100332978 and returns &node->value on a match. On a mis...
- `0x71003368fc` `CAbilitySonar_OnEnergyWaveAbility`: vague, evidence true; Every stated fact matches the code: the null return, the comparison of *(+0xc8) with fn_7100304140() ("EnergyWave" only per the unit comment), the state at +0xb4 replaced by the mo...
- `0x71002337d0` `CActor_SetScenario`: right, evidence not true; fn_71002337d0 replaces +0x1a8 and, only when the value changed, calls virtual slot 38 (+0x130) with the old value. CScenario's add fn_71011a2770 passes its own `self`, and remove f...
- `0x71002d6074` `CAnimTreeControl_SetActiveWithDuration`: vague, evidence not true; The shown code clamps the float to >= 0, stores it at +0x30 and +0x34, and calls vf_0x78 or vf_0x80 when (source->+0x8 > 0 && !+0x4c) differs from `on`, so "SetActive" fits, and th...
- `0x71002df844` `CAnimTreeNode_UpdateGlobalWeightsRecursively`: vague, evidence true; The code matches the evidence: it calls slot 0x50, recomputes +0x64 as +0x60 times the parent's (+0x30) +0x64 with the activation callbacks, and always recurses over +0x38/+0x40. T...
- `0x71003b3188` `CAutclastComputeAttackPositionAction_Start`: vague, evidence not true; The body is described accurately: it calls fn_7100394bd0 first, reads two positions through fn_710039525c using the sAttackPos (+0x40) and sAttackUp (+0x48) keys, compares the squa...
- `0x71003c8e70` `CAutsharpAIComponent_ResetStateFromOwnerAndCharClass`: right, evidence not true; The code bears out the name: after the base call fn_7100369650 it sets state +0x146d8 to 0 and reads the facing (+0x14760) and side (+0x14708) from the owner's matrix. It copies th...
- `0x71003c94b0` `CAutsharpAIComponent_UpdateDispatchingOnState`: vague, evidence true; The stated facts hold: fn_71003c94b0 calls fn_7100369c44(self, dt), then fn_71003c95d8, and fn_71003c97ec unless +0x147a9 is set. It handles +0x147a9 and +0x147ab as described and...
- `0x71003c9fd8` `CAutsharpAIComponent_UpdateRotationAccelState`: right, evidence not true; The code matches the evidence: it is case 1 of fn_71003c94b0's switch on +0x146d8, it ramps the vf_0xb0 speed × +0x1472c (fAccelIncrementation) by +0x14710/+0x14720 (fRotationAccel...
- `0x71003ca3e0` `CAutsharpAIComponent_UpdatePrepareExplosionState`: vague, evidence true; The stated facts hold: fn_71003c94b0 dispatches state 3 to it. It adds dt to +0x14714 and compares it with tuning +0x530, which is fTimeToPrepareExplosion; on timeout it calls fn_7...
- `0x71003cc7dc` `CAutsharpAIComponent_AdjustMovementVelocity`: vague, evidence not true; The branch details are accurate: mode 1 zeroes x and sets y to -800, mode 2 halves x and sets y to -600, then +0x14785, +0x1470a and finally +0x14709/+0x1470c are tested. But only...
- `0x71003cca50` `CAutsharpAIComponent_ApplyJumpImpulseOnFlag0x10`: right, evidence not true; The code returns 6 whenever bit 0x10 is set and either +0x1473c is set or the state is 2 or 3, even when +0x1470c is already set. The evidence ties the return of 6 to +0x1470c bein...
- `0x71002e077c` `CBlendNode_EvaluateAndBlendChildPoses`: right, evidence not true; The code evaluates children->first into pose when children->second->weight < 1.0, and when that weight > 0.0 it evaluates children->second into a local pose and blends channels 2 a...
- `0x710039f628` `CCanFleeCondition_CheckCanFlee`: vague, evidence true; The code matches the evidence: it returns 0 when +0x18 is null, caches the owner's +0x240 object at +0x38, and returns 1 only when that object is non-null, +0x3e is set and +0x1467...
- `0x7100377664` `CCheckCancelAttackOrderAction_CheckAttackAndReportFailure`: vague, evidence true; Every stated fact matches the code: the early returns of 2, the query fields 0x1a/0x19/0x1b with bCheckRotation (0x2c), the vf_0x58 call with the AI mode, and the owner passed to f...
- `0x710039c2b0` `CFloatCondition_BuildDescriptionText`: right, evidence not true; The code builds a CRntString of the form operand A, " ", the operator name, " ", operand B, "?". Each operand is the property name at +0x40 / +0x60 (sValueA / sValueB) if set, else...
- `0x7100387460` `CFlyingFollowPathAction_TickTimeAndGetPathState`: vague, evidence not true; The evidence misstates the limit check. When +0x73 is set and the +0x13d8 limit has not run out, the code still falls through to the +0x113c limit, so it is not 'otherwise'. It als...
- `0x710039cc98` `CIgnorePlayerCondition_IsPlayerIgnoredByMode`: vague, evidence not true; The switch on +0x24 of g_unk_71727bc558 (0 gives false, 1 gives true, 2 gives the +0x7e4 flag of fn_7100dec788(g_unk_7101d47310)'s +0x200 object, anything else gives false) is desc...
- `0x710038cd5c` `CInPathPatrolAction_PickRandomTimeBetweenGrazings`: right, evidence not true; The name fits: the function reads the blackboard floats keyed by sMinTimeBetweenGrazings (0x78) and sMaxTimeBetweenGrazings (0x80) through fn_7100394e2c, stores min+(max-min)*rand(...
- `0x710038d520` `CInPathPatrolAction_OnMessageRepickTimeBetweenGrazings`: right, evidence not true; The handler takes the message's string id, ignores empty ids, and continues only for a kind-1 message whose id equals sGrazeEndAction (+0x70) or a kind-2 message whose owner's +0x2...
- `0x71002c1e84` `CIsInNavigablePathFilter_IsCandidateOffActorPathEdge`: vague, evidence true; The evidence is accurate. The function returns true when actor+0x240 is null or the polygon at +0x68 has no edges (count minus one when not closed at +0x2c). Otherwise it projects...
- `0x71002c2734` `CLookAtTargetFilter_IsTargetMissingOrBehind`: vague, evidence true; The evidence checks out: a null fn_7100d7c990(first) returns true, the vector runs from second's field_0x44/0x54/0x64 to the result's, and false comes only when its dot with m[2]/m...
- `0x71002c46d4` `CMinTargetDistanceFilter_IsWithinMinDistance`: right, evidence not true; The name is right: the function reads fMinDistance (+0x14) and returns false when the squared distance between fn_7100d7c990(first)'s position (0x44/0x54/0x64) and second's is at l...
- `0x7100225fd0` `CMovieStreamNx_QueueBufferIndex`: vague, evidence not true; The code locks the mutex at +0x2a0, writes the u32 at the write position of the 64-entry ring, wraps it, increments the count and unlocks, and the caller passes the `index` from de...
- `0x7100226038` `CMovieStreamNx_WordRingPopFront`: right, evidence not true; The code returns *read, advances read and wraps it to entries when it reaches entries+64, and decrements count, on a 64-entry ring of u32. CMovieStreamNx_WordRingPopFront says exac...
- `0x710027fb10` `CNavMesh_ClearIdToRecordArrayMap`: right, evidence not true; fn_710027fb10 destroys keys[0..count) with ~UnkStrIdMember, calls Free() on each values[i] record vector, and zeroes count while keeping both arrays, so the name is right. fn_71002...
- `0x710027fc88` `CNavMesh_ReserveMapOfRecordArrayMaps`: right, evidence not true; fn_710027fc88 is a reserve on a map whose values are 0x28-byte inner maps of record arrays and whose keys are string ids. It returns early when capacity already suffices, otherwise...
- `0x71003a8044` `CParallel_StartChildren`: vague, evidence true; Every statement checks out: it returns 5 when +0xd8, +0xdc, +0xe0 or +0x70 is nonzero, walks the children vector at +0x30 backwards calling fn_71003aab64(tree +0x10, child), append...
- `0x71001b2d04` `CRenderRes_Destroy`: right, evidence not true; The function tears down the data object at +0x70 through one of eight callees chosen by the kind at +0x78, passes it to fn_7100083c00, clears +0x70 and then calls the base destruct...
- `0x7100390034` `CScaredAction_UnlinkAnimationListenerAndClearState`: vague, evidence true; The evidence is accurate. The function calls fn_7100394bd4, unlinks +0x38 through fn_710117b3f0 from the +0x50 handle's target, and calls ResetRef(+0x50). When fn_710117b348 accept...
- `0x71003a9484` `CSequence_AdvanceToNextChild`: vague, evidence true; The evidence matches the code: the index at +0x58 is advanced only when the state at +0x5c is 5, the child vector is at +0x30 and the tree at +0x10. A non-null child is passed to f...
- `0x710038dd0c` `CStopInIdleAction_StartAndPlayAnim`: right, evidence not true; The code does call the base start fn_7100394bd0. It sets +0x3b from fTimeWaitting being near -1, stops the navigation with a kind-5 block, and plays the sAnim name (overridden thro...
- `0x71001a7310` `SAlpha_ReadCountedPassArrayFromFile`: wrong, evidence true; The evidence holds: it reads an s32 count, reserves with fn_71001a7a2c, then adds and reads count 0x88-byte elements via fn_71001a5aa4 and fn_71001a69a0, and stores the count as a...
- `0x71002ad4f4` `SNavMeshPath_CopyAssignPointTable`: vague, evidence not true; The code and its callers show only a copy assignment of the sub-record at path+0x10: fn_71002ae2f0 on +0x8, the plain fields at +0x1194c..+0x11964 copied, CopyWeakRef on +0x11968 u...
- `0x71002ad978` `SNavMeshPath_SetTargetAndRelinkThreeLists`: vague, evidence true; The evidence checks out. Callers pass other's +0x12a68 weak target. The function unlinks the links at +0x129e8, +0x12a00 and +0x12a18 via fn_71002aeb9c when the ref at +0x12a68 is...

### Judged right, but held back: a behavioural name for a function nothing under src/ calls, with evidence that cites no string and no reflected member name

- `0x71002fd774` `CAbilityEnergyWave_AcquireLifeAndAttachInputToSelf`: Calls fn_71002fd814(owner +0x30, &life +0xe8), which fills the life weak handle only when it is empty or stale. Calls virtual slot 0x40 on every ability in +0x4...
- `0x71002fe160` `CAbilityEnergyWave_SetInputTarget`: Detaches the 'ABILITY_INPUT' listener at +0x78 from the old target (+0xc0) via fn_7100872908 and clears it. Takes the new component from +0x1d8 of the argument,...
- `0x71002fff58` `CAbilityEnergyWave_ForwardPropertyToNamedEntry`: For property key 0x678 it reads a C string from the property's stream (CRntFile_ReadCString), makes a CStrId of it, looks up the entry of that name (fn_71003000...
- `0x7100300710` `CAbilityEnergyWave_FindEnergyWaveAbilityByName`: Looks up `id` in the ability array at +0x40 with CAbilityComponent::FindByName (matching each ability's definition name at +0xc8). It returns the found ability...
- `0x7100305864` `CAbilityEnergyWave_ReadThreeStrIdsFromMessage`: When the message's stream (+0x38) has data left (pos +0x8 < size +0x20), reads three C strings with CRntFile_ReadCString, stores them as string ids at +0x390, +...
- `0x7100308a90` `CAbilityGhostAura_AppendPointIfFartherThanMinStep`: Returns false when the vector's count is 0; otherwise computes Distance(last point's pos, *pos) and, only when it exceeds 0.1f, adds that step to *walked, const...
- `0x710030ba88` `CAbilityGhostAura_TryStart`: Only acts when owner actor at +0xc0/+0x30 has a movement (+0x208), the animation track query reports no ignore flag, and state at +0x448 is 0. If the game force...
- `0x71003149a8` `CAbilityGhostAura_DestroyListener`: Stores vtable g_unk_7101a22d48+2 (the same vtable fn_7100314ac8, the constructor, installs at +0x390), then, if the counted link at +0x18 has an owner (+0x10),...
- `0x7100314c88` `CAbilityGhostAura_ResizeEntryVector`: Calls CRntVector::Reserve(n) on the vector, placement-constructs each new element from the old count up to n with the default entry (three zero words, field_0xc...
- `0x7100328408` `CAbilityShinespark_InitStateMachine`: After calling fn_71002f85c4(self), sets machine.owner (+0x6a8) to self, then for each of the five states at +0x470 (0x70 bytes each) stores {self, callback} del...
- `0x710033652c` `CAbilitySonar_ReadScaleAndCreateModels`: Returns false when source+0x38 (CRntFile) has position >= size. Otherwise it reads a float (default 1.0) into +0x3c8 and two C strings via CRntFile_Read and CRn...
- `0x71003c0760` `CAutoolGoToRepairPointAction_InitStateMachine`: Calls fn_7100023854 on self, sets the state machine (+0x2d0) owner to self, binds delegates {self, fn_71003c2868/286c/28d0/28d4/28d8} into the callback slots at...
- `0x71003ca8a8` `CAutsharpAIComponent_CheckStuckByPosition`: Every 0.1 s (adds dt to +0x14788 and resets it at >= 0.1f) it reads the owner's (+0x30) xform translation and compares it with the position stored at +0x1478c w...
- `0x71003aa8e0` `CBehaviorTree_StepFrontQueuedNode`: Takes the head entry off the list at +0x20 (frees it through the allocator's vf_0x48, decrements count, fixes tail); returns false if the list is empty or the e...
- `0x7100273eb0` `CFixedDynamicSmartLinkRule_CloneCallable`: fn_7100273eb0 allocates a new 0x18-byte object with operator new, sets its vtable to g_unk_7101a20e20 (address point) and copies the two captured words (capture...
- `0x71003a71b4` `CIf_AbortChildren`: Sets the flag at +0x7e (which the child-report fn_71003a727c checks to send status 3 instead of 2). Unless +0x7f/+0x80 are set, it calls fn_71003aad48(tree +0x1...
- `0x71003a52d8` `CInverter_ForwardInvertedStatus`: Takes a status argument, maps 5 to 6 and every other value to 5 (status == 5 ? 6 : 5), and passes the result with self to fn_71003aac0c on the object held at +0...
- `0x71002e46f8` `CLayerNode_EvaluateBaseAndWeightedLayer`: It evaluates children->first (+0x38) into a local pose and passes channels 2 and 1 of the output and local poses to fn_7100714604. If children->second's weight...
- `0x7100221938` `CMovieAudioStreamNx_ReleaseBuffersAndStreamState`: Calls fn_71002210f0 on the stream state at +0xc20. Under the lock at +0xcd8 it frees the buffer at +0xd18 (free), the source at +0xc50 (delete[]) and the stagin...
- `0x7100221b3c` `CMovieAudioStreamNx_ClearBuffersAndRequeueSource`: Calls base fn_7100225ef8, then under the mutex at +0xcd8 (fn_710006691c/fn_7100066920) destroys every movie::Buffer in both CRntVector arrays at +0xc70 and +0xc...
- `0x7100226344` `CMovieStreamNx_PopBackWordRing`: On a ring of 64 4-byte words (vtable, read, write, count, entries[64]) it steps the write position back one entry, wrapping from entries to entries+63, reads th...
- `0x71002263ec` `CMovieStreamNx_PopBackRecordRing`: Operates on a 64-entry ring of 0x18-byte records (vtable, read, write, count, entries): steps the write position back one, wrapping from entries to entries+63,...
- `0x710027a710` `CNavMesh_TestCellVerticesInBox`: For each of cell->field_0x10 sides it takes index side.a from fn_71002afe60 and looks up a 2D point in the array at +0x2b8. It tests that point against a box {m...
- `0x71002a7d54` `CNavMeshGenerator_CloneCallable`: Allocates a new object with operator new, writes the vtable g_unk_7101a21080 into it and copies self's captures into it (an owner pointer and two 16-byte pairs)...
- `0x71001b1478` `CRenderRes_InitFilePathIdVecFromArray`: It zeroes data/count/capacity of a UnkResPathVec and sets step, field_0x14 = (step != 0), flags and the allocator (GetDefaultAllocator() when none is given). It...
- `0x71002acbac` `SNavMeshPath_FindSegmentAtDistance`: Sets *segment=0 and *fraction=0, returns if count (+0x8) < 2; otherwise walks consecutive 0x120-byte elements from +0xc, takes the vec3 from slot 0x18 of elemen...

### Judged right, but tools/rename.py refused

- `0x7100221534` `CMovieAudioStreamNx_StartThreadAndOpenStream`: rename: fn_7100221534 is spelled in a string literal (an asm label?) in port/runtime/include/movie.h: rename by hand

Cost: $5.91 at the batch rate (ledger), $0.04 per landed name.

**Name 26 view-struct members from reflection (member batch round 3) (#682, 2026-11-24).**

**Round 3, the last, of naming view structs' placeholder members from reflection: 26 members in 26 structs.** These are the next 250 best-scored view structs after round 2 (#681). This is a rename only, with no change to any member's type. As before, a `u8[N]` array counts as compatible with a reflected class of exactly N bytes.

- **Proposals:** 250 structs went to the proposal requests and 249 were answered. 70 were mapped to a class and 45 members were proposed.
- **Review:** it disagreed with the class for 10 members and with 1 member on its own.
- **Guards:** they flagged 8 members, each in a struct that is never a function's own object and whose code shows no getter call or cast check for the class.
- **Applied:** 26 members. Every object is unchanged (`objsame` exact against `origin/main`), and `apply` reported no stale uses.
- **Cost:** $4.00 at the batch rate ($3.29 for the proposals, $0.71 for the review).

This round renamed fewer than 40 members, so the series stops here. Across the pilot and three rounds:

- **Renamed:** 759 members in 221 structs.
- **Cost:** $17.81 in all.
- **Not yet tried:** 342 lower-scored structs, with 395 placeholders at a candidate class's offset. Most are in directories without a real class name, which the method leaves out.
- **Type mismatches:** about 170 members across all runs were left because their types do not match reflection, mostly string ids held as `UnkStrId`, `UnkStringData*` or `u64`. They wait for a fix of the member types.

**Name 75 view-struct members from reflection (member batch round 2) (#681, 2026-11-24).**

**Round 2 of naming view structs' placeholder members from reflection: 75 members in 53 structs.** It covers the next 300 best-scored view structs after round 1 (#680). This is a rename only, with no change to any member's type. As before, a `u8[N]` array counts as compatible with a reflected class of exactly N bytes.

- **Proposals:** 300 structs went to the proposal requests. 114 were mapped to a class and 139 members were proposed, far fewer than in round 1, because these structs score lower.
- **Review:** it disagreed with 3 of the 88 classes it was shown (4 members) and with 8 single members.
- **Type check:** 38 members failed it. Most are string ids held as `UnkStrId` (12), `UnkStringData*` (6), `u64` (3) or other helper types, plus containers spelled differently.
- **Guards:** 13 members were flagged and not applied. Each is in a struct that is never a function's own object, and whose code shows no getter call or cast check for the class.
- **Applied:** 76 members agreed. 75 were applied, and every object is unchanged (`objsame` exact against `origin/main`). One struct (`UnkNode_3750e4`, one member) did not apply: the compiler reported a use belonging to a different struct, so `apply` put it back.
- **Stale uses:** `apply` reported 9 old member names in `drafts/`, each on a struct of the same name. They were left as they are.
- **Cost:** $5.15 at the batch rate ($3.88 for the proposals, $1.27 for the review).

**Tool:** `apply --drop-failed` removes the rows of structs that did not apply, so `data/member_names.csv` lists only what was applied. It has a test.

**Name 323 view-struct members from reflection (member batch round 1) (#680, 2026-11-24).**

**Round 1 of naming view structs' placeholder members from reflection: 323 members in 110 structs.** These are the next 300 best-scored view structs after the pilot (#677), all of them `src/game/` or `include/game/` views with placeholders at a candidate class's reflected offset. This is a rename only, with no change to any member's type. As in the pilot, a `u8[N]` array counts as compatible with a reflected class of exactly N bytes.

### Results

- **Proposals:** 300 structs went to the proposal requests. 179 were mapped to a class, 121 were answered `none`, and 501 members were proposed.
- **Review:** a separate request reviewed the mappings. It disagreed with 7 of the 158 classes it was shown (20 members) and with 14 single members.
- **Type check:** 109 members failed it. Most are string ids that the views hold as `UnkStrId`, `UnkStringData*`, `u64` or other helper types; see "Not renamed" below.
- **New guards** flagged 35 members and did not apply them:
  - 32 are in structs that are never a function's own object, and whose code shows no getter call or cast check for the class.
  - 3 have an ambiguous class: another candidate class has a member at the same offset.
- **Signedness:** 3 applied members have a note in `data/member_names.csv`: the view declares `u32` where reflection says `int`. Their types are unchanged.
- **Applied:** 323 members. `tools/objsame.py` in exact mode against `origin/main` reports every touched file and includer unchanged.
- **Stale uses:** `apply` reported 39 uses of a renamed member's old name, all in `drafts/`. Each names a file-local struct with a common name (`UnkSelf`) at the same offset, so they are most likely other structs. They were left as they are.
- **Hand check of 15 random applied names:** all 15 agree with the class and the code's use.
- **Cost:** $6.88 at the batch rate ($4.32 for the proposals, $2.56 for the review).

### Tool changes (`tools/member_batch.py`)

These follow the audit and the code review of #677. Each has a test.

- **`agree` guards:**
  - It flags a member when another candidate class of the unit has a different member at that offset. A member shared through a common base does not count as a second one.
  - It flags a struct that is never a function's own object when the code shows no getter call or cast check for the class. An "own object" is a first parameter, or the struct's own methods or constructors.
  - The flagged count is printed per run.
- **`agree` provenance:**
  - It refuses a review run that was not built from the given propose run.
  - It matches each review to its proposal by `custom_id`.
  - Two votes for one member count as a disagreement.
- **Signedness:** a signed/unsigned difference goes in a new `note` column; the type is not changed.
- **`apply`:**
  - It refuses to write a generated file or anything outside `src/` and `include/`.
  - It runs `objsame` in exact mode against `--base`. A struct whose rename changed an object goes back as it was and is listed, together with any struct that shares a file with it.
  - It reports old member names it could not check: in `drafts/`, in `port/`, and in preprocessor branches other than include guards.
- **Limits and spend:**
  - Output is capped at 8,000 tokens. The pilot's answers used at most 3,157.
  - `name_batch.estimate` now prices the worst case at each request's own limit.
  - The ledger is read again just before each submit.

### Not renamed: type mismatches, pilot and this round

Fixing the member types is a separate job.

| Count | Reflected | View declares |
|---|---|---|
| 32 | `CStrId` | `base::global::UnkStrId` |
| 22 | `CStrId` | `base::global::UnkStringData *` |
| 16 | `CStrId` | `u64` |
| 8 | `CStrId` | `base::UnkStrIdMemberOf<...>` |
| 8 | `CName` | `u64` |
| 7 | `CStrId` | `UnkId_968a84` |
| 6 | `CStrId` | `UnkAccessPointEntry_b45a2` |
| 4 | `CStrId` | `unk_prop_bag::UnkName *` |
| 4 | `CFilePathStrId` | `UnkStringData *` |
| 2 each | `CStrId` | `UnkStrIdBase`, `UnkTwoStepStrId<...>`, `UnkEmptyStrId`, `UnkCopiedId_ovb0136`, `UnkIdData_b44a2 *`, `UnkTextEntry_l3a4774 *` |
| 15 | other | containers spelled differently (`CRntVector<unique_ptr<...>>` as `UnkOwnedList` and similar), and records of unknown size |

**Let name_batch propose for the wider pools, and guard its spending and apply (#678, 2026-11-24).**

Extends `tools/name_batch.py build-propose` to the wider naming pools, now that the 258 fully matched classes of 4 to 40 functions are done.

- `--pool 1|2|3` replaces `--classes` when given. 1: real-named class directories under `src/game/` (any depth, so `src/game/animtree/CBlendNode` counts). 2: real-named class directories outside `src/game/` (`src/base/`, `src/engine/` and the like). 3: unit directories without a class name, meaning `Unk...` directories anywhere outside the generated ones, plus the top-level `src/game_*` folders. In a pool each directory takes only its own files. A subdirectory is its own unit.
- A pool leaves out functions that `data/equivalence.csv` lists and functions that an earlier propose run already answered, named or declined (every `build/name_batch/*/proposals.csv`). As before, it also leaves out functions that generated code refers to and functions that are not `O`.
- `--limit N` takes whole directories, in order of their lowest unnamed address, up to N requests.
- Pool 3 uses the no-prefix form. The request names the unit rather than a class and asks for a verb phrase that describes the function on its own. The rules gain one line for it. `proposals.csv` gains a `unit` column so the review of such a name sees the same framing.
- `apply` holds back a name judged right that uses a role word the fixed verbs replace (`Ctor`, `Dtor`, `Constructor`, `Destructor`, `Deleting...`, `StaticInit...`, `...UnitStatics`). Round 2 let 8 of these through to PR #672. It lists them in `apply.md`.

**Spend and safety fixes**, from a code review now that two workers spend against one ledger. Each has a test.
- *Orphan batches.* `submit` writes `intent.json` before `create`. A run whose create never returned still counts as pending, and it cannot be submitted again. The new `reconcile` command lists the account's batches through the SDK and reports any batch id the ledger lacks, with its usage, plus any intent that has no batch. Run once on 2026-11-24, it found 21 batches on the account, all 21 in the ledger ($33.80), and no unmatched intent.
- *Budget.* A lock file (`build/name_batch/submit.lock`) is held around reading the ledger, estimating and submitting. The ledger and pending runs are matched by batch id, so a reused run name is counted rather than skipped. The 40-dollar member cap is now checked inside `name_batch.py`'s submit for any `member*` run, whichever tool submits it.
- *Apply.* `apply` recomputes the verdicts from `results.jsonl` and refuses a `verdicts.csv` that differs. It holds, and lists, an address that `data/names.csv` already names or that another run's verdicts approve.
- *Lookup.* A qualified name (`CFoo::Update`) is matched only as `CFoo::Update` or inside the body of `CFoo`, and its callers only as `CFoo::Update` or as a member call in a file that names `CFoo`. Before this, the last component alone could pick up `CBar::Update`.
- *Key.* The key is stripped of whitespace. `ANTHROPIC_BASE_URL` set to anything but `https://api.anthropic.com` is refused, and the message names the host only.
- *Unanchored names.* An audit of 40 applied names found 2 vague ones of one kind. A behavioural name (not a fixed role) for a function that nothing under `src/` calls, whose evidence cites no string and no reflected member name, is now held by `apply`. The reviewer rules now call such a name vague, and the proposer rules say to decline it.

Dry runs on `origin/main` (no API call; worst case and likely case at the tool's estimates, which ran well above the real cost in last night's rounds):

| Pool | Requests | Directories | Worst | Likely |
|---|---|---|---|---|
| 1 | 2,146 | 630 | $396 | $147 |
| 2 | 174 | 27 | $31 | $12 |
| 3 | 2,054 | many | $400 | $141 |

**Apply 600 reviewed inferred names from PRs #666 to #676, in the fixed role verbs (#679, 2026-11-24).**

This lands the reviewed inferred names of PRs #666 to #676 together, in place of merging them one by one (they all conflict in `data/names.csv`). On one branch from `origin/main`, every row that each of the eleven branches adds to `data/names.csv`, compared with its merge base, was applied again through `tools/rename.py`, with its stated reason. A rename changes no code: `check.py --update` passes, and all 605 renamed functions stay `O`.

**Totals.** 600 names from the eleven pull requests: #666 8, #667 17, #668 6, #669 21, #670 4, #671 42, #672 68, #673 104, #674 119, #675 100, #676 111. Five more names already on `main` were renamed for the verb fix. `data/names.csv` now has 1,015 names. The per-batch records are the pull requests themselves: each lists its applied names with their evidence, the reviewer's verdicts, what it held back and its cost.

**Verb fixes (13).** A destructor is `<Class>_Destroy`, a deleting destructor `<Class>_DestroyAndDelete`, a unit's static initialiser `<Class>_InitStatics`. Round 2 (#672) let 8 names through outside these verbs, and `main` had 5 `_DeletingDestroy` names. Each keeps its reason.

| From | Address | Was | Now |
|---|---|---|---|
| #672 | `0x71004c0de0` | `CCooldownXBossFireBallDef_InitUnitStatics` | `CCooldownXBossFireBallDef_InitStatics` |
| #672 | `0x71004d7d80` | `CCooldownXBossFireBallMovementComponent_InitUnitStatics` | `CCooldownXBossFireBallMovementComponent_InitStatics` |
| #672 | `0x71004fabc8` | `CEmmyProtoAIComponent_Destructor` | `CEmmyProtoAIComponent_Destroy` |
| #672 | `0x71004fac90` | `CEmmyProtoAIComponent_DeletingDestructor` | `CEmmyProtoAIComponent_DestroyAndDelete` |
| #672 | `0x71004fd8f0` | `CEmmyProtoAIComponent_InitUnitStatics` | `CEmmyProtoAIComponent_InitStatics` |
| #672 | `0x7100587c9c` | `CCharClassGoliathXAIComponent_Destructor` | `CCharClassGoliathXAIComponent_Destroy` |
| #672 | `0x7100587cf4` | `CCharClassGoliathXAIComponent_DeletingDestructor` | `CCharClassGoliathXAIComponent_DestroyAndDelete` |
| #672 | `0x71006390f0` | `CPoisonFlyAIComponent_DeletingDestructor` | `CPoisonFlyAIComponent_DestroyAndDelete` |
| main | `0x71005a4304` | `CGroundShockerAIComponent_DeletingDestroy` | `CGroundShockerAIComponent_DestroyAndDelete` |
| main | `0x71005b40a8` | `CHydrogigaBraidAttack_DeletingDestroy` | `CHydrogigaBraidAttack_DestroyAndDelete` |
| main | `0x710069f244` | `CScourgeAIComponent_DeletingDestroy` | `CScourgeAIComponent_DestroyAndDelete` |
| main | `0x71006de820` | `CVulkranAttackManager_DeletingDestroy` | `CVulkranAttackManager_DestroyAndDelete` |
| main | `0x710074f058` | `CBossCameraCtrl_DeletingDestroy` | `CBossCameraCtrl_DestroyAndDelete` |

No name in `data/names.csv` now uses `Ctor`, `Dtor`, `Destructor`, `Deleting...`, `StaticInit` or `InitUnitStatics`.

**Duplicate addresses.** No address appears in two of the eleven branches. The one overlap had already been settled on the branches: #671 held back its names for `0x710045b8e0`, `0x710045ee14` and `0x710045ef18` because #670 names those addresses. So #670's names land: `CChozoCommanderSentenceSphereMovementComponent_ApplyRadius`, `CCharClassChozoRobotSoldierCannonShotAttack_Construct` and `CCharClassChozoRobotSoldierCannonShotAttack_DestroyAndDelete`. No new name collides with a name already on `main`.

**Left for later.** The review runs judged about 40 more role functions right, or judged them wrong only for their verb (`_Dtor`, `_StaticInit...` and the like). They are not in any branch's `data/names.csv`, so they are not here. They could be named in the fixed verbs after a fresh review. `tools/name_batch.py apply` now holds such names back (PR #678).

### Spot check: 20 names drawn at random

Python `random.Random(2411).sample(rows, 20)` over the 600 applied rows (taken in PR order, then address), shown sorted by address. Evidence is cut to 200 characters.

| PR | Address | Name | Evidence (from `data/names.csv`) |
|---|---|---|---|
| #671 | `0x7100497e30` | `CChozoWarriorAIComponent_DestroyStrIdTriple` | Body is self->~UnkStrIdTriple(), which releases three string ids in reverse order. Its only caller, the unit's static initialiser fn_710049d630, registers it with __cxa_atexit on g_unk_71726d1248.fiel... |
| #672 | `0x71004c0de0` | `CCooldownXBossFireBallDef_InitStatics` | Never called by name; it is the unit's static initialiser. It calls InitHeaderIds(&g_unk_71726d7350.ids) and CCooldownXBossFireBallDef::refl_GetClass(). It builds reflection types from the name string... |
| #672 | `0x71004ec294` | `CDropterAIComponent_InitDiveAttackAndCreateEffects` | Calls the base initialiser fn_7100369490, then checks that the object at +0x10 is a CCharClassDropterAIComponent (fn_710009d50c against getter fn_71004eb2d0) and stores it at +0x14738. It appends the ... |
| #672 | `0x710058a6e4` | `CGoliathXBurstProjectionBombMovement_SpawnBombOrTrackerFxAtOwner` | Calls fn_7100ac77c0 first. Reads target(+0x230)->actor->ai(+0x240); when that passes the fn_7100587ee4 class check, copies its +0x14c70..+0x14c7c into +0xdac..+0xdb8. Disables the old effect at +0x510... |
| #672 | `0x7100600ae4` | `CKraidAIComponent_GetBoxAroundTargetOrBase` | Falls back to the base component's box (fn_71011063a4) when the word at +0x1140 is 0 or the slot at +0x14e38 is set. Otherwise it takes the target actor (fn_7100d7c990 of the owner at +0x30) and write... |
| #673 | `0x71006b4900` | `CShelmitPlasmaRayAttack_RemovePlasmaRayColliderAndEffects` | Looks up the collider keyed by g_unk_7172706938 (the unit's static at g_unk_7172706920+0x18, initialised to "plasma_ray") in the owner's collision container (+0x2a0) via fn_71008640a4, and returns ear... |
| #673 | `0x7100719d00` | `CAudioComponent_FindLinkBySoundHandle` | Walks the 0xb0-byte entry array at +0x70 (count at +0x78) and returns the first entry whose flag at +0xa9 is clear and whose handle at +0x0 resolves (ref non-null, serial match, serial != -1) to the s... |
| #673 | `0x7100725cc0` | `CBillboardCollisionComponent_MoveMappedKeyCountToId` | Searches the flat map at +0x140 (values, keys, count) for `key`. If `key` is found, it decrements the counter at counters (+0x190, CRntVector grown on demand via GrowAt) for key->info->id (key +0x10, ... |
| #674 | `0x710079ccb8` | `CCharClassCollisionComponent_ColMatDictEraseAt` | Takes the CRntSmallDictionary<CStrId, EColMat> (the type of mExplicitCollisionMaterials at 0xa0) and a pointer into its values array. It computes index = it - values and destroys keys[index]. If index... |
| #674 | `0x71007bc738` | `CDroppableMissileComponent_AddFiveToOwnerItemCapped` | Returns early if owner is null or owner+0x270 (inventory) is null. Reads the amount of the item id at +0xb8 via fn_7101142928 and adds 5.0f. Reads the amount of the item id at +0xa8 as the cap. Clamps... |
| #674 | `0x71007dcd50` | `CCharClassEventPropComponent_InitStatics` | Initialises header ids, the "EVENTPROP" id and the "EventPending"/"EventLaunched"/"EventFinished" properties (g_unk_717271ebc0/ebe8/ec10), calls the class getter fn_71007db898 and fn_71007dbb18, and r... |
| #674 | `0x71007ec35c` | `CForcedMovementAreaComponent_QueryNamedColliderHit` | Takes a CStrId name, finds that collider in the collision container fn_710043acb4 returns for the owner (+0x18) via fn_71008640a4, and returns false if the container or collider is missing. Otherwise ... |
| #674 | `0x710084888c` | `CHyperBeamGun_CopyAssignEntryVector` | if self != other: self->Clear(), self->Reserve(other->capacity), then PushBackCopy of each of other->count 0x14-byte UnkHyperBeamEntry_ovb0127 elements (the copy resets field_0x10 to -1.0f); returns s... |
| #675 | `0x71008e3808` | `CPowerBombBlockLifeComponent_HideBreakPartsAndColliders` | For each model part (owner +0x30 → model +0x50 → data +0x138), if its name contains "_BREAK" it calls fn_7101172780 (hide); otherwise it calls fn_7101172764 (show). For each collider in owner +0x2a0, ... |
| #676 | `0x7100a527f8` | `CSPBTutoLogicAction_UpdateCentralUnitTutoPrompts` | Returns unless enabled (+0x159); after fn_7100a55ac8 gets the tutorial composition (game manager +0x2270, its +0x10); while +0x11 is set, closes it (fn_7100b8903c) when the +0x1a0 object of +0x1b0 has... |
| #667 | `0x7100aaa914` | `CBombMovement_QueryHits` | queries the collision tree (game manager +0x608 +0x820) with a shape built from the position and size, keeps up to 32 hits and hands each to the hit dispatcher fn_7100aaaaf4 |
| #676 | `0x7100ca6e64` | `CBTObserverComponent_UpdateObservers` | Takes a float dt; returns early when fn_7100dec788(g_unk_7101d47310) gives no player, the player's +0x1b8 state is null, or that state's +0x70 equals 2. Otherwise it walks every observer in the array ... |
| #676 | `0x7100ca720c` | `CBTObserverComponent_ClearKeyedEntries` | Takes the u32-keyed dictionary of 0x80-byte entries (at +0x128 in its callers). When values is non-null it destroys each of the count entries: it nulls the slots each entry's links vector points back ... |
| #676 | `0x7101173a04` | `CModelUpdaterComponent_ShowRandomNode` | Reads the part count at model(+0x50)->slots(+0x138)->+0x78->count(+0x34), returns if zero, picks (rand()&0x7fff)%count, then for each part calls fn_7100199420(parts, &part key id, i == pick). Its only... |
| #669 | `0x71011ace00` | `CCharClassComponent_DestroyAndDelete` | the deleting destructor: the teardown of complete destructor fn_71011acd74 (vtable g_unk_7101cb5818, entries +0x30 destroyed and freed, base fn_710025373c), then frees the object |

**Name view structs' placeholder members from reflection: a batch pilot (#677, 2026-11-24).**

**A pilot: hand-written view structs' placeholder members take the names the game's reflection already has.** Most hand-written code reads a reflected class through an `Unk...` view struct with `field_0x34`-style members, while `data/reflection_fields.csv` names that class's members by offset and type. A member here takes a reflected name only when three things hold: the struct is a view of that class, the member sits at the reflected member's offset exactly, and the code uses it as that type. These are sourced names (reflection), not inferred ones. No name comes from anywhere but the table.

### `tools/member_batch.py`

It follows `tools/name_batch.py` and reuses its helpers (request shape, token counting, `submit`, the ledger, `make_client`). `name_batch.py` gains `answer_of` (a result's JSON before any schema check) and `append_ledger`. Its behaviour is unchanged.

- **`scan`** finds every `Unk...` struct under `src/game/` and `include/game/` that declares `field_0x..` members directly. For each it lists the candidate classes:
  - the directory's class (nested classes too) and its `CCharClass`;
  - the classes whose getters the code calls (`data/reflection_types.csv`);
  - reflected class names the code mentions.

  It then counts the placeholders that sit at a candidate member's offset. No API call is made.
- **`build`** makes one request per struct. A request holds:
  - the struct's definition;
  - its members' offsets and types, as the project compiler lays them out (`-fdump-record-layouts`);
  - the code that uses it: the defining file whole when it is short, otherwise whole functions, bounded;
  - each candidate's reflected members by offset and type, bases included.

  It asks which class the struct is a view of, or none. For each placeholder it asks for the reflected member at that offset whose type agrees with the code's use, or to keep the placeholder, with the evidence as facts in the code. Settings: model `claude-opus-5-5`, adaptive thinking, effort `high`, a JSON-schema output.
- **`build-review`** makes a second, separate request per mapped struct, from the same sources. It shows only the mapping and its stated evidence, not the first answer's reasoning, and asks for agreement with the class and with each member.
- **`submit`, `status` and `fetch`** read results by `custom_id` and check `stop_reason` first. Rows go to the shared ledger `build/name_batch/ledger.csv` with kind `member-*`. `submit` refuses in two cases:
  - this tool's runs plus pending runs plus the new batch's worst case would pass `--cap`, which defaults to 40 dollars;
  - the whole ledger would pass `--budget`, which defaults to 180 dollars.
- **`agree`** writes rows to `data/member_names.csv` (path, struct, placeholder, name, class, offset, reflected type, view type, evidence). A member gets a row only when all of these hold:
  - the review agrees with both the class and the member;
  - evidence is stated;
  - the name is the chosen class's reflected member at the compiler's offset of the placeholder exactly;
  - the types are compatible, meaning the same size and kind. For example, a bool or a one-byte int for a bool, a four-byte int for an int or enum, a float for a float, a pointer for a pointer, the same class, a vector's floats, or a `u8[N]` of exactly the class's size. The class sizes come from `reflection_types.csv` or the compiler's layout of the project's own headers.
- **`apply`** is the scripted rename. It can be re-run after merging `main` and skips anything already renamed. For each row it renames the member in the struct's body. It then compiles the file, or every hand-written includer of a header, with `-fsyntax-only`, and renames each use the compiler reports for that struct and member, including `offsetof` arguments. It repeats until the code compiles. If the compiler reports anything else, the struct goes back as it was.

### Pilot results

The pilot took 40 structs, the best-scored, at most two per directory, from directories with real class names.

- **Mapped:** 34 structs were mapped to a class and 6 were answered `none`. One of the 34 (`UnkStateObject`, viewed as `CUsableComponent`) mapped no member.
- **Proposed:** 384 members, out of 742 placeholders.
- **Review:** the reviewer agreed with every class. It disagreed with 23 members:
  - 16 in `CCharClassAttack`'s view `UnkStruct_71003641fc`. The code only stores defaults there, and the reviewer did not accept the stated evidence.
  - 6 copy-only members of `UnkDropItemCrazyEvent_ovb0136`. They are copied into a params struct and never used as their reflected type.
  - one member with no evidence stated.
- **Type check:** it left 26 members:
  - `CStrId` members that the views hold as pointers or helper types;
  - vectors of `unique_ptr` that the views spell as other containers.
- **Renamed:** 335 members in 32 structs, in 36 files (2 headers). `tools/objsame.py` in exact mode reports all 34 compiled files unchanged.
- **15 sampled names, checked by hand against the code:** all 15 agree with the use and the class. Three examples:
  - `iBehaviorPresetMax` = -1 sits next to the hand-named `fProbability` in `CCharClassAIAttackEvent`'s constructor.
  - `oDamageSourceFactorPolyps` is a 0x70-byte block destroyed whole. That is `CDamageSourceFactor`'s size.
  - `eType` is a `u32` copied into a vibration description's type slot.
- **Cost:** $1.79 at the batch rate ($0.95 for the proposals, $0.84 for the review). That is about half a cent per renamed member.

### Reach

`scan` finds 6,776 view structs with 21,994 placeholders under `src/game/` and `include/game/`. Of these, 1,232 structs have 2,711 placeholders at a candidate class's reflected offset, and 1,143 of those structs are in directories with real class names. The pilot landed 65% of its pre-scored placeholders, but it took the best-scored structs. Over the rest of the tree, expect about 1,000 to 1,500 more members for roughly 10 dollars.

### Not done

- The type rule rejects members that the views hold as `CStrId*`, `UnkStrId` and similar. Those need the view's type fixed first.
- Records of unknown size and templates spelled differently never match.

**Add tools/name_batch.py: name review and proposals through the Message Batches API (#665, 2026-11-24).**

Adds `tools/name_batch.py`, which reviews inferred function names through the Claude Message Batches API and can later propose them. It follows the PR #649 model: an independent verdict of right, vague or wrong, a check on whether the stated evidence is true of the code, and a hard spend stop. This PR makes no API call. The billed steps are left to the coordinator.

**Subcommands.**
- `build-review --branch B` makes one request for each name the branch adds to `data/names.csv`, compared with its merge base with `origin/main`.
- `build-review --proposals FILE` reviews a propose run's names. The reviewer sees only the name and the evidence line, not the proposer's reasoning.
- `build-propose --classes FILE` asks for names for the `fn_<addr>` functions with status `O` in the listed class directories, or a decline with its reason. Functions that generated code refers to are skipped, as in PR #649. On `CTrainUsableComponent` and `CMapAcquisitionComponent` it finds exactly PR #649's 6 declined functions and 4 skipped ones.
- `submit`, `status`, `fetch` send the batch, poll it, and store the raw results, `verdicts.csv` or `proposals.csv`, and a ledger row.
- `apply` needs a clean tree at `origin/main`. It renames only names judged `right` whose evidence was judged true, through `tools/rename.py`. It writes `apply.md` for a PR body and prints the cost per landed name.
- `cost` prints the ledger.
- `--dry-run` builds the requests without contacting the API. A build without it counts input tokens with the free `count_tokens` endpoint.

**Request shape.** Model `claude-opus-5-5`, adaptive thinking, `output_config` with effort `high` and a JSON-schema format. There is no `tool_choice` and no prefill.
- The system block holds the rules and naming conventions, and carries cache breakpoint 1. It says that a vague or unsupported name is worse than a placeholder.
- The first user block holds the class's reflected members (the class and its `CCharClass`, from `tools/gen_fields.py`) and its defining files. It carries breakpoint 2 when the class has more than one request.
- The last block is per function: the defining file, up to 6 whole calling functions, the proposed name and the stated evidence. It also notes anything that was left out.
- A class's requests are adjacent. The TTL is 5 minutes by default (`--cache-ttl 1h|off`).

**Results.** They are read by `custom_id`. `stop_reason` is checked first: `refusal` or `max_tokens`, an error, a cancel, an expiry or JSON outside the schema all count as no verdict. Server-side `fallbacks` are not set, because the API reference says the Batches API rejects them.

**Spend stop.** The ledger records each run's input, cache-write, cache-read and output tokens, and whether cache reads happened. Dollars are at the batch rate (Opus 5.5: $4 input, $20 output, $0.20 cache read, 1.25x or 2x for cache writes, then 50% off). `submit` refuses when the ledger total, plus the worst case of runs submitted but not yet fetched, plus this batch's worst case would go over `--budget` (default 180). The worst case assumes no cache read lands and every request uses all of `max_tokens`.

**Credentials.** The key is read only from `DREAD_NAMES_API_KEY` and passed by `api_key=`. `ANTHROPIC_API_KEY` is never read. The value is never printed or written.

**Dry runs (estimated at 3 characters per token):**

| Branch | Requests | Input tokens | Worst | Likely |
|---|---|---|---|---|
| `names-s4-3` | 35 | ~202k | $6.10 | $2.39 |
| `names-s4-4` | 27 | ~160k | $4.71 | $1.84 |
| `names-s4-5` | 17 | ~71k | $2.89 | $1.18 |
| `names-s4-6` | 32 | ~217k | $5.65 | $2.20 |
| `names-s1-4` | 18 | ~74k | $3.06 | $1.24 |

Every definition was found, and no request had to leave anything out.

**Not verifiable without a live call:** whether cache hits land inside a batch (the reference says they are best-effort), exact token counts, whether the rules block passes the 512-token cache minimum, and the SDK's real result objects. These are read through `to_dict()`, which the tests stand in for with dicts.

**Declare every reflected class the rule selects (1,068 classes) (#648, 2026-11-24).**

**The generated class declarations now cover every reflected class the rule selects: 1,068 classes (was 22), with their reflection sources in the declared-class form. Every regenerated source compiles to the same functions as on `main`.** This runs #638's pilot and #642's class ownership over the whole family, after settling the five points the review of #642 raised.

### Totals

- **Classes declared:** 1,068 headers under `include/reflected/` (1,068 of 2,355 reflected classes).
- **Reflection sources in the declared form:** 1,054 files of `src/reflection/` (1,032 more than before).
- **Reflection functions written as class members:** 8,606, that is 1,068 getters (`DREAD_REFLECTED_DECLARED_*`) and 7,538 `T::refl_...` definitions. 1,100 field offsets are `offsetof(T, member)`.
- **Classes left out, by first reason** (`gen_classes.py --rule` prints this tally):

| Reason | Classes |
|---|---|
| A member type has no declaration here (`CRntVector<T>`, `CGameLink<T>`, enums, ...) | 523 |
| `src/reflection/` names a type nested in it (`X::Y`), which a namespace of its name declares | 386 |
| Nested in another reflected class | 172 |
| A hand-written source defines a type of its own name (it would be a second, different definition) | 122 |
| Its reflection source does not convert | 44 |
| A unit opens a namespace of its name (the `CTunable*` statics, or a namespace-form subclass) | 24 |
| Its layout does not fit (overlap, misalignment, past the end, or the wrong size) | 16 |

Every exclusion is by rule in `tools/gen_classes.py`. `data/class_scope.csv` is now `class,reason` with the one row `*`; a row with a reason would exclude a class the rule cannot see, and none is needed.

### The five review points

1. **Key functions.**
   - Every generated class other than a root now declares `~T() override;` out of line. A root already declares `virtual ~T();`. A `dtor` row in `data/class_methods.csv` replaces either.
   - The destructor is defined nowhere here, so it is the class's key function: no unit emits a weak copy of the virtual table or of the implicit destructors, and none is defined twice.
   - **Proof:** I compiled every source of `src/reflection/` and every source that includes `reflected/` (2,134 files), on `origin/main` and on this branch, and compared code bytes and relocations function by function, plus each object's defined symbols.
     - 2,132 objects are identical.
     - Two objects differ: the pilot's two hand-written `refl_Construct` units (`fn_71010f2b68`, `CCameraFX_OscillationShake_b36.cpp`). They lose only the accidental weak copies: the virtual tables of `CCameraFX`, `CCameraFX_Shake` and the constructed class, and their D0/D2 destructors. None of these maps to an address. Every other function in those objects is byte-identical, and `check.py` keeps both `O`.
2. **`CBaseObject` slot 3 (`vf_0x18`): it holds, so it stays on `CBaseObject`.** I matched every virtual table whose slot 0 calls a reflected class's getter to its class: 2,331 tables of 2,319 classes, under 60 roots.
   - All 1,201 tables under `base::core::CBaseObject` have a slot 3.
   - 1,118 of them share one implementation, `fn_7100023854`, across unrelated families: camera effects, components, behaviour-tree actions, presets and others.
   - 27 `CCharClass*` components override it in the same slot family.
   - The `GUI::CDisplayObject` subtree (56 tables) overrides it with `fn_71011cd128`.
   - `CAttackPreset` and `CEnemyPreset`, reflected as roots, also carry `fn_7100023854` there.
   - The other roots (`CTrack`, `CEvent`, `CAttack`, ...) are separate hierarchies, unaffected. `CTrack` tables mostly have only 3 slots, so the slot belongs on `CBaseObject` and nowhere higher.
3. **The rule now covers compiling.** I checked each new rule by compiling every unit.
   - **Per-unit namespace clash:** a unit that would see a declared class, through a class it converts or that class's bases, and also open a namespace of its name leaves that class and its subclasses out. A unit opens a class's namespace through a block it keeps in the namespace form, its parent's getter declaration, or the `CTunable*` statics `refl_fields_added` and `refl_tunable`. This counts **24** classes, most of them the CTunable form. The pilot's 81 failing files are otherwise covered by the nested-type rule.
   - **Nested types:** a type nested in the class and named anywhere in `src/reflection/`.
   - **Size:** the layout must reach the reflected size. This caught `STransition`, which has 8 bytes of data but a reflected size of 0x10, and its 13 subclasses.
   - **`base::global::CFilePathStrId`** is no longer a spellable member type: its declaration has 8 bytes, and a reflected member takes 0x10. It made three classes fail their size assert.
   - **Second definitions:** a hand-written type of the same name, as `struct_check.py` reads it. This counts 122.
   - **Views, reported without blocking:** `gen_classes.py --views` lists declared classes whose hand-written unit (a directory or file named for the class) still defines `Unk...` types. It lists 235 classes in 1,017 rows. It is a heuristic, so many rows are only the unit's other objects. It finds the known camera-shake views: `UnkMotionShake_l0f1e24` (`CCameraFX_MotionShake`), and `UnkCameraShake_ovb0108` and `UnkShakePos_ovb0108` (`CCameraFX_Shake`). It also finds `UnkCameraFXShake`, `UnkOscillationShake_ovb0130` and `UnkSteadyCamera_l769408`.
4. **Speed:** `src/reflection/` is read once per run, children are indexed once per type table, and each base's verdict is memoised. `--rule` took 11.7 s before this and takes 0.5 s with the old rule; with the larger rule (a scan of hand-written types and of every unit) it takes 2 to 10 s, depending on the file cache.
5. **`fn_71010f3d20`**
   - It is now `CCameraFX_Shake::CCameraFX_Shake`, recorded through `rename.py` (`data/names.csv`, `data/functions/main_10.csv`). `check.py` keeps it `O`.
   - The clone generator was **not** rerun into the tree. Rerunning `gen_clones.py` on this base adds a clone at `0x710000051c` (`CStrId_Destroy`), the duplicate seen on `main`. As asked, I left `src/clones/` alone, so `clones_06.cpp` still declares `void fn_71010f3d20(char*)`.
   - The clone that calls it is `CCameraFX_CrossShake::refl_Construct`, through the `dtor_call_clear` shape. Removing that declaration means giving the clone a constructor call (or a declared-form source like RandShake's) once the duplicate is fixed.

### Other generator changes

- **Fewer `refl_` declarations:** each header declares only the `refl_` functions its class has, named in `data/functions/` or by a source, plus `struct refl_Description`. `DREAD_REFLECTED_CLASS_MEMBERS` is gone from `ReflectedClass.h`.
- **Fewer `using` lines:** `gen_reflection.py` drops `using base::reflection::ClassOf/ClassOfDestructorFirst/Destroy/DestroyDestructorFirst` from declared-form files that no longer name them.
- **Getters kept for hand-written callers:** `gen_class_getters.py` keeps a declared class's `fn_<addr>` getter in `UnkClassGetters.h` while a hand-written source still calls it by address. 304 of the 1,068 are kept so; the other 764 leave.
  - Moving those 514 hand-written callers onto `T::refl_GetClass()` is follow-up work. Each would need the class header, and many define their own types.
- **Tests:** key function, `refl_` subset, size rule, unit clashes and nested names, and the `using` pass.

### What remains for the excluded classes

- **Member types (523):** declare `CRntVector<T>`, `CGameLink<T>`, `CPooledList<T>` and the reflected enums. #638 sized this at a few days.
- **Nested types (386 + 172):** emit nested declarations inside the class header, so `X::Y` can live in class `X`.
- **Hand-written types of the same name (122):** merge each into the tables, as #642 did for two views.
- **CTunable statics (24):** make them static data members, which needs a way to bind their addresses without asm labels.
- **Layout misfits (16) and `CFilePathStrId`:** fix the type's size or add a second root layout.

**Match four sibling-slot functions (lean batch, 600 B to 2 KB) (#664, 2026-11-24).**

A lean batch of untried `U` functions (no row in `drafts/INDEX.csv`), 600 bytes to 2 KB, each with a hand-written `O` function in the same vtable family and slot (`tools/vtables.py`), given as the reference. Run from a cloud container with the user's own 2.1.0 exefs; setup reproduced 96,116 O before any matching.

Matched (4 of 48 tried):
- `fn_7100413720`, CCharClassAIComponent's destructor
- `fn_71007e0ef4`, CCharClassEventScenarioComponent's destructor
- `fn_710084607c`, CHyperBeamGun's reset
- `fn_71011608b4`, CLifeComponent's property handler

Not matched: 43 filed as drafts (`from` = `sib-cloud-1`): 16 control flow, 15 calls, 12 operations, none registers-only, so the permuter and `equiv_test.py` had nothing to judge. One function, `0x71009d2558`, was never started (its worker's context ran out) and has no row, so it stays untried. The closest drafts are `0x71003f67b0` (96.7%, store order in a params block), three usable-component start steps near 90% that share one blocker (the original keeps the `state > 14` guard as a separate test, ours merges it into the later range check), and `0x71010d9a1c` (87.9%).

Deviations from the batch shape in `tools/batch/README.md`, both from the brief this run was given, for the owner to judge:
- Functions of 600 bytes to 2 KB, not 400 bytes or less.
- The 93-function pool spans 89 units, so one unit per worker would have meant one function per worker. Workers instead took 6 functions of one vtable family, ordered by slot. Six functions this size is too many: one worker's context ran out before its sixth.

Cost: about 2.29 million subagent tokens for 8 Sonnet workers, about 572,000 per match, against 100,000 to 250,000 on the earlier sibling batches. That is over the brief's stop line (250,000 per match over 20 functions), so no second wave was launched; 45 of the pool stay queued and untried. `usage.py` could not tie these transcripts to addresses (the brief was passed as a file), so the figure is the harness's per-worker totals.

What the workers learned, reusable:
- A field tested with `cbz` or `cmp w, #0` is a `u8`, not a `bool`.
- A by-value struct argument made of separate 8-byte stores is separate scalar arguments; passing them as such took one draft from 40% to 84%.
- Locals at function scope keep their own stack slots, the first declared at the highest address; block-scoped ones can share. Declaration order sets the frame size.
- Workers spent many attempts re-running `try.py` (including `--full`) only to reread a diff; a brief should say that every graded run counts.
- Kit gap: `coord.py file` rehomes a draft's relative includes from `build/lean/drafts/`, where they resolve to nothing, so 17 drafts first graded "build fails". Their includes were rewritten for their own folders and regraded; all 43 build.

Recommendation for the next batch: 3 functions per worker at this size, or go back to 400 bytes or less.

**Name 26 functions in 10 classes of naming range 2 (inferred) (#663, 2026-11-23).**

Before: 26 functions in ten classes of naming range 2 (0x710058a369 to 0x710079f5c0, by each class's lowest function address) were still called `fn_<addr>`.

After: they carry inferred names (`name_source` `inferred`), applied with `tools/rename.py` with one reason each. Names only: no code, layout or struct changes. `rename.py` also updated callers in `drafts/` and declarations in `include/game` headers.

**How the classes were chosen.** From this batch on I follow the pilot's (#649) per-function rule: a class may have functions that generated directories reference; those functions are skipped and listed below, and the rest of the class is named. Classes read with no names landed: CInfesterBallAIComponent and CKraidAIComponent (their functions are in the declined list).

**Names** (evidence is what the code shows; offsets are into the object named):

| address | name | evidence |
|---|---|---|
| `0x7100591968` | `CGoliathAIComponent_RequestSuperGoliathSetup` | when the actor's name is SP_Goliath_B_goliath, requests the sub-area setup SuperGoliath_CoreX_Env from the sub-area manager (fn_7100eea3fc, the request also made by CCharClassSetSubAreaSetupEvent) |
| `0x71005951fc` | `CGooplotJumpAttack_Update` | runs the base attack update (fn_71003609a8) with dt, then the jump's state machine: state 0 returns early unless the manager test passes (fn_710059d7e4), counts time (calling fn_710059531c on the AI flag at +0x121e) and goes to state 1 past the duration at +0x7c when the target has no object at +0x2b0, +0x680, +0x10; state 1 goes to state 2 on the flag at +0x60 |
| `0x71005944e8` | `CGooplotJumpAttack_CanStart` | after the base start check (fn_7100360b84), needs fn_7100d7bea0 of the owner, its AI flag at +0x121e, a landing point (fn_710059462c) and jumps left at +0x147f8; when the Gooplot character class (AI +0x1610) is in mode 1 and the owner's AI is a CGooshockerAIComponent, the Gooshocker check's negated result replaces the jumps-left test |
| `0x7100594c08` | `CGooplotJumpAttack_StartJump` | override of the base attack start (calls fn_71003608ac first): records a time of 0 for the owner, takes the two tunable words, finds the landing point, stores the owner's position in the attack and its AI component, tells a Gooshocker AI, and enters state 0 |
| `0x71011a76ec` | `CTeamManager_FindMemberValue` | walks the member list (head at +0x10) and returns the value of the node whose weak reference targets the given entity, FLT_MAX when there is none |
| `0x71011a6c9c` | `CTeamManager_UpdateTargetDistances` | sets each node of the member list (at +0 of the manager) to the planar (2D) distance between the member's position and that of the actor fn_7100d7c990 gives for it |
| `0x71011a726c` | `CTeamManager_AddMember` | appends a node with a weak handle to the target (value FLT_MAX, flag clear) unless a node for that target is already in the member list |
| `0x71011a6d50` | `CTeamManager_RebuildSortedList` | empties the sorted list at +0x70, then inserts each member whose component fn_710024fbc8 accepts, with the value fn_710110587c makes of it |
| `0x71005a0a48` | `CGroundShockerAttack_CanStart` | the base attack start check (fn_7100360b84) and a target (fn_7100d7c990); when the owner's AI is a CGroundShockerAIComponent (getter fn_71005a4004), also that fn_71005a4be8 is false and its own answer (fn_71005a4cf0) |
| `0x71005a0bc0` | `CGroundShockerAttack_Reset` | calls the attack reset part (fn_71003609b8, which other attacks' reset/end overrides also call), clears +0x30, unregisters the listener at +0x40 and drops its owner, sets the floats at +0x38 to -1, then calls fn_71005a50ec on a CGroundShockerAIComponent owner AI; no vtable store |
| `0x71005a17b0` | `CGroundShockerAttack_InitStatics` | static initialiser of the unit: registers CGroundShockerAttack (refl_GetClass fn_71005a020c), the enum CGroundShockerAttack::EState and the ids attack_hit_init and attack_hit_end |
| `0x71005a4260` | `CGroundShockerAIComponent_Destroy` | restores vtable g_unk_7101a4ee08 (the one CGroundShockerAIComponent::refl_Construct stores), destroys the embedded CGroundShockerAttack at +0x146d0, then the base (fn_71005a24b0) |
| `0x71005a4304` | `CGroundShockerAIComponent_DeletingDestroy` | the same destruction as CGroundShockerAIComponent_Destroy, then operator delete |
| `0x71005af734` | `CCharClassHydrogigaPolypsAttack_Construct` | runs the base constructor, stores vtable g_unk_7101a50368 (the one CCharClassHydrogigaPolypsAttack::refl_Construct stores), sets iAttackPattern -1, fTimeBetweenWaves 5, uMinNumWaves and uMaxNumWaves 5, and builds the three pattern vectors at +0x100, +0x128, +0x150 |
| `0x71005af994` | `CCharClassHydrogigaPolypsAttack_PickUnbreakableFarPattern` | returns a random element of the vector at +0x100, tUnbreakableFarPatterns in the reflected fields; it does not check for an empty vector |
| `0x71005af9d8` | `CCharClassHydrogigaPolypsAttack_PickUnbreakableMiddlePattern` | returns a random element of the vector at +0x128, tUnbreakableMiddlePatterns in the reflected fields; it does not check for an empty vector |
| `0x71005afa1c` | `CCharClassHydrogigaPolypsAttack_PickUnbreakableClosePattern` | returns a random element of the vector at +0x150, tUnbreakableClosePatterns in the reflected fields; it does not check for an empty vector |
| `0x71005b1e00` | `CPolypFallPattern_InitStatics` | static initialiser of the unit: registers CPolypFallPattern (refl_GetClass fn_71005ada84), the CRntVector<std::unique_ptr<CPolypFallPattern>> types and CCharClassHydrogigaPolypsAttack (refl_GetClass fn_71005af03c) |
| `0x71005b3c00` | `CHydrogigaBraidAttack_CanStart` | passes on (arg, mode) to the base attack check fn_71005b2ec4 and fails with it; when the owner's AI is a CHydrogigaAIComponent (getter fn_71005ba098) and the target has an object at +0x208, also needs the AI flag at +0x149b8 and both of that object's tests (fn_71009e6f9c, fn_71009e6434) false |
| `0x71005b3cf8` | `CHydrogigaBraidAttack_UpdateCollider` | after the base step fn_71005b2fe0, looks up the braid's collider (id g_unk_71726eaa10) and sets its box to span from the owner's position to a node of the owner's entity, 200 units high |
| `0x71005b40a8` | `CHydrogigaBraidAttack_DeletingDestroy` | restores vtable g_unk_7101a505c8 (the one CHydrogigaBraidAttack::refl_Construct stores), destroys the listener at +0x70, then the CHydrogigaAttack part and CAttack's, then operator delete |
| `0x71005bf060` | `CHydrogigaAIComponent_PublishAndDecayValue` | writes the float at +0x149d8 as "Value" into the property bag at +0x80 of the owner's +0x220 component, then moves it towards zero by twice dt without crossing it |
| `0x71005c7210` | `CInfesterShootAttack_Reset` | calls the attack reset part (fn_71003609b8, which other attacks' reset/end overrides also call), then unregisters the listener at +0x38 from its owner's target and drops the reference at +0x50; no vtable store, so not a destructor |
| `0x71005c7830` | `CInfesterShootAttack_InitStatics` | static initialiser of the unit: registers CInfesterShootAttack (fn_71005c5ddc), the enum CInfesterShootAttack::EState and the ids shoot, turn_shoot and relax |
| `0x71005cb1e4` | `CInfesterAIComponent_UpdateCombatTimeout` | unless the frozen component (+0x2c8, CFrozenComponent) is frozen, adds dt to the timer at +0x146d8; once it reaches the time at +0x146d4, sets bInCombat and bFleeBeforePush false in the blackboard, resets the timer and sets +0x146dc |
| `0x71005cb0b8` | `CInfesterAIComponent_Update` | takes dt and runs the base update (fn_7100369c44); unless the actor's state is 2, runs CInfesterAIComponent_UpdateCombatTimeout when +0x146d0 is 1 and writes the target's position as vPlayerPos into the blackboard |

**Declined** (left as `fn_<addr>`):
- CGoliathAIComponent: `0x71005916b4` (referenced from a generated directory); `0x7100590cc0` (referenced from a generated directory); `0x71005917a8` (returns a hit kind (2, 6 or 0) from the base check and collision ids; what the kinds mean is not shown); `0x7100590fc4` (the same kind of hit classification after another base check; meaning of the kinds not shown); `0x7100591b54` (reads a tunable float by a name hash from vtable slot 0x858; which value it is not shown); `0x7100590e68` (base step fn_71003ad278, then writes +0x620 of the object at +0x14a30 into a tunable field by a name hash; meaning not shown).
- CGooplotJumpAttack: `0x7100596304` (referenced from a generated directory); `0x7100595ca4` (state 3 and hand-off to the manager member at +0x138 when jumps are left, else to the AI's fn_710059aa2c; what the hand-off does is not shown).
- CTeamManager: `0x71011a67b8` `0x71011a69b8` `0x71011a6b68` `0x71011a7110` `0x71011a7554` `0x71011a75f0` `0x71011a7730` `0x71011a7a18` `0x71011a73c0` (referenced from a generated directory); `0x71011a7cb4` `0x71011a7d88` (two identical comparator thunks forwarding to a function pointer; which comparator class each belongs to is not shown); `0x71011a78a8` `0x71011a793c` `0x71011a7b90` `0x71011a7c24` `0x71011bbd2c` `0x71011bbdc0` `0x710059d82c` `0x710059d8c0` `0x710066a41c` `0x710066cad0` (destructors of generic reference-list containers, several from other units; their classes are not shown); `0x71011a6ec8` (inserts into the sorted-list object at +0x70 of the manager, which has its own vtable; a container method, not a CTeamManager one, and the container class is unnamed).
- CGroundShockerAttack: `0x71005a1010` (referenced from a generated directory); `0x71005a0af4` (after the base fn_71003608ac sets the pair at +0x30 to (0, 1) and hooks callback fn_71005a178c to the tracked object; purpose not plain from the body).
- CGroundShockerAIComponent: `0x71005a4510` `0x71005a48b0` (referenced from a generated directory); `0x71005a53fc` (sets a target's id to a unit id when fn_71005a514c accepts it; neither is understood); `0x71005a5110` (writes (value - 184.168) / 200 into the property bag under an id whose text is not shown); `0x71005a5488` (base step fn_7101108124, then a timer restore and facing toward the target; which event it answers is not shown); `0x71005a4be8` (tests a timer, the CCharClassGroundShockerIsVulnerableTrack class and the frozen state; no one word (busy, vulnerable) is shown by the code).
- CPolypFallPattern: `0x71005af7e4` (referenced from a generated directory).
- CHydrogigaBraidAttack: `0x71005b4494` `0x71005b3e60` `0x71005b42d4` (referenced from a generated directory); `0x71005b39d8` (base start, a callback hooked to the tracked object and the collider created; which slot it fills is inferred only from the base).
- CHydrogigaAIComponent: `0x71005c3ac0` `0x71005c2500` `0x71005c1ec0` `0x71005c2b2c` `0x71005c0e74` `0x71005c2e80` `0x71005c01ac` (referenced from a generated directory); `0x71005c05b0` (marks a damage request when its source matches one of five unit ids whose texts are not shown); `0x71005c3d38` (handles one message id (text not shown) by clearing a flag of the sub-area manager); `0x71005c437c` (clears two counters and passes flagged collision entries to fn_71005c11fc; neither is understood); `0x71005c023c` (sets a phase field to a tuning value or -1; neither is named); `0x71005c11cc` (returns a counter and advances it modulo a constant; what it counts is not shown); `0x71005c00fc` (fills a box from the base and grows it 1180 units up; one of several box-filling slots (Kraid has two), so which box it is is not shown).
- CInfesterShootAttack: `0x71005c7640` (referenced from a generated directory); `0x71005c70e0` `0x710060cd30` (two identical sends of an id through a shared helper; which event each answers is not shown); `0x71005c6914` (base start, animation channel resets and a callback hook; which slot it fills is inferred only from the base); `0x71006a55e8` `0x71006a9208` (the same reset body as CInfesterShootAttack_Reset but in other units; their classes are not shown).
- CInfesterAIComponent: `0x71005cafa4` `0x71005ca8d4` (referenced from a generated directory); `0x71005cbcb4` (picks a side for fn_71005cbe00 from the target's x; what fn_71005cbe00 decides is not shown); `0x71005ccb5c` (after the base message handler, clears bScared when the message's +0x20 is set; which message is not shown); `0x71005cb424` (base step, animation channel changes and a value send by unknown hashes; meaning not shown); `0x71005cc96c` (a path search toward the target returning a 2D point; what the point is used for is not shown); `0x71005cb394` (sets one of two flags from an owner slot and an animation class; meaning not shown).
- CInfesterBallAIComponent: `0x71005d0530` `0x71005cffd0` (referenced from a generated directory); `0x71005d2634` (a thunk forwarding all arguments to fn_71005d21c0, which is not understood); `0x71005d2334` (a navigation-mesh test of the hit cell's neighbour against a cell; what it decides is not shown); `0x71005d09a8` (tests the point two radii ahead against a shape found through a registry; which shape is not shown); `0x71005d1cf4` (sets a target point and a velocity from a speed object; no reflected member or string names the motion); `0x71005d0884` (after the base step, sets a flag and sends a timeline id, or calls fn_71005cfa94; meaning not shown).
- CKraidAIComponent: `0x71005fcf9c` `0x71005fcc40` `0x7100601a74` `0x71005ff92c` `0x71005ff9c0` `0x7100600194` `0x7100601cb4` `0x71005d95ec` `0x71005e2638` `0x71005ed664` (referenced from a generated directory); `0x7100600ae4` `0x7100600734` (two different box-filling slots (around the target, or the arena corners); which box each is is not shown); `0x7100600b94` (fills a damage-like request after the base and sets fields from the target's helper; the fields are not named); `0x71005fc978` (an animation event handler by track hashes; the events are not named); `0x71005fc728` (base step, listener drop, a send to the player and an input change; what it finishes is not shown); `0x71005fd088` (true when the target's helper holds it; a static Head id is built but unused, so the purpose is unclear); `0x71005fd5cc` `0x71005fe760` `0x71005fe88c` `0x71005fd9cc` `0x71005fe634` (mouth-timer and animation sends by hashes; the ids are not named); `0x710060086c` (base step and a block of target-helper flags; meaning not shown); `0x71005fd258` (forwards to fn_71005fd134 after a base test; neither is understood); `0x71005fbdb0` (after the base, registers eight callbacks with offsets; what they are is not shown); `0x7100600c98` (sends by hashes and pushes a list of flags to the target; meaning not shown).

**Independent review.** Two fresh subagents that had not seen my reasoning each got the sources and 25 names drawn at random, and checked the stated evidence against the code.
- First review (seed 20261126, 25 of 28): 23 right, 1 vague (`CGroundShockerAIComponent_IsBusy`: the code tests a vulnerable track, not "busy"), 1 wrong (`CTeamManager_InsertSorted`: its `self` is the sorted-list object at +0x70, not the manager). Both were reverted. It also found evidence gaps (the attack reset part fn_71003609b8 is called by reset/end overrides, not by destructors; a missing base start call; an unsupported "grounded"); those reasons were corrected.
- Second review on a new sample (seed 20261127, 25 of 26): 25 right, 0 vague, 0 wrong. Four reasons it found incomplete were corrected in the second commit.

**Cost.** This session so far, including all four reviews and reading for later batches: about 225k output tokens, 1.13M cache writes and 99.7M cache reads, about $62 at the pilot's rates. Over the 56 names landed in #658 and here that is about $1.11 per name; the reading already done for later batches is in that figure.

**Notes for later.** Some file comments still contradict the new names: `CInfesterShootAttack_Reset`'s file calls it a destructor body, and the Gooplot CanStart file says the Gooshocker check is "also" needed where the code replaces the jumps-left result. Local statics (`fn_X::s_name`) are renamed with their function, so `objsame` symbol names change with them; my compare maps those back too.

**Separate or merge more differing type copies: 182 to 156 names with differing texts (for review) (#653, 2026-11-23).**

Batch 4 of the type names that hand-written sources define with different texts (after #618, #628, #632 and #635). **For review, not to merge yet:** the merges below are judgement calls about which copies are one object.

| `tools/struct_check.py` | origin/main | this PR |
|---|---|---|
| names with differing texts | 182 | 156 |
| ... with a function body in one | 95 | 81 |

- **Renames (148 copies of about 40 names, about 250 files).** A copy is renamed `<Name>_<suffix>` together with every file that must change with it: the files one translation unit sees, plus every file declaring or defining a function or global with the name in its signature. New this time: where a shared header only forward-declares the name, just the declarations tied to the renamed copy's functions take the new name, and the header gets a forward declaration of it next to the old one (39 copies), so each user has its own declaration and name. When a rename gave an enclosing type a new differing text, the enclosing type's copy was renamed in the same step (10 copies). This covers `UnkParent`, `UnkManager` and `UnkObject` (split by translation unit; `UnkObject`'s copy in `CFXComponent/fn_7101152b90.cpp` stays, since renaming it changes `fn_710034dc8c`'s equivalence digest). Suffixes are unit suffixes or the first function's address; all stay placeholders.
- **Acceptance test, per step.** Every source that sees an edited file, hand-written and generated, compiles (Clang 9.0.1, project flags) to the same object modulo names (`tools/objsame.py --modulo-names`); functions listed in `data/equivalence.csv` keep their digests; `struct_check` and `decl_check --strict` do not get worse. A step failing any of these was restored as a whole. Final run on the merged branch: `objsame save/compare --base origin/main --modulo-names`, 1014 files, 0 changed.
- **Merges: one object, one definition in a header of its own** (new header under `include/game/`, every user includes it; members at offsets more than one view names agree; the fuller view of each byte is kept):
  - `UnkAimTunable` (`UnkStateMachineA1_b64.cpp`, `UnkTU1501_Reset_ovo0310.cpp`, `game_s2/fn_7100359310.cpp`): all three read the tunable global `g_unk_71726b1438`; views of 188, 188 and 148 bytes, packed.
  - `UnkLanguageText` (`UnkLanguage.cpp`, `UnkTU2733_Credits_ovb0215.cpp`): `fn_710119ce68` is declared with it in both; 0x20 bytes each.
  - `UnkShape` (`CChozoCommanderTriComboAttack/fn_710043c084.cpp`, `UnkTU1444_Wall_ovo0309.cpp`): `fn_7100976588` returns it to both; 0x68 and 0x160 bytes.
  - `UnkTarget` (`CFingSwarmControllerComponent/fn_7100579d08.cpp`, `CRedenkiSwarmControllerComponent_Start_b55.cpp`): both pass it to `fn_7100745440` (`game/UnkTU1159.h`); 0x184 bytes each.
  - `UnkMapData` (`GUI/CMapMenuController.cpp`, `UnkTU1689_MapMenu_ovb0203.cpp`): `fn_7100e8d8b0` returns it to both.
  - `UnkTitleScreenA` (`UnkTU1703_Title_ovb0215.cpp`, `UnkUnit1703_TitleLabels_b49.cpp`): `fn_7100b53b44` and `fn_7100b53fa0` are declared with it in both; 64 and 48 bytes.
  - `UnkAIPath` (`UnkAIPathFollower.cpp`, `UnkTU442_PathDistance_l35e5f8.cpp`): `fn_710035e5f8` is declared with it in both; 0x50 bytes each. `count` was `s32` in one view and `u32` in the other (kept `s32`; objects unchanged), and one view's `void*` vertices take the other's `UnkAIPathVertex*`. Its methods are declared in the header and defined `inline` where the vertex type is complete.
  - `UnkHyperBeamEffectHandle` (`CCharClassPlayVibrationEvent_Play_ovb0137.cpp`, `CEntity_3.cpp`, `CHyperBeamGun.cpp`): `fn_7100d7c614` returns it, and all three call or define that function; 16 bytes each.
  - `UnkSoundHandle` (`game/sound/UnkSoundHandle.h` and five sources): `CTunableAIManager_RecordDtor_ldac2e4.cpp` and `CAutsniperShootAttack_Modes_ovb0122.cpp` each see two views and hand one as the other; 16 bytes everywhere. The definition stays in its header; `Get()` is declared there and defined `inline` where each file completes the sound reference block.
  - `UnkPlayer` (`CBreakableTileGroup.cpp`, `CChozoWarriorXUltimateGrabAttack_SendEvent_pilot.cpp`, `CSubAreaManager.cpp`, `UnkTU2577_Fade_ovb0190.cpp`, `game_s7/fn_710107a880.cpp`): `fn_7100dec788` (`game/UnkTU2553.h`) returns the player to all five; views of 456 to 632 bytes.
- **Joins: a copy merged into the header that already defined the name** (same tests; four joins, the `UnkSelf` ones backed out in review):
  - `UnkFlags_7101176ea8`, copy in `CAnimationComponent/fn_7101176ea8.cpp`: `fn_7101177044` is declared with it in both; 4 bytes.
  - `UnkHyperBeamSoundHandle`, copy in `CPowerBeamGun_Fire_ovb0138.cpp`: `CHyperBeamGun.cpp` sees both and hands one as the other; 16 bytes.
  - `UnkKey` (`game_s2/UnkKey.h`), copy in `UnkUnit1273_b35.cpp`: `CMaterialFXComponent/fn_7100926874.cpp` sees both; the header's 16-byte view grows to the copy's 24 bytes.
  - `UnkPathKey`, copy in `UnkTU322_Video_ovb0246.cpp`: `fn_710021cab8` is declared with it in both; 16 bytes.
  - (Review: the four `UnkSelf` copies first joined to `game/UnkSelf.h` were backed out, since nothing links those attack and behaviour-tree views to the header's AI-component users; each file keeps its own copy.)
- **What is left (156).** The copies a rename cannot separate (a translation unit or a function needs both) and a merge cannot join as written, mostly for one of these reasons: a member at the same offset points at a differently named type in each view (often two placeholder types that were themselves split earlier, for example `UnkHandleTarget*` against `UnkHandleTarget_ovb0071*`), so joining needs the pointees decided first, the most common case; one view has a base class or virtual functions and the other does not; a member is an array in one view and a scalar or a struct in the other; a member's type, or an inline method's body, uses a type that only a source defines; or merging changed code bytes (for example `UnkContactPoint`, `UnkNode`). Templates and namespaced names are untouched as before.

Reusable: the partial header split (rename only the declarations tied to a copy's keys and forward-declare the new name beside the old) is what separates two objects that share a forward-declaring header.

**Inferred names, session 4 batch 2: 44 names in 11 classes (#662, 2026-11-23).**

Before: the unnamed matched functions of 11 classes, from `CCaterzillaSpawnPointComponent` to `CElevatorUsableComponent`, were named `fn_<addr>`.

After: 44 of them carry inferred names (name_source `inferred`), recorded with their evidence in `data/names.csv` through `tools/rename.py`; 24 keep their placeholders. Code is unchanged apart from the names.

This is batch 2 of naming session 4 of 4 (classes whose lowest function is at 0x71009cf11d or above), following the pilot in #649 and batch 1 in #657.

**How the classes were chosen.** As in #657: from the compiled objects of every `src/game/<Class>/` directory with a real class name, taken in ascending order of the lowest address the class defines, every function defined there is `O`, 4 to 40 are named `fn_<addr>`, and none is in `data/equivalence.csv`. The generated-directory rule is applied per function, so a function whose placeholder or address appears in a generated directory keeps it. Two directories are named for a char class but hold the component's own code, so their names use the class the functions work on: `CCharClassSoundProofTriggerComponent` gives `CSoundProofTriggerComponent_...` and `CCharClassTunnelTrapMorphballComponent` gives `CTunnelTrapMorphballComponent_...`. Functions defined in a directory whose unit (`tools/tu_map.py`) is another class's were declined rather than named for the directory.

| Address | Name | Evidence in the code |
|---|---|---|
| `0x7100a16554` | `CCaterzillaSpawnPointComponent_UpdateWaveTimers` | takes dt; with eSpawnOrder +0x3bc == 2 sets head flags on it or its linked spawn point +0x420; timers +0x3d8 vs fTimeToGenerateNextWave +0x3d4 and +0x42c vs fTimeToRespawnAllCaterzillas +0x428 |
| `0x7100a16a3c` | `CCaterzillaSpawnPointComponent_IncrementSpawnCount` | if the count +0x3cc is below +0x3c4 (set from NumCaterzillas +0x3c8), increments it here and on the linked spawn point +0x420; clears +0x3dc when it reaches +0x3c4; bumps +0x464 |
| `0x7100a1782c` | `CCaterzillaSpawnPointComponent_ResetLinkedSpawnCounts` | for count spawn points along the link +0x420: +0x3c0 and +0x3c4 from NumCaterzillas +0x3c8, clears count +0x3cc, timers +0x3d8, +0x42c and flag +0x430; the chain end sets +0x3d0 +0x3dc +0x3de |
| `0x7100a20d7c` | `CSynchronizedBlockCameraCtrl_SetTarget` | stores the weak handle of the given entity (fn_7100d78378), or none, at +0x2a0; reflection shows CMeleeCameraCtrl derives from CSynchronizedBlockCameraCtrl |
| `0x7100a21770` | `CSynchronizedBlockCameraCtrl_UpdateCountdown` | takes dt: base update fn_7100763f9c, then while the handle +0xb0 has a target counts +0x304 down to zero and sets the flag +0x2e8 when it runs out |
| `0x7100a24610` | `CFreezeRoomComponent_InitStatics` | the unit's static initialiser: the FREEZE_ROOMS property, the EThermalFreezeRoomType enum and converters, CFreezeRoomConfig and CFreezeRoomCoolConfig, the class getter and the CFreezeRoomComponent id |
| `0x7100a2fe2c` | `CSoundProofTriggerComponent_Destroy` | the complete destructor: sets vtable g_unk_7101a8e0f8 (as refl_Construct), frees vActorsToIgnore +0xac0, runs base destructor fn_7100a46b64 |
| `0x7100a2fedc` | `CSoundProofTriggerComponent_DestroyAndDelete` | the deleting destructor: as fn_7100a2fe2c (vtable g_unk_7101a8e0f8, vActorsToIgnore +0xac0, base fn_7100a46b64), then frees the object |
| `0x7100a30948` | `CSoundProofTriggerComponent_ActorsToIgnoreContains` | whether a list of CGameLink<CActor> holds a link resolving to the same actor as the given link; its callers in the unit pass vActorsToIgnore +0xac0 |
| `0x7100a3c7a0` | `CChangeStateDoorsLogicAction_InitStatics` | the unit's static initialiser (tu_map unit 1547 initialiser): header ids, the eDoorStateLogicAction enum, DoorStateInfo, the CRntVector<DoorStateInfo> types, then the logic action's class |
| `0x7100a437d8` | `CTunnelTrapMorphballComponent_BuildPropertyMap` | refl_RegistryMapInit on the map at +0x70 with a counted copy of the owner's (+0x18) name id: one value per registered unit property; fn_7100a43e7c and fn_7100a445c8 look keys up in it (+0x80/+0x88/+0x90) |
| `0x7100a43a34` | `CTunnelTrapMorphballComponent_LoadFromBlackboard` | reads Activated (fn_7100a43e7c, kept at +0x48) and ForcedOpened: ForcedOpened runs fn_7100a44074, else sets trapblock colliders and animation by Activated; bDisableCloseTrapSensor +0xd8 turns off activationtrap |
| `0x7100a43e7c` | `CTunnelTrapMorphballComponent_GetActivated` | reads the bool property g_unk_717274a620 (registered as Activated) from the current scenario's blackboard section through the property map at +0x80; false when the section is missing |
| `0x7100a43f78` | `CTunnelTrapMorphballComponent_GetForcedOpened` | reads the bool property g_unk_717274a648 (registered as ForcedOpened) from the current scenario's blackboard section through the property map at +0x80; false when missing |
| `0x7100a443c8` | `CTunnelTrapMorphballComponent_ActivateTrap` | run by the activationtrap message handlers: plays animation 0x6a17390fc912b900 with end callback fn_7100a45150, swaps to trapblockfinal when bEnableFinalCollisionOnClose, then vf_0x180(blackboard, true) |
| `0x7100a445c8` | `CTunnelTrapMorphballComponent_SetActivated` | stores the bool (value != 0) under property g_unk_717274a620 (Activated) in the given blackboard's current scenario section unless the blackboard is locked (+0xe8) |
| `0x7100a446e4` | `CTunnelTrapMorphballComponent_HandleActivationTrapMessage` | message handler: when msg +0x18 +0x10 +0x20 is the activationtrap id (g_unk_717274a6d8, built in the unit initialiser) runs fn_7100a443c8; returns false |
| `0x7100a45160` | `CCharClassTunnelTrapMorphballComponent_InitStatics` | the unit's static initialiser (unit 1560): char class and component registration, TUNNEL_TRAP id, Activated and ForcedOpened properties, activationtrap, trapblockinitial, trapblockfinal ids |
| `0x7100a4c444` | `CColliderTriggerComponent_RebuildColliderFromShape` | hands the old collider (+0x58) back to the collision manager, has it create a new one named after the owner actor, then sets the given logic shape on it (fn_7100d36d30); called by fn_7100a4c38c |
| `0x7100a4c6a0` | `CColliderTriggerComponent_ReadShapeLink` | after the base trigger read (fn_7100a6081c) reads an actor name from the file and points lnkShape (+0x428) at the actor the game manager finds by it (fn_7100deba8c) |
| `0x7100a5dac0` | `CTriggerComponent_Construct` | the constructor: base fn_71010c4148, vtable g_unk_7101a8f5c8, sOnEnable and sOnDisable empty, lstActivationConditions +0x250, bStartEnabled +0x418 true; CColliderTriggerComponent's constructor calls it |
| `0x7100a5e240` | `CTriggerComponent_RegisterAndBuildPropertyMap` | base step fn_71010c4228, registers with the game manager under the TRIGGERS id (g_unk_717274e4d0, fn_7100de9540), then refl_RegistryMapInit on +0x280 with the owner's name id |
| `0x7100a5e4f8` | `CTriggerComponent_RestorePersistentState` | when bPersistentState +0x278: reads property Enabled from the current blackboard section into fn_7100232864, and each activation condition's ConditionDone flag from the scenario section |
| `0x7100a5eb64` | `CTriggerComponent_RemoveAllEntitiesAndUnregister` | pops every record of the entities-inside list (+0x60 count, +0x64) via fn_7100a5fdcc, then unregisters under ATTACHED_TRIGGERS and, when +0x205, ATTACHED_TRIGGERS_CHECKPINT |
| `0x7100a5f554` | `CTriggerComponent_SendOnStayEvent` | sends event 3 (EEvent OnStay) about the actor to fn_7100a5ee80 with the direction from the actor's target; skipped when the actor's +0x1b5 is set |
| `0x7100a5f62c` | `CTriggerComponent_SendOnEnterEvent` | sends event 0 (EEvent OnEnter) about the actor to fn_7100a5ee80, hands the game manager scenario plus owner name when +0x205, then fn_7100a5f3b0(self, 1); skipped when owner +0x1b5 is set |
| `0x7100a5f7a8` | `CTriggerComponent_SendOnExitEvent` | fn_7100a5f3b0(self, 0), then sends event 1 (EEvent OnExit) about the actor to fn_7100a5ee80 with the direction from the actor's target |
| `0x7100a5f884` | `CTriggerComponent_SendOnAllExitEvent` | sends event 2 (EEvent OnAllExit) about the actor to fn_7100a5ee80 with the direction from the actor's target; skipped when the owner's +0x1b5 is set |
| `0x7100a60104` | `CTriggerComponent_IsEntityInside` | whether a record of the list at +0x64 (count +0x60) has an entity whose name key matches the given string; the Lua binding IsEntityInsideTrigger calls it |
| `0x7100a601cc` | `CTriggerComponent_ReplaceEntityInside` | moves the component key (+0x30) from the previous actor's list (+0x318) to the new one's, points the +0x64 record that held the previous actor at the new one, copies its name to +0x1e8 |
| `0x7100a6081c` | `CTriggerComponent_LoadFromFile` | after base load fn_710024fc0c reads bStartEnabled, sOnEnable, sOnDisable, sOnEnter, sOnExit, sOnAllExit and their Always flags, then bCheckAllEntities to sSfxType while data remains |
| `0x7100a61790` | `CTriggerComponent_SaveEnabled` | when bPersistentState +0x278 and the blackboard is not locked nor busy (fn_7100ded930): stores the flag under property Enabled in the current section (fn_7100de9c30) |
| `0x7100a64bb0` | `CTriggerComponent_InitStatics` | the unit's static initialiser (unit 1578): TRIGGER id, Enabled and ConditionDone properties, TRIGGERS and ATTACHED_TRIGGERS ids, SActivationCondition vector types, EEvent enum, class getters |
| `0x7100a6b440` | `CAccessPointCommanderComponent_InitStatics` | the unit's static initialiser: the unit header, a -1.0 pair and flag, the class getter fn_7100a69610 and type registration, ids collision_camera_005, collision_camera_004 and AccessPointCommanderComponent |
| `0x7100a6d61c` | `CAccessPointComponent_InitStates` | runs the usable component's state setup (fn_7100a9ea64), adds the four states at +0x6a0 to the machine at +0x5e8 binding three callbacks each, then inits the registry map +0x928 under the owner's name |
| `0x7100a6e788` | `CAccessPointComponent_GetUsePrepareRightAction` | char class +0x698: with flag +0x590 the base getter of +0xf0 sUsePrepareRightAction, else +0x1c0 sUsePrepareRightAPNoUsedAction; when a part is in state 2, +0x178 or +0x200 by flag +0x91d |
| `0x7100a6e7e0` | `CAccessPointComponent_GetUsePrepareLeftAction` | char class +0x698: with flag +0x590 the base getter of +0xe8 sUsePrepareLeftAction, else +0x1b8 sUsePrepareLeftAPNoUsedAction; when a part is in state 2, +0x170 or +0x1f8 by flag +0x91d |
| `0x7100a6e838` | `CAccessPointComponent_GetUseInitAction` | char class +0x698: +0x1c8 sUseInitAPUsedAction when the flag at +0x590 is set, else +0x100 sUseInitAction |
| `0x7100a6e854` | `CAccessPointComponent_GetUseAction` | char class +0x698: +0x1d0 sUseAPUsedAction when the flag at +0x590 is set, else +0x110 sUseAction |
| `0x7100a6e870` | `CAccessPointComponent_GetUsableInitAction` | char class +0x698: +0x1d8 sUsableInitAPUsedAction when the flag at +0x590 is set, else +0x108 sUsableInitAction |
| `0x7100a75a70` | `CAccessPointComponent_InitStatics` | the unit's static initialiser: ACCESSPOINT id, ThermalDoorOpened property, class and tunable types, emmydoor and FakeAdam sound paths, the CRntDictionary of CStrId vectors reflected types |
| `0x7100a81d98` | `CElevatorUsableComponent_GetUsableAction` | char class (+0x10 cast to CCharClassElevatorUsableComponent): +0x1b8 sUsableUpAction when eDirection (+0x54c) is 0, else +0x1c0 sUsableDownAction |
| `0x7100a81e08` | `CElevatorUsableComponent_GetUsableLevelChangeAction` | char class (+0x10 cast to CCharClassElevatorUsableComponent): +0x1d0 sUsableLevelChangeDownAction when eDirection (+0x54c) is 0, else +0x1c8 sUsableLevelChangeUpAction |
| `0x7100a82930` | `CElevatorUsableComponent_InitStatics` | the unit's static initialiser: the CElevatorUsableComponent id, the EElevatorDirection enum with its int converters, the class getter fn_7100a811f0 and type registration |

Declined (placeholder kept):
- `0x7100a17628` (CCaterzillaSpawnPointComponent): tests aHomeLandmarks +0x438 entry index: a SLIDLEOUTSPAWNPOINT mode on the actor, else whether the direction to it is within 0.1 of parallel to dir; what the result means is a guess
- `0x7100a20e00` (CSynchronizedBlockCameraCtrl): copies dir and pos from the argument, starts the camera id +0x2c0 and timed settings, keeps player x and angles at +0x314, then base fn_71010ed98c (unmatched); the virtual's role is not shown
- `0x7100a210c8` (CSynchronizedBlockCameraCtrl): after base fn_71010ee17c clears +0x324, copies player position to +0x238/+0x244, +0x308 to +0x254, clears +0x30c and +0x28f; same shape as unnamed fn_7100797df0; purpose not shown
- `0x7100a23220` (CFreezeRoomComponent): base step fn_7100a45cac, picks oCoolConfig +0xc00 or oFreezeConfig +0xbe4 into +0xbc0 by game manager +0x2441, hands sEnterZoneSound +0xc20 to sound; which event is not shown
- `0x7100a23a20` (CFreezeRoomComponent): as fn_7100a23220 with base step fn_7100a46e78 and no sound; the two differ only by base steps of unknown role, so distinguishing names would be invented
- `0x7100a23ae8` (CFreezeRoomComponent): identical body to fn_7100a27380 (CHeatRoomComponent unit); calls fn_7100f0e4e4 with owner char class +0x98 and resources, whose role is unknown
- `0x7100a23fd0` (CFreezeRoomComponent): base handler fn_7100a45f08, restores the environment from +0xc40 when sVisualPresetOverride +0xc38 is current, hands tracked actor to fn_7100f0e98c; enter or leave not shown
- `0x7100a241c4` (CFreezeRoomComponent): enables the component and refreshes when a value reaches 1; what the value is (a fade, a temperature) is not shown
- `0x7100a24204` (CFreezeRoomComponent): disables the component and restores the environment when a value reaches 0; what the value is is not shown
- `0x7100a27380` (CFreezeRoomComponent): outside the class's unit (CHeatRoomComponent unit 1538); identical body to fn_7100a23ae8
- `0x7100a30a9c` (CCharClassSoundProofTriggerComponent): a generic CGameLink<CActor> constructor already resolved to a target; also used by CSpawnGroupComponent, nothing ties it to this class
- `0x7100a44350` (CCharClassTunnelTrapMorphballComponent): drops the target link, then runs fn_7100a44074 or fn_7100a443c8 by a bool argument; the flag's meaning and fn_7100a44074 (unmatched) are not shown
- `0x7100a44724` (CCharClassTunnelTrapMorphballComponent): the same handler as fn_7100a446e4 entered through the base at +0x40 (this - 0x40); nothing but the adjustment distinguishes it
- `0x7100a4c780` (CColliderTriggerComponent): reads three floats after the base trigger read and passes them to unmatched fn_7100a4c804; what they are (box size per a comment) is not shown
- `0x7100a4ccf4` (CColliderTriggerComponent): fixed 32-entry add-unique template instance for a 0x48-byte record copied by fn_7100331c7c; no caller or list owner shown, element type unknown
- `0x7100a606d0` (CTriggerComponent): same body as fn_7100a5e758 (off limits); nothing in callers or strings distinguishes the two
- `0x7100a64a58` (CTriggerComponent): copy-assignment of a weak handle plus three words; the code does not show which of the class's members holds this record
- `0x7100a6a4bc` (CAccessPointCommanderComponent): handles one event kind (g_unk_717274eaa8) by moving a registration onto the INGAME GUI object; what the event is is not shown
- `0x7100a6ab44` (CAccessPointCommanderComponent): runs fn_7100a700ec, eases three game manager values, once notifies the linked object and requests state 1 on two machines; start would be a guess
- `0x7100a6e8a4` (CAccessPointComponent): places the user at the owner's anchor, keeps it at +0xe8, sets a movement state, runs fn_7100aa0b04 and requests state 6; which use step this is is not shown
- `0x7100a6ed50` (CAccessPointComponent): counts time, waits on sStartLevelMusicID and a tunable, then runs a lua manager call, two timeline ids on the user and own slot 0x2b8; the state it updates is unclear
- `0x7100a70710` (CAccessPointComponent): keeps a handle to the user, then either asks the save-station question or runs slot 0x298 or 0x2a8; as the pilot's declined case, start use would be a guess
- `0x7100a70e48` (CAccessPointComponent): when the owner is enabled keeps the player handle, sets a movement transition, runs fn_7100aa01a4 and slot 0x2b0; purpose not shown
- `0x7100a82588` (CElevatorUsableComponent): sets the Used property in the scenario's blackboard section, hands the game manager a name with [MANTAIN], then runs fn_7100aa30bc; the step's role is not shown

**Independent review.** A fresh subagent that had not seen the naming reasoning got the sources and a random sample of the names, and judged each right, vague or wrong, checking the stated evidence against the code.
- Round 1, 25 of 44 names (seed 4201): 25 right, 0 vague, 0 wrong. The batch passed. Three reasons were corrected on the reviewer's notes: `CCaterzillaSpawnPointComponent_IncrementSpawnCount` is one test, not a loop; `CTunnelTrapMorphballComponent_GetActivated` returns false only when the blackboard section is missing; and `CSynchronizedBlockCameraCtrl_SetTarget`'s reason no longer names callers that no source file shows.

Before the review, two proposals were dropped and two renamed in triage: `CTunnelTrapMorphballComponent_LoadFromBlackboard` (it reads the blackboard and sets colliders and animation from it) and `CAccessPointComponent_InitStates` (the state setup), to match the words used in #649.

**Cost.** One reviewer, about 210k tokens; the three reading subagents for this batch ran alongside batch 1's and their tokens were not recorded apart. A dollar figure is not visible from inside the session.

**Inferred names, range 1 batch 3: 17 functions of ten classes (#661, 2026-11-23).**

Before: the ten classes `CCaterzillaAIComponent`, `CCentralUnitCannonBeamMovementComponent`, `CCentralUnitAIComponent`, `CChozoCommanderAirChargeAttack`, `CChozoCommanderAttack`, `CChozoCommanderBeamBurstAttack`, `CChozoCommanderHypersparkAttack`, `CChozoCommanderLandingSlamAttack`, `CChozoCommanderTriComboAttack` and `CChozoCommanderUltimateGrabAttack` had 50 hand-written functions still named `fn_<addr>`, not counting those referenced from generated directories.

After: 17 of them carry inferred names (name_source `inferred`), recorded with their evidence in `data/names.csv` through `tools/rename.py`; the rest keep their placeholders. Code is unchanged apart from the names.

This is naming session 1 of 4, batch 3, chosen and checked as in #655 (the generated-directory rule applied per function, as in the #649 pilot).

| Address | Name | Evidence in the code |
|---|---|---|
| `0x71003f66e0` | `CCaterzillaAIComponent_Destroy` | Complete destructor: stores the vtable g_unk_7101a31d90 (the same vtable CCaterzillaAIComponent::refl_Construct fn_71003f8594 stores, and the deleting destructor fn_71003f674c, which ends in operator delete), drops the counted reference at +0x146d0 (past the 0x146c8-byte CBehaviorTreeAIComponent base, inside the 0x14730-byte class) and runs the base AI component destructor fn_7100369380. |
| `0x71003ffb74` | `CCentralUnitCannonBeamMovementComponent_SetLaunchTimelineEvent` | After the CProjectileMovement routine fn_7100ac3880, sets one of the ids "onlaunch_cave", "onlaunch_magma", "onlaunch_lab", "onlaunch_forest", "onlaunch_sanc", chosen by the word at +0x5d8, on the owner's (+0x30) timeline component (+0x2e8) through fn_7100a2cb7c with the all-flags mask. |
| `0x71003ffe6c` | `CCentralUnitCannonBeamMovementComponent_SetBeamDamage` | Picks by the word at +0x5d8 one of the tunable ids "fDamageCentralUnitCannonBeamCaves"/"Magma"/"Lab"/"Forest"/"Sanc", stores it in the request's id (+0xb8) and sets the request's value (fn_71008c1538) from the matching tunable float; then sets the value to 0 when the object reached through +0x230 and +0x10 has at +0x240 a CCentralUnitCannonAIComponent (class getter fn_71003fafa0) with its flag at +0x146d0 set. |
| `0x7100400818` | `CCentralUnitCannonBeamMovementComponent_SetImpactTimelineEvent` | After the CProjectileMovement routine fn_7100ac4dc4, sets one of the ids "onimpact_cave", "onimpact_magma", "onimpact_lab", "onimpact_forest", "onimpact_sanc", chosen by the word at +0x5d8, on the owner's (+0x30) timeline component (+0x2e8) through fn_7100a2cb7c with the all-flags mask; when a timeline exists and the word is 0 to 4 it also sets the flag at +0x524. |
| `0x710042510c` | `CChozoCommanderAirChargeAttack_CanStart` | Override of the attack start check: fails unless the base check fn_7100424b50 (which forwards to CChozoCommanderAttack's check fn_710042679c, itself built on CAttack's fn_7100360b84) passes. Then it passes when there is no target (fn_7100d7c990), when the target's +0x208 is null or fails fn_71009e84e4, fails while the target has +0x210, and otherwise needs the target at least 160 away horizontally from the CChozoCommanderAIComponent's +0x15d1c or +0x15d24 position (chosen by whether the actor's +0x220 component is in mode 4). |
| `0x7100426c7c` | `CChozoCommanderAttack_GetDCShotAimAngle` | Takes the action playing on the owner's +0x220 track 0xf4061ff25a2163d6 when it is a CAIAimAction (fn_7100b8f4e8) and calls it (fn_7100b8fa7c) with the angle at +0x28 in degrees, the owner's matrix, the id of "DC_Shot" and the target's position. Returns the angle the action gives back, in radians, or 0. |
| `0x7100426fb4` | `CChozoCommanderAttack_SwitchOnPart` | Looks up the part with hash 0x8b2dcb0a00297e03 of the owner's +0x280 object once (fn_7101152b90, cached at +0x40) and switches it on (fn_7100145e94 with true) unless it is already on (+0x121). Then it sets the flag at +0x38. |
| `0x7100429384` | `CChozoCommanderBeamBurstAttack_SignalBeamBurstStart` | Sets the id "onbeamburststart" on the owner's timeline component (+0x2e8, fn_7100a2cb7c) to the all-bits mask. Then it switches on the part with hash 0x801aa095101c1236 of the owner's +0x280 object (looked up once and cached at +0x60) unless it is already on. |
| `0x710042995c` | `CChozoCommanderBeamBurstAttack_PlaceEffectAtPoint` | Reads a node's transform from the owner's +0x228 object (fn_71011735e8, id table slot +0xd58). It switches the effect part 0x28d8e7efe4423be0 of the owner's +0x280 object on (fn_7101152c0c) when it is off, moves it to the given point's x and y (+0x14) at the node's z (fn_7100146d84) and sets its z rotation to the node's x-axis angle plus 90 degrees (fn_7100146d98). |
| `0x710042c9e0` | `CChozoCommanderHypersparkAttack_CanStart` | Override of the attack start check: fails unless the base check fn_710042bb38 (which forwards to CChozoCommanderAttack's check fn_710042679c) passes. Passes when there is no target or the target's +0x208 flag at +0xf9 is clear; otherwise passes only when the target's x (led by its velocity, or offset by the player ability's reach) is on the side the owner's matrix faces. |
| `0x710042dba0` | `CChozoCommanderHypersparkAttack_GetDirection` | Writes (0, 1, 0) to the output vector when the mode at +0x58 is 1 or 3. Otherwise it writes the third column of the owner's (+0x8) transform matrix. |
| `0x7100437530` | `CChozoCommanderLandingSlamAttack_CanStart` | Overrides the attack's may-start check in CChozoCommanderLandingSlamAttack's unit (654): calls the base check fn_7100424b50 (which forwards to CChozoCommanderAttack's check fn_710042679c, itself built on CAttack's fn_7100360b84) with its arguments; with no target (fn_7100d7c990) that result decides, otherwise it also needs the target's +0x1f8 object (when present) to have +0x3a8 set and the target's x (+0x44) to be at least 150 from the CChozoCommanderAIComponent's +0x15d1c or +0x15d24 value. |
| `0x7100437930` | `CChozoCommanderLandingSlamAttack_UpdateStage` | After the base update fn_7100424b5c(self, dt) it steps the stage at +0x58: in stage 0 it adds dt to the timer at +0x5c and runs fn_710043764c while the timer is within the definition's limit (+0xf4 of +0x50) and the owner and its target (fn_7100d7c990) are more than 50 apart in x, else fn_7100437c44 (which sets stage 1); in stage 1, once the owner's y (+0x54) is at most the height fn_7100977bec gives for the owner's +0x218 object plus 10 plus the CChozoCommanderAIComponent's +0x15d20, it sends the navigation object (+0x298) and animation (+0x220) requests, hooks the callback fn_71004385ac to the animation and sets stage 2. |
| `0x7100437fb4` | `CChozoCommanderLandingSlamAttack_ScaleByTargetDistance` | Only in stage 0 (+0x58 clear): divides the x distance between the owner (+0x8, +0x44) and its target (fn_7100d7c990) by the definition's (+0x50) range at +0x100, clamps it to [0, 1], interpolates a factor between the definition's +0xf8 and +0xfc, multiplies the passed block's three floats at +0x60 by it and stores the result at both +0x60 and +0x6c. |
| `0x710043c21c` | `CChozoCommanderTriComboAttack_Start` | After the base start fn_710042bb3c (a forwarder to CChozoCommanderAttack's fn_710042692c, which runs the attack start fn_71003608ac) sets +0x58 and +0x5c to -1; with the owner's animation (+0x220) it sends one of two ids picked by the target's side when either of two tracks plays (passing the current track time), else a third id, raises the CChozoCommanderAIComponent's flag at +0x15f00 and hooks the callback fn_710043ce18 (link +0x60, handle +0x78) to the animation. |
| `0x710043c5c8` | `CChozoCommanderTriComboAttack_Reset` | Runs the base reset fn_710042bb40 (a forwarder to CChozoCommanderAttack's reset fn_71004269a4, built on the shared attack reset fn_71003609b8), then unhooks the listener at +0x60 from the animation behind the weak handle at +0x78 (fn_710117b3f0) and drops the handle; the reverse of the hook-up in the start (fn_710043c21c). |
| `0x71004435c0` | `CChozoCommanderUltimateGrabAttack_InitStatics` | The static initialiser of unit 658 (CChozoCommanderUltimateGrabAttack): takes no arguments and runs InitHeaderIds, InitId for "ugrabcommandersamusintroair", "ugrabcommandersamusintroground" and "ugrabcommandersamusintroground_noimpact", InitEnum for "CChozoCommanderUltimateGrabAttack::SState", the CChozoCommanderUltimateGrabAttack and CTunableCommanderUltimateGrab class getters (fn_710043d5e8, fn_710043d868), fn_710009ec00 registrations and InitTunable. |

Declined (placeholder kept):
- `0x71003f6ff8`: Predicate over unreflected bytes (+0x146f9, +0x146dc, +0x146dc+0x3d); nothing shows what state it tests.
- `0x71003f7034`: Sends one of four hashed ids with no known strings, picked by two flags; the ids' meaning is not visible.
- `0x71003f775c`: Base behaviour-tree step (fn_71003695b8, its slot role not established) then two calls on layers 12 and 6 and a "relax_spawn90" emit; the vtable role is not shown, so no name without guessing.
- `0x71003f8210`: Several steps (one-time registration with the global manager, a slot-0x178 callback, unregistration, reference release) on unreflected state; cannot be summarised without guessing.
- `0x71003f8450`: Scales two vectors of the base fn_7101111c24's output by an unreflected factor; what the vectors are is not shown, and other units override the same base differently.
- `0x7100403a18`: Base behaviour-tree step, clears two unreflected fields and calls slot 0x80 on two CLookAtPosControl entries; slot role and purpose not shown.
- `0x7100403b30`: Base update, copies the owner's position into four unreflected vectors and turns the owner to a fixed angle; the role of the slot is not shown.
- `0x71004057d8`: Maps five global ids, whose strings are not visible, to 0x11..0x15; their meaning is unknown.
- `0x7100406ab0`: Walks vSpawnPointActors (+0x146d0) and hands each linked object's part to the unnamed fn_7100232c68; what is done to them is not established in this code.
- `0x7100407018`: Clone family: identical copies of this lazily resolved handle-to-reflected-value body exist in other units (CLogicCamera, CActor).
- `0x7100425840`: stores three floats of a motion record sampled over a timeline at +0x5c; what those floats are (translation or other) is not settled by the code
- `0x7100425b34`: base slot call (fn_7100424b58 -> fn_71004269a4) then unlinking the +0x68 link from the +0x80 handle's target; the slot's role (reset, end or destructor) is not shown
- `0x7100425b98`: per-step body that dispatches on the mode at +0x58 and does several things (delegation, range test, animation request, callback hookup); no single verb phrase without guessing
- `0x7100429d10`: long multi-step body (picks and sends an animation by side, hooks a callback, switches a part off, gives navigation a facing query, sets state 4); not summarisable without guessing
- `0x710042c930`: constructor body identical to fn_710042de9c; two identical bodies cannot be told apart by name
- `0x710042cb8c`: conditional stage 3 to 4 step that sends 1 under hash 0x34fd472c06268b2e; what the value means is not shown
- `0x710042cd08`: fills a request record (static id, tunable value, kind 4, direction in mode 2); what the request is (damage or other) is not shown
- `0x710042ce00`: long multi-step start-like body (base call, state reset, sink params, collision object, target flag, callback hookup); the slot is not reflected and the body does too much for one verb phrase
- `0x710042dbfc`: stores the absolute value of +0x2c of a motion record sampled over a timeline; headers disagree on what that field is (end time or z translation)
- `0x7100437c44`: Clears +0x14, sends the navigation object a kind-5 parameter block and the animation an unnamed id, then sets stage 1; what the requests mean is not shown, so no specific verb phrase.
- `0x71004385c4`: Runs fn_7100437c44 then hands the navigation object another kind of parameter block; no callers in source and the requests' meaning is not shown.
- `0x710043bc98`: Fills an unidentified result (+0x49 flag, direction at +0x4c, fixed 1/1.2/0.5) when the target is on the owner's facing side of a named collider; what the result is for is not established.
- `0x710043c084`: Geometric correction of two output floats against a shape query on the target's +0x1f8 object; the role of the output and of +0x58 here is not established.
- `0x7100440644`: Identical body to 0x710044090c (request state 4 on event id 0xc9c8736620c032ac); two identical bodies cannot be told apart by name.
- `0x710044090c`: Identical body to 0x7100440644; cannot be told apart by name.
- `0x71004432b8`: Enter callback of an unnamed state (6) that resets +0x140 and calls the unnamed fn_710043fd04 with the current state id; neither the state nor the callee is identified.
- `0x7100443508`: Enter callback of an unnamed state (11), as 0x71004432b8 plus setting +0x13a; the state and fn_710043fd04 are not identified.
- `0x710048c5d4`: Belongs to CChozoWarriorXUltimateGrabAttack's unit (718), not this class; the Warrior counterpart of 0x7100443508 with the same unidentified state/callee.
- `0x71005c5798`: Clone-family hand-off body (base fn_71003609b8, handle at +0x48) in CInfesterReloadAttack's unit, identical to 0x710060d714 and 0x71006255b4; not TriCombo's.
- `0x710060d714`: Identical body to 0x71005c5798 and 0x71006255b4, in CNailongThornsAttack's unit; not TriCombo's.
- `0x71006255b4`: Identical body to 0x71005c5798 and 0x710060d714, in CNailuggerAcidBallsAttack's unit; not TriCombo's.
- `0x71007b0408`: Same hand-off shape with base fn_71010c4230, in CDemolitionBlockComponent's unit; shared code, not TriCombo's, and its class is not shown by the layout.
- `0x7100899c54`: Same hand-off shape with base fn_71010c4228, in the CSteamJetComponent unit; shared code, not TriCombo's, and its class is not shown by the layout.

**Independent review.** A fresh subagent that had not seen the naming reasoning got the sources and all 17 names (fewer than 25) and judged each against the code: 17 right, 0 vague, 0 wrong. The batch passed. Four reasons it found incomplete or imprecise were corrected (`0x710042510c`, `0x71004435c0`, `0x7100400818`, `0x71003ffe6c`).

**Cost.** Three naming subagents of about 190k to 215k tokens each (613k in all) and one reviewer of 200k tokens, plus this session's share; about 48k subagent tokens per landed name, higher than batches 1 and 2 because fewer bodies were plain enough to name. This environment does not show the bill, so there is no dollar figure.

**Notes for later.** The `CanStart` names rest on CAttack's base check `fn_7100360b84`, which `include/game/CAttack.h` documents as the check whether an attack may start but which is not matched yet. The source comment on `CChozoCommanderTriComboAttack_Reset` calls it a destructor body, but it stores no vtable. Several declined functions call `fn_71003608ac`, which some headers call the attack start and `CKraidAttack.h` calls restart; settling that would let a later batch name them.

**Inferred names, range 1 batch 2: 29 functions of ten classes (#659, 2026-11-23).**

Before: the ten classes `CBossAIComponent`, `CAutclastChargeAttack`, `CAutectorAIComponent`, `CAutoolAIComponent`, `CAutsniperAIComponent`, `CBatalloonAIComponent`, `CBigFistAttack`, `CBigFistAIComponent`, `CBigkranXMagmaRainAttack` and `CBigkranXAIComponent` had 61 hand-written functions still named `fn_<addr>`, not counting those referenced from generated directories.

After: 29 of them carry inferred names (name_source `inferred`), recorded with their evidence in `data/names.csv` through `tools/rename.py`; the rest keep their placeholders. Code is unchanged apart from the names.

This is naming session 1 of 4, batch 2, chosen and checked as in #655 (the generated-directory rule applied per function, as in the #649 pilot).

| Address | Name | Evidence in the code |
|---|---|---|
| `0x71003adb60` | `CBossAIComponent_UpdateColorChange` | Called each frame from fn_71003ae15c with dt: counts the timer at +0x14810 down, skips while the owner's animation is in a CCharClassIgnoreColorChangeTrack (fn_7100d07fd8 via fn_710117b348), and when the value from vf_0x820 differs from +0x1480c stores it and applies it with the timer (fn_71003adc50), restarting the timer at 0.75 on a drop. |
| `0x71003ae858` | `CBossAIComponent_UpdateDamageFX` | While the timer at +0x148e4 runs, adds dt to +0x148e8 and alternates the stored slot ids (+0x14818, count +0x14814) between two values every fDamageFXTime (+0x11c of the owner's CCharClassEnemyLifeComponent, cast via fn_71008b3b04); when the timer runs out it clears both and applies the resting value. |
| `0x71003afd68` | `CBossAIComponent_OnBossDeath` | After the empty base step fn_710110e274 and unless the +0x14908 flag at +0x50c is set, builds "<owner name>_dead" and hands it to the game manager (fn_7100dfaf88) with the name of the actor behind wpDeadCheckpointStartPoint (+0x14958, resolved via +0x14960/+0x14990) when bSaveGameOnAfterDead (+0x14998) is set, the mode flag at +0xb8 is clear, that actor resolves and fn_7100dfbe3c holds; then calls the Lua "CurrentScenario.OnBossDeath" with the owner's name. |
| `0x71003b0054` | `CBossAIComponent_LockDoors` | Walks tDoors (+0x146c8), resolving each link (fn_71003b0c4c) to its door (fn_71002af860), and calls fn_71008d586c(door, force, false, owner id) on each; fn_71008d586c drives the door to its state 3 and is the call CCharClassSetDoorLockedEvent uses to lock a door. Its counterpart fn_71003ad174 calls fn_71008d564c, which removes the id and, when none remain and the door is in state 3, starts a 0.6 s timer. |
| `0x71003b0160` | `CBossAIComponent_GetBossCameraFloorLandmarkY` | Resolves the wpBossCameraFloorLandmark link (+0x14768: source +0x14770, state +0x14798, handle +0x147a0) and, when it has a target, writes the target's +0x54 (the translation y of include/game/UnkActor.h) to *out and returns true; false otherwise. |
| `0x71003b0224` | `CBossAIComponent_GetBossCameraCeilingLandmarkY` | Resolves the wpBossCameraCeilingLandmark link (+0x147a8: source +0x147b0, state +0x147d8, handle +0x147e0) and, when it has a target, writes the target's +0x54 (the translation y of include/game/UnkActor.h) to *out and returns true; false otherwise. |
| `0x71003b0a28` | `CBossAIComponent_StartDamageFX` | Sets the timer at +0x148e4 that CBossAIComponent_UpdateDamageFX (0x71003ae858) runs; when it was zero, first clears the elapsed time +0x148e8 and applies the first value to every stored slot id (+0x14818). Returns false without doing anything while the +0x14908 object's +0x50c is set or +0x510 is clear. |
| `0x71003b50c4` | `CAutclastChargeAttack_SnapCoordToGrid` | Free helper in the unit taking a position and a direction: if /dir[0]/ > 0.95 it snaps pos[1], else if /dir[1]/ > 0.95 it snaps pos[0], otherwise it leaves both; snapping truncates the value to a multiple of 100 and, when that multiple is not zero, adds 50 away from zero. |
| `0x71003bb2d8` | `CAutectorAIComponent_Destroy` | Complete destructor: stores the vtable g_unk_7101a2b930 (also stored by the unit's constructor and the deleting destructor fn_71003bb374, which ends in operator delete), destroys the embedded listener at +0x146d8 and runs the base AI component destructor fn_7100661914; the layout ends before eJumpType at +0x146f8 in the 0x14700-byte CAutectorAIComponent. |
| `0x71003bbc20` | `CAutectorAIComponent_InitStatics` | The unit's static initialiser (tu_map entry of the CAutectorAIComponent unit): registers the EJumpType enum (the type of the reflected eJumpType), calls the CAutectorAIComponent class getter fn_71003baf80, adds the unit's type to the registration list and builds the "HurtboxHidden" and "Hurtbox" ids. |
| `0x71003c3424` | `CAutoolAIComponent_ResetState` | After the behaviour-tree AI base step fn_71003695b8 it re-initialises the component's state from +0x146d8: drops the references at +0x14700, +0x14758, +0x14760 and +0x14768, clears three flags, sets a new random wait between the tunable's two limits (+0x28/+0x2c), clears two words, sets the vector at +0x14788 to the zero vector, empties vAISmartObjects (+0x146d8) and the reference map at +0x14708, zeroes the count at +0x14738, and removes its listener from the weak target at +0x147b0. |
| `0x71003c4fb0` | `CAutoolAIComponent_SetThruster` | Picks the collider id "right_thruster", "left_thruster" or "bottom_thruster" (built in the unit's static initialiser) by which = 0/1/2, passes flag 0x100 for it to the owner's collision component (+0x2a0) through fn_71008635a4 when mode is nonzero and fn_7100863730 when it is 0, then switches that thruster's two FX parts (owner +0x280, by hash): both off for mode 0, the second on for 1, the first on for 2. |
| `0x71003c7230` | `CAutoolAIComponent_InitStatics` | The unit's static initialiser (tu_map entry of the CAutoolAIComponent unit): builds the "right_thruster", "left_thruster" and "bottom_thruster" ids, calls the CAutoolAIComponent class getter fn_71003c2a94, adds the unit's type to the registration list and registers the CAutoolAIComponent::EThrusterMode enum. |
| `0x71003dabd8` | `CAutsniperAIComponent_UpdateLayerChangeAndMovement` | Runs the behaviour-tree component's per-frame update (fn_7100369c44) with dt, then advances the blend at +0x27230 over the time at its params' +0x520 (CCharClassAutsniperAIComponent::fTimeToChangeLayer), moving the value toward 1 in state 1 or 0 in state 0 and passing it to the layer node, then sets the movement velocity (fn_71003dace0). |
| `0x71003dace0` | `CAutsniperAIComponent_SetMovementVelocity` | Builds a velocity whose x is +/- the params' +0x524 (CCharClassAutsniperAIComponent::fMovementFactor), signed by the owner's transform axes against the vector fn_7100d7be08 gives when that vector is longer than 1, zero otherwise, and stores it in the mover's velocity at +0x14c and its mirror. |
| `0x71003e0908` | `CBigFistAttack_CanStart` | Overrides CAttack's may-start check: calls the base check fn_7100360b84 with its arguments, then requires a target (fn_7100d7c990), the game manager's +0x608 sub-object flag, the CBigFistAIComponent distance test (fn_71003e6c04) failing at the BigFist tunable's distance, and the CBaseBigFistAIComponent check fn_71003e60ac. |
| `0x71003e1840` | `CBigFistAttack_InitStatics` | The unit's static initialiser: registers the enum "CBigFistAttack::EBigFistAttackState", calls CBigFistAttack's class getter fn_71003e05e0 and builds the ids "attack_init4m" to "attack_init6m" and "attack4m" to "attack6m". |
| `0x71003ea5fc` | `CBigkranXMagmaRainAttack_Start` | After the base attack start (fn_71003608ac) sets the current and requested state words (+0x30, +0x34) to 1; when the owner (+0x8) has an object at +0x220 it hooks the listener at +0x38 (callback fn_71003eb3cc) to it through the weak handle at +0x50; with an owner and an AI component (+0x240) it passes 1 to that component via fn_710111094c; it always sets the two timers at +0x58/+0x5c to -1. |
| `0x71003ea6d8` | `CBigkranXMagmaRainAttack_SetState` | Returns when the requested state (+0x34) already equals the argument, else stores it and sets the state up: 0 and 1 copy the char class's (+0x28) fTargetBehindMaxTime (+0xf0) into +0x5c; 2 copies fTimeAttacking (+0xec) into +0x58 and passes 1 to the owner's CBigkranXAIComponent fn_71003f4f0c; 3 sends a request to the owner's +0x220 and passes 0. The unit registers the enum CBigkranXMagmaRainAttack::EState. |
| `0x71003ea8cc` | `CBigkranXMagmaRainAttack_UpdateState` | Takes dt: runs the base attack update (fn_71003609a8), copies the requested state (+0x34) into the current one (+0x30); state 1 runs fn_71003ea960(dt); state 2 counts the timer at +0x58 down by dt and switches to state 3 (fn_71003ea6d8, SetState) when it falls below 0.001, else runs fn_71003ea960. |
| `0x71003ead78` | `CBigkranXMagmaRainAttack_Reset` | Runs the shared attack reset (fn_71003609b8), zeroes the state words at +0x30/+0x34, unhooks the listener at +0x38 from the object behind the weak handle at +0x50 and drops the handle, then when the owner's AI component (+0x240) is a CBigkranXAIComponent (getter fn_71003f4454) passes 0 to its fn_71003f4f0c; the reverse of the start (fn_71003ea5fc). |
| `0x71003eb3f0` | `CBigkranXMagmaRainAttack_InitStatics` | The unit's static initialiser (tu_map unit 595 lists it as the init): no arguments, InitHeaderIds, calls the CBigkranXMagmaRainAttack class getter fn_71003e9efc, registers the "CBigkranXMagmaRainAttack::EState" enum (InitEnum) and builds the "attack_magmarain_attack-init" id. |
| `0x71003f47fc` | `CBigkranXAIComponent_InitAttacks` | After the base step (fn_71003e59f8, CBaseBigFistAIComponent's unit) stores the +0x10 object at +0x149b8 when it is a CCharClassBigkranXAIComponent (getter fn_71003f5604), then appends the embedded attacks at +0x149c0 and +0x14a20 to the list at +0x161c (count +0x1618) and initialises them (fn_71003ea558, fn_71003f14c4) from the char class's oBigkranXMagmaRainAttackDef (+0x628) and oBigkranXSpitAttackDef (+0x730). |
| `0x71003f4cd8` | `CBigkranXAIComponent_GetReachableHeight` | Writes to the output's +0x4 the char class's (+0x149b8, CCharClassBigkranXAIComponent) fReachableHeightOnAttack (+0x620) when the word at +0x149f0 (+0x30 of the magma rain attack embedded at +0x149c0) is neither 0 nor 0x7fffffff, else fReachableHeightBeforeAttack (+0x61c). |
| `0x71003f4f3c` | `CBigkranXAIComponent_GetNextPatternEntry` | Returns false unless the flag at +0x14b48 is set (fn_71003f49a8 sets it when it copies in a pattern); otherwise wraps *index to 0 at the entry count of the array at +0x14b58, advances it, and outputs that entry's +0x4 and +0x8 and its angle converted from degrees to radians (negated when +0x14ba0 is set) plus the acos of the owner transform axis's x share; its caller (fn_71003f49a8) uses it when the timer at +0x14b4c runs out. |
| `0x710058835c` | `CGoliathXAIComponent_InitAttacks` | In CGoliathXAIComponent's unit (tu_map 838): after the base step (fn_7100590c14, CGoliathAIComponent's unit) stores the +0x10 object at +0x14b58 when it is a CCharClassGoliathXAIComponent (fn_710058793c), then appends the embedded attacks at +0x14b60 and +0x14bf0 to the list at +0x161c and initialises them (fn_7100583e14, fn_71005869d0) from oGoliathXBurstProjectionBombsAttackDef (+0x628) and oGoliathXSlamAttackDef (+0x720). |
| `0x71005cbb00` | `CInfesterAIComponent_InitAttacks` | In CInfesterAIComponent's unit (tu_map 892): after the behaviour-tree base step (fn_7100369490) stores the +0x10 object at +0x146c8 when it is a CCharClassInfesterAIComponent (fn_71005c9c50), then appends the embedded attacks at +0x146f8 and +0x14758 to the list at +0x161c and initialises them (fn_71005c63d0, fn_71005c5478) from oInfesterShootAttackDef (+0x520) and oInfesterReloadAttackDef (+0x610). |
| `0x710061fec8` | `CNailongAIComponent_InitAttacks` | In CNailongAIComponent's unit (tu_map 937): after the behaviour-tree base step (fn_7100369490) stores the +0x10 object at +0x147e0 when it is a CCharClassNailongAIComponent (fn_7100614184), then appends the embedded attacks at +0x146c8 and +0x14760 to the list at +0x161c and initialises them (fn_710060b214, fn_7100624a8c) from oNailongThornsAttackDef (+0x510) and oNailuggerAcidBallsAttackDef (+0x638). |
| `0x71006ad75c` | `CShakernautAIComponent_InitAttacks` | In CShakernautAIComponent's unit (tu_map 1047): after the base step (fn_710066193c, CRobotAIComponent's unit) stores the +0x10 object at +0x147f8 when it is a CCharClassShakernautAIComponent (fn_71006ac5f4), then appends the embedded attacks at +0x146d0 and +0x14738 to the list at +0x161c and initialises them (fn_71006a4200, fn_71006a6e4c) from oShakernautDoubleGroundShockAttackDef (+0x520) and oShakernautPiercingLaserAttackDef (+0x620). |

Declined (placeholder kept):
- `0x71003ad45c`: Stores the unreflected +0x1140 value into +0x14804 depending on fn_71003ad4dc (unknown); the event it handles is not read, so its purpose is not plain.
- `0x71003ad694`: Predicate gated on the wpBossCamera link, CBossCameraCtrl not being current, owner life state and CCharClassForceBossCameraTrack, but its answer is the unknown vf_0x7c8; what it decides is not plain.
- `0x71003ad7ec`: Counts times while fn_710110c7f8 (an unknown predicate on the owner's target) holds; the meaning of that predicate, and so of the timers, is not shown.
- `0x71003ad8e4`: Passes the owner's char class to fn_7100df5cec and stores a life-holder string id into the manager's unreflected +0x2230; purpose not plain.
- `0x71003af880`: Generic CRntVector EmplaceBack of a 0x20-byte record also used by CInventoryComponent; generic container code.
- `0x71003afa88`: Constructor of UnkRecord_7101147868 (a record used by CInventoryComponent), not CBossAIComponent code.
- `0x71003afca0`: Passes the string id at +0x518 of the +0x14908 object to three unknown manager services; the object's type and the services' roles are not shown.
- `0x71003b0754`: Two branches on the unreflected flag +0x148d8 (unlock doors vs. lock doors and save "_startcombat" with wpStartCombatCheckpointStartPoint/sStartCombatCheckpointSnapshotId) plus unknown fn_71003b0300; can't summarise without guessing what the flag means.
- `0x71003b73d4`: Shared attack step fn_71003609b8 then drops the listener's weak handle and each entry's reference; the step and the slot are unidentified, so whether it is a reset, an end or something else is not shown.
- `0x71003b74a8`: Generic weak-handle assignment (AssignRef of other's weak handle into +0x20), not class-specific.
- `0x71003b78f8`: Generic CRntVector reserve/grow of the 0x28-byte charge entries (container code).
- `0x71003b7a64`: Generic CRntVector append-copy (container code).
- `0x71003bb408`: Base update step then sets the broadphase flag at +0x6a of the HurtboxHidden/Hurtbox colliders to 1/0; the flag's meaning and the function's slot are not shown, so a name would be a guess.
- `0x71003c4e64`: proposed CAutoolAIComponent_SetTimelineIdByKind; review: vague (it starts one of three timelines unless already active, which "SetTimelineId" does not say). Reverted.
- `0x71003c60c0`: Unmatched/unidentified base step fn_7100662110, timeline id kind 2, then all three thruster colliders and FX in the mode-0 state; its role (slot) is not shown.
- `0x71003c6a5c`: Copies +0x48 into +0x50 of the object behind the map entry matching a position; the object and its fields are unidentified, so 'reset/restart' would be interpretation.
- `0x71003c6fa4`: Generic reserve of a CRntSmallDictionary's two parallel arrays (container code).
- `0x71003c716c`: Reacts to an event of kind 3 with an unrecovered name hash; without the event's identity the purpose cannot be stated without guessing.
- `0x71003daf00`: Runs the base handler then emits one of two unnamed hashes (and a vtable call) by a message flag; the hashes and the message are unidentified, so no plain name.
- `0x71003db2c4`: proposed CAutsniperAIComponent_PassRisingValueToLayerNode; dropped before review: identical body to fn_71003db3cc; the two names differed only by calling context
- `0x71003db3cc`: proposed CAutsniperAIComponent_PassFallingValueToLayerNode; dropped before review: identical body to fn_71003db2c4; the two names differed only by calling context
- `0x71003db6e0`: Sets an unreflected byte at +0x14689 of the owner's AI component when its two arguments are 2 and 1; what the arguments and flag mean is not shown.
- `0x71003dde34`: A per-frame step calling three unmatched helpers plus a bReceivingCall countdown; can't summarise beyond a vague Update.
- `0x71003de7b4`: Base call then copies the target's position into the output when an unidentified check (fn_71009e12d0) passes on the target's +0x208; the output's meaning is unclear.
- `0x71003de844`: Returns 1 or 2 from the same unidentified target check and request fields; what the codes mean is not shown.
- `0x71003e0aac`: Looks like the attack's start (base call, state 1, track-link hookup, track fired at 30), but the base fn_71003608ac's role (start vs restart) is not established in the code, so left unnamed.
- `0x71003e1134`: Emits an unnamed hash and enters state 2 with a tunable word, else falls back; near-copy of CGoliathAttack's fn_710058ebb0 and the hash/state names are unknown.
- `0x71003e7bf8`: Sets a flag byte of another object from an unreflected owner byte and a blackboard property found by string-table index; property not identified.
- `0x71003e819c`: Base update plus several effects on an unreflected flag (+0x14a28), the attack's +0x58 and an anim track; not summarisable without guessing.
- `0x71003e82f0`: Returns 1.5 or -1 from the attack state and an unreflected flag; what the value is for is not shown.
- `0x71003f4bc0`: a compound predicate over fTimeBeforeWarningAttack (+0x624 of the char class), unnamed fields +0x14ba4 and +0x14518 == 2 and the owner's +0x258 attack-component check; its purpose can't be stated without guessing
- `0x71003f4d28`: message-handler override that after the base handler toggles the unnamed flags +0x14ba1/+0x14ba2 and sets one of two unnamed timeline keys; several effects, no plain verb phrase

**Independent review.** A fresh subagent that had not seen the naming reasoning got the sources and 25 of the 30 proposed names, drawn with `random.seed(202)`, and judged each against the code: 24 right, 1 vague, 0 wrong. The batch passed. The vague name (`0x71003c4e64`) was reverted, and four reasons the reviewer found imprecise were corrected (`0x71003b50c4`, `0x71003ea5fc`, `0x71003b0054`, `0x71003afd68`). Two further names (`0x71003db2c4`, `0x71003db3cc`) were dropped before review because their bodies are identical.

**Cost.** Four naming subagents of about 190k tokens each (767k in all) and one reviewer of 230k tokens, plus this session's share; about 34k subagent tokens per landed name. This environment does not show the bill, so there is no dollar figure.

**Notes for later.** The five `*_InitAttacks` functions (`CBigkranXAIComponent`, `CGoliathXAIComponent`, `CInfesterAIComponent`, `CNailongAIComponent`, `CShakernautAIComponent`) are one template compiled in each class's own unit, but all are defined in `src/game/CBigkranXAIComponent/fn_71003f47fc.cpp`; moving them to their classes' folders is a file-placement job for later. The source comment on `CBossAIComponent_LockDoors` ("locks or unlocks") is wrong: its bool is the callee's force flag, and every call drives the door toward the locked state.

**Name 22 functions in five class directories of range 3 (#656, 2026-11-23).**

Before: the last six qualifying classes of the third address range (`0x710079f5c1` to `0x71009cf11c`) still had 40 functions named `fn_<addr>`. Those are the directories `CCharClassShootActivatorHidrogigaComponent`, `CCharClassLavaPoolComponent`, `CHydrogigaZiplineComponent`, `CAutsniperSpawnPointComponent`, `CSamusAirMovementState` and `CSamusMagnetGloveMovementState`.

After: 22 of them carry inferred names (name_source `inferred`), applied with `tools/rename.py` and recorded with their evidence in `data/names.csv`. The rest keep their placeholders, listed below with the reason. Only the names change; the code does not.

This is the second and last batch of naming session 3 of 4; #654 has the first eight classes. The classes were chosen the same way, which leaves six, below the usual eight to twelve. Several directories hold more than one class's functions, so each name follows the class that the function works on:
- the lava pool's char-class directory holds `CLavaPoolComponent`'s functions and one `CWaterPoolComponent` getter;
- the zipline directory also holds `CHydrogigaZiplineRailComponent`;
- `CAutsniperSpawnPointComponent/fn_7100a15260.cpp` holds the static initialisers of eight units, each named for its unit's class.

| Address | Name | Evidence in the code |
|---|---|---|
| `0x71008fbdcc` | `CLavaPoolComponent_InitFromCharClass` | after the base step, keeps the CCharClassLavaPoolComponent at +0xca8 and, when +0x21 is set, copies its fDamagePerTime..fMaxDamage (+0x88..+0x98) into oConfig (+0xc90) |
| `0x71008fc2fc` | `CLavaPoolComponent_LoadFromBlackboard` | reads the "Used" property (g_unk_7172733338, InitProperty in fn_71008fdc40) from the current scenario's blackboard section into +0xcb1; when set, copies the level to the heights at +0xc50 and moves the pool there |
| `0x71008fc438` | `CLavaPoolComponent_UpdateLevelChange` | after fn_71010c4234, unless +0xcb1 ("Used") is set and while the level change runs (+0xcb0): once the time is past fChangeTime (+0xcbc) and the level is within 0.001 of 0 or 1 it ends the change (slot 0x238), else passes slot 0x230 whether the target (+0xcc0) is not above zero and advances the time |
| `0x71008fc524` | `CLavaPoolComponent_SetUsed` | the writer of the "Used" property: removes two ids from the owner's component at +0x2e8 (fn_7100a2b7b8), sets +0xcb1 and, unless the blackboard is locked, stores it in the current scenario's blackboard section, then fn_7100901260 |
| `0x71008fc678` | `CLavaPoolComponent_ResetDamage` | after the base step, clears +0xbc0, copies the five oConfig damage values (+0xc90) to +0xbc4 and resets the damage request at +0xac0 with 0 |
| `0x71008fceb4` | `CLavaPoolComponent_GetLavaVolumesId` | returns the qualified id of g_unk_7172733360, the "LAVA_VOLUMES" property (InitPropertyEx in fn_71008fdc40) |
| `0x710090a62c` | `CWaterPoolComponent_GetWaterVolumesId` | in CCharClassWaterPoolComponent's unit (tools/tu_map.py, unit 1396): returns the qualified id of g_unk_7172734660, the "WATER_VOLUMES" property (InitPropertyEx in fn_710090de40) |
| `0x71008fdc40` | `CCharClassLavaPoolComponent_InitStatics` | the static initialiser of unit 1393 (tools/tu_map.py): the "LAVA_POOL" id, the "Used" and "LAVA_VOLUMES" properties and the class registrations |
| `0x710091c344` | `CHydrogigaZiplineComponent_Destroy` | the destructor: the vtable of unit 1410 (g_unk_7101a825f8, data_map: CHydrogigaZiplineComponent), frees lstLinkedMagnetSlidingBlocks (+0x4f8), then the base destructor fn_710091e510 |
| `0x710091c3f4` | `CHydrogigaZiplineComponent_DestroyAndDelete` | the deleting destructor: the same body as fn_710091c344, then operator delete |
| `0x710091d194` | `CHydrogigaZiplineRailComponent_Destroy` | the destructor: the vtable of unit 1411 (g_unk_7101a827e8, data_map: CHydrogigaZiplineRailComponent), frees lstAttachedZiplines (+0x40), then the component destructor fn_71010c4194 |
| `0x710091d244` | `CHydrogigaZiplineRailComponent_DestroyAndDelete` | the deleting destructor: the same body as fn_710091d194, then operator delete |
| `0x7100a15260` | `CAutsniperSpawnPointComponent_InitStatics` | the static initialiser of unit 1526 (tools/tu_map.py, hint CAutsniperSpawnPointComponent): the unit header and the EAutsniperSpawnPointDir enum with its converters, then the class getter CAutsniperSpawnPointComponent::refl_GetClass and its type registration |
| `0x7100a1d550` | `CSlidleSpawnPointComponent_InitStatics` | the static initialiser of unit 1533 (tools/tu_map.py, hint CSlidleSpawnPointComponent): the unit header and the ESlidleOutSpawnPointDir enum with its converters, then the class getter CSlidleSpawnPointComponent::refl_GetClass and its type registration |
| `0x7100a419e0` | `CSaveGameLogicAction_InitStatics` | the static initialiser of unit 1557 (tools/tu_map.py, hint CSaveGameLogicAction): the unit header and the CSaveGameLogicAction::EDestination enum with its converters, then the class getter CSaveGameLogicAction::refl_GetClass and its type registration |
| `0x7100a4d830` | `CEmmyStateOverrideLogicAction_InitStatics` | the static initialiser of unit 1565 (tools/tu_map.py, hint CEmmyStateOverrideLogicAction): the unit header and the CEmmyStateOverrideLogicAction::EMode enum with its converters, then the class getter CEmmyStateOverrideLogicAction::refl_GetClass and its type registration |
| `0x7100a51650` | `CPerceptionModifierLogicAction_InitStatics` | the static initialiser of unit 1570 (tools/tu_map.py, hint CPerceptionModifierLogicAction): the unit header and the CPerceptionModifierLogicAction::EMode enum with its converters, then the class getter CPerceptionModifierLogicAction::refl_GetClass and its type registration |
| `0x7100ac1950` | `CCharClassProjectileMovement_InitStatics` | the static initialiser of unit 1621 (tools/tu_map.py, hint CCharClassProjectileMovement): the unit header and the CCharClassProjectileMovement::EProjectileMeleeHitReaction enum with its converters, then the class getter CCharClassProjectileMovement::refl_GetClass and its type registration |
| `0x7100967ec0` | `CCharClassEnemyMovement_InitStatics` | the static initialiser of unit 1438 (tools/tu_map.py, hint CCharClassEnemyMovement): the unit header and the CCharClassEnemyMovement::ETurn180Mode enum with its converters, then the class getter CCharClassEnemyMovement::refl_GetClass and its type registration |
| `0x71009bbed0` | `CCharClassNavMeshItemComponent_InitStatics` | the static initialiser of unit 1477 (tools/tu_map.py, hint CCharClassNavMeshItemComponent): the unit header and the ENavMeshItemType enum with its converters, then the class getter CCharClassNavMeshItemComponent::refl_GetClass and its type registration |
| `0x710098d790` | `CSamusAirMovementState_GetMorphBallTransition` | fills a transition: a fixed state hash when the owner plays a CCharClassInstantMorphballConversionTrack, else the reflection singleton's "fall2mb" id (+0xfd8) |
| `0x71009afa90` | `CSamusMagnetGloveMovementState_InitStatics` | the unit's static initialiser: the header, CParams's and the ESurfaceType enum's registration, the tunable, and the meleemagnetwall, meleemagnetceiling, GrappleInitAngle ids and the magnet platform loop vibration path |

Declined (placeholder kept):
- `0x7100897344`, named `CShootActivatorHidrogigaComponent_LoadUsedFromBlackboard` at first. Review: vague, because its sibling `0x7100897be8` reads the same "Used" flag. Reverted.
- `0x7100897298`, `0x7100897458`, `0x7100897be8`, `0x7100898434`, `0x7100898498`: each is a base step plus a link, a water nozzle request or a flag; which reflected link (`wpOtherActivator`, `wpWaterNozzle`) each one serves is not shown.
- `0x71008fbe7c`: keeps a weak handle to an object that `fn_71008fbfc0` finds; "platform" is only a placeholder word, and the object's class is not shown.
- `0x71008fc70c`, `0x71008fc748`, `0x71008fc90c`: an actor entering and leaving the pool tells its player info an id; what that call means is not shown.
- `0x710091c8c0`: tells slot 0x178 when a new value passes the transform's height; the slot's role is not shown.
- `0x710098923c`: clears the air state's fields after a base step, which may be the enter or the exit step.
- `0x710098ce94`, `0x710098d8b8`: both send the reflection singleton's "fall" id; what sets them apart (event kind 1, and `fn_71009e75e8`'s test) is not shown.
- `0x710098b590`: the review judged `CSamusAirMovementState_TryEnterMagnetGlove` right, but a file under `drafts/` calls this function, and `rename.py` would rewrite that draft. This session leaves `drafts/` alone, so it is left for a session that may touch drafts.
- `0x71009ae8e8`, `0x71009ae954`, `0x71009ae9c0`: tests of `fn_7100976c94` on the actor's position, gated by +0x190. Two of them are identical twins, and the test's meaning is not shown.

**Independent review.** A fresh subagent that had not seen my reasoning got the sources and all 24 names (fewer than 25, so no sampling). It judged each name right, vague or wrong.
- Result: 23 right, 1 vague, 0 wrong.
- I reverted the vague name.
- I corrected three kinds of reason: the eight initialisers now name the class getter they call, `UpdateLevelChange` notes the early return on "Used" and the 0.001 tolerance, and `SetUsed` no longer calls the component a timeline and notes the locked-blackboard case.
- I then withdrew `0x710098b590` for the drafts reason above.

**Cost.** Since #654 was opened, this session used 10.5k output tokens and 4.8M cache reads. Most of this batch's drafting happened before then and is counted in #654's figure. The reviewer used 17k output tokens, 83k cache writes and 5.8M cache reads. Leaving out that earlier drafting, that is about 1.3k output tokens and 0.48M cache reads per landed name.

**Findings.** A draft, `drafts/game/CKraidAIComponent/fn_71005fcea4.cpp`, calls `0x710098b590` with the id "magnetwallrelaxshot", which supports the magnet-glove reading of that function.

**Inferred names, session 4 batch 1: 33 functions from CRotationalPlatformComponent to CAutsharpSpawnPointComponent (#657, 2026-11-23).**

Before: the unnamed matched functions of 12 classes, from `CRotationalPlatformComponent` to `CAutsharpSpawnPointComponent`, were named `fn_<addr>`.

After: 33 of them carry inferred names (name_source `inferred`), recorded with their evidence in `data/names.csv` through `tools/rename.py`; 24 keep their placeholders. Code is unchanged apart from the names.

This is batch 1 of naming session 4 of 4 (classes whose lowest function is at 0x71009cf11d or above), following the pilot in #649.

**How the classes were chosen.** From the compiled objects of every `src/game/<Class>/` directory with a real class name, taken in ascending order of the lowest address the class defines: every function defined there is `O`, 4 to 40 are named `fn_<addr>`, none is in `data/equivalence.csv`. As in #649, the generated-directory rule is applied per function: a function whose placeholder or address appears in a generated directory keeps it. `CRumbleComponent` through `CAutsharpSpawnPointComponent` follow `CRotationalPlatformComponent`; `CSamusMovement` qualified but all of its candidates were declined. Functions whose unit (`tools/tu_map.py`) is another class's, but which are defined in this directory, were declined rather than named for the directory.

| Address | Name | Evidence in the code |
|---|---|---|
| `0x71009d890c` | `CRotationalPlatformComponent_UpdateRotation` | after the base step, while rotating (+0x88) eases the owner's z angle toward the target angle (+0x90, degrees) over 0.3 s, sets a timeline id once on reaching it, and stops after 2 s |
| `0x71009d9650` | `CRotationalPlatformComponent_InitStatics` | the unit's static initialiser: the ERotationDirection enum and its converters, the ROTATIONAL id, the Used property, the class getter, the unit's type registration and six collider and state ids |
| `0x71009da040` | `CRumbleComponent_MarkRumbleStopped` | sets +0x63 on the first rumble entry (list +0x48) whose handle names the given object; +0x63 is the flag fn_71009da834 sets after fading a rumble out |
| `0x71009da364` | `CRumbleComponent_UpdateRumblePositions` | for each rumble entry flagged at +0x62, takes the point the owner's +0x228 component gives for the entry's name, or the owner's position, and moves the rumble there (fn_7100072484) |
| `0x71009dae9c` | `CRumbleComponent_MakeRumbleDescFromSoundDef` | reads a sound definition into a sound description (fn_7101037bc0) and copies its file, kind, position and tunables into the rumble description it is given |
| `0x71009dbdb8` | `CRumbleComponent_ResizeRumbleEntries` | grows the component's 0x68-byte rumble entry vector to n (fn_71009dbeec) and default-constructs the new entries; the component calls it to add one entry |
| `0x71009dc0cc` | `CRumbleComponent_EraseRumbleEntry` | destroys the rumble entry at the index and moves the later 0x68-byte entries down by one |
| `0x71009f3ae0` | `CShockWaveComponent_DestroyAndDelete` | the deleting destructor: runs the complete destructor (vtable g_unk_7101a8a820, node list +0x250, member +0x40, base fn_71010c4194) and frees the object |
| `0x71009f3b68` | `CShockWaveComponent_Reset` | after the CComponent base step fn_71010c4228, assigns a freshly constructed member to +0x40 (fn_71009f35b0, fn_71009f3bf8), frees and empties the node list +0x250 and clears +0x280 to +0x298 |
| `0x71009f4bf8` | `CShockWaveComponent_AddActor` | appends the actor to the node list +0x250, except when it is the player (fn_7100defcd4) or the game manager's second player (+0x29a0) and either is already listed |
| `0x71009f4d18` | `CShockWaveComponent_CanHitActor` | false for a listed actor unless active (+0x244) and timer +0x298 at 0 or forced; under a full circle (+0x168) needs the actor within half angle +0x28c of the direction; then box vs sphere radius +0x284 |
| `0x71009f4f48` | `CShockWaveComponent_GetDirection` | returns a unit xy vector: +x or -x by the sign of the linked object's (+0x1c8) angle y, or +y turned by the owner's angles when +0x189 is set, then turned about z by +0x16c |
| `0x71009f5b78` | `CShockWavePoolComponent_Destroy` | the complete destructor: sets vtable g_unk_7101a8a9b0, frees the array +0x2a8 and the node list +0x268, destroys the member +0x40 and runs the component base destructor fn_71010c4194 |
| `0x71009f5c18` | `CShockWavePoolComponent_DestroyAndDelete` | the deleting destructor: runs the complete destructor (as fn_71009f5b78) and frees the object |
| `0x71009f5cc0` | `CShockWavePoolComponent_Reset` | after the CComponent base step fn_71010c4228, assigns a freshly constructed member to +0x40 (fn_71009f5730, fn_71009f5d50), frees and empties the node list +0x268 and clears +0x298 and +0x318 |
| `0x71009f7da4` | `CShockWavePoolComponent_AddActor` | appends the actor to the node list +0x268, except when it is the player (fn_7100defcd4) or the game manager's second player (+0x29a0) and either is already listed |
| `0x71009f7ec4` | `CShockWavePoolComponent_CanHitActor` | false for a listed actor unless active (+0x244) and timer +0x320 at 0 or forced; true with no point segment (+0x2a8: no points, or one with +0x2d4 clear), else whether the actor's 2D box touches the segment |
| `0x71009f8074` | `CShockWavePoolComponent_GetDirection` | returns a unit xy vector: +x or -x by the sign of the linked object's (+0x1c8) angle y, turned about z by +0x164 (opposite sign for +x) |
| `0x71009f8bcc` | `CCharClassShotComponent_Destroy` | the complete destructor: sets vtable g_unk_7101a8ab40, destroys the owned list +0x58 (vLaunchShotConfigs) and runs the CCharClassComponent base destructor fn_71011acd74 |
| `0x71009f8c70` | `CCharClassShotComponent_DestroyAndDelete` | the deleting destructor: runs the complete destructor (as fn_71009f8bcc) and frees the object |
| `0x71009f8d1c` | `CCharClassShotComponent_FindLaunchShotConfig` | finds the first entry of vLaunchShotConfigs (+0x58, count +0x60) whose sID (CShotLaunchConfig +0x10) equals the key and stores it in out; CShotComponent fires the found config |
| `0x71009fa098` | `CShotLaunchConfig_SetUpLaunch` | resets the launch state (fn_71009f9dc0), stores origin, target and direction, two flags, a float, frame word g_unk_7101d58e48 and the config at +0x40; returns true; base step of fn_71009feb78 |
| `0x71009fa8fc` | `CShotLaunchConfig_GetTrajectoryOffset` | writes the offset after time t of a shot along (dirX, dirY) at speed under gravity: x = dirX*speed*t, y = dirY*speed*t - gravity*t*t/2, z = 0; called twice by CProjectileMovement update |
| `0x71009fe030` | `CShotLaunchConfig_InitStatics` | the unit's static initialiser (tu_map initialiser of unit 1509): header ids, class getter fn_71009f98c4, the CRntVector of unique_ptr CShotLaunchConfig types and iterators, the conversion |
| `0x7100a03a14` | `CSmartObjectComponent_LoadFromFile` | after the base read fn_710024fc0c reads a bool and six strings from a CRntFile and sets reflected sOnUseStart, sOnUseFailure, sOnUseSuccess, sUsableEntity, sDefaultUseAction, sDefaultAbortAction, bStartEnabled |
| `0x7100a05880` | `CSmartObjectComponent_InitStatics` | the unit's static initialiser (tu_map initialiser of unit 1512): header, class getter fn_7100a00014, the SMARTOBJS component id and the useinit and useabort ids |
| `0x7100a076b0` | `CUnlockAreaSmartObjectComponent_SendGrabRequest` | hands the player grabber (+0x260) the grab request at +0xc0 (fn_710113d940, CGrabComponent unit) named by the id at +0x148, else +0x68, with the word at +0x40; then clears +0x148 |
| `0x7100a07a90` | `CUnlockAreaSmartObjectComponent_IsNotPlayingRelax` | true when the owner animation component (+0x220) has no playing track whose action is the id table relax id (+0x1d78) per fn_710117ae38; false without an animation component |
| `0x7100a09348` | `CWeightActivatedPlatformSmartObjectComponent_InitStates` | registers the seven states of the state machine at +0x180 and binds their callbacks to the platform, inits the registry map at +0x560 under the owner name, caches a name hash at +0x5a0 |
| `0x7100a09f7c` | `CWeightActivatedPlatformSmartObjectComponent_LoadFromBlackboard` | reads the Finished property (g_unk_71727434e0) from the given blackboard section of the current scenario and, when true, runs fn_7100a0a08c (state 7, stores Finished true) |
| `0x7100a130d0` | `CSwifterSpawnGroupComponent_OnEntityGenerated` | runs the base step fn_710111b64c (calls sOnEntityGenerated +0x228), turns off (fn_710024fa0c) every vectSpawnPoints +0x68 entry that is on and whose actor id is the given name, counts +0x428 up to 3 |
| `0x7100a135f0` | `CSwifterSpawnGroupComponent_InitStatics` | the unit's static initialiser: header ids, the ESwifterSpawnGroupDirection and ESwifterSpawnGroupSpawnMode enums, the class getter fn_7100a1204c, the unit's type registration |
| `0x7100a148d0` | `CAutsharpSpawnPointComponent_InitStatics` | the unit's static initialiser: header ids plus the spawn_right id, the EAutsharpSpawnPointDir enum and its int converters, the class getter fn_7100a13bd0, the unit's type registration |

Declined (placeholder kept):
- `0x71009d8b90` (CRotationalPlatformComponent): a message handler that runs the rotation's end (fn_71009d8bcc) for two message types; what the types are is not shown
- `0x71009d8ee4` (CRotationalPlatformComponent): the same handler through a this pointer 0x40 bytes in; which base it serves is not shown
- `0x71009da0a8` (CRumbleComponent): the same body as fn_71009da040 on a pointer 0x40 bytes into the component (list +8); which base or interface it serves is not shown
- `0x71009db2e0` (CRumbleComponent): builds a rumble description from a definition and starts it (fn_71009dacbc); fn_71009db4b8 has the same body, and nothing shows which definition kind each serves
- `0x71009db4b8` (CRumbleComponent): the same body as fn_71009db2e0; nothing shows what tells the two apart
- `0x71009e6940` (CSamusMovement): returns whether the ghost aura ability's state is 3 to 6; the states are not named
- `0x71009e9acc` (CSamusMovement): zeroes about a dozen unnamed fields (+0x40, +0x7c, +0x6e8, +0x2314 and others) and sets +0x22f9; no caller or string shows what this partial reset is for
- `0x71009e9b10` (CSamusMovement): sets the bool at +0x22f9 when it differs (read by fn_71009f0bb0); nothing names what the flag means
- `0x71009ebe04` (CSamusMovement): true when the timer +0x2314 is positive, a game manager member check (fn_7100f0ca8c) holds, or the animation is in a CCharClassIgnoreHangTrack; what the three share is not shown
- `0x7100a042e0` (CSmartObjectComponent): runs the script the id at +0x48 names (which reflected field is unknown), calls unnamed fn_7100a03118, then a grab request; its role in use would be a guess
- `0x7100a0746c` (CUnlockAreaSmartObjectComponent): after input and flag checks either runs vf_0x1a8 when the id equals unlockareaout or sets +0x150 and fetches the tunable sDialogID text, which is dropped; purpose not plain
- `0x7100a0782c` (CUnlockAreaSmartObjectComponent): sends the owner +0x220 the hash at +0x70, sets an input wait of tunable fIgnoreInputTime, asks the CMorphBallMovement for mode 1, clears +0x148; which use step this is would be a guess
- `0x7100a09948` (CWeightActivatedPlatformSmartObjectComponent): no direct callers; does several steps (timeline on and off keys, state 3 request, slot colour, track start, fn_7100a09cd4); calling it the class update would be a guess
- `0x7100a09cd4` (CWeightActivatedPlatformSmartObjectComponent): requests state 5, clears the Finished blackboard flag, sets the linked usable +0xfa flag true; states and flag unnamed, so enable or reset would be a guess
- `0x7100a0a2dc` (CWeightActivatedPlatformSmartObjectComponent): requests state 6, clears the Finished blackboard flag, sets the linked usable +0xfa flag false; states and flag unnamed, so disable would be a guess
- `0x7100a0ab24` (CWeightActivatedPlatformSmartObjectComponent): event handler that calls fn_7100a046ec, passes the event name to the linked user vf_0x178 and requests state 3; meaning of the state and slot unknown
- `0x7100a0ad9c` (CWeightActivatedPlatformSmartObjectComponent): has side effects (hands player back, tries linked usable fn_7100aa1098, else blocks input for track length); a CanUse name would not fit and its role is unclear
- `0x7100a0d480` (CWeightActivatedPlatformSmartObjectComponent): when bDisableWhenEmmyNearby (+0x558) is set runs fn_7100a0a2dc for true or fn_7100a09cd4 for false; no callers show what the bool reports
- `0x7100a131d0` (CSwifterSpawnGroupComponent): named ..._RemoveEntityAndResetTimeToSpawn at first; review: wrong, the spawn time is reset only when the count reaches 0 with +0x42c clear
- `0x7100a13224` (CSwifterSpawnGroupComponent): same tail as fn_7100a131d0 after the base fn_710111c56c, whose slot (a spawned actor going away, counters drop) is unnamed; a name would guess the event
- `0x7100a14190` (CAutsharpSpawnPointComponent): sets one of two flags on the owner by eSpawnDir; what the flags mean is not shown
- `0x7100a141e8` (CAutsharpSpawnPointComponent): a spawn check that also sends a message and sets +0x400; CanSpawn would hide the side effects
- `0x7100a17b30` (CSwifterSpawnGroupComponent): outside the class's unit (initialiser of unit 1527, CCaterzillaSpawnPointComponent; registers ECaterzillaSpawnPointDir and ECaterzillaSpawnPointOrder)
- `0x7100a4f6d0` (CSwifterSpawnGroupComponent): outside the class's unit (initialiser of unit 1567, CForbiddenEdgesLogicAction; registers navmesh::ENavMeshGroup and CForbiddenEdgesLogicAction::EState)

**Independent review.** Fresh subagents that had not seen the naming reasoning got the sources and a random sample of the names, and judged each right, vague or wrong, checking the stated evidence against the code.
- Round 1, 25 of 34 names (seed 4101): 24 right, 0 vague, 1 wrong. The batch failed. `0x7100a131d0`, named `CSwifterSpawnGroupComponent_RemoveEntityAndResetTimeToSpawn`, claimed a reset that happens only when the count reaches 0; reverted. One reason was corrected (`..._OnEntityGenerated` turns off every matching spawn point, not one).
- Round 2, 25 of 33 names (seed 4102): 25 right, 0 vague, 0 wrong, 1 reason with an error: `CShockWavePoolComponent_CanHitActor`'s reason said "true without a point segment", where the early return also covers one point with +0x2d4 clear. Corrected.

**Cost.** Proposals by three reading subagents (about 538k tokens) and two reviewers (about 427k tokens), plus this session's own reading, selection and checks. That is about 29k subagent tokens per landed name; the session's own share and a dollar figure are not visible from inside the session. A good part of this batch was one-time setup (toolchain, libc++ headers, class selection and the check scripts), and batches 2 and 3 were read in parallel with this one.

**Name 30 functions in 12 classes of naming range 2 (inferred) (#658, 2026-11-23).**

Before: 30 functions in twelve classes of naming range 2 (0x710058a369 to 0x710079f5c0, by each class's lowest function address) were still called `fn_<addr>`.

After: they carry inferred names (`name_source` `inferred`), applied with `tools/rename.py` with one reason each. Names only: no code, layout or struct changes.

**How the classes were chosen.** A class qualifies when it is a directory `src/game/<Class>/` with a real class name, every function defined there is status O, 4 to 40 of them are `fn_<addr>`, none is in `data/equivalence.csv` and none is referenced from a generated directory (`.gitattributes`). Under that strict rule only these twelve classes qualify in range 2, so this batch is all of them. Later batches will use the pilot's (#649) per-function rule instead: a class qualifies on the other conditions, and only the functions referenced from generated directories are skipped. Each PR will say so.

**Names** (evidence is what the code shows; offsets are into the object named):

| address | name | evidence |
|---|---|---|
| `0x7100606050` | `CKraidBouncingCreaturesMovementComponent_InitStatics` | the unit's static initialiser: the header ids, the "CKraidBouncingCreaturesMovementComponent" class id, the class getter, the unit's type registration |
| `0x71006052a4` | `CKraidBouncingCreaturesMovementComponent_BeginPlay` | after the base step that sets the launch velocity from the direction (fn_7100ac3880), registers with the game manager under the unit's class-name id (fn_7100de9540), then adds the linked actor's velocity (+0x230) times fOwnerVelocityFactor (char class +0x11c) when bAddOwnerVelocityOnBeginPlay (+0x11a) is set |
| `0x7100623af0` | `CNailongThornMovementComponent_InitStatics` | the unit's static initialiser: the "NailongThornMovementComponent" class id, the "fDamageNailongThorn" and "fDamageDepthornBall" ids, the class getter, the unit's type registration |
| `0x7100623080` | `CNailongThornMovementComponent_Update` | takes dt and ends in the projectile movement's update (fn_7100ac3a78); before it, advances the oscillation phase and offset by amplitude times sine; the sway step runs only while +0x5e0 is set and also rewrites the side vector at +0x4f8 |
| `0x710062314c` | `CNailongThornMovementComponent_ImpactWhenOutOfRange` | after the movement component's step, sets the "onimpact" id on the owner's timeline when the thorn is farther from its CNailongAIComponent shooter than the float at +0x4d8 of that AI's +0x1610 object (not a reflected member) |
| `0x71006238ec` | `CNailongThornMovementComponent_SetUpDamage` | fills the request with one of two tunable values and the matching unit id, "fDamageDepthornBall" or "fDamageNailongThorn", by the word at +0x5dc |
| `0x7100645568` | `CQuetzoaEnergyWaveAttack_OffsetByFacing` | adds a fixed offset (211 back along the facing sign, 78 up) to the given position |
| `0x71006455bc` | `CQuetzoaEnergyWaveAttack_ComputeAimDirection` | writes the direction from the wave's origin to the owner's target into an out parameter; returns false with no target or more than 70 degrees (1.2217 rad) off the facing direction, so targets behind are rejected; stores nothing on the attack |
| `0x7100645698` | `CQuetzoaEnergyWaveAttack_UpdateAim` | after the base step with dt, re-aims from the owner's position at its target and keeps the new direction when fn_71006457c4 allows it |
| `0x7100663d2c` | `CRockDiverAIComponent_AdvancePhase` | advances the phase at +0x146dc from 0 to 1 and from 1 to 2 |
| `0x7100699150` | `CScorpiusPoisonousSpitMovementComponent_Update` | takes dt and starts with the projectile movement's update (fn_7100ac3a78); while +0x5d8 is set it counts a timer, and once (+0x5d9, only when the owner has a timeline) sets a timeline id when it passes fTimeToReachExplosionRadius + fTimeToMaintainExplosionRadius - fTimeToDisapear of CTunableCharClassScorpiusPoisonousSpitAttack |
| `0x7100699288` | `CScorpiusPoisonousSpitMovementComponent_FaceAlongVelocity` | after the movement component's step, turns the owner to face along the velocity at +0x4b8 (its z angle plus pi) and applies the transform; the angle includes a +pi offset, so the owner's x axis ends up against the velocity |
| `0x710069f1a0` | `CScourgeAIComponent_Destroy` | the destructor: the vtable CScourgeAIComponent::refl_Construct stores, the embedded CScourgeTongueSlashAttack's destructor, then the base destructor |
| `0x710069f244` | `CScourgeAIComponent_DeletingDestroy` | the destructor's body as fn_710069f1a0, then frees the object |
| `0x71006a0620` | `CScourgeAIComponent_StoreBiteAngle` | after the base step, when the argument is the current target, writes the signed angle in degrees between the actor's forward axis and the target under the key fBiteAngle (g_unk_7172704f30, from the unit initialiser) into the property bag of the actor's +0x220 component |
| `0x71006c7a40` | `CSluggerAcidBallMovementComponent_BeginPlay` | after the base step that sets the launch velocity (fn_7100ac3880), adds the linked actor's velocity times fOwnerVelocityFactor when bAddOwnerVelocityOnBeginPlay is set and copies fTimeMeleeable and fTimeAbortable from the char class (+0x134, +0x138); a first-time flag at +0xf9 guards a final vtable slot 0x260 call |
| `0x71006de7c4` | `CVulkranAttackManager_Destroy` | the destructor: the vtable its unit's constructor stores, the list at +0x18 destroyed, the counted reference at +0x8 dropped |
| `0x71006de820` | `CVulkranAttackManager_DeletingDestroy` | the destructor's body as fn_71006de7c4, then frees the object |
| `0x71006de888` | `CVulkranAttackManager_Clear` | drops the reference at +0x8, clears the word at +0x10 and frees every node of the list, resetting its count |
| `0x71006df774` | `CVulkranMagmaBallMovementComponent_BeginPlay` | after the base step that sets the launch velocity (fn_7100ac3880), adds the linked actor's velocity (z set to 0, x and y limited to at most 600) times fOwnerVelocityFactor when bAddOwnerVelocityOnBeginPlay is set; a first-time flag at +0xf9 guards a final vtable slot 0x260 call |
| `0x71006df868` | `CVulkranMagmaBallMovementComponent_Update` | takes dt and starts with the projectile movement's update (fn_7100ac3a78); then, inside a lava pool (CVulkranMagmaBallMovementComponent_IsInLavaPool), calls vtable slot 0x338 with the reversed direction, the call the base hit handler fn_7100ac4c60 makes |
| `0x71006df98c` | `CVulkranMagmaBallMovementComponent_IsInLavaPool` | whether the owner's position, projected to 2D, is inside one of the registered CLavaPoolComponent objects that is not disabled |
| `0x71006e07b0` | `CWarLotusAIComponent_ResetBumpFactor` | after the base step, clears the bump state (value -1, factor 0, flag false) and writes the factor under "BumpToRelaxToImpactFactor" |
| `0x71006ecf98` | `CYamplotXBiteAttack_SetUpDamage` | fills the damage request with the first unit id and the value fn_7100789f5c gives for fDamageYamplotXStep or fDamageYampaStep by the word at +0x6fc of the object the AI holds at +0x14728, and sets +0xc8 to 1 unless the owner's +0x2c8 component is frozen; same layout as the other SetUpDamage requests |
| `0x710074ef00` | `CBossCameraCtrl_Construct` | the constructor: the base constructor, the vtable the destructors restore, the target list and the starting values |
| `0x710074efb4` | `CBossCameraCtrl_Destroy` | the destructor: the vtable, the target list's references dropped and freed, then the base destructor |
| `0x710074f058` | `CBossCameraCtrl_DeletingDestroy` | the destructor's body as fn_710074efb4, then frees the object |
| `0x710074f91c` | `CBossCameraCtrl_IsFinished` | true when not active; otherwise drops gone targets (fn_710074f550) and returns false when a target's animation plays a CCharClassIgnoreBossCameraFinishedTrack, or (unless the target's +0x1b8 object is in state 2 and the AI manager's +0x2410 part is empty) its AI is not a CBossAIComponent or its slot 0x7c8 answers true |
| `0x7100750804` | `CBossCameraCtrl_AddTarget` | adds a counted weak handle to the given actor to the target list at +0x2a0 unless it is null or already there |
| `0x7100750ab4` | `CBossCameraCtrl_HasTarget` | whether the target list at +0x2a0 holds the given actor |

**Declined** (left as `fn_<addr>`):
- CKraidBouncingCreaturesMovementComponent: `0x71006051ec` (extends the clone-family base step fn_7100ac3108, whose purpose is not shown), `0x7100605d64` (hit test on a base test fn_7100ac4ec0 that is not understood).
- CNailongThornMovementComponent: `0x71006232d0`, `0x71006233dc` (two slots with one body that sends "onimpact" once; which event each answers is not shown).
- CQuetzoaEnergyWaveAttack: `0x7100645408` (base step, a kind-5 parameter block and the first aim; "start" would be a guess), `0x7100646088` (writes +0x14a20, outside this 0x40-byte class; a clone of fn_7100ed77b8).
- CRockDiverAIComponent: `0x7100663780` (surface handler with a request hash, an aim and an effect; the event and ids are not named), `0x7100663b90` (base step and a CCharClassTweakDeathActionTrack branch; meaning not shown), `0x710066369c` (named `..._UpdateDistanceRatio` at first; second review: vague, since the key it writes is "OpenCloseWingsBlendingFactor" and the radius is fCloseWingsStartDistance. Reverted, as the brief asks for vague names).
- CScorpiusPoisonousSpitMovementComponent: `0x7100698ff4` (fn_7100ac3108 base step), `0x71006997e0` (hit filter on a base test that is not understood).
- CScourgeAIComponent: `0x710069f680` (forwards position and axes to fn_710069f728, not understood), `0x71006a052c` (tongue logic around CCharClassScourgeExtendTongueTrack, unclear), `0x71006a0884` (query on the embedded attack, meaning not shown), `0x71006a07e0` (named `..._IsTargetInRange` at first; first review: wrong, because it is also true with no target or no range object. No short name fits that predicate, so reverted).
- CSluggerAcidBallMovementComponent: `0x71006c79b4` (fn_7100ac3108 base step), `0x71006c7ba4` (hit test), `0x71006c7d1c` (melee hit sets a timeline id that is not named).
- CVulkranAttackManager: `0x71006de940`, `0x71006ded20` (add to a list and drop the held entry; the list's role is not shown).
- CVulkranMagmaBallMovementComponent: `0x71006df684` (fn_7100ac3108 base step and an id from a char-class string), `0x71006dfa88` (hit test with a player part).
- CWarLotusAIComponent: `0x71006e09e4`, `0x71006e0ca0` (bump start with +1 or -1 after base steps that are not understood), `0x71006e0acc` (picks a timeline id by hashes that are not named), `0x71006e0e14` (forwards to owner slot 0x2c0).
- CYamplotXBiteAttack: `0x71006eca84` (base attack check; "can start" would be a guess here), `0x71006ecb84` (sends an id to the animation in mode 2; unclear), `0x71006ecce4` (named `..._GetBiteActionId` at first; first review: vague, since nothing marks the id as an action. Reverted). `0x71006edc1c` sits in this directory but belongs to CYamplotXStepAttack's unit, so it was left alone.
- CBossCameraCtrl: `0x710074f104` (a start-like step on a base fn_71010ed98c that is not understood), `0x710074f6c4`, `0x710074f80c` (music manager kind 7 and an area name; meaning not shown).

**Independent review.** Two fresh subagents that had not seen my reasoning each got the sources and 25 names drawn at random, and checked the stated evidence against the code.
- First review (seed 20261124, 25 of 33): 23 right, 1 vague (`CYamplotXBiteAttack_GetBiteActionId`), 1 wrong (`CScourgeAIComponent_IsTargetInRange`, true with no target). Both were reverted. Three names were changed to engine words or a more exact verb on its advice (`..._StoreBiteAngle` from the key "fBiteAngle", `..._ImpactWhenOutOfRange`, `..._ComputeAimDirection`), and nine reasons were corrected.
- Second review on a new sample (seed 20261125, 25 of 31): 24 right, 1 vague, 0 wrong. The vague one (`CRockDiverAIComponent_UpdateDistanceRatio`) was reverted, and the reasons it found incomplete (the BeginPlay first-time flag, the Kraid order, the Boss camera conditions, the Vulkran slot 0x338 call, the Scorpius +pi offset) were corrected.

**Cost.** This session so far, including both reviews: about 125k output tokens, 0.72M cache writes and 54.5M cache reads. At the pilot's rates that is about $19, or about $0.63 per landed name. That figure also covers one-time setup (toolchain, libc++ headers, class selection) and most of the reading for batch 2, so the per-name cost of this batch alone is lower. The reviewers used about 217k and 220k tokens.

**Notes for later.** `CVulkranMagmaBallMovementComponent_BeginPlay` is defined in `src/game/CSluggerAcidBallMovementComponent/CSluggerAcidBallMovementComponent_b38.cpp` (unit 1087); moving it was left out so objects compare by path. `rename.py` also updated one caller in `drafts/` (`CVulkranAttackManager_Clear`), as it does for every hand-written use.

**Match five functions by building their units' statics in one file (unit 180, CShipRechargeComponent) (#644, 2026-11-23).**

A pilot of matching functions whose only difference is where their function-local statics sit, by building
each unit's statics in one file (the lead from #637, "Not matched (16), by cause").

**Why the distances differ.** On AArch64 the compiler's GlobalMerge pass merges a unit's internal globals
(function-local statics and their guards included) into one block, sorted by size and, for equal sizes, in
the order the module created them. So a unit's 8-byte statics (guards, string ids) come first and its larger
objects after them, and a function's guard-to-object distance is the size of everything sorted between the
two. Built alone, a function finds its object right after its guard. With the functions that own the
in-between statics in the same file, in the unit's order, the distance comes out right with no other change.

**Matched (5), in two units:**
- Unit 180, new `src/game/UnkTU180/UnkTU180_NameLookup.cpp`: `fn_710015ddc0`, `fn_710015dc04` (both were
  drafts) and `fn_710015e600` (new). The 8-byte static between the two drafts' guards, which #637 could not
  place, is `fn_710015e600`'s guard: it is the only function in main that names it, and its string object sits
  after the other two. So no placeholder static was needed. tools/tu_map.py puts `fn_710015e600` in unit 181;
  its statics say it belongs to unit 180 (two objects cannot share a merged block), so the unit boundary there is
  off. The three lookups are declared once in `include/game/UnkTU180.h`; their callers
  (`UnkUnit180_Lookup.cpp`, `UnkUnit181_Lookup.cpp`, `UnkTU151_Resize_ovb0249.cpp`) include it and still match.
  `UnkUniformTable` gains its block count (+0x4c), which `fn_710015dc04` loops over.
- Unit 1598 (CShipRechargeComponent): `fn_7100a8b840` and `fn_7100a8bc44` (both drafts) go into
  `CShipRechargeComponent_Update_A5_b76.cpp`, before `fn_7100a8bfc8`, which still matches. Each of the three
  has a guarded path id; the first two also a guarded 0x70-byte sound description. `fn_7100aa3330` moves to
  `include/game/CUsableComponent.h` (now called from two files). The draft's own `UnkSoundRef` and
  `UnkSaveGamePair_b54` give way to the headers'.

**Did not work, and why** (the four other units #637 listed):
- Unit 2564 (`fn_7100e68844`): between guard and object lie a global of the unit initialiser and a guard of
  `fn_7100e68f44` (10,960 bytes, not written).
- Unit 2553 (`fn_7100df492c`): 0x88 bytes of statics of four other functions, two of them not written
  (`fn_7100dfd174`, `fn_7100de70a8`).
- Unit 2702 (`fn_7101100544`): the block holds statics of six unwritten functions and `CAIComponent::refl_GetClass`.
- CAIManager (`fn_7100daa2ac`): needs `fn_7100dab040` (not written), and two functions tu_map.py puts in the
  unit before, whose statics lie inside this one's block (a second boundary that looks off).
- Others looked at: unit 2296 (`fn_7100cdc910`) needs `fn_7100cdc2f0` (draft at 16.8%); unit 1468
  (`fn_71009b0f24`) needs `fn_71009b1e14` (47.2%); unit 1713 and unit 1537 need file-scope globals that today
  live in generated reflection sources or an initialiser written against `extern` addresses.
- Unit 2666 (lua_bind sound functions), tried in a scratch file only: with the seven drafts in address order and
  stand-ins for two statics of unwritten owners, 5 of 7 match (`PlayVibration`, `PlayEntityLoop`,
  `PlayEntityGUILoop`, `PlayEntitySoundContinueOnDead`, `CreateEntityPositionalSound`). Landing them needs
  `PlayEntitySound` (46.5%) and `PlayEntityGUISound` (94%) to match, `LaunchCutsceneFromPlaythrough` written, and
  two 8-byte globals of the unit initialiser (today lifted code) defined in the same file. Not done here.

**How far this goes.** Placeholder statics are not a way round it: an unused file-scope static is dropped, and by
how GlobalMerge works one kept with `used` is left out of the merge (not tried here); #637's scratch match
used an invented function to keep its stand-in. So a static can only be reproduced by writing the function that
owns it. About
40 drafts had this cause (notes that name a guard distance, merged statics or .bss layout; a regraded sample of
10 showed only those offsets differing in 8). 4 are matched here. About 19 of the rest are at 85% or more with
layout as the only difference; most of them wait on an unwritten or far-off sibling, or on file-scope globals in
generated code. The cheap case is a unit whose in-between statics belong to functions that are already matched or
are drafts with only this difference: about 30 minutes to an hour each, mostly spent finding the owners
(a scan of the original for every function that names an address in the block, including through base plus
offset). Expect a handful more such units, not dozens.

Reusable: to find a static's owner, scan every function of main for the addresses it names (adrp plus add,
plus load and store offsets from that register); `tools/data_map.py`'s `named_addresses` does the first part.

**Inferred names, range 1 batch 1: 25 functions of ten classes (#655, 2026-11-23).**

Before: the ten lowest-address qualifying classes of range 1 (`CActorComponent`, `CPlaythrough`, `CActorDef`, `CPlaythroughDef`, `CAbilityMultiLockon`, `CAbilityOpticCamouflage`, `CAbilitySpeedBooster`, `CAimComponent`, `CAttack`, `CBehaviorTreeAIComponent`) had 76 hand-written functions still named `fn_<addr>`, not counting those referenced from generated directories.

After: 25 of them carry inferred names (name_source `inferred`), recorded with their evidence in `data/names.csv` through `tools/rename.py`; 51 keep their placeholders. Code is unchanged apart from the names.

This is naming session 1 of 4, batch 1, following the PR #649 pilot.

**How the classes were chosen.** From the compiled objects of every `src/game/<Class>/` directory with a real class name: the lowest function address the directory defines is in range 1 (0x7100000000 to 0x710058a368), every function it defines is `O`, 4 to 40 are named `fn_<addr>`, and none is in `data/equivalence.csv`. As in #649, the generated-directory rule is applied per function: a placeholder that appears anywhere under a generated directory (mostly `src/lifted/`) is left alone and not counted above. Applied to whole classes, the rule leaves only 8 classes and 42 names in range 1, so this keeps the pilot's reading.

| Address | Name | Evidence in the code |
|---|---|---|
| `0x7100252240` | `CActorComponent_InitStatics` | Static initialiser of CActorComponent's unit (tools/tu_map.py unit 342 lists it as the unit's init): no arguments, only InitHeader/InitClass/InitVector/type-registration calls, registering the CollectionTypeMapper value_type classes and "base::global::CRntSmallDictionary<base::global::CStrId, CActorComponent*>". |
| `0x71002552a4` | `CActorDef_FindComponentByType` | Walks the component definitions at +0xa0 (count +0xa8) and returns the first whose type id (+0x10, set from the type by fn_7100253988) has the same hash (string data +0x30) as a CRntString built from `name`, else null. |
| `0x71002563dc` | `CActorDef_ReadComponents` | Reads a count from the file, then per component its name and type strings; unless +0x50 is set it creates each component definition (fn_7100253988) and appends it to the list at +0xa0, otherwise looks it up by name in that list; each reads its own data (fn_7100253af0) and the list is then sorted (fn_7100256810). |
| `0x71002ef66c` | `CPlaythrough_TruncateRecords` | On the record array it is given, destroys the 0x40-byte records past index n (each releasing its counted reference and freeing its vector of named reflected values) and sets the count to n; CPlaythrough's destructor (CPlaythrough_Dtor_l2ebc18.cpp) calls it as Truncate(0) on its records at +0xb0, and again through the array's inlined free. |
| `0x71002efa40` | `CPlaythrough_InitStatics` | Static initialiser of CPlaythrough's unit (tu_map unit 424 lists it as the init): no arguments, InitHeaderIds and type registrations for "CPlaythrough::SCheckpointData", "CPlaythrough::SCheckpointData::SValidationInfo", the TDictCheckpointDatas iterator value_types and "CPlaythrough::TDictCheckpointDatas", plus the "presaveddata/" and "playthroughs/" string statics. |
| `0x71002f2478` | `CPlaythroughDef_GetCheckpointTagsString` | Joins the string ids of the array at +0xa8 into one string separated by ","; its only caller is the CPlaythroughDef::SCheckpointDef "_strTags_GetterFunction" invoker (fn_71002f4f44), and the same array is what the "HasTag" invoker (fn_71002f500c) searches. |
| `0x71002f2d30` | `CPlaythroughDef_FindCheckpointDef` | Returns the first entry of the pointer array at +0x68 (count +0x70) whose string id at +0x10 equals the argument, or null; +0x68 is the holder built by CPlaythroughDef's constructor after sName (+0x58) and sLevelID (+0x60), +0x10 is SCheckpointDef's sCheckpointID, and the reflected "FindCheckpointDef" invoker (fn_71002f466c) runs the same loop. |
| `0x71002f6180` | `CPlaythroughDef_InitStatics` | The unit's static initialiser: no arguments, inits the header ids, calls the CPlaythroughDef and SCheckpointDef class getters (fn_71002effc4, fn_71002f07e0) and registers the CRntVector< std::unique_ptr<CPlaythroughDef::SCheckpointDef> > collection types by name. |
| `0x7100319958` | `CAbilityMultiLockon_UpdateFadingObjects` | Walking the array at +0x700 from the back, removes entries with no object or a time at or below zero (taking the object's item at +8 off the render manager), then lowers each remaining entry's time by 4*dt, clamped at zero, and sets it as the alpha of the object's model (+0x1b8) colour. |
| `0x710031c7b8` | `CAbilityMultiLockon_AddFadingObject` | When the object is non-null, appends {1.0, object} to the array at +0x700, whose time the update fn_7100319958 lowers and writes as the object's model alpha; CCharClassLockOnMissileMovement's fn_7100ab6bb8 hands its object at +0x858 to the "MultiLockon" ability through it. |
| `0x710031d5f0` | `CAbilityMultiLockon_InitStatics` | The unit's static initialiser: no arguments, registers the "CAbilityMultiLockon::SSubState" enum, calls the CAbilityMultiLockon class getter (fn_7100316638), sets up a tunable and builds the "MultiLockon", "LockOnMissile" and "lockonmissilemarker" ids. |
| `0x7100323f10` | `CAbilityOpticCamouflage_ConsumeEnergyAndDamageLife` | Consumes special energy (fn_7100a1feac) at the tunable's fSpecialEnergyConsumptionPerSecondStill/Moving (+0x24/+0x28) times dt; when the energy at +0x44 is empty it also takes life (fn_71011601b8 on fCurrentLife +0x54) at fDamagePerSecondStill/Moving (+0x30/+0x34), never below 1. It copies CTunableSpecialEnergyComponent's fTimeToRecoverAllEnergyOpticalCamuflage/NotMoving (+0x30/+0x34) into the energy component, plays a timeline event on running out and, on the player actor (fn_7100dec788), on coming back (flag +0x398), then calls fn_7100324060. |
| `0x7100324060` | `CAbilityOpticCamouflage_PulseModelColor` | Advances the phase at +0x394 by 10 or 20 per second (20 while fn_7100a1f84c holds for the special energy component), blends two colour constants by sin(phase)*0.5+0.5 (held flat when fn_7100301700 on the actor's +0x2e0 is above zero) and passes the colour to the model part found by hash 0x979ff4c6002c84dc on the actor's model (+0x280) through fn_71001bc10c. |
| `0x71003247cc` | `CAbilityOpticCamouflage_Destroy` | The complete destructor: sets the unit's vtable g_unk_7101a230a8, detaches the listener at +0x3a0 from the target of its weak handle (+0x18, fn_710083b0bc) and drops the handle, then runs CAbility's destructor fn_71002fa2bc. The layout ends at 0x3c0, the reflected size of CAbilityOpticCamouflage (base CAbility, 0x390). |
| `0x710032485c` | `CAbilityOpticCamouflage_DestroyAndDelete` | The deleting destructor: the same steps as fn_71003247cc (vtable g_unk_7101a230a8, listener at +0x3a0 detached), CAbility's destructor inlined (CAbility vtable, six value holders at +0xe8, member at +0x10, fn_7101043934), then operator delete. |
| `0x7100325290` | `CAbilityOpticCamouflage_InitStatics` | The unit's static initialiser (no arguments): InitHeaderIds, calls the class getter fn_7100320270, registers the CAbilityOpticCamouflage::ESelectionMode and CAbilityOpticCamouflage::ESelectionInput enums by those strings (InitEnum), calls the tunable getter fn_7100320a88 and registers the tunable g_unk_71726affc0 (InitTunable). |
| `0x710033bc80` | `CAbilitySpeedBooster_UpdateActivationTime` | Called each step from the ability update with dt: while fn_710033c174 passes, it adds dt to +0x398 when the playing CCharClassAllowSpeedBoosterTrack record allows it (allowed without one), and while +0x398 is still zero only if +0x394 is set; it sets +0x394 and fires timeline key g_unk_7101649008 when +0x398 is zero and +0x3a1 is set; otherwise it calls fn_710033c350; +0x3a1 is cleared every call. +0x398 is the value fn_710033f6fc compares with the tunable's fTimeToActivate (+0x2c). |
| `0x710033bf64` | `CAbilitySpeedBooster_UpdateModelTint` | While the ability state is 6, or +0x394 is set and +0x398 has reached the tunable's fTimeToShowPreparationFX (+0x24), it advances +0x390 by dt times 10 or 20 (chosen by the movement's speed), blends two colour pairs by sin(+0x390) and passes the colour to the CSamusModelUpdaterComponent tint call fn_710093adc0 on the owner actor's model updater (+0x228). |
| `0x710033f0c8` | `CAbilitySpeedBooster_Destroy` | Complete destructor: restores the unit's vtable g_unk_7101a23798, destroys the slot at +0x5a8 (fn_7100030a50), the three value holders at +0x458 and the member at +0x3a8, then runs CAbility's destructor fn_71002fa2bc. |
| `0x710033f194` | `CAbilitySpeedBooster_DestroyAndDelete` | Same member teardown as fn_710033f0c8, then CAbility's destructor inlined (CAbility vtable g_unk_7101a223f8, its six value holders, the member at +0x10, fn_7101043934) and frees the object with fn_7100083c00. |
| `0x710033f6fc` | `CAbilitySpeedBooster_TryActivate` | Unless the CAbility state (+0xb4, 7 deferring to +0x20) is 6, calls fn_71002fa070 (fn_71002f9460 with 1) when the owner actor is null or has no +0x220, or when +0x398 has reached the threshold: the list value at +0x5a8 if the list is non-empty, else the tunable's fTimeToActivate (+0x2c). |
| `0x71003448d4` | `CAimComponent_ForceAimPressed` | Adds the string id to the key list at +0x6e8 when the flag is set and removes it otherwise (fn_710002fd10 / fn_710002ffb4); this is the same body as the invoker fn_7100354274 that CAimComponent's reflection registers as "ForceAimPressed" with the same (bool, CStrId) arguments. |
| `0x7100362324` | `CAttack_GetPreset` | Returns fn_71003646b0 (the CCharClassAttack's tPresets entry at an index) for the CCharClassAttack at +0x20, using the owner's AI component iForcedAttackPreset (+0x1788) instead of the given index when its sForcedAttack (+0x1780) equals the attack's sName (+0x38); null without +0x20. |
| `0x71003627f8` | `CAttack_MakeIdWithAnimState` | Returns a string id built from the text of the attack's vf_0xb0 id followed by the sAnimState (+0x18) of the owner's playing CCharClassSetAnimStateTrack record (looked up with fn_710117b08c), or the empty id when +0x20 is null; CGoliathXSlamAttack's callers send its hash and CAIAttackComponent's fn_7101134648 passes it to vf_0x170. |
| `0x71003697f0` | `CBehaviorTreeAIComponent_SendCrazyEnd` | Runs once (sets +0x146b0): sends to the owner's +0x220 with mode 1 the id the owner's AI component returns from vf_0x1d0, or when that is empty the table id "crazyend", falling back to "relax" when that send fails; its callers invoke it while the owner is in a CCharClassCrazyTrack. |

Declined (placeholder kept):
- `0x71002ec894`: proposed CPlaythrough_ReadFromFile; dropped before review: a file reader whose body CPlaythroughDef's fn_71002f2a94 shares; nothing shows the object is a CPlaythrough
- `0x7100015250`: Generic keyed-array lookup (find-or-null) with an identical copy at fn_7100015508 and siblings across units; shared container code, not CActorComponent-specific.
- `0x7100251f78`: Clone family: one of several identical copies of the shrink-to-fit of fn_7100d86d30 (also fn_710104b27c, fn_71010c6b78, fn_71000df5ec); generic container code.
- `0x710104b27c`: Identical copy of the generic shrink-to-fit container code (fn_7100d86d30 family), called from CBlackboard's unit; not class-specific.
- `0x71010c6b78`: Identical copy of the generic shrink-to-fit container code (fn_7100d86d30 family), called from CComponent's unit; not class-specific.
- `0x71002ec674`: Generic erase-at of a keyed record dictionary reached only through the shared RemoveKey helper (fn_71002eeef8), one of a family with per-type siblings; the record type is not shown to be CPlaythrough's.
- `0x7100254fdc`: Multi-step load step (stream read via vf_0x30, name from context, vf_0x48, parts' vf_0x20, factory loads of the names); the virtual slot's role is not reflected, so a summary name would be a guess.
- `0x7100255158`: Several steps (releases factory resources by name, calls parts' unknown slot 0x30, conditionally destroys parts on +0x50) with no reflected slot name; also used as CCharClass's base reset; left unnamed to avoid guessing.
- `0x7100255334`: Finds a component definition by name id (+0x8), but its body is identical to fn_7100255368 and nothing distinguishes the two for disambiguation.
- `0x7100255368`: Identical body to fn_7100255334 (find component by name id at +0x8); no difference to disambiguate the two names.
- `0x7100256810`: libc++ std::__sort instantiation (an alias to the mangled std symbol) for a pointer list ordered by +0x18; library template code.
- `0x7100256e90`: libc++ std::__sort4 instantiation (alias to the mangled std symbol); library template code.
- `0x7100256ff0`: libc++ std::__insertion_sort_incomplete instantiation (alias to the mangled std symbol); library template code.
- `0x71002f2a94`: Generic read-reflected-object-from-file body shared per unit (CPlaythrough's fn_71002ec894 is the same with other callbacks); the self type is only a reflected object with a path at +0x8, not shown to be CPlaythroughDef.
- `0x71002f608c`: Shared string node-list destructor template (same body as fn_71007fd4c8/fn_7100932010 with other vtables and link offsets), not CPlaythroughDef-specific.
- `0x71007fd4c8`: Same shared string node-list destructor template, in the CCharClassFrozenAsPlatformComponent unit; not specific to CPlaythroughDef.
- `0x7100932010`: Same shared string node-list destructor template, in the CMeleeComponent unit; not specific to CPlaythroughDef.
- `0x710031965c`: Body acts on a slot's actor through callees whose roles are unestablished (fn_7100233910 sets an unnamed CActor flag, timeline component fn_7100a2bc3c); purpose cannot be stated without guessing.
- `0x7100319aec`: Generic growing-array element accessor (an inline template's out-of-line copy), not class-specific.
- `0x710031a13c`: Appends the actor's handle to +0x3c8 after timeline calls with unnamed ids, but its only caller calls it while releasing targets with an id argument; role unclear.
- `0x710031d33c`: Runs fn_710031965c (unnamed, unclear) on each slot, clears the fading objects and sets +0x728 to -1; no vtable or reflected evidence for a reset role, so a name would rest on the unclear slot step.
- `0x71003448ec`: Same add/remove toggle as ForceAimPressed but on the key list at +0x798, which no reflected name or string identifies.
- `0x710034e0b8`: Out-of-line destructor of the shared placeholder UnkSoundDesc type (declared as its member), not a CAimComponent function.
- `0x710034f8dc`: Predicate on an animation track class (fn_7100d03e08) and unnamed state/flag (+0x50, +0x360) with no engine vocabulary for what it tests.
- `0x7100351ed4`: Returns a position from collision objects named by an unnamed char-class id (+0x150) or an unnamed static id on the component's target (+0x5c8); purpose not plain without guessing.
- `0x71003546d8`: Message handler on an unknown message hash setting unnamed fields (+0x670/+0x674/+0x6a2); no vocabulary to name it.
- `0x7100318278`: Complete destructor of a small value-holder class whose identical clones live in the CAbilityShinespark and CAbilitySpeedBooster units; the class is unidentified.
- `0x710031dd08`: Deleting destructor of the same unidentified value-holder clone family (also in CAbilityShinespark/CAbilitySpeedBooster units).
- `0x710031e030`: libc++ std::__sort instantiation (alias) for an unidentified 0x30-byte entry type; library code, not class-specific.
- `0x710031eaa0`: libc++ std::__sort3 instantiation (alias) for an unidentified entry type; library code.
- `0x710031f110`: libc++ std::__sort4 instantiation (alias) for an unidentified entry type; library code.
- `0x710031f550`: libc++ std::__sort5 instantiation (alias) for an unidentified entry type; library code.
- `0x710031fad0`: libc++ std::__insertion_sort_3 instantiation (alias) for an unidentified entry type; library code.
- `0x710031fcd0`: libc++ std::__insertion_sort_incomplete instantiation (alias) for an unidentified entry type; library code.
- `0x7100323b60`: Same shape as CAbility's fn_71002fa078 (timeline id swap via unnamed vtable slots 0xd0/0xe0/0xe8, then fn_71002f9460); the roles of the slots and states 6/7 are not shown, so a name would guess.
- `0x7100324284`: Base step fn_71002fa298 then vtable slot 0xa0 with a comparison of the owner's +0xb8 against an unnamed global in state 6; purpose not plain.
- `0x7100325184`: Generic weak-handle assignment (AssignRef/GetWeakHandle), same body as fn_710082efe8/fn_71006f552c/fn_71006f5630 in other units; not class-specific.
- `0x71003283c4`: Complete destructor in the unidentified value-holder clone family (vtable in another ability unit).
- `0x7100332080`: Deleting destructor in the unidentified value-holder clone family (vtable in another ability unit).
- `0x710033f41c`: Complete destructor in the unidentified value-holder clone family (vtable in another ability unit).
- `0x710033f458`: Deleting destructor in the unidentified value-holder clone family (vtable in another ability unit).
- `0x71003624f4`: proposed CAttack_GetDistanceRange; dropped before review: returns two radius-adjusted values that a caller uses as a distance range; which char-class members they are is not shown
- `0x710033b7c4`: Override that, in state 6, resets two model tints, fires a timeline key, clears several tracks and then calls the unnamed base fn_71002f9de8; its role (and the extra actor argument) cannot be stated without guessing.
- `0x710033c2e4`: Predicate combining an unidentified owner +0x210 object, the state at +0x3b8 being 1 and not being in a CCharClassIgnoreSpeedBoosterTrack; what it decides is not plain.
- `0x710033cf48`: Override of the unnamed CAbility enter fn_71002f9f18 doing several things (tint reset, state request 2, animation sends, facing record, timeline keys); no single verb phrase without guessing.
- `0x710033d28c`: Runs a callback then calls the unnamed fn_710033cd50 under several unidentified movement/state conditions; purpose depends on what cd50 does.
- `0x710033e2c8`: Calls the unnamed fn_710033cd50 when an input vector points against a facing constant in boost modes 2/3; cd50's meaning is unknown so a name would guess.
- `0x7100362498`: Predicate on owner +0x220, an unnamed flag at +0x14 and not being in a CCharClassAttackTrack; CAttack has no reflected members to name the flag, so its meaning is unclear.
- `0x710036270c`: Returns the preset's vf_0x48(arg); that CAttackPreset virtual is unidentified.
- `0x7100369db8`: Builds an attack query (optionally with a target distance) and passes it through the unnamed fn_71010ffe3c / vf_0x468 / vf_0x470 or falls back to fn_7101105950; the settings at +0x146b8 and the result are unidentified.
- `0x7100255268`: proposed CActorDef_GetFlagForEditorMode; review: vague (the two bytes it picks between are unnamed flags read from a file, and nothing calls it). Reverted.

**Independent review.** A fresh subagent that had not seen the naming reasoning got the sources and 25 of the 26 proposed names, drawn with `random.seed(101)` (`0x71002f6180` was the one left out), and judged each against the code: 24 right, 1 vague, 0 wrong. The batch passed. The vague name (`0x7100255268`) was reverted. Six reasons the reviewer found imprecise or incomplete were corrected before committing: `0x710033bc80`, `0x71003627f8`, `0x7100323f10`, `0x710033bf64`, `0x710033f6fc` and `0x71002ef66c`.

**Cost.** The naming was done by four subagents of about 170k to 220k tokens each (774k in all) and one reviewer of 228k tokens, plus this session's share of setup and checks. That is about 40k subagent tokens per landed name. This environment does not show the bill, so there is no dollar figure; going by the pilot's ratio it is under a dollar a name.

**Notes for later.** `CPlaythroughDef_GetCheckpointTagsString`'s `self` is really an `SCheckpointDef`, since `CPlaythroughDef` is only 0x90 bytes; a layout batch could make it a member. Many declined functions are generic container code or libc++ `std::sort` pieces compiled into these units.

**Name 28 functions in eight classes of range 3 (#654, 2026-11-23).**

Before: these eight classes of the third address range (`0x710079f5c1` to `0x71009cf11c`) still had 58 functions named `fn_<addr>`: `CFloatingPropActingComponent`, `CFrozenAsFrostbiteComponent`, `CChozombieFXComponent`, `CScorpiusFXComponent`, `CActionSwitcherOnPullGrapplePointComponent`, `CLockOnMissileGun`, `CPlasmaBeamGun` and `CPowerBeamGun`.

After: 28 of them carry inferred names (name_source `inferred`), applied with `tools/rename.py` and recorded with their evidence in `data/names.csv`. The rest keep their placeholders, listed below with the reason. Only the names change; the code does not.

This is naming session 3 of 4, following the pilot in #649. **How the classes were chosen:** from the compiled objects of each `src/game/<Class>/` directory with a real class name, the classes whose lowest defined function is in range 3, every function defined there is `O`, 4 to 40 are `fn_<addr>`, none is in `data/equivalence.csv` and none is referenced from a generated directory. Fourteen classes qualify; this PR has the first eight by address, and the other six follow in a second PR.

| Address | Name | Evidence in the code |
|---|---|---|
| `0x71007e62f0` | `CFloatingPropActingComponent_Destroy` | the destructor: restores the vtable of the class's unit (g_unk_7101a73768), destroys the string at +0x60, drops the counted reference at +0x40, then the component base destructor fn_71010c4194 |
| `0x71007e6358` | `CFloatingPropActingComponent_DestroyAndDelete` | the deleting destructor: the body of the destructor fn_71007e62f0, then operator delete |
| `0x71007e63b8` | `CFloatingPropActingComponent_FindTargetAndPlay` | after the base step, keeps at +0x40 the weak handle of the object fn_71007e4924 finds for the owner, then starts the animation (fn_71007e64d0) |
| `0x71007e64d0` | `CFloatingPropActingComponent_PlayAnimation` | sends the target at +0x40 an animation request (CAnimationComponent's fn_7101176ea8) with a fixed id and a random start in [0, 1], then sets the flag at +0x9c |
| `0x71007f4170` | `CFrozenAsFrostbiteComponent_InitFromCharClass` | after the base step, caches the char class cast to CCharClassFrozenAsFrostbiteComponent (getter fn_71007f0258) and reserves one object slot per tBarelyIceInfo entry (+0xc8, count +0xd0) |
| `0x71007f4514` | `CFrozenAsFrostbiteComponent_PlaceBarelyIceObjects` | once there is one object per tBarelyIceInfo entry, sets each object's position and rotation from the transform of its entry's node in the actor's model |
| `0x71007f46e8` | `CFrozenAsFrostbiteComponent_UpdateFrostbiteLevel` | while the level is positive, counts down the after-hit delay (fAfterHitNoFrostbiteLevelResetTime) and then the reset time (fFrostbiteLevelResetTime), tinting by level and time; when it runs out adds sTimelineIdOnFrostbiteStop to the actor and zeroes the level; then the base update |
| `0x71007f4f64` | `CFrozenAsFrostbiteComponent_UpdateThawingTint` | when the char class has no tBarelyIceInfo entries, tints the actor by +0x44 over fThawingTime (+0x5c), then the base update fn_71007fa610 |
| `0x71007f5880` | `CFrozenAsFrostbiteComponent_HandleDamage` | takes a damage request: raises the frostbite level (playing sTimelineIdOnFrostbiteStart at level 1) and tints the actor, and at iRequiredFrostbiteLevel caps the damage to leave one point of life and sets state 2 |
| `0x71007f80b0` | `CFrozenAsFrostbiteComponent_InitStatics` | the unit's static initialiser (tools/tu_map.py, unit 1259): its header ids and the aSS id, the icemissile_frozenfx and ice_explosion_broken paths, the icesteam ids, two class getters and the tunable |
| `0x7100806f1c` | `CChozombieFXComponent_Destroy` | the destructor: the unit's vtable (g_unk_7101a74b88), the render object at +0x2d8 taken off the render manager, the file-path id at +0x48 released, then the component base destructor fn_71010c4194 |
| `0x7100806fc0` | `CChozombieFXComponent_DestroyAndDelete` | the deleting destructor: the same body as fn_7100806f1c, then operator delete |
| `0x710080706c` | `CChozombieFXComponent_CreateModel` | after the base step, caches the char class cast to CCharClassChozombieFXComponent (getter fn_71008054e4), copies its model path to +0x48 and, when there is none yet, creates the model at +0x2d8 and adds it to the render manager |
| `0x710080f184` | `CScorpiusFXComponent_Destroy` | the destructor: the unit's vtable (g_unk_7101a74e88), every gas effect handed back to the model manager, then the component base destructor fn_71010c4194 |
| `0x710080f284` | `CScorpiusFXComponent_DestroyAndDelete` | the deleting destructor: fn_710080f184, then operator delete (fn_7100083c00) |
| `0x710080f4c8` | `CScorpiusFXComponent_CreateGasEffects` | creates 50 effects from "actors/characters/scorpius/fx/scorpiuspoisonousgas.bcptl", puts each on render layer 0 switched off, and appends it to the array at +0x60 |
| `0x710080f624` | `CScorpiusFXComponent_ReleaseGasEffects` | hands every effect of the array at +0x60 back to the model manager and empties the array |
| `0x7100825f80` | `CActionSwitcherOnPullGrapplePointComponent_LoadFromBlackboard` | after the base load, finds the component's section in the given blackboard and reads the bool under the id the component's table maps the "Used" property to; when that read fails, calls fn_710082cee4(true) and fn_710082cf08(false) |
| `0x71008261e0` | `CActionSwitcherOnPullGrapplePointComponent_CanGrapple` | true when the base test passes, the flag at +0x98 is clear, the message comes from the char class's sGrappleCollider (+0x78) and its value at +0x20 is at least fGrappleMinAlignmentX (+0xa0) in size |
| `0x71008262c4` | `CActionSwitcherOnPullGrapplePointComponent_PlayGrappleAttachAction` | after the base step, sends the owner's animation component (+0x220) the char class's sActionOnGrappleAttach (+0x80) unless it is the empty id |
| `0x71008263e4` | `CActionSwitcherOnPullGrapplePointComponent_PlayPullOrDetachAction` | after the base step, sends the owner's animation component sActionOnPull (+0xa0) when the flag argument is set (then marks +0x98 and calls slot 0x1a8 with the game blackboard), else the char class's sActionOnGrappleDetach (+0x98) |
| `0x710084cb58` | `CLockOnMissileGun_Destroy` | the destructor: the unit's vtable (g_unk_7101a784a8), drops the counted references at +0x1924 (count +0x1920), then the base destructor fn_710084e8fc |
| `0x710084cbec` | `CLockOnMissileGun_DestroyAndDelete` | the deleting destructor: the same body as fn_710084cb58, then operator delete |
| `0x71008519d8` | `CPlasmaBeamGun_PreloadEffects` | once (flag +0x1870), preloads the plasma beam's explosion and minor_explosion effects and the explosion_game model, then fn_71008548bc |
| `0x7100851f18` | `CPlasmaBeamGun_ReleaseEffects` | when preloaded (flag +0x1870), releases the same two plasma beam effects and the model, then fn_7100854db8 |
| `0x7100853720` | `CPowerBeamGun_FireShot` | when there is an owner and slot 0x48 allows it, takes the shot's position and direction (fn_710034f54c with the id a CSamusAnimationComponent holds at +0x530, else 0), passes them to fn_71008538e8, plays the shot sound through g_unk_71726af0b0 (kind 4 when the shot's flag at +4 is set, else 3) and returns true |
| `0x71008548bc` | `CPowerBeamGun_PreloadEffects` | after the base step, once (flag +0x1870), registers the power beam's nine effects and models (explosion, chargebeam, powerbeam_waves...) with the model manager's effect cache |
| `0x7100854db8` | `CPowerBeamGun_ReleaseEffects` | after the base step, when preloaded (flag +0x1870), releases five of the power beam's paths (four effects and the diffusion_explosion_game model) |

Declined (placeholder kept):
- `0x71007f4378`: several unrelated steps; any one name would be vague.
- `0x71007f4860`: repeats the level reset after a base step that takes a state whose role is not shown.
- `0x71007f5b7c`: a forwarder to virtual slot 0x200.
- `0x71007f5d24`: breaks into state 3, whose meaning is not shown.
- `0x71007f6100`, `0x71007f6750`, `0x71007f68b0`, `0x71007f6b90`, `0x71007f71e0`, `0x71007f7340`, `0x71007f7620`, `0x71007f7c70`, `0x71007f7dd0`: libc++ `std::sort` helpers spelled as asm labels, which `rename.py` cannot rename.
- `0x710080f710`: the gas release plus the base step `fn_71010c422c`; a separate name needs that step's role.
- `0x7100826090`: a pull-state handler sending `sActionOnPull`; telling it apart from its siblings needs the base states' roles.
- `0x710082bec4`: lives in `CPlatformTrapGrapplePointComponent`'s unit and sends a fixed hash.
- `0x710084d400`: tests a virtual's value against 3; its purpose is not shown.
- `0x71008523c4`, `0x7100852698`, `0x7100851bc0`, `0x7100851d6c`: the effect pool's template code copied into the unit; a `CPlasmaBeamGun` name would mislabel them.
- `0x710085477c`, `0x710085478c`: forwarders to slot 0x158.
- `0x71007e662c` and `0x71007e664c`, named `..._ResetTargetValue` and `..._UpdateTargetValue` at first. Review 1: vague, since the key they use is the unit's "WaterMovement" id. Reverted; `..._ResetWaterMovement` and `..._UpdateWaterMovement` are candidates for a later pass.
- `0x7100826634`, named `..._PlayPullStateAction` at first. Review 1: vague, because it does not tell it apart from `0x7100826090`. Reverted.
- `0x710084ccd0`, named `CLockOnMissileGun_UpdateLockOn` at first. Review 1: **wrong**, because nothing shows lock-on, and the flag at +0x199c is set on the fire path (`fn_710084d468`). Reverted.
- `0x7100853674`, named `CPowerBeamGun_ApplyDiffusionBeam` at first. Review 1: vague, because the name covers only the conditional part of the body. Reverted.
- `0x71007f4278`, named `..._ResetFrostbiteLevel` at first. Review 2: vague, because `0x71007f4860` and `UpdateFrostbiteLevel`'s tail do the same reset. Reverted.
- `0x71008073c0`, named `..._ReleaseTrails` at first. Review 2: vague, because nothing in the code says "trail". Reverted.

**Independent review.** Two fresh subagents that had not seen my reasoning each got the sources and 25 names drawn at random, and judged each name right, vague or wrong.
- Round 1, seed 31, 25 of 35 names: 21 right, 3 vague, 1 wrong. The batch failed. I reverted the wrong name, the three vague ones and an unsampled sibling with the same problem, and corrected seven reasons (tint and timeline wording, the "aSS" id, models versus effects, "targets").
- Round 2, seed 47, 25 of the remaining 30: 23 right, 2 vague, 0 wrong. I reverted both vague names and corrected two reasons (`FireShot`'s "charged" and origin wording, and the blackboard id that `LoadFromBlackboard` reads).

**Cost.** For this session so far: 74k output tokens, 420k cache writes and 37.9M cache reads. That includes one-time setup (toolchain, libc++ headers, class selection) and drafting the second batch. The two reviewers used 57k output tokens, 254k cache writes and 13.9M cache reads between them. Per landed name that comes to about 4.7k output tokens and 1.85M cache reads.

**Findings.**
- `CPlasmaBeamGun_PreloadEffects` sets the flag at +0x1870 and then calls `CPowerBeamGun_PreloadEffects`, which tests the same flag. So a plasma gun never preloads the power beam's own effects. The function matches, so this is probably the original's behaviour.
- `CChozombieFXComponent_CreateModel` overrides the same virtual as `CFrozenAsFrostbiteComponent_InitFromCharClass`. A later pass may want one name for that slot.

**Run-lock tests take the holder's pid from the child (#652, 2026-11-23).**

Before: on the owner's Windows machine, two tests added by #646 failed, `test_second_process_waits_then_runs` and `test_timeout_message` in `tools/tests/test_runlock.py`. Each compared the lock holder's pid in the waiting or timeout message with `Popen.pid` of the process the test launched. Under a Windows venv, `python.exe` is a launcher that starts the real interpreter as a second process, so the pid holding the lock was never `Popen.pid`.

After: the holder process prints its own `os.getpid()` with the "held" line, `hold()` returns that pid beside the process, and both tests compare against it. The tests pass on Linux as before and no longer depend on how the interpreter is launched.

How: tests only. `tools/dread/runlock.py` is unchanged.

**Inferred names pilot: CMapAcquisitionComponent and CTrainUsableComponent (#649, 2026-11-23).**

Before: every hand-written function of `CMapAcquisitionComponent` and `CTrainUsableComponent` was named `fn_<addr>`.

After: 16 of them carry inferred names (name_source `inferred`), recorded with their evidence in `data/names.csv` through `tools/rename.py`; 6 keep their placeholders. Code is unchanged apart from the names.

This is a pilot of the inferred-names tier (owner, 2026-11-23) on two classes, to measure cost and quality. Do not merge without review.

**How the classes were chosen.** From the compiled objects of every `src/game/<Class>/` directory with a real class name: every function defined there is `O`, 8 to 25 are named `fn_<addr>`, none is in `data/equivalence.csv`, and `tools/fakematch.py` reports no form in the directory (so nothing overlaps the steering-form removal running in parallel). Only two directories also had no function referenced from a generated directory, `CAIAction` and `CAutsniperSpawnPointComponent`, and both hold clone families of one body copied across other classes' units, which a class name would mislabel. So I applied the generated-directory rule per function instead: these two classes have 15 and 11 unnamed functions, and the four referenced from `src/lifted/` (`0x7100a84d78`, `0x7100a84fb4`, `0x7100a86138`, `0x7100a9948c`) were left alone. Both are usable components whose char classes' reflected fields (`sUse*Action`, `eDirection`, `sStartLevelMusicID`) give the engine's own vocabulary.

| Address | Name | Evidence in the code |
|---|---|---|
| `0x7100a88650` | `CMapAcquisitionComponent_InitStatics` | the unit's static initialiser: the "MAP" id, the "Used" and "Acquired" properties, the class getter, the unit's type registration |
| `0x7100a854fc` | `CMapAcquisitionComponent_InitStates` | the usable component's state setup, then the component's four states added to its machine with their callbacks, then the registry map under the owner's name |
| `0x7100a8593c` | `CMapAcquisitionComponent_LoadFromBlackboard` | after the base load, reads the acquired flag (+0x539) from the component's blackboard section: "Acquired", or else "Used"'s entry in its id table |
| `0x7100a85b98` | `CMapAcquisitionComponent_GetUseInitAction` | char class +0x1c8 `sUseInitMRUsedAction` when acquired, else +0x100 `sUseInitAction` |
| `0x7100a85bb4` | `CMapAcquisitionComponent_GetUseAction` | +0x1d0 `sUseMRUsedAction` when acquired, else +0x110 `sUseAction` |
| `0x7100a85bd0` | `CMapAcquisitionComponent_GetUsableInitAction` | +0x1e8 `sUsableInitMRUsedAction` when acquired, else +0x108 `sUsableInitAction` |
| `0x7100a85bec` | `CMapAcquisitionComponent_GetUseEndAction` | +0x130 `sUseEndAction` or +0x1e0 `sUseEndUseAfterDownLoadMapAction`, by the flag at +0x7b9 |
| `0x7100a86d00` | `CMapAcquisitionComponent_AskSaveQuestion` | shows the "#GUI_SAVESTATION_QUESTION" pop-up with the accept and back texts and two callbacks |
| `0x7100a85ae0` | `CMapAcquisitionComponent_GetCurrentScenarioSectionId` | the current scenario's blackboard section id or the empty id; an inlined copy of the game manager's `fn_7100de9c30` |
| `0x7100a99878` | `CTrainUsableComponent_GetUsableAction` | `sUsableLeftAction` or `sUsableRightAction` by `eDirection` (+0x548) |
| `0x7100a998e8` | `CTrainUsableComponent_GetUsableLevelChangeAction` | `sUsableLevelChangeLeftAction` or `...RightAction` by `eDirection` |
| `0x7100a99958` | `CTrainUsableComponent_GetUseInitAction` | `sUseInitLeftAction` or `sUseInitRightAction` by `eDirection` |
| `0x7100a999c8` | `CTrainUsableComponent_GetUseAction` | `sUseLeftAction` or `sUseRightAction` by `eDirection` |
| `0x7100a99a38` | `CTrainUsableComponent_GetUseLevelChangeAction` | `sUseRightLevelChangeAction` or `sUseLeftLevelChangeAction` by `eDirection` |
| `0x7100a99aa8` | `CTrainUsableComponent_GetUseEndAction` | `sUseRightEndAction` or `sUseLeftEndAction` by `eDirection` |
| `0x7100a9a600` | `CTrainUsableComponent_InitStatics` | the unit's static initialiser: the "CTrainUsableComponent" and "initopen" ids, the `ETrainDirection` enum, the class getter, the unit's type registration |

Every char-class offset was checked against `tools/gen_fields.py` by the reviewers too. The train class is reached through a cast check against `CCharClassTrainUsableComponent`'s getter; the map acquisition's char class at +0x7f8 is not cast-checked, but three other offsets the unit reads there (`sStartLevelMusicID`, `fPostponeFadeInTime`, `fFadeInTime`) fit `CCharClassMapAcquisitionComponent`. Finding: for direction 0, the last two train getters return the Right action while the other four return the Left one; the names make no left/right claim.

Declined (placeholder kept):
- `0x7100a876fc`: counts time and waits on the level music or a tunable wait, then runs steps not yet understood (a Lua-side call, two timeline ids, its own slot 0x2b8).
- `0x7100a86c40`: keeps a handle to the given target, then either asks the save question or runs one of two virtual steps; "start use" would be a guess.
- `0x7100a9a1f8`: marks the usable used, hands the game manager the scenario name with the "[MANTAIN]" tag, then the base step; what that call means is not shown.
- `0x7100a8756c`, named `..._FadeInAndStartLevelMusic` at first; review: wrong, since the music starts only in "MAINMENU" mode. Reverted.
- `0x7100a99e70`, named `..._ShowDialogAndStartTravel` at first; review: vague and its reason wrong (the base step never hides anything, and the final call is a scenario-load request, not "travel"). Reverted.
- `0x7100a99ba4`, named `CTrainUsableComponent_Use`; second review: vague, and its reason claimed a "train animation" where the id tested is the unit's "initopen" id. Reverted.

**Independent review.** Two fresh subagents that had not seen my reasoning got the sources and every name (all of them, being fewer than 20), and judged each right, vague or wrong.
- Round 1, 19 names: 16 right, 2 vague, 1 wrong. The batch failed. I reverted the wrong name and one vague name, and corrected one reason.
- Round 2, 17 names: 16 right, 1 vague, 0 wrong. I reverted the vague name and corrected two reasons that said "registers the class type" where the code shows a getter call and a type registration.

**Cost.** This session, including both reviews: about 72k output tokens, 457k cache writes and 30.4M cache reads, at $10.58 in all. That is about 33k fresh tokens and 1.9M cache reads per landed name, or about $0.66 a name. The two reviewers used 197k and 189k tokens. A good part of the cost was one-time setup (toolchain, libc++ headers, class selection), so a second batch should cost less per name.

**Notes for later.** `CTrainUsableComponent_Travel_la99e70.cpp` calls +0x550 `scenario`, but reflection names +0x550/+0x558/+0x560 `sLevelName`, `sScenarioName` and `sTargetSpawnPoint`; that belongs to a layout batch. Two files keep address names (`fn_7100a8756c.cpp`, `fn_7100a9a600.cpp`), and the second now defines a named function; renaming files was left out so the objects compare by path.

**Add tools/objsame.py: does a source still compile to the same object (#647, 2026-11-23).**

Adds `tools/objsame.py`, a tracked version of the throwaway comparison that #632, #635, #639 and #643 each wrote for themselves: does a hand-written source still compile to the same object? It needs no game data, so it runs on any clone with the project compiler.

- **`save --tag T [FILES | @LIST | --all | --base REF]`** compiles each selected source with Clang 9.0.1 and `tools/buildcfg.py`'s flags and records, per object: every allocated section's bytes (by hash, with size, type, flags and alignment), its relocations (offset, type, addend, target symbol, or the section for a section-relative one) and the defined symbols. A header in the selection expands to its hand-written includers (`baseline.py`'s selection). `--base REF` selects the files that differ from REF (untracked included) and the includers of changed headers, and compiles them **as they are at REF** in a temporary detached worktree, so the snapshot can be taken after the edit.
- **`compare --tag T [--modulo-names]`** rebuilds and prints `UNCHANGED` or `CHANGED` per file with what differs, exit 1 on any change. A file that does not compile on either side is `CHANGED`. `--modulo-names` cuts every symbol name, relocation target and per-function section name to its qualified name without parameter lists (`a::f(UnkX*) const` -> `a::f`, `f(UnkX)::s` -> `f::s`): the acceptance test for renaming a type. A change where only names differ (a function renamed) is still `CHANGED`, with "names only" as its first line.
- Every compile runs from the tree's root with repository paths made relative, so anything the code embeds from a file name is the same in a REF worktree as in the checkout (Clang 9 has no `-fmacro-prefix-map`). Objects and records live under `build/objsame/<tag>/` (`base/` and `now/`), apart from `check.py`'s cache. Standard library only (its own ELF reader); parallel (`-j`).

Checked here: 19 unit tests in `tools/tests/test_objsame.py` (tiny made-up sources: a comment edit is unchanged, a constant edit changes bytes, a type rename is "names only" exactly and unchanged modulo names, a broken source is changed; the compiled ones skip without the compiler). On 20 random hand-written sources: a comment appended to each, `UNCHANGED` 20/20; a file-local type renamed in one, `CHANGED` (names only) exactly and `UNCHANGED` modulo names; a `+ 1` added there, `CHANGED` modulo names. The same rename through `save --base HEAD` gave the same results; a comment in a header with 4 includers, unchanged through the worktree. `--all` (7,363 hand-written sources) saved and compared modulo names with 0 changed, about 2 minutes each on 4 cores. A record of an object from `check.py --compile-only` equals objsame's own for the same source.

Reusable: for a rename, `save --tag x --base origin/main` then `compare --tag x --modulo-names`; renaming a function itself shows as "names only", which is the evidence that nothing but the name moved.

**Steering forms out of matched functions: header members and their users (#650, 2026-11-23).**

Before: 578 byte-matching hand-written functions were kept out of the headline figure by a steering form, most of them by an offset cast (`*(T*)((char*)p + 0x18)`) or an empty asm barrier.

After: this pull request and its sibling (claude/steering-forms-2, the files that include none of the headers changed here) take out 2 barriers and 193 offset casts in 150 files without changing a single compiled object. Together the two take offset-cast hits from 843 to 473 and barriers from 310 to 302.

How: every edit was accepted only when `tools/objsame.py compare` (draft PR #647, run from outside the tree, not committed) printed UNCHANGED in exact mode, for the edited file and for every hand-written includer of an edited header. The final check of this branch compiled the 1,636 sources that differ from `origin/main` or include a changed header: 0 changed. No game data was used or needed.

- **Barriers.** Each barrier in a `.cpp` without `NON_MATCHING` was taken out alone and the file recompiled (the same test as `fakematch.py --unneeded-barriers`, compared on the whole object instead of against the dump). 8 of 310 changed nothing and are gone (2 in this PR, 6 in the sibling); 280 still change the code; the rest sit in headers, macros or `NON_MATCHING` files.
- **Offset casts.** A read or write through a byte pointer plus a constant now uses the struct's member at that offset: an existing member, or a `field_0x..` placeholder split out of the padding (sizes, other offsets and static_asserts unchanged). Headers that gained members: `UnkActor`, `UnkGameManager` (and `UnkGameManagerSub_0x1af8`), `UnkGuiDisplayObject`, `UnkGuiRoot`, `UnkModel`, `UnkSceneObject`, `UnkSwitchObject`, `UnkManager_71726af468`, `UnkBossAIComponent`, `UnkChargeComponent`, `UnkToggle`, `UnkFxObject_ovb0041`, `UnkGraphicsState`, `UnkMinimapStatics`, `UnkSubArea`, `UnkMedia324`, `UnkUnit36_Nfp`. Two structs that were defined in one `.cpp` and forward-declared in a header (`UnkGroupIds`, `UnkGlobal2`) moved into their headers.
- **String ids.** `UnkStringData` reads use its own members: the key at 0x30 as `Key()`, the string at 0x10 as `String()` or `text`, the hash words as `hash`, the read count as `reads`, and the empty-string test as `&g_unk_7101d47108->empty`.

What stays, and why (reusable):
- A typed member often changes the code where the byte pointer was there to drop type-based alias information; the source comment usually says so, and objsame confirms it. Those stay as they are, as do the comparisons written as integers on purpose (`CGameBlackboard`).
- Offsets whose users read different types (UnkActor +0x1c0, +0x1f0, +0x200, +0x278; UnkGameManager +0x29a0) stay until the member's real type is known.
- Bases of a generic type (`UnkReflObject`, `UnkRefCounted`, `UnkTunable` globals, `CType`) would need a new type per user, and raw `char*`/`void*` bases (`UnkReflMoveCtor.cpp`, `UnkUnit245`) a whole new struct: out of scope here.
- Files with `NON_MATCHING`, `src/game/UnkTU180/`, the `CShipRechargeComponent` sources, generated directories and `include/base/reflection/` were left alone. No function in `data/equivalence.csv` was touched.
- `src/game/CCharClassChozoWarriorXAIComponent/fn_710048da20.cpp` keeps its 6 hits: its local `UnkNode` would become a further different definition of that name (struct_check).

**Steering forms out of matched functions: files with local structs only (#651, 2026-11-23).**

Before: 578 byte-matching hand-written functions were kept out of the headline figure by a steering form, most of them by an offset cast (`*(T*)((char*)p + 0x18)`) or an empty asm barrier.

After: this pull request takes out 6 barriers and 177 offset casts in 124 files, none of which includes a header that changes; its sibling (claude/steering-forms-1) holds the header changes and their users. Each PR stands alone and changes no compiled object. Together the two take offset-cast hits from 843 to 473 and barriers from 310 to 302.

How: every edit was accepted only when `tools/objsame.py compare` (draft PR #647, run from outside the tree, not committed) printed UNCHANGED in exact mode, for the edited file and for every hand-written includer of an edited header. The final check of this branch compiled the 166 sources that differ from `origin/main` or include a changed one: 0 changed. No game data was used or needed.

- **Barriers.** Each barrier in a `.cpp` without `NON_MATCHING` was taken out alone and the file recompiled (the same test as `fakematch.py --unneeded-barriers`, compared on the whole object instead of against the dump). 8 of 310 changed nothing and are gone (6 in this PR, 2 in the sibling); 280 still change the code; the rest sit in headers, macros or `NON_MATCHING` files.
- **Offset casts.** A read or write through a byte pointer plus a constant now uses the struct's member at that offset: an existing member, or a `field_0x..` placeholder split out of the padding (sizes, other offsets and static_asserts unchanged). Here every new member is in a struct local to its `.cpp`; the header changes are all in the sibling PR.
- **String ids.** `UnkStringData` reads use its own members: the key at 0x30 as `Key()`, the string at 0x10 as `String()` or `text`, the hash words as `hash`, the read count as `reads`, and the empty-string test as `&g_unk_7101d47108->empty`.

What stays, and why (reusable):
- A typed member often changes the code where the byte pointer was there to drop type-based alias information; the source comment usually says so, and objsame confirms it. Those stay as they are, as do the comparisons written as integers on purpose (`CGameBlackboard`).
- Offsets whose users read different types (UnkActor +0x1c0, +0x1f0, +0x200, +0x278; UnkGameManager +0x29a0) stay until the member's real type is known.
- Bases of a generic type (`UnkReflObject`, `UnkRefCounted`, `UnkTunable` globals, `CType`) would need a new type per user, and raw `char*`/`void*` bases (`UnkReflMoveCtor.cpp`, `UnkUnit245`) a whole new struct: out of scope here.
- Files with `NON_MATCHING`, `src/game/UnkTU180/`, the `CShipRechargeComponent` sources, generated directories and `include/base/reflection/` were left alone. No function in `data/equivalence.csv` was touched.

**drafts.py absorb; progress.py --quality shows failed and stale family reads (#645, 2026-11-23).**

Before: when a draft's function matched only once it sat in its unit's file with the unit's other functions (#644, function-local statics), there was no command to retire the draft; the worker deleted the draft file and its `drafts/INDEX.csv` row by hand. And `tools/progress.py --quality` listed a generated family whose latest read failed under "clean, not yet read", and kept counting a passing read after its generator had changed.

After: `tools/drafts.py absorb DRAFT.cpp [...] --into src/FILE.cpp [--write]` checks that the target defines each draft's function and then removes the draft and its row; `--quality` shows failed reads and passes with a changed generator as rows of their own, and neither counts.

**A. `drafts.py absorb`.** Text only: it compiles and grades nothing, so it needs no dump and no `--version`; the byte check stays with `tools/check.py` and CI. A draft goes only when the target, a source under `src/`, defines its function by its placeholder `fn_<addr>` or by its name in `data/functions/` (a qualified name is looked for with its class, so another class's function of the same name does not count; a declaration does not count). Without `--write` it only prints what it would do; with it, the draft file, its row and a folder left empty go. A draft whose function the target does not define is named and left alone, and the command exits 1.

**B. `progress.py --quality`.**
- A family whose latest row in `data/family_reads.csv` is `fail` now has its own row, "Generated, read and failed: `<family>` (date, a sample of N)", and its functions leave "clean, not yet read". Today that is `reflection` (2026-11-23, 20 sampled).
- A `pass` counts only while no commit after the row's `generator_commit` has touched the family's generator. The generator is found from the generated directory the family names (`GENERATORS`: `reflection` to `gen_reflection.py`, `reflection_types` to `gen_types.py`, `reflection_statics` to `gen_statics.py` and `gen_lift.py`, `clones`, `tables`, `lifted` to theirs), by the family name or the `src/<dir>/` of its scope. Otherwise its functions show as "read and passed, generator changed since" (with the commit count), or "generator not checked" when this clone cannot tell (commit not in the clone, no generator known), and are not counted in the headline.
- The names line under HANDOFF's table gains the failed and not-counted figures, so the generated shares still add up.

Every other figure is unchanged: on a made-up cache, origin/main's `progress.py` and this branch's print the same thing when no family has failed or gone stale, and with today's `data/family_reads.csv` the only differences are the reflection "not yet read" row and the new "read and failed" row. The real `--quality` run needs check.py's cache, which this session does not have.

**check.py: one run at a time per cache directory (#646, 2026-11-23).**

Before: two `tools/check.py` runs that share `build/check/<version>/` (two worktrees whose `build/` is one junction) wrote the same cache files at once. On 2026-11-23 one died with `PermissionError` in `write_json` (the `os.replace` of a `.tmp` onto a `.diff.json` the other run had open), and `verify.py`, or any script around it, read the half-printed output as a result.

After: one run at a time per cache directory. A second run waits and says who it is waiting for, gives up with a clear message after a limit, and a dead holder's lock is taken over.

- **New `tools/dread/runlock.py`** (standard library, Windows and Linux): `check.py` creates `build/check/<version>/check.lock` with `O_EXCL` for the whole run, holding its pid, host, worktree path, command and start time, and deletes it at the end (also on an exception or Ctrl+C).
- **Waiting:** a second run prints one line every 30 seconds (`lock: build/check/2.1.0 is in use by check.py, pid 1234, worktree C:\...\dread-decomp-topic, since 14:02:11 (6 min ago); waiting, up to 30 min in all (--wait)`) and after `--wait` minutes (default 30; `--wait 0` gives up at once) exits with status 3 and the same holder in the message.
- **Stale locks:** a lock whose process is not running, or whose pid now belongs to a process that started after the lock was taken (Windows reuses pids fast, for example after a cancelled CI job), is taken over with a `lock: taking over ...` note. A takeover marker makes sure only one waiter deletes it. A lock from another host is never judged stale; an unreadable lock file older than 10 seconds is treated as a crash leftover.
- **`verify.py`** holds the same lock for its whole run, so nothing from another checkout runs between its steps; it exports the lock's token in `DREAD_RUN_LOCK`, so the `check.py` it starts runs under it instead of waiting. It also says `FAIL check.py --update: check.py stopped before its summary` when `check.py` ends with a traceback or gives up on the lock, instead of counting the fragment as lost functions.
- **Retried replace:** `write_json` retries `os.replace` on `PermissionError` with a growing delay (about 5 seconds), and if it still fails, leaves that cache file as it was with a note rather than killing the run (every cache file is checked against its inputs before use).

Not changed: other tools that call `check.build()` directly (trymatch, objdiff_gen, port_addresses) still don't take the lock, but they get the retried replace. No new CI step.

Tests: `tools/tests/test_runlock.py` (two real processes contending, the wait lines, the timeout message, `--wait 0`, takeover of a dead pid and of a reused pid, another host's lock left alone, an unreadable lock, the inherited lock, release only of one's own lock, the retried and the given-up replace) and three cases in `test_verify.py` (a crashed check.py, giving up on another run's lock, the lock held while check.py runs). Locally: the whole suite shows the same results as `origin/main` here (the 45 import errors are this environment's missing lz4/capstone/pyelftools), `policy_check.py` and `gen_commands.py --check` pass. `check.py --compile-only` was driven end to end with the compile stubbed (wait, `--wait 0` exit 3, takeover after `kill -9`); the real compile is left to the hosted build job, and the self-hosted check exercises the lock on Windows.

**Name the reflection helpers' attribute keys, attribute insert and CType's name (#643, 2026-11-23).**

Real names for placeholders the shared reflection headers pass to every generated reflection source, where the binary's own evidence names the thing; the rest keep their placeholders and are listed below with what was looked at.

Inventory: 224 placeholder tokens in `include/base/reflection/*.h` (excluding the generated `UnkClassGetters.h`); those in `CClass.h` reach all 2,130 generated reflection sources, those in `ReflectedAttributes.h`/`ReflectedFields.h` 1,513.

| Placeholder | New name | Evidence | Generated sources reached |
|---|---|---|---|
| 61 attribute-key getters `fn_7100005070` ... `fn_71010434d0` (inline aliases `attr::X()` in `ReflectedFields.h`) | `base::reflection::attr::<Key>` (e.g. `attr::Description`, `attr::TrackGroup`), declared in `ReflectedAttributes.h`; the 61 aliases are gone | each key is built from its own name string ("Description", "TrackGroup", ...); recorded with `rename.py --record-only` | 1,513 |
| `fn_71000934b8` (the insert every attribute registration goes through) | `SetAttribute` | inferred, through `rename.py --reason`: adds a value under a key or replaces the one there; a new key only when the attribute registry allows it for the element's target | 1,513 |
| `CType::m_name` | `CType::sName` | the binary's reflection of `base::reflection::CType` registers `sName` (a `CStrId`) at +0x8 | 2,130 |

`tools/gen_reflection.py` now takes the key names from `refl_attrs.ATTRIBUTE_NAMES` (no longer from the aliases) and keeps a plain key's address-named declaration until its calls are written by name. Regenerating changes no generated file.

Kept as placeholders:
- `CClass+0xe8` / `+0x110` (`UnkReflArray`): the layout is `base::global::CRntSmallDictionary`'s, and the binary instantiates `CRntSmallDictionary<CName, CVariable>` and `<CStrId, CFunction>` (the field dictionary is keyed by the name's hash, a `CName`, not a `CStrId` as the pilot's lead had it). Retyping is a layout change across about ten hand-written files (`data` -> `values`) and the generator; left for a layout batch. `+0xb8` has no evidence of its value type.
- `UnkReflAttrs` (0x38 bytes): starts with a `CRntSmallDictionary<CStrId, CTypedValue>` (string in the binary) but adds a default type and the target; the wrapper's own name is not in the binary. `UnkReflValue` (0x18 bytes, the dictionary's values) is likely `base::reflection::CTypedValue`, but it is used in 413 files and its reflected size is not recorded; follow-up. `UnkReflValueRef` (type, pointer; 0x10) is not `CTypedValue`: no name found.
- `UnkReflAttrKey` and its `field_0x10/0x14`, `UnkReflObject::vf_0x0` (the tree already spells slot 0 both `vf_0x0` and `GetClass`), `UnkReflClassTraits`, `UnkFnSet`, `m_fn_0x28..0x70`, `fn_0x70`/`fn_0xe0`: roles only (the same roles `ClassDescription` already names); no string, RTTI, reflection field or MEDS name.
- The two typed keys `fn_710000bf80` ("Persistence") and `fn_71000923a0` ("EditorModeDataFlow"): `attr::Persistence()`/`attr::EditorModeDataFlow()` already name the (key, enum type) pair, so the getter cannot take the same name.
- Type getters `fn_7100005178` etc. in `UnkReflTypeOf`: already named in the function list (`refl_GetType<T>`, i.e. `PrimitiveType<T>::Get`); spelling them so touches about 500 hand-written and generated uses, a mechanical follow-up rather than a naming question.

Verification: every source that sees `base/reflection/CClass.h` (5,363) compiled to the same object before and after, apart from symbol names (same section bytes, same relocations against the same targets by address, names mapped through `data/names.csv` and the function list).

**Generated class declarations take hand-kept members and methods from data tables (#642, 2026-11-23).**

**A generated class declaration now takes hand-kept knowledge from two tracked tables, so a reflected class keeps exactly one declaration.** This answers the review of #638: a generated header cannot be hand-edited, so it had no room for methods, the virtual table, or the members hidden in `pad_` gaps. That knowledge lived in hand-written `Unk...` views. Two of those views are now deleted and their classes' sources use the generated classes.

### The tables (`tools/gen_classes.py`, its usage text; `docs/reference.md`, "Key facts")

- **`data/class_members.csv`** has the columns `class,offset,type,name,init,source,note`.
  - A row adds a member the reflection does not describe, merged with the reflected members by offset. `type` is a spelling (`f32`, `base::math::CVector3D`, ...) or a reflected type name. A member with no known name keeps a placeholder (`field_0x50`). `note` is written as the member's comment.
  - A row at a reflected member's offset, with its name, gives only `init`, the default initializer that the class's constructor sets.
  - `source` names the evidence: the matched function that uses the member.
- **`data/class_methods.csv`** has the columns `class,kind,declaration,address,definition,source`.
  - `vtable` gives the original virtual table's address. It is written as `// vtable g_unk_<addr>` on the class line, which `asm_labels.py` already reads.
  - `ctor`, `dtor`, `static` and `plain` declare a method in the class body. A constructor or destructor with an address gets `// fn_<addr>` after it; any other method gets an `asm("fn_<addr>")` label.
  - `definition` `default` writes `inline T::T() = default;` after the class. That is the form for a constructor the original inlines: it is user-provided, so `T()` does not zero the object first.
  - `virtual N` adds a new virtual function in slot N. The generator checks that N is the next free slot: a root's first new slot is 3, and the rows of a class and its bases count up from there.
- **Errors:** an overlap, a misaligned member, a member past the class's data, a wrong slot, an unknown kind or a type the generator cannot spell is a generator error.
- **Padding:** a gap that the next member's alignment explains, and a leaf class's tail padding, are no longer `pad_` members. Without that change, the implicit copy of `CCooldownXBossFireBallDef` copied its padding.

### `UnkRandShake_ovb0131`: done

- `CCameraFX_Shake` gains `field_0x50` and `field_0x54`, from the view's elapsed-time and stopped members. `CCameraFX_RandShake` gains `field_0x68` (a `CVector3D`) and `field_0x74`, from the view's offset members. The view's names were inferred, so they stay placeholders here, with their roles in the notes.
- The view's curve at 0x58 is the reflected `sFunction` (`CStrId`). The view's use count and text are now `CStrId::Text()`.
- The view's duration, amplitude and second amplitude are the reflected `fTime`, `fDistance` and `fTwist`.
- **Re-proven:**
  - `fn_71010f27c0` stays `O`.
  - `fn_71010f2918` stays `m`, registers only, and its verified-equivalent verdict still holds (no `EQUIV` line).
  - `fn_7100767a50` (`CCameraFX_OscillationShake`) stays `O`.
- **Constructors.** `fn_71010f2b68` and `fn_7100767fb8` are now `CCameraFX_RandShake::refl_Construct` and `CCameraFX_OscillationShake::refl_Construct`, the names `data/functions/` already gives them. Each is `new (obj) T(); self->vf_0x18();`, byte-identical.
  - The parts behind that:
    - `CCameraFX_Shake()  // fn_71010f3d20`, an out-of-line constructor;
    - both classes' virtual table addresses;
    - defaulted inline constructors, with initializers for the reflected members;
    - `virtual void vf_0x18()` in slot 3 of `base::core::CBaseObject`. Both constructions call it right after construction, as `fn_71009b747c` does for an unrelated class.
  - The second view of the class (`UnkRandShakeDef`) and the free `fn_71010f3d20` declaration are gone. `UnkRandShake_ovb0131.h` and `UnkRandShakeCurve_ovb0131.h` are deleted.
  - With a real constructor, the compiler emits weak copies of the implicit destructors of `CCameraFX`, `CCameraFX_Shake` and the constructed class. They map to no address and are not counted. If a destructor ever gets a name in `data/names.csv`, two objects would define it: a `destructor` row with the address should then go in first.

### `UnkFireBallDef_ovb0072` (`CCooldownXBossFireBallDef`): done

- **The data:** the virtual table address; the initializers `true`, `0.0f` and `false` on `bEnabled`, `fPreparationTimeOffset` and `bBreakable`; and a defaulted inline constructor.
- **The copy and move constructors and the destructor** are the compiler's implicit ones and the declared virtual destructor. Once the padding is not a member, the implicit copy is the original's 9-byte copy, so the packed `data` block and the untyped virtual-table store are not needed.
- **Re-proven:** all six functions in the four files stay `O`: `fn_71004bd2f0`, `fn_71004c0078`, `fn_71004c095c`, `fn_71004c0bac`, `fn_71004bd548`, `fn_71004c06b0` and `fn_71004c0404`.
  - A user-provided default constructor was needed in the grow function: an implicit one makes `T()` zero the whole object first, which differed in four instructions.
- The view and its data and virtual-table helper headers are deleted.

### Which classes

- **The rule** (computed in `gen_classes.selected`): every reflected class the generator can lay out (its whole base chain, every member type spelled, not nested in another reflected class) and whose `src/reflection/` block is in the declared form or converts.
- **The scope:** `data/class_scope.csv` limits the output to the pilot's 19 classes (22 headers with their bases), plus any class the two tables name. A class in scope that fails the rule is an error. `*` lifts the limit.
- `gen_classes.py --rule` counts what the rule would select: **1,331 of 2,355** classes. The compile step still has to catch namespace and class clashes in multi-class units; #638 counted 81 of them.

### Getters

- `gen_class_getters.py` leaves out the getter of every declared class, so `UnkClassGetters.h` loses 22 `fn_<addr>` declarations. Nine hand-written callers now call `T::refl_GetClass()` and include the class header.
- The generator now writes `fn_71000e88c0` (`CVariable`) as `void`, as its matched definition is. Before, only a hand edit of the generated header did that.
- Local `fn_<addr>` declarations in `src/clones/` and `src/reflection_types/` are their own generators' and are unchanged.

### Before 1,200 classes

- `--rule` reads all of `src/reflection/` for every candidate, so it should be indexed once per run.
- The weak implicit destructors need a policy: declare every class's destructor with its address once the addresses are known.
- `vf_0x18` sits on the root on the evidence of two constructions; a wider run should confirm slot 3 across hierarchies before it relies on that.

**Lead progress reports with matching and clean in form; split names by source (#641, 2026-11-23).**

`tools/progress.py --quality` and the block `--handoff` writes now report the owner's decisions of 2026-11-23. Reporting only: no gate, no CI change, and no figure moves (compared against `origin/main` on the same cache, run back to back).

**Headline: matching and clean in form.** A function that byte-matches, has no steering form, and is hand-written or comes from a generated family whose sampled read passed (`data/family_reads.csv`). The row that was "Byte-matching and readable" keeps its number and is now labelled for what it tests, "Byte-matching, hand-written, no steering form"; the headline is that row plus "Generated, read and passed". The two are equal today because no family has passed. The handoff's completeness line now leads with it:

> Completeness, whole binary (`tools/progress.py --quality`): matching and clean in form **22.16%** (12,429 functions; byte-matching, hand-written, no steering form 22.16%, plus generated, read and passed 0.00%); byte-matching but not clean in form yet 49.77% (generated source not yet read 48.81%, hand-written with a steering form 0.96%); ...

"Complete" keeps its strict meaning (matching, readable, real names); the output no longer says "finished" or "readable" for this row. The JSON key `complete` and the CSV column `finished_pct` keep their names so `tools/tu_status.py`, `tools/dashboard_export.py` and the dashboard's readers keep working; comments say what they now hold.

**Names, a second figure beside the headline.** The name rows gain the split by source for the functions that pass the loose test, and a "named" figure:

> Names, whole binary (...): named **0.02%** (25 functions) = own name from a source 0.01% (7) + own name inferred 0.01% (18); a real name in the source only, not counted, 0.00% (0). Of byte-matching, hand-written, no steering form: names loose 0.02% (25 functions), names strict 0.01% (18), ...

- From a source: the row's `name_source` is rtti, reflection, string, symbol or library. Inferred: `inferred` (through `data/names.csv`), counted as named, as its own tier.
- A function whose source spells a real name while its row in `data/functions/` does not (a placeholder name, or `name_source` unknown) is shown apart, "a real name in the source only", and not counted as named: a name counts once the list records it with its source (`tools/rename.py`). None today.
- "Readable is a floor a tool can see, not a reading" now sits with the name and placeholder scans ("Names are a floor a tool can see, not a reading"), where it applies.

**Other tools.** `tools/status_card.py` and `tools/daily.py` read the headline from the new line and still read the old "byte-matching and readable" line (the current `docs/HANDOFF.md` and the history `daily.py` walks); their labels say "matching and clean in form" / "Clean in form". `daily.py --now` computes the headline (hand-written row plus generated, read and passed) instead of the hand-written row alone. `--handoff` keeps a names line of either spelling when it does not recompute it. `tools/tu_status.py --quality` and `tools/dashboard_export.py` changed wording only; `tools/dread/handoff.py` parses neither line and is unchanged. `docs/commands.md` regenerated.

Not done here: `docs/HANDOFF.md`, `README.md`'s card and `docs/JOURNAL.md` are left for the merging session; `CLAUDE.md` and `docs/reference.md` are recorded on another branch.

**Spell the real names of 316 matching functions in their sources (#639, 2026-11-23).**

`progress.py --quality` counted 1,431 finished hand-written functions whose source still spells `fn_<addr>` while `data/functions/` already gives a real name. Why they disagreed: those names come from the binary's own evidence (`name_source` `reflection`, 1,105, and `string`, 326; none `inferred`). `tools/rename.py` deliberately refuses those sources (they are not the name map's), and `rename.py --check` only checks the map's `inferred` names, so nothing ever rewrote the sources. `check.py` pairs a symbol with its row by the `fn_<addr>` in its name first, so a placeholder kept matching and nothing failed.

This spells 316 of them in their sources, with scripts kept untracked:

- **305 free functions** (the Lua bindings, `lua_bind::` and `lua_lib::`): each definition now sits in `namespace lua_bind` or `namespace lua_lib` under its listed name. Neighbouring definitions share one namespace block. Three are written through the `SET_FLAG_BINDING` macro.
- **11 reflection value operations of classes declared in `include/`** (`CAbilityComponent`, `CGoliathAttack`, `CGroundShockerAttack`, `CSpawnerActorBlueprint`, `base::file::CDeviceQueue`): each is now a static member, declared in the class with the signature its definition already had.
- One local `extern` of `g_unk_71727bebb8` was dropped from `UnkTU2666_lua_ovb0157.cpp`. Its included `game/UnkTU2553.h` already declares it. `decl_check` saw this duplicate only once the macro lines were wrapped.

Acceptance, per file: every changed source, and every source that sees a changed header (50 for `CAbilityLayout.h`), compiles with the project compiler and flags to the same object apart from symbol names. The test compares section bytes, relocations by offset, type, addend and target (each renamed symbol mapped back to its address) and the defined symbols. A class whose files failed this was restored whole.

Not changed (1,115):

- **1,085 members of classes with no declaration in `include/`** (657 classes; 1,080 are reflection value operations such as `refl_Construct`, `refl_CopyAssign` and `refl_Equals`, 5 are `CRntVector<T>::Insert*`). The sources see these classes only as `void*` or `Unk...` views. Most held: `sound::TMusicTrack` 6; then 5 each for `base::animation::CAnimationSkeletonTransformer`, `animtree::CLookAtPosControlDef`, `animtree::CSamusLegsBoneControlDef`, `CBarelyFrozenIceInfo`, `CCharClassAIAttackEvent`, `CCharClassFXSetMaterialPropertyEvent`, `CCharClassSetMaterialPropertyEvent`, `CCooldownXBossWindTunnelAttack` and `SDropProbabilities`. 96 of them are defined through macros that paste the address.
- **9 members of declared classes**:
  - `CVariable::refl_GetClass` is declared by the generated `UnkClassGetters.h`.
  - With `CExplosionGfx::refl_AddFields`, the header no longer compiled for its includers (`CClass` is not visible there).
  - The two `CRntFile` operations: their source does not see the class definition.
  - Three `AssetName` and two `CChozoCommanderAttack` operations take source-local `Unk...` or `char*` parameters.
- **21 decorated names**:
  - 8 `lua_bind::*_caf720`/`_caf7b0`/`_cae778` carry a generator suffix that tells same-named bindings apart.
  - 13 `lua_lib::__eq`/`__index`/`__add`/... are reserved C++ identifiers, some also suffixed.
- The one draft that copies a renamed binding (`drafts/game/UnkTU2666/fn_7101095fb0.cpp`) keeps its placeholder.

What would unlock the rest: class declarations for those 657 classes (the other job). The generated reflection sources' convention (`base/reflection/ReflectedClass.h`) is a namespace named for the class. It mangles like a static member and would spell the 1,080 `refl_` names with no declaration, but it collides as soon as a real class declaration appears in the same translation unit.

**Pilot: declare 22 reflected classes from the reflection tables; reflection sources use sizeof and offsetof (#638, 2026-11-23).**

**A pilot: real class declarations for 22 reflected classes, generated from the reflection tables, and their reflection sources written against them. Everything stays byte-identical.** The sampled read of `src/reflection/` failed partly because the class's own type never appears (construct A) and because sizes and field offsets are bare numbers (B, C). This tries the fix the reader proposed on a small set, and measures how far it would go.

### The pilot

- **`tools/gen_classes.py`** (new) writes one header per class under `include/reflected/`. The headers are generated and listed in `.gitattributes`. Each holds:
  - the class under its real name, with its base;
  - its reflected members by name and type, at their offsets;
  - `pad_0x..` arrays for the gaps the reflection does not describe;
  - `static_assert`s on `sizeof` and on every member's `offsetof`.

  It follows these rules:
  - **Tail padding:** a subclass can reuse a base's tail padding (the Itanium layout of a non-POD base). So when a reflected subclass's first member starts inside the base's size, the base's trailing gap ends there. For example, `CCameraFX` (0x38 bytes) ends its data at 0x34, where `CCameraFX_Shake::fTime` sits.
  - **Root classes** declare the virtual table the reflection functions call: the class getter in slot 0 (no known name, so it keeps `vf_0x0`), then the destructor.
  - **Properties** (no storage, offset `0xffffffff`) are not members.
  - **Errors:** a member type the generator cannot spell, or a layout that overlaps, is an error, and the class is not declared.
- **`gen_reflection.py`**, final pass `with_declared_classes`: a declared class's namespace block becomes the class's own static members, defined outside the class (`void CCameraFX::refl_AddFields(CClass* cls) { ... }`). A namespace and a class mangle the same way, so every symbol is unchanged.
  - The size is `sizeof(T)`.
  - Each field's offset is `offsetof(T, member)`, only where the header asserts the same number.
  - `refl_TypeOf` is `*static_cast<const T*>(obj)->vf_0x0()`.
  - `refl_Destroy` is `static_cast<T*>(obj)->~T()`.
  - A block keeps the namespace form in three cases: a line in it has no such form, its virtual table puts the destructor first, or its parent is not declared.
- **`include/base/reflection/ReflectedClass.h`** gains:
  - `DREAD_REFLECTED_CLASS_MEMBERS`: the static members a declared class has;
  - `DREAD_REFLECTED_DECLARED_CLASS` and `DREAD_REFLECTED_DECLARED_ROOT_CLASS`: the getter, without the namespace declarations;
  - `-Winvalid-offsetof` silenced, with the reason in a comment.
- **`gen_fields.py`** reads the new form (offsets through the headers' asserts), so `--class` still shows these classes.
- Tests: `tools/tests/test_gen_classes.py`.

**Classes: 22 headers, 19 of them with fields.**
- `base::core::CBaseObject` > `CGameObject` > `CCameraFX` > `CCameraFX_Shake` and `CCameraFX_SteadyCamera`.
- Five classes share `CCameraFX_Shake`: `CCameraFX_CrossShake`, `_MotionShake`, `_OscillationShake`, `_RandShake` and `_RotationShake`.
- `CCooldownXBossFireBallDef`, a root with its own virtual table.
- `base::global::timeline::CEvent` and ten events: `CCharClassAIAttackEvent`, `...AlternativeActionInitializeEvent`, `...AlternativeActionPlayEvent`, `...BaseFadeInEvent`, `...BindLightToConstantAlphaEvent`, `...CallEmmyEvent`, `...CameraFXPresetEvent`, `...EnableScenarioItemByNameEvent`, `...FXFadeEvent`, `...DropItemCrazyEvent`.

**Byte identity:**
- `trymatch.py`: all 22 regenerated files match, every function `MATCH`.
- `check.py --update`: no `REGRESSION`, `DUPLICATE`, `RELOC` or `EQUIV` line, and `O` is unchanged.

### The whole family: a trial (scratch only, not committed)

The trial generated headers for every class whose layout the generator can write and ran the pass over every source. It then compiled each changed source and compared its object with the object of today's source.

| | count |
|---|---|
| Reflected classes | 2,355 |
| Layout writable (whole base chain) | 1,534 |
| Not nested in another reflected class (149 are; the outer class must be declared first) | 1,380 |
| Sources changed / compiled | 1,283 / 1,191 |
| Objects byte-identical to today's | **1,191 of 1,191** |
| Classes converted in those files | 1,207 (343 with at least one `offsetof`) |
| `O` functions named for those classes | about 14,300 |

**What blocks the rest:**
- **Member types not declared: 716 classes,** through their own members or a base's.
  - By the first type that fails: `CRntVector<...>` 176, `CGameLink<...>` 118, `behaviortree::SStatus::Enum` 57, `CPooledList<...>` 50, `TActionInsertFlagset` 34.
  - Then enums and reflected structs: `EProjectileMeleeHitReaction` 26, `CDamageSourceFactor` 22, and others.
  - Most are templates and enums with a type object in the project but no C++ declaration. Declaring `CRntVector<T>`, `CGameLink<T>` and the enums by name would unlock most of them.
- **Layouts that do not fit: 116 classes.**
  - 105 fail in the generator: 101 with overlapping or misaligned members, 4 with members past the class size.
  - 11 more fail their size assert when compiled.
  - Causes seen: roots without a virtual table (a member at offset 0), and member types whose size or alignment the generator guesses wrong.
- **Namespace and class clashes in multi-class units: 81 of the 92 compile failures.** A file that still declares something in a declared class's namespace cannot also see the class. Such declarations are the `CTunable*` statics `refl_fields_added` and `refl_tunable`, and nested classes. Those statics would become static data members.
- **Virtual tables with the destructor first:** 14 blocks are kept (the roots `CActionInstance` and `media::CMediaStream`). They need a second root layout.
- **Readability left:** 942 of the converted classes have no reflected fields, and 968 have at least one `pad_` gap. A gap is honest, but it is still a placeholder.

**`decl_check.py` and `struct_check.py`:** both pass, unchanged against `main`. Neither one sees the clash question: the hand-written views use other names (`Unk...`), so to them these are different types.

### The two hand-written views of the same classes

- **`CCameraFX_RandShake` and `UnkRandShake_ovb0131`** (`include/game/`):
  - The view's `duration` (0x34), `amplitude` (0x60) and `amplitude_w` (0x64) are `fTime`, `fDistance` and `fTwist`.
  - Its `curve` pointer at 0x58 is the reflected `sFunction`, a `CStrId`. What the view calls the curve's text and use count belong to the string id's entry.
  - The view also knows members the reflection does not describe: `time` (0x50) and `stopped` (0x54), in `CCameraFX_Shake`'s gap, and the offset at 0x68.
  - The generated header could replace the view, but not as a drop-in change. Gap members would first have to be merged in as placeholders, and the `CStrId` entry exposed.
- **`CCooldownXBossFireBallDef` and `UnkFireBallDef_ovb0072`:**
  - The view's virtual table pointer and its packed `data` (0x8, 0xc, 0x10) are `bEnabled`, `fPreparationTimeOffset` and `bBreakable`.
  - Its virtual table (slot 0, then the destructor) is the one the header declares.
  - The view writes its constructors by hand, with a packed 9-byte copy, to match four functions. Moving them onto the real class would mean redoing those matches.

### Placeholders in `include/base/reflection/` (constructs B and D), and the evidence for real names

This PR renames nothing. Evidence for a later `rename.py` job:

| Placeholder | Evidence |
|---|---|
| `CClass::CClass` params `fn_0x70`, `fn_0xe0`; `m_fn_0x70`, `m_fn_0xe0` | roles only: the add-attributes and add-fields functions (`T::refl_AddAttributes`, `refl_AddFields`, inferred) |
| `CType::UnkFnSet`, `fn_0x28`..`fn_0x68`, `m_fn_0x28`..`m_fn_0x68` | roles only: `ClassDescription`'s construct, copy and move construct, destroy, copy and move assign, equals, hash, type_of |
| `UnkReflClassTraits` | our own device; `ClassDescription` could replace it |
| `UnkReflArray` at CClass+0xe8 and +0x110 | reflection type-name strings `CRntSmallDictionary<CStrId, base::reflection::CVariable>` and `<CStrId, base::reflection::CFunction>` |
| `UnkReflAttrs` (0x38), `UnkReflValueRef` | string `CRntSmallDictionary<CStrId, base::reflection::CTypedValue>`; a value with its type is plausibly `CTypedValue` |
| `UnkReflAttrKey` | nothing direct; `base::reflection::EAttributeTarget` is a reflected enum near it |
| attribute-key getters `fn_71000...` (`attr::Description()`, `TrackGroup()`, ...) | each key's own string, already in the comments |
| `fn_71000934b8` (insert), `UnkReflTypeOf<T>` | none; `UnkReflTypeOf<T>::Get` is `refl_GetType<T>` in `data/functions/` (inferred) |
| `UnkReflObject(B)::vf_0x0`, `vf_0x18` (the class getter) | none found: no string, not in MEDS |

### Estimate for the whole family

- **The 1,207 classes that already work:** 1 to 2 hours. List them in `gen_classes.py`, or select them by rule, then regenerate and run the full check.
- **Nested classes, tunable statics and multi-class units:** about a day. This unlocks about 150 nested classes and the 81 clashing files.
- **Member types:** a few days to declare `CRntVector<T>`, `CGameLink<T>`, `CPooledList<T>` and the reflected enums. Some uses already have their layouts. This unlocks most of the 716 blocked classes.
- **Layout misfits:** the 116 classes, by hand or through a second root layout.

**Match five near-miss drafts (98% and over) and move them into src (#637, 2026-11-23).**

A batch on the drafts at 98% similarity or more whose difference is not registers-only: 24 drafts, four workers, six drafts each, about 30 minutes a draft, editing only their own draft files.

**Matched and moved to `src/` (5, all `O`):**
- `fn_7100457274` (CChozoCommanderAIComponent): the handler and the function return `u32`, not `bool`, like the callback type in `include/base/UnkCloneHelpers.h`; the extra mask on the result goes away.
- `fn_7100483ce4` (CChozoWarriorXSpitAttack): the final clamp is two branches, each computing its own bound, not a ternary. Every ternary form gave the wrong condition.
- `fn_71006f8944` (unit 1115): the name lookup is a small inline helper over a pointer and a down-counter, and the id lookup tests the count before it loads the data. The draft's `goto` and `memcpy` are gone. Its object layout has a per-file name here because the unit's registry source defines the same object with an accessor cast; merging the two is layout work for that unit.
- `fn_7100ee7808` (unit 2577): the grow check in `Append` is written as `include/base/global/CRntVector.h` writes `PushBack`'s.
- `fn_7101111744` (unit 2702): the draft's vtable padding was one slot too long, so the call went through the next slot.

**Matches, stays in `drafts/` (1):** `fn_7100741aa8` (CFlockingSwarmControllerComponent) matches once the erase of a position is an inline helper with the text of the matched `UnkUnit108_Erase`. It is held because an existing declaration names its parameter type differently.

**Cleaner, not matched (2):** `fn_71009e9390` uses existing members instead of an offset-cast block and a `memcpy` (one instruction still differs: the original addresses a member through an inner object's base). `fn_7100b4c684` uses the shared `FindStateById` and drops three barriers and three inlining attributes; one barrier and one compare remain.

**Not matched (16), by cause, for whoever picks these up:**
- 7 need their whole unit in one file: a function-local static sits at a distance from its guard that depends on the unit's other statics (units 180, 2553, 2564, 2702, CAIManager, and others). Two of them (0x710015dc04, 0x710015ddc0) match when built together in one scratch file with one more 8-byte static between them, whose identity is unknown.
- 4 are a flag test where the original tests bit 0 and ours compares with zero; every source form that gives the bit test moves a block elsewhere (the same unsolved block order noted on `fn_7100100b1c`).
- The rest: stack slots that merge where the original keeps four, an iterator read through the wrong pointer, a negation emitted as an exclusive-or, a shared not-found block's branch sense.

Reusable: retries of single near-miss drafts are close to used up. The unit-statics group is the one structural lead, and it needs whole-unit files, not more attempts per function.

Cost: four workers, about 695,000 tokens, 6 matches (5 landed), about 116,000 tokens a match. Per worker that is the same as #629's run (about 170,000); the match rate is lower (25% against 39%).

**Separate or merge 67 more differing type copies, renaming each with the files that declare its functions (#635, 2026-11-23).**

Batch 3 of the type names that hand-written sources define with different texts (after #618, #628 and #632): the copies whose functions are declared in other files or headers under the shared name.

| `tools/struct_check.py` | origin/main | this PR |
|---|---|---|
| names with differing texts | 249 | 182 |
| ... with a function body in one | 120 | 95 |

- **Renames by group (75 groups, 62 names, 190 files).** For each name, the files that mention it are joined into groups: two files join when one translation unit sees both (a source and the headers it includes, transitively), or when one function is declared or defined in both with the name in its signature. A group whose only definition text is not the kept one (a header's, else the most common) is renamed `<Name>_<suffix>` in all its files at once, headers included (36 groups span several files, 22 include a header). The suffix is the defining file's unit suffix or its first function's address, as in #628; these stay placeholders. Of the 62 names, 59 now have one text.
- **Acceptance test, per group.** Every source that sees an edited file compiles (Clang 9.0.1, project flags) to the same object once every symbol name is cut to its qualified name without parameter types: the same section bytes, the same relocations by offset, type, addend and target, the same defined symbols. A group failing it is restored as a whole (11 groups: mostly a type whose own constructor or method is an outside symbol, so the qualified name itself changes). A group that would give an enclosing type in its files a new differing text is skipped before compiling (17 groups, for example `UnkItem` inside `UnkPtrArray`, `UnkRefObject` inside `UnkRefPtr`).
- **Merges (8 names).** Two views of one object with compatible members, joined in a header of its own and included by every user, the fuller view kept: `UnkTunables`, `UnkGoliathTunables_gla`, `UnkSlotsInfo_ovb0176` (one read of `field_0x30` becomes `count`), `UnkHeatableShieldEntry`, `UnkWideStr_0x20`, `UnkMgr_0xf18` (with its state object), `UnkEmmyOwner_b0193` (with its AI object and vtable), and `UnkThermalDevice_b0279`, whose local copy was a subset of `include/game/UnkThermalDevice_b0279.h` and now includes it. Each merge passed the same test (here the objects are identical, names included).
- **Backed out:** nothing after the gates. Linking a function's definition to its declarations (not only declarations to each other) made `decl_check --strict` and `struct_check --base` pass on the first try; a first run without it broke both, and was discarded.
- **Untouched:** templates and namespaced names, as before; anything under `CSamusGroundMovementState/`, `CSamusFloorSlideMovementState/`, the door unit `UnkTU1376` and its headers, and files naming `g_unk_7172731368` (merged meanwhile in #633; this branch merges it cleanly).
- **What is left (182).** About 140 are names with groups that hold two texts of the name in one translation unit or across one function's declarations: a header forward-declares the type and points at it from another struct or a function, and two sources complete it differently (for example `UnkBoundsNode`, `UnkContactHit`, `UnkEntry_cu`, `UnkLabelSource`). Renaming cannot separate them; they need layout work, one class at a time: decide whether the two texts are one object (merge, as above; many differ in a member's pointee type or in an inline constructor, which changes code and needs care) or two (then the shared header's declaration must be split per user). The rest are three names too large for this pass (`UnkManager`, `UnkObject`, `UnkParent`, 44 to 52 files each) and the 28 skipped or failed groups above; the largest names (`UnkOwner`, `UnkStateObject`, `UnkLanguage`) are of the first kind.

Reusable: the grouping (translation-unit visibility plus signature linkage, definitions included) is what a rename across files needs; with it the two ratchets passed with no backing out.

**Generated reflection: drop unused tunable usings, rename two reflection headers (#636, 2026-11-23).**

**About a thousand more generated reflection files are free of placeholders.** In most of `src/reflection/`, the only placeholder tokens were an include and two `using` lines that the file does not use. This change removes them.

- `tools/gen_reflection.py`: a final pass, `without_unused_usings`, drops `using base::reflection::UnkTunable;` and `using base::reflection::UnkTunableRegistry;` from any file that does not name them elsewhere. Only the 183 files with `CTunable*` field functions keep them. A test is in `tools/tests/test_gen_reflection.py`.
- `include/base/reflection/UnkReflAttributes.h` is renamed to `ReflectedAttributes.h`. The new name matches `ReflectedClass.h` and `ReflectedFields.h`, which it sits beside: the header holds the attribute and member-field registration helpers. A header's file name is ours to choose. **The types inside it are not renamed.** `UnkReflAttrKey`, `UnkReflAttrs`, `UnkReflValueRef`, the `fn_<addr>` key getters and the rest keep their placeholders: no RTTI, reflection or MEDS name ties to them yet.
- `include/base/reflection/UnkReflPrimitiveType.h` is renamed to `PrimitiveType.h`. It is the same kind of placeholder, found the same way: an include in 147 generated files. Its contents already had real names (`PrimitiveType<T>`, `PrimitiveTypeDescription`).
- Every include of the two headers is updated: hand-written sources, drafts, tools and their tests. Historical entries in `docs/JOURNAL.md` are left as they are. `src/reflection/` (1,511 files) and `src/reflection_types/` (11 files) were regenerated by `gen_reflection` and `gen_types`. The generated diff has only three kinds of change: the renamed include, the renamed primitive-type include, and the removed `using` lines.

**How the files were counted:** a script, not committed, scanned every `src/reflection/*.cpp`.
- Comments and string literals are stripped first. Include paths are kept.
- A file is placeholder-free when nothing is left that matches any of these: `fn_<hex>`, any identifier containing `Unk`, `g_unk_`, `field_0x`, `unk_0x`, `unk_<hex>`.
- Functions and bytes are the `O` functions that `check.py`'s cache attributes to each file, with sizes from `data/functions/`.

| | files | `O` functions | bytes |
|---|---|---|---|
| Placeholder-free, before | 455 | 5,931 | 482,448 |
| Placeholder-free, after | 1,495 | 15,092 | 1,771,632 |
| All of `src/reflection/` | 2,117 | 25,748 | 4,559,184 |

The other worker's scan found 592 clean files. That scan counted `\bUnk`-prefixed tokens only. This one also counts `refl_UnkStaticsUse_<addr>`, so it is stricter.

**What still carries placeholders, and why:**
- 388 files have `fn_<addr>` in their bodies: callees, accessors and invokers that have no names yet. That is naming work and is not touched here.
- 234 more files carry one of these:
  - `refl_UnkStaticsUse_<addr>` and `unk_statics_*` (363 files, overlapping the 388). These are padding for statics of the unit that are not reconstructed, so they are honestly unknown.
  - `UnkTunable` / `UnkTunableRegistry` where a `CTunable*` class registers itself. MEDS has `base::tunable::CTunable` and `CTunableManager`, but nothing ties them to these types yet (PR #623).
  - A few `g_unk_`, `UnkRefl_fn_`, `UnkStrIdInline`, `UnkReflClassTraits`, `UnkReflList` and `UnkReflStringList` uses.

**progress.py --quality: name figures, clean generated code and sampled reads (#634, 2026-11-23).**

`tools/progress.py --quality` now reports, under its existing table and in the block `--handoff` writes, the figures `CLAUDE.md` ("Purpose and completion") defines but the tool did not measure. Reporting only: no gate, no CI check, and every existing row keeps its label and value (compared against `origin/main` on the same cache). `docs/HANDOFF.md` is not regenerated here.

New rows, today (cache shared with other worktrees, so about 0.1 point either way):

| Row | Functions | Share of code |
|---|---|---|
| Finished, names loose (own name, class and members real; references to placeholder functions allowed) | 18 | 0.01% |
| Finished, names strict (no placeholder anywhere) | 18 | 0.01% |
| Generated `src/reflection/`, clean, not yet read | 6,229 of 25,747 matching | 2.54% |
| Generated `src/clones/`, `lifted/`, `reflection_types/`, `reflection_statics/`, `tables/`, clean | 0 | 0.00% |
| Generated, read and passed (`data/family_reads.csv`) | 0 | 0.00% |
| Readable and matching, the CLAUDE.md metric (finished + read and passed) | 12,422 | 22.13%, beside the finished 22.13% |

Most finished functions fail on their own name: 10,950 of the 12,422 are still `fn_<addr>`. Among the others the usual failures are `field_0x..` members, `g_unk_` globals and `Unk...` types.

**Placeholders.** `fn_<addr>`; `Unk...` types, except `UnkNoArg` (it states a fact: the original leaves that argument register unloaded) and ordinary words such as `Unknown`; `field_0x..`; `unk_<addr>` and `unk_0x..`; `g_unk_...`; `vf_<slot>`, because a slot number says nothing about what the function does. Not placeholders: `refl_...`, inferred roles (`refl_GetClass`, `refl_TypeOf`) that read as what the function does, and `pad_0x..`, a layout's mark for bytes nothing reads. Comments, string and character contents and preprocessor lines are blanked before the test.

**Loose vs strict.** Strict: no placeholder in the function's signature or body. Loose: the signature (own name, class, parameter types) must be clean. In the body, references to other functions are allowed (`fn_<addr>` called or passed as a pointer, `vf_<slot>`), and so is an `Unk...` class that only qualifies a callee (`UnkFoo::fn_x(`). Members, globals and the types of what the function touches still count.

**Scope.** The test runs per function: it finds the definition by its name from check.py's cache, at column 0, including one-line definitions and constructors with initializers. When the definition is not found (596 today: indented, template-generated, made by a macro), the file is tested instead, and the output says how many were judged that way. Generated code is tested per file, as asked.

**`data/family_reads.csv`** (new, header only): `family,scope,generator_commit,date,sample_size,verdict,reader,notes`. `scope` is a path glob relative to the repository, or a `.txt`/`.csv`/`.lst` list file with one glob or function address per line. A family's latest row (by date, then by order in the file) decides, pass or fail, for the whole family. A clean, matching generated function that a passing scope covers moves from "clean, not yet read" to "read and passed".

Still open: the join does not check `generator_commit` against the generator's current version, so a pass recorded for an older release still counts. The person who adds a row after a generator change has to keep that in mind. Unit tests are in `tools/tests/test_progress_names.py` and use made-up sources only: tokens, comments, finding definitions, loose and strict, the by-file fallback, the `family_reads.csv` join, `names_report` on a fake cache, and the handoff line. `--quality` ran in about 15 to 25 s here, against 35 s before (the check cache is now read once and shared).

**Move two held matching drafts into src: one Samus ground state layout, one declaration each for the door tunable and shield ids (include/) (#633, 2026-11-23).**

The two drafts that matched byte for byte but were held on declarations are now in `src/`.

- **`fn_710099db00`** (`CSamusGroundMovementState::CParams`, 1,048 bytes). The floor-slide caller declared it locally through its own view of the state, and the draft used another. Both views are now one layout in `include/game/UnkSamusGroundState.h` (the vtable up to `vf_38`, the machine, owner, movement, params and state members, and the four small types they point at), and the function is declared once, in the unit header. The draft's cast of the id table is gone: `include/game/UnkGameManagerIdTable.h` gains two named slots, split out of two pads, with the size and every other offset unchanged. The floor-slide source loses its local structs and prototype and still matches.
- **`fn_71008d0250`** (the door unit `UnkTU1376`, 1,264 bytes). The door tunable `g_unk_7172731368` now has one type, `UnkDoorLifeTunable`, in a header of its own, with members from `gen_fields.py` for the door life component's tunable. The shield's animation ids were declared as a two-element array in the draft and as two separate globals in the shield source; both now use one `UnkDoorShieldAnimations {open, close}` in `include/game/UnkDoorShieldIds.h`. `fn_71008d0a08` and `fn_71008d89b0` move into the unit header.
- **Existing sources touched** grade as before: the floor-slide track file (1 of 1), the door shield file (5 of 5), the door fade file (1 of 1), and `fn_71008da6c0`, which was already minor and is unchanged at 88.5%.

Left over: the calls to `fn_710098ae04` in the first function still cast between placeholder types, as in the draft. The held draft for `fn_71008d0a08` may be released by the new unit header; not tried here.

Reusable: two workers shared one checkout, one draft each, file-disjoint apart from `drafts/INDEX.csv`, with their own `trymatch --obj-dir`; the coordinator ran `check.py` once. About 140,000 and 159,000 worker tokens for the two.

**Give file-local copies of 15 more conflicting type names their own names (#632, 2026-11-23).**

Batch 2 of the type names #618 left, a second pass of #628 after it merged: names that hand-written sources define with different texts, where the type appears in a function's mangled signature, so #618's byte-identical test refused the rename.

| `tools/struct_check.py` | origin/main | this PR |
|---|---|---|
| names with differing texts | 264 | 249 |

- **Renames (69 files).** As in #618, the most common text (or a header's) keeps the name and each other file-local copy becomes `<Name>_<suffix>`, with the file's unit suffix or its first function's address. These stay placeholders.
- **The test changes.** An edit is kept only when the source compiles (Clang 9.0.1, project flags) to the same object once every symbol name is cut to its qualified name without parameter types: the same section bytes, the same relocations by offset, type, addend and target, the same defined symbols. A renamed type can therefore change only a mangled parameter list, never code or data.
- **Backed out:** every renamed file that made `decl_check --strict --base origin/main` or `struct_check --base origin/main` worse. These are mostly a function declared in another file with the old type name, or a renamed member type that changed an enclosing struct's text. Renames reverted on that basis are left for the next batch. Templates and namespaced names (for example `nn::mem::StandardAllocator`) were not touched.
- **What is left (249).** Mostly copies whose functions are declared in other files or headers with the shared name. Separating those means giving the declaring header the renamed type, file by file. Next batch.

Reusable: the comparison "same object modulo parameter types in symbol names" is the right acceptance test for renaming types that appear in signatures; check.py maps functions by name, so the match check is unaffected.

**Narrow the project permission rules (#630, 2026-11-23).**

Replaces the project's `.claude/settings.json` permission list with narrow rules that the owner approved:

- **Allowed:** read-only git (status, diff, log, show, blame, grep, rev-parse, merge-base, for-each-ref, `fetch origin`, branch listing) and read-only gh (pr view/list/checks/diff, run list/view, issue view/list). Each repo tool by name (check, verify, trymatch, hubs, drafts, permute, equiv_test and the rest) under `python`, `python3`, `python -m tools` and the venv's python. Edits under `build/` and `drafts/`. Pushing, merging and deleting `claude/*` branches, and creating and editing PRs.
- **Denied:** plain force-push, any push to the `archive` remote, `gh pr merge --admin`, `git commit --no-verify`, `gh repo delete`, `git reset --hard`, `git clean`.

There is no broad `python:*` or `git:*`. Anything not listed falls back to auto mode's classifier.

The prompts seen since Code Mode was turned on were safety-check writes inside worktrees. Allow rules can't pre-approve those, so this PR reduces classifier calls but won't remove those prompts.

**Give fn_7100316018 a slot type and promote four drafts that needed it (#631, 2026-11-23).**

Four drafts from #629 that match only when fn_7100316018's out-parameter is a slot type of its own. That callee now takes it, and they are promoted.

- **`UnkWeakRef` (include/game_s2/UnkWeakHandle.h):** a one-member struct holding the `UnkWeakHandle*` that fn_7100316018 fills. With a bare `UnkWeakHandle**`, Clang folds the slot's address into a pre-indexed load where the original keeps `self`; with the slot as its own object it keeps `self`, as the original does.
- **fn_7100316018** (`include/game/CAbilityGhostAura.h` and its definition) takes `UnkWeakRef*`. Its 46 callers were rewritten by script, and each was kept only if its object still matched:
  - 40 now hold their slot as `UnkWeakRef handle;`. Their other uses read `handle.handle`.
  - 6 address the slot by offset or through another layout, and now pass `reinterpret_cast<UnkWeakRef*>(...)` where they passed a `UnkWeakHandle**` before. That is no worse than before. Most of them carried an offset cast already.
  - The Takumaku component's file-local `UnkWeakRef` is now `UnkWeakRef_l6d4d4c`.
- **Promoted, all `O`:** 0x7100518684 and 0x7100518abc (behaviortree::CEmmySearchingAction), 0x7100482624 (CChozoWarriorXLandAttack), 0x710043c21c (CChozoCommanderTriComboAttack).
- **Declarations moved into headers,** so that the multi-file count does not grow:
  - The E.M.M.I. movement view and fn_71005717d4 go in the new `include/game/CEmmyMovement.h`.
  - The path-end pair fn_71010fc5fc and fn_71010fc554 go in `include/game/UnkTU2702.h`, with their definitions' types. The land attack's AI view now derives from `UnkReflObject`.
  - fn_710051d568 goes in `CEmmySearchingAction.h`, fn_7101177be0 in `CAnimationComponent.h` (with `UnkTimelineId.h`), and fn_710049c59c in `CChozoWarriorAIComponent.h`.

Still in drafts: 0x710099db00 and 0x71008d0250 match. Each needs two partial views of one object merged first (the Samus ground and floor-slide state, the door tunable).

Follow-up worth trying: many matched callers keep an empty barrier or an offset cast for this very slot. Now that the slot has its own type, some of those may no longer be needed (`fakematch.py --unneeded-barriers`).

**Match seven recovered drafts and promote them (#629, 2026-11-23).**

The matching run on the drafts #615 made compile again (graded in #624). Of those, 47 were at 95% or more: 35 registers-only, 18 with other differences (4 of them the held drafts #627 landed).

**Matched and promoted (7, all `O`):**
- By `permute.py` over the 35 registers-only drafts (3 of 35): 0x71006cd5c8 (CSwifterAIComponent), 0x71006b7508 (CShelmitChargeAction), 0x71006751d0 (CTurnInDoorAction). Each is two to four statements moved.
- By hand, three workers with about 30 minutes a function on the other 18 (4 promoted here):
  - 0x71003d3a74 (CAutsniperShootAttack): the zeroing of the pair at +0x98 and of +0x90 comes right after the store to +0xc8, before the tunable is read.
  - 0x7100588474 (CGoliathXAIComponent): the motion-parts word is a small struct declared outside the `if`, not zeroed. A plain `u32` takes another stack slot.
  - 0x71009e4598: the stealth tunable's flag at +0x39 is a one-bit field (`tbz` on bit 0).
  - 0x7100eb8654: the grow check is written as its sibling `At` writes it (`size = index + 1; if (size > count)`).
- 0x71006751d0's door-facing callees (fn_71008db24c, fn_71008db440) are now declared once in `include/game/CDoorShieldLifeComponent.h`; fn_71003d3cf8 and the player-movement tunable g_unk_7172a03d80 moved to their unit headers too (multi-file declarations 267 -> 266).

**Match but stay in drafts (6), each held on a shared declaration:**
- 0x7100518684, 0x7100518abc, 0x7100482624, 0x710043c21c: each matches once the weak-handle slot passed to fn_7100316018 is a one-member struct (`UnkWeakRef { UnkWeakHandle* handle; }`) instead of a bare `UnkWeakHandle**`. Each draft carries a local overload today. The header change touches fn_7100316018's 49 callers, and many matched siblings use a barrier or offset cast for exactly this, so it is its own PR.
- 0x710099db00 (a one-bit field at +0x34, like 0x71009e4598): its definition's parameter type differs from the Samus floor-slide state's declaration, a view of the same object.
- 0x71008d0250: one `u64 name` at function scope fixes the slots; it still declares the door tunable (g_unk_7172731368) and an animation-id pair with other types than their existing declarations.

**Improved, not matched:** 0x71004c7324 (98.8% -> 99.4%) and 0x7101171fcc (96.7% -> 99.2%) are now registers-only; the permuter found nothing at 3,000 tries, and `equiv_test` stops on the known inline local-static guard. 0x7100696f04 is 96.2%: its note's "without strict aliasing" was backwards (the project default already is). The rest of the 18 are unchanged; the worker reports said why (stack-slot sharing, a static's offset inside the unit's merged `.bss`, an iterator form).

Reusable: in three of these, the slot difference came from where a local's lifetime ends (its scope), not where it is declared; Clang treats a local as live from its first use.

Cost: three workers, about 510,000 tokens in all, for 7 hand matches (4 promoted here, 3 held), about 73,000 tokens a match.

**Give file-local copies of 72 conflicting type names their own names (#628, 2026-11-23).**

Batch 1 of the type names #618 left: names that hand-written sources define with different texts, where the type appears in a function's mangled signature, so #618's byte-identical test refused the rename.

| `tools/struct_check.py` | origin/main | this PR |
|---|---|---|
| names with differing texts | 336 | 264 |

- **Renames (242 files, one line pattern each).** As in #618, the most common text (or a header's) keeps the name and each other file-local copy becomes `<Name>_<suffix>`, with the file's unit suffix or its first function's address. These stay placeholders.
- **The test changes.** An edit is kept only when the source compiles (Clang 9.0.1, project flags) to the same object once every symbol name is cut to its qualified name without parameter types: the same section bytes, the same relocations by offset, type, addend and target, the same defined symbols. A renamed type can therefore change only a mangled parameter list, never code or data.
- **Backed out:** every renamed file that made `decl_check --strict --base origin/main` or `struct_check --base origin/main` worse. These are mostly a function declared in another file with the old type name, or a renamed member type that changed an enclosing struct's text. About 120 renames were reverted on that basis. Templates and namespaced names (for example `nn::mem::StandardAllocator`) were not touched.
- **What is left (264).** Mostly copies whose functions are declared in other files or headers with the shared name. Separating those means giving the declaring header the renamed type, file by file. Next batch.

Reusable: the comparison "same object modulo parameter types in symbol names" is the right acceptance test for renaming types that appear in signatures; check.py maps functions by name, so the match check is unaffected.

**Reconcile four held drafts' declarations and promote them (#627, 2026-11-23).**

The four drafts #624 held on their declarations, reconciled and promoted. No match lost (`check.py`: 0 mismatched relocations; `lost_matches` clean).

- **0x710107e260 (`lua_bind::TeleportEntityToRawPos`), O.** It declared fn_7100d7babc with two parameters; the unit header has a third, a float. The call now passes the speed it just tested, which is what the original's float register holds there. fn_71010e46cc (the camera's flag setter, unit 2691) is declared once in `include/game/CCameraComponent.h` with a `bool`, the type its other caller already used; fn_71010c0270 and the unit 2553 symbols come from their headers.
- **0x7100e6fb64, O.** The callee fn_7100e6fdf4 was defined through a file-local alias (`UnkKeyedArray<T>` = `CRntSmallDictionary<CStrId, T>`), which `decl_check` reads as a different type. The definition now spells the dictionary type, and its declaration (with fn_7100e6f940's, now shared by two files) lives in `include/game/UnkTU2564.h`.
- **0x7100b94bec, m (verified equivalent).** fn_71011ce488 takes the display object's colour (+0xa0); the draft passed a 0x14-byte "rest state". It is declared once in `include/game/UnkTU2747.h` with `unk_gui::UnkColor`, and both callers use that type. With the declaration fixed, `equiv_test.py` passes (it had been inconclusive). Two sound-event globals it uses move into `include/game/sound/SGUISoundEventsSelector.h`.
- **0x71006dfa88, O (the Vulkran magma ball's hit test).** Three files had their own view of one object. Its layout is now `include/game/CVulkranMagmaBallMovementComponent.h` (`UnkVulkranMagmaBall`, the player part, holder, definition and the shot it sends back), used by the Vulkran update (0x71006df868), this hit test and the Spittail ball's collide (0x71006caaf8), whose layout now derives from it (its own flag at +0x5d8, its own definition at +0x5e0).

Reusable: `decl_check` compares declaration text, so a type alias in a definition reads as a conflict; spell the aliased type in shared signatures.

**Name the reflected field type base::reflection::CVariable (#625, 2026-11-23).**

- The member-field descriptor `base::reflection::UnkReflField` (0xb0 bytes, attributes at +0x38 and +0x70) is now `base::reflection::CVariable`. The name comes from mercury-engine-data-structures: `CRntSmallDictionary<CName, base::reflection::CVariable>` is a class's field dictionary. The tool `tools/refl_attrs.py`, its tests and every hand-written use are updated.
- The global placeholder `::UnkReflField` is a separate type, used by the UnkTU85 field converters and the tunable-registry callers. It keeps its name until there is evidence about what it is.
- `tools/gen_reflection.py`: a `base::reflection` class whose header declares its reflection functions and `struct refl_Description;` as members can't take the namespace form, because a namespace with the struct's name would collide with it. The generator now writes that class's description as definitions of those members (`member_form_header`, `member_includes`), and `CVariable` declares them in `include/base/reflection/UnkReflAttributes.h`. The mangled symbols are identical to the namespace form, so `refl_Equals` (0x71000e8894) and `refl_Hash` (0x71000e88a0) stay `O`.
- `src/reflection/` is regenerated: 1510 files with the rename only, plus `class_descriptors_00.cpp` in the member form.

**Name the reflected function type base::reflection::CFunction (#623, 2026-11-23).**

**The reflection template loses its most common placeholder type.** The reflected-function descriptor (0xb8 bytes, kept in the dictionary at `CClass+0x110`) was `base::reflection::UnkReflFunction`. It is now `base::reflection::CFunction`.

**Evidence for the name:** the game's type data, as MEDS lists it (`docs/references.md`), names the class's function dictionary `CRntSmallDictionary<CStrId, base::reflection::CFunction>`. The generated reflection files already forward-declared `base::reflection::CFunction` for that dictionary's getters.

- Renamed in `include/` (`UnkReflAttributes.h` and the headers that use it), in 33 hand-written sources, and in `tools/gen_reflection.py`, `tools/refl_attrs.py` and their tests.
- `src/reflection/` was regenerated on the owner's PC: 1,510 files and 3,607 lines, each the same line with only the type renamed. Most are `using base::reflection::CFunction;` and helper parameters. Nothing else under `src/` or `include/` still spells `UnkReflFunction`.

**Not in this PR:** `UnkReflField` → `base::reflection::CVariable` (the field dictionary is `CRntSmallDictionary<CName, base::reflection::CVariable>`). Three hand-written files and `include/game/UnkTU85.h` use a different, global-scope placeholder of the same name with other layouts. A blanket rename breaks their calls and gives `CVariable` three different definitions under `struct_check`. Those uses have to be separated first. `UnkTunable` and `UnkTunableRegistry` stay too: MEDS has `base::tunable::CTunable` and `CTunableManager`, but nothing yet ties them to these placeholders.

**Checked:**
- On the PC: `check.py --version 2.1.0 --update` shows no REGRESSION, DUPLICATE or RELOC line (O 96,094), and `data/functions/` is unchanged. `rename.py --check` reports 0 problems.
- In the cloud: tool tests pass, and `decl_check --strict`, `struct_check` and `policy_check` pass. A syntax-only compile of every hand-written source with Clang 18 shows no new failures.

**Name the default allocator, the string hash and the string pool's release, find and insert (#622, 2026-11-23).**

**Name five hub functions (rename batch 7).** #614 and #616 held these back because generated tables reach them through `CStrId.h`. Each gets an inferred name through `tools/rename.py`, with its reason in `data/names.csv`:

| Address | Name | Hand-written uses |
|---|---|---|
| 0x7100083990 | `GetDefaultAllocator` | 518 in 382 files |
| 0x7100001570 | `StringCrc64` | 267 in 114 files |
| 0x71000803a4 | `StringPool_Release` | 440 in 366 files |
| 0x71000804f8 | `StringPool_Find` | 7 |
| 0x71000801e4 | `StringPool_Insert` | 8 |

- `tools/gen_tables.py` now writes the new names in the string-id and boss rush tables it emits.
- `src/tables/` was regenerated on the owner's PC. The diff is 5 lines in 2 files, each swapping a placeholder for its name.
- `src/lifted/` keeps the placeholders, because it declares its callees itself.

**Checked:**
- On the PC: `check.py --version 2.1.0 --update` shows no REGRESSION, DUPLICATE or RELOC line (O 96,094, 0 relocation mismatches), and `data/functions/` is unchanged by it.
- `rename.py --check`: 82 names, 0 problems.
- In the cloud: `decl_check --strict`, `struct_check`, `lost_matches` and `policy_check` pass. A syntax-only compile with Clang 18 shows no new failures.

**Reusable:** a function that a generator emits by name needs the generator changed and re-run in the same PR. Grep `tools/gen_*.py` for the placeholder before renaming.

**Name eight sub-area manager functions (#621, 2026-11-23).**

**Name eight sub-area manager functions (rename batch 6).** Each name comes from what the matched source's comment says the function does, given through `tools/rename.py` with its reason in `data/names.csv`:

- `CSubAreaManager_Reset`
- `CSubAreaManager_SetCurrentSubArea`
- `CSubAreaManager_LoadScenarioCollision`
- `CSubAreaManager_LoadColliders`
- `CSubAreaManager_FindSubArea`
- `CSubAreaManager_ChangeSubAreaResources`
- `SubArea_ApplyEnvironmentSettings` and `SubArea_ApplyCameraSettings` (these take the sub-area, not the manager)

The renames change 13 files and no code.

**Left with their placeholders:** the unit's other functions (in `src/game/UnkTU2577/`). Their file names suggest roles, such as follow, fade and requests, but nothing in their source pins those down yet.

**Checked:** `rename.py --check` (77 names), `decl_check --strict`, `struct_check`, `lost_matches` (none lost) and `policy_check` pass. Every changed source and all 64 includers of `game/UnkTU2577.h` compile syntax-only with Clang 18 and the project flags. No generated source uses these names.

**Name the CRntFile functions (#620, 2026-11-23).**

**Name the CRntFile functions (rename batch 5).** 11 functions of `base::global::CRntFile`, the file held in memory, get inferred names through `tools/rename.py`, each with its reason in `data/names.csv`. The names follow what `include/base/global/CRntFile.h` and the unit's sources already say each function does. This PR is independent of #614 and #616.

- Position and block: `CRntFile_Seek`, `CRntFile_Allocate`, `CRntFile_Reserve`.
- Writes: `CRntFile_Write`, `CRntFile_WriteElements`, `CRntFile_Fill`, `CRntFile_WriteFormat`.
- Reads: `CRntFile_Read`, `CRntFile_ReadCString`, `CRntFile_ReadFormat`.
- `CRntFile_CopyAssign`.

The renames touch 177 hand-written files and change no code. In `data/functions/`, only the 11 rows' `name` and `name_source` change. No generated source depends on these names through a hand-written header.

**Left with its placeholder:** the reflected `LoadBinary` invoker (0x710007e4e8), because the `refl_` prefix is reserved for generated names.

**Checked:** `rename.py --check`, `decl_check --strict --base origin/main`, `struct_check`, `lost_matches` (none lost) and `policy_check` pass. All 9,528 sources outside `src/lifted/` were compiled syntax-only with the system Clang 18 and the project flags. The same 45 failures appear on main, so the renames add no compile error. `check.py --update` runs in CI's `check` job.

**Name the CRntString functions (#614, 2026-11-23).**

**Name the CRntString functions (rename batch 3).** 35 free functions of `base::global::CRntString`'s unit get inferred names through `tools/rename.py`. Each name has its reason in `data/names.csv`, read from what our own matched source and header comments say the function does. They use the `CRntString_` prefix because the functions stay free functions at global scope; a rename keeps the scope.

- Construction and lifetime: `CRntString_InitWithAllocator`, `_ConstructFromCString`, `_CopyConstruct`, `_MoveConstruct`, `_ConstructFromStrId`, `_Destroy`, `_Clear`.
- Assignment: `_SetText` (the text setter every assignment goes through), `_Assign`, `_AssignCString`, `_AssignPrefix`, `_AssignStrId`.
- Concatenation and append: `_Concat`, `_ConcatCString`, `_ConcatCStringFirst`, `_Append`, `_AppendChars`, `_AppendCString`, `_AppendChar`, `_AppendFloat`.
- Comparison and search: `_EqualsCString`, `_EqualsIgnoreCase`, `_EqualsIgnoreCaseN`, `_KeysDiffer`, `_Less`, `_FindChar`, `_FindLastChar`, `_Find`, `_Contains`, `_ContainsString`, `_StartsWith`, `_EndsWith`.
- Trimming: `_Trim`, `_TrimStart`, `_TrimEnd`.

The renames touch 458 hand-written files and change no code. Comments keep naming callees by address, and generated sources keep the placeholders. In `data/functions/`, only the 35 rows' `name` and `name_source` change.

**Left with their placeholders:** the two integer appenders (0x710007f634, 0x710007f688), because which integer format each uses isn't clear. Also 0x710007fbf8, 0x710007f120, the pool-buffer pair 0x710007ecb4/0x710007edac, 0x710007eba0 and 0x710007e7d8. Not in this batch: the default allocator getter (0x7100083990) and the string CRC-64 (0x7100001570). Generated tables call both through hand-written headers (`CStrId.h`, `CRntVector.h`), so renaming them needs those generators re-run, which needs the game files.

**How it was checked** (in a cloud session, which has no game files and no Clang 9):
- `rename.py --check`: 47 names, 0 problems. `decl_check --strict --base origin/main`, `struct_check`, `lost_matches` (none lost), `policy_check` and `gen_commands --check` pass. The tool tests pass (910 tests).
- Every source outside `src/lifted/` (9,528 files) was compiled syntax-only with the system Clang 18 and the project flags. The same 45 files fail on main and on this branch, for Clang 18 reasons that predate this change: layout static_asserts and `port/runtime`. So the renames add no compile error. Lifted files declare their callees themselves.
- `check.py --update` (no REGRESSION) has not been run, because it needs the game files. It runs in CI's `check` job once the runner is back.

**Reusable:** a function that a generated source reaches through a hand-written header's declaration can't be renamed until that generator emits the name. Before renaming a hub, grep `src/tables`, `src/clones` and `src/reflection*` for uses that have no local declaration.

**Name the string id and string pool functions (#616, 2026-11-23).**

**Name the string id and string pool functions (rename batch 4).** This is independent of #614. It gives 11 functions inferred names through `tools/rename.py`, each with its reason in `data/names.csv`. The names come from what our own matched sources and header comments say each function does.

- String id: `CStrId_Construct` (from a C string), `CStrId_ConstructFromRntString`, `CStrId_Destroy` (registered with `__cxa_atexit` for global ids).
- String pool: `StringPool_Bucket`, `StringPool_InitHeap`.
- String heap: `StringHeap_Init`, `StringHeap_Alloc`, `StringHeap_Free`.
- Pool buffer: `StringBuffer_Construct`, `StringBuffer_Assign`, `StringBuffer_Differs`.

The rename touches 211 hand-written files and changes no code. In `data/functions/`, only the 11 rows' `name` and `name_source` change.

**Held:** the pool's release (0x71000803a4), find (0x71000804f8) and insert (0x71000801e4). The generated `src/tables/strid_table_7100031894.cpp` calls them through `CStrId.h`'s declarations, so renaming them now breaks its compile. They can be renamed once `gen_tables.py` emits names and has been re-run, which needs the game files. The same limit applies to the default allocator getter and the CRC-64 (#614).

**How it was checked** (in a cloud session, which has no game files): `rename.py --check`, `decl_check --strict --base origin/main`, `struct_check`, `lost_matches` (none lost) and `policy_check` pass. All 9,528 sources outside `src/lifted/` were compiled syntax-only with the system Clang 18 and the project flags, with the same 45 failures as main, so the rename adds no compile error. `check.py --update` waits for CI's `check` job on the runner.

**Make 293 build-fail drafts compile by fixing their relative includes (#615, 2026-11-23).**

This touches drafts only. No built or counted code changes.

- 326 rows of `drafts/INDEX.csv` are graded `build fails`. That is 321 KB, the largest block of drafts that has never been diffed. 305 of them failed for one reason: an `#include "../../game_s2/UnkSpitSend.h"`-style path, relative to the `src/` folder the draft was written in. From `drafts/` that path points at nothing. Most came from lean batches (`lean-r2kg`, `lean-fam0a`, `lean-r2ki`, `lean-sib3`, `lean-sib2`) that wrote drafts directly, without going through `drafts.py add`, which rehomes includes.
- 302 files now have each such include rewritten to the same header's path from the draft's own folder (325 includes in all). No other line changes.
- Compiled with the project's Clang 9.0.1 and `buildcfg.cxx_command`: **293 of the 326 build** (283 KB). 33 still fail on real errors: a missing member, a wrong overload, or a header that only ever existed in `build/lean/scratch`.

Not done here: grading. `drafts.py grade --write` needs the original binary, so these rows stay `build fails` in the index until the owner's PC runs it (planned for tonight). After that, the registers-only ones go to `permute.py` and `equiv_test.py` as usual.

Reusable: a batch that writes drafts directly should go through `drafts.py add`, or at least rehome its includes the same way.

---
_Generated by [Claude Code](https://claude.ai/code)_

**Bring docs in line with the readable-matching metric and the port hold (#613, 2026-11-23).**

Docs clean-up, following the audit of 2026-11-14. No source, generator output or rule changes. Every tool in `tools/` is still referenced and tested, so none were removed.

- **Metric wording (owner, 2026-11-17, #560).** `README.md` and the status card text in `tools/status_card.py` still called hand-typed code the metric and said generated code "does not count". They now say readable, matching code counts whoever or whatever wrote it, and generated code counts once its text reads as source. The README card itself is regenerated by the merging session (`tools/status_card.py --write`). The README's list of generated directories gains `src/tables/`.
- **Boot path figures.** The PR template and `CONTRIBUTING.md` asked for `tools/progress.py --slice boot` before and after. They now ask for `--quality`, since the boot path has no priority while the port is on hold. The README says the same.
- **`drafts/README.md`** kept "unless the port needs it". It now says that exception no longer applies since the hold.
- **Section links.** `drafts/README.md`, `tools/batch/README.md` and `tools/equiv_test.py` pointed at `CLAUDE.md`, "Completion". That section is now called "Purpose and completion".
- **`docs/known_declaration_faults.md`.** Checked every entry against the tree with `tools/decl_check.py --symbol` and `--list` (2026-11-22):
  - Removed 13 wrong-type or wrong-parameter entries whose declarations now have the original's shape, or that have no hand-written declaration left: `fn_71011d9e90`, `fn_71010e655c`, `fn_7100362324`, `fn_710000f750`, `fn_71011a3574`, `fn_7100ef0cdc`, `fn_7100ef11f4`, `fn_7100004578`, `fn_71007616e8`, `fn_710076438c`, `fn_710014580c`, `fn_71010d4234`, `fn_7100ca7a64`, `fn_71001cde84`, `fn_71000e88c0`.
  - Cut the "could not move" lists to the symbols that are still declared in more than one file: 27 functions of 49 and 16 globals of 27.
  - Folded the seven-pass history into one paragraph (the journal has the details) and updated the counts to today's: 288 multi-file symbols, 626 extra copies, 1,121 definition-type differences.

Not changed here: `docs/HANDOFF.md`. Only the merging session edits it, and parts of it are out of date since 2026-11-17: the boot-path-first next steps, the hand-typed row, six port rows, the "Direction" section, and the open-decisions replay. A list of each stale part, with today's figures, is in the project thread for the merging session.

**Reconcile differing copies of shared types into headers or distinct names (#618, 2026-11-23).**

Follow-up to #617, done in the cloud while the self-hosted runner was down. It works on the type names that hand-written sources define with **different** texts. No function changes status, and every object is byte-identical.

| `tools/struct_check.py` | after #617 | this PR |
|---|---|---|
| names defined in more than one file | 717 | 460 |
| definitions beyond the first | 2,022 | 1,253 |
| names with differing texts | 493 | 336 |
| names with the same text everywhere | 224 | 124 |

Two operations:

- **Merging partial views (261 new headers).** Most differing copies are each file's partial view of one object: the same members at the same offsets, with different spans written as padding. Each definition was read as Clang lays it out (`-fdump-record-layouts`, plus a `sizeof` probe per field) and split into members from its text. Definitions were merged greedily (the most common text first) when they agree wherever they overlap. Agreement means the same declared type and name at the same offset, the same bases and keyword, and one virtual list a prefix of the other. Padding arrays count as gaps. The merged layout goes in `include/<dir>/<Name>.h`: the union of the fields, gaps written `u8 pad_0x..[..]`, sized to the largest copy. When one copy already holds the whole merged layout, its text is used as written. Each merged source loses its copy and includes the header. After the differing names, the same-text names that #617 could not move went through the same tool and `type_migrate`; most of them failed then because a member type was still local.
- **Separate names for separate objects (272 renames).** Where copies conflict, for example `UnkVec3` as three `f32` in one file and three `u32` in another, or `UnkOwner` with 40 different layouts, they are different objects that share a placeholder. The most common text keeps the name. Each other copy is renamed in its own file to `<Name>_<suffix>`, using the same unit-local suffix convention the tree already has (`_l308d0c`, `_ovb0122`, or the file's first function address). A byte-identical object also proves the type appears in no symbol. These names are still placeholders, not inferred names.

**What was left and why.** 336 names still differ. Most of these are conflicts where the type is in a mangled signature, so a rename would change a symbol. Others are a header copy that is a steering form (`union { s32 ref_count; }` against plain `s32 ref_count`), or two names for one field at the same offset (`sound` / `object`). Changing those needs edits to code, not just headers. Templates and specialisations were not touched. About 60 edits were backed out because they would have made a name worse under `struct_check --base` (a header's text differed from a leftover copy, or a rename changed a type in another copy's members) or under `decl_check` (a rename changed a declared result type).

**Method (reusable).** Every edit was kept only when the edited source's object file hashed the same as before (Clang 9.0.1, `tools/buildcfg.py` flags). At the end, all 9,769 sources, generated ones included, were rebuilt and compared by SHA-256 against #617's head: all identical. The scripts (`type_merge.py`, `type_rename.py`, `fix_worse.py`, `objhash2.py`) are in the project's shared folder, not in this PR. They could become a tool if this kind of pass is worth repeating.
