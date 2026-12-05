# Journal: session and batch log

History of the Phase 4 work, moved out of `docs/HANDOFF.md` on 2026-10-24 so that the handoff holds only
the current state. Since 2026-11-16 the entries come from pull request descriptions: a branch does not edit
this file; the merging session runs `tools/journal_sync.py`, which puts each merged pull request's "What this
changes" at the top of the "Session log" (newest first), and adds each matching finding worth reusing to the
index. Nothing here is edited after the fact except to fix a link.

**Three files.** A tracked file may not pass 1 MB, so on 2026-11-28 the entries through 2026-11-22 and the work
log by stream moved, unchanged, to [`JOURNAL_through_2026-11-22.md`](JOURNAL_through_2026-11-22.md), and on
2026-12-01 the entries of 2026-11-23 and 2026-11-24 moved, unchanged, to
[`JOURNAL_through_2026-11-24.md`](JOURNAL_through_2026-11-24.md). This file keeps the findings index and the
entries from 2026-11-28 on; search all three.

## Findings index

Matching findings worth reusing, by topic. Each line links to the entry that records it. A link to the session
log, or a "work log item", whose entry is not in this file means the same section of one of the older files.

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
- A base's trailing pad can go when the compiler already places every derived class's first member at the reflected offset (`gen_classes.children_aligned_after`); a memberless derived class larger than its base keeps it. Unreflected members come from what constructors write: a `"XXXX"` id replaced by each derived constructor is a name (`CFilter`, `CEvaluator`), a key string read under the debug table names a flag (`CComponent::draw_debug`). Freeing one blocker moves its functions to the next class up (session log, #840, #842).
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
- A `bool` set-up whose early-out returns the register it just tested (no `mov w0, #1` on that path) is `if (!x) return false; ... return true;`, not one `return true` after `if (x) { ... }` (session log, #857).
- A `switch` jump table is an `adrp`/`add` to the function's own `.rodata` with no symbol to name: an unchecked section relocation, so its function needs its relocation ceiling raised (session log, #848).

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
- A proved draft held on a declaration is often held by the weaker declaration on the other side, not by the draft: fix the caller's or header's (a 32-bit count where the loop runs 64-bit, a `void` where the definition returns `bool`, `void*` where callers pass strings and a flag) and the draft needs no cast; 12 of 71 placed that way, the other 59 need a layout batch (40), another declaration fix (7), or a closer look (3 not ready, 9 sent back) ([#862](#session-log-newest-first)).
- Steering forms that come out for free: of 310 empty barriers only 8 left every object unchanged; offset casts often do (843 hits down to 473), replaced by a typed member at the offset, existing or a `field_0x..` split from padding. They stay where the byte pointer drops alias information, where users read different types at one offset, or where the base is a generic type. Accept each edit only when `tools/objsame.py compare` prints UNCHANGED for the file and every includer of an edited header (session log, #647, #650, #651).
- A proved draft whose own definition is typed while every caller declares the function another way is promoted by moving the self type into a header under `include/`, putting the one declaration in the unit's header and casting at each call (#890, six); a draft that views a keyed or pointer array under a type of its own takes the callee's container type when the layouts agree, and the callers and the callee then share one declaration (#892, three); a draft that is a copy of a unit's source plus one function goes into that unit's file and is retired with `drafts.py absorb --write` (#891, seven). `equiv_test.py --drafts --prove-only --json` then a dry `drafts.py promote --verdicts` gives the held list in about two minutes, and `decl_check.file_problems` on the draft placed at its `src/` path lists every problem, not the first one (session log, #890 to #893).
- A held draft lands when its prototype of each callee copies the defining file's signature exactly (the tree's placeholder types forward-declared, a cast at the call), and when the callers' declaration of its own function is `void*`, the definition takes `void*` and casts inside; a local layout that duplicates a header's gives way to the header. 41 landed that way (10 proved, 31 functional); what still holds the rest is a per-class layout, a parameter count no caller settles, or a destructor that is a free function (session log, #905).
- A 12-byte forward that matches only with unused `u64` parameters is steering the tail call's scratch register; the register count is the real argument count, and the slot's matched overrides (or a callback type the tree already has) give the signature, with which it matches. A callee that ignores the singleton its caller passes, like its sibling, takes an unused `void*` and its caller then matches (session log, #897, #902).
- A function that registers a destructor with the exit handler through a free function declared under the destructor's label conflicts with the header's `~T` declaration (`decl_check --strict`): it waits for an out-of-line destroy function or a `decl_check` rule for destructors (0x7100103ef0, session log, #902).
- The function-local statics and guards of an inline helper (`UnkMaskOf<...>::All()`, `refl_GetStrIdTable`, `EnsureFilePathPool()`) cannot carry an address: a matched function that uses one needs its relocation ceiling raised, with the owner's approval, as its siblings already have (session log, #898, #902, #903).
- Since 2026-12-04 that approval is standing for two classes, run by the coordinator only: inline-helper statics and their guards (each symbol through one GOT slot, each slot at its own .bss address in the original, so the references name that many variables and no more), and the function's own switch jump tables once each is compared with the original's (entry count from the bound compare equals the emitted table, the original's bytes over that length identical, every target inside the function); no table bytes are tracked (session log, #915, #916; `docs/reference.md`, "Decisions made").
- Retyping a definition's parameter can change its code even with a `reinterpret_cast` straight back to the local layout (0x71001c9550 fell from 93% to 17.6%): re-grade after every draft-side retype, and where it changes the code copy the definition's signature into the caller instead. A held draft's conflict is settled from an `O` definer's prototype, `abi_facts` (argument count, result used) and the other callers; 48 landed that way (session log, #917).

**Names and batch runs**
- Inferred function names through the Message Batches API (`tools/name_batch.py`): one request proposes a name with one line of evidence or declines, a separate request that sees only the code, the name and that line judges it right, vague or wrong, and `apply` renames through `rename.py` only what was judged right on true evidence. Fixed role verbs (`_Destroy`, `_DestroyAndDelete`, `_InitStatics`); units without a class name take no prefix; a behavioural name for a function nothing under `src/` calls, with no string or reflected member in its evidence, is held. About 1,700 names at 2 to 7 cents a landed name (session log, #665, #678, #679, #683 to #707).
- Its guards for two workers on one ledger: an intent file before each create and `reconcile` for orphan batches, a lock around ledger, estimate and submit, verdicts recomputed before `apply`, the worst case priced at each request's own output limit (session log, #678, #687).
- What the audits of those names found: 1 of 80 sampled failed in the first rounds, 12 of 120 in a later one. A class prefix must be shown by `this`, the virtual table or reflection, never by the directory: a container's reserve, shrink, truncate, push-back or clear is not a method of the class whose unit instantiates it; a unit hinted `X::CParams` holds `X`'s methods; a helper called from several units belongs to none of them. A word the code does not show can still be right when it is the reflected member at the offset the function touches (session log, #694, #708).
- `tools/rename.py --revert <addr> --reason "..."` takes an inferred name back (the map row, the function list, every use in hand-written code); the reason lives in the commit and pull request, since the map keeps no history (session log, #685).
- View structs' placeholder members from reflection (`tools/member_batch.py`, `data/member_names.csv`): a member takes the reflected name only when the struct is a view of that class, the offset is exact and the type compatible, and `objsame` in exact mode proves every object unchanged. 759 members in 221 structs at about 2 cents a member; a 40-member sample all passed. About 170 members wait on their types, mostly string ids held as `UnkStrId`, `UnkStringData*` or `u64` (session log, #677, #680, #681, #682, #694).
- Candidate rewrites through the API (`tools/match_batch.py`), kept only when a local compile gives the original's bytes and relocation targets with every other function of the file unchanged: 67 matching functions lost a steering form (about 85 cents each) and 6 drafts matched into `src/` (about 4.40 dollars each), with 8 more matching drafts held on declarations. Thinking counts toward the output limit and a cut-off answer is lost whole (75 of 204 requests). The fixes that recur: a local view struct or an existing member for an offset cast, the unhook-and-release helper taking `(self, link)` for the barrier after it, a getter called twice for a "reload" barrier or `volatile` read on a lazily resolved handle; for registers-only drafts the loop index's type, where a value is first computed, a helper boundary, declaration order (session log, #689, #691, #700, #702).
- Lean batch costs after the `lean-worker` agent and project settings with connectors off: a worker starts at about 8,400 tokens (70,000 before), about 2.3 requests per graded attempt, $2.06 per matched KB. What costs most now: `declfile.py` runs past the shell's 120-second limit, and `prepare.py` does not hand a worker the function's existing draft (session log, #848).
- What predicts a match: a function's best `lined` score against matched hand-written functions (`similar.py`), AUC 0.71 over 10,063 attempts against 0.50 for size; among 1-4 KB functions the top fifth matched 49% and the bottom fifth 3%. `prepare.py --order nearest` queues by it, `--addrs` takes a ranking's CSV (session log, #900). The 1-4 KB pilot bore it out: 6 matches in 36 from the similarity sample, 1 in 35 from the random one; Sonnet $2.61 and Opus $7.02 per matched KB (session log, #902, #903).
- A small-tier lean queue (400 bytes or less) cannot come in under a per-KB cost line at any match rate once the easy functions are drafted: lean7's matches were 12 to 60 bytes, $11.62 per matched KB; take whole units of larger functions (session log, #897).
- Lean workers must not be able to grade with an edited grader: `tools/batch/lean/verifiers.py` lists the verifier files from their imports, `prepare.py`, `try.py` and `coord.py land` refuse a changed one, and `policy_check.py` fails a change set that touches a verifier together with `src/` or `drafts/` unless a commit carries a `Verifier-Change: <reason>` trailer. `try.py` grades a resubmitted text (comments and whitespace removed) once, without charging the budget; prior drafts go into each worker's context by default (session log, #899).
- Workers still edit through the shell (copies, in-place rewrites) against `worker.md`; check for it after a run (session log, #902).
- The M last mile (`prepare.py --from-src`, #911: a `NON_MATCHING(functional)` text already in `src/` as the start): 24 Sonnet jobs, 1 model match, $8.22 per matched KB, parked. The recurring causes: stack slots the original keeps apart and ours merges, a pointer walk where ours counts an index, a member's address kept in a register where the original reloads it (or the reverse), compare-chain order and polarity, the store order of adjacent fields. The permuter matched one of five `order` results for no model tokens, so run it on every registers-or-order result before a model retry (session log, #913).
- lean-w1, similarity-ordered Sonnet (40 jobs, 1-2.5 KB): 5 byte matches and 3 proved; showing each worker the prior draft made no measurable difference (3 of 25 at $1.11 per matched KB against 2 of 15 at $1.30). In each arm the function queued first matched. Its commonest blockers: a reload or re-check the original keeps and Clang folds (or the reverse), an address formed from a large member offset kept in a callee-saved register, a duplicated tail, one stack temporary more or less. Kit problems: `coord.py file` grades a draft where the worker's relative includes do not resolve (refile with `drafts.py add --replace`), `registers.txt` has CRLF ends that make `permute.py` skip each path, `coord.py land` leaves the old draft (session log, #914).
- Effort levels for `match_batch.py` (12 functions, K=4, 32,000-token cap): low kept 2 for $0.54, medium 3 for $0.81, high 1 for $6.12, with 7 of 12 high requests cut off at `max_tokens` ($4.55 of the $6.12); the default is now medium and every step reports truncation. A candidate that casts a member's address to an item pointer and indexes it is an offset cast in disguise, which the screen does not report (session log, #853).
- What the compile keeps is not what a reader keeps: about one matching candidate in five only moved the steering form. The screen must refuse, or the reader reject, a byte-array member with a made-up size, an empty struct invented as a member's type (not refused yet), the offset moved into integer or pointer arithmetic or an index on a cast pointer, a second view of a struct the file already defines, a `reinterpret_cast` hidden in a member function, signedness casts in place of a barrier, and invented descriptive names for new view members (session log, #691, #700, #702).

**Tools and checks**
- One `check.py` at a time per cache directory: `build/check/<version>/check.lock` (`tools/dread/runlock.py`); a second run waits and names the holder, exits 3 after `--wait` minutes, and takes over a dead holder's lock; `verify.py` holds the lock across its steps (session log, #646).
- `decl_check.py --base` reads the base tree with today's names for every function named, renamed or taken back since the base, so a rename or a revert alone is never a new symbol (the defect reached `main` with #708) (session log, #709).
- The emulator test of reorderings broke in each adversarial round (alias offsets taken only from displacements, then an address formed with `add`, a directly addressed global, a void IR result whose callers read x0); a function whose address is stored in data has an unknown `ret_used`. Static proofs hold up better: the renaming walk, and the symbolic proof for order pairs (`equiv_test.py --symbolic`, off by default). Their lessons: an instruction outside the explicit tables is no proof (capstone reports no flag access for `cfinv`), commutation only for plain same-shape register operands (no lane index), register write-back makes a new base, a reference into the function's own body is refused (session log, #838, #844, #846, #847).
- Vtable references by class name are checked only where every reference agrees on one table address from at least 3 files and the table has a vtable's shape (`data/vtable_addresses.csv`); a table reached by several placeholder names (29 names on 8 tables) is a naming finding (session log, #841).
- A tool that copies into `orig/` must resolve links first: through a worktree's `orig` junction, `setup.py` deleted the main checkout's dump; `verify.py` keys on `check.py`'s exit status, not its lines (session log, #845).
- Two placeholder types for one object, or a declaration typed from one caller's cast, hold a byte-matching draft: one layout header and the declaration the callers' registers show (a caller that leaves x1 untouched forwards it) land it (session log, #843).
- A regular expression that alternates thousands of names is tried branch by branch at every position: `decl_check.SYMBOL` (about 1,800 names) made one `Report` of the tree take 160 to 190 s and `drafts.py promote` over an hour; a word lookup in a set (`decl_check.SymbolPattern`, single-word names only) finds the same matches in about 1.8 s, and a per-file scan memo makes a second `Report` rescan only changed files (session log, #860).
- A batch promotion of proved drafts: `equiv_test.py --drafts --prove-only --json`, then `drafts.py promote <files> --verdicts <json> --write`, then `decl_plan.py --grown origin/main --write` with `hub_migrate.py --plan` for the declaration copies the moved files bring, then `equiv_test.py --write` on the moved files; `decl_plan.py --write` writes to the shared `build/decl_plans/`, so copy its plan out before another worktree overwrites it (session log, #860).
- Proofs, rounds 5 to 7: a structure load or store's post-index by an immediate is a write-back (capstone gives no operand for it); a self-reference check must follow addresses computed from `adr`/`adrp`, and refuse a near constant stored to memory or passed to the function's own entry; `ret_used` over a call cycle is a least fixed point (a provisional False made answers depend on query order), and the indirect-target floor applies to every function whose result flows to an indirect target's return, not only to the one asked (`abi_facts.py --check-result-used`) (session log, #851, #852, #854).
- A proof and the emulator test that disagree are worth reading at the event level: at 0x7100d55920 the original's run copied bytes from callee-saved save slots (which no C code defines) into a stack object passed to a call, and the window of a call argument did not skip undefined bytes as memory did. Any path that marks a value undefined must be skipped everywhere a comparison reads it: memory, results, call arguments (session log, #858).
- A `fail` verdict on a `NON_MATCHING(minor)` function means the mark's reason is wrong, not that the test is: the five main-menu set-ups "differing in epilogue scheduling" returned true where the original returns the null it tested, and matched once fixed (session log, #856, #857). `equiv_test.py --prune` takes out rows of functions that now match; `check.py` warns `EQUIV-PRUNE` (session log, #859).
- Iterating a `frozenset` of strings follows Python's per-process hash seed: `refl_families.py --census` attributed functions to a different first placeholder from run to run; walk names sorted and sort placeholders as a total order (session log, #855).
- Agent deny rules are glob patterns over the whole command, so they depend on argument order; `tools/hooks/bash_guard.py` tokenizes compound commands and reads git's and gh's own arguments, and is a convenience against mistakes, not a security boundary (session log, #849).
- A draft file that is a copy of its whole unit must not be promoted: it would define every matched function of the unit twice, and only `check.py`'s `DUPLICATE` noticed afterwards (0x7100fc39b0); `drafts.py promote` now holds such a draft, naming the functions `src/` already defines, and the one function belongs in the unit's file in place of its declaration ([#862](#session-log-newest-first), [#863](#session-log-newest-first)).
- A permuter pass over every registers-or-order minor (`permute.py --minor`, 1500 tries each, 4 jobs, about 1.7 hours): 319 tried, 32 matched, 17 kept; the 15 declined matched only as steering text (single-use temporaries, a yoda comparison, `1 - 6 * -i`, negated constants, `^ 1` for a negation, an empty `if` arm, a switch as an if chain, a local assigned twice, a ternary folded into an argument) and stay minor. The winners were the order of two statements or declarations, operand order in a test, a `bool` local as `u8`. Two kept texts matched again in the plain spelling (`!actor`, `field_0x30 == nullptr`); one did not (`data + count != it`), so respell by hand and recompile before trusting the tool's odd spelling ([#864](#session-log-newest-first)).
- The permuter over the registers-or-order drafts after a regrade (213 tried, 1,500 tries each): 11 matched, 4 of them only as steering text (a member stored twice through a temporary, chains of `tmp` booleans or negations, a dead reassignment) and dropped; the kept ones moved one line, swapped operands, tests or case groups, wrote out a compound assignment or inverted an if/else. A regrade first: 20 rows had drifted, 6 broken by a header change (session log, #898).
- A `NON_MATCHING(minor)` mark with no row in `data/equivalence.csv` is invisible to the tiers; `check.py` now prints `EQUIV-UNJUDGED` (330 on 2026-12-02; a warning). In `match_batch.py` the worst case stays the whole output cap (the only hard bound) and the `likely` figure uses measured shares of the cap by effort (low 5%, medium 25%, high 65%) ([#863](#session-log-newest-first)).
- Drafts rot as headers move: a regrade of `drafts/INDEX.csv` found 235 rows that no longer build (43 before), mostly a callee or type the draft declared itself that has since moved to a shared header or been renamed; 11 drafts that pass `equiv_test.py` are held on a declaration with other types than the tree's. `permute.py --drafts --iterations 3000` over the registers-only drafts matched 0 of 308 tried (49 closer): a draft an earlier permuter run left does not yield to a longer one (session log and pull request, #710).
- A "same behaviour" mark is a claim, not a check: of the 54 any-kind fails among the unjudged minors, 13 were real differences from the original (fixed in #871, session log).
- `equiv_test.py --minor --unjudged` judges every non-matching function in a file that has any minor mark, so major functions in such files appear in its output (session log, #871).
- `permute.py --out DIR` keeps a second run from overwriting the first's `results.json` and matches (session log, #870).
- The emulator test's harness faults were mostly in the tool, not the code: of 54 any-kind fails, 38 were harness faults (recursion, a stack object's extent, the x8 result, read-only data, overloads by bare name, IR aliases, sort instances), fixed class by class with tests of hand-assembled words (session log, #872). Under rules 8, 71 of the 336 minors with no registers-or-order difference `behave`; no earlier pass was lost (session log, #874).
- `equiv_test.py --write-from` records every verdict in the file it is given and does not check digests: filter a dry run's JSON to `behaves` before recording it (session log, #874).
- `equiv_test.py --rejudge` without `--survivors` skips a row that is neither registers-or-order nor currently `behaves`, so `--rejudge --write` drops it (0x71001d48cc): judge it alone and record it with `--write-from`. One function can take 12 to 19 GB while judging; four judging processes at once exhausted memory, and two at a time needed a shard resumed from its `.jsonl`; 471 rows took about 95 minutes in 4 shards, two at a time (session log, #876).
- Rules D and H (unset stack bytes, stores to the returned object) cleared none of the 32 rules-8 fails and no row needed either; what still fails is mostly virtual-call callee sets and vector-register arguments (class B) and the callee-write model (class G) (session log, #876).
- `match_batch.py` on the same 12 clean-pool functions: Fable 5.2 kept 3 for $0.81, Opus 5.5 kept 3 for $0.29, Sonnet 5.5 kept 1 for $0.09, hence the default `claude-opus-5-5`; `--budget` counts the whole ledger and the clean pool is over its `--cap`, so a submit passes both explicitly; `build` compiled each function's context to an object named for its file, a race under `--jobs 8` (session log, #875).
- A `behaves` verdict is only as strong as its mutants: only a rejected mutant counts as evidence, and of 146 rows 35 fell once the gate failed closed (survivors, or a body with too few buildable mutants). A mutant whose new instruction words are not in `build/port/pcode_cache.pickle` comes back "no P-code", so `ensure_pcode()` lifts them first; a function defined as an alias of a libc++ template's instance has its body in the libc++ headers (session log, #886).
- A proved function's emulator cross-check can run away (0x710014d9e8 grew past 18 GB in 8 minutes under rules 10): bound it by process memory and by time with a watchdog thread, because a time budget checked only between runs never fires; the row stays `proved` on its proof (session log, #886).
- A harness fault can look like a source difference: the strict mode empties `pcode_emu.MODELED`, so a C library call such as `strcmp` rewrites all memory and a pointer the original's compiler reuses across it looks reloaded (class G); an object's extent cut by an unrelated local, a stack slot reused for a second object, an out-parameter fill wider than its object, and an equal-content literal placed by content are the other new ones (session log, #885).
- `equiv_test` resolves a member's address from the `// fn_<addr>` comment beside its declaration (`asm_labels.scan_members`, own source then headers) and a clone instance's from the explicit instantiations in `src/clones/` by template arguments compared by value, and runs an out-of-line copy of an inline helper in place where the original inlined it; eight names still need a one-line annotation each (session log, #884).
- A candidate's text is screened by one shared definition of the forbidden spellings (`tools/dread/forms.py`: `__asm`, `_Pragma`, directives other than a project include, digraphs, trigraphs, raw strings, digit separators, `// build-flags:`); a raw string or a digit separator hides everything after it from the comment masking. `tools/dread/limited.run(cmd, timeout)` runs any untrusted compile with a time limit and kills its process tree (session log, #881).
- `tools/fnlist_check.py` guards the denominators: no address, size, row or `L` flag of `data/functions/` changes unless the generator or its inputs do (hosted), and each equals what the generator derives from the dump (self-hosted; `--derived` regenerates in about 75 s); the 654 commits of its history showed no change after the first generation (session log, #880).
- `asmdiff.symbol_address` maps a name to an address only by a whole `fn_<addr>` identifier or a whole tag ending in `_fn_<addr>`: the strict last-component rule would unmap 9,717 matching template instances; `check.py` warns `NOTE-STALE` for a note on a function its own file matches (session log, #883).
- The six libc calls whose effect is known (`strcmp`, `strlen`, `memcmp` write nothing; `memcpy`, `memmove`, `memset` write only their destination) run as the C library does under the strict test, on both sides, and are not numbered among the calls (`LIBC_EFFECTS`, RULES 11); that rule alone made two `behaves` rows inconclusive, because a copy whose length comes from an unknown call or from random memory now runs past the access bound. Four more harness faults failed functions that behave: an out-parameter fill wider than its object, an escaped object's extent cut short by an unrelated local, an empty literal anchored to another table's string tail, and a self-call comparing argument registers the function never takes (`_IR_SKIP` could not strip `dereferenceable(N)`) (session log, #888).
- The memory growth of a proved function's cross-check (0x710014d9e8, about 0.5 GB per 15 s) is not live Python objects: tracemalloc counts 1.1 GB in a 4.5 GB process, the kept machines and stack sets stay small, and the cause (transient allocations, fragmentation or native memory) is not found; the bound keeps the row `proved` (session log, #888).
- The digest of a verdict row ("a2") covers every read-only range its function's relocations reach, by bytes and by how the function reaches it, and the ranges those point into; an unnamed target (a jump table) reaches to the next named symbol, the next relocation target in its section or the section's end, so it can only change more often, never less. `equiv_test.py --restamp` moves "a1" rows to "a2" and refuses a row that matches no format of the current code. The verdicts are judged again nightly and on a changed row by `tools/equiv_audit.py`: a worse fresh verdict fails, a `tested` or `behaves` row that comes back inconclusive gets one more pass at twice the budget, and a `proved` row has no allowance (session log, #889).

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
- A long `--minor` judging run (hundreds of functions, about 2 hours) is run in parts: `equiv_test.py --minor --shard K/N` splits by a hash of the address, so the parts stay disjoint whatever each skips; give each part its own `--work` and `--json`, which also writes a `.jsonl` as each verdict is reached, and restart a stopped part with `--resume` on that file (session log, #865).
- `fakematch.py --ratchet --base` (hosted `policy` job) fails when the total of uncommented barriers or uncommented `goto`s written in hand-written sources rises: a total, so a function moved between files carries its forms without failing; calls of a helper that carries a barrier are not counted. `--unneeded-barriers` found 2 of 228 barriers removable; a barrier's comment is written from a compile without it, diffed function by function (session log, #895).
- `check.py` prunes cached results whose source is in no worktree, not on `origin/main` and not in this checkout, and `progress.py` counts a cached result only when this checkout has its source: other worktrees' objects had leaked into the names and fuzzy figures. `equiv_test.py` holds `data/equivalence.csv.lock` while it rewrites the table. `policy_check.py --push` (the pre-push hook) and `--commits` check every blob a range adds, so content added and later removed is caught (session log, #896).
- A P-code constant comes from Ghidra as a signed long; the emulator's `read` must mask it, or `INT_RIGHT` of -1 (64-bit `bfxil #0`) copies the whole register (session log, #896).
- `equiv_test.py` kept every judged function's emulator runs until the process ended (14 to 17 GB over a few hundred drafts); `release()` drops them once the verdict is recorded, and memory returns to about 1.25 GB after each function. One function can still hold several GB while judged; a per-function bound is open (session log, #901, #904).
- An any-kind sweep of the drafts, smallest first: of 592 judged (up to 452 bytes) 139 `behaves`, 79 fail, 374 inconclusive, mostly on coverage; 70 landed as functional and 60 `behaves` were refused by promote on declarations. A verdict `--resume` carries over keeps its `drafts/` path, and `--write-from` records only `src/` rows, so re-judge moved files on their `src/` paths (session log, #901).
- The detection of an offset cast lives in `tools/dread/forms.py` (`offset_forms`), so a new form there changes three things at once: fakematch's report, the batch screen's refusal, and `progress.py`'s steering count and so the headline (a cast of a member's address, then indexed or offset, moved it from 18.23% to 18.21%) (session log, #867).
- `equiv_test.py --prune --write` reads statuses from `data/functions/`, so before `check.py --update` it takes out the rows of newly promoted functions (still U there): write rows with `--write-from` after `check.py --update`, or prune only after it. A sweep's `behaves` is not stable: 1 of 57 came back inconclusive on coverage when judged again in place, so judge each landing again on its `src/` path (session log, #909).
- Twin re-harvest: of 4,183 U functions ranked against matched ones, 25 hand-tried in the 0.95-and-over band landed 18 (72%); machine transplants of 180 twins at 0.80 to 0.95 matched 0 (the best reached 82.8%), and different-size pairs do not transplant. Clang 9 stops inlining a helper once it has two callers in one TU, so a twin's body is never copied as a second static inline helper: move it to a header used once per TU, make it a template over the constant that differs, or write it twice in the same file (session log, #907).
- `fakematch.py --duplicates [--normalize]` ranks repeated statement blocks (an inlined helper never written once) within a directory of `src/`; advisory, exit 0; it does not see repeats across directories, between `src/` and `include/`, or inside macros (session log, #908).
- `equiv_test.py --max-memory-mb 6144 --max-seconds-per-function 1200` judges in a supervised worker process, measures its whole process tree, kills it at a limit and goes on with the next function; a limit verdict is `inconclusive`, never written and not resumed. The memory goes to `hardened_rounds` (about 1,040 kept runs of the original for one function, about 3 MB of events each, plus allocator retention), which an in-process object count would miss (session log, #912).
- The bounded sweeps of 2026-12-04: 304 unjudged drafts gave 6 `behaves`, 265 unjudged minors 4 `behaves`, 35 fail (31 relabelled major) and 218 inconclusive; a band not worth sweeping again. Of the minor fails, 18 differ only before a point where the original itself faults and 13 differ in a value. Start a `--minor` sweep only once the tree is settled (`drafts.py promote --write` moves files while it runs); a sweep wrapper under `build/` must take the repository root from the worktree, since `build/` is a junction and `__file__` resolves to the main checkout (session log, #918).
- `drafts.py promote` keeps only its last `equiv.json`: re-judge the promoted `src/` files with `--any-kind --json`, five at a time, and record with `--write-from`. A `baseline.py save --all` taken while editing mixes the states before and after: baseline each edit on its own before making it (session log, #917).
- `check.py` verifies a function's own switch jump table against the original's (151 references) and a sound subset of inline-helper statics and guards (610 references to 83 objects, recorded in `data/inline_statics.csv`). A static stays unverified when several symbols or a named global share its original address, or when one function names it. A branch whose matched functions name a function-local static must merge `main`, run `check.py --update` and commit `data/inline_statics.csv` (and `data/reloc_ceiling.csv`), or CI fails with a `STATIC` "not recorded" line. 345 original addresses are named by several distinct guard or static symbols (mostly the id statics and guards of the MOVEMENT, AI and LIFE reflection kinds, written as many helpers or instantiations): one helper each would let them verify (session log, #922).
- A function's own local statics, unlike an inline helper's, have local binding and so no class of their own in the ceiling rules: a byte match whose unchecked relocations include them waits on the owner (0x710049a664, held in `drafts/`; session log, #928).
- For a function of 4 KB or more, trymatch's percentage misleads (a 2-instruction shift left 29.4% beside 99.9% of opcodes in order); the aligned opcode diff (SHAPE) is the measure. Run `equiv_test.py` early: it exposed a float argument the decompiler's view drops, and two NaN-polarity errors. Four large functions cost $7 to $10 each to get within a junction of the original; none matched (session log, #924).
- A local of an inlined helper sits at the top of the caller's frame, so a temporary that is high in the original's frame was probably built in an inline helper; a local in a block of its own frees its slot for a later one; a flag the original compares as stored is a `u8`, not a `bool`; `--any-kind` compares every float register set at an indirect call (session log, #923). A node insertion inlined into a copy loop matched once it was a member taking key and value by reference, which fixed where the value's address forms and removed two barriers (session log, #921).
- Lean waves by `lined` rank (byte matches per 40 jobs): 7 in 0.56 to 0.62 (#925), 4 in 0.52 to 0.5755 (#928), 2 in 0.487 to 0.52 (#931), at $1.17, $1.74 and $5.51 per matched KB; ordering by prior-draft similarity matched 0 of 20 (#927: four of the top eight differ only in where function-local statics sit in the original's .bss, which no source form changes; the rest are register and stack-slot sharing). In wave 2, 6 of the 7 matches named inline-helper statics and needed ceilings (session log, #925, #927, #928, #931).
- Lean kit (#929): `coord.py --ended` rebuilds a worker's missing result from try.py's count (requeue once, then give up); a draft keeps its unit-named file through filing and `promote`; `prepare.py --order given`; a malformed `drafts/INDEX.csv` row is refused at read. `--order given` and the file naming held in wave 5; `--ended` and the filed-grade lines were not exercised (session log, #931).
- `equiv_test.py` models `__cxa_guard_acquire`, `__cxa_guard_release`, `__cxa_guard_abort` and `__cxa_atexit` in the emulator, gives each guard both states and a lost race, and puts these inputs after each round's key sweep (before it they used up the budget: 95% coverage fell to 65%). A function with an unresolved static is `inconclusive` at once. Rules 12 apply only to the guarded rows; `data/equivalence_kept.csv` lists the addresses whose rules-11 rows stay current (session log, #930).
- Permuter sweep over 554 registers-or-order candidates (98 minutes, 12 jobs): 17 matched, 4 readable enough to keep; starts of 10 or more differing instructions cost over half the wall time for no kept match, and match by adding temporaries. `permute.py --write` aborts with "no body found" on a batch holding a special-member definition (session log, #932).
- `__attribute__((flatten))` is the documented way to inline `CRntVector::GrowAt` (Clang 9 will not on its own), as in 0x71007a7c40 (`src/game/CCutsceneComponent/CCutsceneComponent_UpdateActorFlags_l7a7c40.cpp`, #931); `fakematch.py --list` reports it.

## Session log (newest first)

<!-- journal_sync: through db936e36b94482e83d52bb1c669701605bcba586 -->

**equiv_test: model the guard runtime and reach guarded local statics (#930, 2026-12-05).**

`tools/equiv_test.py`'s emulator test can now judge functions that hold a guarded local static (a function-local
`static` with a non-constant initializer, which the compiler wraps in `__cxa_guard_acquire` / `__cxa_guard_release`).
Before, such a function either stalled, ran only one side of its guard check, or never reached the code behind it.
The renaming walk, the symbolic proof and the `proved` verdict are untouched.

- **The guard runtime is modelled** (`tools/pcode_emu.py`: `RUNTIME_CALLS`, `Machine.runtime_call()`).
  `__cxa_guard_acquire` reads bit 0 of the guard byte. It returns 1, meaning "initialize now", when the bit is
  clear, unless the input makes it lose the race. `__cxa_guard_release` sets the byte, `__cxa_guard_abort` leaves
  it clear, and `__cxa_atexit` returns 0. The same handler serves the original and the draft, and it is fed the
  same input. The machine also logs each guard check (a load-acquire of the guard byte), each acquire and each
  release, so the input search can see which guards a run touched.
- **New inputs** (`guard_addresses()`, `guard_inputs()`, `race_inputs()`, and `flips()` inside `more_inputs()`).
  For each run that checked a guard, the search adds inputs with the guard clear and with it set, each acquire
  losing the race, and each guard clear again after its release. These go in at three points:
  - from the first bases;
  - after each round's key sweep, never before each base's sweep (see "The coverage drop" below);
  - in a last pass over every kept run that touched a guard, newest first, until no run is kept, time runs out
    or the search is done.
- **An unresolved static is judged first.** A function whose own static has no address in the original (the lift
  cannot resolve it) is now `inconclusive`, with reason `unresolved <name>`, before any input runs. Before this
  change it ran the whole search on a value neither side could read.
- **RULES 12, raised only for the affected rows, failing closed.** A row judged under an older rules number is
  current only at an address that `data/equivalence_kept.csv` (new; `rules,address`, metadata only) lists with that
  number. It lists the 852 addresses whose rows were under rules 11 when the rules were raised and whose original
  neither calls the guard runtime or `__cxa_atexit` nor makes a load-acquire. A rules-11 row anywhere else, including
  a row that does not exist yet (say, judged by an older copy of the tool on a branch that is then rebased), is
  stale. `rules_current()` reads the list; `check.py`'s stale-verdict check, `current()` and `addresses_with()` all
  go through it. `check-local.yml`'s `DECOMP_PATHS` names the new file. (The first version of this pull request
  listed the 96 affected addresses instead, a denylist that let an unknown address through; review finding 1.)
- **The 65 proved, behaves and tested rows among the 96 were judged again and written** (below), and the four that
  lost `behaves` went back to `drafts/`.
- Tests:
  - `tools/tests/test_equiv_guards.py` (13, new). Besides the model and the inputs, it has negative regression tests
    (review finding 7). Each of these drafts comes out `fail`: one that ignores acquire's result (caught only by the
    lost-race input), one that skips the release, one that calls another function in acquire's place, and one that
    skips the `__cxa_atexit` call.
  - In `test_equiv_test.py`, two tests of the allowlist. A new rules-11 row at an address not on the list is stale,
    and the tracked list leaves out a function that uses the guard runtime. Two older tests assumed that the
    previous rules number is `RULES - 1`; they now use `RULES - 2`.
  - The full `tools/tests` suite passes (2425 tests).

**Land four permuter matches from the 2026-12-05 sweep (#932, 2026-12-05).**

A compute-only permuter sweep (tools/permute.py, no model drafting) over every registers-or-order near-match, landing the matches that still read as source.

**List.** 562 candidates: 367 functions in src/ (marked NON_MATCHING minor, functional or major, whose compiled difference from the original is registers or order only; generated sources skipped) and 195 `registers or order` rows of drafts/INDEX.csv. Run with the default 1500 tries per function, 12 jobs, in batches of 48 ordered by fewest differing instructions. The whole list finished in 98 minutes of wall time (57,500 CPU seconds in the workers); the 3 hour cap was not reached, so nothing is left untried. 8 candidates were skipped by the tool (an alias of a libc++ sort template, an empty constructor body, or no body found); 554 were tried.

**Landed (4 functions, all from src/ NON_MATCHING(minor), now status O).**

| Address | Size | File | Differing at start | Tries |
|---|---|---|---|---|
| 0x710011ec5c | 56 | src/flag_id/fn_710011ec5c.cpp | 2 | 84 |
| 0x71006c083c | 144 | src/game/CSluggerSpitAttack/fn_71006c083c.cpp | 2 | 127 |
| 0x7100079ed0 | 216 | src/game/UnkTU54/fn_7100079ed0.cpp | 4 | 106 |
| 0x71009b699c | 312 | src/game/CSideEnemyMovement/fn_71009b699c.cpp | 9 | 20 |

Each change is a moved declaration or statement, an if/else with its arms exchanged, or one operand read hoisted. Their rows in data/equivalence.csv were pruned.

**Matched, not kept (13).** The permuter matched 17 functions in all. Thirteen were reverted because the text needed throwaway temporaries, a duplicated read, negated operand pairs, a retype or a rewritten loop condition that no developer would write. Six were drafts (0x7100e911c8, 0x71007af5cc, 0x710035d5c4, 0x710112a558, 0x71009da234, 0x7100b23090), so nothing was promoted. Seven were src/ functions (0x7100216568, 0x7100077c70, 0x710012b7f0, 0x710007cee4, 0x7100100088, 0x710007f050, 0x71001d0638); 0x71001d0638 also matched only by changing a shared helper, which the tool will not write into src/. They stay NON_MATCHING and the matched texts are only in untracked build/permsweep/. Nothing is held on declarations or relocations.

**Yield** (tried / matched / closer but not matched, by differing instructions at start):

| Start | Tried | Matched | Kept | Closer only |
|---|---|---|---|---|
| 1 to 2 | 116 | 4 | 2 | 1 |
| 3 to 4 | 75 | 3 | 1 | 11 |
| 5 to 9 | 141 | 4 | 1 | 25 |
| 10 to 23 | 134 | 5 | 0 | 65 |
| 24 or more | 88 | 1 | 0 | 48 |
| Total | 554 | 17 (3.1%) | 4 (0.7%) | 150 |

Matches came within 1500 tries, usually fewer than 700 (one at 1358), so a larger tries cap on the near end is unlikely to pay. Matches that survived the readability cut all started at 9 differing instructions or fewer, and the tail at 10 or more cost over half the wall time for no kept match. Starting texts with a larger difference match by adding temporaries, which is not worth landing.

**Reusable.** The candidate probe and driver are untracked under build/permsweep/ (cands.py uses permute.py's own registers-only test, drive.py runs batches). permute.py's `--write` aborted its write-back with `ValueError: no body found` in two batches that held a special-member definition (0x710007cee4, 0x710007f050); the matches were still in each batch's output directory. `check.py --update` ends with no REGRESSION, DUPLICATE, RELOC, STATIC failure, REFS or UNCHECKED line; the 8 EQUIV-UNJUDGED warnings are the ones already on main.

**Lean wave 5: 2 byte matches, 26 drafts; the lined ranking runs out below 0.52 (#931, 2026-12-05).**

Lean batch lean-w5 (2026-12-05). It ran 40 one-function Sonnet jobs on status-U functions of 1,024 to 4,095 bytes, with these settings:
- one arm, with prior drafts shown;
- a budget of 3 graded attempts;
- `--ghidra`.

It is the first run on the kit fixes of #929, and it continues down the `prepare.py --order nearest` (`lined`) ranking from where wave 4 (#928) stopped.

Selection: the candidates were all U functions in the size band on this main, less:
- every function attempted in waves 1 to 4;
- the addresses held by #905 and #909;
- drafts under `drafts/game/UnkTU210`;
- the 11 drafts #917 still holds;
- #924's probe functions and helpers, and 0x7100e68844;
- drafts whose kind is registers or order (a permuter sweep is working those on another branch) or match.

That left 1,032 candidates. They were reranked on this main. Since wave 4's four matches all came from functions with no draft or a draft below 60%, the 40 were taken in ranking order below wave 4's last score (0.5206), skipping functions with a draft at 60% or more. That skipped one function, 0x710115d410 (70.5%).

The 40 ran from `lined` 0.5198 to 0.4871: 54,524 bytes in 38 units, 21 with a draft. They were queued with the new `prepare.py --order given`.

**Landed in `src/`: 2 byte matches, 2,196 bytes. No registers-only result.**

| function | bytes | file | rank, `lined` | prior draft |
|---|---|---|---|---|
| 0x7100ae8eb0 | 1,160 | `src/game/UnkTU1646/UnkTU1646_AddMinimapArea_lae8eb0.cpp` | 9, 0.5153 | 39.1%, control flow (retired) |
| 0x71007a7c40 | 1,036 | `src/game/CCutsceneComponent/CCutsceneComponent_UpdateActorFlags_l7a7c40.cpp` | 24, 0.5010 | 0.4%, calls (retired) |

- Both matched on the first attempt.
- 0x71007a7c40 is marked `__attribute__((flatten))`, so that `CRntVector::GrowAt` inlines. `fakematch.py --list` reports it. It is kept: `include/base/global/CRntVector.h` documents exactly this for `GrowAt` (Clang 9 will not inline it on its own), 122 sources follow it, and the function carries the one-line comment.
- Neither landed file copies a declaration that needs moving: `decl_plan --grown` planned nothing, and `decl_check --strict` is unchanged.

**Drafts.** 38 jobs ended as `differs`. Filing (`from` = `lean-w5-20261205`) kept 26 new drafts and kept the earlier draft for 11. The closest:

| function | filed | difference |
|---|---|---|
| 0x7100dcc404 | 96.9% (was 1.2%) | operations |
| 0x7101189e6c | 90.1% (new) | operations: two locals share one stack slot (frame 0x50 against 0x60) |
| 0x71008be4e0 | 88.3% (was 37.0%) | operations |
| 0x71009906ec | 80.1% (new) | calls: one call or static-guard initialisation fewer |
| 0x7101187000 | 63.8% (new) | operations: two globals reached through one shared base register |

- 0x71006b3904's final text did not compile when filed (`FILING FAILED`), so its earlier 5.9% draft stays.
- `drafts.py build-check --base origin/main`: breaks 0, repairs 0, no new draft fails to build.

**Lean kit: rebuild a missing result, count filing's grade, keep unit-named files (#929, 2026-12-05).**

Six kit problems the lean-w2 and lean-w3 runs met (#925, #927, "Kit problems met"), fixed in the lean kit and `tools/drafts.py`, plus the permuter's missing closer text. Tools only: no `src/`, no `drafts/`, no `data/`. The second commit takes the review's follow-ups.

**1. A worker that ends without its result file.** The coordinator passes `--ended` (on `record`, `wave`, `land` or `file`) to say that every worker it started has returned. Without the flag a `running` job is left alone, as before, since a background worker may still be at work. With it, each job still `running` that has no `build/lean/results/*.json` is handled from try.py's count (`build/lean/attempts/<addr>.json`):
- **Rebuilt.** The job is folded in and printed as `RECOVERED 0x<addr>: ... <outcome> <best>% after N graded, file ...`.
- **Outcome.** It is the grade of the last graded run, the run of the file try.py saved. A match followed by a differing run is `differs`.
  - `match` only when that last run matched and the file is the job's own (`own_draft`).
  - Otherwise the last KIND's `registers` or `order`, else `differs`.
- **`file`.** Set only when it is the job's own file, so `file` never refuses it.
- **Never counted.** A job try.py never counted is requeued once (`REQUEUED`, counted in the entry's `requeues`). The second time its worker ends that way, it is finished as `failed` (`skipped`, best 0; `GAVE UP`), so it cannot be handed out forever.

try.py now keeps the file it last graded in its count. COORDINATOR.md says when to pass `--ended`: every `wave` after one whose Agent calls all came back, and `land` and `file` after the last wave. It also says never to pass it while any worker may still be running. worker.md now says the result file is the last required step of each function.

**2. An ungraded final text is miscounted.** `coord.py file` keeps each filed row's grade in the queue entry (`filed`). It prints each row whose filed grade differs from the worker's outcome (`FILED GRADE DIFFERS ...`, with "promote it" for a match). These rows are reported apart, never in the headline counts:
- `coord.py stats` lists them under `filed_grade_differs`, the matches among them under `filed_as_match_not_landed`, and the counts with filed grades taken under `status_with_filed_grades`. Its status and attempt counts stay the queue's, as before.
- `usage.py` prints "filed as match, not landed" on a line of its own.

**3. Promote names the landed file `fn_<addr>.cpp`.** Every draft was filed as `fn_<addr>.cpp` by `drafts.add`, so promote had no other name to keep. Now:
- `drafts.add` keeps a source's name when it is named for its unit and the address, as workers name one (`<Unit>_<What>_l<last six digits>.cpp`, `drafts.unit_named`).
- `coord.py file` stages the worker's text under that name. A name still holding `<What>` is not kept.
- `promote` lands a draft under its own name in the folder it already picks (`drafts.landing`). When a file of that name is already in `src/`, it holds the draft. It never puts a second file beside it, which would define the function twice.

**4. usage.py and the coordinator's transcript.** The coordinator's transcript is now recognised: either its first message naming a queue function is `coord.py wave`'s JSON (an `"addrs"` list), or it calls the Agent/Task tool.

What the stop line counts, before and after this PR: the same. It reads `usage.summary`'s `usd_per_kb`. The numerator is the API-equivalent dollars of every transcript tied to the queue, including the coordinator's whenever its transcript names the queue's functions, exactly as before. The denominator is the KB of the queue entries whose `status` is `matched`, as before. A job's status is set by the worker's result and by `land`'s regrade. Two kinds of entry are not added to the denominator:
- a draft that `coord.py file` graded as a match but that is not landed. It keeps its queue status, as before.
- a match rebuilt by `--ended` (`RECOVERED`). Such a job would have stayed `running` before this PR. It enters the count once `land` has graded it again (`regraded`).

Nothing is taken out either, and the "coordinator transcript only, so the line is skipped" case does not exist. The new figures sit beside the line on labelled lines of their own, in `usage.py` and in the `STOP LINE` message:
- "workers only (not the stop line's figure)";
- "coordinator overhead (inside the stop line's figure, as before)";
- "filed as match, not landed (not in the matched count)";
- "rebuilt (RECOVERED) matches not yet graded again by coord.py land".

**5. `prepare.py --order given`** keeps the order of the `--addrs` file (a function listed twice takes its first place), prior failures and all. It needs `--addrs`.

**6. `drafts.read_index` accepts a malformed row.** A row with more or fewer fields than the header is now refused at read time. The refusal is a `SystemExit` naming the file, its line, and the field count against the header's. `coord.py file` reads the index before it copies anything, so a run's drafts are no longer half filed.

**Investigated: permute.py "5 -> 3" against trymatch's 5 (0x71007b583c).**
- Both count `len(diff_insns)` from `check.diff_with_targets`.
- permute's figure adds half the size difference, so for the same text it is never below trymatch's.
- The cause is elsewhere: a function permute brings closer without matching is never written back, even with `--write`, and its best text was kept nowhere. The only text left on disk was `build/permute/work/<addr>/t.cpp`, the last candidate compiled, not the best.
- So whatever text was kept could not have been the one the "3" was of. This run's permute artefacts are gone from `build/`, so which text was taken can't be shown now.
- Fixed: permute writes the best closer text to `build/permute/<addr>.closer.cpp` (`.closer.h` for a header body), names it on the function's line and in the results row (`closer`), and its docstring says what the two figures are.

**Docs.** `tools/batch/README.md`, `COORDINATOR.md` (steps 2, 4, 5, 6, 7, 8 and 13) and `worker.md` describe the behaviour. `docs/commands.md` is current (`gen_commands.py --check`).

**Tests** (temporary directories, no game data):
- `test_batch_lean.py`, `Recover`:
  - `wave` without `--ended` leaves a live job alone, whether or not it has graded; the same queue with `--ended` recovers and requeues;
  - a match followed by a differing run is `differs`;
  - a count from the older try.py is `differs`;
  - a rebuilt match counts only after `land` grades it again;
  - one requeue, then failed and never handed out;
  - a match rebuilt and landing, a spent budget rebuilt as its last KIND, a match graded outside `src/`, a written result recorded as before, and `try.repo_path`.
- `test_batch_lean.py`, other classes:
  - `FilingFixes`: the unit-named staging name; a filed match kept out of the headline and reported apart; an agreeing grade not printed.
  - `GivenOrder`.
  - `CoordinatorOverhead`: detection; the stop line's figure unchanged, with the coordinator inside it, and the labelled lines beside it; the line still applied with only the coordinator's transcript.
- `test_drafts.py`:
  - the malformed-row refusal;
  - `Names`: `unit_named`; add keeping the name and replacing an address-named draft; promote holding a draft whose name is taken, with no second file landed.
- `test_permute.py`: `Closer`, `_run` with a stand-in compiler.

The full suite, `python -m unittest discover -s tools/tests -t .`: 2,410 tests, OK. `policy_check.py --base origin/main`: 0 problems.

**Found, not fixed.**
- A count written by the try.py before this PR has no saved file, so recovering such a job is conservative: it is always `differs`, and filing grades its text.
- `filed` is the grade at filing time. A later `drafts.py grade --write`, or a permuter match, can make it stale. It is a record of the run, not of the draft now.
- `drafts/README.md` ("Layout") still says every draft is `fn_<address>.cpp`. That file is under `drafts/`, and `tools/policy_check.py` fails a pull request that changes a verifier file (`coord.py`, `try.py`) together with `drafts/`, so its one-line update belongs to a later docs or drafts change.
- `prepare.py --drafts DIR` still finds only `<addr>.cpp` and `fn_<addr>.cpp`. Its `DIR` is a build folder, never `drafts/`, so this does not matter.
- `coord.py` and `try.py` are verifier files. A run prepared before this merges records the old hashes, so it must finish with the old files (COORDINATOR.md, step 2).

**Reusable.**
- `usage.stop_line_matched(e)` decides what the headline and the stop line count as matched.
- `usage.status_of(e)` gives a function's status with its filed grade taken.
- `usage.beside_the_line(s)` prints the labelled lines.
- `drafts.unit_named` and `drafts.landing` decide a draft's file name.

**Lean wave 4: 3 byte matches landed, 1 held for its ceiling, 20 drafts (#928, 2026-12-05).**

This is lean batch lean-w4 (2026-12-05). It ran 40 one-function Sonnet jobs on status-U functions of 1,024 to 4,095 bytes, with these settings:
- one arm, with prior drafts shown (the kit default);
- a budget of 3 graded attempts per job;
- `--ghidra`.

As wave 3 (#927) recommended, the 40 were taken in order down the `prepare.py --order nearest` (`lined`) ranking, continuing below wave 2's band.

Selection: the candidates were all U functions in the size band on this main, less:
- the addresses of waves 1 to 3, including all 40 of wave 3's list;
- the addresses held by #905 and #909;
- drafts under `drafts/game/UnkTU210`;
- the 11 drafts #917 still holds;
- #924's probe functions and their helpers, and 0x7100e68844;
- drafts that are registers-or-order or held matches.

That left 1,072 candidates. The top 40 by `lined` ran from 0.5755 down to 0.5206: 55,944 bytes in 36 units, 32 of them with a draft. All 40 ran. Neither stop rule was reached: the first match came at job 6, and the cost stayed under the $5.00 line.

**4 byte matches (5,440 bytes). 3 are landed in `src/` (4,336 bytes) and 1 is held in `drafts/`. No registers-only result.**

| function | bytes | file | rank, `lined` | prior draft |
|---|---|---|---|---|
| 0x71011c0158 | 1,332 | `src/game/GUI/CButton/CButton_Init_l1c0158.cpp` | 6, 0.5573 | none |
| 0x7101169b74 | 1,500 | `src/game/CPlayerLifeComponent/CPlayerLifeComponent_EnterIngame_l169b74.cpp` | 14, 0.5442 | none |
| 0x7100582680 | 1,504 | `src/game/CGobblerAIComponent/CGobblerAIComponent_PlayDistanceAnim_l582680.cpp` | 26, 0.5329 | 6.1% (retired) |

Notes on the landed matches:
- **The game's id table is read in two places.** 0x7100582680 reads a slot of the table at +0xc80, and the held 0x710049a664 reads one at +0x1780. `include/game/UnkGameManagerIdTable.h` now names both slots, `field_0xc80` and `field_0x1780`, split out of its padding; the size is unchanged. Each function reads its slot through a small inline helper, `RequestHash_l582680()` and `MeleeCameraId_l49a664()`. The helpers use the labelled-static form that 10 other files in the tree already use for this table.
- **0x7100582680 keeps its `goto`s, each with a comment.** They jump past the argument slots' declarations, which is what gives the original's 0x70-byte frame. The if/else and early-return versions get a 0x40-byte frame and grade 16.2%.
- **Declarations.**
  - `decl_plan --grown` and `hub_migrate` moved three copied declarations into unit headers:
    - `fn_71011f890c` (a `GUI::CSprite` constructor) into `include/game/GUI/CSprite.h`;
    - `fn_7100dfee18` into `include/game/UnkTU2553.h`;
    - `fn_71011cef5c` into `include/game/UnkTU2747.h`.
  - `fn_7100ec4454`, which `decl_plan` could not plan, was moved by hand into `include/game/UnkTU2569.h`. The copies in this batch's 0x7101169b74 file and in `CCentralUnitAIComponent_Defeat_l404c24.cpp` were removed, and both files re-match.

**Held: 0x710049a664 (1,104 bytes, rank 40, `lined` 0.5206; prior draft 33.7%).** It is CChozoWarriorAIComponent's melee camera. Its bytes match, but `check.py` counts 16 unchecked relocations against a ceiling of 0:
- 5 GOT references to the guard of the inline helper `MeleeCameraId_l49a664()`. These encode the address data/inline_statics.csv records for the table's guard.
- 9 address references to the function's own two function-local `CStrId` statics, `s_counter` and `s_diss`, and their guards. These have local binding and belong to no inline helper. Each encodes one consistent address in the original's .bss, with each guard 8 bytes after its variable.
- 2 GOT references to `base::global::CStrId::~CStrId`, the destructor the two static initialisations register. It is not a guard or a static, and our `~CStrId` has no address the check can compare against.

Only the first 5 fall in the 2026-12-04 standing class, so its ceiling is the owner's decision. Until then it is filed in `drafts/` as a match, at `drafts/game/CChozoWarriorAIComponent/fn_710049a664.cpp`, with that reason as its note. The `field_0x1780` slot stays in the table's header for it.

**Drafts.** 36 jobs ended as `differs`. Filing (`from` = `lean-w4-20261205`) kept 20 new drafts and kept the earlier draft for 16.
- The closest new drafts:
  - 0x71006935a4: 96.6%, stack-slot order of mask locals;
  - 0x7100506370: 81.6%, conditions;
  - 0x7100dae000: 81.5%, calls.
- The other 17 new drafts are below 60%.
- 0x7100691600's draft now builds; before this run it did not.
- `drafts.py build-check --base origin/main`: this branch breaks 0 drafts and repairs 6; no new draft fails to build.

**lean-w3: 1 proved (1,036 bytes) and 7 closer drafts from 20 draft-ordered Sonnet jobs; stopped with no byte match (#927, 2026-12-05).**

Lean batch lean-w3 (2026-12-05). It was planned as 40 one-function Sonnet jobs on status-U functions of 1,024 to 4,095 bytes, in one arm with prior drafts shown (the kit default), a budget of 3 graded attempts, and `--ghidra`. Unlike waves 1 and 2 (#914, #925), the 40 were chosen by **prior-draft quality**, not by `lined`. Wave 2 had suggested that a good prior draft predicts a match better than `lined` does.

Selection: the candidates were all U functions in the band on this main, less:
- the 80 addresses of waves 1 and 2;
- the addresses held by #905 and #909;
- drafts under `drafts/game/UnkTU210`;
- the 11 drafts #917 still holds;
- #924's probe functions and helpers;
- drafts that are registers-or-order or held matches.

That left 1,113 candidates, 69 of them with a draft at 60% or better. The 40 with the highest recorded draft similarity were taken, ties broken by `lined`. All 40 have a draft, so none came from the `--order nearest` ranking. 0x7100e68844 (99.6%) was skipped, since #924 says it cannot be placed until fn_7100e68f44 and the unit initialiser share a file. The 40 ran from 76.5% to 99.8% similarity: 8 at 95% or more, 8 at 90-95%, 20 at 80-90% and 4 at 60-80%. They were 61,864 bytes in all. The queue was put in that order.

**The run stopped after 20 jobs**, under the rule to stop when nothing has matched once 20 functions have an attempt. The kit's dollar stop line was not reached, since with no match it has no figure. The 20 jobs that ran are the top 20 by draft similarity (88.8% to 99.8%). Ranks 21 to 40 were never handed out.

**Landed in `src/`: 1 function, verified equivalent (minor), 1,036 bytes. No byte match.**

| function | bytes | file | tier |
|---|---|---|---|
| 0x71007b583c | 1,036 | `src/game/CDoorEmmyFXComponent/CDoorEmmyFXComponent_Shake_l7b583c.cpp` | m, `proved` by the symbolic proof |

- The worker brought it from a 91.1% `control flow` draft to `order` at 98.1% (5 instructions).
- `permute.py` (1,500 tries) rewrote the clamp in place. It reported 5 -> 3 differing instructions, but `trymatch.py` still grades the result at 5. Its text is kept, since it is as readable.
- `equiv_test.py` proved it: the row is in `data/equivalence.csv`.
- `drafts.py promote` moved it to `fn_71007b583c.cpp`, and it was renamed for its unit by hand (a kit problem below).
- `decl_plan --grown` and `hub_migrate` moved its callee `fn_71007b5c48` into `include/game/CDoorEmmyFXComponent.h`, out of this file and `CDoorEmmyFXComponent_2.cpp`.

**Drafts.** 19 jobs ended as `differs`:
- 7 attempts were closer than the row there and are filed (`from` = `lean-w3-20261205`):

| function | before | now | kind |
|---|---|---|---|
| 0x71004ecb8c | 93.4% | 97.9% | conditions |
| 0x71009bffdc | 96.9% | 97.4% | operations |
| 0x7100a7c8e8 | 95.9% | 97.4% | conditions |
| 0x71006920f8 | 94.8% | 97.2% | operations |
| 0x71004d9b88 | 89.3% | 92.7% | operations |
| 0x7100347bd8 | 91.5% | 91.9% | operations |
| 0x71006bc3f0 | 88.8% | 90.0% | control flow |

- 12 kept the earlier draft, which was as close: 0x7100df492c, 0x71008ceda0, 0x7100c7ab58, 0x7100b6575c, 0x71011807ec, 0x71008c5ad0, 0x7100d8db30, 0x710083b0c4, 0x7100afc774, 0x71009b6568, 0x7101181094, 0x7100a16c50.
- `drafts.py build-check --base origin/main`: breaks 0 drafts, repairs 0.

**A data fix on main.** The 0x710098558c row of `drafts/INDEX.csv` (from #924) had an unquoted comma in its note. `csv.DictReader` read the row with an extra field, so `drafts.write_index` failed, and `coord.py file` with it. The note is now quoted; its text is unchanged.

### Cost and yield

`usage.py` attributes 21 jobs to the queue: the 20 Sonnet workers and this coordinating Opus session.

| | all attributed | workers only |
|---|---|---|
| API-equivalent $ | $8.44 | $3.40 |
| per matched KB | no byte match | no byte match |
| per landed KB (1 function proved, 1.01 KB) | $8.34 | $3.36 |

Other figures:
- All of the money went to jobs with no byte match.
- Workers' median start: 8,072 tokens (median 7 requests).
- Graded attempts: 50 for 20 jobs (`coord.py stats`). By the workers' result files, 4 used one graded run, 3 used two and 13 used three.
- `matched_on_attempt`: none.
- `references`: 8 jobs had a reference match in their context, 12 did not. No job matched either way.

**Yield by prior-draft similarity band** (byte matches, then proved, by job; wave 1 counts both arms, though its control arm did not show the draft):

| band | w1 jobs | w1 byte / proved | w2 jobs | w2 byte | w3 jobs | w3 byte / proved |
|---|---|---|---|---|---|---|
| >= 95 | 0 | - | 1 | 0 | 8 | 0 / 0 |
| 90-95 | 3 | 1 / 0 | 1 | 1 | 8 | 0 / 1 |
| 80-90 | 3 | 1 / 0 | 1 | 1 | 4 | 0 / 0 |
| 60-80 | 4 | 1 / 0 | 0 | - | 0 (4 not run) | - |
| below 60 or none | 30 | 2 / 3 | 37 | 5 | 0 | - |

Across waves 1 and 2, 4 of 13 jobs with a draft at 60% or better ended in a byte match. Here 0 of 20 did. So a high recorded similarity does not by itself mark a function as close to matching. The workers' blockers show why the top of this list is hard rather than near:
- **Four of the top eight differ only in the placement of function-local statics.** These are 0x7100df492c (99.8%), 0x7100b6575c, 0x71011807ec and 0x7101181094. In each, every instruction and opcode matches except the offset added to a static's address: an object sits further from its guard, or from a sibling static, in the original's .bss than in ours. No source form changes this; it is how the original laid out the unit's statics. These drafts have sat at the same score across runs (0x7100df492c since lean-r6k).
- **The rest are register allocation and stack-slot sharing.** Two slots swapped or shared (0x7100c7ab58, 0x7100d8db30, 0x710083b0c4, 0x71008c5ad0); GOT load and float scheduling (0x71009bffdc, 0x71004d9b88, 0x7100347bd8); one store emitted first rather than last (0x7100afc774). These are the last-mile differences of the M pilot and #924. A prompt and three attempts did not move them.

**Recommendation for the next batch.** Do not order a wave by recorded draft similarity alone.
- The static-placement drafts belong to a tool question: should a static's address offset that differs only by the unit's data layout count against a match? They should not go back to model work.
- The register and slot drafts belong to the permuter and to `equiv_test.py --any-kind`, not to new attempts.
- Wave 2's yield came from the `lined` ranking's 0.56-0.62 band with mixed drafts. The next 40 down that ranking remain the better-tested choice.

### Kit problems met

- **A malformed row stopped filing** (the data fix above). `drafts.read_index` could reject a row with extra fields, naming its line, rather than let `write_index` fail after the run's drafts are already copied into `drafts/`.
- **A promoted draft lands under an address-named file**, as in wave 2: `drafts.py promote` wrote `src/game/CDoorEmmyFXComponent/fn_71007b583c.cpp`. It was renamed to the worker's name by hand.
- **The permuter and trymatch disagree on a count.** `permute.py` reported 5 -> 3 differing instructions for 0x71007b583c. `trymatch.py` and `drafts.py grade` count 5 on the written text.
- **`usage.py` attributes the coordinator's own transcript to the queue**, as in wave 2: 1 Opus job, $5.04.
- **The queue order had to be set by hand.** prepare.py offers only `--order size` and `--order nearest`, so the list's order (by draft similarity) was written into `build/lean/queue.json` after preparing. An `--order given` would keep the input file's order.
- No worker stalled, and every worker wrote its result file.

**Land the three reloc-held twins: fn_7100df63a4, fn_710103693c, fn_710109f610 (#926, 2026-12-05).**

This lands the three twins from the #907 re-harvest that byte-match but were held on the relocation ceiling (follow-up (n)). All three move from U to O: 1,860 bytes.

| Function | Size | File | Text |
|---|---|---|---|
| 0x710109f610 `lua_bind::GetProp_caf720` | 768 | `src/game/lua_bind/lua_bind_GetProp_l09f610.cpp` (new) | A standalone copy of its twin fn_71010a0190 (unit 2675) that reads the game manager's blackboard at +0x820, as its unit sibling SetProp (fn_710109f910) does. It replaces an older draft that did not match, then went through `drafts.py promote` and was renamed for its unit. |
| 0x7100df63a4 | 740 | `src/game/UnkTU2553/fn_7100df60c0.cpp` | The re-harvest's draft. The "CAMERA" and "SCRIPT" component-def functions are now two uses of one `AddComponentDef<GetClass, Id>` template, each with its own inline id helper. Its twin fn_7100df60c0 still matches. |
| 0x710103693c | 352 | `src/game/UnkTU2647/UnkTU2647_Copy_l036fb8.cpp` | The unit's default constructor, which the original has twice. It is written out again beside fn_7101041d34 in the same unit file, as in the re-harvest's transplant. This replaces an older draft that read it as a different class. |

Each reads as source in the style of its matched twin. Nothing new is an offset cast or a steering form. The twins' existing `reinterpret_cast`s and their vtable store are unchanged. The three drafts were removed (`drafts.py promote` / `absorb`).

**lean-w2: 7 matches (9,716 bytes) from 40 similarity-ordered Sonnet jobs; 23 drafts (#925, 2026-12-05).**

Lean batch lean-w2 (2026-12-05). It ran 40 one-function Sonnet jobs on status-U functions of 1,024 to 4,095 bytes. They were the next 40 down the `--order nearest` ranking after lean-w1 (#914). The run had one arm, with prior drafts shown (the kit default), a budget of 3 graded attempts, and `--ghidra`. It used the kit after #920. Wave 1's 40 were excluded from the candidates, along with:
- the addresses held by #905 and #909;
- drafts under `drafts/game/UnkTU210`;
- drafts that are registers-or-order or held matches;
- the 11 drafts #917 still holds.

That left 1,153 candidates. The 40 ranked 1 to 40, with `lined` from 0.5645 to 0.619 (mean 0.593). They range from 1,024 to 3,688 bytes, 56,748 bytes in all, and 29 of them had a prior draft. The stop line ($5.00 API-equivalent per matched KB) was never reached. All five waves ran.

**Landed in `src/`: 7 functions matching (O), 9,716 bytes. None is held.**

| function | bytes | file |
|---|---|---|
| 0x710044f230 | 2,532 | `src/game/CChozoCommanderAIComponent/CChozoCommanderAIComponent_Destroy_l44f230.cpp` |
| 0x7100992c0c | 1,512 | `src/game/CSamusFloorSlideMovementState/CParams/CParams_EndSlide_l992c0c.cpp` |
| 0x71010d9a1c | 1,388 | `src/game/UnkTU2689/UnkTU2689_CopyHold_l0d9a1c.cpp` |
| 0x7100329f74 | 1,088 | `src/game/CAbilityShinespark/CAbilityShinespark_Request_l329f74.cpp` |
| 0x71009b2170 | 1,088 | `src/game/CSamusMovementState/CParams/CParams_FallRequest_l9b2170.cpp` |
| 0x7100403c5c | 1,068 | `src/game/CCentralUnitAIComponent/CCentralUnitAIComponent_Start_l403c5c.cpp` |
| 0x71004ec714 | 1,040 | `src/game/CDropterAIComponent/CDropterAIComponent_SetState_l4ec714.cpp` |

- 0x710044f230 matched on attempt 3, from a 0.2% prior draft.
- The other six need raised relocation ceilings (below).
- Each landed function's earlier draft is retired.
- 0x71004ec714's worker spent its 3 graded attempts, the best at 65.8%. Its last edit relabelled the switch cases and was never graded, and it is that text which matches; `coord.py file` graded it. The kit therefore counts it as `differs`, and the figures below give both counts.

### Relocation ceilings raised

The coordinator raised these ceilings under the owner's standing approval of 2026-12-04, which covers guard variables and statics of inline helpers. Six functions each gained one row in `data/reloc_ceiling.csv`, all of kind `unresolved`.

Every one of these relocations is a guard variable or a function-local static of one of these inline helpers:
- `UnkAll_SpitSend()` and `UnkNone_SpitSend()`, defined in `src/game_s2/UnkSpitSend.h`;
- `GameManagerIdTable()`, defined in `include/game/UnkGameManagerIdTable.h`;
- `UnkMaskOf<UnkMusicMaskTag>::All()` and `::None()`, defined in `include/game/UnkMask.h`.

Counts per function (guard / static references):

| function | ceiling | UnkAll_SpitSend | UnkNone_SpitSend | GameManagerIdTable | UnkMaskOf All / None |
|---|---|---|---|---|---|
| 0x7100329f74 | 30 | 6 / 5 | 6 / 3 | 6 / 4 | none |
| 0x7100403c5c | 31 | 5 / 1 | 6 / 3 | 5 / 3 | 3 / 1 and 3 / 1 |
| 0x71004ec714 | 25 | 8 / 3 | 9 / 5 | none | none |
| 0x7100992c0c | 50 | 15 / 11 | 15 / 9 | none | none |
| 0x71009b2170 | 28 | 3 / 3 | 3 / 1 | 12 / 6 | none |
| 0x71010d9a1c | 38 | 12 / 7 | 12 / 7 | none | none |

What the checks found:
- Every reference encodes the address that `data/inline_statics.csv` (#922) already records for its symbol. No reference disagrees, and none is anything other than a guard or static.
- `check.py` leaves these symbols unverified for one reason only, `shared address`: other helpers in the tree name the same original objects under other symbols (for example `UnkAll_l44a540`, `IdAt_b0217`, `GrappleIdTable` and `AllMusicLayers_la6ed50`).
- 0x71004ec714's own switch jump table needs no ceiling: the tool verifies it since #922.

**Registers/order results: none.** `registers.txt` is empty, so the permuter and the equivalence step had nothing to do.

**Drafts.** 33 jobs did not match:
- 23 were filed as new draft rows (`from` = `lean-w2-20261205`), where the new attempt is closer than the row already there, or no row existed.
- 10 kept the earlier draft, which was as close or closer: 0x71004c65c4, 0x71007d9f58, 0x71008d33a8, 0x7100495a84, 0x71008bf4fc, 0x710087afcc, 0x7100634de0, 0x71006619f8, 0x7100b40740, 0x71003aea40.
- The closest new drafts: 0x710097091c 93.3%, 0x7100350da0 92.9%, 0x7100984e54 92.8% (stack slots only), 0x7100551588 79.0%, 0x71004e9b20 77.7%.
- `drafts.py build-check --base origin/main`: breaks 0.

**Declarations.**
- Three of the landed matches were called through local copies whose types differed from the definition's. Each now has one declaration in its unit header with the definition's types, and each caller casts at the call. `tools/baseline.py` showed every includer and caller UNCHANGED: 38 files, then 4.
  - `fn_71009b2170`: `include/game/CSamusMovementState/CParams.h`; caller `CParams_Slide_ovb0004.cpp`.
  - `fn_7100992c0c`: `include/game/CSamusFloorSlideMovementState/CParams.h`, with a `bool` result, since the original sets w0; caller `fn_71009931f4.cpp`.
  - `fn_71004ec714`: `include/game/CDropterAIComponent.h`, taking a `u32` state; caller `CDropterAIComponent_Start_ovb0131.cpp`, which passed `false`.
- `g_unk_7101a364e8` was not plannable: it is a global in no unit's data span. It is now declared once, in `include/game/CChozoCommanderAttack.h`, and the copy in `CChozoCommanderZeroLaserAttack_Copy_A2_b64.cpp` was removed (baseline: 28 files UNCHANGED).
- `decl_plan --grown` and `hub_migrate` moved 7 copied symbols into unit headers: `CBehaviorTreeAIComponent.h`, `CMovementComponent.h` and `UnkTU2689.h`. One draft was left keeping its own text: `drafts/game/CDropterAIComponent/fn_71004eddc8.cpp`, which did not build with the edit.

### Cost and yield

`usage.py` attributes 41 jobs to the queue. 40 are the Sonnet workers. The 41st is an Opus transcript: 1 job, 43 requests, about 89k-token start, $2.57. That looks like this coordinating session, not a worker.

| | all attributed | workers only |
|---|---|---|
| API-equivalent $ | $12.53 | $9.96 |
| per matched KB, kit count (6 matches, 8.5 KB) | $1.48 | $1.17 |
| per matched KB, with 0x71004ec714 (7 matches, 9.49 KB) | $1.32 | $1.05 |
| per landed KB (7 functions, 9.49 KB) | $1.32 | $1.05 |

Other figures:
- Share spent on jobs with no match: 89%.
- Workers' median start: 8,062 tokens (median 11 requests).
- Graded attempts: 115.
- `matched_on_attempt`: 2 on attempt 2, 4 on attempt 3 (0x71004ec714 is off-budget).
- `references`: all 6 kit-counted matches had a reference match in their context. 28 failed with a reference and 6 without.

**Against lean-w1 by `lined` score band** (byte matches; wave 1's own figures from #914, where 4 of its 5 were held):

| wave | `lined` band | jobs | byte matches | matched KB |
|---|---|---|---|---|
| w1 | ≥ 0.80 | 5 | 2 | 3.2 |
| w1 | 0.70-0.80 | 9 | 2 | 2.8 |
| w1 | 0.65-0.70 | 13 | 0 | 0 |
| w1 | 0.62-0.65 | 13 | 1 | 1.2 |
| w2 | 0.59-0.62 | 24 | 5 | 5.7 |
| w2 | 0.56-0.59 | 16 | 2 | 3.8 |

Wave 2 sits wholly below wave 1's ranking, yet it matched more: 7 of 40 (17.5%) against 5 of 40 (12.5%), and 9.5 KB against 7.3 KB. So the `lined` score does not predict a match below about 0.8. In this band the prior draft did more than the score:
- 0x7100403c5c started from a 94.4% draft.
- 0x71010d9a1c started from 87.9%.
- 0x7100992c0c started from a draft that had built at 97.9%; the fix was one aligned stack slot.

As in wave 1, nearly every match named inline-helper statics: 6 of 7 here. Here they land through the standing approval and #922.

**Recommendation for the next batch.** Wave 1's four byte matches held for the same reason (0x71001922b0, 0x7100594d5c, 0x7100ee8838, 0x7100a870ec) can now be re-checked the same way. The next 40 down the ranking (`lined` below 0.5645) are worth one more run at these settings, since `lined` has not predicted the yield in this range.

### Kit problems met

- **A worker stalled on a shell permission prompt.** The worker on 0x7100495a84 asked for a Bash permission that nobody could answer overnight, and the session stopped it. It had already spent its 3 graded attempts (best 6.6%). The coordinator wrote its result file from try.py's state, moved its source to `build/lean/drafts/`, and recorded it as `differs`. Filing kept the older 24.5% draft.
- **A worker wrote no result file.** The worker on 0x71009b2170 reported a match but wrote no `build/lean/results/*.json`, so the queue left it `running`. The coordinator wrote the file from try.py's state: a match on attempt 3, re-confirmed with try.py's `ALREADY GRADED`.
- **The match count misses an ungraded final text.** A worker whose budget is spent can leave an ungraded final text that matches (0x71004ec714). `coord.py file` then grades it as a `match` row, but `coord.py stats` and `usage.py` count it as `differs`. Possible fix: have `file` report such rows, or `record` count them.
- **A matched draft lands under an address-named file.** `drafts.py promote` moves a matched draft to `src/<dir>/fn_<addr>.cpp`, not the worker's class-named file. Each of the seven moved files was renamed for its unit by hand.
- **`usage.py` attributes the coordinator's own transcript to the queue** (above).
- **Prepare hit a locked Ghidra project once.** The first `prepare.py --ghidra` found the shared Ghidra project locked and wrote no views. A rerun a minute later wrote all 40.

**Large-function probe: four large drafts, one helper functional, layouts settled (#924, 2026-12-05).**

The large-function probe (plan row R9, 2026-12-04): four Opus workers, one per status-U function of 4 KB or more,
each told to settle the function's helpers, types and layouts first and then write the function in pieces, with
dollar gates and a $50 API-equivalent cap for all four. This pull request lands what they left: four drafts of
large functions, three helper drafts, one helper landed functional, and the layouts and declarations settled on
the way. No large function reached matching or proved.

### What landed

| Function | Bytes | Tier | Similarity | SHAPE (opcodes in order) | Difference |
|---|---|---|---|---|---|
| fn_71009868dc (unit 1454, grapple swing step) | 4,128 | draft | 8.4% | 74.4% | calls: frame 0xf0 vs 0x70 |
| fn_7100985390 (its helper) | 508 | draft (new) | 99.2% | 100% | registers: one float add's operands |
| fn_710098558c (its helper) | 488 | draft (60.3% before) | 82.8% | 99.2% | operations: clamp tail, select polarity |
| fn_710080d4a0 (CHecathonPlanktonFXComponent) | 6,092 | draft (88.3% before) | 29.4% | 99.9% | operations: a 2-instruction gap |
| fn_7100ddbfc4 (unit 2548) | 6,864 | draft (new) | 12.9% | 92.4% | calls: 266 vs 267 |
| fn_71011d968c (GUI::CDisplayObjectContainer, its helper) | 244 | **functional** (`NON_MATCHING(functional)`, status M) | 15.9% | 87.1% | control flow; `behaves`, 8 of 8 mutants rejected |
| fn_7100e68f44 (unit 2564, the map-icon kind table) | 10,960 | draft (new) | 86.1% | 99.3% | control flow: one junction |

fn_710080d4a0's similarity fell from 88.3% to 29.4% while its opcodes in order rose from 95.6% to 99.9% and its
stack slots went from 23 to 21 (equal to the original's): trymatch's percentage is positional, and the
two-instruction gap shifts every later register (below).

Layouts, declarations and helpers settled:
- Unit 1454: `include/game/UnkGrappleSwing_TU1454.h` (the swing object, its rope and input, the swing's state
  machine with its request/switch written once); the helpers' signatures in `game/UnkTU1454.h` (fn_7100984e54
  takes a float sign and an int kind, which equiv_test exposed); seven more ids in `UnkGameManagerIdTable`.
  The older drafts fn_710098558c and fn_7100984e54 still define local types of their own rather than these
  (noted in their `drafts/INDEX.csv` rows).
- Unit 1271 (plankton): the point, emitter and FX layouts in `UnkPlanktonPoint/Emitter/FX_l808234.h`, the render
  instance in the new `game/UnkPlanktonInstance_b44a2.h`; fn_7100148148 and fn_7100149230 (a colour array of
  `UnkVector4D`) declared in `game/UnkSceneObject.h`; the 0.001 near-test written once as
  `include/base/math/IsNear.h`. Rewritten onto them and still matching: `CHecathonPlanktonFXComponent_b44.cpp`,
  `UnkTU140_GrowAt_ovb0243.cpp` (its record type with offset casts is gone), `UnkTU2566_Minimap_ovb0201.cpp`,
  `malloc/fn_7100125c64.cpp`.
- GUI: the display object's id at +0x130 in `UnkGuiDisplayObject.h`; fn_71011ba2bc declared once in
  `UnkGuiRoot.h` (out of fn_71011d93e4.cpp, which still matches); fn_7100f014e8 declared in `UnkTU2578.h`.
- Unit 2564: a default `CStrId()` (the pool's empty string, made first if there is no pool) in
  `base/global/CStrId.h`, and an initializer-list constructor of `base::UnkStrIdVec` over
  `ConstructStrIdVectorFromIdArray` (now declared once in `base/UnkCloneRecords.h`); the 23 icon-kind ids moved
  to `game/UnkTU2564.h` and fn_71009ba4ac to `game/UnkNamedIds.h` by `tools/hub_migrate.py`. The default
  constructor also makes one older draft build again (drafts/game/lua_lib/fn_7100fbff50.cpp).

Checks on the merged tree (with #922 and #923): `check.py --version 2.1.0 --update` reports no REGRESSION,
DUPLICATE, REFS, EQUIV, STATIC, UNCHECKED or RELOC line, 0 relocation mismatches and no ceiling change; its one
status change is fn_71011d968c U -> M. The existing `behaves` row of fn_71011d93e4 still holds its digest (only a
local declaration left its file), and `equiv_test.py --prune --write` takes out no row. `decl_check --strict`,
`struct_check`, `fakematch --unset --strict`, `fakematch --unneeded-barriers` and `rename --check` pass;
`drafts.py build-check` reports no draft broken and one repaired.

### Cost curve (API-equivalent dollars from `build/bigprobe/spend.py`, the workers' own logs)

| Candidate | Helpers (gate a) | Skeleton (b) | Iteration (c) | Landed (d) | spend.py total |
|---|---|---|---|---|---|
| 0x71009868dc, near twin, 4.1 KB | $2.80: helpers 60.3 -> 82.8% and new 77.2% | $3.48: 4.4%, SHAPE 73.9 | $5.02: 8.4%, SHAPE 74.1; helper revisit to 99.2% (~$5.40) | $6.90: 8.4%, SHAPE 74.4 | **$7.19** |
| 0x710080d4a0, good draft, 6.0 KB | $3.40: 29.5%, SHAPE 99.5 (from 88.3% / 95.6) | $3.45: unchanged, readable | $4.96: SHAPE 99.9, slots 21 = 21; $6.24 and $6.68 no gain | $8.71: 29.4%, SHAPE 99.9 | **$9.03** |
| 0x7100ddbfc4, cold, 6.7 KB | $3.25: one helper functional, four settled or left | $4.99: 6.5%, SHAPE 79.4 | $6.90: 9.8% / 83.6; $8.12: 11.6% / 92.5; $9.10: 12.9% / 92.4 | $10.26: 12.9%, SHAPE 92.4 | **$10.46** |
| 0x7100e68f44, helpers matched, 10.7 KB | $3.23: types and the first entry | $4.00: 80.5%, SHAPE 98.9, frame equal | $4.60: 86.1%, SHAPE 99.3; $5.29 no gain | $7.02: 86.1%, SHAPE 99.3 | **$7.33** |
| **all four** | | | | $32.89 at the last log line | **$34.01** of the $50 cap |

spend.py's totals are a little above the logs' last figures (the workers' final reports came after their last
log line); the table's last column is the tool's.

### What blocked each

- **0x71009868dc**: the original gives each of nine send sites its own mode and mask stack slots and shares only
  the final send call (frame 0xf0); ours shares one set of temporaries and the compiler merges three of the nine
  sites (frame 0x70). No form tried (non-static inline helper, by-value mode, always_inline, rvalue temporaries)
  moved the slot structure. equiv_test --any-kind found no failure but stopped at 85% coverage: the guarded-static
  slow paths are out of its reach, so the draft is not functional.
- **0x7100ddbfc4**: after the first divergence the block layout (the string pool's lazy set-up, one caption
  release) and the scheduling and register allocation from about instruction 150 on differ; three slices gained
  1.3 to 1.8 points each. equiv_test --any-kind says `fail` (an event before the original's fault on one input),
  not diagnosed within the budget.
- **0x710080d4a0**: one 2-instruction register-allocation gap: the emitter address for the segment reset stays
  live in a register where the original recomputes it from the spilled base, which shifts every later register.
  permute.py (1,800 tries over two seeds) reached closer scores only by reordering semantics. equiv_test
  --any-kind is inconclusive on "x0 differs at the return" of a function that returns nothing.
- **0x7100e68f44**: all 19 entries line up; one junction in the tail (the last entry's releases into the result's
  empty-id construction) places the pool set-up block and the found path's cold release elsewhere, which shifts
  every branch target after it. equiv_test --any-kind stalled (no verdict in 1,100 s) on the guarded local
  statics, as it has before.

### Reading against the probe's rule (README section 5)

No candidate reached matching or proved, and none of the four large functions landed functional (only a 244-byte
helper did). By the probe's own rule, large functions are **parked** as a line of model work until the lean line
is spent and generators have taken the table-shaped ones. The two near results (fn_710080d4a0 at 99.9% and
fn_7100e68f44 at 99.3% of opcodes in order) say the limit is the same last mile as the M pilot (register
allocation and block placement) plus equiv_test's reach, not the size: both got within a junction of the original
for about $7 to $9 each. The cold candidate shows the other end: helpers cost about $3 of its $10.46 and the
function itself plateaued near 13% / 92% SHAPE.

### Reusable findings

- **trymatch's percentage misleads at this size**: a 2-instruction shift hides about 99% agreement
  (fn_710080d4a0: 29.4% with 99.9% of opcodes in order). SHAPE, an aligned opcode diff, is the measure for large
  functions; the probe's scratch script for it (build/bigprobe/scratch/bp4a0/opdiff.py, untracked) could become
  a tool.
- **Run equiv_test early**: on fn_7100985390 it exposed a float argument Ghidra's view drops (fn_7100984e54
  takes the sign as a float), which fixed the order difference outright, and on fn_71009868dc it found two
  NaN-polarity errors and a u32 read as a bool. Read branch polarity from the instructions, not from the
  decompiler's view.
- Tool follow-ups: `equiv_test.py --any-kind` should not compare the return register of a function that returns
  nothing, and needs reach into guarded-static slow paths (two of the four stalled or stopped there).
- fn_7100e68844 stays unplaceable until fn_7100e68f44 and the unit initialiser share a file with the statics
  struct split.
- Drafts that still carry old local types rather than the headers settled here: fn_710080d024, fn_710080ca2c
  (unit 1271), UnkTU811/fn_7100543148, UnkTU818/fn_7100573f30, and fn_710098558c and fn_7100984e54 (unit 1454).

**check.py verifies own jump tables and inline-function statics itself (#922, 2026-12-05).**

`check.py` now verifies two kinds of relocation it used to only count against `data/reloc_ceiling.csv`. These are the two classes in the owner's standing approval of 2026-12-04 (`docs/reference.md`, "Decisions made"; follow-up (p)). Jump tables are verified almost entirely; inline-function statics and guards only in a narrow sub-case, and the rest stay under the ceiling as before. No ceiling was raised, `--raise-reloc-ceiling` was not used, and the ceiling file was rebuilt from `origin/main`'s by `check.py --update`'s lowering alone.

Revised after an independent review: the first version counted a static as verified when several symbols, or a named global, shared its address, and counted single-use statics as verified. Both now stay unchecked (below).

### (ii) A function's own switch jump tables: kind `jumptable` (`asmdiff.jump_table`, `asmdiff.compare_jump_table`)

A section-relative adrp + add into the function's own `.rodata.<symbol>` section (beside its `.text.<symbol>`) counts as a jump table only when all of these hold:
- The dispatch after it decodes: an `ldrb`/`ldrh` of the entry from the table register, an `adr` anchor, an add that scales the entry by 4 (extended or shifted register), then a `br`.
- Nothing scheduled among those instructions branches or names a register still in use.
- The dispatch has no relocated fields, and our table has no relocations of its own.

The original's table is the one at the address the original's adrp + add encode. It must:
- lie in the module's read-only data;
- hold our table's bytes over our table's whole length (up to the next table or the section's end): the same entries, width, relative targets and padding;
- satisfy the bound compare before the dispatch (`cmp` with `b.hi`/`b.hs`), when that compare is found, with no more entries than the table holds;
- send every entry to a target inside the function.

When any of these fails, a `RELOC ... jumptable` line says which, and the function is demoted, as for strings and constants. A reference into the own section that this does not decode as a dispatch (a test covers one whose `br` is replaced) stays `section`, unchecked, under the ceiling.

### (i) Guard variables and function-local statics of inline functions: kind `static` (`tools/dread/inline_statics.py`)

`asmdiff.check_relocs` still counts these as `unresolved`, and lists the ones it can locate: a `_ZGV...`/`_ZZ...` symbol of weak, global or undefined binding, reached through a GOT slot whose RELATIVE target the original gives, or through an adrp + lo12 pair. `check.py` then judges each symbol across every matching function in the tree.

**Fails the run** (`STATIC <name> <why>`):
- two matching functions encode different addresses for one symbol;
- the address differs from the row in `data/inline_statics.csv`;
- without `--update`, a symbol that would be recorded has no row yet.

**Verified** (moved from unchecked to checked `static`) only when all hold:
- one address for the symbol in every matching function, agreeing with its row;
- the address is in writable data (a guard in .bss);
- at least two distinct matching functions name it;
- no other distinct symbol is referenced at that address, anywhere in the tree;
- the address is not one a named global or function resolves to (`g_unk_`/`unk_`/`fn_<addr>` in `src/` or `include/`, a row of `data/global_names.csv` or `data/functions/`);
- a guard lies after its variable.

**Unverified, under the ceiling** (`STATIC-UNVERIFIED <name> <reason>`, the first ten per reason, then counts; does not fail): shared address, named global, single user, not writable data, guard order. The address of a single user is still recorded, so a second user is checked against it.

**The record.** `--update` adds rows and never changes one; it drops a row only when no matching function names the symbol any more. A row whose symbol is still named at its old address is kept, and a contradicting address prints `STATIC`.

### Figures (full `check.py --version 2.1.0 --update` on the merge with current `origin/main`; clean, and it changed no tracked file)

- **`static` verified:** 610 references to 83 objects.
- **Not verified, under the ceiling:** shared address 15,232 references to 1,642 objects; single user 7,966 to 2,674; named global 6 to 4. None outside writable data or out of order. `data/inline_statics.csv` records 4,403 objects.
- **`jumptable` verified:** 151 references.
- **Unchecked overall:** 40,236 relocations (unresolved 40,211, section 16, string 9): hand-written 12,147, generated 28,089.
- **`data/reloc_ceiling.csv` against `origin/main`:** 172 rows removed (28 unresolved, 144 section) and 8 lowered (7 unresolved, 1 section); none raised and none new, checked by a script over every scope. Hand-written unresolved 12,432 to 12,122, section 167 to 16, string 9 unchanged; generated unresolved 28,389 to 28,089. Function scopes 1,563 to 1,424.
- From #915 and #916: 0x71001922b0's row is gone; 0x7100594d5c lost its section row and keeps its unresolved one; 0x7100a870ec and 0x7100ee8838 are unchanged (their statics are at shared addresses).
- **Statuses** (after merging `origin/main` with #923): 97,294 functions (O 96,333, m 615, M 345, W 1); no REGRESSION, RELOC, STATIC, UNCHECKED, DUPLICATE or REFS line; `data/functions/` untouched.

### Two findings on main, fixed here

The source fixes go with the tool; the first commit has a `Verifier-Change` trailer saying why.
- **`fn_7100e9c258`** (O) had cases 2 to 4 of its switch permuted. The code and every callee matched, but the original's table sends case 2 to the default and cases 3 and 4 to what our source had as cases 2 and 3. The cases are relabelled to match the original's table; the function stays O.
- **`UnkTU1501_Movement_ovb0152.cpp` and `UnkTU1501_Reset_ovo0310.cpp`** each defined an inline `StaticZero_b152()`. Their statics carry different asm labels, but the two share one guard name, while the original has two guards. The Reset one is renamed `StaticZero_ovo0310()`; the bytes are unchanged.

### Found, not fixed here

- **345 original addresses are named by several distinct guard or static symbols:** 25 by hand-written code only, 212 by generated code only, 108 by both. The worst four have 91 symbols each: the id static and its guard for the MOVEMENT and AI reflection kinds, named by a hand-written `Kind_...()` helper and by many `refl_GetStaticStrId<...>` instantiations. Two more have 49 each (the LIFE kind's id and guard). Most are one object written as several helpers or instantiations; giving each one helper would let them verify.
- **28 addresses are both a static's and a named global's:** 17 named by both kinds of code, 9 by hand-written code only, 2 by generated code only. Among them: string and file-path pool holders (a `base::global` copy beside a lifted guard's), id-table statics (`GameManagerIdTable`, `GrappleIdTable`, `IdTable_ovb0208`), action and bit masks, rumble channel guards (one reached by hand through a `g_unk_` name), the `StaticZero` guards at 0x71726b5358 and 0x71726aec18, music-layer masks, camera and subarea mask statics, and enum-zero statics beside lifted copies. Only 4 of them count as "named global" in the figures above; the rest are already counted as shared address.
- **Own-section tables not decoded:** about 7 of the 16 `section` references left (0x7100065b14, 0x7100076020, 0x7100161410, 0x71001a080c (2), 0x71008e7708, 0x7101043f74), where the table's address is hoisted out of a loop and the dispatch is behind branches; following the register across control flow is not attempted. The rest are local `.rodata`/`.data.rel.ro` data, four of them in functions not inspected (0x7100222ab4, 0x7100414270, 0x710041440c, 0x710041b2a4).
- **Local-binding statics** (a function's own `fn_X()::s`) are not attempted: no other unit names the object, so nothing can agree with it.

### The three twins held on a ceiling (not landed here)

Re-evaluated under the tightened rules, against the twin re-harvest's objects:
- **0x7100df63a4:** 7 unresolved stay unchecked, all class (i): the id static of `ScriptId_7100df63a4()` and its guard, at addresses shared with `Kind_SCRIPT()`'s and two other symbols (shared address).
- **0x710103693c:** 3 unresolved stay unchecked, all class (i): the guard of `PresetIds_l036fb8()::s_table`, whose address is shared with 18 other guards (shared address).
- **0x710109f610:** every relocation is verified, including 1 `jumptable`; nothing is left unchecked, so it could land with no ceiling.

The first two still need a ceiling under the standing approval (class (i)), or the shared helpers merged first.

### Gates (local)

- `tools/tests` (unittest discover): 2,387 tests OK. The revised `tools/tests/test_reloc_verify.py` covers: an agreeing compiled switch; a disagreeing table (two entries swapped); a shorter original table; a table outside read-only data; an entry outside the function; another function's section; a reference into the own read-only section that is not a jump table; two functions disagreeing on a guard's address; a disagreement with the record; two symbols at one address; a static at a named global's address; a single user (unverified, recorded, a second user checked against the row); addresses outside writable data; a guard before its variable; an unrecorded symbol failing without `--update`; `--update` never changing or dropping a still-named row; the record's round trip; `check.py`'s counts and `STATIC` line.
- `policy_check.py --base origin/main`: 0 problems.
- `gen_commands.py --check`: current.
- `decl_check.py --strict --base origin/main`: PASS.
- `struct_check.py --base origin/main`: PASS.
- `fakematch.py --unset --strict`: exit 0, "7860 files: 5 reads of a variable that is not set, in 3 files; 5 marked as the original's own; 0 files not compiled" (run before the last merge of `origin/main`, which brought #923's four source files; the other gates and the check were run after it).
- `.github/workflows/check-local.yml`: `data/inline_statics.csv` is in `DECOMP_PATHS`.

**Fix six of the value differences #918 found (2 O, 3 proved, 1 no longer failing) (#923, 2026-12-05).**

Follow-up to #918: of the functions it relabelled `NON_MATCHING(major)` because `tools/equiv_test.py --any-kind` found a real value differing (13 of them), this fixes the source of six and records what blocks the other seven.

### Fixed

- **0x71011cf2a4** (`src/game_hi/fn_71011cdce8.cpp`), **O**. The bug: the original compares the flag's byte at +0x181 as stored with the new state, ours turned it into a bool first, so a byte other than 0 or 1 made ours return where the original calls the root. The old state is now the byte itself (`u8`), with a comment saying why; the function matches byte for byte.
- **0x7100e01680** (`src/game_aca57c/fn_7100e01680.cpp`), **O**. The bug: the key passed to the property read (fn_7100e03f50) stayed live over the whole block, so the second string id went to another stack slot and the id passed to fn_7100000850 held other bytes. The key now lives in its own block (its slot is reused for the id, as in the original), and the start points are read before the hash; the function matches.
- **0x7100d54f28** and **0x7100d551c8** (`src/game/UnkCollisionContacts.cpp`), **proved minor**. The bug: the hit reported to the sink (through the shared `MakeHit`) was built so that s0 held another of its sums at the virtual call than in the original. `MakeHit` now sets the index, the word and the flags first and the position as one `MakeVec3`; both are `order` now and the symbolic proof holds.
- **0x7100d53d24** (same file, same helper), was `NON_MATCHING(functional)`, now **proved minor**: the same `MakeHit` change leaves only an order difference (81% similar, from 23%).
- **0x7100ec32c0** (`src/game/UnkPlayReport.cpp`), **still major, no longer failing**. The bug: the typed value passed to fn_7100332c80 sat right below the new profile-id string, so the callee's out-parameter reached the string's data pointer before its destructor (fn_710007ecd4). The blackboard store is now an inline helper (`SetStringValue`), whose local the compiler places at the top of the frame as in the original; every stack slot now sits at the original's offset. `--any-kind` finds no difference but gives no verdict: the original's 7 release calls for the moved-from records never run, so only 75% of its instructions are covered. Note updated.

### Not fixed (restored to main's text, still major)

- **0x710007e7f8** (`CRntStringAssign.cpp`): ours calls the string destructor fn_710007ecd4 for each temporary where the original inlines it. The temporaries are `CRntString`s whose destructor is declared out of line; inlining it would change every other caller. Needs a temporary type of its own with an inline destructor, or the header's destructor made inline with the other callers checked.
- **0x7100129ff0** and **0x710012a9a0** (`SystemStartup.cpp`): putting both segments in one scope (as the original lays them out) fixes the stack object passed to fn_7100125b1c, but then the merge loops over a callee-made count read into the caller's frame 0x10 bytes sooner than the original does, because the original's frame is 0x10 larger (two more spill slots). Needs the original's register pressure.
- **0x710023b580** (`CActor.cpp`): the reflected value is stored inline in the frame and its address escapes into a new weak handle; the original's frame is 0x10 larger (it keeps the pointee pair's address in x23, one more saved register), so the stored address differs by 0x10.
- **0x7100b8b3bc** (`UnkTimelineMotion.cpp`): the virtual call's v3 holds the track length in the original and a clamp temporary in ours (the callee takes two floats; the test compares every float register the caller set). Register allocation; several clamp and helper spellings left it as is.
- **0x7100d54020** (`UnkCollisionContacts.cpp`): as the three above, a different sum of the hit is left in s2 at the sink call; the swapped copy in `MakeHit` keeps another load pairing here. Statement orders that fix it break the other users of `MakeHit`.
- **0x7100d668d4** (`CPolygonCollectionShape.cpp`): the edge returned by fn_710012436c is followed in our frame by the found-points buffer, which the callee's out-parameter overwrites; in the original the edge shares its slot with the hit. An inline helper for the query call fixes the frame size and the sharing but puts the buffer below the edge, and ours copies the contact with a call (memmove) the original does not make.

### Reusable

- A local of an inlined helper is placed at the top of the caller's frame (the inliner moves its allocas to the entry block). When the original has a temporary high in its frame, above locals declared before it, the original probably built it in an inline helper (`SetStringValue` here; the same moved a key to the top in a try on 0x7100e01680).
- A local in a block of its own frees its slot for a later one (0x7100e01680's key and string id).
- `--any-kind` compares every float register the caller set at an indirect call, so a scheduling difference that leaves another value in an unused float argument register fails it. In `UnkCollisionContacts.cpp` the order of the hit's fields in `MakeHit` decides that.
- A `bool` field the original compares as stored is a `u8` read in our source (0x71011cf2a4).

**One layout for unit 2640's id maps; fn_7100fee85c and fn_7100fee9f0 match (#921, 2026-12-05).**

One layout for unit 2640's id maps, `UnkIdMapNode_b0213` and `UnkIdMapValue_b0213` (the follow-up from #913: 0x7100fee9f0's barrier-free text could not land because the two files that use the types defined them twice). With it, both assignment functions match.

**The layout** (`include/game/UnkIdMap_b0213.h`, a header of its own; `include/game/UnkTU2640.h` stays declarations only):
- `UnkIdMapOf_b0213<Node>`: a string id, then `base::global::CRntDictionary`'s layout (allocator, flags, count, the bucket vector at 0x18, the list's tail and head at 0x40 and 0x48). Moved unchanged from `UnkTU2640_Paths_ovb0213.cpp`, where the matched copy and constructor functions use it, less the anonymous union that wrapped the bucket vector (nothing needs it: every function in the three files matches without it).
- `UnkIdMapNodeOf_b0213<Value>`: key, value, list next and previous, next node of the bucket (the next link at 0x58 and the node size 0x70 are the allocation size and the offsets the two functions read; static asserts hold them).
- `Insert(key, value)`: the inlined insertion both functions have (the bucket from the key's `CStrId::Hash()` modulo the bucket capacity, read even with no buckets, as the original does). It copies the value with a `CopyConstruct` overload per value type.
- Two instantiations, because the two maps' values are copied by different functions: `UnkIdMapValue_b0213` (values copied by fn_7100fed7b0, a map of the Paths unit's `UnkIdArrayNode_b0213`) for fn_7100fee85c, and `UnkNamedMapValue_b0213` (copied by fn_7100fed9dc, a map of the Records unit's `UnkMapNode_ovb0214`) for fn_7100fee9f0. Both values are 0x50 bytes with the same shape; a distinct type per copy function is what lets one overload set pick the callee.
- fn_7100fed9dc's declaration moves into `include/game/UnkTU2640.h` beside fn_7100fed7b0's.

**Users switched:** `src/game/UnkTU2640/fn_7100fee85c.cpp`, `src/game/UnkTU2640/fn_7100fee9f0.cpp` (each had its own copies of the node, value, map and hash-view structs; all gone, the hash comes from `CStrId::Hash()`), `src/game/UnkTU2640/UnkTU2640_Paths_ovb0213.cpp` (takes the template and the value alias from the header; its 18 functions still match). `UnkTU2640_Records_ovb0214.cpp` is unchanged (still matches).

**Status changes:**
- 0x7100fee9f0: M (functional) -> O. The text has neither of its two empty barriers nor the memcpy that stored the previous-node pointer; #913's text was not kept anywhere, so this one is new: the copy-assign loop written as an insertion through the map's own `Insert`.
- 0x7100fee85c: m -> O. The same `Insert` fixes the order difference its minor note described (the source value's address now forms where the original forms it).

Reusable: a node insertion inlined into a copy loop matched once the insertion was written as a member taking the key and value by reference; the references fix where the value's address is formed, which the barriers had been forcing.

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

**Triage nine minor-marked functions the emulator test fails (#885, 2026-12-02).**

Nine functions marked `NON_MATCHING(minor)` fail the emulator test (`tools/equiv_test.py --any-kind`). This triage checked each against the original's instructions to see whether our source does something different. One had a real difference, and it was harmless. In all nine, the fail itself comes from the test. No status changes.

### Real difference, fixed

- **Reading the tunables file** (0x710013b0e0; `src/base/UnkTunableRegistry.cpp`).
  - What was wrong: when the file is written back, the original writes the final NUL from a `""` literal of this function's own. That literal sits at 0x7101647ccc, where the linker merged it into the tail of the `"bifsv"` prefixes. Ours wrote it from `g_empty_text` (0x710162e2ed). Both point at a NUL byte, so the file gets the same bytes, but the pointer passed to the write routine (0x710007c450) differs.
  - The fix: the call now passes `""`. The clause about another empty string is gone from the mark's reason. `ref_check.py` finds nothing.
  - What the test still does (two test faults, below): it still places our `""` at 0x710162e2ed (class E). With that placement forced to the original's, the next difference is the pre-construction contents of a stack string object (a class D variant).
  - Status: minor before and after; no verdict recorded.

### Faults of the test (source and marks unchanged)

- **0x7100134a60, 0x7100134eb0, 0x71001351b0** (`std::__sort3/4/5` for the 0x160-byte tunable entries; `src/base/tunable/CTunable/fn_7100134020.cpp`). **Class G**, for a C library function.
  - `equiv_test.strict()` empties `pcode_emu.MODELED`, so `strcmp` counts as an unknown callee. In a CLOBBER round, `Machine.call` rewrites all memory outside the stack at the comparator's `strcmp`.
  - The original's compiler knows `strcmp` writes nothing, so it reuses the entry's id pointer it loaded before the call. Ours reloads it after the call, which is exactly what the mark says. In the emulator, the reload then sees the clobbered word (one input: the original's register held the real pointer and ours reloaded 2), and the move-assign at 0x7100133054 gets a different temporary.
  - With `strcmp` kept modelled: 0x7100134a60 and 0x71001351b0 `behaves`; 0x7100134eb0 is `inconclusive` (80% coverage), with no fail.
- **0x710027563c** (the nav mesh loader; `src/game/navmesh/CNavMesh.cpp`). **Class D variant: a stack slot reused for a second object.**
  - At the call to CStrId_Construct (0x71000003d4), the bytes of the id object it is about to build differ.
  - The original's compiler puts that object in the slot of the 4-byte count just read through CRntFile_Read, which is dead once the count is in a register. Ours gives the object a slot of its own. Rule D exempts only bytes the original never stored since the entry, and here the read's out-parameter fill had stored into that slot.
- **0x710013b0e0**, the remaining fails after the fix above:
  - **Class E (new): an equal-content literal placed by content.** `original_place` puts a literal at the first of the original function's references that holds the same bytes. For `""`, that is `g_empty_text` (0x710162e2ed), not 0x7101647ccc, the address the original passes at that call.
  - **Class D variant:** the 0x148-byte string object passed to its constructor (0x710007e6e4) holds different dead leftovers. The two frames lay out their temporaries differently (frame 0x970 against 0x9f0).
- **0x71000934b8** (`SetAttribute`; `src/base/reflection/UnkReflAttrs.cpp`). **Class J.**
  - The "refused" bool at +0x14 of the record the lookup returns is a callee result that the input sets to 0x68.
  - The original tests bit 0 of the byte xor 1; ours tests the byte for nonzero. The two agree for 0 and 1, the only values a bool may hold, and the mark says so.
- **0x71001587f0** (`src/game_s7/fn_71001587f0.cpp`). **New class: an out-parameter fill wider than its object.**
  - fn_710015c1e0 gets `&depth` in x0 and the 4-byte format by reference in x4. The format sits right below `depth` in ours and 8 bytes below it in the original. This is the different slot the mark describes.
  - The emulator fills each stack argument with 8-byte words, `range(0, max(extent, 8), 8)`, so ours' format fill overwrites the low half of `depth`. The load from `depth` that feeds the call to 0x71001611e0 then reads other memory.
- **0x710006deac** (the pads' update; `src/base/input/UnkPadVibration.cpp`). **New class: an object's extent cut by a local whose lifetime does not overlap it.**
  - Only bytes 80..87 of the 0x438-byte ControllerSupportArg passed to `nn::hid::ShowControllerSupport` differ.
  - The object's extent stops at the next frame address the function forms anywhere. In the original that is offset 88; in ours it is offset 80, the address of a pad-loop local the compiler placed in the same frame bytes.
  - So the out-parameter fill of the SetDefault call (0x7101239400) covers bytes 80..87 in the original only, and ours compares what its loop left there.
- **0x710010e470** (`std::__sort` for the boxes; `src/game_s7/fn_710010e470.cpp`). **Class B.** At the function's recursive call to itself, the test compares v0 (5 against 0). The callee takes three pointers and no floating-point argument.

### Anything reusable

- Unit tests for the harness, one per class above:
  - **Library functions under `strict()`:** a pointer loaded before a `strcmp` call must equal the same pointer reloaded after it. `strcmp`, `strlen` and `memcmp` write no memory, and `memcpy`/`memset` write only their destination.
  - **Constructor storage:** the bytes of an object passed to its constructor are not compared when the only earlier stores into them were for a dead object in a reused slot.
  - **Empty literals:** a `""` our code passes must be placed where the original's call site points, not at the lowest equal place.
  - **Out-parameter fills:** a fill stays within the object's extent, even below 8 bytes.
  - **Extents:** an object's extent is not cut by the formed address of a local whose lifetime does not overlap it.
  - **Bool loads:** a bool loaded from memory holds only 0 or 1.
- An empty string the original passes is not necessarily `g_empty_text`. Where the original points at a `""` merged into the tail of another literal, the source wrote a literal of its own.

**equiv_test: resolve member comments, clone instances, in-object helpers and crosswise statics (#884, 2026-12-02).**

`tools/equiv_test.py` could not judge 43 of the 336 `NON_MATCHING(minor)` functions of the `--minor --unjudged --any-kind` dry run: each stopped at `unresolved <name>`. This finds why, resolves the names that have a sound address, runs an out-of-line copy of an inline function in place where the original inlined it, and leaves the rest `inconclusive`. No verdict is recorded and no source changes: none of the 43 now `behaves`.

### The causes (43 functions)

| Group | Functions | Cause | Now |
|---|---|---|---|
| M | 31 | An out-of-line `operator=` the source declares beside its class with a trailing `// fn_<addr>` comment (`UnkHandleA/B_<x>`, 26 functions, `fn_71002a5d1c`; `UnkEntry_7100134020`, 5, `fn_7100133054`). `asm_labels` only read such comments on constructors, destructors and vtables. | resolved |
| K | 3 | A clone instance called by its instantiation's name (`CRntVector<UnkCloneElem<UnkClone_fn_<addr>, 8>>::GrowAt`, `refl_KeyedFind<UnkClone_fn_71000a53c0, ...>`): nothing mapped the name to the address src/clones/ instantiates it at. | resolved |
| P | 2 | A weak out-of-line instance of an inline template member defined in our object (`CRntVector<UnkTunableLine>::GrowAt`, `CRntVector<UnkIdKindKey>::EmplaceBack`) where the original inlines it: no address exists. | run in place |
| S | 2 | Function-local statics left unpaired: a post-indexed load (`ldr x8, [x23], #8`) moved its base onto the guard, so the object was taken for acquire-loaded (0x71001587f0); and fifteen objects whose first-formed order differs from the original's, so the in-order pairing was crosswise and was rejected (0x710092f204). | paired |
| X | 8 | No sound address without a new name or annotation (below). | still `inconclusive` |

(0x710027563c is in K and P.)

### How each resolves, and what is compared

- **M**: `asm_labels.scan_members` reads `Ret name(params) [const];  // fn_<addr>` inside a non-template class body; `Labels.lookup_member` matches class, member and parameter types, own source first, then headers, two addresses for one member resolve to nothing. Used by `equiv_test` only (`member_address`, for symbols the object refers to and does not define); check.py's resolver is unchanged. A wrong comment cannot pass: the call's target is compared with the original's. For every function of the 31 the original does call the named address.
- **K**: `clone_names` reads the explicit instantiations of src/clones/ (`template <ret> <name><..., UnkClone_fn_<addr>, ...>(params);`, byte-identical to the original, which check.py checks), and `clone_address` takes the one address whose instantiation has exactly our name, template arguments compared by value (`0xc0` = `192u`), parameters left out. The tag alone is not enough: another member of the same instance is another function and stays unresolved.
- **P**: `pcode_emu.load_object(helpers=True)`: a direct `b`/`bl` to the start of a function the object defines that has no address in the original keeps the object's own copy and is listed in `helper_calls`; the run executes it in place (the existing path for a lift's call into a helper of its own object), so its loads, stores and calls are part of our function's events and are compared with the original's inlined code; there is no call event for it. Any other reference to it (its address taken) is still unresolved. `helper_verdict` leaves the function `inconclusive` when anything inside a helper is unresolved (the caller checks only the function's own range) or when the original calls or branches to a function our function and its helpers never name (a helper standing where the original calls an out-of-line copy of its own would make a `fail` that is the harness's). The helpers' instruction words join the P-code prefetch.
- **S**: `original_targets` drops a register written back by a pre- or post-indexed access from what it tracks. `pair_statics`, when the in-order pairing of objects is crosswise by the guard regions, pairs each object with the one unnamed, unacquired writable place the original forms under the guard its own guard is paired with (`by_region`): every object must sit under a paired guard, at the same addends, distinct objects at distinct addresses, or nothing is paired. Guards keep their in-order pairing. Before, such a function paired nothing. The pairing still makes both versions read and write the same guard and object, and the initialisation each guard runs is compared.

### What still cannot be resolved (8)

- 0x7100b921e0, 0x7100b94320: the vtable of a `std::function` `__func<__bind<...>>` the compiler emits in our object; the original's copy has no name.
- 0x7100082c38: `vtable for base::UnkDefaultAllocator`; include/base/UnkDefaultAllocator.h gives its address in prose only, not as `// vtable g_unk_<addr>` on the struct, so no tool reads it (a one-line annotation would).
- 0x7100c07f58, 0x7100c08060: `vtable for UnkRecord58`, no address declared.
- 0x7100d51368: `vtable for UnkLocalQuery` has no address, so its static `NoContact()::s_none` cannot be paired (the original forms two unnamed places, ours one).
- 0x71008da6c0: the inline `CStrId::~CStrId` passed to `__cxa_atexit`; the original passes `CStrId_Destroy` (0x710000051c), which the header names in prose; an inline definition has no annotation form a tool reads.
- 0x7100227448: `UnkName::UnkName(const char*, bool)` and a `UnkClass` constructor template are declared in this file without an address.

Each needs a new name or annotation, out of scope here. Guessing them from the function under test would make the compared value equal by construction.

### Old -> new verdicts (the 43, `--any-kind`, one process)

inconclusive 43 -> fail 7, inconclusive 36 (28 now stop on coverage or the alias limits instead of a name; 8 as above). No `behaves`, so nothing is recorded and no mark changes.

The 7 `fail`s (marks and code unchanged):
- 0x710013b0e0: a call to `CRntFile_WriteElements` passes another empty string's address (the mark itself says the final NUL is written from another empty string).
- 0x7100134a60, 0x71001351b0, 0x7100134eb0: an event before the original's fault (the original faults on a load ours makes after a call).
- 0x710027563c: an event before the original's fault.
- 0x71001587f0: call 144's `x0` differs.
- 0x71000934b8: an event before the original's fault.

For each M and K function, the original's own code calls the address now resolved.

The table's `inconclusive` rows with an unresolved-name detail: the 5 of `CAbilitySonar` (`UnkHandle_7100336ca0::operator=`) now resolve and stop on coverage (still `inconclusive`, rows unchanged); 0x7100d54d78, 0x7100d56604 (statics of functions with an unnamed vtable or no guard pairing) and 0x71003aad48 (`vtable for UnkNode_71003aad48`) still do not. The other functions in the same files kept their verdicts (5 `proved` rows proved again, 0x7100d53d24 `behaves` again, the dry run's 4 `fail`s fail again).

### Nothing else moved

- `RULES` is not raised. The changes only resolve names that were unresolved before: for every function of data/equivalence.csv and of the dry run that could be loaded with all its names resolved (608, all but 6 table rows defined under a data/functions/ name, which use no statics or none this touches), `load()` gave the same function bytes, branch targets, data, registered functions and guards, and the same paired statics, under the old and the new code. A function with an unresolved name can only be `inconclusive`, so no verdict a function could already reach changes; rows stay current (as #847 and #851 did not raise it for changes that alter no verdict).
- A sample of 20 dry-run functions (every 7th `behaves` and every 3rd `fail` by address) was judged again: 10 `behaves` and 10 `fail`, each the same verdict as before.

### Tests

`tools/tests/test_equiv_resolve_names.py`: member comments (resolved, scope, overloads, ambiguity, and a class template's member, a constructor or an undeclared member staying unresolved); clone names (by value, and another member or other arguments of the same tag not resolving); helpers (loaded with a compiled fixture: a direct call runs our copy, its address taken stays unresolved, without `helpers` nothing changes; `helper_verdict`'s three cases; an emulated run where a helper's store agrees with the original's inlined store and a different one differs); writeback; pairing through guards (crosswise order paired, two candidates or one object under two guards pair nothing). `GuardRegions` in test_equiv_test.py now expects crosswise objects to pair through their guards.

### Reusable

- `Labels.lookup_member` reads the `// fn_<addr>` comments the hand-written handle classes already carry; check.py could take the same labels to check those relocations (not done here).
- Five vtables and two special members above would resolve with a one-line annotation each.

**Unset reads: -Wconditional-uninitialized; NOTE-STALE; exact fn_<addr> symbol mapping; low source items (#883, 2026-12-02).**

Closes review Q5 (2026-12-01) and four low items.

**Q5, unset reads.** `tools/fakematch.py --unset` now also passes `-Wconditional-uninitialized` (the warning that sees a read a loop's earlier pass or a flag decides). Its message form ("may be uninitialized when used here") is parsed with its declaration note, so the "unset in the original" mark works for it as for the other two. A file that does not compile is no longer a silent pass: it prints `UNSET-NOT-COMPILED <file>: <first error>`, and `--strict` fails on it. Every hand-written source compiles today (0 of 7602 failed in a whole-tree run), so any such line is new; that is why the failure applies to all of them. The flag stays on in CI (`--unset --strict`), since its findings were few and are settled here.

The new flag found three reads in hand-written sources:
- `fn_710021e874` (`src/game/UnkTU324/fn_710021e874.cpp`, `first`): the source was wrong. The original works out the ring's end from its entries; the source read a pointer before setting it. The loop now compares with `entries + 64` and wraps to `entries`. Still a byte match.
- `fn_71000312c4` (`src/game/UnkTU39/UnkTU39_FloatKeys_ovb0250.cpp`, `prev`): the compiler could not tell that `prev` was set whenever it was read. Starting it at null changes no code and is what the loop's first pass sets anyway. Still a byte match.
- The inline `SlotOrNode` behind 20 functions in `src/game/UnkTU2772/UnkTU2772_audio_ovb0148.cpp` (`result`): never read unset (`useSlot` stays true until `result` is set). The original leaves the variable with no initial store, and giving it one adds an instruction to the two functions that differ (0x71012151e4, 0x7101215288). The variable's declaration is now marked as declared unset in the original, with the reason. This is a judgement call on the mark's wording: the original reads no unset value here.

`fn_7100219588`'s `y` was the fourth hit and was already covered by its existing mark. Generated sources are not scanned, by design (`hand_written()` leaves out `progress.GENERATED_DIRS`). A one-off run over them finds 28 reads in `src/lifted/` (lifted register variables) and 1 in `src/reflection_statics/own_00.cpp` (a lifted body whose jump passes a static's initialisation). Those are generator work and are not changed here.

**`check.py` NOTE-STALE** (item 2): `NOTE-STALE  <addr>  matches, but <file> still marks it NON_MATCHING(<kind>)` is a warning, following the shape of EQUIV-UNJUDGED. It fires only when the file carrying the note itself compiles the function to a match. Another file's match does not count: the Phase 3 sample `src/flag_id/fn_7100227448.cpp` keeps its true note although the generated definition matches. This run found 9 stale notes, and they are removed (comments only, every function still O): 0x71000a57f8, 0x71000d2e54, 0x71001a7310, 0x710031e030, 0x710031eaa0, 0x710031f110, 0x710031f550, 0x7100aee918, 0x710105d328. Most were leftovers whose function had moved to another file. Test: `tools/tests/test_check_notes.py`.

**`asmdiff.symbol_address`** (item 3): the review asked that a compiled function map to an address only when `fn_<addr>` is the whole last component of its name. Done that strictly, the rule would unmap 9,717 matching functions. Those are template instantiations named through a tag in a template argument (`refl_RegistryMapInit<UnkRefl_fn_<addr>>`, `refl_Begin<UnkClone_fn_<addr>*>`, the documented convention in `port_link.py`), plus 8 constructors of sample classes named for their address. So the rule is narrower. An address counts when `fn_<addr>` is a whole length-prefixed identifier of the mangled symbol, in any scope. It also counts when the identifier is a whole tag ending in `_fn_<addr>`, as long as that tag is not the free function's own name. It is no longer taken from inside a longer identifier (`fn_<addr>_helper`, `fn_<addr>0`, `Myfn_<addr>`). Over all 103,335 compiled functions in the check cache, the new rule maps every symbol exactly as the old one did, and this branch's `check.py --update` changed no status. `port_link.py` (port tooling, on hold) still uses the old search.

**Literals** (item 4): `~0ul`, `1ul << bit`, `& ~3UL` and `0x427ul >> kind` become `u64`. The five files match as before.

**Header**: `include/game/UnkLanguageText.h` now includes `base/global/timeline/CEvent.h`, where its three callees are declared. `include/base/reflection/ValueOps.h` and `include/game/CEmmyGrabSamusAttackStatics.h` already compile alone with the project flags and are unchanged.

**Draft**: `drafts/base/global/CRntVector/AssetName_pilot.cpp` is left unindexed. It is not the draft of one function: it is a pilot that instantiates six CRntVector<AssetName> members. Five of them match in src/ now. The sixth, InsertMove (0x710001ead8), has its own draft, whose index note already points at the pilot. The index holds one draft per address, so filing the pilot would replace that draft.

`check.py --version 2.1.0 --update`: 97024 functions in src/: O 96282, m 581, M 160, W 1; no REGRESSION, no RELOC mismatch, no data/functions/ change.

**Review low items: tools and documents (#882, 2026-12-02).**

Low items of the 2026-12-01 independent review (`docs/reviews/2026-12-01/followups.md`, "Still open"), tools and documents only; no `src/` or `include/`.

- `tools/journal_sync.py`: `insert()` puts the entries after the marker whatever follows it (a blank line, a line break, the end of the file), and exits with a message when nothing was inserted although there were entries. Test: `Insert.test_entries_go_in_when_no_blank_line_follows_the_marker`.
- `tools/verify_dump.py`: a missing module (`main`, `rtld`, `sdk`, `subsdk0`), a module `nso.load` rejects and a segment with no hash flag are each a failure with a message. Tests in `test_verify_dump.py` (the old "unchecked segment is fine" and "no files is fine" tests now say the opposite).
- `tools/nso.py`, `tools/nso2elf.py`: `load` refuses a file shorter than the header, a segment outside the file, a decompressed size no LZ4 block could give (255 times the stored size) before allocating, a bad LZ4 block and a module name outside the file; `read_module` refuses overlapping segments or a gap over 1 MiB before allocating the image; `nso2elf.main` prints the message and exits 1 for malformed input. Tests: `MalformedHeaders` in `test_nso2elf.py`.
- `tools/setup.py`: the RomFS manifest is sorted by `manifest_order` (the POSIX relative path's parts, case-insensitively, then the path). That is the order a Windows `sorted(Path)` gave, which the committed `manifest_sha256` in `data/hashes.json` was computed in (checked on the 2.1.0 dump, read-only: it reproduces that hash; plain POSIX string order does not), so the committed hash stays valid and every platform now agrees with it. Tests: `test_manifest_order_...`, `test_hash_romfs_sorts_by_the_same_order`.
- `tools/ref_check.py`: `named()` matches a name as a whole word (`memmove` is not in `memmove_s`); an address may follow `0x` or `_` but not further hex digits. Test: `test_an_import_is_named_as_a_whole_word`.
- `CONTRIBUTING.md`: rule 4's generated list now matches `.gitattributes` (adds `src/tables/`, `include/reflected/`, `UnkClassGetters.h`, `docs/commands.md`); the branch prefix is `claude/`.
- `docs/reference.md`: the compiler summary lists `-ffunction-sections`, `-fno-strict-aliasing` and `-std=c++1z`, as `tools/buildcfg.py` has them.
- `docs/references.md`: Lua 5.1.4 is in the vendored list (`lib/lua/`); the "planned, not yet vendored" row is gone.
- README card: `tools/status_card.py` now appends the date found in HANDOFF's Linux-executable row to the "Linux build" state; regenerated with `--write` ("Boots into gameplay (2026-11-09)"; the date is from HANDOFF's row, which cites the journal). Test: `test_linux_row_carries_the_date_of_its_last_run`.

Skipped: `tools/port_addresses.py` (port work is on hold). Not in this pull request: the low items in files other workers are in (`equiv_test.py`, `trymatch.py`, `drafts/` index and others).

Tests: `python -m unittest discover -s tools/tests -t .` passes (2123 tests); `policy_check.py --base origin/main` 0 problems; `gen_commands.py` changes nothing but line endings, so `docs/commands.md` is not in the diff.

**Batch tools: screen spellings, idempotent harvest, caps under the lock, compile time limit (#881, 2026-12-02).**

**T2, the model-output screen missed spellings of forbidden forms.** `FORBIDDEN` matched `asm`, `__asm__`, `volatile`, `__attribute__` and `#pragma` only. It now refuses, when a candidate has more than the text it replaces:
- `__asm` (and `__asm__`, `asm`), `__volatile`/`__volatile__`, `__attribute((...))` as well as `__attribute__`;
- `_Pragma(...)` and `__pragma(...)`;
- any preprocessor directive but a project include (`#include "..."`), introduced by `#`, the digraph `%:` or the trigraph `??=`, with line continuations joined first: this covers a `#define` that renames or token-pastes a keyword, `#if`, `#line`;
- digraphs and trigraphs (`<% %> %: <: :>`, `??x`; `<::` stays `<` `::`);
- a raw string literal and a digit separator (`1'000`): the comment and string masking (`fakematch.strip_comments`) misreads both, so everything after them on the line was hidden from every pattern; a probe hides an `asm` barrier that way;
- a `// build-flags:` line: `tools/buildcfg.py` reads compiler flags from a source's first 40 lines, and a candidate lands within them (a known flag changed codegen; an unknown one raised `ValueError` and stopped the harvest; both compile paths now also catch that).

The keyword spellings are one definition in `tools/dread/forms.py` ("spellings"), used by the screen and by `fakematch.py`'s `barrier` and `volatile` kinds (and its `ALONE` barrier line). Over the tree, read-only: `fakematch.py --list` gives the same hits before and after on `src/` (10,327 lines) and `drafts/` (1,877): no new hit. The screen's counts over whole files are unchanged for asm, volatile, attributes and pragmas; the new kinds find no digraph, trigraph, raw string or digit separator anywhere in `src/` or `drafts/`; directives are found where expected (headers' `#pragma once` and angle includes, and, inside braces, 13 `#define`/`#undef` pairs, 10 `#pragma` and 9 `#if` blocks in `src/` and one of each in 3 drafts). The screen compares a candidate with the text it replaces, so a function that already has a directive may keep it; a candidate that adds one is refused, as the review proposed.

Left: **the IR check.** At screen and grade time the tools hold the candidate's object, not its IR, and inline asm or a new attribute is not recognisable in an object. It would take a second compile of each candidate with `-S -emit-llvm` (about doubling harvest compile time) and a scan for `asm sideeffect`, `module asm`, `volatile` loads and stores and `alwaysinline`/`noinline`/`optnone` attributes the replaced text's IR does not have. Also left: `progress.py` does not read the shared spellings (it counts fakematch's kinds, which do), and `__builtin_expect`/`__builtin_unreachable` are not screened (not in the review's list).

**T3, a second harvest of a first-draft run was not idempotent.** A match already appended was appended again (or, in its own file, failed to write and was filed as a draft); a draft already filed was reported "nothing"; `drafts/INDEX.csv` was written once at the end, so an interrupted harvest left draft files without rows, and the next harvest could not file them. Now: a match an earlier harvest wrote is recognised (`filed_match`: the unit's file defines the function and holds the text, or its own file is the very text); each draft goes through `drafts.add`, which writes its own index row at once (`file_first_draft`); a row whose file holds the same text is kept as it is, and a draft file without a row (the harvest stopped between the two) gets its row (`add --replace` of the same text). A different draft of the function is left alone, as before. `drafts.write_index` writes beside the index and renames, so an interruption never leaves a truncated index (a stray `drafts/INDEX.csv.tmp` at worst).

**T5, batch budget guards.** `name_batch.py submit` of a `match-*` run skipped `match_batch.py`'s pool caps, and the "already submitted" check ran before the lock. Every kind's cap is now one table, `name_batch.KIND_CAPS` (member 40, match-clean 80, match-near 80, match-first 150), checked in `name_batch.cmd_submit` under the submit lock whichever tool submits; `match_batch.POOL_CAP` is derived from it and `match_batch submit` passes its `--cap` through instead of checking outside the lock. The already-submitted check is inside the lock. Left, a design point: the ledger stays at `build/name_batch/ledger.csv`, per clone (worktrees share it through the `build` junction). Moving it to a per-user folder keyed by repository would take: the path in `name_batch.STATE`/`LEDGER` (and the run folders, or the ledger alone with run folders kept per clone), a one-time move of the existing ledger and run folders, `SubmitLock` beside it, the docs that name `build/name_batch/`, and a decision on whether run folders (requests, results, work) belong per user or per clone. A second clone on the same machine is the case it covers; reconciling with the API's batch list before a submit (the review's other proposal) would cover a second machine as well.

**T6, model output was compiled with no limit.** `tools/dread/limited.py` runs a compile with a time limit and, past it, kills the whole process tree (`taskkill /T` on Windows, the process group on POSIX: clang 9's driver runs the compiler as a child process), then reports the text as `did not compile in N s (killed)`. Used by `match_batch.py`'s candidate compiles and `drafts.py`'s grading and `build-check`; both tools take `--compile-timeout` (default 60 s). Measured: 2,444 candidate compiles of the existing match runs (scratch source written to object written, 8 at a time) took a median of 0.12 s, a 99th percentile of 0.76 s and at most 1.52 s; the six largest sources of `src/` (340 to 450 KB, generated) compile alone in 1.1 to 2.6 s. Left: a memory limit. On POSIX it is one `setrlimit` in the child; on Windows it needs a job object through the Win32 API, which is not simple, and a limit on one system only would make a grade depend on where the harvest ran. Template-depth and constexpr-step flags were not added (Clang's defaults already bound them; the time limit covers the rest).

**Low items.**
- `match_batch.py`'s `asked_before` counted every item of a submitted run as asked. Now a fetched run counts only the answered ones (`answered`: succeeded, not cut off at `max_tokens`); errored, expired, cancelled and cut-off requests are asked again by the next build. A submitted run not yet fetched still counts whole.
- `name_batch.py apply` passed the model's name to `rename.py` positionally. It now passes `--reason=<reason> -- <address> <name>` (`rename_command`) and refuses a name starting with `-` before it gets there (listed in `apply.md`).
- `name_batch.py`'s `make_client` checked only `ANTHROPIC_BASE_URL`. It now removes every `ANTHROPIC_*` variable from the environment for the duration of the client's construction (the SDK reads its key, auth token, profile, config folder, federation variables, custom headers and base URL there) and passes `base_url` explicitly; the environment is restored afterwards. The key still comes from `DREAD_NAMES_API_KEY` alone.
- `drafts.py promote --verdicts` took verdicts by address. It now takes one only when its `digest` is one of the code the draft compiles to now (`equiv_test.digests`, either format); otherwise the draft is "not yet", with "a verdict of other code".

**Tests.** Each change has a test that fails on `main` and passes here (checked by running the new tests against `main`'s tools): the review's probes in `test_match_batch.Screen.test_no_new_forbidden_form_in_any_spelling` (and what the spellings leave alone), `test_fakematch` for the spellings, `test_first_draft.Harvest` (harvest twice; a draft file without its row; another text for a drafted function; the index replaced whole; the harness now runs `drafts.add` and the index for real on the made-up tree), `test_name_batch.Safety` (a match run's pool cap via `name_batch`, the submitted check under the lock, a dashed name, `rename_command`), `test_name_batch.Credentials` (no `ANTHROPIC_*` variable visible while the client is built), `test_match_batch.Budget.test_a_request_without_an_answer_is_asked_again`, `test_drafts.FileVerdicts`, and `test_limited` (a parent and its heartbeat-writing child both killed at the limit; a timed-out compile recorded as not building in both tools). The whole tool suite: 2,082 tests, OK.

**Reusable.** `tools/dread/limited.run(cmd, timeout, **kw)` for any subprocess whose input is not trusted; `forms.ASM`/`VOLATILE`/`ATTRIBUTE`/`PRAGMA`/`DIRECTIVE`/`DIGRAPH` for any other text screen.

**Check the function list against its base, the dump and its generator (#880, 2026-12-02).**

Closes review finding V5 (2026-12-01): `data/functions/main_XX.csv` is the denominator of every progress figure, and nothing checked it. A row's address or size, a removed or added row, or a `U` turned `L` moved every percentage and still passed every check. `lost_matches.py` only makes sure an `O` row stays `O`.

**The rule.** The list's addresses, sizes and `L` flags are generated, never edited. One new tool, `tools/fnlist_check.py`, has two halves:

- **Hosted, data only (`--base`, `policy` job, standard library only):**
  - The table on its own: each row is in the file for its MiB with the six columns, addresses rise, no rows overlap, sizes are positive, and a row is `L` exactly when the generator's library rule says so. That rule now lives in `tools/dread/library.py`, which both the generator and the check import.
  - Against the base, no row is added, removed or resized, and none moves into or out of `L`. Such a change is allowed only in two cases. The first is when the pull request also changes the generator or its tracked inputs (`tools/gen_functions_csv.py`, `tools/dread/library.py`, `data/library_symbols.csv`, `tools/recon/`, `tools/ghidra/`); the self-hosted check then regenerates the list. The second is a row per address that the pull request adds to `data/function_list_changes.csv` (`address,change,reason`), as with `data/demotions.csv`. That file does not exist yet; it is the way out for a change no tracked file records, such as a new Ghidra export.
  - The check prints the counted (not `L`) functions and bytes on both sides.
  - Names, subsystems and `O/m/M/W/U` moves are not this check's business.
- **Self-hosted, with the game files (`--version 2.1.0`, `check` job, every run, about a second):**
  - Every address and size is the one the generator derives: the new `gen_functions_csv.extents()` reads `.eh_frame`, then Ghidra's export.
  - Rows lie inside the text section, except import placeholders, which lie past the module's end.
  - The rows the generator classes as PLT stubs or padding (`non_code`) are exactly the `linker`/`import` rows.
  - Every byte no row covers is padding, the module header (MOD0) or the PLT header (PLT0).
  - Failure lines print addresses only, never the word found.
- **`--derived`** also runs `gen_functions_csv.py --out build/fnlist/2.1.0` (new option; `data/` is left untouched) and compares the result with the committed list. A row present on one side only, a different size or a different `L` flag fails. Name, name-source and subsystem differences are counted, not failed. It runs when the changed paths match the new `FNLIST_PATHS`, and on every nightly and manual run, beside the `abi_facts.py --check-result-used` step and wired the same way.
- `DECOMP_PATHS` gains the generator, `fnlist_check.py`, `tools/recon/reflection.py`, `data/library_symbols.csv` and `data/function_list_changes.csv`. `test_decomp_paths.py` fails when a module either tool loads at load time is missing from `FNLIST_PATHS` or `DECOMP_PATHS`.

**What the history showed.** I scanned all 654 non-merge commits that changed `data/functions/`, from 2026-10-15 to today:

- No address or size changed after the list was first generated (2e8c6b8d2), and no row came or went.
- Every move into or out of `L` came with a change to `tools/gen_functions_csv.py` or `data/library_symbols.csv`:
  - status codes adopted (1,429 rows; c6a92aa73);
  - vendored Lua (210 rows into `L`, 25 out; 895b2dd95);
  - dlmalloc (5 rows into `L`; 773a734ee);
  - the game's own Lua functions are not library code (31 rows out of `L`; 5c13574d3);
  - an inferred `runtime?` is not library (33 rows out of `L`; 3af7799c6);
  - non-code entries are `L` (1,088 rows into `L`; 2c2a50fa0).

So the generator-coupled rule fits every legitimate change so far. A check of older commits against today's library rule fails some of them, because the rule itself changed later (773a734ee predates the Lua rule); that is expected.

**What ran on main (3e76b8f2c), on the owner's PC:**

- `--base origin/main`: passes in about 1 s. 101,374 counted functions, 18,771,988 bytes.
- `--version 2.1.0`: passes in about 1 s. 104,017 rows. Text section 19,115,024 bytes, and the last row ends exactly there.
- Between rows there are 3,899 gaps, 31,264 bytes in all. 3,898 are padding. The one that is not, 44 bytes at 0x7101238d54, is filler plus the PLT header (PLT0) just before the first PLT stub. The check accounts for it by rule, not by an exception. So does the 0x30-byte module header before the first function.
- `--derived`: passes. Regenerating took 75 s (116 s on the first, cold run). The regenerated tables are byte-identical to the committed ones, every column included.
- No disagreement on main and no exception list needed.
- Run against real data with temporary edits, since reverted (one row's size, one row removed, one `U` set to `L`): both halves reported each edit.

**Only CI will exercise:** the two workflow edits. That covers the `policy` step, the `changes` job's new `fnlist` output, the `check` job's step and its `DERIVE` condition, and whether the runner's Python (`DREAD_PYTHON`) has `mercury_engine_data_structures` and `llvm-cxxfilt`, which `--derived` needs because it runs the generator. Locally I ran the tool with the repository's venv, and the `--base` mode with the dump's dependencies blocked from import, as the hosted job has them.

**Not covered:**

- A subsystem change that turns a row into library code passes `--base` only if the status also moves to `L`, and that move is refused without a generator change. The derived names that decide a subsystem (reflection, RTTI) come from modules `gen_functions_csv.py` imports inside `main()`, which are not in `FNLIST_PATHS`. A change to them is caught by the nightly regeneration, not on its pull request.
- A re-export of Ghidra's analysis changes nothing tracked. Its pull request needs `data/function_list_changes.csv` rows, and the runner's `build\ghidra_export` has to be the new export.
- A push to `main` runs no `--base` comparison; its pull request already did.

Tests: `tools/tests/test_fnlist_check.py` (18 tests on synthetic tables) and one new test in `test_decomp_paths.py`. The full suite ran 2,084 tests, OK. `policy_check.py --base origin/main` and `gen_commands.py --check` are clean.

**Policy check catches a listing in comments; lean coordinator files only a job's own draft (#879, 2026-12-02).**

Two small tool defects found by an independent review (T7, T8). Tools and their tests only.

**T7: a listing pasted as comments passed the policy check.** `tools/policy_check.py` only matched runs of four
lines that started with an address. The rule now enforced: even one line that is (optional leading whitespace and
comment markers `//`, `/*`, `*`, `#`, `;`), then an address in the game's range (ten hex digits starting 71, with
or without `0x` and the colon) or a `0x` offset followed by a colon, then optional encoding bytes (one 8-digit word
or four byte pairs), then a known AArch64 mnemonic whose first operand looks like one (a register, `#imm` or `[`;
a branch may name an address or label; `ret`, `nop` and the barriers need none). The mnemonic list is wider than
before. A comment-wrapped listing is caught, and so is a single line: the project allows no instruction excerpt in
a tracked file, and the tree has none.

What it deliberately does not catch: a bare hex number in a comment, a single quoted instruction in prose with no
address in front (the known low item in docs and sources), and prose that wraps after an address
(`0x71... and the ...`: the word after the mnemonic must be an operand).

Whole tree, before and after: no run of listing lines in either, and zero listing-shaped lines of any length under
the final pattern. A first, looser version of the operand test flagged six prose lines (wrapped sentences beginning
with an address and the word "and"); the operand test was tightened for that, so no file needed changing.

**T8: the lean coordinator trusted a path a worker names.** `coord.py file` copied the file named in a worker's
result into `drafts/` and unlinked it. It now resolves the path (symlinks and `..` included) and accepts it only
when it is a `.cpp` inside the folder of the job's own target file (`src/<unit>/`, as `prepare.py` lays it out)
and is named for the address the job was given (`_l<last six digits>`, `<addr>` or `fn_<addr>`). Anything else that
exists is skipped with a printed `REFUSED` line, nothing is copied and nothing is unlinked. A named file that does
not exist falls back to `build/lean/drafts/<addr>.cpp` as before.

**Review follow-ups: every finding accounted for, open list stands alone (#878, 2026-12-02).**

`docs/reviews/2026-12-01/followups.md` only. The independent review of 2026-12-01 was never merged: it lives in #822, closed unmerged on 2026-12-02, and on the kept branch `claude/independent-review-2026-12-01`. This page now carries everything still to change, so it stands without #822.

- **Header:** says where the review is and that this page is the open list.
- **Still open:** one table, in the review's step order, of every finding or plan item not finished: what and where (file and behaviour, in our own words), state, what is left, rough size. Port findings (P1 to P7, the port's low items, G3 since the lifter is port work) are in a short table of their own, on hold.
- **Closed:** every finding done, decided or not adopted, with its pull request or the owner's decision.
- **Decided, Order of work, Open items:** kept, with finished history shortened to a line and its pull request numbers (the journal holds the detail). Every still-open item, address list and owner decision is kept; the item numbers `docs/HANDOFF.md` points at (items 2 and 4, (h), "Reflection blockers", "Decided") are unchanged.

### How each state was decided

Every code in both documents (S1 to S6, T1 to T9, V1 to V7, Q1 to Q9, P1 to P7, every low item; A, B1 to B6, C1 to C5, D, E1 to E5, F1 to F5, G1 to G3) was checked against main at 3e76b8f2c by reading the code the finding describes, not only the tracker's words. Counts:

| State | Codes |
|---|---|
| done | 15 (S1, S3, S4, S6, T1, T4, V2, V4, Q2, B1, B2, B3, E4 and two low items), plus E3 and E5, which need no change |
| decided / not adopted | S2, Q1, F1, F3, G1 (S5's history rewrite too) |
| partly done | V1, V7, Q8, S5, B4, B5, D, E1, E2, F4, and the `drafts/` index low item |
| open | T2, T3, T5, T6, T7, T8, T9, V3, V5, V6, Q3, Q4, Q5, Q6, Q7, Q9, A, B6, C1 to C5, F2, F5, G2, and 19 low items |
| on hold with the port | P1 to P7, the port's low items, G3 |

Findings in passing: the tracker had not claimed any of the step 3 and 4 items, V3 and V5 to V7 done, and none was fixed by a later pull request except part of V7 (#841 added `global_names.csv` to `check.py`'s cache key) and V1's last-component fallback (in `check.target_resolver`). One low item, "36 frozen samples" in the docs, is gone. No claim of the tracker was found contradicted by the code.

### Checks run

Locally, on this branch: `policy_check.py` (whole tree and `--base origin/main`), `decl_check.py --strict --base origin/main`, `struct_check.py --base origin/main`, `lost_matches.py --base origin/main`, `rename.py --check`, `rename_global.py --check`, `gen_commands.py --check`, `gen_classes.py --check`: all exit 0. No `check.py`, build or test suite run (documents only).

**equiv_test: rules D and H, RULES 9, every row judged again (#876, 2026-12-02).**

The emulator test in `tools/equiv_test.py` gains two rules, D and H, and `RULES` goes from 8 to 9, so every row of `data/equivalence.csv` was judged again under them.

**Rule D (unset stack bytes).** At a call, a byte of a stack object in the function's own frame that the original's run has not stored since the entry (by itself or through a modelled callee given a pointer) is not compared. Only the function's own frame; only bytes the original never set. A byte the original did set must still hold the same value in ours; memory outside the frame and registers are compared as before.

**Rule H (stores to the returned object).** The object returned through x8 is not compared at a call where the callee cannot see it, so stores to it may sit on either side of that call. Only when the object's extent is known from our IR's `sret` type (unknown: nothing is relaxed), and only when no address inside it is in an argument register or x8 at the call, and none was stored to memory before. Its bytes are carried to the next compared event, the return at the latest. Classes B, G and J of the triage are unchanged.

Both rules are active only under the tester's strict rules (`WHOLE_OBJECTS`), so the port oracle is unchanged. A verdict whose agreeing comparisons needed either rule starts its detail with `rules D relaxed;`, `rules H relaxed;` or `rules D+H relaxed;`. Seventeen new tests cover them.

**Measured effect.**
- None of the 32 functions that fail under rules 8 passes under D and H. In 6 of them the first reported difference moved to a later one (0x7100d55484, 0x710023b580, 0x71002b3828, 0x7100ec32c0, 0x71001cb604, 0x710086697c).
- No recorded verdict changed, and no recorded verdict needed either rule (no row carries a `relaxed` mark).
- Two inconclusive rows (0x7100ed6448, 0x7101110e18) have a reworded detail (a comma for a semicolon); their verdicts are the same.

**Limits.**
- At a function's first call the incoming x8 is usually still in x8, so H applies in practice from the second call on.
- A spill of the result pointer to the function's own frame counts as stored.
- Bytes past an earlier x8 result's extent stay compared.
- The `relaxed` mark covers agreeing inputs only.

**Rejudge under RULES 9.** All 471 rows (main now holds 71 more than the last rejudge) carry rules 9. By verdict: 234 proved (walk 31, symbolic 203), 67 tested, 146 behaves, 24 inconclusive. Every one equals its row under rules 8. The rows were judged in four shards, written once with `--write-from`. The one row `--rejudge` cannot judge again by itself (0x71001d48cc, inconclusive because a mutant passes too) was judged with `--survivors`: unchanged.

`check.py --version 2.1.0 --update`: 97024 functions in src/: O 96282, m 581, M 160, W 1; no REGRESSION, DUPLICATE, hand-written RELOC or stale-verdict line; no `data/functions/` row changed. Tool tests: 2065 pass.

**match_batch defaults to claude-opus-5-5, measured against Sonnet 5.5 and Fable 5.2 (#875, 2026-12-02).**

**match_batch defaults to claude-opus-5-5, measured against claude-sonnet-5-5 and claude-fable-5-2; build no longer drops functions of one file; two barrier-free rewrites land.**

The owner asked (2026-12-02) for a default other than Fable. The #853 effort sweep's medium run was repeated on the same 12 clean-pool functions (already matching, each with a steering form), K=4, output cap 32,000 tokens, medium effort, once on each cheaper model. The requests were byte-identical to Fable's except for `model`: the four files #853 changed were restored to their earlier text for the build and harvest (uncommitted), and every file's hash matched the Fable run's.

| Model | Requests | Succeeded | Cut off by `max_tokens` | Kept | Dollars (ledger) | Per kept rewrite |
|---|---|---|---|---|---|---|
| claude-fable-5-2 (2026-12-01, `match-eff-medium`) | 12 | 12 | 0 | 3 | $0.81 | ~$0.27 |
| claude-opus-5-5 (`match-model-opus`) | 12 | 12 | 0 | 3 | $0.29 | ~$0.10 |
| claude-sonnet-5-5 (`match-model-sonnet`) | 12 | 12 | 0 | 1 | $0.09 | ~$0.09 |

"Kept" is the tool's own grading: the function's bytes and relocations still match, the file's other functions are unchanged, and the steering form is gone. Output tokens: Fable 33,163, Opus 21,910, Sonnet 10,160 (input and cache use the same for all three).

Kept functions: Fable `fn_710041b180`, `fn_7100677398`, `fn_71005a206c`; Opus `fn_710041b180`, `fn_710085aa34`, `fn_71001ebb34`; Sonnet `fn_71001ebb34`.

**Why Opus.** Opus kept as many as Fable at about a third of the cost. Sonnet is slightly ahead per dollar (11.7 kept per dollar against Opus's 10.4), but that lead rests on one function in a sample of 12, and per batch Sonnet kept a third of what Opus did. The pool is finite, so whatever a model fails to keep has to be asked again. On these figures, running Sonnet first and then Opus on the rest would cost more than running Opus alone. N=12 is small: the table shows a direction, not a rate.

### Tool changes (`tools/match_batch.py`)

1. `MODEL` is now `claude-opus-5-5` (was `claude-fable-5-2`), with the measurement and the reasoning in the comment above it. `--model claude-sonnet-5-5` and `--model claude-fable-5-2` still work.
2. The request needed no change for any of the three models. It already sends adaptive thinking (Opus 5.5 and Sonnet 5.5 take neither `disabled` nor `budget_tokens`), the effort explicitly (Opus 5.5 defaults to medium and Sonnet 5.5 to high), and no `tool_choice`. `test_valid_on_every_model_measured` pins this for all three.
3. **Build fix.** `build`'s `context()` compiled each function's file to a scratch object named after the file. Build gathers contexts in parallel (`--jobs 8` by default), so functions of one file wrote and read the same object at once. In the first build for this measurement, one of four functions of one file came back "not askable". Reproduced: eight workers on that file's functions end in a `PermissionError` while reading the object (Windows). Each function now compiles to an object of its own; the same probe then gives 64 of 64 contexts, and a test checks that two functions of one file use different objects. The harvest step already compiles once per file, and candidates once each, so neither was affected.
4. `OUTPUT_SHARE` is unchanged. At medium, Opus used 6% of its output cap and Sonnet 3%, against the 25% the `likely` estimate assumes. Twelve requests each is too few to make the share depend on the model; the comment notes that the `likely` figure overstates these two for now. The worst case is unaffected.
5. Tests: `test_estimate_uses_the_request_model` and one first-draft cache-lifetime test now name Fable explicitly (on a cheaper model the second's difference rounds to the same cent).

### Kept candidates applied

Both were applied with `match_batch.py apply`, which re-checks each against the file as it is on main:

- `fn_71001ebb34` (`UnkSpherePool_SetTag.cpp`): the empty barrier is gone; the range test is one condition over begin and end locals. This is Opus's candidate; Sonnet's matched too and was close.
- `fn_710085aa34` (`CSamusGunComponent_b45.cpp`): the barrier and its comment are gone; the flag test now encloses the kind test.

Not applied: `fn_710041b180` landed in #853. `tools/fakematch.py` reports no form in either file. `tools/check.py --version 2.1.0 --update`: both `O` at 100%, no REGRESSION, DUPLICATE or RELOC line; both were already `O`, so no row of `data/functions/` changes. Whole `tools/tests` suite: 2,050 tests, OK.

### Reusable

- To compare models on identical requests, restore the files an earlier run saw (`meta.json`'s `sha` per item), then build with `--only <addresses> --limit 0 --again`.
- The ledger is already over the default `--budget` (180), and the clean pool is over its default `--cap` (80). Every submit now needs both passed explicitly.

**Record 71 behaves verdicts under rules 8 and mark those functions functional (#874, 2026-12-02).**

`tools/equiv_test.py --version 2.1.0 --minor --unjudged --any-kind` was run over the tree of `main` (c155972ee) in four parts under `RULES` 8. It judged 336 functions that are marked non-matching and had no verdict row: 71 `behaves`, 32 `fail`, 233 inconclusive.

By kind (behaves / fail / inconclusive):

| Kind | behaves | fail | inconclusive |
|---|---|---|---|
| operations | 47 | 15 | 121 |
| control flow | 15 | 12 | 81 |
| conditions | 5 | 0 | 19 |
| calls | 4 | 5 | 12 |

This pull request records only the 71 `behaves` verdicts, from the dry run's stored results (`tools/equiv_test.py --write-from`), without judging anything again. `data/equivalence.csv` gains 71 rows, all `behaves`, all rules 8; no existing row changes.

Each of the 71 functions gets the functional mark (`// NON_MATCHING(functional): ...`, one line above the definition) in place of its minor or major mark. 70 were minor and 1 was major. Where the old reason named something concrete (a callee by address, a file, the register or operation involved), it is kept in the new line. Nothing else in the 46 source files changes: no code, no other comments.

The 32 `fail` and the 233 inconclusive verdicts are not recorded. Those functions keep their minor or major marks and stay unjudged. The inconclusive reasons, grouped:

| Reason | Functions |
|---|---|
| coverage | 123 |
| unresolved name | 43 |
| one-way branches | 25 |
| aliasing limits | 24 |
| other | 12 |
| mutant also passes | 6 |

Matching, done and the headline do not move: functional is tier 3 and counts as none of them. Status counts in `data/functions/` (`check.py --update`):

- Before: O 96282, m 651, M 90, W 1 (functions in `src/`, as `check.py` prints them).
- After: O 96282, m 581, M 160, W 1.
- 69 rows of `data/functions/` change from `m` to `M`. The other two relabelled functions need no row change: one was already `M`, and one (a libc function) has status `L` in the list.
- Minors with no verdict row (the warning `check.py` prints): 257 now, 327 before.

Checks run: `check.py --version 2.1.0 --update` shows no REGRESSION, DUPLICATE or hand-written RELOC line and no complaint about a functional mark without a current verdict; the tool tests pass (2048); `fakematch.py --unset --strict` passes; `gen_commands.py` changes nothing.

**equiv_test: fix harness faults (recursion, stack object extent, x8 result, read-only data, overloads, IR aliases, sort instances) (#872, 2026-12-02).**

A dry run of `tools/equiv_test.py --minor --unjudged --any-kind` over 338 functions gave 54 `fail` verdicts; a triage found 38 of them were faults of the emulator test, not of the code, and 40 more functions were inconclusive because the tool could not find or name them. This fixes the classes of those faults that are plain errors of the harness. Each fix makes the test more accurate. None makes it more lenient about anything a callee or caller could observe, except for the field-address case noted under C. One commit per class, each with its tests in `tools/tests/test_equiv_harness_faults.py` (hand-assembled words, synthetic IR and a compiled fixture; no game data).

- **A. A call to the function's own address.** `load_object` never anchors a function's reference to itself, so the lift's recursive call went to the object's own address. Now `Machine.call` maps a call to the start of a function the lift registers back to the original address it stands for. This happens before the ABI-facts lookup and the call event. Before, a recursion compared as a call to another target with unknown facts.
- **C. A stack object's extent.** Under the tool's rules (`WHOLE_OBJECTS`), each run scans its own function for the frame addresses it forms (`add`/`sub` from sp or x29: `pcode_emu.frame_forms`). A stack object passed to a call now ends at the next such address, whether or not the run has formed it yet. Before, it ended only at addresses already formed, or at the save slots. `strict_same_arg` compares up to the **original's** end, plus either frame's save slots. The out-parameter fills already take that end in both runs (the guide). The clobber of escaped objects and the x8 fill stop at each frame's own end. The bound comes from the original's instructions, never from our source's types or our frame. A first version used the nearer end of the two frames; that passed 0x7101103080, where our frame puts another local 8 bytes into the original's 16304-byte object, so it was dropped (commit "A call's stack object is compared to the original's end of it"). One trade-off: a field address the original forms from sp (`add x1, sp, #k+8`) also ends the object there. The fills and the clobber already treated an address formed earlier that way.
- **E. The x8 result buffer before the call.** When the callee's ABI facts say it reads x8 (the indirect result location), the call event records x8 only as "a stack object", without its bytes. An unknown callee's x8 is compared as before.
- **F. Read-only data kept as our object's own copy.** `anchor()` now takes a string literal of any character width (`.rodata.str2`/`.str4`; it used to take entry size 1 only). It also places read-only data (unnamed, or a named `static const`) at the place the original function points at, when the bytes there are equal. A section that relocations write into is left alone.
- **I. Overload resolution by bare name.** `Context.dynamic` maps each import's mangled symbol to its PLT stub and each exported symbol to its address. `by_symbol` looks up the exact spelling first. When the dynamic table holds the bare name with other parameters too, a bare-name lookup is refused (unresolved, so inconclusive) instead of picking one overload. The nothrow `operator new` used to resolve to the plain one.
- **Functions the tool could not find.** `ir_signature` now follows `@fn_X = alias ..., bitcast (... @mangled ...)` (the target is the first symbol after `alias`) and `module asm ".set fn_X, mangled"`.
- **Sort instances.** A function our object defines under its mangled name, beside an `fn_<addr>` symbol at the same section and value, now resolves through that alias (`object_layout`).

The module docstring states the rules as they now are.

**Make thirteen minor-marked functions do what the original does (#871, 2026-12-02).**

Thirteen functions marked `NON_MATCHING(minor)` ("same behaviour only") did not do what the original does. A triage found them; each claim was checked again against the original's instructions before the source changed. All six claims held.

- **`UpdateState` template** (0x7100acb14c, 0x7100b2bb00, 0x7100b486dc, 0x7100dd1250, 0x7100dd8f54; `src/game/CWeightActivablePropComponent/fn_7100acb14c.cpp`).
  - What was wrong: the original's null test on the current state skips both `current->vf_0x18()` and the owner's `vf_0x28`. Ours called `vf_0x28` even with no current state.
  - The fix: the `vf_0x28` call moves inside the `if (current)` block. The functions went from 4.5% to 13.6% similar.
  - The rest of the difference: the original keeps an "entered" flag in a register of its own and lays its blocks out in another order (`KIND`: control flow). Two other shapes of the find loop and the flag compiled to the same code as before.
  - Status after: minor, reason updated, unjudged. With `--any-kind` all five are `inconclusive`. The only difference reported is x0 at the return of a void function, on the path where nothing is entered. There the original leaves the old current state in x0 and ours leaves `vf_0x28`'s result. The direct caller (0x7100ac9b40) does not read it.
- **`SetUpForMenu`** (0x7100b4ce74, 0x7100b4f2cc, 0x7100b4fa9c; `src/game_aca57c/fn_7100b4ce74.cpp`).
  - What was wrong: when the composition is not found, the original returns false. Ours returned true.
  - The fix: an early `return false`. The functions went from 81% to 88.6% similar. The return value is now set where the original sets it, so that part of the reason is gone.
  - The rest of the difference: the original addresses the slot through a written-back pointer (`KIND`: operations).
  - Status after: minor, unjudged. `--any-kind`: `inconclusive` (92% coverage).
- **CUsableComponent constructor** (0x7100a9e244).
  - What was wrong: the original stores +FLT_MAX at 0x80. Ours stored -FLT_MAX.
  - The fix: `field_0x80 = kMax`.
  - The rest of the difference: the stores are scheduled differently (`KIND`: operations), which is what the existing reason already says.
  - Status after: minor, unjudged. `--any-kind`: `inconclusive` (too many ways for its pointers to alias).
- **Lua scratch pop** (0x710109c9e0; `src/base/UnkLuaDoString.cpp`).
  - What was wrong: the original's grow path zeroes data, count and capacity together. Our `UnkLuaScratch::Init()` never zeroed the capacity.
  - The fix: `capacity = 0` in `Init()`. The original now writes the same three zeros in one paired store, and so does ours.
  - Reason text: the reason said "register allocation and addressing only", but the `KIND` is control flow (the freeing loop is laid out in another order). The reason now says so.
  - Status after: minor, unjudged. `--any-kind`: `inconclusive` (69% coverage).
- **`UnkWordList::PushBack`** (`include/game/UnkWordList.h`; users 0x7100d833f8 and 0x7100d834c8, the only callers of the helper through its `operator=`).
  - What was wrong: when the allocation fails, the original moves on to the next element. Ours linked the null node and counted it.
  - The fix: an early return on a null node. The tail store also moves into the non-empty branch, because the empty case already sets head and tail together.
  - Status after: both now match. They were minor and are now **O**.
  - A stale copy of the old mark above a declaration in `src/game_s7/fn_7100121f78.cpp` is removed.
- **Voice start** (0x71000f4ebc; `src/base/snd/CSoundSystemATK.cpp`).
  - What was wrong: the original zeroes byte 0xf7 of the start info it passes to 0x710120a274. It does this with one 8-byte zero store over 0xf4..0xfb, which covers the last output's spare byte. Ours leaves that byte unset.
  - Why no fix: the other outputs' spare bytes stay unset in the original as well, and no member of the layout read off the stores covers 0xf7. So no initialised member gives this one byte a zero in a way that reads as source.
  - Status after: the mark is now **major**, with the reason. `--any-kind`: `fail` (the stack argument to 0x710120a274 differs).

Anything reusable: a null test after an allocation in the original usually guards everything that follows, not only the node's own initialisation. Check where its branch lands before you wrap only the stores.

**permute.py takes --out DIR for its work and output directory (#870, 2026-12-02).** `tools/permute.py` takes `--out DIR` (default `build/permute`) for its work and output directory, so a run of its own keeps an earlier run's `results.json` and matches. Spawned workers get the directory through the pool's initializer, since a worker imports the module afresh; the messages print the directory in use. Tests: `OutDir` in `tools/tests/test_permute.py`.

**Run abi_facts.py --check-result-used in the self-hosted check when its modules change (#869, 2026-12-02).**

Review follow-up (e): `tools/abi_facts.py --check-result-used` now runs in CI. It compares `ret_used` (whether callers read a function's result), asked one function at a time with `equiv_test.py`'s indirect targets as a floor, with a fixed point computed over the whole call graph. It fails on any difference. A function wrongly answered "result unused" would let `equiv_test.py` prove a pair of functions that differ in that result.

- **Where:** a new step in the self-hosted `check` job (`check-local.yml`), after "Committed statuses match". It reads the dump and the Ghidra export (`build\ghidra_export`, already a junction in the runner's checkout for `boot-nightly.yml`). It does not use the objects `check.py` builds. The hosted jobs have no game data, so it cannot go in `policy`.
- **When:** the check takes about six minutes, so it does not run on every pull request that `DECOMP_PATHS` sends to the runner. A narrower `ABI_PATHS` filter covers the modules the check loads (`abi_facts`, `asmdiff`, `callgraph`, `equiv_test`, `vtables`, `hostenv`, `nso`, `nso2elf`, `recon/image`, five `tools/dread/` modules) and the workflow itself. The `changes` job matches it into a new `abi` output. The step also runs whenever `changes` did not succeed, which covers every nightly and manual run.
- **What it leaves out:** `data/functions/` is not in `ABI_PATHS`. Every match changes a status there, and only an address or size change could change the answer. The nightly run catches that case. `src/` cannot change the answer.
- **No baseline:** main has no findings today, so no `--base` comparison or tracked baseline is needed. Any difference fails.
- **Test:** `tools/tests/test_decomp_paths.py` builds the load-time import closure of `abi_facts.py`, `equiv_test.py` and `vtables.py`. It fails when a module of that closure is missing from `ABI_PATHS` or from `DECOMP_PATHS` (a missing `DECOMP_PATHS` entry would skip the whole job). `decomp_paths()` now takes the key to read, and `closure()` takes several starts and a load-time-only option.
- **Docs:** `docs/maintaining.md` ("When it runs") and `docs/reference.md` (known issues, `check-local.yml`).

**fakematch: a member's address cast and indexed is an offset form; permute.py finds constructors and one-line bodies (#867, 2026-12-02).**

Two tool fixes: review follow-up (d), and the 10 functions that `permute.py --minor` skipped in #864.

### 1. An offset cast disguised as a member's address (follow-up (d))

Before this change, a text could reach a field by taking a member's address, casting it to a pointer to another type, and indexing or offsetting from it, and neither `tools/fakematch.py` nor the batch screen reported it. #853's left-out `nn::atk` candidate did this. It reads memory by its distance from a member, so it is an offset cast in disguise.

- `tools/dread/forms.py` gains `MEMBER_OFFSET` / `member_offset_spans` and a new `offset_forms` entry, "an offset from a member's address". The pattern is a cast applied to `&obj.m` or `&p->m` (also `&p->a.b`), written C-style, as `reinterpret_cast`, or as `static_cast` through `void*`. It counts when the cast result is then indexed with a constant, has a constant added or subtracted, or is grouped and then indexed or offset, and the constant is anything but 0 (`+ 1` counts). The cast type can be any pointer type except `void*`.
- Not counted: the cast address passed on unchanged (to `memcpy`, say); `(T*)&p->items[1]` and `(T*)(&p->m)[1]`, where the index applies before the cast; a variable index; `f((T*)&p->m) + 1`, where the step applies to a call's result; `&local` with no member.
- **Kind: a case of the existing `offset-form`, not a new kind.** `offset-form` is defined as "the offset forms the batch screen refuses, one definition for both" (`forms.py`), and `test_forms.py` checks that every screen form maps to a metric kind that is in `progress.STEERING`. A separate kind would have split that single definition, or needed a second `STEERING` entry for the same idea. As a form of `offset_forms`, fakematch's report, `progress.py --quality` and the batch screen all see it at once. The batch screen counts each form on both sides of a candidate, so a look-alike costs nothing there.
- Tests: `test_fakematch.py` has a positive test for each spelling and a negative test for the exclusions (passed on unchanged, memcpy/memset of a byte cast, element address). `test_forms.py` covers the screen count and the look-alikes.

Flagged over the tree (`fakematch.py`):

- `offset-form` before: 2,609 hits, 1,517 functions, 778 files.
- `offset-form` after: 2,630 hits, 1,526 functions, 784 files.
- The detector alone finds 25 sites in 13 functions in 11 files. 6 of those sites are on lines that already carried an `offset-form` hit.
- Two more hits reach callers through an inline helper (`via`).

Functions flagged by the new detection:

- `CCollisionComponent_b42.cpp`: fn_7100861710
- `CDropterAIComponent/fn_71004ec294.cpp`: CDropterAIComponent_InitDiveAttackAndCreateEffects
- `CCharClassLockOnMissileMovement.cpp`: fn_7100ab9218
- `CMinimapDef_ShrinkToFit_b49.cpp`: fn_7100e6dfbc
- `CPoisonFlyDiveAttack_Ctor.cpp`: Construct, and through it fn_71006311e8 and fn_71006335bc
- `UnkTU2577_BeginFollow_ovb0190.cpp`: fn_7100ee6ae4
- `UnkTU2577_Follow_ovb0190.cpp`: fn_7100ee5bc4
- `UnkTU260_Render_ovb0237.cpp`: fn_71001dba58, fn_71001db2b8, fn_71001dbe3c
- `UnkTU2666_lua_ovb0163.cpp`: fn_7101096d68
- `UnkTU2702_Ai_ovb0264.cpp`: fn_710110f4f4
- `UnkTU811_Emmy_ovb0275.cpp`: fn_71005608ec

**False-positive read:** I read 14 flagged sites, and all 14 are real. Each reaches a word by its distance from a member's address. Most read the words of a member as an array of `u32` (a vector member's components, or two words of a placeholder field). The others step a byte pointer past the member.

`tools/progress.py --version 2.1.0 --quality`, before and after:

| Figure | Before | After |
|---|---|---|
| Matching and clean in form (headline) | 18.23% (10,119 functions) | 18.21% (10,113 functions) |
| Hand-written with a steering form | 3,052 | 3,058 |
| Names loose | 71 functions | 71 functions |
| Names strict | 53 functions | 53 functions |

No CI gate reads `offset-form`: `build.yml` runs fakematch only as `--unset --strict`, and `policy_check.py` does not use it.

### 2. `permute.py --minor` skipped 10 functions with "no body found"

The causes, read from `build/permute/run.log` and checked with the tool's own functions on the real files (no permuter pass was run):

| Address | Cause | Now |
|---|---|---|
| 710007fe68 | An alias declaration of fn_710007fe68 names the mangled constructor (`StringPoolStorage::StringPoolStorage`), defined in the same file | Found: the alias's mangled nested name is read, and the definition with the alias's parameter types (less `this`) is taken |
| 7101213858 | A constructor named only by its declaration's address comment in `include/game/UnkAtkSystem.h` | Found through `asm_labels.scan_text` over the file and the headers it includes, matched by parameter types |
| 7100d42e94, 7100d43390 | The body is on the definition's line (`{ return Equal(a, b); }`) | That line is the body, and the inline helper it calls is permuted (`helper_spans`) |
| 7100e51078 | A move constructor, named by its declaration's address, whose body is an empty `{}` after an initializer list | Not a parsing gap. It is now found, and the note says `no body: empty {} (an initializer list is not permuted)` |
| 7100336ca0, 71003376b0, 7100337a80, 7100337d80, 7100338170 | Aliases of explicit instantiations of the vendored libc++ sort (`std::__1::__sort`, `__sort3`, `__sort4`, `__sort5`, `__insertion_sort_incomplete`) | Not a parsing gap: the text has no body for them. The note says `no body: an alias of std::__1::__sort, not a definition of this text` |

Also changed:

- A body now starts on the line after its opening brace, so a multi-line head or an initializer list is no longer treated as body.
- A name-found constructor no longer matches its class's destructor.
- When a name carries its parameter list, overloads are told apart by `asm_labels.param_key`.
- `put_back` takes the definition's name, and a row records it as `definition`, so `--write` works on these too.

Tests in `test_permute.py`: one per cause.

### Not done

- No permuter pass was run, so whether the 4 newly reachable functions match is unknown.
- For the alias case, `--write` would leave the NON_MATCHING note above the alias declaration (`put_back` looks above the definition).
- The disguised form written as arithmetic inside the cast's operand, `(T*)(&p->m + 1)`, and variable indices are not flagged.
- No file under `src/` was changed to remove a flagged form.

**equiv_test: --shard with --minor, verdicts saved as reached, --resume (#865, 2026-12-02).**

`tools/equiv_test.py` can now run a long `--minor` pass (for example `--minor --unjudged --any-kind`, 338 functions) in parallel parts, and a stopped run loses nothing.

- **`--json OUT` also writes `OUT.jsonl`**: every verdict is appended there, one JSON object per line, as soon as it is reached (the rows decided before judging first, then each judged function). Each line carries the `rules` version it was reached under. `OUT` itself is still written at the end, as before. A `.jsonl` path for `--json` is refused, since it would collide with the companion file.
- **`--resume FILE [...]`** reads `.jsonl` or `--json` files (a half-written last line is skipped; a later file wins for the same address) and takes a verdict for a function only when its digest is the code's digest now and its rules are today's; every other function is judged. Taken verdicts count as this run's in the summary, `--json` and `--write`. A run may resume from its own `.jsonl`: it is read before the new one is started.
- **`--shard K/N` works with `--minor`**: a function belongs to part K when a CRC-32 of its address modulo N is K-1. A hash, not a place in a list, so the parts stay disjoint and cover every function whichever functions a run skips (`--unjudged`, `--resume`). A file that does not compile has no address and is reported by part 1 only. `K/N` outside 1 <= K <= N is refused. Give each part its own `--work` and `--json`, as in the other sharded modes. The modes that already took `--shard` are unchanged.

No judging logic, verdict rule, `RULES`, budget default, or what `--write` records changes.

**Match 17 registers-or-order minors with the permuter (#864, 2026-12-02).**

One mechanical pass of `tools/permute.py --minor` (default budget, 1500 tries per function, 4 jobs, seed 1112) over every registers-or-order `NON_MATCHING(minor)` function in `src/`, the 78 promoted in #860 included. No hand matching; the tool and its `--write` path only.

- Tried: 319 functions of 329 queued (the tool skipped 10, "no body found").
- Matched: 32 (10.0%). Closer but not matched: 71.
- Time: 6272 s wall for the run on 4 jobs. A match took 1 to 1160 tries (1 to 85 s); a failure spends the whole budget (0.3 to 360 s).
- Kept: 17 of the 32. Each now byte-matches, loses its `NON_MATCHING` note, and its `data/equivalence.csv` row goes (a match needs no verdict).
- Declined: 15 matches whose text a developer would not write: single-use `auto tmp`/`tmp1` locals added only to steer scheduling (several), a yoda comparison with a hoisted temporary, `indices[1 - 6 * -i]`, negated-constant operands in a matrix transform, `(...) ^ 1` for a negation, an `if (!x) {} else {...}` with an empty arm, a switch turned into an if chain with a temporary, a local assigned twice, and a ternary folded into a call argument. They stay `NON_MATCHING(minor)`.

What won among the kept ones: order of two statements or declarations (about 9), operand or test order in a condition (about 6), a local retyped from `bool` to `u8` (1), a local used once put in its place (1).

Two kept texts were respelled plainly afterwards and still match (`!actor` in 7100414170, `field_0x30 == nullptr` in 7100ba455c); 710111aeb8 keeps `data + count != it`, since `it != data + count` is the original non-matching spelling. No tool crashes. The 32 matches were applied through the tool's own `write_back`, filtered to the 17 kept.

Gates: `check.py --update` (no REGRESSION, DUPLICATE, RELOC, EQUIV or REFS), `lost_matches.py`, `decl_check.py --strict`, `struct_check.py`, `fakematch.py --unset --strict`, `policy_check.py`, `rename.py --check`, `equiv_test.py --prune`.

**Warn of unjudged minors, hold drafts that redefine src/, UTF-8 journal_sync, effort in match estimates (#863, 2026-12-02).**

Four small tool fixes from the 2026-12-01 review's open items (a) and (c) and two gaps found on 2026-12-02.

**`check.py`: `EQUIV-UNJUDGED` (item (a)).** A function marked `// NON_MATCHING(minor)` with no row at all in `data/equivalence.csv` now prints `EQUIV-UNJUDGED  <addr>` for the first 10 such functions and then one line with the count of them all and the command that judges them (`tools/equiv_test.py --minor --unjudged --write`). It is a warning, not a failure, like `EQUIV-TESTED` and `EQUIV-PRUNE`: older minors were never judged, and the mark alone already counts as tier 3. The list is capped because there are hundreds; `verify.py` does not treat the new kind as a failure (it only knows `EQUIV`, `REFS`, `UNCHECKED`). The helper is `check.unjudged_minors`; test in `tools/tests/test_equiv_test.py` (class `Prune`).

**`drafts.py promote`: hold a draft that would define a function `src/` already defines.** The draft for 0x7100fc39b0 is a copy of its whole unit; promoting it would have defined 8 matched functions twice, and only `check.py`'s `DUPLICATE` noticed afterwards. Promote now compares every function the draft's file defines (the addresses it already gets from `functions()`, the same resolver `check.py` uses) with what `src/` defines according to `data/functions/` (status O, m, M or W, which `check.py --update` gives every function a source of `src/` defines). A draft with any such function other than its own is reported `held`, naming them, in the dry run and with `--write` (where the reason goes into its row's note), and it is not sent to `equiv_test.py` first. The summary line now says "held (on their declarations or on what src/ defines)". Tests in `tools/tests/test_drafts.py` (class `Twice`), including a dry `cmd_promote` with the compile and the judging stubbed out.

**`journal_sync.py`: print UTF-8 on any console.** `main()` reconfigures stdout and stderr to UTF-8 with `errors="replace"` (`utf8_output`), so `--dry-run` no longer raises `UnicodeEncodeError` on a cp1252 console when a description holds a character that code page lacks. No tool here did this before (the only precedent is `tools/__main__.py` setting `PYTHONIOENCODING` for its child), so the change is local to this tool. Test in `tools/tests/test_journal_sync.py` (class `Console`).

**`match_batch.py`: the estimate says what it assumes of effort (item (c)).** The worst case stays every request's whole output cap: `max_tokens` is the only bound on a request's output, and at high effort about a third of the earlier match requests reached it, so a lower "worst case" by effort would no longer be a bound and the pool caps would stop being safe. What ignored effort was the `likely` figure (40% of the cap at every effort) and the printed line, which never named effort. Now `OUTPUT_SHARE` records the share of the cap each effort used across the match runs fetched so far (low 5%, medium 16 to 24%, high 52 to 66%; taken as 5%, 25%, 65%), `likely` uses it per request (an effort not measured, xhigh or max, counts its whole cap), and `build` and `submit` print a clause naming the effort and both assumptions. `name_batch.estimate` and `write_run` take the table as an optional argument; without it they behave as before (name_batch's own runs are unchanged). Tests in `tools/tests/test_match_batch.py`.

**Place 12 proved drafts held on their declarations (changes include/) (#862, 2026-12-02).**

Places 12 of the 71 drafts that `tools/equiv_test.py` proves equivalent (rules 7) but that #860 could not move into `src/`. Each now sits in `src/` as `// NON_MATCHING(minor)` with a `proved` row in `data/equivalence.csv`, recorded from a full `equiv_test.py` run on the files in `src/` (13 proved, no `fail`, no `CONTRADICTION`; one of the 13 was sent back, below).

The list was rebuilt from the tools: the b4 prove runs say `proved` for 71 functions still in `drafts/` (59 held on declarations, 3 not ready, 9 sent back), the same split as #860's.

### Placed (12)

Every edit to a draft changed only spelling: the function's digest (`equiv_test.py --prove-only --json`) is the same before and after, so the proofs stand for the same code.

- Draft took the header's declaration (it had a local copy with another struct name, through a cast it already had): 0x71004e3884 (`CFlockingSwarmControllerComponent.h`), 0x71001d0638 (`UnkTU258.h`), 0x710093ed64 (`CCharacterMovement.h`), 0x7101001f84 (its local `UnkElemArray`/`UnkElem78` dropped for `UnkMissionLogRecords.h` and `UnkElem78.h`, the same layout).
- Draft spelled a callee as the other declaration does: 0x7100198e00 (`fn_7100192df4` takes `void*`), 0x7100eb8a20 (`fn_7100149810` with `UnkMeshVertex`, the same type as `UnkVec3f`).
- Draft named its object as the other files do: 0x710030dda8 (its local `UnkSelf` is `UnkSelf_710030c0c0`; that struct's one definition, in `fn_710030c0c0.cpp`, moved to the new `include/game/UnkSelf_710030c0c0.h` with this draft's `reach` at +0x488 added, and both files include it; `fn_710030c0c0.cpp` is byte-identical), 0x71000f07fc (`UnkTypedRefWriter_ovb0243`).
- The other side was the weaker declaration (the definition has the real types), fixed there:
  - 0x7100497b38, 0x710058a070: the count of these two initializer-list constructors is 64-bit (the loop runs to `ids + count`); the caller declarations said `u32`. Now `u64` in `fn_710049d630.cpp` and `size_t` in `src/game_5821e4/UnkStaticInit.h`.
  - 0x71000f07fc: the caller's declaration in `UnkTU94_Stack_ovb0243.cpp` said `void`; it returns `bool`.
  - 0x7100b72b30: `include/game/UnkTU315.h` declared `fn_71002198cc` with three `void*` and two `u32`; CScene3D passes three strings and a flag, so it is now `const char*` x3, `s32`, `bool`. The other callers pass null and 1, and compile to the same code.
  - 0x71003b5df0: `fn_71003b78f8` and `fn_71003b7a64` take the charge-entry list, an alias three files wrote out locally. The alias `UnkChargeEntries_ovb0016` and both declarations are now in `include/game/UnkChargeEntry_ovb0016.h` (`hub_migrate.py --plan`).

### Header work that followed the move

`decl_plan.py --grown origin/main` and `hub_migrate.py --plan` moved the copies the placed files added into headers: `fn_7100192df4` (`UnkTU211.h`), `g_unk_7101a1e0a8` (`UnkTU218.h`), `fn_7100def670` (`UnkTU2553.h`), `g_unk_71726bd2c8` (new `include/game/CCharClassAutclastAIComponent.h`), `PushStencilStateAndApply` (`UnkTU177.h`), `fn_7100149810` (`UnkDashMesh.h`). Every migrated file was byte-identical (hub_migrate's own baseline), and `tools/baseline.py compare` over every hand-written source (tag saved before any edit) shows no change in code.

### Sent back (1)

- 0x7100fc39b0: promoted cleanly, but the draft file is a copy of its whole unit (`UnkTU2621_Save_ovb0235.cpp`), so 8 matched functions would have been defined twice. `drafts.py promote` does not check for that. Back in `drafts/` with the reason in its note: the one function belongs in that file in place of its declaration. Worth a check in promote: a moved file defining a function another file of `src/` already defines.

### Left (59), by reason

- A layout batch (the draft's struct is another file's differently-laid-out struct, or a caller passes `void*` and would need a cast): 0x710002589c, 0x71001186d8, 0x7100215ef4, 0x710035d5c4 (the AI tunable `UnkTunable` is opaque), 0x71003ded50, 0x71003f50d0, 0x7100426de4 (`UnkBurstStart_ovb0135` is defined elsewhere), 0x71004cee70, 0x71004d048c, 0x710054b4b0 (the Emmy AI component types), 0x71005958b4, 0x710059b7ec, 0x710060ce44, 0x7100644148, 0x710073f888, 0x710074a6b8, 0x710094293c, 0x71009f5d50, 0x7100ac6ed0, 0x7100ac82c0 (`UnkWeakRefAt<0>` as the hit's first member), 0x7100b06c00, 0x7100c7edec (its callee now follows the definition; its own type is `UnkSampleParams`), 0x7100c8bd98, 0x7100caacd0 (stored as a `void()` callback), 0x7100da2100, 0x7100e13abc, 0x7100e2eef8, 0x7100e71858, 0x7100ed6bc4, 0x7101053850, 0x7101053968, 0x7101066438 (its callees now follow the headers; its own type is `UnkCutsceneEntry_b0181`), 0x710106bcfc, 0x710112fb38, 0x7101136bb4, 0x710115fe20, 0x7101171fcc (the model updater's base class), 0x7101198978, 0x71011b9a1c, 0x7101238c14 (its lock member needs a layout for the header's opaque `UnkAtkLock`).
- Many local declarations of their own placeholder types (13 or more problems each): 0x71001d70b8, 0x7100dca36c.
- The type of a sound-event global is not settled (`UnkEnumType` in its defining unit, `UnkStateKey` at the callee): 0x7100b203ec.
- An asm-labelled move constructor that the header declares as a free `(void*, void*)`: 0x71011320dc.
- No definition line promote can annotate (an `operator=` bound by asm label, a macro instantiation): 0x71009f3bf8, 0x7100f5d270.
- Not ready, another function of the file differs in operations or control flow: 0x71001dea8c, 0x7100f86fec, 0x71011a5798.
- The 9 sent back in #860 stay, with their notes: 0x7100241440, 0x71001fca5c, 0x7100087ddc, 0x7100088360, 0x710109dd6c, 0x71004697e8, 0x71008194e8, 0x710028e71c, 0x710119a610.

### Figures

`tools/progress.py --version 2.1.0`, done (O, or m proved): 72.9769% before, 73.0140% after (verified m: 234 to 246 functions, 99,800 to 106,760 bytes). Matching (O) is unchanged. `check.py --update` turns exactly the 12 rows from `U` to `m`.

### Gates

On the tree merged with `origin/main` (a08e2df0b, docs only): `check.py --version 2.1.0 --update` (no `REGRESSION`, `DUPLICATE`, `RELOC`, `EQUIV` or `REFS`); `lost_matches.py --base origin/main` (none lost); `decl_check.py --strict --base origin/main` PASS (multi-file 166 -> 166, extra copies 251 -> 251, no new definition-type difference); `struct_check.py --base origin/main` PASS; `fakematch.py --unset --strict` (only the original's own); `policy_check.py`, whole tree and `--base origin/main`, 0 problems; `rename.py --check` 0 problems; `baseline.py compare` over all 7,547 hand-written sources against a save taken before any edit: no code change (16 files differ only because their save had crashed while a dry promote had a temporary file in `src/`; each now matches in full); `drafts.py build-check --base origin/main`: breaks 0 drafts.

**Make drafts.py promote fast; promote 78 proved drafts (#860, 2026-12-02).**

Review item B4: the drafts that a proof shows equivalent move to `src/` as `// NON_MATCHING(minor)`, each with a `proved` row of `data/equivalence.csv` written by `tools/equiv_test.py` itself (rules 7, after #858). First `drafts.py promote` is made fast enough to run on all of them at once.

### Why promote was slow, and the fix

A profile of one dry-run promotion (`python -m cProfile`) took 7 min 39 s. 385 s of that was `decl_check.Report`, and nearly all of it was one regular expression. `decl_check.SYMBOL` was a single alternation of every name it tracks: the `fn_`/`g_unk_` placeholders plus about 1,800 names from `data/names.csv` and `data/global_names.csv`. Python's engine tries each branch at every position of every file, so one Report of the tree (10,700 files) took 160 to 190 s. promote builds one in `header_copies` for each declaration it tries to take from a header, and another in `file_problems`, so every draft cost several minutes. That is how a handful took over an hour in #843. The remaining 67 s was the emulator run that `verdicts()` starts.

- `decl_check.SymbolPattern` replaces the alternation. It finds the same matches (`search`, `fullmatch`, `findall`, the three uses) by looking each word up in a set; a placeholder wins at a position where both start, as the first branch did. It refuses a tracked name that is not a single word, because a word lookup can only stand in for `\bname\b` when the name is a single word. A full Report now takes about 1.8 s instead of 163 s. This also speeds up `decl_check.py` itself, `decl_plan.py`, `hub_migrate.py` and `baseline.py`, which all build Reports.
- `decl_check` remembers each file's scan and definitions by path and text. A second Report rescans only the files that changed.
- promote reads the tree once (`tree()`) and keeps it in step with every file it writes or removes (`put()`). It passes that tree to `header_copies` and `file_problems`, reuses the compile it already has as the "before" of the header edits, and compiles the first grading in parallel (`--jobs`). A dry run also keeps each copy in the tree after deleting it from disk, so the drafts after it have their declarations checked as `--write` would check them.

Measured: one draft went from 7 min 39 s to 1 min 12 s, of which 65 s is the emulator. With `--verdicts`, 149 drafts in one run took 14 min 39 s with the regex fix alone and 1 min 23 s with the scan memo too, about 0.6 s per draft. Safety is unchanged. A draft moves only if it builds, its difference is registers or order, its verdict is `proved`, it compiles to the same code in `src/` and its declarations pass `file_problems`. Tests: `tools/tests/test_decl_check.py` (`Symbols`: the new matcher agrees with the old alternation at every position of sample texts, including a placeholder inside a word and names that are prefixes of other words), `tools/tests/test_drafts.py` (`Tree`). Before switching, the new matcher was also checked against the old alternation on 400 files of the real tree: `findall` on every file, `search` from 20 random positions in each, and `fullmatch` on every word. Not one result differed.

### The promotion

- **Candidates:** 334 `registers or order` rows. `equiv_test.py --drafts --prove-only` (four shards, about 50 s) judged 324 of them; the other 10 have another kind of difference or do not build. Results: **149 proved** (walk 16, symbolic 133) and 175 not proved.
- **promote --write** with those verdicts (`--verdicts`): 87 moved, 59 held on their declarations, 3 not ready. The 3 not ready are files with a second function whose difference is control flow or operations (2), or a file where no definition line was found for the note (1).
- **After the move:**
  - `decl_check --strict` and `struct_check` failed on what the moved files brought with them: 68 symbols that gained a local copy and 8 struct names that gained a different body.
    - `decl_plan.py --grown origin/main` and `hub_migrate.py --plan` moved 59 of the symbols to unit headers.
    - A second plan of my own moved 6 more: `CList_SelectItemById` to `game/GUI/CList.h`, `CSoundSystemATK_PushCommandToSecondQueue` to `base/snd/UnkSoundSystemATK.h`, `CType_AppendParentType` to `base/reflection/CType.h`, `RotateVec3AboutZ` to `game/UnkVec3fOps.h`, `fn_71010e6038` to `game/UnkWeakRefAt.h`, and `g_unk_710164b5b8` to the new `game/CSaveStationUsableComponent.h`.
    - Both runs check that each file they edit, and each includer of the headers they edit, still compiles to the same code.
  - Local structs:
    - fn_710028e71c takes `game/UnkVec3.h`.
    - fn_7100e3c6a0 takes the exact text of fn_7100e3cee0's `UnkVec3`.
    - fn_7100194760 and fn_710012ed30 name their own structs `UnkBlendVec3` and `UnkUprightCapsule2D`.
    - fn_7100763fc0 includes `game/UnkWeakRefAt.h` instead of a copy of its template.
  - All 78 kept files rebuild to the code saved right after the move (`baseline.py`).
- **Sent back to `drafts/`** (9, each with the reason in its row's note):
  - 0x7100241440: its own `UnkRcRef`; the header's copy constructor gives other code.
  - 0x71001fca5c: the file also defines fn_71001fe390 and fn_71001fdacc, which live in `UnkTU280_Scene_ovb0254.cpp`.
  - 0x7100087ddc and 0x7100088360: their registry structs differ from `UnkRegistry_b0248.h` and its siblings; needs a layout batch.
  - 0x710109dd6c: its declarations of fn_710109e290 and fn_710109d390 conflict with the unit headers'.
  - 0x71004697e8: a second copy of g_unk_71726cb3f8 that no header can take yet.
  - 0x71008194e8: its own `UnkGrappleAnswer_b50` with constructors.
  - 0x710028e71c: a fourth struct-member copy of fn_710011f1ec, which has an asm label.
  - 0x710119a610: struct-member copies of fn_71003328ac and fn_7100332978.
- **Held on declarations** (59, reason in each note): 22 definitions whose types are not a declaration's, 14 declarations of a symbol a header declares that the one-line header swap could not take, 9 signatures that match no existing one, 12 functions another file defines with other types, and 2 with no definition line found.
- **Recorded:** after merging main (rules 7, #858), `equiv_test.py` judged the 78 files in `src/` (four parts, 7 to 26 min each) and `--write-from` wrote them: **78 proved** (walk 5, symbolic 73), no `tested`, no `fail`, no `CONTRADICTION`. The rules-6 run before the merge had already given 65 of the original 87 as proved and no failure before it was stopped.

**Done figure:** 72.6972% before (this branch before merging main), 72.9769% after (merged tree). The 78 functions are 50,432 bytes, which is 0.27 points; the rest of the rise came in with main. m functions verified: 155 before, 234 after.

### Reusable

- A batch promotion is `equiv_test.py --drafts --prove-only --json` (a minute), then `drafts.py promote <files> --verdicts <json> --write`, then `decl_plan.py --grown origin/main --write` with `hub_migrate.py --plan` for the copies the moved files bring, then `equiv_test.py --write` (or `--json` in parts and `--write-from`) on the moved files. The `drafts.py` docstring says so.
- `decl_plan.py --write` writes its plan to the shared `build/decl_plans/`. Copy it out before another worktree overwrites it.

### Gates

`check.py --version 2.1.0 --update` passed with no REGRESSION, DUPLICATE, RELOC, EQUIV or REFS line; 78 functions U→m. `lost_matches.py --base origin/main` found no lost match. `decl_check.py --strict --base origin/main` and `struct_check.py --base origin/main` passed. `fakematch.py --unset --strict` and `policy_check.py` (whole tree, and `--base`) passed. `rename.py --check` and `gen_commands.py --check` passed. Tool tests: 1,997 OK.

**Prune equivalence rows of functions that match now (#859, 2026-12-02).**

`data/equivalence.csv` kept a row for a function after it became a byte match: `equiv_test.py --write` records nothing for a function that no longer differs, and only a full `--rejudge --write` (about an hour) removed rows.

- **`tools/equiv_test.py --prune`** (dry by default, `--write` applies it): judges nothing. It reads each row's function status from `data/functions/` and takes out the rows of functions with status `O` (a byte match) or `U` (no source defines it), printing each address, its former verdict and rules, and why. Every other status keeps the row, `L` included: `data/functions/` holds `L` for a library function whether or not a source defines it (`check.py --update` never changes an `L`), so it says nothing of `src/`; one such `tested` row (0x7101215464, in `src/atk_id`) is therefore kept. Run `check.py --update` first so the statuses are current. No judging logic, proof, emulator test or `RULES` changed.
- **`tools/check.py`** prints `EQUIV-PRUNE  <addr>  <why>` for a `fail` or `inconclusive` row of such a function, and a summary line naming the prune command. It **warns and does not fail**: a row for a function that matches claims nothing, which is the convention of the neighbouring `EQUIV-TESTED` warning. The `proved`, `behaves` and `tested` rows of such a function were already reported (`EQUIV` fails, `EQUIV-TESTED` warns; the failure's summary now also names `--prune --write`), so they are not listed twice. Skipped when a source failed to compile.
- Unit tests in `tools/tests/test_equiv_test.py` (class `Prune`), no game data.
- `docs/commands.md` regenerated.

Rows removed from `data/equivalence.csv` (332 to 327), all `fail` under rules 7, functions that became `O` in #857:
0x7100b4d0ec, 0x7100b51320, 0x7100b51c1c, 0x7100b52550, 0x7100b5462c.

**Settle the 0x7100d55920 contradiction: the emulator test, not the proof (#858, 2026-12-02).**

Settles the one contradiction the re-judging in #856 found, at 0x7100d55920 (`src/game/UnkCollisionContacts.cpp`): the symbolic proof held while the emulator test said a stack object passed to a call differed. **The proof was right; the emulator test was wrong.** The function is now `proved`.

### The mechanism

- The only difference between the two builds is two adjacent stores swapped, to disjoint bytes of a local (a 4-byte and an 8-byte store), as the proof says.
- On input 0 the guard of the inline local static `NoContact()::s_none` is paired correctly: both runs make the same acquire and release calls at the same addresses, so the earlier guess that the static caused this was wrong.
- The collision call before the loop fills a two-element contact buffer. Its count is an out-parameter the emulator makes up, and here the loop ran five times. Iterations four and five copy "elements" that lie past the buffer, in the frame's callee-saved register slots and frame record. Each copy goes into the local passed to the next call (calls 6 and 7).
- The emulator treats a load from a save slot still holding a callee-saved register's entry value as undefined, and only in the original's run (pcode_emu's LOAD; the build under test is run as a lift, whose own save slots are not marked). A byte stored from such a value goes to `undef_mem` and is dropped from the bytes counted as written.
- `compare()` already skips `undef_mem` bytes in memory. The window of a stack object passed to a call did not: it showed those bytes as never written in the original and as written in ours. `strict_same_arg` then reported `argument x1`. The original's bytes there are other frames' register values, which no C code defines, so this is not a behaviour difference.

### The fix

- `pcode_emu.Machine.stackref` adds a sixth element to a stack window: the offsets whose byte the run last stored from an undefined value and has not rewritten since.
- `equiv_test.strict_same_arg` skips those offsets, and only the original's (the first argument). A byte that only our build stores from an undefined value, where the original's is defined, still differs.
- The "every write" rule in the module docstring says so.
- `RULES` goes from 6 to 7, as the module's comment requires when a rule changes.

### Tests

- New `tools/tests/test_equiv_undefined_args.py` uses hand-assembled code on the emulator, with no game data.
  - A function stores a word it read from its own save slot into a local and passes the local to a call. Against one that stores the same register directly, it must agree.
  - The reverse direction must still differ.
  - Each function must agree with itself.
- Run against the tools before this change, the agreement test fails with the contradiction's own form (`argument x0 (stack[-- -- ...] vs stack[...])`). It passes after.

### Re-judged

- Every row of `data/equivalence.csv` was re-judged under RULES 7 (`--rejudge`, four shards, `--write-from`). All 331 rows keep their verdict and digest; only `rules` changes, 6 to 7.
- This matters most for `behaves` rows, whose mutants must be rejected: no mutant had been rejected only through such a byte.
- 0x7100d55920 gains a row, `proved` (symbolic, with the emulator test passing).
- Totals: 156 proved, 72 tested, 76 behaves, 5 fail, 23 inconclusive.

### Reusable

- A contradiction between a proof and the test is worth reading at the event level. A probe that wraps `pcode_emu.compare` and prints both runs' calls with their stack windows found this one in a single run.
- Any emulator path that marks a value undefined must be skipped everywhere a comparison reads it: memory, results, and call arguments.

**Match the five main-menu composition setups (#857, 2026-12-02).**

Five main-menu composition setups in `src/game_aca57c/fn_7100b4d0ec.cpp` (0x7100b4d0ec, 0x7100b51320, 0x7100b51c1c, 0x7100b52550, 0x7100b5462c) were marked `NON_MATCHING(minor)` with a note about epilogue scheduling. Rules version 6 of `equiv_test.py` (#856) judged all five `fail`, and they really did behave differently. When the registry lookup returns no composition, the original returns the null it has just tested (false). The shared `SetUp` helper returned true on every path. In the bytes, the two null branches landed one instruction after the original's, past the set of the return value.

The fix: `SetUp` returns false when the composition is null and true after configuring it. **All five now byte-match (status `O`).** The `NON_MATCHING` marks are removed. No other function in the file is non-matching.

Reusable: when a `bool` setup function's early-out branch skips the `mov w0, #1` and returns the register it tested, the source is `if (!x) return false; ... return true;`, not one `return true` after an `if (x) { ... }`.

Not changed: the five `fail` rows for these addresses stay in `data/equivalence.csv`. `equiv_test.py --write` on the file records nothing for matched functions, and only a full `--rejudge` takes rows out. `check.py` ignores `fail` rows, so they are stale but harmless.

**Grant verified equivalent only on a proof: proved and tested verdicts, rules 6 (#856, 2026-12-02).**

Applies the owner's decision of 2026-12-01: **only a proof grants the tier "verified equivalent"; a pass of the emulator test alone no longer does.** The emulator test was broken in each of review rounds 1 to 3. The two static proofs held in round 7, after fixes (#830, #838, #844, #846, #847, #851, #852, #854).

### Vocabulary (`data/equivalence.csv`, rules 6)

| Verdict | Meaning | Tier |
|---|---|---|
| `proved` | The detail starts `walk:` (register-renaming walk, `tools/dread/renaming.py`) or `symbolic:` (`tools/dread/symbolic.py`). The emulator test ran as a cross-check and found no difference. | 2, done |
| `tested` | A registers-or-order pair that no proof proves, but that passed the emulator test | 3, its own figure |
| `behaves` | Unchanged: any difference, passed under `--any-kind` and the mutation check | 3, functional |
| `fail`, `inconclusive` | Unchanged | — |

`pass` is retired. `check.py` fails any row that still says it, so an old emulator pass cannot be read as tier 2. `pass` remains only as the emulator's own internal word.

### Tools

- **`equiv_test.py`.** Both proofs run by default, the walk first, then the symbolic proof. `--symbolic` is still accepted but does nothing; `--prove-only` is still a dry run.
- **Cross-check.** A proved pair still runs through the emulator test. When the test says `fail` for a proved pair, that is a contradiction: nothing is recorded, the function's row is taken out, the run prints `CONTRADICTION` and exits 1.
- **`RULES` is 6.** Its comment now says that any change to either proof's logic raises it.
- **`--rejudge`.** It now takes every row of the table, whatever its verdict. Rows whose verdict was `behaves` are judged under `--any-kind`, the others only when their difference is registers or order. With `--write`, rows it could not judge again are taken out, so no row is left under older rules.
- **`--minor --unjudged`.** New: judges the minor functions that have no row yet.
- **`progress.py`.**
  - "Done" counts only `proved` rows.
  - `tested` is reported on its own: a status line, a `--quality` row and the handoff's "Done" line. HANDOFF itself is not regenerated here.
  - `--fuzzy` gives a tested function its diff score, not 1.
  - `tu_status.py` and `daily.py` follow the same rule.
- **`check.py`.**
  - Fails a stale `proved` row, a `pass` row, and a functional mark without a current `behaves` row.
  - A stale `tested` row prints `EQUIV-TESTED <addr> <why>` as a warning and does not fail the check. It claims nothing done, and `verify.py` ignores the line.
- **`drafts.py promote`.** Requires `proved`.

### Docs

- `CLAUDE.md`: "Proof tiers" and "Matching standard".
- `docs/reference.md`: the new decision row, which states the proofs' assumptions in brief.
- `docs/reviews/2026-12-01/followups.md`: the tier policy is applied, V2 is done, B4 can start.
- `CONTRIBUTING.md`, the dread-match skill, `drafts/README.md`, and the batch `README` and `COORDINATOR`.

### Verdict counts

| Before (rules 2 to 5) | | After (rules 6) |
|---|---|---|
| `pass` 147 | → | `proved` 99 (walk 21, symbolic 78), `tested` 48 |
| `behaves` 76 | → | `behaves` 76 |
| `inconclusive` 105 | → | `proved` 25 (walk 3, symbolic 22), `tested` 4, `inconclusive` 22, `fail` 5, removed 49 |
| `fail` 4 | → | removed 4 |
| no row (`NON_MATCHING(minor)`, registers or order) | → | `proved` 31 (walk 1, symbolic 30), `tested` 20, `inconclusive` 1 |
| **332 rows** | | **331 rows**: `proved` 155 (walk 25, symbolic 130), `tested` 72, `behaves` 76, `inconclusive` 23, `fail` 5 |

**The 53 rows removed:**
- 30 rows whose function is no longer a non-matching function of `src/`: 2 are `O` now, and 28 were `U`, mostly drafts.
- 22 rows (old `inconclusive`, rules 2 to 4) whose difference is no longer registers or order.
- 1 row taken out by the contradiction below.

**Done, whole binary** (`progress.py`): **72.6510% → 72.6972%**. That is 146 → 155 verified `m` functions, 40,080 → 48,760 bytes. Tested only (tier 3): 71 `m` functions, 21,328 bytes. Matching is unchanged at 72.4375%, and the headline (matching and clean in form) is unchanged at 18.20%.

- **Lost "done" (48, now `tested`):** 0x7100015b6c 0x7100078e54 0x7100079ed0 0x710007ba20 0x71000f9e84 0x7100110db8 0x71001541a0 0x710015a0e0 0x710015a260 0x71001604e0 0x71001606f0 0x710019da10 0x71001b7eb4 0x710021688c 0x7100216ca4 0x710023b424 0x7100289ec0 0x71002b27d4 0x71002c1630 0x7100314fb4 0x7100315190 0x71003c269c 0x71004ea104 0x7100558838 0x7100558e14 0x71005c4494 0x71006fc4fc 0x7100700594 0x7100702e38 0x71008372ac 0x7100949b7c 0x71009f194c 0x7100b94bec 0x7100d42e94 0x7100d43390 0x7100d45790 0x7100d4a418 0x7100d5abfc 0x7100e211cc 0x7100e3cee0 0x7100e90e6c 0x7100e9d6f8 0x7100f0588c 0x7100f06034 0x7100f0644c 0x71010cdc48 0x7101137bf8 0x7101215464. They stay in `src/` as `NON_MATCHING(minor)` and simply no longer count.
- **Gained "done" (56):** 25 were `inconclusive` before, and 31 had no row. 0x7100078fc8 0x710007cee4 0x7100099678 0x710012436c 0x710014d9e8 0x71001d8000 0x710021f168 0x710025fdf4 0x710027c134 0x71002b0880 0x71002b2f68 0x71002e55e8 0x7100331c08 0x710035e5f8 0x710045b078 0x7100474f80 0x71004dcb40 0x71004dce50 0x71004e2000 0x71004e22d8 0x710050f26c 0x7100569e58 0x7100588f10 0x7100596bd0 0x71006049a4 0x7100652df0 0x71006587bc 0x7100714808 0x71007a6b58 0x71007cf4d0 0x710081cc58 0x710086b2bc 0x71008deae8 0x7100979cd4 0x7100988d78 0x71009b699c 0x71009ce17c 0x7100aadd14 0x7100ac41e0 0x7100ac4c60 0x7100b1a568 0x7100b34b44 0x7100d55b80 0x7100d5afa4 0x7100d5b720 0x7100da9018 0x7100df026c 0x7100e51c54 0x7100e5c63c 0x7100e5cd28 0x7100e91018 0x7100ebf55c 0x71010cf2e4 0x71010d1a90 0x710116dc9c 0x7101181cd8.

### Rows that got worse

- **Five `inconclusive` rows are now `fail`:** 0x7100b4d0ec, 0x7100b51320, 0x7100b51c1c, 0x7100b52550 and 0x7100b5462c, all in `src/game_aca57c/fn_7100b4d0ec.cpp`.
  - They were inconclusive under rules 2 on an unresolved `CRntString` constructor, which now resolves.
  - Each is an `order` pair with a branch target off by one instruction. On a path where the original returns the value it tested (zero), ours sets the result to 1.
  - This is a real behaviour difference. Neither proof proved these pairs, and the test is right.
  - They stay in `src/` as `NON_MATCHING(minor)`, as this job moves nothing. They should go back to `drafts/` or be fixed.
- **No `pass` row became `fail` or `inconclusive`.**

### Contradictions

**One: 0x7100d55920** (`src/game/UnkCollisionContacts.cpp`, an `order` pair).
- The symbolic proof holds, but the emulator test reports a stack object passed to a call that our run never wrote.
- The only difference between the two versions is two adjacent stores swapped. They write disjoint stack bytes, 8 below and 4 at the same offset from the frame pointer. So the proof's claim is right on inspection.
- The function has a function-local static (`NoContact()::s_none`) whose guard the old row could not place. The divergence is most likely in how the harness pairs that static, not in the code.
- As the rule requires, no row is recorded. Before this change the function was `inconclusive` and not done, so it loses nothing.

### Run time

- `equiv_test.py --rejudge --write`: 57.5 minutes for 280 functions to test and 22 left out (one process). The proved ones ran through the emulator as the cross-check.
- `--minor --unjudged --write`: 9.3 minutes.

### Gates

- `abi_facts.py --version 2.1.0 --check-result-used`: 0 differences (335 s).
- `test_renaming.InteriorPointers`: ran on the dump and passed.
- `tools/tests`: 1,988 tests, OK.
- `check.py --version 2.1.0 --update`: exit 0. No `REGRESSION`, `DUPLICATE`, `RELOC`, `UNCHECKED` or `EQUIV` line, and no change to `data/functions/`.
- `policy_check.py` (whole tree and `--base`), `lost_matches.py --base origin/main`, `gen_commands.py --check` and `rename.py --check`: all clean.

Nothing is promoted out of `drafts/`; that is the next job (B4). `docs/HANDOFF.md`, `docs/JOURNAL.md` and `data/tu_status.csv` are left to the merging session.

**Make the reflection census's first placeholder independent of the hash seed (#855, 2026-12-02).**

**Cause.** In `tools/refl_families.py`, `reach()` walked the identifiers of a declaration by iterating a `frozenset` of strings, whose order follows Python's per-process hash seed, and then sorted the placeholders it found by step only. Which placeholder came first, among several at the same step, therefore changed from one run to the next; the census (and `--why`) report that first one and the name that led to it. Nothing else read shared or rewritten files: the census reads `build/check`'s cache only through `progress.cache_objects`, and the two runs differed in the same way under a fixed tree, so this was the whole cause.

**Fix.** Names are walked in sorted order and the placeholders are sorted as a total order (step, token, the name that led to it). The census heading now says each function is counted once, under its first.

**What was affected.** Only which placeholder a function is attributed to in the census tallies (`CBehavior: field_0x10` 590 or 564 in two old runs, `UnkRefCounted` now). The sub-family table, the totals (4,368 declared, 5,885 open, 79 functions, 11,888 undeclared, 3,870 other) and each depth's totals were identical across hash seeds before and after, because membership of reflection-open only asks whether any placeholder is in reach. `progress.py --quality` and the sampled reads are unchanged. `--sample` draws from the sub-family list, unaffected.

**Stable counts** (the rule's tally, functions counted once under their first placeholder): CActorComponent pad_0x10 1,520; CBehavior UnkRefCounted 1,282; CCharClassComponent UnkCharClassEntry_ovb0127 1,076; name UnkStrId 612; at the declaration level, attrs_0x70 (CVariable) 252.

**Test.** `Deterministic` in `tools/tests/test_refl_families.py` runs a synthetic tree with ten placeholder-bearing declarations under eight hash seeds in subprocesses and requires one output; it gives eight different outputs on the old code. Full `tools/tests` pass; three census runs under different seeds are byte-identical.

**Apply the indirect-target floor to every function in ret_used's group (#854, 2026-12-02).**

Review of #852, round 7: `equiv_test.result_used` could answer False (result unread, so both proofs leave x0/s0 out
of the comparison) for a function whose result a virtual caller does read. `abi_facts.ret_used` answers the whole
group of functions a question reaches as one least fixed point; when a caller g returns f's result (a tail branch
to f, or `bl f` with x0 live only to g's return) and g is an indirect target whose direct callers all ignore its
result, g's False was carried down to f. `result_used` applied the indirect-target floor only to the function
asked about. On 2.1.0, 35 of the 10,043 False answers were wrong this way.

- `AbiFacts` takes an optional `indirect` set (default None). With it, every member of `ret_used`'s group that is
  in the set starts at None (not known) rather than False, so the floor flows to whatever such a function
  returns. `equiv_test.Context` now passes `indirect_targets(version)` (data-held pointers and code-formed
  callbacks). Without the set, behaviour is unchanged: `port_lift`, `gen_lift`, `forwarded_args` and the
  `abi_facts` CLI construct it as before and get the same answers.
- The shared cache (`build/port/abi_facts_v16.pickle`) holds answers computed without the floor. An instance
  with the set does not load them (it answers afresh) and writes back the ones it loaded, never its own, so the
  port's cache does not change. No `CACHE_VERSION` bump is needed: nothing cached is stale for its own users.
- Consumers: `abi_registers` (`is not False`), the void-result check (`is not False`) and both proofs (through
  `abi_registers`) treat None as "may be read"; `tools/dread/renaming.py` and `symbolic.py` do not call
  `result_used` themselves.
- Docstrings: `result_used` says the floor applies to every function whose result flows to an indirect
  target's return; the object assumption's "returned" case (renaming and symbolic) now says it covers an
  address that comes back from a callee returning its own argument; the assumptions list in equiv_test names
  code-formed addresses, which #852 added.
- `tools/abi_facts.py --version 2.1.0 --check-result-used`: the reviewer's scan as a re-runnable check. It asks
  `ret_used` one function at a time (with the indirect set) and compares every answer with one fixed point over
  the whole call graph; exit 1 on any difference. About six minutes, so a tool mode, not a test.

**Refuse a near adr/adrp constant that leaves the registers (round 6 of the #851 review) (#852, 2026-12-02).**

Closes the gap the round 6 review of #851 found in `renaming.pc_relative_references`, the self-reference check both proofs share, and restates what that check assumes.

**The gap.** A constant formed by `adr` just outside the body (8 bytes before its start, say) was stored to memory (a stack slot by `str` or `stp`, with or without write-back, or the caller's memory through a pointer argument), loaded back, and offset into the function's own bytes, which may differ between the two versions. Both proofs accepted the pair. Storing a constant counted as "passed on" and was refused only when the constant lay inside the body, and a value loaded back from memory is not followed. The same load made straight through the register was refused.

**The rule now.** A constant within `NEAR` (1 MiB, adr's reach) of the body, inside it or not, is refused wherever it goes somewhere this flow cannot follow but the function's own code may meet it again:
- written to memory by any store, exclusive store or atomic. That covers every register such an instruction reads apart from its address: `str`/`stur`/`stp`/`stnp` in every indexing form, the structure and lane stores, `stlr`, `stxr`/`stlxr`, `swp`, `cas`, `ldadd`-style and `stadd`-style atomics. A value moved into a vector register first (`fmov`, `ins`) was already marked near and refused when stored. `msr` and other system instructions are refused by both proofs on their own.
- in an argument register at a call of the function's own entry (non-tail recursion). Round 6's cases did not include this one; probing it found that it broke both proofs on main.
- in a result or preserved register at a return or tail call of a function that calls its own entry: what it returns comes back to it. This one also broke both proofs on main.

A tail branch to the entry was already followed as a loop. Taken together, a near address can now leave the registers only by being passed to another function or returned to a caller that is not itself, which the stated object assumption covers.

**Assumptions now stated as assumptions** (docstrings of both modules and of `pc_relative_references`):
1. The check follows an address only while it stays in registers. After this change, a near address cannot leave them in a way that comes back untracked.
2. An address formed farther than `NEAR` from the body, or passed out of the body to another function, is taken to stay within the object it names. That holds for compiler output, and it is listed with the other assumptions.
3. The walk runs `self_references` on the original only. That is enough only while the walk requires identical immediates outside relocated words and a relocated adr/adrp names the original's target. The comment at the walk's call says so.
4. Absolute addresses built with movz/movk are not followed. That is safe because the module is position-independent and loaded at a base that varies.

**`[#830] result register dropped (our IR says void)`.** The earlier reruns accepted this pair from round 5 on. It turns out to be a harness artefact: the reproducer passes `results=[]` directly, while production (`equiv_test.abi_registers`) adds x0/v0 whenever `result_used` is not False. The answer does rest on `result_used`, though, and that had a real, small hole. A function whose address the code forms at run time (an `adr`, or an `adrp` plus an `add` of its low bits: a callback) is neither in the call graph nor in `indirect_targets`, so its direct callers alone decided, and they could say "unused". `indirect_targets` now adds those functions (`code_formed_targets`, tested on synthetic words). On 2.1.0, 596 functions have their address formed in code and are not in a data table. 2 of them had `ret_used` False, and neither has a verdict in `data/equivalence.csv`.

**`abi_facts.ret_used` and cycles** (second commit). The old code broke a cycle by caching a provisional False. With mutual tail recursion (f tail-calls g, g tail-calls f), asking about f first could leave g cached as "unused" even when f's callers read the result, and a wrong "unused" makes both proofs ignore a result register. Answers also depended on the order of the questions, and the old code stopped following callers below depth 8. `ret_used` now does three things:
- It collects every function the question reaches: the callers whose own answer matters, found by `result_sites` (a `bl` whose x0/s0 is live only to the caller's return, or a tail branch).
- It solves them together as the least fixed point, ordered False, then not known, then used.
- It caches only final answers.

`CACHE_VERSION` goes to 16, so a cached table of old answers is not loaded. Tests in `test_abi_facts.py` build that cycle with one outside caller that reads the result: both query orders now say "used" for f and g. The old code said "unused" for g when f was asked first. A cycle that nobody reads stays "unused".

Measured on 2.1.0 (every function's answer, the old code asked in address order and in reverse, against the new):
- **Order dependence in the old code:** the two orders disagree on 6 functions. One of them, 0x71006b641c, was "unused" in reverse order and is "used" now: a wrong "unused" that really happened.
- **Against the old address order, 12 answers change:**
  - 7 go from not known to used, because callers are now followed past depth 8.
  - 3 go from used to unused: 0x7100132af0, 0x7100501398 and 0x7100f014e8. Each is an ordering artefact; asked first, the old code also says unused.
  - 2 go from not known to unused, again ordering artefacts.
- **Overlap with the proof inputs:** none of the changed functions has a row in `data/equivalence.csv`. One, 0x71001d0638, is in the measured drafts set, where it changes from not known to used; both answers make the proofs check x0 and v0.
- **Dry proof measurement re-run with this commit:** no pair changes.
- **Cost:** the whole binary takes 310 s instead of about 100 s. It is asked per function and cached.

**Tests.** `test_symbolic.py` and `test_renaming.py` (`Round6`) cover A, A2, A3, the two recursive cases and, in the walk, the result of each store, exclusive and atomic form. All of them fail on main and pass here. Controls: a far `adrp` (2 MiB on) spilled to the stack, or stored to the caller's memory and reloaded, is still proved. The round 5 control "the address of the function before this one, stored" is now refused, by design, so it moved to the refused cases. Whole `tools/tests` suite: 1956 tests, OK.

**Measured** (dry, `--prove-only` through the #851 measurement script, origin/main against this branch). Proved counts are the same for every set:

| set | rows | walk | symbolic | either |
|---|---|---|---|---|
| pass | 147 | 21 | 99 | 99 |
| drafts | 334 | 16 | 148 | 149 |
| minor | 447 | 4 | 57 | 57 |

No pair stopped being proved. Across all 102,993 functions of 2.1.0, the check now refuses 196 more (191 at an `stp`, 5 at an `str`; 3 were refused before), the reviewer's figure for the store rule alone. The recursive and atomic extensions add none, and none of the 196 is in the measured sets. The round 4, 5 and 6 reproducers leave no break, apart from round 6's E', which is the stated beyond-`NEAR` assumption. `RULES` is not raised, as in #847 and #851 for a proof-logic fix. No verdict is written or changed.

**Apply the effort sweep: four barrier-free rewrites; match_batch defaults to medium effort and reports truncation (#853, 2026-12-01).**

Lands the result of an effort sweep of `tools/match_batch.py` on the clean pool: the same 12 functions (already matching, each with a steering form) asked at three effort levels, K=4 candidates per request, output cap 32,000 tokens.

| Effort | Requests | With candidates | Kept | Dollars | Cut off by `max_tokens` |
|---|---|---|---|---|---|
| low | 12 | 12 | 2 | $0.54 | 0 |
| medium | 12 | 12 | 3 | $0.81 | 0 |
| high | 12 | 5 | 1 | $6.12 | 7 ($4.55 of the $6.12) |

Each kept function was kept at exactly one level. At high, 7 of 12 requests spent the whole cap and returned nothing usable, so most of its money bought nothing. N=12 is small: the table shows a direction (more effort did not buy more matches, and high mostly runs out of output), not a rate. xhigh was not run because it would not fit the pool's cap.

### Kept candidates applied

`match_batch.py apply` re-checked each against the file as it is on main (bytes, relocations, every other function of the file, no steering form). Four of the six are in this pull request:

- `fn_710041b180` (CCharClassRobotAIComponent_State.cpp): empty barrier gone, one small inline helper.
- `fn_7100677398` (CCharClassSabotoruAIComponent_b45.cpp): empty barrier gone, one small inline helper.
- `fn_71005a206c` (CGroundShockerFollowPathAction_State.cpp): empty barrier gone, the lookup split into a helper.
- `fn_7100d8bb70` (UnkEntryReset_b47a3.cpp): empty barrier gone; the end pointer is computed through an integer cast.

The helpers' names describe what the code does; I renamed the two the model had named from a guess ("HasActiveComponent", "isMeleeReady") because the tree keeps placeholders for unsure names. No object code changes from the rename.

Left out, though the harvest kept them:

- `fn_71006d445c` (Takumaku): the candidate adds a second struct layout (an empty base class, a padding array and `field_0x` names) for a class that already has a typed one, and changes the parameter's type. That trades one steering form for another and reads worse.
- `fn_71012105e4` (atk): the candidate replaces a commented barrier with a cast of a member's address to an item pointer indexed by `+ 1`: an offset cast in disguise, which the screen does not report.

`tools/check.py --version 2.1.0 --update`: no REGRESSION, DUPLICATE or RELOC line, relocation ceiling unchanged; all four functions were already `O`, so no row of `data/functions/` changes. `tools/fakematch.py` on the four files: 4 functions with a barrier before (3 counted, 172 bytes; the fourth's barrier carried a comment), none after, and `--base origin/main` reports no hit.

### Tool changes (`tools/match_batch.py`)

1. The default `EFFORT` for match batches is now "medium" (was "high"), with the measurement in a comment. It also applies to first-draft batches built without `--effort`; `tools/name_batch.py` is untouched.
2. Truncation is visible: `fetch`, `harvest` (clean, near and first-draft) and `cost` print how many requests stopped at `max_tokens` and their share of the run's output tokens. `fetch.json` records the count, the tokens and the share; a first-draft `harvest.json` does too. The ledger's columns are unchanged. Tests in `tools/tests/test_match_batch.py` use a small synthetic results file.

`submit`'s worst-case estimate still assumes every request spends its whole output allowance at every effort; not changed here.

**Agent deny rules match flags in any order; PreToolUse hook reads the whole command (S4) (#849, 2026-12-01).**

Review finding S4 (2026-12-01 independent review, approved by the owner 2026-12-01): the agent permission deny
rules depended on argument order, so `gh pr merge --admin 815`, `git commit -m x --no-verify`, `git commit -n`,
`git push origin claude/x --force` and `git push origin claude/x:main` matched no deny rule (and the first,
fourth and fifth matched an allow rule). `--admin` has no other backstop, since the ruleset keeps its admin
bypass.

- **Deny rules** (`.claude/settings.json`), contains-style, for both the Bash and the PowerShell tool:
  `gh *--admin*`, `git *--no-verify*`, `git commit -n*`, `git commit * -n`, `git push*--force`,
  `git push*--force *`, `git push* -f*`, `git push* +*`, `git push*:main*`, `git push*--mirror*`, plus the
  unchanged `git push archive *`, `git push * archive *`, `gh repo delete *`, `git reset --hard *`,
  `git clean *`. The allow list, `disableClaudeAiConnectors` and `enabledPlugins` are unchanged.
  `git commit` with `-n` after other arguments is left to the hook, because a pattern would also refuse a
  message such as `-m "fix -n handling"`.
- **PreToolUse hook** `tools/hooks/bash_guard.py` (standard library), on `Bash|PowerShell`. It splits the
  whole command with `shlex` (after `&&`, `||`, `;`, `|`, `&`, newlines, parentheses, `$(...)`, backticks,
  `bash -c`, `eval`, wrappers such as `timeout` and leading assignments; here-document bodies are data) and
  reads git's and gh's own arguments. Deny: `gh ... --admin`; `git commit --no-verify`/`-n` (also in `-an`,
  `-nm`, and unambiguous prefixes such as `--no-veri`); `--no-verify` on any git subcommand;
  `git -c core.hooksPath=...`; `git push` with `--force`, `-f` (also `-uf`), `--mirror` or a `+refspec`; a push
  to or deletion of `main` (including `HEAD` when the current branch is `main`); a push to the `archive` remote
  or to the archive or MPT-Decomp repository. Ask: a push of anything but a `claude/*` branch to `origin`
  (another branch, a tag, `--all`/`--tags`, another remote): CLAUDE.md says those need the owner's OK, which a
  person can give at the prompt, so a deny would only force them to run it by hand. A command that cannot be
  tokenized passes unless its raw text has a dangerous flag next to git or gh. The settings command finds the
  script through `$CLAUDE_PROJECT_DIR` and exits 0 when it is missing, so a stale main checkout cannot stop
  every command; a decision is printed as `hookSpecificOutput.permissionDecision` and the script always exits 0.
- **Test** `tools/tests/test_bash_guard.py` (unittest, run by the `compile` job's tool tests): refuse, ask and
  allow lists against the hook (compound and nested forms included), the same lists against the settings rules
  through a matcher of the documented wildcard semantics (checked against the documentation's own example
  rows), the allow-listed everyday commands (the merge procedure, `--force-with-lease`, `push -u`,
  `push --delete claude/*`) still allowed, and the script run on stdin JSON, including a PowerShell pipe's byte
  order mark.
- **Docs**: a paragraph in `docs/maintaining.md` beside the ruleset's bypass: what is refused, that it is a
  convenience against mistakes and not a security boundary, and that the main checkout must be fast-forwarded
  for it to take effect.

Known false positives of the patterns (the hook is exact): a command whose text contains `--no-verify` after
`git` (for example `git log --grep=--no-verify`, or a commit message naming the flag), or `--admin` after `gh`
(for example a `gh pr create --body` naming it). Commit messages from a file or here-document are not affected.

Not verified live: the session that made this reads `.claude/` from the main checkout, which this branch does
not change until it is merged and the main checkout is fast-forwarded. The hook was checked by piping
synthetic hook JSON through the exact settings command under Git Bash and to the script from PowerShell.

**Refuse round 5's structure post-index and computed self-reference breaks in both proofs (#851, 2026-12-01).**

Closes the two breaks the round-5 review found in the equivalence proofs merged in #846/#847. No verdict is written or changed, `RULES` is unchanged (as in #847, a proof-logic fix does not raise it; `--symbolic` stays off by default), no draft is promoted.

### Break 1 (symbolic proof): a structure load or store's post-index by an immediate

For the two- and four-register structure stores and a single-lane structure load written back by an immediate (32, 64, 8 bytes), capstone reports no immediate operand after the memory operand. The code then took the write-back as a pre-index by the displacement (0), so the base looked unchanged: two overlapping stores could be swapped, or a load moved across an overlapping store, and the pair was proved.

Rule: `renaming._Insn` now reads the amount of a post-index from the instruction's printed text when capstone gives no operand for it; if the text does not name one either, a structure form's write-back counts as a post-index by a register (the base after it is a new root in the symbolic proof, and sp or x29 become unknown in the walk). The symbolic proof and the walk's frame tracking both take it from there, so the walk's sp offset after a structure post-index on sp is right too. The walk already refused the round's pairs (they are no renaming); a test confirms it.

### Break 2 (both proofs): addresses computed from `adr`/`adrp`

`self_references` looked only at the address an `adr`/`adrp` names. Proved wrongly: `adr` to the body's end, then a `sub` back into it and a load; `adr` to just before the start with a load offset reaching into the body; `adrp` of an earlier page, then an `add` of a shifted immediate into the body.

Rule (`renaming.pc_relative_references`, called by `self_references`, so both proofs use it; the symbolic proof on both versions, the walk on the original): a forward data flow over each function's instructions, across blocks and loops to a fixed point. A register holds nothing formed from `adr`/`adrp`, a constant (`adr`/`adrp`, then 64-bit copies, `add`/`sub` of an immediate, write-backs by an immediate), or a value formed from one with something not known (any other operation, a register write-back, two constants meeting at a join), marked near when a constant it came from is within `NEAR` (1 MiB, the reach of `adr`) of the body. Refused:
- a load or store at a constant address whose bytes meet the body: exact, however far away the address was formed;
- a load or store through a constant base with an index, or through a near value: the added amount is not known;
- a constant in the body, or a near value, passed on: stored as a value, in an argument register or call target, in a result, preserved register or x30 at a return or tail call.

A constant outside the body passed on (a pointer to a neighbouring function given as a callback, for example) is taken as the address of what it names, used within that object, as the docstrings already assume for `add`-formed addresses. Refusing by distance alone would refuse ordinary code, so distance only matters where a value not known is added.

Cost on the whole binary (102,993 functions, counts only): the new rule refuses 3 functions at NEAR 1 MiB (2 at 4 KiB). All 3 pass on a value formed near the body from a join or a non-constant operation. None of them is in any measured set.

### The assumption, stated honestly

Both modules' docstrings now say that "the function's code is entered and read only at its entry" is partly checked per function (its own references, above) and partly assumed. The assumed part is no exception landing pad and no pointer into a body held in data. That part rests on a scan of the whole module. The scan is now a test, `tools/tests/test_renaming.py` `InteriorPointers`. It runs on the user's dump when `orig/` and `build/recon/` are present and is skipped otherwise. It prints counts only: 145,813 relocated pointers, none into a function's body. It takes under a second.

### Measurement (dry run, each proof on its own on every pair, before = origin/main's two modules, after = this branch)

| Set | Rows (same instructions) | Walk before → after | Symbolic before → after | Either before → after |
|---|---|---|---|---|
| pass | 147 (147) | 21 → 21 | 99 → 99 | 99 → 99 |
| fail | 4 (3) | 0 → 0 | 0 → 0 | 0 → 0 |
| drafts | 334 (324) | 16 → 16 | 148 → 148 | 149 → 149 |
| minor | 447 (109) | 4 → 4 | 57 → 57 | 57 → 57 |

No pair changed its result, so no real proof was lost. The draft counts differ from #847's (331 rows) because `drafts/INDEX.csv` has changed since.

### 78 against 99

Both numbers are right; they count different things. `equiv_test.py --rejudge --prove-only` (the reviewer's run) tries the symbolic proof only where the walk did not prove the pair: 21 pass rows by the walk, plus 78 by the symbolic proof. #847's table ran the symbolic proof alone on every pair: it proves 99, which are the walk's 21 plus the same 78. So 99 = 21 + 78, the "either" figure. It is the same reconciliation as #847's drafts, 145 against 129. The current main gives exactly these figures (table above).

### Reviewer's reproducers

Re-run against this branch: every round-5 break (4 structure forms, 2 self-reference shapes × 2 proofs; the `adrp` one was already refused at the reviewer's address) is refused by both production entry points, and round 4's attacks and earlier rounds report no break. The legitimate reorderings are still proved: the `ldp q` post-index with a disjoint store, and in the tests the `st2` post-index with a disjoint store. `rerun_earlier` still lists the one accepted pair it listed before (a result register dropped where our IR says void); nothing new.

### Tests

`tools/tests/test_symbolic.py` `Round5` and `tools/tests/test_renaming.py` `Round5` hold each reproducer as synthetic words, refused, plus controls that stay proved. The controls are a neighbouring function's address passed to a tail call or stored, and an `adrp` of a far page with an indexed load. The new tests fail on origin/main and pass here. The full `tools/tests` suite passes (1949 tests).

**lean-measure: first lean run after #832/#834: 16 matches, start 70k to 8.4k tokens, $2.06 per matched KB (#848, 2026-12-01).**

The first lean batch run on the kit as merged in #834 (`lean-worker` agent, one-message attempts, `usage.py` counting each request once, the $5.00 stop line) and #832 (connectors and plugins off in the project settings). The batch was the standard shape: 98 status-U functions of 400 bytes or less from `tools/hubs.py --ready`, three a unit, `prepare.py --model sonnet --budget 3 --per-worker 3 --ghidra`, 33 `lean-worker` jobs in five waves. The functions are the yield; the cost figures are the point. They are added to `tools/batch/README.md` under "What has been measured".

### What the cost changes did (`usage.py`, `coord.py stats`, the worker transcripts)

| | Before (README run table) | This run |
|---|---|---|
| Worker start (first request's context) | about 70,000 tokens (55,000 to 87,000 by run) | median **8,354** (8,090 to 8,393 over 33 jobs) |
| General-purpose probe ("Reply OK", started beside wave 1) | | **59,428** |
| Share of dollars spent on the starts | 24 to 40% (4 to 6 functions a worker), 64 to 81% (1) | **11%** |
| Requests a job | | median 19; last context median 53,760 tokens |
| Requests per graded attempt | | **2.3** overall (633 requests, 271 graded attempts), median 2.2 by job |
| Dollars per matched KB | $2.84 to $5.07 | **$2.06** |
| Dollars a match | $1.05 to $4.57 | **$0.61** |
| Share on jobs where nothing matched | 20 to 44% | 59% (20 of 33 jobs) |
| Stop line ($5.00 per matched KB) | | **did not fire**: $2.79 after wave 1, then $1.63, $1.85, $2.11, $2.06 |

- **The start.** #832 alone took about 10,000 tokens off: the probe started at 59,428 against about 70,000 before. `lean-worker` took off the other 51,000. A worker now starts at about an eighth of its old size, and the start is no longer the main cost.
- **Requests per graded attempt are about 2.3, not 1.** Each function also costs reading its context and Ghidra view, writing its result file and running `declfile.py`. `declfile.py` ran past the shell's 120-second limit in 9 of the 13 jobs with a match, so the worker waited on it or moved it to the background and never read what it listed. Three of the four declaration problems `coord.py land` found (below) came from those jobs.
- **The no-match share isn't comparable with earlier runs.** With three functions a job, more jobs come up empty: the 59% is spent on 61% of the jobs.
- **Dollars:** $10.39 in all; cache writes 40%, output 39%, cache reads 21%.

### The yield

- **16 matches** (4,948 bytes, U to O) in `src/`, plus one match held in `drafts/` (below). 6 matched on the first attempt, 4 on the second, 7 on the third (`matched_on_attempt`). With a reference match: 14 of 68 matched; without one: 3 of 30.
- **94 of the 98 functions already had a draft** from earlier batches (lean-b1 to b5, overnight). Workers weren't given those drafts: `prepare.py` counts only queue history as a prior attempt and reported 0. So this run was a second pass on functions earlier runs did not match, and its 17% match rate is on that harder set. The old drafts of the 14 functions now matched are retired (`drafts.py absorb`). For 0x7100d5c6dc the row was removed by hand: it is defined as `UnkSubTree::Query`, and `absorb` looks only for `fn_` names.
- **Drafts:** 34 rows from `lean-measure`. A new draft replaces an older one only where it scores higher; elsewhere the older one was kept. 10 results were registers-only or order, 71 differ.
- **Permuter (step 7):** on the 6 registers-only drafts, none matched. 0x7100d822c0 came closer, 33 to 13 differing instructions. The first permuter run skipped 5 of the 6 on an `OSError` and a second run went through.
- **No tier-2 promotions**, per the coordination session: registers-only results stay in `drafts/`.

### Steps after the workers

- `coord.py land` listed 4 declaration problems; three are fixed, one is held:
  - `fn_71002a6ab8` now uses the tree's `CRntSmallDictionary<CStrId, UnkCountedRef_l2a6d38>` for unit 365's dictionary. `fn_71002a6d38` is declared once, in `include/game/UnkTU365.h`, which its definition and `fn_71011ac144` now include in place of their own copies.
  - `fn_7100c904ac`: the record of unit 2200 moves out of `src/game/UnkTU2200/fn_7100c8bec8.cpp` into `include/game/UnkCutSceneRecord_lc8bec8.h`, used by both files.
  - `fn_71010fa940` defines the `UnkResetAI_l0fa940` that `include/game/UnkTU2702.h` declares.
  - **Held:** `fn_7100e711dc` matches but stays in `drafts/`. Its callee takes `UnkIdWords4`, which is move-only and defined in `src/game/CMinimapDef_ShrinkToFit_b49.cpp`, while this function copies the record. The two need one shared, copyable record type before it can land without a `reinterpret_cast`. It replaces an older registers-only draft held for the same reason.
- `struct_check`: the nn::atk holder that `fn_710120ff30` and `fn_710120ffc8` both read now has one layout in `include/game/UnkAtkHolder.h`. A local value holder in `fn_710105d3d0` is renamed with a unit suffix, since it is not the tree's `UnkValueHolder`.
- `decl_plan` + `hub_migrate`: 4 symbols moved into unit headers (`UnkTU2510.h`, `UnkTU2744.h`, and the new `UnkTU2754.h` and `UnkTU695.h`), with their comments kept.
- **Not clean in form** (`fakematch.py --base origin/main`): 2 of the 16 matches.
  - `fn_7100dca218` has one offset cast (`+ 0x438` on `UnkCentralUnit`, whose layout lives in a `.cpp`).
  - `fn_710120ffc8` reaches entries through offset helpers, because nn::atk's reference tables hold self-relative offsets.
  - The 4 `untyped-store` hits are variable-size copies, which fakematch does not count.
- **Relocation ceiling raised:** `0x710120ffc8`, section 1. The relocation is its `switch` jump table, an `adrp`/`add` pair to the function's own `.rodata` that the compiler makes, so there is no address to name.

### Kit findings (follow-ups, not fixed here)

- `declfile.py` takes over 120 s, the shell's default limit, so workers don't see its output.
- Workers keep their last attempt as the draft, not their best, in several jobs. When try.py printed no score line, some wrote an estimated or placeholder `best` into their result file. One wrote a file through the shell despite `worker.md`.
- `prepare.py` doesn't see `drafts/INDEX.csv`: it queued functions that earlier batches failed, without their drafts.
- A global that should go through the GOT comes out PC-relative in at least four jobs (`g_unk_7101d47310`, `g_unk_71727bebb8`, `g_unk_710164779c` among them). Hidden visibility on a shared declaration is the likely cause; this run did not check it.
- `tools/tests/test_batch_lean.py::Cap.test_wave_writes_the_budget_try_py_enforces` reads the live `build/lean/config.json`, so it fails in any worktree that has run a batch. It passes without that config, and CI has none.
- `worktree_setup.py`'s proof step runs under the system Python (no `lz4`), and the Ghidra project isn't linked into a new worktree, so `prepare.py --ghidra` fails until it is.

### Recommendation for the next batch

Keep three functions a worker and the $5.00 line. Before the next run, pass each function's existing draft to its worker (or skip functions with a recent failed draft), and make `declfile.py` fit inside the shell's limit. Those two now cost more than the start does.

**Refuse the review of #846's proof breaks in both equivalence proofs (#847, 2026-12-01).**

Fixes the ways the review of #846 found to make the two equivalence proofs (`tools/dread/renaming.py`, the block walk; `tools/dread/symbolic.py`, behind `equiv_test.py --symbolic`, still off by default) accept functions that behave differently. Tool work only: no verdict written, `RULES` unchanged, nothing under `data/` touched. `check.py --version 2.1.0` moves no row.

### The breaks, their fixes and tests

Every test below that names a break fails on today's main (checked by running the new tests against main's two modules).

1. **Commutation with a lane index** (`mul v0.4s, v1.4s, v2.s[1]` against `v2.4s, v1.s[1]` was proved). `COMMUTATIVE` is now a table of forms: add, adds, and, ands, orr, eor, mul, smulh, umulh with three register operands, cmn and tst with two. Both sources must be plain registers of one class, width and arrangement, with no shift, extend or lane index. The vector forms of add, and, orr, eor and mul qualify; adds, ands, cmn and tst keep their flags, which are symmetric. Never swapped: sub, subs, cmp, neg, bic, bics, orn, eon, adc, adcs, sbc, sbcs (carry chains), madd, msub, smaddl, umaddl (an addend), smull, umull, every by-element or widening form, and floating point. Tests: D1 is refused. Controls are proved: vector add, vector eor, scalar mul, and adds with its V flag read. Refused neighbours: sub, subs (with the carry read), bic, orn, eon, add with a shifted operand, madd's addend swapped with a factor, and sbc. `test_commutative_forms` checks the table itself.
2. **Register post-index write-back.** In symbolic, the base after `ld1/st1 {..}, [x0], x2` was taken as the old base plus 0. It is now a new root term, so it may alias anything. In renaming, the same form left sp or x29 at a wrong offset. It now becomes unknown, so a later frame access while a save differs is refused. The other write-back forms were checked and are modelled right; each has a test where a wrong offset would wrongly prove the pair: ldr post-index by an immediate (refused, the two stores share an address), ldp pre-index (refused, likewise) and ld1 post-index by 16 (proved, disjoint). Tests: A1 and A1b. In the walk, an `ld1 [sp], x2` before a restore from a differing save is refused, and the same with `#16` is proved.
3. **References into the function's own body.** The new `renaming.self_references(code, base)` finds a `bl` to anywhere in the body except the entry, an `adr` into the body, an `adrp` of a page the function lies on, and a literal load from the body. Both modules refuse such a function. The walk checks the original at its real address (`equiv_test.prove_renaming` now passes `base`); our words equal the original's or carry relocations to the original's targets. Symbolic checks both versions as linked. The docstrings state what a recursive call to the entry assumes: induction over the depth of recursion, for executions that end. Jump tables stay refused through `br`. Tests: C2 and C2b and an own-page `adrp` are refused in both modules. Control: a recursive call to the entry is proved in both.
4. **Both edges of a branch into one block.** Each successor pair is now checked against the pairs so far and the earlier pairs of the same block. After the walk the pairing is checked whole: one to one, every block either version reaches from its entry paired and run, and each block's edges matching the other's. Tests: C1 and C1b are refused. Control: both versions branching to the next instruction is proved.
5. **Defaults.** An instruction outside explicit tables is now no proof in both modules. The tables are `renaming.PURE`, `LOADS`, `STORES`, `ACQUIRES`, `RELEASES`, branches, barriers and hints, traps, `mrs tpidr_el0`, and (walk only, as before) exclusives and atomics. The reviewer's class has a real instance: capstone reports no flag access for `cfinv`, so `cmp; cfinv; cset` against `cfinv; cmp; cset` was proved. It is now refused, as is an `rbit` renaming (an instruction not in the tables). PURE holds the register-only mnemonics found in every same-instruction pair of the pool below, plus the obvious neighbours of forms already handled (sxth, sxtb, uxth, uxtb, ubfiz, sbfiz, smulh, fmadd, fmsub, fnmadd, fnmsub, fcmpe, fccmpe). Each mnemonic has a form in `PURE_FORMS` (test_renaming.py) with its registers and flags. `PureForms` checks that every mnemonic has a form and that each form's roles are right. test_symbolic's `test_pure_forms_are_plain` checks that each form is run as a plain instruction and that its flag reads and writes are seen. Measured cost: 0 real pairs newly refused.
6. **Smaller points.**
   - `linked_code` compared one string, or one entry of a constant section, but a load could reach further. A load or store through a constant's low bits wider than the bytes compared is now refused (`access_bytes`). Test: `ldr q0` through an 8-byte constant is refused, and `ldr d0` is proved. An address formed with `add` is assumed used within its object (now stated in the docstring).
   - In `renaming._State.meet`, a slot holding a differing save on only one path into a join now becomes unusable. Before, a restore from it gave back entry values on a path where nothing was saved. Test: a save on one path, then a restore after the join, is refused.
   - New end-to-end tests of `prove_order` and `linked_code` on a synthetic pair (`LinkedCode`):
     - Two equal literals in ours, where the original holds the bytes at one place: both are placed there, proved.
     - The same, where the original holds them at two places: refused.
     - Two local statics of one kind: refused.
     - One static: placed, proved.

All reproducers of `attacks.py` that behave differently are refused, and none of `rerun_earlier.py`'s. The one it lists as accepted is the #830 "result dropped" case with `results=[]` (our IR alone); with the original's facts it is refused (`test_argument_and_result_registers_of_the_original`). B8 and B9 of `attacks.py` (legitimate pairs) are now refused, because their test code calls a label inside the assembled text, which is a call into the function's own body.

### Measurement (dry run, each proof run on its own on every pair; private objects under build/)

Method: compile each file and diff it as `check.py` does. Classify with `asmdiff.classify`. Run the walk (`prove_renaming`) on `registers` pairs and the symbolic proof (`prove_order`) on `registers` and `order` pairs, each one independently of the other. The sets:

- **pass**: the `pass` rows of `data/equivalence.csv`.
- **fail**: the `fail` rows; their files are in drafts.
- **drafts**: the `registers or order` rows of `drafts/INDEX.csv`.
- **minor**: functions of src/ files marked `NON_MATCHING(minor)` with no current pass or behaves row. This counts every such function in those files, so it is wider than the #846 table's 389.

| Set | Rows (same instructions) | Walk before → after | Symbolic before → after | Either before → after |
|---|---|---|---|---|
| pass | 147 (147) | 21 → 21 | 99 → 99 | 99 → 99 |
| fail | 4 (3) | 0 → 0 | 0 → 0 | 0 → 0 |
| drafts | 331 (320) | 17 → 17 | 145 → 145 | 146 → 146 |
| minor | 447 (109) | 4 → 4 | 57 → 57 | 57 → 57 |

No pair changed verdict. All 21 walk-proved pass rows stay proved. No `fail` row is proved. None of the shapes these fixes refuse occur in a proved pair. The reviewer's scan saw "bl into itself" only in unlinked objects, where a relocation's empty field points at itself. Its "adr into itself" originals are jump tables, already refused.

**145 against 129, reconciled.** Both runs found the same 146 drafts proved. #846's 145 is the symbolic proof run alone on all 331 rows: it proves 145, among them 16 of the walk's 17. The reviewer's run is `equiv_test.py --drafts --prove-only`, which tries the symbolic proof only where the walk failed: 17 by the walk plus 129 by the symbolic proof, so 17 + 129 = 146 = 145 + 1. The pool is the same. `--prove-only` counts 320 rows rather than 331 because 11 drafts are no longer same-instruction pairs: 3 operations, 2 conditions, 6 control. 320 − 146 = 174 not proved.

### What each proof assumes after this change

Both:
- capstone decodes right. The operand-role table lists every register an instruction reads and writes. ROLES and PURE_FORMS test this form by form.
- Callees follow AAPCS64 and read only the argument registers abi_facts lists (every one for an indirect call). Arguments and results are the union of our IR's and the original's facts. The original reads no value no one set. A trap does not return.
- The function is entered only at its entry. No exception landing pads (`-fno-exceptions`). No pointer into its body is held in data and called through: checked for code references, not for data. A recursive call to the entry rests on induction over the recursion depth, for executions that end.

The walk alone: relocations name the original's targets (`check_relocs`).

The symbolic proof alone:
- An instruction in the tables is a function of its register reads and the flags (as capstone, its condition or its carry says). Only stores, calls, acquire and release accesses and barriers have effects. FPSR's cumulative flags are not observed and FPCR does not change.
- A load reads only `[address, address + size)` and has no effect. Plain accesses race with no other thread.
- A callee is deterministic in its target, its argument registers, sp, x18 and memory.
- Our relocations are placed at the original's targets as `linked_code` places them: a string or constant at the original's one place holding its bytes, with an access through its low bits no wider than those bytes and an `add`-formed address used within its object; a local static at the original's only static of its class.
- 64-bit address arithmetic does not wrap for offsets below 2^40.

Tests: `python -m unittest discover -s tools/tests -t .` (1944 tests) passes.

**Symbolic proof for order pairs (tools/dread/symbolic.py), behind --symbolic (#846, 2026-12-01).**

A **static proof for `order` pairs** (the same instructions in another order, registers possibly renamed), so that such a function need not rest on the emulator test the review of #830/#838/#844 broke in every round. New module `tools/dread/symbolic.py`, wired into `tools/equiv_test.py` **behind `--symbolic`, off by default**: no verdict is written, `RULES` is unchanged, `data/equivalence.csv` is untouched. The reviewer should attack it before it decides anything. `--prove-only` is a dry run (walk and symbolic proof only, no emulator, verdicts `proved` / `not proved`, never written).

### The rule

1. **Same graph.** Each version is cut into basic blocks (a call does not end one; a block reached only by an unconditional edge from a block with no other exit is merged into it). Blocks are paired from the entries along the edges, one to one: taken with taken, fall-through with fall-through, `b.ne T` against `b.eq F` (and cbz/cbnz, tbz/tbnz) with the condition and targets swapped back. Layout may differ.
2. **Terms.** Each block pair is run on uninterpreted terms: a register (x0-x30, v0-v31, sp, flags) read before written is a symbol for its entry value; an instruction's output is `op(signature; terms it reads; which output)`, the signature being its mnemonic and operands with registers abstracted to class and width, immediates kept, pc-relative targets absolute. What it reads is tools/dread/renaming.py's operand-role table (its 110-form test) plus the flags. Normalised only: the two sources of integer add, adds, and, ands, orr, eor, mul, smulh, umulh, cmn, tst (plain registers of one width); a 64-bit or whole-vector register copy is its source; a scalar fmov and the ubfm/sbfm aliases do not read their destination (capstone marks it read). Floating point is never reordered.
3. **Memory.** Fences (calls, acquire loads, release stores, barriers) must be equal term for term and in order. Between fences the stores must be the same multiset and any two that may overlap in the same order (Mazurkiewicz trace equivalence). A load's term names the fences before it and the stores since the last fence that may reach its bytes; the loads of a block must be the same multiset. Two accesses are **provably disjoint** only with the same root term (base through add/sub-immediate and write-back, same index term/shift/extend) and byte ranges `[c, c+size)` that do not meet; everything else may alias.
4. **Edges.** Branch conditions must be equal terms (a `b.cc` on a register `cmp a, b` reads the relation of a and b: `cmp b, a` with gt/lt, hi/lo, ge/le, hs/ls swapped reads it too; floats eq/ne only). Every register live into a successor must hold in the original a term some register of ours holds: that is the successor's renaming, chosen from every edge run so far (blocks run in the original's reverse postorder; up to 32 choices tried where ambiguous), and every later (back) edge must agree.
5. **Calls and returns** as the renaming walk: argument registers the callee reads (abi_facts; all for indirect) equal unless the original's holds a value no one set; sp, x18 equal; after a call x0/x1/v0-v3 are the call's results, other caller-saved registers and flags hold junk (a per-version symbol equal to nothing), v8-v15 keep their low halves. At a return x30, sp, x18, x19-x29, v8-v15 equal, results equal unless the original's is junk. Tail calls: both.

Relocations: `asmdiff.check_relocs` reads fields at the same offset, which an order pair does not keep, so `equiv_test.linked_code` fills each of our relocated fields as the linker would with every symbol at the original's address (`fill_field`, tested): calls, pages, low bits, the original's GOT slot holding the symbol, a string at the one address the original function forms that holds its bytes, an import called at one address, and a function-local static only when `local_statics` pairs it with the original's **only** static of its class (`forced_statics`; two or more of a class are paired by order, which an order pair need not keep). Anything else is no proof.

### What it refuses (by construction, not sampling)

Every reviewer reproducer that differs in behaviour (round 1: B1-B7; round 2: T1, T2, T4, T5; round 3: N1, N5, N3; the renaming walk's attacks on #830 and its controls) is a test in `tools/tests/test_symbolic.py`, as are: a load across a store or call, two stores swapped, a store across a call, two calls swapped, a float add with swapped operands, a compare of another width, another branch target, a live-out mismatch at a join and on a loop's back edge, overlapping stores swapped, a load across an overlapping store, stores through two bases, a store across a release store, a swapped compare without its swapped condition, a float order compare swapped. Also refused: indirect jumps, system/exclusive/atomic instructions, conditional branches out of the function, a callee-saved register saved to a different slot or a different register saved (where the renaming walk has a rule; the walk still runs first).

A soundness bug found while measuring and fixed before this PR: the renaming into a block read a predecessor's exit registers with `.get()`, which skips the lazy entry symbol, so a register the predecessor did not touch was taken as "no value" and renamed to itself unchecked. A test (`a renaming carried through a block that does not touch it, then broken`) holds it.

### Measurements (dry run, no verdict written; private objects under build/)

| Set | Rows | Renaming walk | Symbolic proof | Either |
|---|---|---|---|---|
| `pass`, proved by the walk | 21 | 21 | 21 | 21 |
| `pass`, by the emulator (102 `order`, 24 `registers`) | 126 | 0 | **78** | 78 |
| `behaves` (none same-instructions) | 76 | 0 | 0 | 0 |
| `inconclusive` (45 `order`, 12 `registers`) | 79 | 3 | 26 | 26 |
| `fail` (in drafts now: 3 `order`, 1 `operations`) | 4 | 0 | **0** | 0 |
| drafts `registers or order` (251 order, 69 registers now) | 331 | 17 | **145** | 146 |
| src `NON_MATCHING(minor)` without a current verdict (55 order, 12 registers) | 389 | 1 | **39** | 39 |

`equiv_test.py --rejudge --prove-only` gives the same on the 147 pass rows: 21 walk + 78 symbolic. No `fail` row is proved (the three order pairs are refused: a load reading the same address at another point among the stores). The 26 `inconclusive` rows proved were inconclusive for coverage or an unresolved name (a static the rules-2 test could not place), not for a difference.

The 48 emulator passes it refuses: indirect jump 7; a store's value computed from fadd/fmul operands in another order 7 (+3 live-out); a load moved across a store or call that may overlap it 6 (+4 at a call argument, +3 loads); branch condition 4; section relocation not placed 3; live-out other 6; return 2; other 3.

### Refusal histogram (same-instruction pairs, all sets, overlapping)

| Count | Reason |
|---|---|
| 56 | a load moved across a store or call that may reach its bytes (26 at a store, 11 at a call argument, 19 as a load) |
| 42 | a function-local static with others of its class (paired by order: not used) |
| 32 | operands in another order where none is put in order: fadd and fmul nearly all (floating point is not reordered), a cmp and a csel |
| 41 | a live-out register no register of ours holds (12 a computed value against another, 15 unexplained, ...) |
| 30 | other relocations: an import called at several places 12, a section reference 11, other 7 |
| 24 | a branch condition that differs |
| 13 | another graph |
| 12 | an indirect jump (jump tables) |

### What it assumes (for the reviewer to aim at)

- capstone decodes right, and the operand-role table (tools/dread/renaming.py, 110 forms tested) lists every register an instruction reads and writes; flags read when capstone, the condition code or a carry-reading mnemonic says; DEST_ONLY forms really write all of their destination.
- an instruction is a function of what it reads (and a load of the bytes `[address, address + size)` it reads, size from `_access_size`, 64 when unknown); nothing has an effect but its register results except stores, calls, acquire loads, release stores and barriers; FPSR's cumulative flags are not observed and FPCR does not change.
- loads have no effect and may be reordered among themselves and across stores they provably miss (no device memory, no volatile access whose order matters); no other thread observes the order of plain accesses.
- callees are AAPCS64 and deterministic (same target, argument registers, sp, x18 and memory: same effect and results), read only the argument registers abi_facts lists (all for an indirect call), preserve x19-x29, sp, x18 and d8-d15.
- as the renaming walk: the original does not read or pass a value no one set (where its register holds junk, ours is not compared there); results and arguments are the union of our IR's and the original's facts; a trap does not return.
- our function, symbols and literals sit at the original's addresses: a relocation means the address `linked_code` places it at (a string by its bytes among the addresses the original forms; a local static at the original's only one of its class).
- 64-bit address arithmetic does not wrap for offsets under 2^40.

### Next, by count

1. Loads across possibly-overlapping stores or calls (56): genuinely input-dependent (the reviewer's class). Only provable with aliasing facts the code does not give (distinct objects by type, a local whose address never escapes); not sound without them.
2. Statics paired by order (42): needs names for local statics in data/ or pairing by what the proof itself shows.
3. Float commutation (32): a policy decision (IEEE fadd/fmul commute except for which NaN payload propagates; with FPCR.DN set they commute exactly).
4. Branch conditions (24) and jump tables (12).
Instructions moved between blocks and merged or duplicated tails stay refused; they show up as `graph` (13) and part of `live-out`.

Tests: `tools/tests/test_symbolic.py` (77 hand-assembled pairs, no game data); the renaming tests unchanged.

**verify.py keys on exit status; setup.py never deletes its source; workflows: env and pinned actions (#845, 2026-12-01).**

### V4: `verify.py` keys on exit status

`verify.py` failed only on BUILD FAILED, REGRESSION and DUPLICATE lines and on tracebacks, so a `check.py` that exited 1 for EQUIV, REFS or UNCHECKED lines still gave `RESULT: PASS`. Now the exit status is the contract: after the existing checks, a non-zero exit of `check.py --update` fails the gate; its EQUIV, REFS and UNCHECKED lines are parsed (`check_kinds`) only to name the failure and the next step, and a failing exit that no known line explains fails as "no line saying why". Every other step already failed on its exit except `decl_check.py --json`, which exits 0 whatever it counts without `--base`; it now fails the gate when it exits non-zero (the tool itself broke), and its counts stay informational. The baseline run prints a note when `check.py` exited non-zero; the `--update` run decides.

Tests (`tools/tests/test_verify.py`, no game data): a new `StandInCheck` class runs `verify.py` against real stand-in scripts in a temporary `tools/`, so the exit status travels through the subprocess as in a run. A stand-in that exits 1 printing only EQUIV lines fails and names them, and REFS and UNCHECKED lines are named the same way. One that exits 1 printing nothing recognisable fails too. Exit 0 passes. There are also canned-output tests for `decl_check.py` and `name_check.py` failing exits.

### T4: `setup.py` never deletes the dump it copies from

`copy_tree` removed the destination and then copied, so `--exefs orig/<ver>/exefs` deleted the ExeFS. Through a worktree's `orig` junction, the same mistake deleted the main checkout's dump. Now:
- Both paths are resolved through links and junctions (`Path.resolve`). The run is refused, before anything is hashed or written, when a source is a destination, contains one, or lies inside one.
- Each tree is copied into a sibling temporary directory (`.exefs.new-*`) and checked against the hashes taken from the source. Only then is the old tree renamed aside, the copy renamed into place and the old tree deleted. A failed, interrupted or mismatching copy leaves the previous tree untouched and removes its own temporary directory.

Tests (`tools/tests/test_setup.py`, temporary directories only): the same path is refused for ExeFS and RomFS. Nested paths are refused in both directions. A source that reaches the destination through a directory link (a junction on Windows) is refused, and so is a destination whose `orig/` is a link to the source's (the worktree case). In every refused case the old tree is unchanged byte for byte. A copy made to fail on its second file, and a copy that hashes differently, each leave the old tree intact with no temporary directory left over. A second, good copy replaces the tree.

Other deletions checked: `worktree_setup.py` removes nothing. It returns "present" for any path that exists, links with `mklink /J` or `os.symlink`, and copies only into paths that do not exist. Its docstring already says to remove links with `rmdir`. Inside `setup.py`, the old tree is deleted with `shutil.rmtree`, which on Python 3.8 and later unlinks a junction inside the tree without recursing into it. The swap renames the resolved real directory, never a link.

### S6: workflows

- No `${{ }}` expression is left inside any `run:` script in the four workflows. In `policy.yml`, the four `--base "origin/${{ github.base_ref }}"` steps now read `BASE_REF` from `env:`, as the two summary steps already did. In `check-local.yml`, the build step's event name and the `record` job's inputs hash now come in through `env:`. A new test, `tools/tests/test_workflow_expressions.py`, reads every workflow without a YAML library and fails on `${{` in a `run:` script. Run against main's workflows, it finds exactly the six lines fixed here.
- Every action is pinned by full commit SHA, with the tag in a trailing comment. The versions are unchanged: each SHA is the commit the tag in use points to today, read from the action's own repository (`gh api repos/actions/<name>/git/ref/tags/<tag>`, all lightweight tags):
  - `actions/checkout@v4`: `11d5960a326750d5838078e36cf38b85af677262` (v4.4.0)
  - `actions/setup-python@v5`: `a26af69be951a213d495a4c3e4e4022e16d87065` (v5.6.0)
  - `actions/cache@v4`, `actions/cache/restore@v4` and `actions/cache/save@v4`: `0057852bfaa89a56745cba8c7296529d2fc39830` (v4.3.0)
- Nothing else in the workflows changed: job conditions, the fork-guard comment, `DECOMP_PATHS` and the triggers are as they were (`tools/tests/test_decomp_paths.py` passes).

### Checks run

The full tool test suite passes locally. So do the policy job's steps that need no dump: `policy_check.py` (whole tree and `--base`), `decl_check.py --strict --base`, `struct_check.py --base`, `lost_matches.py --base`, `rename.py --check`, `rename_global.py --check`, `gen_commands.py --check`, `gen_classes.py --check` and `fakematch.py --unset --strict`. `check.py` and `verify.py` were not run against the real tree, because this worktree has no dump. Because this pull request changes `check-local.yml`, the self-hosted `check` job runs on it.

**Trace the alias offsets, alias globals, compare void results (equivalence rules 5) (#844, 2026-12-01).**

The second adversarial read of the tier-2 machinery (after #838) found that every round-1 reproducer was closed and the renaming proof held up. The test still had one confirmed break and two weak spots. This closes them, raises `RULES` to 5, and re-judges every `pass` and `behaves` row with `--rejudge`. It also re-judges the 31 rows in `src/` that #838 left `inconclusive` with "IR void, callers read a result". Nothing without a verdict was judged, and nothing in `drafts/` was written or promoted.

### 1. Alias offsets from traced accesses (T4 confirmed, T1 unmasked)

A store through an address built with `add` (`x8 = p + 32; *x8 = v`) moved across a load from `q` still passed: the alias offsets came only from the instructions' load and store displacements.

- `pcode_emu.Machine` now records each run's distinct accesses outside the stack (`traced`, at most `MAX_TRACE` = 4096).
- `equiv_test.alias_variants` places each pointer `q` so that an access the base run made near `q` lands on a store it made near another pointer `p`, or a store near `q` lands on an access near `p`.
- The two accesses then overlap exactly, however the address was formed: a displacement, an `add`, or an index register at the index value the input reached.
- `alias_offsets` (the static displacement differences) is gone.
- A base run whose trace overflowed makes the verdict `inconclusive`.
- Calibration mutants `T4` and `T1` (an indexed store whose index is a byte loaded from `p`, not masked) run through `hardened_rounds`, and both must `fail`.

### 2. Globals the function addresses directly (T2)

New `("g", …)` shapes alias a pointer argument or pointer word with each global the run accessed directly: a mutable image word that no pointer reaches. They use the traced offsets. The coverage rule now applies whenever any alias shape exists, not only when there are two or more pointers. Calibration mutant `T2` must `fail`.

### 3. `ret_used` and calls through a pointer

`equiv_test.result_used` returns `None` (not known) for any function whose address the image stores in data, unless a direct caller reads its result. "Stored in data" means `tools/vtables.py`'s runs of one function pointer or more: 77,374 functions. Before this, `abi_facts.ret_used` could be False for a virtual function whose direct callers ignore x0. With `None`:

- the proof (`abi_registers`) checks x0 and v0 at the return;
- the test compares them (item 4).

`tools/vtables.py` joins `check-local.yml`'s `DECOMP_PATHS`.

### 4. Void IR results are compared, both directions

When our IR result is void (not through x8) and `result_used` is not False, `judge` now compares x0, and s0/d0 where the original writes v0 (`void_registers`), at every return both runs reach (`void_compared`):

- equal on every input: the function is judged on its other results as usual;
- different on some input: `inconclusive`, not `fail` (the value may be scratch).

This replaces #838's blanket `inconclusive` for "IR void, callers read a result", and it adds a comparison for virtual functions that had none.

### Verdicts

Counted over the 198 `pass`/`behaves` rows plus the 48 "IR void" rows of #838:

| | before (RULES 4) | after (RULES 5) |
|---|---|---|
| proved (tier 2) | 21 | 21 |
| tested (tier 2) | 97 | 126 |
| behaves (functional, tier 3) | 80 | 76 |
| inconclusive | 48 | 22 |
| fail | 0 | 1 |

**The 48 "IR void" rows:**
- **31 in `src/` (still `NON_MATCHING(minor)`):** 29 recovered as tested passes. 2 stay `inconclusive`: 0x7100ed6448 (x0 differs at the return; its callers store through the x0 it returns) and 0x7101110e18 (s0 differs).
- **17 in `drafts/` since #838:** judged but not written. 15 would behave, 0x710064e694 fails (a byte of a global differs at the end of one input), and 0x710007839c is inconclusive (s0 differs). Promoting the 15 is left to a separate `drafts.py promote`.

**Virtual rows with `ret_used` not True:** none of the 198 rows changed verdict because of the void comparison. Every such row compared equal in x0, and in s0/d0 where the original writes v0.

**Rows that changed:**
- 0x7100e2d4ec: `behaves` to `fail`. It reads a slot's coordinates after storing to the box, which differs when the box overlaps a slot.
- 0x710105d3d0: `behaves` to `inconclusive` (a mutant passes too).
- 0x7100017948 and 0x710006981c: `behaves` to `inconclusive` (their runs make more than 4096 distinct accesses). Raising the cap to 65,536 made the two take over 20 minutes without a verdict, so it stays at 4096.

### Functions that lost a verdict

All four had `NON_MATCHING(functional)` marks without a current `behaves` verdict, so they went to `drafts/` (`drafts.py add`, from `v2c-rejudge`, the reason in the INDEX row):

- 0x7100e2d4ec
- 0x710105d3d0
- 0x710006981c
- 0x7100017948: its file's other function (0x7100017ce8, minor) stays in `src/base/UnkAssetRecordMap.cpp`; the whole file is the draft.

### What the test still assumes

- A callee changes only memory outside the stack, its own arguments' stack objects and stack objects whose address escaped before it.
- A callee's writes are the same in both runs whatever order the reads came in.
- Two pointers alias only at the offsets the first `ALIAS_BASES` (4) inputs' own traced accesses give. An access only another input or path makes adds none.
- Aliasing is tried only between pointers, or a pointer and a directly addressed global, whose objects those inputs touched within `OBJECT_REACH` (-0x100 to +0x1000), one side written.
- A pointer is an argument or one of the first `ALIAS_WORDS` (8) pointer words read.
- At most 512 shapes and 4096 traced accesses per run; more is `inconclusive`.
- `result_used` sees direct callers and addresses stored in data. An address only code forms (a callback passed as an argument) is not seen.
- Float NaN payloads come out as the host computes them.
- Inputs take only the values the input search found.

### Checks

- `python -m unittest discover -s tools/tests -t .` passes.
- The new calibration mutants T1, T2 and T4 fail on #838's code, and the new `alias_variants`, coverage and void-result tests error there.
- `check.py --version 2.1.0 --update` passes; its `data/functions/` rows are committed.

**Land four held matches by reconciling their declarations; repair 47 drafts (#843, 2026-12-01).**

Step B2 (drafts held only on a declaration) and the leftover of B3 (stale index rows, drafts that stopped building). Four of the five byte-matching held drafts reach `src/` as `O`; the fifth stays a draft because its honest return type does not match. 47 drafts build again; `drafts/INDEX.csv` is regraded throughout.

### The five held matches

- **0x7100125a64 → `O`.** The tree declared it `Vec2_ebfa7c (Vec2_ebfa7c*)` in the navmesh unit; the draft read start, end and delta (+0x0, +0x8, +0x10) through its parameter, which is exactly `UnkSweep2D` (`include/game/UnkSweep2D.h`), the type `fn_710012bcd0` already takes from the same pointer. One declaration in `game/malloc.h`: `UnkVec2Result fn_7100125a64(const UnkSweep2D*)` (both result types return through x8). The navmesh probes `fn_7100ebfa7c` and `fn_7100ebfd4c` now take that sweep as well: their old `Vec2_ebfa7c* pos` was the sweep, read as its start point and recast to `UnkSweep2D*` for `fn_710012bcd0`. That cast is gone. The callers' casts now name `const UnkSweep2D*` instead of `Vec2_ebfa7c*` (six files in `src/`, two drafts). Every caller keeps its status.
- **0x7100662110 → `O`.** The tree declared `void (void*)`. The draft forwards x1 to the base step `fn_710110cca4`, and its only caller, `fn_71003c60c0` (CAutoolAIComponent), leaves x1 untouched before the call: it forwards its own second argument. So the declaration is `void fn_7100662110(UnkRobotAIComponent*, void*)` (`game/CRobotAIComponent.h`), and `fn_71003c60c0` gains `void* arg`. The new layout header `game/UnkRobotAIComponent.h` (owner +0x30, id source +0x146c8) replaces the draft's local view. The Autool AI view derives from it, and its owner is now the shared `UnkActor`, where it read +0x280 and +0x2a0 through a private owner struct.
- **0x7100741aa8 → `O`.** There were two placeholder types for one object. The new `game/UnkFlockingSwarmController.h` gives CFlockingSwarmControllerComponent (0x468 bytes by reflection) the members the update step reads (+0x90, +0xb8, +0xe8, +0x2ac, +0x334, +0x340, +0x368) and `mode` at +0x390. `UnkSwarmHold_b66a4` (Redenki) now derives from it and keeps only its own member at +0x56c, renamed `area_time` so it does not shadow the base's clock. The declaration is in `game/CFlockingSwarmControllerComponent.h`. The draft's local copies of `UnkVec3Result`, `UnkVec3_cs` and `fn_71000d4a50` give way to their headers.
- **0x7100d36688 → `O`.** `Unk1_7100d36688` and `UnkObj188_b43a3` are one 0x188-byte collider. The new `game/logic/collision/UnkCollider188.h` has the vtable, the handler list at +0x128 (its allocator is `base::IAllocator`, slot 0x40 `Allocate`), the shape at +0x158 with its owner flag at +0x160, and the slot count and slots at +0x164 and +0x168. The vector resize `fn_7100c77bcc` uses it, and its destructor call is the vtable's slot 1 (`Destroy()`). The declaration is in `game/logic/collision/CCollider.h`. Both functions match.
- **0x7100494c9c stays held.** The evidence says `bool`: the caller `fn_7100481914` (`O`) tests only bit 0 of the result (`tbz`). As `bool`, the 0/1 mask moves into the shared exit. Five more bool forms were tried (a bool result variable, a ternary, the early return inverted, xor, a masked u32 callee) and none matches. Its note says so.

The equivalent-only drafts held on a declaration (B3's list) touch none of these declarations, so none is cleared.

`0x7100662110` needed its relocation ceiling raised (`--raise-reloc-ceiling`): its 8 unresolved relocations are the guards and values of the function-local statics `UnkAll_SpitSend()::s_value` and `UnkNone_SpitSend()::s_value`, which carry no address. No other ceiling changed.

### Regrade and repair

`drafts.py build-check` found 83 drafts that did not build (84 counting `AssetName_pilot.cpp`, which builds but had no row). 47 are repaired, all by mechanical spelling only (same callee by address, same member by offset):

| Cause (the commit that moved the tree) | Repaired |
|---|---|
| `StringPoolEntry`'s string is a `CRntString`: `->Hash()`, `->Key()`, `->string.data` | 16 |
| `CStrId::MoveConstructReloading`/`ReleaseAndTakeReloading` are the plain moves | 9 |
| `CTypedValue`'s `field_0x0`/`field_0x14` are `data`/`by_reference` (incl. three UnkTunableReflValue rows B3 had examined) | 8 |
| The track query's result is a `CTrack`: cast to the queried class's reflected header (or `UnkTrackRecord::sAction`), `start`/`end` | 8 |
| `game_s2/UnkWeakHandle.h` is `game_s2/WeakHandle.h`, `UnkWeakHandle` is `WeakHandle` | 4 |
| A global declared again locally with another type (`g_unk_71016496f0`, `g_unk_710164b958`) | 2 |
| Renamed string-pool types (`UnkStringData`, `UnkFilePathStrIdBase`, `UnkStringPool`) | 1 |

(48 fixes in 47 drafts: 0x71008c7e54 needed both the WeakHandle header and its global.)

Most repaired rows grade exactly as their row already said, which confirms the repairs give back the code the drafts had. Six rows that read `build fails` now grade: 0x71000a23f0, 0x7100ad8238, 0x7100fbd670, 0x710081bb50 (registers or order, 97.9%), 0x71008567ec and 0x7101067698. None of the repaired drafts byte-matches. Among all repaired drafts, 0x710081bb50 is the only newly graded registers-or-order row.

36 drafts still do not build. 35 were already examined (their notes say why). The new one is **0x7100dccd90**: it passes `g_unk_71727bd298` to `fn_7100332c80` as a property name (`UnkPropertyName*`), but the tree's one declaration makes it a `StrIdBase` that `src/` uses as an id. Which one the global is needs deciding, and a cast would hide the question, so it stays failing with that note.

`AssetName_pilot.cpp` gets no row. The index has one row per address. Five of its six instantiations are `O` in `src/` through other definitions, and the sixth, InsertMove (0x710001ead8), already has a draft (`drafts/game/UnkTU25/fn_710001ead8.cpp`, 7.0%). That row's note now points at the pilot, whose InsertMove grades 35.6%.

Index now: 987 operations, 729 control flow, 331 registers or order, 196 calls, 47 conditions, 38 build fails (36 above plus two rows whose files do not define their address), 1 match (0x7100494c9c).

Checks: `check.py --update` (no REGRESSION, DUPLICATE or hand-written RELOC), `lost_matches`, `decl_check --strict`, `struct_check`, `fakematch --base` (no new counted form; one variable-size `__builtin_memcpy` in 0x7100d36688, as before in the draft), `fakematch --unset --strict`, `policy_check`, `rename(_global) --check`, `gen_commands/gen_classes --check`, `drafts.py build-check --base origin/main` (breaks 0, repairs 47), tool tests.

**CComponent's members: entity, last_update_time, draw_debug (#842, 2026-12-01).**

`CComponent`'s own bytes 0x30..0x3d, which the reflection data does not describe (its three reflected
properties, bEnabled, bUseDefaultValues and bWantsEnabled, have no storage), become three members through
`data/class_members.csv`; `tools/gen_classes.py` learns to spell `CEntity*` (a forward declaration: CEntity has
no header of its own yet). `include/reflected/CComponent.h` is regenerated; `gen_reflection` leaves
`src/reflection/` unchanged.

| Offset | Type | Name | Source |
|---|---|---|---|
| 0x30 | `CEntity*` | `entity` | The constructor 0x71010c4148 zeroes it; 0x71010c41c0 stores the owner at +0x18 and keeps it here only when the owner's class is `CEntity`'s (`CEntity::refl_GetClass`, 0x7100d70c20; a class test), else null; the property handler 0x71010c4250 reads the owner's character class through it. Type from RTTI/reflection (`CEntity`), name inferred. |
| 0x38 | `f32` | `last_update_time` | The constructor and the base update 0x71010c4234 (which derived updates call) copy the game time (`UnkGameManager::field_0x2444`, an `f32`) into it. Name inferred. |
| 0x3c | `bool` | `draw_debug` | The constructor clears it; 0x71010c4250 reads and writes it as `"b"` under the key at +0xe88 of the string-id table 0x7100031894, which is `"DrawDebug"`. Name from that string. |

0x3d..0x40 stays undeclared: a derived class's first member starts at 0x3d (the existing data-size rule), so the
class needs no trailing pad. Sizes and offsets are pinned by the header's static_asserts.

### Census (`tools/refl_families.py --census`)

| | origin/main | this branch |
|---|---|---|
| `reflection-declared` | 4,172 | 4,172 |
| first blocker `CComponent: pad_0x30` | 95 | gone |
| first blocker `CActorComponent: pad_0x10` | (behind it) | 194 |

As expected, this frees nothing alone: the functions that stopped at `CComponent: pad_0x30` now stop one class
up, at `CActorComponent: pad_0x10` (194 functions, 38,204 bytes, first blocker). That is the next blocker on
this chain. No sampled read was run.

Interplay with #840 (base trailing-gap rule): independent changes to the same two files (one row block and
one `SPELLINGS` entry each); whichever merges second needs `origin/main` merged and `gen_classes`
rerun (`gen_classes.py --check` in CI catches it).

### Verified

`verify.py --regen gen_classes,gen_reflection` PASS on origin/main at 9ccd6ae42 (0 regressions, no
`REGRESSION`/`DUPLICATE`/`RELOC`/`UNCHECKED` line, `check.py --update` O unchanged). After merging origin/main at
a670bc5da: `check.py --update` O 96,238, 0 regressions, unchecked relocations at the ceiling (hand-written 12,499,
generated 46,066), `data/functions/` unchanged, `gen_classes.py --check` clean. `lost_matches.py` 0, `decl_check.py --strict`, `struct_check.py` no growth,
`fakematch.py` 0, `policy_check.py`, `rename.py --check`, `rename_global.py --check`, `gen_commands.py --check`
clean; `test_gen_classes` OK.

**CFilter and CEvaluator names; no base trailing pad where alignment already places every derived member (#840, 2026-12-01).**

Two members that the reflection data does not describe, and a `tools/gen_classes.py` rule that stops padding a
base class's trailing gap when the compiler already leaves it. Only `data/class_members.csv`,
`tools/gen_classes.py`, its test and the headers it writes in `include/reflected/` change; `gen_reflection`
regenerates `src/reflection/` unchanged (the reflection sources use `sizeof` and `offsetof`).

### Members (`data/class_members.csv`)

| Class | Offset | Type | Name | Source |
|---|---|---|---|---|
| `querysystem::CFilter` | 0x8 | `base::global::CStrId` | `name` | strings: the base constructor `CFilter_Construct` (0x71002bedc8) sets `"XXXX"`; each derived constructor replaces it (`"MAX_DIST"` in 0x71002c2fec, `"LINE_OF_FIRE"` in 0x7100477f58, `"FRUSTUM"`, `"SAME_SIDE"`, ...). Name inferred. |
| `querysystem::CEvaluator` | 0x8 | `base::global::CStrId` | `name` | strings: the constructor 0x71002b7fb0 sets `"XXXX"`; derived constructors set `"DIST"` (0x71002bbb30), `"CURR"` (0x71002bac20), `"DTGT"` (0x71002bcbbc), `"HEGT"` (0x7100475f38). Name inferred. |

`gen_fields.py` gives CFilter only `bNegate` at 0x10 (size 0x18) and CEvaluator `fWeight` 0x10, `sFunction`
0x18 (size 0x20), so 0x8..0x10 is free in both. The matched constructors write the member through the
placeholder `UnkStrId` (the engine's `CStrId` with a different destructor; it stays a placeholder by the
2026-12-01 decision). The header spells the engine's type, as CEvaluator's reflected `sFunction` is.

### The padding rule (`gen_classes.children_aligned_after`)

A base class whose members end at `at` before its size used to get `u8 pad_<at>[size - at]`, so that a derived
class (which may reuse a non-POD base's tail padding under the Itanium ABI) starts its members at the base's
size. The pad is now left out when **all** of these hold:

1. `align_up(at, alignof(class)) == sizeof(class)` (the compiler's own size is the reflected size), and
2. the class has derived classes, and for every one of them:
   - with members: its first member's type is spelled by `gen_classes` and that member's reflected offset is
     `align_up(at, alignof(member))` (the compiler puts it there without the pad);
   - without members: its reflected size equals the base's (it adds nothing), and its own derived classes
     pass the same test.

A memberless derived class larger than its base keeps the base's pad: it declares its own padding array at
the base's size, and a byte array would start at `at` instead. The parked version of this rule missed that
case and also removed the pads of `CSonarTargetComponent` (derived classes of 0x48 and 0x70 bytes) and
`behaviortree::CEmmyStateAction` (0xb8, 0x160, 0x12b50): their sizes still came out, but the derived
classes' padding arrays moved; this branch fixes it and the test covers it.

Checked against the classes it touches (derived first member, reflected offset vs. where the compiler puts it):
- `querysystem::CFilter` (ends 0x11, size 0x18): eight derived filters start at 0x14 with a float or a
  `CVector3D` (align 4); four memberless ones are 0x18. Fires.
- `CCharClassUsableComponent` (ends 0x1b4, size 0x1b8): six derived classes start at 0x1b8 with a `CStrId`
  or `CRntString` (align 8). Fires.
- `CCameraFX_Shake` (ends 0x55, size 0x58): five derived classes start at 0x58 (float or `CStrId`). Fires.
- `CCharClassCharacterMovement` (ends 0x69, size 0x70): `CCharClassEnemyMovement` float at 0x6c,
  `CCharClassPlayerMovement` `CStrId` at 0x70. Fires.
- `behaviortree::CWaitAction` (ends 0x53, size 0x58): `CWaitRandomAction` float at 0x54. Fires.
- `CSonarTargetComponent`, `behaviortree::CEmmyStateAction`: memberless derived classes larger than the base.
  Does not fire (pad kept).
- A derived `bool` at the base's size would be placed at `at` without the pad: does not fire (test).

15 trailing pads go: `CCameraFX_Shake`, `CCharClassCharacterMovement`,
`CCharClassHangableGrappleSurfaceComponent`, `CCharClassMagnetSlidingBlockComponent`,
`CCharClassMovablePlatformComponent`, `CCharClassSoundBaseEvent`, `CCharClassUsableComponent`,
`CElectricReactionComponent`, `ICharClassFXDeleteEvent`, `ICharClassFXSetActiveEvent`,
`ICharClassFXSetEnabledEvent`, `ICharClassPlayAudioPresetEvent`, `behaviortree::CSetEndAnimAction`,
`behaviortree::CWaitAction`, `querysystem::CFilter` (plus CFilter's and CEvaluator's `pad_0x8`, now `name`).

### Census (`tools/refl_families.py --census`)

| | origin/main | this branch |
|---|---|---|
| `reflection-declared` | 4,172 (420,184 B) | 4,368 (438,900 B) |
| `reflection-open` | 6,081 | 5,885 |
| first blocker `CFilter: pad_0x8` | 112 | gone |
| first blocker `CCharClassUsableComponent: pad_0x1b4` | 95 | gone |

The functions that stopped at those two now either have no placeholder in reach (196) or stop at the next one
(`CCharClassComponent: UnkCharClassEntry_ovb0127` 523 -> 629, `CComponent: pad_0x30` 95 -> 159,
`CBehavior: field_0x10` 551 -> 589). No sampled read was run.

### Verified

On a merge of origin/main at 9ccd6ae42: `verify.py --regen gen_classes,gen_reflection` PASS (0 regressions; no
`REGRESSION`, `DUPLICATE`, `RELOC` or `UNCHECKED` line; the regeneration leaves `src/reflection/` and
`data/functions/` as they are). `lost_matches.py` 0, `decl_check.py --strict` and `struct_check.py` no growth,
`fakematch.py` 0 hits, `policy_check.py`, `rename.py --check`, `rename_global.py --check`, `gen_commands.py
--check`, `gen_classes.py --check` clean; tool tests 1,859 OK.

**Compare vtable references against addresses derived by agreement (V1, part 3) (#841, 2026-12-01).**

Part 3 of review finding V1 (2026-12-01). References to a class's vtable by name (`vtable for X`) are now compared
with the original when the original agrees with itself about where that table is. A reference that names the
wrong class's table now fails as a `RELOC` mismatch.

**Counts** (`check.py --version 2.1.0`): unchecked 58,565 → 40,872 (unresolved 58,394 → 40,701); checked 546,332 →
564,029. No `RELOC` line, no status change, no `data/functions/` change. `data/reloc_ceiling.csv` falls
(generated 46,066 → 28,389, hand-written 12,499 → 12,483) and no row rises.

**The rule** (`tools/dread/vtable_addresses.py`; `tools/gen_vtable_addresses.py --write` derives the data, rerunnable
after `check.py`). For every reference to `vtable for X` in a matching function, read the address the original's own
instructions encode at that position. X is recorded in `data/vtable_addresses.csv` (class, address, functions,
files, references, slots, what the table was checked against; addresses and counts only) only when all of these
hold:

- every reference agrees;
- the references come from at least 3 distinct source files;
- no other class name's references reach that address;
- the address looks like a virtual table: a zero offset-to-top word, a type-info word, then function slots
  (pointers to function starts in main, or an import such as `__cxa_pure_virtual`);
- it agrees with `data/class_methods.csv` wherever that records X's table or a slot function.

The tool never takes a majority. A class that fails is listed with the reason: `disagree`, `shared`, `few` or
`table`.

**Recorded (7 classes, 17,707 references):**

| class | references | functions | files |
|---|---:|---:|---:|
| `base::reflection::CType` | 9,108 | 4,580 | 2,121 |
| `base::reflection::CClass` | 5,860 | 2,930 | 2,110 |
| `base::reflection::CPointerType` | 2,307 | 1,160 | 64 |
| `base::reflection::CCollectionType` | 410 | 205 | 13 |
| `CCooldownXBossFireBallDef` | 14 | 6 | 4 |
| `CHydrogigaAttack` | 5 | 5 | 3 |
| `unk_flag_list::UnkFlagList` | 3 | 3 | 3 |

`CCooldownXBossFireBallDef` is also checked against its `data/class_methods.csv` table. The others are checked by
shape only.

**Left out (105 classes, 860 references):**

- No `disagree` or `table` case.
- 76 classes (645 references) are `few`. Most are referenced from one or two files. `CEnumType` has 476
  references in 238 functions but only 2 generated files. `CFlagsetType` has 16 references in 1 file.
- 29 classes (215 references) are `shared`: 8 tables, each reached by several class names. Examples:
  `CAttack` and `unk_any_props::UnkRecordBase`; `UnkAttackListener` and `unk_any_props::UnkPropRef`;
  `UnkCallbackBase` and seven other placeholder bases. These are naming findings: two names for one class, or
  one class named where its base's table is used. They stay unchecked until the names are reconciled.

**What the rule assumes.** Agreement shows that the tree uses one name for one table, and that no two names share
it; this is close to what `name_check.py --strict` already enforces between references. What it adds is that
the result is compared inside `check.py` and `trymatch.py`, and that the table has the right shape. It cannot
catch a name that is wrong the same way everywhere: if one generator called CClass's table "CType" at every site
and nothing else named CClass, the record would be wrong and consistent. The shared-address test, the file
minimum and the class_methods cross-check narrow this but do not rule it out.

**Also:**

- The diff cache now includes the resolver's tables (`runtime_symbols.py`, `vtable_addresses.py` and its CSV,
  `data/global_names.csv`). Before, a change to them did not trigger a re-diff.
- `data/vtable_addresses.csv` is added to `DECOMP_PATHS`.
- `name_check.py` now compares a static of an inline function with external linkage across files, since it
  is one object in the program. Statics of `static` functions and anonymous namespaces stay per file. It finds
  one case, `StaticZero_b152()`, defined in two files with different statics. It reports it as
  `INLINE-STATIC` and does not fail `--strict` yet; nothing is renamed here.

**Tests** (`tools/tests/test_vtable_addresses.py`, no game data):
- agreement recorded;
- one dissenting reference rejects the class;
- too few files;
- two classes on one table;
- table problems and `class_methods` disagreement;
- a recorded class compared right, and named wrong (must mismatch);
- an unrecorded class stays unchecked;
- file-local versus inline statics.

Checks run locally: the tool tests, `check.py --version 2.1.0 --update` (no REGRESSION, DUPLICATE, RELOC or
UNCHECKED line), `name_check.py --strict`, and everything `policy.yml` runs.

**Close the review's holes in the tier-2 proof and test; re-judge under rules 4 (#838, 2026-12-01).**

An independent adversarial review of #830 broke both halves of the new tier-2 machinery: the renaming PROOF (`tools/dread/renaming.py`) and the hardened TEST (`tools/equiv_test.py` + `tools/pcode_emu.py`). This closes every hole it confirmed, raises `RULES` to 4, and re-judges every `pass` and `behaves` row with `--rejudge` (nothing without a verdict was judged; no promotion is possible). Losing a verdict counted as a correct result.

### The proof (`tools/dread/renaming.py`)

| # | Hole | Fix | Test (`tools/tests/test_renaming.py`) |
|---|---|---|---|
| 1 | `svc` was a trap: nothing after it was walked | `svc`/`hvc`/`smc` anywhere: no proof (what a system call reads and writes is not known); `brk`/`udf`/`hlt` stay traps | `ReviewOf830.test_a_system_call_is_no_proof` |
| 2 | Vector `orr`/`bic` with an immediate read their destination; capstone says write-only | read-modify-write when the destination is a vector register and an immediate is present (`READS_DEST_IMM`); the review's scan of about 110 instruction forms is now a table test | `test_vector_orr_and_bic_with_an_immediate_read_their_destination`, `OperandRoles` (the `ROLES` table) |
| 3 | A frame slot holding a different callee-saved register in each version, whose address escapes (`mov x0, sp`, `add x0, sp, #16` passed to a call) | no proof while a frame address escapes (sp, or x29 once it is not the caller's, copied or added into another register, or stored as a value) and a differing save slot exists, on any path (the flag joins with OR) | `test_a_frame_address_escapes_while_a_save_differs`; controls `test_the_frame_pointer_set_up_is_no_escape` |
| 4 | Argument and result registers came from our IR only: a dropped parameter or a `void` result went unchecked | `equiv_test.abi_registers`: the proof gets the union of the IR's registers and the original's own (`abi_facts`: argument registers read; x0/s0, and x1 or s1-s3 by `result_shape`, whenever `ret_used` is not False). The test side: an IR `void` result (not through x8) whose original's callers read a result (`ret_used` True) is `inconclusive` | `test_argument_and_result_registers_of_the_original`, `test_abi_registers` |
| 5 | A tail call never checked x30; `ldp x29, x30` was sized 16 bytes a slot | x30 must be the same at a tail call; `fp`/`lr`/`sp`/`xzr` sized 8 | `test_a_tail_call_checks_the_link_register`; the escape test above no longer fails on the spurious size |

The pointer-to-differing-slot fix is the conservative one: it does not try to prove the slot unreachable.

### The test (`tools/equiv_test.py`, `tools/pcode_emu.py`)

| # | Hole | Fix |
|---|---|---|
| B1 | store to p+16 moved across a load from q passed (offsets 0, +-8 only) | `alias_offsets`: q = p + ds - da for every store displacement ds and access displacement da of the function's own memory operands (each half of a pair), both ways; exactly aligned the two overlap whatever their sizes |
| B2 | 32-bit store to p+4 moved across a 32-bit load from q | the same (d = 4) |
| B3 | store through `this->a` moved across a load through `this->b` | `mm` shapes: pointer words read from memory made equal (and offset) to each other, as well as `rr` (argument with argument) and `rm` (argument with word) |
| B7 | a local passed to one call, read before or after a second call | under CLOBBER, every later call also rewrites every stack object whose address escaped (passed to a call, or stored outside the stack), keyed by where it escaped, not by its frame offset (`Machine.clobber_escaped`) |
| suspicion 1 | `coverage_verdict` required no alias round; pointers outside the arena gave no variants, silently | a tested pass of a function with two or more pointers and a way for them to alias needs every shape tried (at most `ALIAS_LIMIT` = 512, else `inconclusive`) and at least one alias input compared; `pointer_like` also takes image addresses (globals) |
| suspicion 2 | the calibration reimplemented the rounds, more generously | `tools/tests/test_equiv_calibration.py` runs each mutant through `hardened_rounds` on an oracle stand-in with the oracle's 6 seeds and production's limits, and judges by `coverage_verdict`; B1, B2, B3, B7 are mutants there and must `fail`; two harmless reorderings and every original against itself must `pass` |
| suspicion 3 | swapped `fadd`/`fmul` operands can change the NaN payload | settled, not fixed: the emulator computes floats as the host does and draws inputs from random words, so two NaNs with different payloads meet in one operation about once in 65536; such a swap is not told apart. LLVM treats `fadd`/`fmul` as commutative and leaves the payload unspecified, as C does, so the original compiler makes such swaps itself. Written into the docstring's assumptions. |

Shapes are chosen per pair only when a base run stored within `OBJECT_REACH` of one pointer and accessed within it of the other, and each abstract shape (pair, offset) is tried once, spread over the `ALIAS_BASES` inputs (which now prefer runs that ended without a fault). Without that pruning the calibration's own B3 had 102 shapes from 8 made-up pointer arguments; with it, 6. Seven real functions still had 101 to 430 shapes under a limit of 96; with 512 all seven were judged in full (2 min 20 s for the seven), so the limit is 512.

### `asmdiff.classify`

`registers` now means the same instructions in the same order, operand for operand, differing only in which register of the same class and width is named (x18, x29, x30 and sp are never renamed), with every branch inside the function going to the same place. A width change is `operations` (or `conditions` for a compare), another branch target `control flow`; neither is tier 2. A branch to itself is our object's unfilled tail call and stays blank. Of the 248 judged functions, 13 change kind: 9 leave tier 2 (`registers` to `control` 4, to `conditions` 2; `order` to `operations` 3) and 4 go from `registers` to `order`. Two swapped independent `mov`s still read as `registers` (0x71010f2918): textually a renaming, the proof refuses it and the test judges it.

### Verdicts, before (RULES 3) and after (RULES 4), of the 248 `pass`/`behaves` rows

| | before | after |
|---|---|---|
| proved (tier 2) | 21 | 21 |
| tested (tier 2) | 137 | 97 |
| behaves (functional, tier 3) | 90 | 80 |
| inconclusive | 0 | 50 |
| fail | 0 | 0 |

Transitions: proved to proved 21; tested to tested 97, to behaves 8, to inconclusive 32; behaves to behaves 72, to inconclusive 18. Of the 50 inconclusive, 48 are "the IR declares no result, but the original's callers read one" (`ret_used` True and our declaration `void`, not through x8): some of those are certainly real (callers of 0x7100ed6448 store through the x0 it returns); some may be `ret_used`'s over-approximation (a void caller of unknown result use counts x0 as live at its return), which a sharper `ret_used` could win back. 2 are a passing mutant.

### Functions that lost a verdict, and where they went

- tested `pass` to `behaves` (their kind is no longer tier 2): marked `NON_MATCHING(functional)` with their current `behaves` verdict, in `src/`: 0x7100017948, 0x710006981c, 0x7100086ec8, 0x7100253834, 0x7100550e18, 0x7100643f30, 0x710122f380, 0x710122f3f0.
- tested `pass` to `inconclusive`: stay `NON_MATCHING(minor)` in `src/`, tier 3 (32).
- `behaves` to `inconclusive`: their functional marks have no verdict, so they went to `drafts/` (`drafts.py add --remove`, from `v2b-rejudge`, the reason in the INDEX row): 0x710007839c, 0x71000791a8, 0x7100195680, 0x71001c12a8, 0x710020db44, 0x71004869b4, 0x710064e694, 0x71006fdba4, 0x7100736b6c, 0x71007477f8, 0x710080c5d4, 0x71009ca9fc, 0x7100d431f0, 0x7100eb7358, 0x7100fa6954, 0x710115f7bc, 0x710119aee8 (declared void where the original's callers read a result), 0x7100aa5800 (a loosened comparison passes too).
- `pass` to `fail`: none.

### What the proof still assumes

- capstone's operand roles, with the corrections listed in the module docstring (the `ROLES` table covers about 110 forms; an instruction outside it is trusted);
- callees follow AAPCS64 and read only argument registers, sp and memory; they do not walk the frame-pointer chain into this frame and read above their sp only the stack arguments the caller set (a differing save slot reached that way is not seen);
- `abi_facts`' argument registers per callee, and the original's own argument registers and `ret_used`, are right (a callee whose facts under-report the registers it reads lets a difference there through);
- the original reads no unset register as an argument or result; `brk`/`udf`/`hlt` do not return.

### What the test still assumes

- a callee changes only memory outside the stack, its own arguments' stack objects and stack objects whose address escaped before it (not save slots, not a local whose address never left a register);
- a callee's writes are the same in both runs whatever order the two versions' reads came in;
- two pointers alias only as the rounds make them: at an offset the function's own displacements give (an access through an index register adds none), between pointers whose objects the first `ALIAS_BASES` inputs touched within `OBJECT_REACH` (-0x100 to +0x1000 bytes, one side written), at most `ALIAS_LIMIT` shapes; never a pointer with a global the function reaches by its address directly;
- an IR `void` result is compared only through x8 or not at all when `ret_used` is not True (no known caller: a virtual function);
- float NaN payloads as above;
- every input is one the inputs found: a difference on a path they reach but on values they never take is missed.

### Checks

`python -m unittest discover -s tools/tests -t .` passes; the new tests fail on #830's code (run against a copy of its `tools/`): the system-call, `orr`/`bic`, escaping-frame-address and argument/result proof tests, the role table on `orr`/`bic`, the classify test, the alias and coverage tests, and B1, B2, B3, B7 in the calibration (the tail-call test passes there too: #830 refused that pair for touching the differing slot). `fakematch --base` lists only forms already in the files whose marks changed. `check.py --version 2.1.0 --update` passes; its `data/functions/` rows are committed.

**Lean kit: count each request once, price runs in dollars, stop per wave, start workers smaller (#834, 2026-12-01).**

The first week of the token-cost plan the owner attached to #822: its parts A, B's per-wave stop line and C2.
The work was split with the coordinating session, which keeps `docs/reviews/2026-12-01/followups.md` and
`CLAUDE.md`. Tools and the kit only: no source, data or workflow changes, and no batch was run.

**A correction to earlier figures: `usage.py` counted about 1.8 times the real usage.** Claude Code writes one
transcript line per content block (thinking, text, each tool call), and every line repeats its request's
usage: 1.75 to 2.04 lines a request across the batch runs. `usage.py` summed lines, so cache reads, cache
writes and output were all about 1.8 times too high. In the 90-worker Sonnet run of 2026-11-12, a worker made
a median 13 requests, not 24, and read about 1.33 million cached tokens, not 2.48 million. Journal figures
taken from `usage.py` carry the same error, among them the review's "2.2 million cache reads a worker", "some
twenty re-reads" and "two counts 25 times apart" (about 14 times). The "tokens per match" of most batch reports
is a third measure, and the double count does not affect it: the sum of the workers' final contexts as the
Agent tool reports them. That figure measures context, not cost.

**Where the money goes.** These figures come from the worker transcripts still on disk: 1,164 workers on ten
days from 2026-11-10 to 11-29. Each request is counted once and priced in API-equivalent dollars, with
matches read from each worker's final report.

| Run | Functions a worker | Workers | Matches | Median start | Median last context | $ | Start's share | $ a match | $ per matched KB | Final-context tokens a match |
|---|---|---|---|---|---|---|---|---|---|---|
| 11-10, old kit, Fable and Opus | 1 | 97 | 18 | 86,883 | 107,084 | 85.29 | 59% | 4.74 | 8.96 | 588,237 |
| 11-11, old kit, Fable | 1 | 7 | 4 | 54,842 | 146,256 | 45.75 | 11% | 11.44 | 15.89 | 309,908 |
| 11-12, old kit, Sonnet | 1 | 90 | 23 | 80,026 | 115,866 | 33.77 | 81% | 1.47 | 5.01 | 458,090 |
| 11-14, lean, Sonnet | 1 | 19 | 7 | 63,816 | 98,814 | 7.35 | 64% | 1.05 | 2.84 | 265,413 |
| 11-15, lean, Opus and Sonnet | 4 | 114 | 113 | 69,194 | 136,082 | 121.91 | 40% | 1.08 | 3.86 | 144,609 |
| 11-16, lean, Opus | 5 | 314 | 457 | 69,899 | 196,164 | 984.02 | 31% | 2.15 | 3.04 | 135,317 |
| 11-17, lean, Opus | 4 | 445 | 448 | 70,556 | 208,050 | 1,562.08 | 29% | 3.49 | 4.43 | 213,508 |
| 11-18, lean, Opus | 6 | 69 | 128 | 70,433 | 253,632 | 330.96 | 27% | 2.59 | 4.91 | 139,553 |
| 11-19, lean, Opus | 5 | 8 | 10 | 70,441 | 288,320 | 45.72 | 24% | 4.57 | 5.07 | 231,948 |

- **The start.** A worker's start is its context at its first request, before it has read anything: about
  70,000 tokens in every lean run. `CLAUDE.md` is about 5,000 tokens of that. The rest is the system prompt
  and the tools a general-purpose subagent inherits, including every connector and plugin on the account.
- **How much of the cost the start is depends on the shape of the job.** With one function a worker (Sonnet),
  the start was 64 to 81% of the dollars. With four to six functions a worker (mostly Opus, $3,045 of the
  $3,289 on record), it was 24 to 40%. There, contexts grew to a median 136,000 to 288,000 tokens, mostly with
  what workers read through the shell (`cat`, `sed`, `Get-Content`: about 42 million characters over 759
  workers on 11-16 and 11-17), the sources they wrote and their grades. Cache reads were 39 to 48% of the
  dollars, output 27 to 32%, cache writes 22 to 34%.
- **Waste.** Jobs in which nothing matched took 20 to 44% of a lean run's dollars.
- **What follows.** Trimming `CLAUDE.md` (the plan's C3) barely changes a worker's cost. Dropping the inherited
  tools (C2) cuts the start. That saves most on one-function workers, and about 10 to 17% on the
  multi-function runs if the start falls to about 40,000 tokens. Once the start is small, fewer functions a worker should pay,
  because the context each function adds is then the larger cost; the plan's D sets that number from the meter.

**Changes**

- `tools/batch/lean/usage.py` (rewritten):
  - counts each request once (by message id);
  - takes a job's functions from the first user message that names any, so a brief passed as a file and printed
    by the worker is tied too;
  - reports, by model, jobs, requests, the median start and last context, and the four meters;
  - prices the run in API-equivalent dollars, by part and by the share spent on starts, with the 5-minute and
    1-hour cache writes priced apart;
  - reports dollars per matched function and per matched KB, and the share spent on jobs that matched nothing;
  - has a `--json` option.

  It reads the transcripts written since the run was prepared and ties them to the queue. The old rule took
  the newest `subagents` folder, which is wrong whenever another session ran subagents later. Workers run on
  the subscription, so the dollars only compare runs: they are no bill and never go in
  `build/name_batch/ledger.csv`.
- `tools/batch/lean/coord.py wave` checks the stop line before every wave, once 20 functions have an attempt.
  When the run's dollars per matched KB exceed the line, it prints a `STOP LINE` line, hands out nothing and
  exits 3. `--past-stop-line` (the owner's call) goes on. Without tied transcripts it warns and goes on.
  - The default line is $5.00 per matched KB. The 250,000 final-context tokens a match the briefs used is about
    $2.70 per KB for Sonnet workers and $5.20 to $5.60 for Opus ones. $5.00 makes the same call as the token
    line on seven of the nine runs above with matches; the other two sat within 6% of a line.
  - `prepare.py --stop-usd-per-kb` and `--stop-after` set it. `prepare.py` also records `started` in
    `config.json`, and `--model` now accepts only `sonnet` or `opus` (owner, 2026-12-01: workers are Sonnet or
    Opus, not Fable).
- `.claude/agents/lean-worker.md`, a new agent definition, and `COORDINATOR.md` step 4 starts workers as
  `lean-worker` instead of general-purpose.
  - Tools: Bash, Read, Edit and Write, Grep, Glob. No connectors, no `CLAUDE.md` (`omitClaudeMd`). The body and
    `worker.md`'s condensed conventions carry the rules a worker needs.
  - `model: sonnet`, the cheaper of the two permitted models. The coordinator passes each job's model, which
    overrides it, so the Opus tiers stay Opus. The model is never inherited.
  - `maxTurns: 200` guards against a runaway: of 969 lean workers on record, the 99th percentile made 96
    requests and none more than 136.
  - Effort is left as it was, so that the first batch measures the start alone; the effort sweep (plan G)
    comes later.
  - Agent definitions load when a session starts. A coordinator session older than this file must be restarted
    before it can use `lean-worker`.
- `COORDINATOR.md`:
  - step 4: the stop line;
  - step 12: merge only when `mergeStateStatus` is `CLEAN`, with `--match-head-commit` (`docs/maintaining.md`,
    "Bypass");
  - step 13: report dollars per matched KB, the median start, and the share spent where nothing matched.
- `tools/batch/README.md`: the corrected count, the figures above and the batch shape.
- `tools/name_batch.py`: Sonnet 5.5's prices beside Opus 5.5's and Fable 5.2's (input 2, output 10, cache reads
  0.10, writes 2.50 and 4.00). A model it does not know is still billed at the dearest rates.
- `tools/batch/lean/worker.md`: one attempt is one message (the Write or Edit call, then `try.py`), and no
  file writes through the shell; see "Writing files" below. Since #830 split the registers kind, `try.py`'s
  KIND line can say `order` (the same instructions in another order) as well as `registers` (other registers
  only). The brief now reports either as its own outcome, which `coord.py` has accepted since #830; before, an
  order-only result would have been reported as `differs`. `COORDINATOR.md` says the same.
- `tools/tests/test_batch_lean.py`: the new behaviour, tested on made-up transcripts:
  - each request counted once;
  - a brief read from its printout;
  - prices, including the 1-hour cache write;
  - dollars per matched KB and the waste share;
  - only jobs in the queue are counted;
  - the stop line: no check before enough functions have finished, stop over the line, go on under it, stop when
    nothing matched, warn and go on when no transcripts are tied;
  - the agent definition's fields, that the coordinator uses it, and the one-message rule in `worker.md`.

**Writing files: the rule is kept, and an attempt costs one request (owner, 2026-12-01).** The rule since
2026-11-23 is that workers edit tracked files with Edit and Write, because shell writes raised permission
prompts. In the lean runs of 11-15 to 11-19, most writes went through the shell anyway. On 11-17: 3,969 shell
commands wrote a file and graded it in the same command, 1,470 more wrote one, and there were 1,434 Edit or
Write calls. A write in one message and a grade in the next would cost a request more an attempt. `worker.md`
now says an attempt is one message: the Write or Edit call and the `try.py` command go together, in that order,
and Claude Code runs both before the next request. It also says never to write files through the shell. The
next batch checks the result by counting requests per graded attempt.

**Not yet measured:** the start under `lean-worker`. A tool-limited agent in this session started at 46,000
tokens, so the floor may be well above what `CLAUDE.md` alone accounts for. The next batch records it with
`usage.py`, and its report states the median start before and after. #832 (merged 2026-12-01) also turns off
the account's claude.ai connectors and three unused plugins for every session in the project. A batch after
both PRs therefore measures the two changes together. Telling them apart needs a general-purpose agent started
beside a wave, with its first request read from its transcript; the README says so.

**Merging with #830:** #830 changes two lines of `coord.py` to accept the new difference kind `order`. Nothing
here depends on the kind string: the stop line and `usage.py` read only the queue status `matched`. Whichever
of the two merges second takes `main` and keeps both changes.

**Compare __cxa_atexit, __dso_handle and members named by a free function (V1, part 2) (#837, 2026-12-01).**

Part 2 of review finding V1 (2026-12-01): relocations `check.py` counted as unchecked are now resolved where the
original's target can be established without our sources, so they are compared like any other callee or global.
A wrong target fails as a `RELOC` mismatch.

**Counts** (`check.py --version 2.1.0`):

| | before (#829) | after |
|---|---:|---:|
| checked | 533,651 | 546,332 |
| unchecked | 71,246 | 58,565 |
| of which unresolved | 71,075 | 58,394 |

All 12,681 newly compared relocations match the original: no `RELOC` line, no function changed status, and
`data/functions/` is unchanged. `data/reloc_ceiling.csv` falls with them (no row rises).

**What now resolves** (check.py's resolver, after the existing rules; asmdiff.py is unchanged):

- `__cxa_atexit` and `__dso_handle` (12,671 references): Clang names them in every static initialiser that
  registers a destructor. main defines both and exports neither, so no import name stands for them. The addresses
  come from the binary, recorded with the evidence in `tools/dread/runtime_symbols.py`:
  - `__dso_handle` is the first word of main's `.data`, which has a RELATIVE relocation pointing to itself
    (crtbegin's self-pointer).
  - `__cxa_atexit` is the startup-code function at `0x7100000250`. It rejects a null DSO handle and otherwise
    stores its three arguments in the next 24-byte entry of a table it claims with an atomic increment.
- A qualified name whose last component is, alone, a name unique in `data/functions/` (10 references). An example
  is `UnkMenuStateMachine::CIngameMenu_EnterIconsHudState`, a function `data/names.csv` names at global scope that
  the source declares as a member. These are the references the review saw go unchecked after a rename. Only a
  plain identifier counts; operators, destructors and scoped tails never do.

**What stays unchecked, and why** (58,394 unresolved):

- Function-local statics and their guard variables (about 34,200): they live in `.bss` with no symbol, so their
  address can only be read from the very reference being checked. A static that carries an asm label
  (`asm("g_unk_<addr>")`) already resolves; its guard does not. One case for review:
  `StaticZero_b152()` is an inline function defined in two files with different statics. The guard is at
  0x71726aec18 in one and 0x71726b5358 in the other, so the two are different functions in the original sharing
  one mangled name (`name_check` compares local symbols per file, so it does not see this).
- Vtables by class name (about 18,550): the game is built without RTTI. `build/recon/2.1.0/main_rtti.json` covers
  82 classes, none of the 107 referenced here. The tree emits only 8 vtables of its own, none of these. Naming
  each class's table from its slot functions' names was tried and is wrong (it picks reflection tables). Each
  class would need its address recorded from a source, as `data/class_methods.csv` does for reflected classes.
  The six reflection type classes (`CType`, `CClass`, `CPointerType`, `CEnumType`, `CCollectionType`,
  `CFlagsetType`) carry 18,177 of them.
- Destructors referred to through the GOT (about 4,950): a destructor's complete and base variants demangle to
  the same name, so the name alone does not decide the address. Each needs its declaration's `// fn_<addr>`.
- The other 24 last-component candidates are `UnkMapIter<...>::Advance`, whose only same-named function is an
  import's member, so they stay unresolved.

**The ratchet's message** now ends with the exact command for each function that rose. A matching worker
whose new function has an unchecked relocation reads, for example:

    UNCHECKED  0x7100001000  fn_7100001000  unresolved 1 > ceiling 0: call MadeUpFn
    ...
      python tools/check.py --version 2.1.0 --update --raise-reloc-ceiling 0x7100001000

To allow one function's unchecked relocation (only for a target that cannot carry an address, with the reason
in the pull request), run `python tools/check.py --version 2.1.0 --update --raise-reloc-ceiling <address>` and
commit `data/reloc_ceiling.csv`.

**Tests** (no game data, hand-assembled instructions): `tools/tests/test_reloc_resolve.py`. Each rule resolves the
original's target and passes, and resolves a wrong target and fails as a mismatch: a call to `__cxa_atexit`, an
adrp+add of `__dso_handle`, and a call to a member named by its last component. Ambiguous, missing, operator and
scoped-tail names stay unresolved. `test_reloc_ceiling.py` checks the printed command.

Checks run locally: the tool tests, `check.py --version 2.1.0 --update` (no REGRESSION, DUPLICATE, RELOC or
UNCHECKED line), `name_check.py --strict`, and everything `policy.yml` runs.

**drafts.py build-check: report the drafts a pull request breaks; carry drafts with rewrites (#836, 2026-12-01).**

Step B3 of the development-speed plan: stop `drafts/` rotting. Tool and CI work only; no draft is repaired and nothing under `src/` changes (one generated header under `include/` gains 17 lines).

**`python tools/drafts.py build-check [--base REF]`** compiles every draft with the project compiler (Clang 9.0.1) and the flags drafts are graded with (`tools/buildcfg.py`), syntax only (`-fsyntax-only`), in parallel, and lists the drafts that do not build with each one's first error (paths made relative to the tree). No dump and no grading, so it runs on hosted runners and forks. With `--base REF` it also compiles at REF: the parts of REF a draft can reach (`drafts/`, `include/`, `lib/`, `src/**/*.h`) come from `git archive` into `build/drafts-check/base-<commit>/`; the submodules and the compiler are this tree's, so the two sides differ only in the repository's text. Only drafts that fail here or read a file the branch changes (clang's dependency list, `-MD`) are compiled at the base; the others compile the same text on both sides (`--full-base` compiles all; on the demonstration below both give the same result). It reports the drafts that build at the base and not here ("this branch breaks N drafts"), the ones it repairs, the ones failing on both sides and new drafts that do not build. `--json` and `--summary FILE` (Markdown, appended) for CI. Always exits 0 unless the tool itself fails.

- `-fsyntax-only` against a full `-c` compile of all 2,344 drafts: the same 84 fail, no other difference.
- Today's tree: **2,260 of 2,344 drafts build, 84 do not**, in about 30 s with 16 jobs locally (full compile: 32 s). Expected was about 44: #828 regraded only the rows marked `build fails`; 42 of those still fail, and another 42 fail whose rows still show a grade from before they broke (they failed before #828 too: they are in "fails on both sides" against the commit before it).
- Against the commit before #828 (4c3da5404): `drafts: this branch breaks 0 drafts and repairs 216 against 4c3da5404 (4c3da5404); 84 do not build on either side, 0 new drafts do not build; 2260 of 2344 build here` (216 = #828's 212 rows less overlap, plus the 7 getters below).
- A breaking change, staged locally by putting back main's `UnkClassGetters.h`: `drafts: this branch breaks 7 drafts and repairs 0 against HEAD`, each listed with "use of undeclared identifier 'fn_<addr>'".

**The hosted `compile` job reports it.** A new step after "No unset reads" fetches the base commit (`git fetch --depth=1 origin <base sha>`) and runs `build-check --base <base sha> --jobs 4 --summary $GITHUB_STEP_SUMMARY`: the summary leads with "This pull request breaks N drafts", lists them with their first error, then new drafts that do not build, and folds the repaired and the still-failing ones. On a push to main it reports the plain count. It is a report, not a gate; the job's other steps, conditions and the docs-only filter are unchanged; `check-local.yml` is untouched. The compiler is the project's own on both sides, the one the job already fetches.

**The rewrites carry drafts.**

- `tools/gen_class_getters.py` counts calls in `drafts/` as callers, so a getter a draft still calls stays in `UnkClassGetters.h` (the cause of 100 of #828's 254). Regenerated with the generator: 17 getters come back (declarations only), which repairs 7 drafts; the other 10 are named by drafts that fail for another reason.
- `tools/hub_migrate.py` (single, `--header-redeclared` and `--plan`): before the run, what each draft naming a symbol compiles to is recorded; after it, a draft that declares a symbol that one header under `include/` now declares gets the edit `src/` got (declaration out, header in), kept only where the draft compiles to the same code; a draft the run breaks is listed as `LEFT ... BROKEN`.
- `tools/struct_migrate.py`: a draft that defines the type with the same text gets the same edit under the same proof; one with its own variant keeps it and is listed when the header now breaks it.
- `tools/rename.py` and `tools/rename_global.py` already rewrite `drafts/`. The placeholder-type renames of d8a5f88f3 and e6380592b were one-off scripts not in `tools/`, and `tools/unit_move.py` moves only `src/` sources (drafts reach `src/` headers, which it leaves in place); for those the CI report is the net.

`drafts/README.md` gains "When a draft stops building". Tests (no game data): first error and paths, the dependency list, what a branch did to each draft, which drafts are compiled at the base, the summary, `carry()` with a stand-in compiler, the draft edits of both migration tools, the getter generator's callers, and one real compile (skipped without the project compiler).

Reusable: the dependency list turns "compile both sides" into "compile what the branch touched"; for most pull requests the base pass is a handful of files.

**Prove register renamings, harden the equivalence test, re-judge every verdict (V2) (#830, 2026-12-01).**

Fixes review finding V2 (2026-12-01), "Tier 2 passes real behaviour differences", in one pull request: the kind split and the proof for register renamings, the hardened test for everything else, the statement-order calibration, `RULES` 2 to 3, and every `pass` and `behaves` row judged again under the new rules. V3 (re-deriving verdicts in CI, read-only bytes in the digest) is not in this change.

### What the test assumed before

- `asmdiff.classify` sorted the instructions before comparing, so any reordering was called `registers`, the class the tier was made for.
- The emulator's callees wrote no memory (except replayed snapshots), so a load moved across a call read the same value on both sides of it.
- Every pointer argument had an object of its own, so a store moved across a load through another pointer, or two stores swapped, could never show.
- Coverage counted inputs whose comparison was skipped.
- The result was compared only for 19 type names: an enum, a typedef or a small class returned in registers was not compared.
- A stack object passed to a call was compared over 256 bytes only.
- The mutation calibration only changed constants and comparisons, never statement order.

### Register renamings are proved, not tested

`classify` now has two kinds where it had one. `registers` means the same instructions in the same order, with only the registers different. `order` means the same instructions in another order. Consumers that took `registers` to mean both now take both: `drafts.py` (both still file as "registers or order"), `permute.py`, `ref_check.py` and the lean batch coordinator. `asmdiff.same_instructions()` names the pair.

`tools/dread/renaming.py` proves a `registers` pair by a walk over the original's control-flow graph. It carries the set of register pairs known to hold the same value, starting from every register paired with itself at entry, and iterates to a fixed point at joins and loops. Each instruction is checked:

- It is the same instruction, apart from registers: the same capstone id and condition, the same operand types, immediates, shifts, extends, lanes, memory offsets and write-back.
- Every register it reads is paired with the register ours reads there.
- Every register it writes becomes a new pair, and stale pairs are dropped.

At a call, each argument register the callee reads must hold the same value in both. After it, the caller-saved registers are dropped except the result registers. At a return, sp, x18, x19 to x29 and d8 to d15 must be the same (or hold their entry values), and so must the result registers.

A prologue that saves two different callee-saved registers to one frame slot is tracked as a differing slot. Restoring from it gives back each version's entry value, and any other access to that slot fails the proof.

`equiv_test.py` uses the proof only when `asmdiff.check_relocs` checks every relocation and names the original's targets, with nothing left unchecked. The result and argument registers come from the IR. A proved pass says `proved` in its detail and runs no emulator. A pair the walk cannot follow, or one it shows is not a renaming (an operand swap in an `fadd`, for example), is tested like `order`.

What a proved pass assumes:
- capstone's decoding of which operands an instruction reads and writes. The compare aliases, read-modify-write instructions, vector lanes and atomics are treated as reads here, whatever capstone reports.
- AAPCS64 callees: they read only argument registers, sp and memory, and preserve x19 to x29, sp and d8 to d15.
- A callee reads the argument registers that `tools/abi_facts.py` finds from its code. That is a liveness analysis with heuristic rules for the callee's own indirect calls. For an indirect call, an import, or a callee without facts, every argument register is checked.
- The original never passes or reads a value that nobody set.
- No pointer reaches a frame slot that holds a callee-saved register's save.

### The test for everything else

- **Callees write memory.** Every input is run a second time with `pcode_emu.CLOBBER`. Each call that is neither modelled nor replayed leaves new values in all memory except the stack, code, read-only data, the object's own data and relocated words. The new values depend on the seed, the address and the call's number, so both runs of one input see the same ones.
- **Pointers alias.** For the first 4 inputs there are rounds in which two pointer arguments are equal or 8 bytes apart, and rounds in which a pointer argument equals a pointer word the function reads. Each of these also runs with CLOBBER, up to 48 alias inputs.
- **Coverage counts only compared inputs.** `Oracle.check` hands back the inputs that agreed, and coverage and branch outcomes come only from those. A pass needs at least 4 compared inputs and, for a function that calls, at least one compared round in which callees wrote memory.
- **The result's shape comes from the IR** (`ir_signature`, on our own function's optimised IR). That covers integers by width, pointers, floats, named and nested float aggregates (f32*n), `[2 x i64]`, sret (compared as writes) and constructor aliases. Any other shape is `inconclusive`. The same IR gives the proof its argument and result registers. The 19-name type table is gone.
- **Whole stack objects.** A stack object passed to a call is compared up to the frame's saved registers or the entry sp, not 256 bytes.

What a tested pass still assumes:
- A callee writes stack memory only through the arguments of that call. A local whose address escaped into memory earlier is not changed by a later callee.
- Pointers alias only as the rounds above make them. Two words read from memory are never made equal to each other.
- A real callee's writes do not depend on which version made the call.
- Differences are found only on the inputs the search finds (the calibration bounds this; it is not zero).

### Calibration

`tools/tests/test_equiv_calibration.py` runs a fixed synthetic corpus on the emulator, with hand-assembled words and hand-written P-code, so it needs no Ghidra and no game data. The corpus has three statement-order mutants:
- a load moved across a call;
- a store moved across a load through a pointer that may be the same;
- two stores through such pointers swapped.

The hardened rounds reject all three. The test also shows that the earlier rounds passed all three. A reordering that changes nothing (two loads swapped) still passes, and every function passes against itself. The review's other two scenarios have unit tests in `test_equiv_test.py`: skipped-input coverage (`CoverageFromComparedInputs`) and an enum result, which the IR gives as i32 (`IrSignature`).

### Verdicts, before and after (`RULES` 3)

Every `pass` and `behaves` row was judged again with `equiv_test.py --rejudge` (new; it judges only functions that already have such a row, so nothing could be promoted), in six shards, merged with `--write-from`. The 73 `inconclusive` rows from rules 2 were not judged again.

| | before (rules 2) | after (rules 3) |
|---|---|---|
| pass | 165 | 158: 21 proved by the block walk, 137 tested (102 `order`, 35 `registers` the walk did not prove) |
| behaves | 94 | 90 |
| lost | | 11: 3 fail, 8 inconclusive |

Functions that lost a verdict:

- **pass to fail (3):** `0x71002e5db0`, `0x71002e5e80` (`CLookAtEntityControlDef` copy constructors) and `0x7100f90c50` (in `src/game/logic/collision/CCollider/fn_7100d3d424.cpp`). The members are copied in another order, and the copies differ when the source object overlaps the one being built (the alias rounds). A `fail` contradicts the `NON_MATCHING(minor)` claim of "same behaviour only", so all three went to `drafts/`, each row's note saying what differs. The two `CLookAtEntityControlDef` files went whole with `drafts.py add --remove`. `0x7100f90c50` shared a file with other functions, so only its definition and its own struct were moved to `drafts/game/UnkTU2604/fn_7100f90c50.cpp`, and the rest of that file is untouched. All three were `m`, not `O`, so `lost_matches.py` is not involved; their status goes m to U.
- **pass to inconclusive (4), all `order`:** `0x7100017ce8` (96% of instructions on compared inputs), `0x7100e51c54` (96%), `0x7100ebf55c` (98%), `0x7100e91018` (one branch one way). They stay `NON_MATCHING(minor)`, tier 3.
- **behaves to inconclusive (4):** `0x71002fc970` and `0x7101100250` (coverage on compared inputs), `0x7100935a98` (a branch one way) and `0x7100bdde54` (a mutant passes too). A `NON_MATCHING(functional)` mark without a `behaves` row fails `check.py`, so all four went back to `drafts/` with `drafts.py add --remove`. Their status goes M to U.

`check.py --update` (after merging main with #829): no REGRESSION, DUPLICATE, EQUIV, RELOC or UNCHECKED line, and `data/reloc_ceiling.csv` is unchanged. The only status changes are the four M to U and the three m to U. `lost_matches.py`: no matched function lost.

### Also

- `equiv_test.py` has new options: `--rejudge`, `--work DIR` (one per parallel run), `--write-from JSON...`, and `--shard` for `--rejudge`. `docs/commands.md` is regenerated.
- The `dread-match` skill names the `order` kind.
- `CLAUDE.md`, "Proof tiers": the tier-2 parenthesis now reads "`KIND` says registers or order". That is the only change to that file.

**Promote 0x710094b548 from drafts; retire 16 drafts of matched functions (#835, 2026-12-01).**

Step B1 of the development-speed plan (independent review of 2026-12-01): promote the drafts that now match and
prune the drafts of functions that already match in `src/`. No new matching attempts and no equivalence
verdicts.

**Regrade.** `tools/drafts.py grade` over all 2343 drafts against main before #828 showed six that match (five held
on declarations, below) and 302 that no longer build. #828 then repaired 212 drafts and regraded their rows, so
this branch keeps main's rows for every draft it does not touch (now 43 that do not build) and only removes rows.

**Promoted (1).** 0x710094b548, the ground probe in CMorphBallMovement's unit (unit 1428), to
`src/game/UnkTU1428/UnkTU1428_GroundProbe_l94b548.cpp` through `drafts.py promote --write`. It matched before
and was held only because its callee fn_7100977e50 had no shared declaration; `include/game/CCharacterMovement.h`
now declares it, so the draft compiles to the same code and passes `decl_check`'s file check. No fake-match
form (`fakematch.py`).

**Pruned (16).** Drafts of functions that are already O, with their rows; none of these drafts matched, so the
text in `src/` stays.
- Eleven retired with `drafts.py absorb`, each into the source that defines it: 0x71000fbe1c, 0x7100154020,
  0x7100161410, 0x71002a554c, 0x710033187c, 0x710059cecc, 0x71009788f4, 0x7100b26470, 0x7100e9565c,
  0x7100fdcf2c, 0x71011995c0.
- Five defined by the generated `CollectionTypeMapper` template (absorb cannot see a template instantiation),
  removed by hand: 0x710001e1d0, 0x7100251af0, 0x7100d8664c, 0x7100dd09a0, 0x7101070630.

**Left in drafts/.** Five drafts that match but declare their function differently from the tree (held on a
declaration; step B2): 0x7100125a64, 0x7100494c9c, 0x7100662110, 0x7100741aa8, 0x7100d36688.

**rename_global: scope the rewrite of a readable spelling (T1, globals) (#833, 2026-12-01).**

Review finding T1, the globals half. #827 fixed `tools/rename.py --revert` for functions. `tools/rename_global.py`
still rewrote every whole-word occurrence of a readable spelling across the tree. That covered a revert, a second
rename, and a forward rename whose declaration carries an asm label binding a readable spelling (`static u32 s_mask
asm("g_unk_<addr>")`). In the last case it also rewrote every other file's `s_mask`, which is usually another
variable bound to another address.

**The rule for globals.** A placeholder spelling (`g_unk_<addr>`, `unk_<addr>`) names nothing else, so it is still
replaced wherever it is code, and asm labels are still dropped. A readable spelling goes through #827's
`rename.scoped_rewrite`. The code is shared, not copied: an `entity` argument (`FUNCTION` or `VARIABLE`) selects the
text rule. The compiler step, the object check, `--by-hand` and `--no-compile` are the same code. How a variable
differs from a function:
- **Declarations.** A variable's declarator has no parameter list. `extern T g_x;` in the shared header and
  `T g_x = ...;` at the global's scope (namespace, or the class for a static member, out-of-line `T C::g_x` too) are
  its own. These count: a function-pointer declarator `T (*g_x)(...)`, a constructor-style initializer
  `T g_x(...)`, and `T* g_x`/`T& g_x`/`X<...> g_x` at namespace or class scope outside an initializer.
- **Same spellings that are something else.** These are kept: a local (a declarator inside a body), a parameter (a
  declarator inside parentheses), a template parameter, a member (a declarator in another class's body), another
  namespace's variable, a type (`struct g_x`, `g_x y`), a member access (`a.g_x`, `p->g_x`, when the global is not a
  member), and a use qualified with another scope. A block-scope `extern` is undecided.
- **Operands.** `*`, `&` and `>` before a name can be operators (`a * g_x`, `a > g_x`, `f(&g_x)`). A unary `&`/`*`
  is never read as a declarator. Inside a body or parentheses the binary forms are undecided, and the compiler
  decides.
- **Unqualified uses** go to the compiler, as for functions. With the declarations renamed, a use of the global no
  longer resolves. A local, parameter or member of that spelling still does, so it is kept.
- **Objects.** Every source that built cleanly must compile to the same object apart from the global's own symbol.
  For a global that symbol is the plain name or `_ZN...E`. The address also appears inside other symbols as a
  template argument (`L_Z13g_string_poolE`): `g_string_pool` is a non-type template argument of many string-id
  types. `rename.mangled_names` finds those, and both spellings are normalised to the placeholder. Without this,
  every such source showed as changed.
- **The map's name** is searched for in every hand-written file, because it is the symbol. A name that only an asm
  label gives is searched for only in the file that declares it with this address's label, plus the includers of
  that file when it is a header. A global with two different readable spellings is refused.

Also fixed in the shared path, found by the real dry runs:
- A diagnostic reached through a relative include (`src/game/X/../../game_5821e4/UnkStaticInit.h`) did not match
  the header's own path, so the occurrence could not be placed. `repo_path` now normalises it. This affected
  functions too.
- `rename_global` read files with newline translation and wrote LF, so it would have rewritten every CRLF file it
  touched. It now uses `rename.read`/`rename.write`, which keep line endings.

**Real dry runs** (`--revert --dry-run`, nothing written). The old tool rewrote every code occurrence of each name.
- `g_vector3d_one`: 23 rewritten, 0 kept, 0 undecided. 14 objects are the same apart from the global's name.
- `g_empty_text`: 422 rewritten, 0 kept, 1 undecided (a draft that does not build). 246 objects are the same.
- `g_string_pool`: 2067 rewritten, 0 kept, 6 undecided (two drafts that do not build). 1104 objects are the same.
- A forward rename from a readable name (`g_vector3d_one`) and from a label-given name in a draft (`s_markerType`,
  0x71726af980) both rewrote only their own occurrences.

So on today's tree the old revert would not have hit anything else for these names. All seven mapped names are
long, `g_`-prefixed and unscoped. The risk was in label-given names such as `s_mask`, `s_table` and `s_value`,
which are reused across many drafts for different addresses.

**Audit.** I scripted it (untracked, under `build/`) over every commit that touched `data/global_names.csv`, on all
refs: 4 commits (04724189e, 1e65e331b, 61ddad1ae, e05d40216) covering 7 names. There were 0 reverts and 0 renames of
an existing name. Every identifier those commits rewrote in hand-written code was paired by token diff. All 473
rewritten occurrences are the global's own placeholder becoming its name, with no other token changes. Each
rewritten occurrence was also read at the parent commit with the new variable rule: none is something else.
1e65e331b also deleted asm labels and one alias declaration, which were hand edits and are intended. Collateral
found: 0. Still on main: 0. Repaired: 0. Left: 0. No `src/`, `include/` or `drafts/` file changes, so `check.py`
was not run.

**Limits.** The same as #827: an `#if`-disabled block, an uninstantiated template body, and a header beyond its
three sampled includers stay unproven. Drafts and port files that do not build leave their unqualified uses
undecided, so the command stops unless `--by-hand`. Inside a body or parentheses, an operand that could be a
declarator is decided by the compiler only. A global with two readable spellings must be unified by hand first.

**Tests** (no compiler or game data; #827's stand-in compiler).
- `tools/tests/test_rename_global.py` covers `game::g_total`, whose spelling is also a type, a member (accessed and
  used implicitly), a parameter, a function-pointer parameter, a local, and another namespace's variable. It
  covers unqualified operands (`g_total * 2`, `&g_total`, `a > g_total`) and qualified uses. Tests: revert, dry
  run, `--no-compile` stopping, `--by-hand`, an object difference stopping the write, a second rename, a
  label-given `s_mask` beside another file's `s_mask` of another address, object normalisation (plain, nested,
  inside a template argument), and relative-include paths.
- On the old tools these fail: 5 failures and 4 errors out of 9.
- `test_global_names`'s revert round trip now declares the global and uses the stand-in compiler.

Full tool suite passes. `rename.py --check` and `rename_global.py --check` pass. `docs/commands.md` is regenerated.

**Other tree-wide rewrites in `tools/`.** No other tool does a tree-wide whole-word rewrite of identifiers.
`member_batch.apply_group` renames members by the compiler's errors. `name_batch` goes through `rename.py`.
`hub_migrate` edits only placeholder declarations and includes. `unit_move.apply` does rewrite moved file paths as
plain text across tracked `.md/.py/.h/.cpp/.txt` files. That is paths, not identifiers.

**fakematch: offset forms, offset helpers, uncommented gotos and fixed-size stores count against the headline (#831, 2026-12-01).**

Review finding Q2, step 1: steering forms that `tools/fakematch.py` and the headline missed. This PR changes no source under `src/`; it changes what the metric counts, and the headline goes down.

**One definition of the offset forms (T2's first step).** The batch screen's offset patterns move from `tools/dread/first_draft.py` to a new `tools/dread/forms.py`. `first_draft` re-exports them, so the screen behaves as before, and `fakematch` reads the same patterns. `METRIC_KINDS` maps each screen form to a fakematch kind, or to None with a reason. `tools/tests/test_forms.py` fails when a form is in one list and not the other.

**New kinds** (fakematch docstring; per-kind figures are matched `O` hand-written functions):

| Kind | Rule | Carry it | Not flagged by an old kind | This kind alone |
|---|---|---|---|---|
| `offset-form` | The screen's four offset forms: a byte array (`reinterpret_cast<u8*>(p)[0x50c]`), arithmetic on a cast (`(u32*)p + 4`, `reinterpret_cast<u32*>(self + 0x58)`), byte-pointer arithmetic, and a byte-pointer parameter or local with a constant offset (`u8* self` and `self[0x146f9]`). To leave out look-alikes, the metric adds rules: a constant counts if written in hex or if it is 2 or more; `(T*)p[4]` (which indexes `p`) is skipped; an operand that is itself an array element is skipped; a call's argument (`f(cast(x)) - 3`) is skipped; a global plus 0x10 (a vtable address point) is skipped; byte-pointer names count only in the function that declares them. At most one hit per line, and none inside an `offset-cast` | 1,055 fns, 279,068 B | 861, 215,348 B | 732, 182,244 B (0.97%) |
| `offset-helper` | An inline function of the file (or any function of a header) that adds one of its parameters to a byte-pointer cast of another parameter. Its callers get the hit `via` it | 69, 13,976 B | 56, 10,968 B | 45, 8,156 B (0.04%) |
| `goto` / `goto-no-comment` | Decided the way a barrier's comment is: `//` on the goto's own line, or a comment as the nearest non-blank line above it. When that line is the goto's `if`/`else`/loop/`case`, the comment may sit directly above that line instead. Only `goto-no-comment` counts | 279, 119,180 B | 180, 68,324 B | 161, 60,272 B (0.32%) |
| `fixed-store` | A `__builtin_memcpy`/`__builtin_memset` whose size uses only integer literals and `sizeof` | 738, 250,776 B | 628, 197,488 B | 513, 170,136 B (0.91%) |

The review's example, `CRotationalPlatformComponent_Ctor_ovb0074.cpp`, now reports `offset-helper` in `At` and in `fn_71009d957c` via `At`. Tree-wide, there are 38 direct `offset-helper` hits. I read all of them and every one is a real offset helper (`At`, `Member`, `Vec`, `CountAt`, `ResolveHandle_b0251`, ...).

**Propagation fixes.** A helper called with template arguments (`At<u32>(self, 0x60)`) is now recognised as a call. The old kinds gain hits from this too. #810's defect is fixed: a helper with a direct hit of its own now also passes on its callees' kinds. Propagation now runs to a fixed point. Together these two fixes take 188 functions (74,404 B, 0.40 points) out of the clean set, with the old kinds only.

**`untyped-store`, decided.** The kind covers every `__builtin_memcpy`/`__builtin_memset`, 1,408 calls in 654 files. `progress.py` left it out, and with reason: 217 of those calls have a variable size (`(u64)o.count * sizeof(u64)`, a template `N`). Those are block copies, which are calls of memcpy in the original too. Counting them would mark honest code. The other 1,191 have a constant size. The compiler turns those into plain loads and stores, so they stand for member stores the text does not name: partial-range copies (`memset(params.field_0x8, 0, 13)`), offset copies (`memcpy(self + 0x28, other + 0x28, 32)`), and bit casts. **Decision:** `untyped-store` stays report-only, and its constant-size subset is the new `fixed-store`, which counts. That is behind one constant, `progress.COUNT_FIXED_STORES` (True). Setting it to False puts the headline at 19.07% (10,593 functions).

**`__builtin_memcpy` "used to steer"** (the review counted 409): constant size against variable size is a clean mechanical rule, and that rule is `fixed-store`. Splitting the constant-size calls further, into a bit cast (`&bits, &value, 4`) versus a field-range store, has no clean textual rule. Bit casts through memcpy also usually exist to force integer moves, so they count too.

**Not counted on purpose:** the screen's "virtual call through an indexed table" and "function called through a cast to another signature". They are placeholders for missing declarations, not offset forms, and `METRIC_KINDS` records why. `tools/refl_families.py` reads only `fakematch.PATTERNS`. The new kinds are computed rather than patterns, so the reflection family reads are unchanged. The generated directories have about one file with any of these forms.

**CLAUDE.md: drop the command list; turn off unused connectors and plugins; state the merge condition (#832, 2026-12-01).**

Two owner decisions of 2026-12-01 that shrink what every session and worker loads at its start, and the
merge procedure that follows from two others. No source, data or tool changes.

**`CLAUDE.md`**
- The command list is gone (27 lines). `docs/commands.md`, generated from the tools and checked in CI, is the
  index, and the "Commands" section already pointed there. The once-per-clone line (hooks path and submodules)
  stays, as prose.
- The rule-freeze line is gone: the freeze ended on 2026-11-28. Its reason stays in `docs/reference.md`,
  "Decisions made".
- "Pushing and merging" now states the condition for a merge: green on the current head, `mergeStateStatus`
  `CLEAN`, `--match-head-commit`, one pull request at a time. Reason: the ruleset's admin bypass applies
  silently to a plain `gh pr merge --merge` (40 of the 88 most recent rule evaluations on `main` were
  bypasses; #782 and #800 merged behind `main` into a tree that did not build). The owner keeps the bypass and
  keeps the repository on a user account, where GitHub offers no merge queue, so the procedure is the
  safeguard. This is the one rule added, for a defect that reached `main`.

**`.claude/settings.json`**
- `disableClaudeAiConnectors: true`: sessions in this project do not connect the account's claude.ai
  connectors, none of which the project uses.
- `enabledPlugins` sets `claude-code-setup`, `claude-security` and `desktop-commander` (all from the official
  marketplace) to `false` for this project. `claude-md-management` stays on.
- Not expressible here: skills and plugins synced from claude.ai are turned off only per checkout, with
  `syncClaudeAiSkills` and `syncClaudeAiPlugins` set to `false` in the untracked `.claude/settings.local.json`.
  `followups.md` records that.
- These take effect in sessions started after the change. Why it matters: a worker's fixed start was measured
  at 64K to 87K tokens, about three quarters of its cache reads, and most of it is the inherited tools, not
  `CLAUDE.md` (the token-cost review; its own pull request follows from another session).

**`docs/reviews/2026-12-01/followups.md`, `docs/HANDOFF.md`**
- Decided: no merge queue and no change to the bypass; the session-start changes above.
- Landed: the `rename.py --revert` fix (#827), with `rename_global.py --revert` found to share the defect and
  now being fixed; B3 (#828: 212 of 254 broken drafts build again).

**Ratchet unchecked relocations; run name_check --strict on the runner (V1, part 1) (#829, 2026-12-01).**

The first part of review finding V1 (2026-12-01): relocations `check.py` cannot compare may no longer grow, and
`name_check.py --strict` runs on the self-hosted runner. Shrinking the set is left for later; the breakdown below
says where to start.

**Counts today** (`check.py --version 2.1.0`, unchanged from the review): 533,651 relocations checked, 0
mismatched, 71,246 unchecked: 71,075 unresolved, 162 section, 9 string. Hand-written sources hold 15,666 of them
(15,495 unresolved, 162 section, 9 string) in 1,622 functions; generated sources 55,580 (all unresolved).

**The ratchet.** `data/reloc_ceiling.csv` (metadata only: scope, kind, count) holds a ceiling per hand-written
function and kind, and one total per kind for all generated sources together (they are regenerated in bulk, so a
rise there is a generator regression). `check.py` prints the counts on every run beside the ceiling and fails
when any count rises above its ceiling (a function with no row has a ceiling of 0). `check.py --update` lowers a
ceiling when its count falls and drops rows that reach 0; it never raises one. `--update --raise-reloc-ceiling
<addr>[,...]` (or `generated`, or `all`) does, so an allowed rise is a reviewed line of the pull request's diff.
Per function rather than per category only, so the failure names the function, a fall in one place cannot pay for
a rise in another, and moving or renaming a file changes nothing.

**What a matching worker sees** when a newly matched function calls or loads something whose name has no
address:

    UNCHECKED  0x7100001000  fn_7100001000  unresolved 1 > ceiling 0: call MadeUpFn

followed by one paragraph: give each target a name that resolves to its address (`fn_<addr>`/`g_unk_<addr>`, a
function name unique in `data/functions/` through `tools/rename.py`, a global in `data/global_names.csv` through
`tools/rename_global.py`, or a declaration under `include/` that names its address); a target that cannot carry an
address (a function-local static, its guard) is allowed only through `--raise-reloc-ceiling`, with the reason in
the pull request. Each unresolved target is listed as its use (`call`, `jump`, `got`, `address`) and demangled name.

Implementation: `asmdiff.RelocReport` gains an `unresolved` list (symbol, use) filled where `check_relocs` already
counts `unresolved`; nothing it compares changed. The ratchet logic is in `tools/dread/reloc_ceiling.py`; `check.py`
keeps each matching function's unresolved targets in its diff cache. `data/reloc_ceiling.csv` and
`tools/name_check.py` are added to `DECOMP_PATHS`. Tests (`tools/tests/test_reloc_ceiling.py`, no game data): equal
passes, a rise fails, a fall lowers the ceiling under `--update` only, a raise only for named scopes, and a
synthetic matched function calling a made-up name is counted unresolved, named, and fails the ratchet.

One limit: the runner's `--update` lowers the ceiling in its own checkout only, and the job compares only
`data/functions/` with what it derives, so a pull request that lowers a count without committing the file leaves
slack that a later one could use. Commit `data/reloc_ceiling.csv` whenever `check.py` says its ceilings are above the
counts.

**`name_check.py --strict`** passes on today's tree: 91,516 references under 12,789 names that check.py cannot
resolve, 0 names pointing to more than one address (2 more point to several copies of the same code). It now runs on
the self-hosted job right after the build check, on the objects that step built.

**The unresolved set by cause** (71,075; hand-written / generated):

| cause | hand | generated | total |
|---|---:|---:|---:|
| function-local statics and their guard variables (mostly through the GOT) | 10,825 | 23,427 | 34,252 |
| vtables by class name (`vtable for X`, through the GOT) | 374 | 18,169 | 18,543 |
| `__cxa_atexit` and `__dso_handle` (two names) | 3,157 | 9,514 | 12,671 |
| GOT slots of named functions with no address (mostly destructors registered with atexit) | 485 | 4,463 | 4,948 |
| other names with no address anywhere | 582 | 5 | 587 |
| last name component unique in `data/functions/` (review step 3a) | 34 | 0 | 34 |
| last name component ambiguous | 38 | 2 | 40 |

The single change that resolves the most: give vtables addresses (from the binary's RTTI) in the resolver. The
generated sources' 18,169 name six vtables only (`base::reflection::CType`, `CClass`, `CPointerType`, `CEnumType`,
...). Next, two
entries for `__cxa_atexit` (the stub at `0x7100000250`) and `__dso_handle` would resolve 12,671. Local statics are
the largest group but have no name in the original to resolve to; they need a different check. The review's
last-component fallback would resolve at most 34.

Checks run locally: `python -m unittest discover -s tools/tests -t .`, `check.py --version 2.1.0 --update` (no
REGRESSION, DUPLICATE, RELOC or UNCHECKED line; no `data/functions/` change), everything `policy.yml` runs.

**rename.py: scope a revert to the function's own occurrences (review T1) (#827, 2026-12-01).**

Fixes review finding T1 (independent review, 2026-12-01): `tools/rename.py --revert` rewrote unrelated identifiers.

**What was wrong.** A revert replaced every whole-word occurrence of the name's last component in every
hand-written file. Reverting `base::reflection::attr::Name` rewrote 67 occurrences in 21 files; 8 were the
function. The rest were a `struct Name` and its constructor, template parameters (`class Name`, `u32 Name`,
`(*Name)(...)`), a parameter, local helpers named `Name`, other classes' `Name` methods and member accesses
`x.Name`/`x->Name`. Every file still compiled to the same bytes, so `check.py` showed nothing. The forward rename
had the same defect whenever its old name was readable (renaming an inferred name a second time). It only
refused when another *function in the list* shared the last component. From `fn_<addr>` it is safe: the
placeholder names nothing else, and that path is unchanged.

**The new rule** (revert, and rename from a readable name; one code path):
1. Text. Every occurrence is read in context. **Rewritten:** the function's declarations and definition in its
   own scope, and uses qualified with its scope (resolved against the enclosing namespaces, and against an
   out-of-line member body's class). **Kept:** a type (`struct`/`class`/`typename` X, used as a type, a template,
   a qualifier `X::`), a class's own constructor, a variable, parameter or member declaration, a function-pointer
   declarator, another scope's function declaration, a use qualified with another scope, an unqualified use
   outside the function's namespace or class, and a member access when the function is not a member.
   **Undecided:** unqualified uses where the function is visible, member accesses of a member function,
   occurrences in macros, declarations inside bodies.
2. Compiler. With the declarations renamed, a syntax-only build (project compiler and flags) runs on every
   source that spells the name and up to three includers of each header that does. An error at an occurrence
   (or at a macro spelling in its notes) marks a genuine use, which is rewritten. An error at a rewritten
   non-declaration undoes that rewrite. This repeats until the build is as clean as before. An undecided
   occurrence the compiler accepts names something else and is kept. Errors it cannot place stop the command.
3. Objects. Every source that compiled cleanly is compiled before and after (`objsame.py`'s records: section
   bytes, relocations, defined symbols). They must be identical once the function's own mangled name is spelled
   as its placeholder (`names.SymbolNormaliser`). Otherwise nothing is written.
4. Anything no build reached (a draft or port file that does not build with the project flags, a header no
   source includes) stays undecided. It is listed and the command stops, unless `--by-hand` (write the rest and
   edit those yourself). `--no-compile` uses the text rule alone. A dry run runs the compiler too: it writes the
   files and restores them. Constructors (`X::X`) are refused. Every kept occurrence is printed with its reason.

On today's tree, `--revert 0x710008f920 --dry-run` (attr::Name) rewrites 8 occurrences in 3 files and keeps 59.
That is the review's expected result. 19 sources compile to the same objects. `attr::Version`,
`attr::Description` and three free functions behave the same (all uses rewritten, nothing kept, objects
identical).

**Limits.** The compiler only sees what it compiles. These stay unproven:
- an occurrence in an `#if`-disabled block;
- an uninstantiated template body with an argument-dependent call;
- an occurrence in a header beyond the three sampled includers' macro configuration.

A source with errors before the edit (some drafts) is still used for the error-driven step, but cannot be
object-checked. Port files do not build with the project flags, so their undecided occurrences always need
`--by-hand`. String literals are left alone and reported (a note, no longer a refusal for readable names).

**Tests** (`tools/tests/test_rename.py`, no compiler or game data; a stand-in compiler reports errors at marked
genuine uses):
- the `attr::Name` shape: a header declaration; a `struct Name` with its constructor; `template <class Name>`;
  a function-pointer template parameter; a parameter; a local helper `Name` in another file; another class's
  `Name` method; a member access;
- a member `UnkFoo::Update` beside `UnkBar::Update`, `this->Update`, `f->Update`, `b->Update` and a local
  `int Update`;
- `--no-compile` stopping, `--by-hand`, a dry run, an object difference stopping the write;
- the rename from a readable name;
- `object_differences` on hand-built records.

On the old code these fail (it rewrites 17 occurrences where 5 are genuine in the attr fixture, and 8 where 4
are genuine in the member fixture). The full tool suite passes. `rename.py --check` passes.

**For the revert audit.** In a temporary worktree at the parent of a revert commit, put this branch's
`tools/rename.py` in place and run `rename.py --revert <addr> --dry-run --no-compile --by-hand`. Every `kept` line it prints is an occurrence the old tool rewrote that
was not the function.

`tools/rename_global.py --revert` has the same whole-word rewrite for globals. It is not changed here.

**Repair 212 drafts that no longer built against today's headers (B3) (#828, 2026-12-01).**

`drafts/` and `drafts/INDEX.csv` only (step B3 of the development-speed plan). No built or counted code changes.

254 rows of `drafts/INDEX.csv` were graded `build fails`; their files were compiled against today's headers with the project's Clang 9.0.1 and `buildcfg.cxx_command`, and grouped by first compiler error. 251 failed (3 already built).

**Histogram of first errors (before):**

| Drafts | First error | Cause |
|---:|---|---|
| 100 | use of undeclared identifier `fn_<addr>` (77 plain, 23 "did you mean") | 98 of the 99 names are class getters that 3205be561 dropped from `UnkClassGetters.h` once their classes got declared headers |
| 72 | no matching function for call | 31 are `fn_7100316018`, whose slot is now `UnkWeakRef*` (672b2d9e4); the rest are placeholder types renamed `T` to `T_<suffix>` (d8a5f88f3, e6380592b), UnkSoundObject_b50 folded into UnkSound (88072d628), `fn_7100078fc8` taking `const UnkVec3f&`, `SwitchState_A5_b73` losing its Pin argument (833385db6) |
| 23 | file not found | `src/`-relative includes written from `drafts/` (the #615 shape again), and `game_s2/UnkWeakHandle.h` renamed `WeakHandle.h` (8cab0779d) |
| 26 | unknown type name (17 plain, 9 "did you mean") | placeholder types renamed at a callee's declaration; `CVariable` no longer reachable unqualified |
| 11 | no member named | mostly `UnkTrackQuery::result`, now `CTrack*` (753db025d) |
| 19 | other | redefinitions, type-alias clashes, globals redeclared with another type |

**Mechanical fixes (drafts touched; a draft can take several):**

| Fix | Drafts |
|---|---:|
| A dropped class getter is called, or taken, as `Class::refl_GetClass` with `reflected/<Class>.h` included (map from the getter lines `git log -p` shows removed, comment = class) | 100 |
| A cast at a call is retargeted to the callee's current parameter type (renamed placeholder `T_<suffix>`, UnkSound, UnkVec3f, UnkReflField), or added where the argument is an incomplete placeholder | 55 |
| `fn_7100316018`'s second argument cast to `UnkWeakRef*`, as the offset-addressing callers in `src/` do | 35 |
| Includes rehomed: `src/`-relative paths resolved from the draft's mirror folder in `src/`; the WeakHandle rename followed | 23 |
| The track query's result cast to the queried class and read through its reflected member at +0x18 (`start`/`end` for +0x10/+0x14); `UnkTrackRecord::sAction` where the class has no declared header yet (by hand, following 753db025d) | 12 |
| A draft's own type that now clashes with a shared one renamed `T_l<addr>` (the reconciliation's own rule) | 6 |
| `CVariable` spelled `base::reflection::CVariable` | 5 |
| `SwitchState_A5_b73<N, Pin>` written `SwitchState_A5_b73<N>` | 4 |

Every fix keeps the same callee by address and the same member by offset; none was applied without the draft then compiling past that error.

**Result:** 212 of the 254 rows now build. They were regraded with `tools/drafts.py grade --write`:

- 1 byte-matches: `0x710094b548` (`drafts/game/UnkTU1428/fn_710094b548.cpp`). Not promoted; left for the coordinator.
- 19 are registers or order: `0x710028e71c`, `0x7100381e60`, `0x7100427cd4`, `0x710042880c`, `0x71004d048c`, `0x71004e8374`, `0x71005958b4`, `0x710059b324`, `0x7100646760`, `0x7100688810`, `0x71006f4668`, `0x710083ce68`, `0x710094293c`, `0x7100994db8`, `0x71009e2c34`, `0x7100b75894`, `0x71010cb9c0`, `0x71011008a8`, `0x71011061d0`. These are ready for `permute.py` and `equiv_test.py`.
- The rest: 94 operations, 63 control flow, 25 calls, 8 conditions. 19 rows are at 95% or more, 29 at 90% or more, and the median is 39%.

**Still `build fails` (44 rows):**

- 42 still fail to compile. Each row's note now ends with `B3 (2026-12-01): still does not build: <reason>`. These need real rework, not a rename:
  - 19 read members that the shared layouts do not have (UnkGameManagerIdTable 9, StringPoolEntry::text 3, UnkTunableReflValue 3, ReflectedObject::vf_0x0 2, others 2).
  - 5 declare a global with another type than the tree's one declaration.
  - 4 pass a complete type that the callee no longer takes. Two of these are boss AIs that pass their own derived view to `fn_71003ac388`.
  - 5 use types that are no longer declared.
  - 3 have their own type clash with a shared one that they also use.
  - 6 other: 3 names no longer declared, 2 string-id constructors, 1 overloaded callee.
- 2 rows (`0x7100104f08`, `0x71006c3bcc`) compile, but their file does not define the function at that address, as their notes already said. They are unchanged.

Reusable: most of this rot came from tree-wide changes that rewrote `src/` but not `drafts/`: the class-getter drop, the placeholder type renames, the slot type and the track query type. A tool that rewrites callers should take `drafts/` along.

**Record S1 as done: fork workflows need approval for all external contributors (#826, 2026-12-01).**

Review finding S1 (the self-hosted runner's fork guard), closed as far as the owner has decided to take it.

- **The setting.** On 2026-12-01 the owner changed Settings > Actions > General, "Approval for running fork
  pull request workflows from contributors", from "first-time contributors" to "Require approval for all
  external contributors". Read back through the API the same day: `approval_policy` is
  `all_external_contributors`. The earlier value stopped asking once a contributor had one commit merged.
- **The two documents now agree.** `docs/maintaining.md` records the verified value and date, and has a new
  paragraph, "Forks and the runner": the job's `if:` is a convenience that keeps an honest fork from waiting
  on a job it cannot run; a fork can edit it, so the boundary is the approval setting. Approving a fork's run
  executes whatever its `.github/` holds, so the workflow diff is read first. The header of
  `.github/workflows/check-local.yml` says the same (comments only; no condition changed).
- **Not adopted.** The review's dedicated Windows account for the runner: the owner decided against it on
  2026-12-01. The runner stays the signed-in user, and the documents say so.

Also recorded in `docs/reviews/2026-12-01/followups.md` and `docs/HANDOFF.md`:

- The T1 revert audit is done and found no collateral: 11 revert commits (#685, #694, #701, #705, #707, #708,
  #715, #718, #720, #743, #795), 416 names, 1,843 rewritten occurrences, each changed line its old text with
  only the reverted identifier swapped. None of the names had a scope or a short last component, so the
  whole-word rewrite met nothing else. The fix to `rename.py --revert` is still owed.
- GitHub offers merge queues only on repositories owned by an organization; this one belongs to a user
  account. Merges stay one at a time under the ruleset's strict rule until the owner decides.

No source, data or tool changes.

**Path filters see moves and every input of check.py; fakematch --base counts promoted drafts (#825, 2026-12-01).**

**`DECOMP_PATHS` covers what `check.py` depends on.** The list (only in `.github/workflows/check-local.yml`; `build.yml` has its own docs-only filter, not a copy) gains:

- the four the review named: `tools/equiv_test.py`, `tools/ref_check.py`, `data/equivalence.csv`, `data/global_names.csv`;
- the rest of `check.py`'s import closure, which the new test found: `tools/abi_facts.py`, `tools/callgraph.py`, `tools/decl_check.py`, `tools/struct_check.py`, `tools/gen_classes.py`, `tools/gen_fields.py`, `tools/gen_types.py`, `tools/gen_lift.py`, `tools/refl_attrs.py`, `tools/pcode_emu.py`, `tools/port_lift.py`, `tools/port_sweep.py`;
- the `data/` files those modules name: `data/names.csv`, `data/class_members.csv`, `data/class_methods.csv`, `data/class_scope.csv`, `data/reflection_fields.csv`, `data/reflection_types.csv`.

Most of the extra modules arrive through function-level imports in `equiv_test.py` (its judging engine: `port_lift`, `pcode_emu`, `abi_facts`, `callgraph`) and from there `gen_lift`, `gen_types`, `gen_classes` and the rest. `check.py` calls only `equiv_test`'s table and digest functions today, so some of these cannot change its result now; the test counts every import anyway, because proving which functions `check.py` reaches is more than a path filter is worth, and the cost of a wider filter is a runner check on a pull request that changes only one of these tools.

**Both path filters diff with `--no-renames`** (`check-local.yml`'s `changes` job, `build.yml`'s `docs-only` job). With rename detection on, `git diff --name-only` lists only a moved file's new path, so a move from `src/` to `drafts/` skipped the check, and a move from `src/` into `docs/` would have looked docs-only.

**`tools/tests/test_decomp_paths.py`** (no game data) reads the regular expression out of the workflow, derives `check.py`'s import closure with `ast` (every `import`/`from` at any depth, `from pkg import submodule`, and the directories a module adds to `sys.path`, which is how `asmdiff.py` reaches `tools/recon/image.py`), adds the `data/` files the closure names as `DATA / "x"` or `ROOT / "data" / "x"`, and fails on any member the expression does not match. It also fails when a filter's `git diff --name-only` line lacks `--no-renames`, and when `DECOMP_PATHS` spans more than one line (a folded scalar joins lines with spaces, which grep would then require). A file `check.py` reads some other way still has to be added by hand; `docs/maintaining.md` says so.

**`tools/fakematch.py --base`** diffed with rename detection on and `--diff-filter=AM`, so a draft promoted from `drafts/` into `src/` was an `R` and was dropped: its fake-match forms were not counted as the branch's (seen on #807). It now diffs with `--no-renames`; the move is an `A`. A new test in `tools/tests/test_fakematch.py` builds a small git repository, moves a draft into `src/`, and fails on the old code (checked by running it against `main`'s `fakematch.py`).

**The other `--base` tools do not have the blind spot.** `decl_check.py --base` and `struct_check.py --base` compare the whole tree at the ref (`git ls-tree`) with the working tree; `lost_matches.py`, `status_card.py` and `tu_status.py` read `data/functions/` at the ref; `policy_check.py --base` uses `--diff-filter=ACMR`, which keeps a rename's destination; `objsame.py` already passes `--no-renames`. None diffs with a filter that drops renames.

The self-hosted job's conditions are unchanged: who may trigger it and the fork guard (finding S1) are as they were.

**Record the follow-ups to the independent review of 2026-12-01 (#824, 2026-12-01).**

Records the follow-ups to the independent review of 2026-12-01 (#822, a draft for the owner) so they outlive the session that coordinated 2026-11-28 to 12-01:

- `docs/reviews/2026-12-01/followups.md`: the owner's decisions on the review (S1 later; S5 accepted as it is; F3, a second runner, allowed though rarely on), the maintainer's response (GitHub's merge queue instead of F1, because two PRs green against different mains broke the build on 2026-12-01; the strict reflection rule instead of G1's text-only read, which failed 11 of 20 in #738; new tier-2 verdicts held until V2), the order of work (T1 and an audit of the ~400 reverts since #685; V2 then V3; S3 with the same rename blind spot in fakematch --base; V1; the merge queue; Q2's missing kinds; speed plan B1 to B3), and the open items of that session (parked worktrees, reflection blockers, the 12 inlining attributes held on declaration mismatches, the near-miss tools, the second machine, the API ledger).
- `docs/HANDOFF.md`: points to it under Start here and Open decisions.

Documents only.

**equiv_test: digest relocations by address, so a type rename keeps verdicts current (#798, 2026-12-01).**

Before: `data/equivalence.csv` rows carry a digest of the judged function's code and the *spelling* of each relocation's symbol (after `normalise_symbol`). A tree-wide type rename changes the mangled names of callees whose parameters or class use the type, so `check.py` reported verdicts as stale although no code changed (#721, #724, #733, #746, #774 each needed re-judging with the game files).

After: the digest records the original *address* a normalised symbol stands for, so renaming a type (or a function, or a global) leaves it as it was, and a different callee or global still changes it.

**Design (brief J, option 1: addresses, not spellings).** `equiv_test.symbol_address()` takes a normalised symbol and returns the address when the symbol's own name is a `fn_`/`g_unk_`/`unk_<addr>` placeholder: a plain placeholder, the only source-name of `_Z<n><name>...`, or the last source-name of a nested `_ZN...E` (cv/ref qualifiers skipped). The class and the parameter types are left out, which is exactly what a type rename touches. Symbols with no address (library functions, vtables, template instances whose own name is not a placeholder) still count as spelled. I chose this over demangling and tokenising type names because it needs no demangler, reuses the placeholder normalisation that already exists, and cannot merge two different overloads: replacing every type by one token would make `f(A*)` and `f(B*)` the same callee.

**Migration.** New digests are written as `a1:<hash>` (`DIGEST = "a1"`). `RULES` stays 2, so no row is invalidated by the format change. `check.py` now computes `equiv_test.digests()` (the new one and the legacy one); `current()` accepts a row whose digest equals either, and a legacy digest (no prefix) can never equal an `a1:` one. Legacy rows still break on a type rename until rehashed. New mode `equiv_test.py --rehash` rewrites every legacy row whose legacy digest still matches the code `src/` compiles to now, judging nothing; a legacy row that matches no code is left for `check.py` to report. `data/equivalence.csv` is not changed in this PR.

**Tests** (`tools/tests/test_equiv_test.py`, `DigestByAddress`, made-up maps): a parameter-type rename and a class rename leave the digest unchanged (the legacy digest did change); another callee, another global or another addend changes it; a renamed function and a named global normalise as before (both digests); a legacy row stays current through `digests()` until rehashed.

**Proven on the real 2.1.0 verdicts in a cloud session with the ExeFS (game files stayed in the gitignored `orig/`):**
- `check.py --version 2.1.0` on `main` (old code): passes, 0 stale verdicts. Same with this branch: passes, 0 stale, so legacy rows stay current.
- `equiv_test.py --version 2.1.0 --rehash`: 309 rows rewritten as `a1`; the 22 left are all `inconclusive` rows, which `check` does not compare (they are rewritten whenever they are judged again). Full `check.py` with this branch on the rehashed table: passes, 0 stale.
- **A real type rename**, in a scratch worktree (not committed): `UnkMatrix44` renamed to `CMatrix44` across `src/`, `include/` and the header's file name. Old code and old table: `check.py` reports **15 `EQUIV ... changed since it was judged`** rows (7 `pass`, 8 `behaves`), the failure this fixes. This branch with the rehashed table: **none**. Both runs also show one `no function of src/ is defined at it` line, from one file my blunt `sed` rename broke so it did not compile; that is the scratch rename, not the digest.

What could not be tested here: nothing that needs the game files was skipped; the rehash output was not committed because the brief asks the maintainer to run it against the real verdicts first.

**Maintainer, after merging (with the game files):**

```
python tools/equiv_test.py --version 2.1.0 --rehash
python tools/check.py --version 2.1.0
```

then commit the rewritten `data/equivalence.csv`.

**Reduce doubled inline keywords left by the inlining-attribute recovery (#823, 2026-12-01).**

The inlining-attribute recovery (#818 to #821) turned `__attribute__((always_inline))` into `inline` in front of
definitions that already said `inline`, leaving a doubled keyword that Clang warns about. This reduces each one to
a single `inline`, keeping `static` where it was: 292 sites in 210 files under `src/` (`inline static inline` to
`static inline`, `inline inline` to `inline`). None were in `include/` or `drafts/`.

A duplicate specifier changes no code: `check.py --update` shows no `REGRESSION`, `DUPLICATE`, `RELOC` or build
failure and changes no function's status; `lost_matches.py` and `fakematch.py --base origin/main` report nothing
new.

**CFilePathStrId's pointer-copy tag moved to its one user, counted as a steering form (reflection-open) (#817, 2026-12-01).**

`CFilePathStrId`'s second copy constructor, the one taking the tag `UnkCopyByPointer`, is a matching device: it copies the other id's pointer instead of its base whole, which one function's bytes need. Its tag and its definition sat in the class, in reach of every generated reflection function that names `CFilePathStrId` (`refl_families.py --census`, first blocker "`CFilePathStrId`: `UnkCopyByPointer`", 196 functions). On the terms of #780 (`StrIdInline`):

- **Only one function needs it.** With the plain copy in `UnkInlineSoundDesc`'s constructor (`include/game/sound/UnkSoundDesc.h`), the 14 other functions that build a sound description (the inline ones, `fn_71009dae9c` and `CSoundManager_PlayPresetFromIdPath`, the function-local statics, `UnkSoundDesc::~UnkSoundDesc`, `fn_7101037bc0`) still match; only `fn_7100552af0` drops (18.9%, `KIND` control flow: the copied pointer is kept in a register where the original reloads it). Changing the plain copy itself to the pointer form loses 14 other matches (tried with `check.py`), so the device stays, for that one function.
- **Declared neutrally in the class.** `CFilePathStrId` now declares a constructor template, `template <class Tag> CFilePathStrId(Tag, const CFilePathStrId&)`, with no body and no tag type. The tag and its explicit specialization (the old body, unchanged) move to a new header, `include/game/sound/SoundPathCopyTag.h`, which only `src/game/UnkTU811/UnkTU811_PlaySound_l552af0.cpp` includes.
- **The description takes the tag only where it is passed.** `UnkInlineSoundDesc`'s constructor becomes `template <class... PathCopyTag> explicit UnkInlineSoundDesc(PathCopyTag... tag)`: with no argument it is the default constructor (the plain copy); `fn_7100552af0` builds `UnkInlineSoundDesc desc(base::global::UnkCopyByPointer{})`. The tag keeps its placeholder name (it is a device, not an engine type).
- **The steering form counts where it is used.** `tools/fakematch.py` gains the kind `tag`: an empty struct that is a parameter type of an explicit specialization (`template <>`) a header under `include/` defines picks a form; building it (`Tag()`, `Tag{}`) is a hit in the function it is in, and in a type of the file, in each function of the file that builds one (the same rule as `inlining`'s tags, which keep their kind). `header_tags()` now gives each tag its kind; `progress.STEERING` includes `tag`. Today the rule finds exactly one tag (`UnkCopyByPointer`) and one hit (`fn_7100552af0`). Tests in `tools/tests/test_fakematch.py` (`form_tags`, a `tag` hit beside an `inlining` one, the header's tag found, `tag` in `STEERING`).

No function is renamed or rebuilt in another form; every one of the 15 sound-description builders still matches (`trymatch.py`), and `check.py --update` loses nothing.

### Headline (`progress.py --quality`)

| | Matching and clean in form | Hand-written with a steering form |
|---|---|---|
| `main` | **21.85%**, 12,317 functions | 760 functions |
| this branch | **21.85%**, 12,316 functions | 761 functions |

One function less, a correction: `fn_7100552af0` matched only through the tag, which the tool did not see.

### Reflection sub-families (`refl_families.py --census`)

| Sub-family | `main` | this branch |
|---|---|---|
| `reflection-declared` | 4,117 functions | **4,172 functions** |
| `reflection-open` | 6,136 | 6,081 |

The 196 functions that stopped at the tag now stop further on (most at `CFunction::name`'s `UnkStrId`). The next first blockers: `name: UnkStrId` 602, `CBehavior: pad_0x10` 511 (#816 types it), `CCharClassComponent: pad_0x30` 510 (#815 types it), `CComponent: pad_0x30` 157, `CParams: pad_0x8` 128, `Empty: g_unk_7101d58d10` 113 (#805 names it). `UnkStrId` stays (the coordinator's call): it is the engine's `CStrId` with a second destructor form the bytes need, and `CFunction::name` must keep it (findings in the hand-back report).

### Gates

`verify.py --version 2.1.0`: PASS (`gen_classes`, `gen_lift`; `check.py --update` O 96,186 -> 96,186, 0 regressions; policy 0 problems; `decl_check`; `name_check`), on `main` 890de7680, then rebased on f7489f643 (where `main` itself fails one source, `CParams_Update_l989278.cpp`, so `compile` and `check` fail until `main` is fixed). After #805 merged, `main` (75b38b637) was merged in: the one conflicting line of `include/game/sound/UnkSoundDesc.h` is `path(tag..., g_empty_file_path_id)`; the 12 sources that include it all match under `trymatch.py`; `fakematch.py --list --kind tag` lists exactly one hit, `fn_7100552af0`; `check.py --update` O 96,237, 0 REGRESSION, DUPLICATE or RELOC lines, no status rows changed. `lost_matches.py`, `decl_check.py --strict`, `struct_check.py` (all `--base origin/main`), `fakematch.py --base origin/main` (one new hit: the `tag` in `fn_7100552af0`, the point of this change), `fakematch.py --unset --strict`, `rename.py --check`, `rename_global.py --check`, `gen_classes.py --check`, `gen_commands.py --check`, unit tests (1,761): pass.

**Name the empty CRntString and CFilePathStrId globals (reflection-open) (#805, 2026-12-01).**

Two empty-value globals that the `Empty()` accessors return now have names, through `tools/rename_global.py`
(`data/global_names.csv`, inferred). They follow `g_empty_str_id`, the empty `CStrId`:

- `g_unk_7101d58d10` becomes **`g_empty_rnt_string`**, the global empty `CRntString`
  (`CRntString::Empty()`, `base/global/CRntString.h`). Default strings are copied from it, a string id with
  no data reads as it, and paths pass it as their default modifiers. 30 uses in 23 files.
- `g_unk_7101d470e8` becomes **`g_empty_file_path_id`**, the global empty `CFilePathStrId`
  (`CFilePathStrId::Empty()`, `base/global/CFilePathStrId.h`). Default paths are copied from it. 133 uses in
  118 files. This one was the next `Empty` placeholder once the first was named.

Comments that cited either global by address now use its name. The generated sources keep the address
form (check.py resolves both through the table), and so does `tools/refl_attrs.py`, which looks the
globals up by address.

**behaviortree::CBehavior's members at +0x10..+0x2c (reflection-open) (#816, 2026-12-01).**

`behaviortree::CBehavior`'s bytes +0x10..+0x2c were `u8 pad_0x10[0x1c]` in its generated header. Four members now, through `data/class_members.csv` and `tools/gen_classes.py`:

| Offset | Member | Evidence |
|---|---|---|
| 0x10 | `void* field_0x10` | the constructor `fn_7100394a88` zeroes it; it is set through the node's vtable slot 0x48, which a composite passes on to its children. What it points to is not shown, so the name and the pointee stay placeholders. |
| 0x18 | `void* field_0x18` | zeroed by the constructor; set through slot 0x50; `CBehavior_LoadValue` reads the object's AI component at +0x240. That is past `CActor`'s reflected size (0x1b8), so it is not a plain `CActor`; the type is not shown. |
| 0x20 | `base::UnkRefCounted* field_0x20` | zeroed by the constructor; the destructor `fn_7100394ac8` drops its count (at +8) and deletes it through its vtable at zero: the tree's counted object (`include/base/UnkDestructors.h`, whose `UnkRefPtrAt<0x20>` already describes this destructor in `src/clones/`). Typed, still a placeholder type. |
| 0x28 | `s32 status` | the constructor sets 7; `CBehavior_AdvanceStatus` runs on the values 1 to 7. No enum is reflected for it, so it is an `s32`; the name is inferred. |

`gen_classes` spells two new types: `void*` (a pointer whose pointee no evidence shows) and `base::UnkRefCounted*` (forward-declared in the header, not included). The header gains the four offset assertions. No hand-written source defines `CBehavior`'s constructor or destructor (they are matched by address), so no code changes.

### What it moves

Nothing in `reflection-declared`, as expected: the 545 to 608 functions whose first blocker was `CBehavior: pad_0x10` now stop at `CBehavior: field_0x10` (555). Naming the two pointers needs their pointees' types.

| Sub-family (`refl_families.py --census`) | `main` (f7489f643) | this branch |
|---|---|---|
| `reflection-declared` | 4,117 functions | 4,117 functions |
| `reflection-open` | 6,136 | 6,136 |

Next first blockers on this branch: `name: UnkStrId` 593, `CBehavior: field_0x10` 555, `CCharClassComponent: pad_0x30` 519 (#815 types it), `CParams: pad_0x8` 128, `Empty: g_unk_7101d58d10` 118 (#805 names it), `CComponent: pad_0x30` 117.

### Generated output

`gen_reflection` on current `main` rewrites `src/reflection/CCutsceneComponent_SActorInfo.cpp` (the field `vctVisibilityPerTake` through its type object) and drops that type from `src/reflection/ReflectedTypes.h`; the same output as on #815's branch, in a separate commit; both forms match.

### Gates

`verify.py --version 2.1.0 --regen gen_classes,gen_reflection` on `main` f7489f643: `gen_classes` stable, and `check.py --update` fails only one source that `main` itself does not build (`src/game/CSamusAirMovementState/CParams/CParams_Update_l989278.cpp:173`, `UnkTrackRecord*` from a `CTrack*`), so the `check` job fails until `main` is fixed. `lost_matches.py`, `decl_check.py --strict`, `struct_check.py` (all `--base origin/main`), `fakematch.py --base origin/main` (no forms), `fakematch.py --unset --strict`, `rename.py --check`, `rename_global.py --check`, `gen_classes.py --check`, `gen_commands.py --check`, unit tests (1,711): pass.

`CComponent: pad_0x30` is not started.

**Match 17 near-miss drafts (cloud run) (#803, 2026-12-01).**

Before: 17 near-miss drafts sat in `drafts/` at 99%+ similarity, each one or two instructions off (mostly registers or operand order).

After: they match byte for byte with no RELOC lines (`tools/trymatch.py` on each file at its `src/` path) and move to `src/`, with their rows removed from `drafts/INDEX.csv`.

How: one agent per draft tried source-level changes. What worked, in short:
- 32-bit loop compares came from a u32 counter plus a moving destination pointer instead of indexing (`fn_71009d3128`, `fn_7100096c80`, `fn_7100018244`).
- Operand order of a compare came from casting through `void*`, a hand-built pool pointer, or comparing in the callee's own return type (`fn_7101178f24`, `fn_7101176214`, `fn_7100eec7d4`), or from loading both sides into locals (`fn_7100ac79d8`).
- `fn_71006e9384`: taking the blackboard address before the position read.
- `fn_7100ec4454`: the inlined helper writes its `nn::Result` through a pointer.
- Second wave: `fn_7100d35be4` (null check on `Find` before `Remove`), `fn_71008ca3f8` and `fn_7100a18e98` (operand order through a local), `fn_7100551b18` (result seeded from the pointer so the shared epilogue returns the zero; worth a comment), `fn_710094d5b4` (masked index read), `fn_710079c890` (u32 counter plus moving pointers), `fn_71001c5db4` (`skip != masked || skip` gives the bit test), `fn_71011531cc` (u32 index in the inlined find).
- `fn_71009d3128` also called a `CStrId` helper missing from the header; it now uses the header's `MoveConstruct`, which compiles to the same code. Five other drafts call the same missing helper and will not compile until that is fixed.

17 functions in all. Not matched in this run (left as they were): `fn_71004c7324`, `fn_7100da2100`, `fn_7100887d0c`, `fn_7101095fb0`, `fn_7100dcbd88`, `fn_7100b203ec`, `fn_71011b9a1c`, `fn_7100744e4c`, `fn_71004943b0`, `fn_71000fd308`, `fn_7100100170`, `fn_71000f9450` (one scheduling, register or branch-form difference each). `fn_7100073f48` matches only if its parameters are `bool`, but the header declares `u32`, so it was left for a decision.

This was a short cloud run with a partial setup: the full `tools/check.py` baseline, `decl_check.py` and progress numbers were not run here, so CI is the check.

**unit_try: build a draft inside its translation unit; fn_7100df19c0 matches beside its callee (#812, 2026-12-01).**

A draft is compiled alone. Some near-misses differ only because of what the original's unit held beside them: a
function-local static whose distance from its guard is the size of the unit's other statics (GlobalMerge, #644),
or a call the compiler treats differently only when the callee is defined in the same unit. `tools/unit_try.py
--version 2.1.0 <draft|address>` assembles the unit as the original compiled it and diffs the draft's functions
as trymatch.py does.

**How it assembles a unit.**
- The unit is tools/tu_map.py's. Its sources are those check.py's diff cache maps into it (by `fn_<addr>` text for a
  source the cache does not know yet), plus the draft and, with `--with-drafts`, the unit's other drafts. A sibling
  draft that no longer compiles is left out, with a note.
- Each source is compiled to unoptimised LLVM IR with its own flags (`-disable-llvm-passes`, so `// build-flags:`
  stays per source). Clang links the modules (`-mlink-bitcode-file`; there is no llvm-link in the Windows
  toolchain), and the merged module is compiled with buildcfg.py's flags. One source through this path gives the
  same object as compiling it directly.
- A function mapped outside the unit becomes a declaration, unless its source is mostly the unit's: that is how
  the unit-180 boundary that tu_map.py has off (#644) still assembles right.
- A function the draft defines replaces another source's definition of it.
- An inline helper with no address (linkonce or weak) stays each source's own, under a private name, as when the
  sources are compiled apart. Shared, the link keeps the first body it meets for everyone. That broke a draft whose
  destructor differs from another source's, and inlined into one source a constructor it only declares.
- A local class's member (`_ZZ<f>E...`) is not mapped to its function's address.
- The generated reflection sources' stand-ins for the unit's other statics (`refl_UnkStaticsUse_*`) are left out,
  since the real statics are present (`--keep-padding` keeps them).
- The link does not keep a source's order: it put a guard before its object. So definitions and globals are put
  back in each source's own order (a source that matches already holds the order its statics need). Another
  source's items go right after the last item whose address is not greater (`--order merge`; `address` and
  `link` are there to compare).

**What it reports.**
- The draft's functions, with KIND, SHAPE and RELOC lines.
- How many of the unit's functions are present (`-v` lists the missing ones, whose statics cannot be reproduced).
- GAINED and LOST lines: a unit function that matches here but is not `O` in data/functions/, or the reverse.
- `--minimal`: after a match, the fewest sources the match needs, which is where it should land.
- `--only ADDR`: judge one function of a multi-function source.

Compiles run in parallel (`--jobs`). Unit tests (`tools/tests/test_unit_try.py`, made-up modules, no compiler)
cover splitting a module into items, turning definitions into declarations, privatising inline helpers, the
owner of a static and its guard, the order of a made-up unit's statics (a draft's between two sources, a source
whose order is not its addresses, a guard the link put first), and source selection.

**Sanity.** On unit 180 (#644's), every function that matches alone still matches assembled. With the rules
above, the only LOST lines left across 65 drafts' units come from one of these:
- a generated reflection getter whose padding is left out (by design);
- a source that models the unit's statics block with a placeholder layout (`fn_7100e72680`, `fn_7100de8f78`);
- lifted or hand-written code into which a now-visible unit function is inlined where the original called it
  (`lifted_040`, `lifted_04d`, `UnkCallbackSetAssign.cpp`, `CFXComponent_ControlTrack_l14eeac.cpp`).

**permute: rewrites for one-instruction near-misses; --drafts FILE runs only that file (#813, 2026-12-01).**

`tools/permute.py` matched 0 of 308 registers-or-order drafts last week. Hand-matching about 320 near-miss drafts this week found most of them one instruction off: cmp operands swapped, `b.hs` against `b.hi` with a constant off by one, msub against madd, tbnz against cbnz, mvn against eor, the order of two tests, the block order of a switch. This gives the permuter rewrites aimed at those, a first pass that tries every one of them, and fixes `--drafts FILE`.

### `--drafts FILE` ran every draft

`--drafts` is a flag, so `--drafts drafts/x.cpp` took every `registers or order` row of `drafts/INDEX.csv` and the named file besides. Two workers hit it this week. With files named, `--drafts` now takes only those files' rows, whatever their difference (`FILE.cpp:ADDR` still means that one function). Tests: `tools/tests/test_permute.py`, `Targets`.

### Rewrites (`tools/dread/rewrites.py`, tests in `tools/tests/test_rewrites.py`)

Each one returns every text one change makes, so the search can try them all. They work on the repository's clang-format layout: a binary operator has a space on each side and a unary one has none. That is how they tell `a * b` from `*p` and `a < b` from `Foo<T>`, and how they find an operand of any form (a call, a group, a member chain) without a C++ parser.

- **commute**, **compare**: as before, but on operands of any form. The old regexes only took names and member chains.
- **bound**: `x < 5` as `x <= 4`, `x > 4` as `x >= 5`, with the constant on either side. It skips a constant that would go below zero, and floats.
- **negate**: `!x` as `x == 0` or `x ^ 1`, and back. It adds parentheses where the context needs them.
- **mulsub**: `a - b * c` as `a + b * -c`, and back. A difference as the last factor is turned round instead: `(m - n)` becomes `(n - m)`.
- **tests**: the two tests of an `&&` or `||` exchanged, only when neither one calls or writes anything.
- **retype**: a local's type stepped among bool, u8, u32, s32, u64 and s64 (tbnz against cbnz, mvn against eor).
- **compound**: `x |= e` as `x = x | e` or `x = e | x`, and back. It does not fold `x = x - a + b`.
- **stmts**: two adjacent statements exchanged where one spans lines (an `if` with its body or its else, a loop). It finds a statement's extent with or without braces.
- **arms**: two arms of an if/else-if chain on distinct values of one thing exchanged, or two case groups of a switch that each end in a jump. A last group that falls out of the switch gets a `break`.
- **switch**: an if/else-if chain on the values of one side-effect-free thing as a switch, and a switch whose groups end in jumps as a chain. Groups that declare locals get braces. It skips a chain whose arms hold a `break`, since the switch would change that break's target.
- **invert**: `if (c) {A} else {B}` as `if (!c) {B} else {A}`, with the condition negated in its simplest form (`a < b` gives `a >= b`; `!(c)` is tried too, for floats).
- **temp**: a local used once put back in its place, or a call or member read given a local of its own, named for the member it reads where that name is free.

Each keeps the behaviour where the text says enough to know it. Where it cannot tell (a retyped local, exchanged tests), the compiler decides, as the permuter's docstring already argues: a text that behaves otherwise cannot produce the original's bytes. A sweep over all 2296 draft bodies raised no exception.

### Search

- **First pass**: every text one change from the start, cheapest kinds first, before the random climb. A cost cache skips texts already compiled.
- **Inline helpers**: changes may also land in the file's `inline` helpers that the body calls, where an inlined difference often sits. `--write` writes a draft whose helper changed in full, and leaves a `src/` file alone with a note.
- **Worker errors**: an exception in a worker becomes a row of its own. A `StopIteration` raised in a worker ended `imap_unordered` early and silently, so a run reported `0 functions tried`. That happened twice here before it was found.

**Near-miss drafts r2: match fn_710079c890 and fn_7100744e4c (#794, 2026-12-01).**

Near-miss pass over the drafts at 0x71004e2104 to 0x710089a7c0 with similarity of 85% or more, closest first. Two drafts now match and move into `src/` (both absorbed with `tools/drafts.py absorb`, rows removed from `drafts/INDEX.csv`).

### Matched

| Address | Name | Bytes | What it needed |
|---|---|---|---|
| 0x710079c890 | fn_710079c890 (reserve of the collision-material dictionary) | 348 | The key-move loop written with the 64-bit index and the 32-bit count compare kept apart (`u64 j` beside `u32 i`, the old key walked by pointer), the form the matched reserves of `CRntSmallDictionary` already use. Now defined in the unit's file on the real `CRntSmallDictionary<UnkStrIdMember, u32>` members, in place of its forward declaration; the draft's private copy of the dictionary layout and allocator is gone. |
| 0x7100744e4c | fn_7100744e4c (unit 1159 element update) | 356 | The run test reads as "named specially, or inherits visibility from the parent (always with no parent)": an `inherited` flag computed first, then `special \|\| inherited`. The original's jump into the `orr` with a known-zero register is AArch64's redundant-copy elimination of that flag's `false`. New file `src/game/UnkTU1159/UnkTU1159_ElementUpdate_l744e4c.cpp`. Its caller in unit 2560 already declared it on an opaque `UnkBBElement_b218`, so that type moves to a header of its own, `include/game/UnkBBElement_b218.h`, with the members the update reads (destructor label unchanged); unit 2560's file includes it and still matches 11/11. The draft's offset cast for the render byte at +0x22 was not needed. |

Total: 2 functions, 704 bytes.

### Tried, not matched (left as drafts)

- 0x7100662110, 0x7100741aa8 (already matching, held on declarations): the callers declare them with other self types and, for 0x7100662110, without the forwarded argument; reconciling needs casts at the callers or a shared header, so left.
- 0x7100887d0c: the last `fadd` of the z lerp keeps its operands swapped whichever source order is written (both orders give the same code).
- 0x71006e9384, 0x71006bb2c4, 0x710070dc8c, 0x71006314b4: registers or scheduling only (w8/w9 for one constant; cmp operand order; one load against one move; the z multiply scheduled before the x/y store). No source change moved them.
- 0x71007d5cb4: the kind choice's block order (default as the fall-through) did not come out of any switch or if-chain ordering tried (12 variants); a pointer-returning form becomes `csel`.
- 0x7100859c30: the two tests after the charge compare (charged, owner) stay in the other order with nested, flattened and helper forms.
- 0x71005caa1c: assigning the 0x14 flags before the 0x10 word gives the original's store widths (no 8-byte merge) but in another order (95.6%); the draft keeps its 97.3% text.
- 0x71005c042c: the two guarded statics sit at the original's guard +0x4c/+0x50 in the unit's .bss; our object places them right after the guards, so the immediates differ. Not a source difference.
- 0x710077ded0: needs an empty barrier for a reload of the target's object; stack-slot sharing of the mode argument also differs. Steering form, left.
- 0x710050cd98: the final call is a tail call in the original because the callees that take `&id` are in the same unit (their capture attributes are inferred there); not reproducible from a separate file.
- 0x71006fda48: the flagged branch's compare is `dist <= limit` (cset ls, not le); with that fix the compare is merged with the earlier one and the order changes (85%); the draft stays as it was.
- 0x71007e3c88: reading the open flag inside the conditions, or nesting the tests, changes the block structure much more (6 to 13%).

**CCharClassComponent's table of entries as a CRntVector member (reflection-open) (#815, 2026-12-01).**

`CCharClassComponent`'s 0x28 bytes at +0x30 were `u8 pad_0x30[0x28]` in its generated header. They are one `CRntVector` of 0x98-byte entries:

- the constructor `fn_71011acd10` builds it (data +0x30, count +0x38, capacity +0x3c, step 10, grow on access, flags 5, the default allocator at +0x50);
- the destructor `fn_71011acd74` destroys each entry with `fn_71011ad580` and frees the array;
- `fn_71011acf1c` (src/game/CCharClassComponent/CCharClassComponent_Read_ovb0127.cpp) reads a count, then that many entries into it, through `fn_71011ad054` (reserve);
- the size fits: 0x30 + 0x28 = 0x58, the class's reflected size.

So `data/class_members.csv` gains `CCharClassComponent::entries` (`base::global::CRntVector<UnkCharClassEntry_ovb0127>`, name inferred), and `tools/gen_classes.py` spells that type (0x28 bytes, aligned 8, header `game/UnkCharClassEntry.h`). The entry type moves from the reader's source into that new header, unchanged, and the reader and `fn_71011ad580`'s source (src/game/UnkTU2742/UnkTU2742_CharEntry_ovb0216.cpp, which only forward-declared it) include it. Its name stays a placeholder: no string, RTTI or reflection names the entry (`fn_71011ad580` shows a string id, an owned property bag and a command in it).

`include/reflected/CCharClassComponent.h` is regenerated with the member and its offset assertion; nothing else in `include/reflected/` changes (`src/reflection/`: see "Generated output").

### What it moves

Nothing in `reflection-declared`, as expected: the member's type names the placeholder entry, so the 501 functions whose first blocker was `CCharClassComponent: pad_0x30` now stop at `entries: UnkCharClassEntry_ovb0127` (or, through the census's order, at the next placeholder in reach). Naming the entry type would free them; nothing names it yet.

| Sub-family (`refl_families.py --census`) | `main` (f7489f643) | this branch |
|---|---|---|
| `reflection-declared` | 4,117 functions | 4,117 functions |
| `reflection-open` | 6,136 | 6,136 |

First blockers, `main` -> this branch: `CBehavior: pad_0x10` 608 -> 545, `name: UnkStrId` 593 -> 593, `CCharClassComponent: pad_0x30` 501 -> `CCharClassComponent: UnkCharClassEntry_ovb0127` 505, `CParams: pad_0x8` 128 -> 128, `CComponent: pad_0x30` -> 115, `CFilter: pad_0x8` 112 -> 112, `Empty: g_unk_7101d58d10` 112 -> 111 (#805 names it). The census's order changes which blocker comes first for a few dozen functions; the open set is the same.

### Generated output

`gen_reflection` on current `main` rewrites `src/reflection/CCutsceneComponent_SActorInfo.cpp` (the field `vctVisibilityPerTake` through its type object instead of `DREAD_REFLECTED_FIELD_OF`) and drops that type from `src/reflection/ReflectedTypes.h`: the same output on this branch and on an unrelated one (`claude/refl-behavior-members`), twice; both forms match. It is a separate commit.

### Gates

`verify.py --version 2.1.0 --regen gen_classes,gen_reflection`, twice: first pass PASS (O 96,186 -> 96,186, 0 regressions, before main moved); second pass on `main` f7489f643: `gen_classes` 0 headers written, `gen_reflection` the same output, and `check.py --update` fails one source that `main` itself does not build (`src/game/CSamusAirMovementState/CParams/CParams_Update_l989278.cpp:173`, `UnkTrackRecord*` from a `CTrack*`, from #782 and #800 crossing), so this PR's `check` job fails until `main` is fixed. `lost_matches.py`, `decl_check.py --strict`, `struct_check.py` (all `--base origin/main`), `fakematch.py --base origin/main` (no forms), `fakematch.py --unset --strict`, `rename.py --check`, `rename_global.py --check`, `gen_classes.py --check`, `gen_commands.py --check`, unit tests (1,711): pass.

**Take out inlining attributes that change nothing (4/4): src/game GUI to sound (#821, 2026-12-01).**

Recovery after #810, part 4 of 4: the inlining attributes that change nothing, taken out of 253 sources under `src/game/` (`GUI/CHUD` to `sound`). The tool, the method, the attributes that stay and why are in #818 (part 1). This part does not depend on it: each file stands alone.

Every attribute that went was proven by `fakematch.py --unneeded-inlining` (#818). The tool compiles the file without the attribute and compares every function of the object, bytes and relocation targets. An `always_inline` on a helper at the file's own scope becomes `inline`, so the helper still counts as an inline helper to #810's scan. Attributes stay in two cases even when they are not needed:
- inside a type that another file also defines, so the copies stay identical;
- on `fn_71000e0524`, `fn_7100eeac18`, `fn_710112d438` and `fn_71005bdf1c`, where the attribute hides an existing declaration mismatch from `decl_check`.

**Take out inlining attributes that change nothing (3/4): src/game CEnvironmentData to GUI (#820, 2026-12-01).**

Recovery after #810, part 3 of 4: the inlining attributes that change nothing, taken out of 253 sources under `src/game/` (`CEnvironmentData` to `GUI/CGlobalMapComposition`). The tool, the method, the attributes that stay and why are in #818 (part 1). This part does not depend on it: each file stands alone.

Every attribute that went was proven by `fakematch.py --unneeded-inlining` (#818). The tool compiles the file without the attribute and compares every function of the object, bytes and relocation targets. An `always_inline` on a helper at the file's own scope becomes `inline`, so the helper still counts as an inline helper to #810's scan. Attributes stay where they are not needed only inside a type that another file also defines, so the copies stay identical.

**Near-miss drafts 0x71008c5ad0-0x7100da2100: eight matched, one held (#807, 2026-12-01).**

Near-miss drafts (similarity 85% or more, `drafts/INDEX.csv`) at 0x71008c5ad0 to 0x7100da2100, worked closest first. Eight of them now match byte for byte and move from `drafts/` to `src/` (`tools/drafts.py promote`, or by hand with the same checks for the last two), with their rows taken out of `drafts/INDEX.csv`. A ninth matches but stays in `drafts/`, held on its caller's declaration.

### Matched and moved to `src/` (8 functions, 3,756 bytes)

| Address | Size | Where | What it needed |
|---|---|---|---|
| 0x71009e9390 | 236 | `src/game/UnkTU1501/` (CSamusMovement's unit) | The 8 bytes at +0x5450 are two floats, a push timer and its direction, not one u64. Clearing them as two f32 stores lets the constant base be hoisted the way the original does it. The game manager's slow-motion bytes are read through `UnkSlomoFlags`, as the matched animation and movement sources do. The draft was cut down to this one function (its two neighbours are already in `src/`). |
| 0x7100d35be4 | 280 | `src/game/logic/collision/CBroadphaseObject/` | The list's `Remove` helper returns at once when given no node, so a failed `Find` goes straight to the return. |
| 0x71008ca3f8 | 348 | `src/game/CDoorCentralUnitLifeComponent/` | The hit's source is read into a local before the impact test, and the test compares the kind's id with the source's id, in that order. |
| 0x7100a214fc | 324 | `src/game/CSynchronizedBlockCameraCtrl/` | The player test collects its answer in a `bool` and returns once. With early returns the null-player path shares the other false returns' block. |
| 0x71009459b8 | 840 | `src/game/UnkTU1428/` | `fn_7100105ebc` takes the position by `const CVector3D&`, so `GetPosition()` is passed as a temporary after the sound is looked up (the note's suggestion). |
| 0x7100942e14 | 772 | `src/game/UnkTU1428/` | In each branch the direction value (the side of the normal, or the +0x2554 and +0x2310 floats) is read before the turns are computed. The side is written `-(dy * nx) + dx * ny`, which keeps the original's multiply order. |
| 0x7100a0e310 | 612 | `src/game/CBreakableTileGroupSonarTargetComponent/` | Three changes: the tile centre is built as a vector before the subtraction, the range test is `!(d <= r2)`, and the marker owner global is read before the two callbacks are built. |
| 0x7100b1e1f4 | 344 | `src/game/UnkTU1674/` | The bucket index (`key % capacity`) is computed into a local before the bucket array is loaded, at both lookups. |

### Matched, held in `drafts/`

- 0x7100d36688 (260 bytes, CCollider's copy constructor) matches once the list member's vtable is set before its count and ends are cleared, which is the constructor's order. `promote` holds it because `src/game/UnkUnit2177/UnkObj188Vector_b43.cpp` declares it with `UnkObj188_b43a3*` (and `include/game/UnkElem188.h` as a move constructor). The row is regraded to `match` and its note records the hold.

### Tried and not matched (left in `drafts/`)

- **Registers or scheduling only, no source change found:** 0x710094d5b4 (the draft also relies on a union and `always_inline`), 0x710096b334 (fmul operand order is canonicalised whatever the source order), 0x7100a0ea54 (probe point store order), 0x710097c53c (reach register), 0x7100d88ba0, 0x7100c090cc (CRntVector growth with a `for (;;)` trap), 0x7100ac79d8 (cmp operand order; hoisting the target changes the loop), 0x710093ed64 (every order of the four locals tried), 0x7100906110, 0x7100a064c4, 0x71009da588, 0x7100b06c00, 0x7100d36b5c, 0x7100c7edec, 0x7100b203ec, 0x7100da2100, 0x71008d1604, 0x7100b72b30, 0x7100a04768, 0x7100ae11b4.
- **Store or stack-slot layout:** 0x710099bf20 and 0x7100a48de8 (the original keeps every argument in its own stack slot; ours merges slots whose lifetimes do not overlap), 0x7100978aa8 (zero stores are merged with the matrix clear whatever the order), 0x710094aab8, 0x7100ac82c0, 0x71009f3bf8, 0x71009d16c4, 0x71008e9368.
- **Conditions and control flow:** 0x7100b4c684 (loop guard `i > 8` becomes `== 10` without the draft's barrier), 0x7100945008 (x/y and z near-zero tests come out in opposite orders), 0x7100a7c8e8 (switch lowering tests 0 first even as an if-chain), 0x7100a862b0 (the false returns share one block).
- **Improved, still a draft:** 0x710093fab8 went from 91.7% to 94.4% with the same position-by-reference callee and an ordered `volume <= 0` test. Only the pitch clamp is left: the original branches where ours uses `fcsel`. 0x7100973f30 becomes registers-only as a pointer loop, but `permute.py` found no match, so the draft is unchanged.
- **Do not build any more** (they use `CStrId` members that have since changed): 0x7100d9b3e0, 0x71009d3128.
- **Not attempted, out of scope:** 0x71009f5d50 needs the shared `fn_71009f5d50` declaration reconciled with `UnkShockWavePoolMember`, which touches two other files.

### Gates (run once on this branch)

`decl_check.py --strict --base origin/main`: PASS, nothing new. `struct_check.py --base origin/main`: PASS. `fakematch.py --base origin/main`: no forms; an untyped `memset` in fn_71009e9390 became a loop and still matches. `fakematch.py --unset --strict`: PASS. `rename.py --check`: 0 problems. Tool unit tests: 1655 OK. `check.py` was not run locally because other workers hold its lock; CI runs it.

**Take out inlining attributes that change nothing (2/4): src/game CAIComponent to CEnvironmentData (#819, 2026-12-01).**

Recovery after #810, part 2 of 4: the inlining attributes that change nothing, taken out of 253 sources under `src/game/` (`CAIComponent` to `CEnvironmentData`). The tool, the method, the attributes that stay and why are in #818 (part 1). This part does not depend on it: each file stands alone.

Every attribute that went was proven by `fakematch.py --unneeded-inlining` (#818). The tool compiles the file without the attribute and compares every function of the object, bytes and relocation targets. An `always_inline` on a helper at the file's own scope becomes `inline`, so the helper still counts as an inline helper to #810's scan. Attributes stay in two cases even when they are not needed:
- inside a type that another file also defines, so the copies stay identical;
- on `fn_7100719444`, whose attribute hides an existing declaration mismatch from `decl_check`.

**Near misses r1: match fn_71001f1ab4 (scene group item lookup) (#791, 2026-12-01).**

Near-miss pass over the drafts at 0x7100003480 to 0x71004e1d14 with similarity 85% or more (106 drafts),
closest first, time-boxed to 75 minutes.

### Matched (1 function, 236 bytes)

| Address | Name | Bytes | What it needed |
|---|---|---|---|
| 0x71001f1ab4 | fn_71001f1ab4 | 236 | The draft already compiled to the original's instructions; its one wrong reference was the assert's file string, written with an unescaped backslash (`"..\B..."`). Escaped, it matches. Promote then held it: the callee fn_71001f9e34 is defined in `src/game/UnkSceneGroupItem.cpp` taking a `UnkSceneGroupItem`, a scene and a bool. The draft's key and entry type (`u64`, `u64`, `s32`, 0x18 bytes) is that item, and its cursor's first word and byte are the scene and the flag. So the draft now uses `UnkSceneGroupItem` and passes `scene` and `flag`. In `include/engine/UnkSceneGroupItem.h`, `pad_0x8` becomes `u64 field_0x8` and `field_0x10` becomes `s32` (this function orders items by a signed compare of it). fn_71001f9e34's declaration moves into that header from `src/engine/scene/CScene.cpp`, so it is declared once. The other users (fn_71001f9e34, CScene.cpp, UnkSceneKeySetContains.cpp) still match. |

### Tried and not matched (left as drafts, unchanged)

- 0x7100018244 and 0x7100096c80 (keyed-array reserves, CAsset / CClass): one instruction. With a `u32` key index the
  only difference left is the key loop's bound compare: the original compares the low 32 bits of a 64-bit counter
  (`cmp w, w`), ours compares 64 bits. That is the same as the existing minor `fn_7100017948` in
  `src/base/UnkAssetRecordMap.cpp`. `s32`/`u64`/`s64` counters, `!=` and indexed forms do not help. A `u64` counter
  truncated in the compare gets the 32-bit compare but with the operands swapped. equiv_test on 0x7100018244 with the
  `u32` index is inconclusive (93% coverage). Permute (1500 tries) finds nothing.
- 0x71004943b0 (deflector shield): `mvn` against `eor #1` on the negated fn_710049cbd8 result. Four negation forms
  (if/return, a bool local, `== false`, `^ true`) change nothing.
- 0x7100100170, 0x71000fd308, 0x71000fc18c, 0x71000fc3c0 (UnkTU99): the flag `g_unk_7108b6ab60` is tested with
  `tbz #0` in the original. Writing `& 1` (as in src/) or `__builtin_expect(... & 1, 1)` changes the block layout and
  loses 40 to 90 points. These drafts also carry unions, barriers and always_inline, so they would not count anyway.
- 0x71001c5db4 (UnkTU258): `tbnz #0` against `cbnz` on the or of two bools. Swapped operands, `||`, split negations
  and folding the null test into one condition do not help.
- 0x7100371808 (CSetEndAnimAction): both empty-id compares have their operands swapped. Operand order and `!(==)`
  forms do not help. equiv_test is inconclusive (a local static guard has no address in the original).
- 0x71003b5d1c (CAutclastChargeAttack): `csel ... pl` against `mi` on the tunable pick. Four ternary/if forms do not help.
- 0x71001f9e8c (UnkTU277): `cbz` on the stored and-ed flag against our `tbz`. Bool types and a shared test after the
  branches do not help (the shared test breaks the control flow).
- 0x7100126418 (malloc): the operands of the final two fadds are swapped. Reordering the source sum does not help
  (it is canonicalised).
- 0x71004c7324, 0x71002a07a4, 0x7100216b00, 0x71001d70b8, 0x7100079fb0, 0x7100003480: scheduling or register choice
  (loop add/subs order, entry copies, zero constants). Permute with scopes (1500 tries) finds nothing for 0x71004c7324.
- Skipped: 0x7100125a64 (its caller `src/game/UnkTU2568/UnkNavMeshManager.cpp` declares it on `Vec2_ebfa7c`, a wider
  type change than fits here), 0x7100494c9c (the bool return problem in its note), 0x7100073f48 (needs unions).

### Gates

decl_check --strict, struct_check, fakematch (no new forms), fakematch --unset --strict, rename --check, and the
tool unit tests were run on the branch. check.py was not run (CI runs it).

**Take out inlining attributes that change nothing (1/4): tool, operator= fix, headers and units outside src/game (#818, 2026-12-01).**

Recovery after #810 (owner, 2026-12-01: "Merge, then recover"), part 1 of 4. #810 counts a steering form in an inline helper against every caller, and most of the 2,255 `inlining` hits were attributes on helpers that Clang inlines anyway. An attribute that changes nothing is not steering; taking it out makes its callers clean in form honestly.

**Tool: `fakematch.py --unneeded-inlining [--write] [--list] [PATH...]`.** For each `always_inline`, `noinline` or `flatten` attribute (`__attribute__((...))` or `[[gnu::...]]`), it takes the attribute out of a scratch edit of the file, compiles, and compares every function of the object (bytes and what each relocation names, `drafts.code_digest`) with what it was. For a header under `src/`, every source that includes it (transitively) is compiled and compared. All of a file's attributes are tried together first, then one at a time from the bottom. An `always_inline` on a declaration with no `inline` gets a second try with `inline` in its place (Clang's ordinary hint, which is not a command). For a function at the file's own scope, `inline` is tried first, so the helper stays an inline helper to #810's scan. With `--write`, whatever leaves every object unchanged is kept. It needs the compiler, not the dump. The edit is unit-tested on made-up text (`InliningRemoval`): it finds attributes outside comments, drops a line the attribute stood alone on, handles a trailing attribute, moves continuation lines aligned under the open `(`, and applies the `inline` hint.

**Over-count fix (#810's `operator=`).** An assignment calls a helper `operator=` only when the assigned name is declared with the helper's own type or an exact alias of it (`aliases_of`: `using X = T;`, `typedef const T X;`). A carrier that holds or contains it no longer counts (`typedef Vector<T> Ts;`). Tested with the `fn_71002cd5ec` shape: `*v = ...` on a `CRntVector<UnkElement>*` is the vector's assignment, not the element's. On its own this fix moves 8 functions.

**Applied here:** to every unit outside `src/game/`, plus the 7 headers under `src/game/` (233 sources and headers). That includes `InitHeaderIds` and the other seven `always_inline` helpers of `src/game_5821e4/UnkStaticInit.h`, which have 199 includers, and the 14 of `src/game_s7/UnkStaticInitS7.h`. Parts 2 to 4 cover the rest of `src/game/`.

Whole tree (all four parts), 2,302 attributes:
- 1,848 not needed (removed) and 96 replaced by `inline` in the first pass;
- 358 needed: 196 `always_inline`, 154 `flatten`, 8 `noinline`. Each one changes some function's code without it (`--list` names the first function that changes). Most `flatten` keep a shared container method from `include/` inlined (`CRntVector::GrowAt`, `Reserve`, `EmplaceBack`, `operator=`), and no file-local form reaches it. The `always_inline` that are kept sit on helpers already declared `inline`, where the hint is not enough. The tool tries `inline` for every attribute that lacks it, so those were looked at once. Anything better means a smaller or split helper, which is hand work per function.
- Kept on purpose, although not needed:
  - edits inside a type that other files also define (52 hunks), so the copies stay identical (struct_check);
  - 11 definitions whose attribute had hidden an existing declaration mismatch from `decl_check`: `fn_71000875d0`, `fn_71000e0524`, `fn_71006cae2c`, `fn_710070d188`, `fn_7100719444`, `fn_7100c7ce14`, `fn_7100dfb050`, `fn_7100eeac18`, `fn_71010396a8`, `fn_710103a414`, `fn_710112d438`. Removing the attribute lets `decl_check` see each one, and the declarations need fixing first.

**sib-cloud-a: 5 sibling-slot matches (2 to 3 KB) and 35 drafts (#797, 2026-12-01).**

Before: 60 status-U functions that share a vtable slot with an already matched hand-written function had never been tried (one of 888 bytes, 59 of 2,004 to 2,980 bytes).

After: 5 of them match and are in `src/`; 35 of the rest are filed under `drafts/` with graded `drafts/INDEX.csv` rows (`from` = `sib-cloud-a`).

Matches:
- 0x7100a69c70, CAccessPointCommanderComponent update (was a 94.9% draft; the request half of the inlined movement-state code reads its id back from the value it just stored).
- 0x71006e640c, UnkTU1102 grow (was a 99.1% registers-only draft; the table's grow step is a `u32`, not a `u64`).
- 0x710033e688, CAbilitySpeedBooster stop.
- 0x71005baa34, UnkTU883 destructor.
- 0x7100b38a78, GUI map menu controller destructor.

How: `tools/vtables.py` slots, pool = U, no INDEX row, a hand-written O sibling in the same family and slot. A first pass of Sonnet lean workers on 37 functions matched none. A second pass of Opus lean workers (4 graded runs each) took the two closest near misses and the 23 queued functions of 2,376 to 2,980 bytes, and matched 5 of those 25.

Also in this PR, to keep CI green after merging main: the two new files follow main's `game_s2/UnkWeakHandle.h` to `WeakHandle.h` rename, and ten symbols the new files shared with existing ones moved into their unit headers (two by hand into `CAbilitySpeedBooster.h` and `CHydrogigaAttack.h`, six with `tools/decl_plan.py` and `tools/hub_migrate.py`).

Not filed yet: the best versions of the 20 Opus non-matches (0.3% to 95%) are only in the local lean workspace, not in `drafts/`. Closest: 0x71011807ec (95.7%, static offsets) and 0x7100aadd60 (94.9%, one missing 0x10 stack slot).

**Fix the build: read the jump-to-fall track through CTrack (#814, 2026-12-01).**

`origin/main` did not build: #782 typed `UnkTrackQuery::result` as `base::global::timeline::CTrack*`, and
#800 landed a new reader in `src/game/CSamusAirMovementState/CParams/CParams_Update_l989278.cpp` that still
took it as `UnkTrackRecord*`. The queried class, `CCharClassTweakJumpToFallAction` (a
`CCharClassTweakActionBaseTrack`), has no generated declaration, so the reader casts to the reduced
`UnkTrackRecord` and reads its `sAction`, as #782 does for the other undeclared track classes.

The file's function keeps its status under `trymatch`, and every other user of `UnkTrackQuery` still builds
and keeps its status. No other `UnkTrackRecord*` is initialised from a query result in the tree.

`check.py --update` and the data rows it refreshes follow in a second commit.

**tools/idiom.py: find matched code that has a near miss's instructions; fn_7100100628 matches (#811, 2026-12-01).**

**`tools/idiom.py`: find the matched function whose original code has the instruction a near miss gets wrong.**
A near-miss draft usually differs from the original in one instruction choice (a bit test for a compare with
zero, msub for madd, swapped operands, mvn for eor with 1, a compare constant off by one). Some function that
already matches almost always compiles to the same few instructions from similar logic; this shows it instead
of leaving the spelling to guesswork.

- Builds the draft as `trymatch.py` does and aligns each function that does not match with the original
  (register classes, struct offsets blanked). Differing stretches come from the alignment; inside the aligned
  parts, an instruction counts as differing when it reads its registers from other instructions than the
  original's (a swapped operand pair, a value taken from another copy), so pure register allocation is not
  reported.
- For each stretch it takes the original's instructions plus two on each side, abstracted, and searches the
  original code of every `O` function: level 1 (register classes, struct offsets and address fields blanked,
  other immediates kept), then level 2 (all immediates blanked), then narrower windows. Hits are ranked by
  whether they also have the original's register pattern (registers renamed in order of first use) and exact
  offsets, then hand-written over generated sources.
- Each hit is printed with its source file and the source lines that produced the window: the file is built
  once more with `-gline-tables-only` into `build/idiom/` and read through `llvm-objdump -l` (lines of an
  inlined helper show with the header they are in). The build is checked to still match; otherwise it says the
  lines are approximate.
- The corpus (all `O` functions, about 96k) is indexed once into `build/idiom/<version>/index.pkl` (about 30
  seconds; one string per level so `str.find` does the search) and brought up to date when `data/functions/`
  gains matches. Sources come from `check.py`'s diff cache. A query takes a few seconds plus one compile per
  hit shown. Everything printed is terminal output only.
- Unit tests on made-up instruction streams (`tools/tests/test_idiom.py`): abstraction, the register-source
  comparison (a swapped compare far from its definitions is found, a consistent renaming is not), windows,
  search across levels and function boundaries, ranking, the objdump line parser.

**Results on 15 near-miss drafts of this week.** One match, one moved from operations to registers only.

| Draft | Difference | What the tool showed | Outcome |
|---|---|---|---|
| 0x7100100628 | two float selects with swapped arms | clamps written `v <= lo ? lo : (v >= hi ? hi : v)` (fn_710020974c, fn_7100746460, fn_71000f4d98) | **matches** with one `Clamp` helper for both clamps; promoted (`drafts.py promote`), then moved beside its sibling fn_7100100734 in `src/game/UnkTU99/UnkTU99_SoundVoices_ovb0184.cpp`, whose declarations it shares (12/12 there match) |
| 0x7100f14b90 | multiply-subtract versus multiply-add | the seconds of a time as a remainder in fn_7100081040 | same instructions now (registers only); the format string's address is scheduled earlier than in the original, and `permute.py` (1500 tries) finds nothing closer |
| 0x71004943b0 | mvn versus eor with 1 | 11 matched functions with the same window; the closest, CGooplotJumpAttack_CanStart, keeps the result in a u32 | six spellings tried, no change |
| 0x71000fd308, 0x7100100170 | bit test versus compare with zero on g_unk_7108b6ab60 | fn_71000fd2a4 tests the flag as `flag & 1` under `__builtin_expect` | the bit test comes out right, but the block order flips (and with the hint the function shrink-wraps); not matched |
| 0x7100e19f84 | compare with 1 and higher versus compare with 2 and higher-or-same | the same range test written `(u32)(x - 3) > 1` in fn_7100330c3c | five spellings tried, the compare stays as it was |
| 0x7101178f24 | compare operands swapped | fn_71009e13b4 has the identical expression | so the spelling is not the cause; left |
| 0x71009e9390 | store through a sub-object pointer | the sibling Reset in the same unit writes through a pointer to a block of fields | needs a sub-structure in the layout; not tried |
| 0x710099bf20 | stack slots of two locals | the send helper declares the mask beside its use | all 24 declaration orders tried; no match |
| 0x7101178564, 0x7100126418 | commutative operand order | shape-only hits | spellings tried, no change |
| 0x71001c5db4, 0x71001f9e8c, 0x71000f9450 | bit test versus compare with zero on a bool | exact-pattern hits, mostly `&&` chains and bool parameters | a few spellings each, no match |
| 0x71003b5d1c | select condition | no matched function has the window | — |

What it does well: an instruction choice that matched code makes from a recognisable expression (clamps,
remainders, range tests, `!` of a call) is found in seconds with the source line beside it, often in the same
unit. What it cannot do: tell why a known spelling does not transfer when the difference comes from block
layout, scheduling or commutative operand canonicalisation; those stay permuter work.

**sib-cloud-b: match 14 sibling functions (1,000-1,500 bytes), file 20 drafts (#800, 2026-12-01).**

Before: 34 functions of 1,000 to 1,500 bytes had no source and no draft, although each one shares a vtable family and slot with an already matched function.

After: 14 of them match byte for byte (8 in the first pass and 6 more from a second pass on the drafts). The other 20 are filed under drafts/ with INDEX rows tagged `sib-cloud-b`, and 11 of those improved in the second pass.

How: the lean batch kit ran as coordinator with a budget of 4 graded attempts per function, giving each worker the matched sibling as its reference. The coordinator fixed four drafts by hand from the workers' notes, and one of those fixes (CHydrogigaPolypsAttack Update) became a match.

Matched: UnkTU1444 Update (0x7100974044), CCustomMarkersDialog Open (0x7100afda88), CChozoCommanderZeroLaserAttack Update (0x7100443eac), CHydrogigaPolypsAttack Update (0x71005b55d4), CElevatorUsableComponent EndUse (0x7100a82124), CSamusAirMovementState CParams Update (0x7100989278), CHUD destructor (0x71011df8b8) and UnkTU1698 PopUps (0x7100b4fff4).

Second-pass matches: 0x71006e83dc, 0x71003cbed0, 0x7100645c4c, 0x71004cb680, 0x7100572ba4 and 0x710045043c.

This branch also merges main and follows its rename of game_s2/UnkWeakHandle.h to WeakHandle.h, which had broken the port sweep for the CHUD destructor.

Things for a reviewer to look at:
- **Declarations:** the 27 functions and globals the new files declared locally, which another file already declared, now each have one declaration in a shared unit header (22 moved with decl_plan.py and hub_migrate.py, 5 by hand). After the later merge of main, CopyMatrixWithoutTranslation moved into include/base/UnkMatrix44Words.h the same way. check.py stayed clean through every move.
- fn_7100572ba4 keeps an anonymous union around one member that it inherited from its draft. Removing the union changed the frame and dropped the match, so it may need a cleaner layout later.
- CHydrogigaPolypsAttack Update matches with a `switch` on a bool, with the default case before `case false`. It reads oddly, but it is the only form that gave the original's branch order.
- CHUD destructor: the constructor file (fn_71011df648.cpp) treats +0x398..0x3e0 as 9 plain pointers, but the destructor shows that range is three listeners. That needs reconciling in a later header pass.
- Several new files still declare fields locally where a header could carry them, such as UnkGameManager +0x430 and UnkGameManagerIdTable +0x1568.
- Process notes: one worker compiled outside try.py between graded attempts, and one wasted an attempt. Nothing outside src/, drafts/ and data/functions/ was committed.

**Type the track query's result as CTrack and read the queried class's members (#782, 2026-12-01).**

The track query `fn_710117b08c` stores the track it found in `UnkTrackQuery::result`. That track is a
`base::global::timeline::CTrack` (declared by `gen_classes` in `include/reflected/`, members `cls`,
`start`, `end` from PR #734) of the class the query asked for, so what sits at +0x18 depends on that
class. `result` is now typed `CTrack*`, and each caller casts it down (`static_cast`, no offset) to
the class it queried and reads that class's reflected member. The shared `UnkTrackRecord` view (a
range and a string id) goes; nothing else in `include/` changes.

Every function in every touched file keeps its status under `trymatch` (each file was built and
diffed after its change; no function changed between matching and not matching).

### Files converted (29)

Read `start`/`end` from `CTrack`:
- `CChozoWarriorXUltimateGrabAttack/fn_710048a474.cpp`, `CSamusStandMovementState/CParams/CParams_Morph_ovb0103.cpp`,
  `game_s2/fn_7100352240.cpp`

Cast to the queried class and read its member (the private view, where there was one, is deleted):
- `CAttack_Entries_ovb0086` (`CCharClassSetAnimStateTrack::sAnimState`)
- `CBombGun_CanFire_ovo0308` (`CCharClassTweakBombCharClassTrack::sCharClass`)
- `CChozoWarriorAIComponent_Request_ovb0099` (`CCharClassTweakShinesparkImpactActionTrack::sAction`)
- `CGun_Toggle_A5_b64` (`CCharClassAddWeaponTimelineSuffixTrack::sSuffix`)
- `CHydrogigaAttack_Send_b57` (`CCharClassHydrogigaCancelAttackActionTrack::sCancelAction`)
- `CParams_Slide_ovb0004` (`CCharClassFloorSlideAirMorphBallTransitionTrack::sAction`)
- `CScorpiusDefensiveSpikeBallPrickAttack_Update_ovb0116` (`CCharClassOverrideSamusMeleeActionTrack::sMeleeAction`)
- `UnkTU1444_Start_l97176c` (`CCharClassToSmartLinkTrack::sAction`)
- `game_hi/fn_7101105e44` (`CCharClassDamageSourcesTrack::sDamageSourcesMask`)
- `CAbilityGhostAura_TryStart_l30ba88` (`CCharClassIgnoreGhostAuraTrack::bCancelAbility`; view `UnkIgnoreTrack_l30ba88` gone)
- `CAbilitySpeedBooster_Charge_ovb0088` (`CCharClassAllowSpeedBoosterTrack::bCanIncreaseTime`; `UnkSpeedBoosterRecord_ovb0088` gone)
- `CFireComponent_Send_b57` (`CCharClassCantFireTrack::sBufferInputAction`, `bBufferInputActionSynchronized`; `UnkCantFireRecord_b57` gone)
- `CGrappleBeamComponent_b50` (`CCharClassTweakGrappleVisualNodeTrack::sNode`, its entry's `Key()`; `UnkGrappleRecord_b50` gone)
- `CCharClassEnemyMovement_b45` (`CCharClassOverrideAngularSpeedTrack::fNewAngSpeed`; `UnkTrackRecordValue_b45a2` gone)
- `CMetroidCameraCtrl_b45` (`CCharClassTweakCameraDesiredInterpolationTrack::fDesiredInterpolation`; `UnkTrackRecordValue2_b45a2` gone)
- `CSamusModelUpdaterComponent_Offset_ovb0118` (`CCharClassApplyGhostDashModelOffsetTrack`: `start`, `end`, `fDistance`; `UnkGhostDashTrack_ovb0118` gone)
- `CChozoWarriorAttack_Glaive_l4936f8` (`CCharClassChozoWarriorEnableGlaiveTrack::fTipOffset`; `UnkGlaiveTrack_l4936f8` gone)
- `UnkTU811_Vectors_ovb0194` (`CCharClassEmmyClampPhaseDisplacementFactorTrack::fmin`/`fmax`; `UnkClampRange_b0194` gone)
- `UnkTU2702_Ai_ovb0264` (`CCharClassAnimSpeedTrack::fSpeedMultiplier`; `UnkSpeedRecord_h` gone)
- `UnkTU1501_Update_l9e13b4` (`CCharClassIgnoreJumpTrack::bBufferInput`; `UnkIgnoreJumpRecord_l9e13b4` gone)
- `UnkTU437_Aim_ovb0198` (`CCharClassUseDC_ShotOrientationTrack::bProjectOnXY`; `UnkAimRecord_ovb0198v` gone)
- `UnkTU437_TurnAim_l34a7b4` (`CCharClassForceAnalogInputAngTrack`: `bForce`, `fAngle`, `bIgnoreOnFire`; `UnkForcedAngle_l34a7b4` gone)
- `UnkTU1501_Movement_ovb0152` (`CCharClassTweakGravityTrack`, `CCharClassTweakAirFrictionTrack`; no longer uses `UnkTrackRec_b152`, which `UnkTU1501_Reset_ovo0310` still does)

Through `UnkTrackRecord`, now a `CTrack` subclass holding only `sAction` (+0x18): the queried class has
no generated declaration yet, but its base does in the reflection tables (`CCharClassTweakActionBaseTrack`
or `CCharClassToStateTrack`, both with `sAction` at +0x18; their member types are not all declared, so
`gen_classes` leaves them out):
- `CHyperBeamGun_Send_b56` (`CCharClassFireActionTrack`), `CShakernautDoubleGroundShockAttack_PickId_l6a4260`
  (`CCharClassShakernautInitAttackTrack`), `UnkTU1501/fn_71009e4598` (`CCharClassTweakStealth(End)ActionTrack`)

### Left as they are

- `CBeamBurstAttack_Fire_A2_b75`: reads `EWings` at +0x18 of `CCharClassCommanderWingsTrack`, which has no
  generated declaration (its one offset cast stays).
- The calls through slot 3 (`vf_0x18`: `CEnemyMovement_Fall`, `CFrozenComponent_Freeze`, the
  `CParams_*` fall/hang/magnet/ground files, `CAlternativeActionPlayerComponent_Actions`,
  `CTimelineComponent_PlayTrack`, `fn_71009e4598`): the virtual a track class adds is not in its generated
  declaration (no `virtual 3` row in `data/class_methods.csv`), so their views stay.
- `CCharacterMovement_Movement_ovb0021`, `CCollisionComponent_Contact`/`_Filter`, `CFXComponent_ControlTrack`,
  `CShelmitAIComponent_Grab_ovb0111`, `CMeleeComponent_Trail_b51`: the members they read are not in the
  queried class's generated declaration (or the class has none).
- `nn/time/time_Timeline_ovb0044.cpp` (`UnkTimelineEntry_ovb0044`): the same searches run over action
  entries keyed by a plain u64 (`CActionInstance` calls `fn_710006b990`) and over events
  (`CCutscene`, `UnkTimelineMotion` call `fn_710006bb80`), so an entry is not always a `CTrack`.
- `CCharClassFireActionTrack/fn_7100cf7214.cpp` (`UnkRoot`) and `base/UnkEventDispatch.cpp` (`UnkEventListener`):
  not attempted in the time box. `UnkRoot` builds the vtables by hand in its copy constructors; moving it onto
  the declared `CTrack` (real virtuals) changes how those constructors are compiled.

### Gates

`decl_check.py --strict --base origin/main`, `struct_check.py --base origin/main`, `fakematch.py --unset --strict`,
`rename.py --check` and the tool tests run locally; `fakematch.py --base origin/main` adds no form (the diff
adds no cast other than the `static_cast`s, and drops 17 `reinterpret_cast`s on the query's result).
`check.py` is left to CI.

**Near-miss drafts r4: fn_7100e9c06c matched, fn_71011bd7b8 verified equivalent (#787, 2026-12-01).**

A near-miss pass over the drafts at 0x7100daa2ac to 0x7101238c14 with similarity of 85% or more (107 drafts), closest first. Two functions leave `drafts/` for `src/`.

**Matched**

- `0x7100e9c06c` `fn_7100e9c06c` (unit 2566, minimap manager), 492 bytes, byte match: `src/game/UnkTU2566/fn_7100e9c06c.cpp`. The draft already matched. It had been held on two declaration conflicts. It now uses the shared declarations: the hidden kinds are a `CRntVector<CStrId>`, the type the defining source of `fn_7100e9565c` gives them, and `fn_7100e957a8` is taken from `game/UnkTU2566.h`, with the owner cast as in its sibling `fn_7100e9c258`. The hand-expanded guard around a global slot is gone: a plain function-local `static CStrId s_doorshutter("doorshutter", true)` gives the same bytes. The three icon-kind ids it reads (`g_unk_71727c8198` "DoorPresenceL", `g_unk_71727c81a8` "DoorShutter", `g_unk_71727c83b0` "PropFootstepPlatform") move from the static initialiser's file (`src/game_s7/fn_7100e72680.cpp`, which still matches) into `include/game/UnkTU2564.h`, next to `g_unk_71727c81a0`, so each id has one declaration.

**Verified equivalent (tier 2)**

- `0x71011bd7b8` `fn_71011bd7b8` (unit 2744), 320 bytes: `src/game/UnkTU2744/fn_71011bd7b8.cpp`, `NON_MATCHING(minor)`. It differs only in registers and order, `tools/equiv_test.py` passes, and the verdict is written to `data/equivalence.csv`.

**Tried and not matched** (they stay drafts)

- `0x7101178f24` and `0x7101176214` (CAnimationComponent): each has one `cmp` with its operands swapped. Swapping the source operands, inverting the if/else and writing a ternary on the id did not move them. A ternary merges the two duplicated calls, which the original keeps.
- `0x7101178564`: one `orr` with its operands in the other order. Five spellings of the fold (helpers, a single expression, either operand first) gave the same code.
- `0x7100e19f84`: the original's range check on the state (3 or 4) is `cmp #1 / b.hi`, ours is `cmp #2 / b.hs`. A switch, an or-test, `< 3 || > 4` and an unsigned field gave no change.
- `0x7100f14b90` / `0x7100f14ca0`: the seconds are computed with `msub` in the original and `madd` with -60 in ours. Spelling them as `% 60` or with `u16` intermediates did not help, and some of those spellings made it worse.
- `0x7101138dc0`: the original tests the kind chain as 4, 2, 1. Reordering the switch and writing an if-chain gave no change.
- `0x7100dcbd88`: `fadd` operand order. Reordering the source gave no change, and the draft also has offset casts.
- `0x7100ec4454` (a 64-bit against a 32-bit zero register for the result), `0x71011531cc` (branch polarity after an inlined find), `0x7101214bd0` (a pre-indexed load, and the draft needs a rewrite onto the nn::atk system layout) and `0x7101095fb0` (bool `&` and a union): only read.
- Skipped for steering forms even though `equiv_test` passes: `0x7100e13abc` (barriers and `memcpy`), `0x7100e711dc` (untyped `memcpy` stores). Skipped because the draft file also holds functions with other differences: `0x7100f86fec` and `0x71012129f0`. Both pass `equiv_test`, and each could be split out into a file of its own.
- `equiv_test` on the 68 registers-only drafts in the range: 6 pass (4 of them named above), 1 fails (`0x7100dcafbc`), and the rest cannot be judged. The common reasons are coverage under 100% and the unresolved guard of an inline local static (`UnkAll_SpitSend`, `GameManagerIdTable`, `EnsureStringPool` and others).
- Not tried: the drafts whose only difference is a static object's offset from its guard (`0x7100df492c`, `0x7100e68844`, `0x7100daa2ac`, `0x710108bb10` and others), which is a GlobalMerge layout question rather than a source one.

Gates run locally: `decl_check --strict --base origin/main`, `struct_check --base origin/main` (PASS), `fakematch --base origin/main` (no new forms), `fakematch --unset --strict`, `rename --check` and the unit tests (1655 OK). `check.py` was left to CI.

**UnkQueryParam gets one layout; binary findings for the other differing names (#804, 2026-12-01).**

Before:
- `UnkQueryParam`, the base of the query system's filters, had two layouts. `include/game/UnkQueryParam.h` padded +0x10..+0x13. `fn_71002bedc8.cpp` (CFilter's constructor) wrote out its own three-field view with a bool at +0x10.

After:
- The header names +0x10 as the bool the constructor clears (the binary's constructor stores one zero byte there), and `fn_71002bedc8.cpp` includes the header instead of its own view.

| `tools/struct_check.py` | origin/main | this PR |
|---|---|---|
| names in more than one file | 156 | 155 |
| different texts | 119 | 118 |

How it was checked: all 20 sources that use `UnkQueryParam` compile to identical x86-64 disassembly and relocations on origin/main and on this branch (host Clang, the port sweep's flags). The byte proof is CI's `check` job.

**sib-cloud-c: 14 vtable-sibling drafts, 1,500 to 2,000 bytes (#796, 2026-12-01).**

Lean batch `sib-cloud-c` (cloud run), the 1,500 to 2,000 byte slice of the vtable-sibling pool: status U, no drafts row, and a hand-written O function in the same family and slot (`tools/vtables.py`). One opus worker per function (one unit each), budget 4 attempts, the matched sibling's source appended to each context as the main reference.

Results, 14 functions:
- **Matches:** 0.
- **Registers-only:** 2 (0x7100404c24 at 99%, five compares with operands in the other order; 0x71004c6b44 at 84.6%, store order inside four switch cases). `tools/permute.py` (1,500 tries each) brought 0x71004c6b44 from 58 differing instructions to 16 but matched neither. `tools/equiv_test.py` could not run here (no Ghidra in this cloud setup), so neither has a verdict and both stay in drafts/.
- **Closest of the rest:** 0x71008d8190 at 98.2%: same opcodes in the same order, only three locals in other stack slots; it reads a link field through a relaxed atomic load to get the original's second read, which a reviewer should judge before any promotion. 0x710043b694 at 88.5% (order of the entry null checks).
- **Others:** 0x710043a4ac 62%, 0x71009d2558 50%, 0x7100509960 48%, 0x71009a2060 33%, 0x7100abb448 33%, 0x71009a02f4 30%, 0x7100583e74 18%, 0x71005ffb40 14%, 0x7100951f40 12%, 0x7100465598 3%.

Findings worth keeping:
- At 1.5 to 2 KB a sibling in the same slot gives the right overall shape (calls, frame size, opcodes 80 to 100% in order) but four attempts were not enough to settle stack-slot layout and block order. Most non-matches here differ in stack slots or branch layout, not logic.
- Several drafts declare `fn_710007a7f0` locally as taking `const UnkVec3f&` (the original passes the field's address with no copy), where game/UnkTU54.h declares it by value; 0x71009a2060 also reads a GameManagerIdTable slot (0x21a0) that the header does not name yet.
- 0x71009d2558's existing one-parameter declaration in CPickableSpringBallComponent's file looks short by one: the original reads x1 as the blackboard.
- Worker sources written in src/ used `../../game_s2/` includes; filed under drafts/ those paths had to be rewritten to `../../../src/game_s2/` before the drafts would build.

Cost: about 2.76 million worker tokens for 14 functions, no matches. That passes the brief's stop line (about 250,000 tokens per match over 20 functions), so no further waves were launched. Recommendation for the next batch: keep this size band off the sibling recipe, or give it 6 attempts with sonnet, and run `equiv_test.py` on the two registers-only drafts where Ghidra is installed.

Declaration counts: unchanged before and after (no file in src/ or include/ changes; drafts are not built).

**Steering forms, round 3: empty blocks, volatiles and single-member stores (#790, 2026-12-01).**

Before: on main, `tools/fakematch.py` counts 25 empty-block, 23 volatile and 1,317 untyped-store hits (`__builtin_memcpy`/`__builtin_memset` for a single member) under `src/game`.

After: 18 empty blocks, 2 volatiles and 44 single-member untyped stores in 53 files are written as plain code (an `if` without the empty arm, a plain variable, an assignment or a zero-initialised member), and no compiled object changes. Round 3 of the steering-forms work after #650 and #651; the offset casts are in the sibling branches claude/steering-forms-5, -6 and -7.

How: each edit was kept only when `tools/objsame.py compare` printed UNCHANGED in exact mode. Final check of this branch against current main after the merge: 52 files, 0 changed. No header changed. No game data was used.

Counts, before -> after: empty-block 25 -> 7, volatile 23 -> 21, untyped-store in `src/game` 1,317 -> 1,280 after merging main. Three files (`CAbilityOpticCamouflage`, `CSpawnGroupComponent`, `UnkTU1519`) were taken back to main's version in that merge, because main has since retyped their weak handles and says in a comment that those stores are bitwise on purpose.

What stays, and why:
- Volatile: 12 change the code when written plainly; 2 in `UnkTU2563` are genuine volatile stores; 4 are in `NON_MATCHING` files; the rest sit in files of the sibling branches or under `src/base/reflection`.
- Empty blocks: 5 are copies of the local `UnkIterValue`, which must stay identical to the one in `include/game/UnkCallbackSetVector.h` (struct_check), so they move together in a later header change; one is under `src/base/reflection`, one in a `NON_MATCHING` file.
- Untyped stores: most are real block copies or array clears; byte copies on raw `char*` bases are out of scope as in #650; the rest change the code as an assignment.

**equiv_test: pair inline statics with the original's; inputs aimed at one-way branches (#809, 2026-12-01).**

`tools/equiv_test.py` (tier 2) could not judge most of this week's registers-only drafts. Of the 322 verdicts in
the week's logs (`build/nm4/eq0-2.json`, `build/untouched/equiv_1-8.json`), 16 passed, 7 failed and 283 were
inconclusive:

| reason | count |
|---|---|
| only N% of the original's instructions ran | 149 |
| a conditional branch went only one way | 63 |
| unresolved guard variable of an inline function's local static | 62 (+1 on the static itself) |
| other unresolved names, no definition, does not compile | 18 |

### (a) Function-local statics

An inline function's local static (`GameManagerIdTable()::s_table`) and its guard variable have no name in `data/`,
so every draft that inlines one stopped on "unresolved guard variable".

- `pair_statics`: the object's unnamed statics are paired with the addresses the original forms in the same place.
  The original's addresses come from a straight scan of its code (`original_targets`): adrp + add, adrp + load,
  and adrp + `ldr` from a GOT slot (the slot's target). Guards pair with the addresses the original tests with an
  acquire load (`ldarb`, the guard's check), other statics with the other writable addresses, and a destructor
  loaded from the GOT for `__cxa_atexit` with the original's function. Pairing goes in the order of first use,
  within each class, and GOT loads pair only with GOT loads. Several checks keep it from guessing:
  - a static used with several addends must land at one address;
  - a class whose counts differ pairs nothing, so the function stays unresolved;
  - the static each guard initialises (what is formed between `__cxa_guard_acquire` and `__cxa_guard_release`)
    must be the one the original initialises under the paired guard (`guard_regions`). Two statics paired
    crosswise would otherwise hide a draft that mixes them up.
- `prepare()`: the oracle presets the guards the lifter turns into helpers (`gen_lift.GUARDS`: the string pools,
  the game manager id table, the type ids) as taken. Under that preset the original never ran their
  initialisation, which is why the trial patch of 2026-11-23 only moved these drafts on to "coverage". Here no
  guard is preset. The guard byte is an input like any other word, both versions read the same one, and the
  sweep runs each initialisation both ways.
- `__cxa_atexit` (fn_7100000250, `include/base/UnkAtExit.h`) and `__dso_handle` resolve to the original's.

### (b) Coverage

I traced why the inputs never reached what they missed on 10 drafts. Five causes, each now a kind of input. They
are tried after the existing sweeps, in up to `EXTRA_ROUNDS` (4) rounds, each round starting from the runs the
round before kept:

- **Floats.** Every call's f32 result was `n + 0.5`, never zero or negative. `("f", n)` now sets it, and
  `pcode_emu` records `fcmp`/`fccmp` operands (`Machine.fcompares`) as it records `cmp`.
- **Compared bytes inside a word.** `equal_variants` only matches a value where the word was first read.
  `placed_variants` finds a compared side anywhere in the word, sets those bytes alone (to the other side, and to
  one ulp or one unit past it either way), and leaves the rest of the word as it was. Compares that decide a
  branch still seen one way go first (`feeding`).
- **Results.** `result_variants` does the same for a call's x0, its f32 result and an out-parameter word, and
  each call's x0 (up to 16) is also tried as 0 and 1. That covers a nested guard's `__cxa_guard_acquire`, and a
  `p == &pool->empty` test against a word a callee filled.
- **Callee writes.** A word that the function wrote, or read before a call, and loads again after the call can
  only change through the callee. `pcode_emu` lists these words (`Machine.reloads`), and `("w", (n, word))` sets
  the word as call n leaves it. Both versions get the same write.
- **Crashes.** A crashed run gets a valid pointer at its latest call results, its arguments (including one the
  sweep had already set to a number) and the words it read, the latest first.

The bar is unchanged: every instruction, and both ways of every conditional branch.

### Before and after, 20 representative drafts

10 per reason, the same files, the same budget (60 s per function):

| draft | before | after |
|---|---|---|
| 0x710059de30 GameManagerIdTable | guard | pass |
| 0x7100661fa8 local static | guard | 1 branch one way (`cbz` on a pointer already dereferenced) |
| 0x710070dc8c | guard | pass |
| 0x710001ab7c EnsureFilePathPool | guard | pass |
| 0x7100a6ebc0 | guard | pass |
| 0x71003ad4dc UnkAll_SpitSend | guard | pass |
| 0x7100551b18 UnkStrIdTable | guard | pass |
| 0x7100ec6a6c | guard | pass |
| 0x7100dcbd88 | guard | 1 branch one way (a nested guard's acquire result) |
| 0x71010ed044 EnsureStringPool | guard | pass |
| 0x7100caacd0 | 96% | 96% (the compiler's `found == end` check after a find loop) |
| 0x7100003480 | 89% | pass (callee writes) |
| 0x7100f0220c | 86% | 86% (code after a load from address 0x2c) |
| 0x7100f00a24 | 82% | 82% (the same) |
| 0x7101211d30 | 58% | pass (crash repair) |
| 0x7100194760 | 71% | 1 branch one way (needs a ratio >= 1 from s0 < s1) |
| 0x710054b4b0 | 75% | pass (floats) |
| 0x7101178564 | 1 branch | pass (word halves) |
| 0x71010603f4 | 1 branch | 1 branch (both arrays end up at the same address) |
| 0x7100079fb0 | 1 branch | 1 branch (sqrtf of NaN compared > 0) |

**0 pass before, 12 pass after (4,028 bytes). No function failed.**

Of the 8 still inconclusive, I believe 5 can never get full coverage, because the original has code that cannot
run:
- the same value compared with itself;
- a null test after a dereference;
- instructions after a load from a fixed address in the null page (two drafts);
- a NaN compared greater than zero.

These need a proof of unreachability, not more inputs. I have not added one, because that would change the bar.
The other 3 are search limits.

### The other guard drafts

I also ran the 53 other drafts the logs left on "unresolved guard variable" (49 judged, 3 no longer compile on
main). None is left unresolved:
- 16 pass (10,552 bytes);
- 0 fail;
- 33 are inconclusive on coverage (22 on instructions, 11 on one branch).

Across all 59 guard drafts judged: 0 passed before, 23 pass after.

### Calibration

These changes add inputs and resolve names. They can turn an inconclusive into a pass or a fail, and a pass into a
fail, but they never relax a comparison. `RULES` stays 2.

Pairing by position is the one new assumption. Its safeguards:
- it only applies to registers-only drafts, where the same instructions are present;
- the guard-region check, so a crosswise pairing pairs nothing;
- a guarded static's initialisation calls (constructor, `__cxa_atexit` with the destructor) are compared, and
  full coverage forces them to run.

**fakematch: a steering form in a file's inline helper steers its callers (#810, 2026-12-01).**

`tools/fakematch.py` follows a steering form from an inline helper into the functions that call it. Before, the headline only saw a form in the function's own text. So a function whose match depended on a union, barrier or `always_inline` inside an inline helper of its own source counted as clean. The case that prompted this is `fn_71002cccf8` in #799, whose reload comes from the union in `UnkElement::AssignId`.

**The rule**
- **What is a helper.** An inline function of the source that holds one of `progress.STEERING`'s forms. Inline means defined in its type, declared `inline` or always inline, or a template. Every function of a *file-local header* (a header under `src/` that the source includes) counts as a helper too. Headers under `include/` are left out, as before.
- **Who gets a hit.** Each function of the file that calls a helper gets a hit of each of the helper's kinds, at the call. The hit carries a new `via` field naming the helper, and `--list` prints `(via Helper)`. A helper that calls a helper becomes one in turn, until nothing changes.
- **What counts as a call**:
  - for an ordinary function, its name followed by `(`
  - for a constructor, building an object of a type of the file that carries the helper's type (holds one, derives from it, or is an alias of it, `typedef` included)
  - for a destructor, building, deleting or destroying such an object
  - for an operator, using it in a function that names such a type. For `operator=`, the left-hand side must be shown to be of that type: a name declared with it, a dereferenced or subscripted pointer to it, or a call's result (`self->Element() = ...`). A pointer reassignment such as `p = other->data` does not count.
- **Union reach is narrower.** A union member reached by `.`/`->` now needs a type that holds the union **by value** or derives from it, or a pointer the file declares to point at one (`counted->ref_count`). A type that merely holds a pointer no longer counts. This removed a false positive in unit 395: `UnkElement::RefId`'s `id->ref_count` is the pool entry's own count, not the union's.
- **Name parsing.** Function names in a block's head now skip template parameter lists (`template <class T, void (*Ctor)(T*)>`), skip type keywords, and name operators (`operator=`).

The module docstring says what the rule is and what it is not. The text has no types, so this is a bound, not a proof. A helper with the same name as another function in the file counts. An assignment through a call that returns some other type also counts.

**CStrId: no unions around the pool entry's count and read count (#799, 2026-12-01).**

`include/base/global/CStrId.h`: `StringPoolEntry::ref_count` (0x8) and `StringPoolEntry::reads` (0x44) are plain `s32` members. Before, each sat alone in an anonymous union, a steering form ("union around a member") in reach of 2,578 of the 4,084 `reflection-declared` functions. The `operator=` comment that leaned on the union now gives the real reason: the game is built without type-based alias analysis, so a store to the count may change `data`.

### Functions affected: 1

The project builds with `-fno-strict-aliasing`, so a union access carries no information that the other accesses lack. Removing both unions changed no function outside the two sources built with `// build-flags: strict-aliasing` (`data/unit_flags.csv`). Of those two, `fn_710097bcb8` (unit 1449) still matches. In unit 395, one function of 14 stopped matching.

| Function | What broke | Path taken |
|---|---|---|
| `fn_71002cccf8` (unit 395, the iterator value's copy assignment of a 0x48-byte element, `src/game/UnkTU395/UnkTU395_Entries_ovb0180.cpp`) | 30.5%, KIND operations (105 vs 99 instructions). The original reloads the element's id after the `++` on the other entry's count, then reloads the id and the count after the `--`. Under strict aliasing, an `s32` store lets Clang keep both in registers. | **Steering form in that unit only.** It stays `O`. |

**Honest forms tried first.** The plain form is the header's own `CStrId::operator=` without the union, and it gives the 30.5% above. Reading the id again through a second variable or a different read order changes nothing: under strict aliasing the reload of the id is folded whatever the source order. One more helper written once does not help either, because the helper is already written once (`CStrId::operator=`). A pointer reloaded after an `int` store, in a unit with type-based alias analysis, needs an access without alias information.

**The steering form, kept local.**
- `UnkElement`'s existing union over its id gains a third view, `UnkCountedEntry_ovb0180* counted`. That struct is a file-local view of the entry's first 0xc bytes, with the count as a union member.
- `UnkElement::operator=` assigns the id through a new `AssignId`. `AssignId` is `CStrId::operator=` written out, with the counts reached through `counted`.
- A comment above the view says why: strict aliasing in this unit, the reloads the original has, and that only this assignment needs it.
- In the same file, `RefId` used an `int*` to get around the header's union. It is now a plain `++id->ref_count`, and its comment says only what the original does.

**No demotion.** `data/demotions.csv` is unchanged and `lost_matches.py` reports 0 lost.

Readers will notice that `fakematch.py`'s new `union` kind (#784) reports the new view in `UnkElement::AssignId`. That is a member function defined in its struct, so the headline does not mark `fn_71002cccf8` as steered. This is the same limit as any form inside an inline helper (`progress.quality_report`'s docstring). It is stated here so the count is not read as clean.

### Census (`refl_families.py --census`)

| | `reflection-declared` | `reflection-open` |
|---|---|---|
| this branch, with `main`'s rule | 4,084 (411,832 bytes) | 6,169 |
| this branch, with #784's rule (unions detected) | **4,084** (411,832 bytes) | 6,169 |
| `main`, with #784's rule | 1,506 (16,064 bytes) | 8,747 |

- With the union rule of #784, this change returns the 2,578 functions that reached `StringPoolEntry`'s unions to `reflection-declared`. No union is the first placeholder in reach for any declared function.
- The first blockers stay as before: `UnkStrId` through `name` (593 functions), `CBehavior`'s `pad_0x10`, `CCharClassComponent`'s `pad_0x30`, `CParams`, `Empty` (`g_unk_7101d58d10`), `CComponent`, `CFilter`, `CVariable`.
- The per-blocker split moves a little between runs, because check.py's cache is shared with other checkouts. The totals do not.

**Brief G batch 5: one declaration for ten more shared symbols (#808, 2026-12-01).**

Before (on top of #801): ten more shared globals and functions were each declared in two to ten source files.

After: each has one declaration in an `include/` header, and 33 copies are gone.

Brief G, batch 5. This branch is built on #801 (itself on #793), so its diff includes those PRs until they merge.

- `g_unk_710164b958` → `include/game/UnkTU1730.h`, next to `g_unk_710164b968` (10 copies, including the one in `src/game_s2/UnkSpitSend.h`).
- `g_unk_71727bcb00` (4 copies) and `g_unk_71727bcb40` (3) → `include/game/UnkTU2544.h`.
- `CPowerBeamGun_ReleaseEffects` → `include/game/UnkPlasmaBeamGun_ovb0135.h` (2).
- `g_unk_7101a64f60` → `include/game/CCharClassBehaviorTreeAIComponent.h`, the header all three users include; its owning class isn't known yet (3).
- `g_unk_71729f0248` → `include/game/sound/SGUISoundEventsSelector.h`, beside the other menu sound events (3).
- `g_unk_71726f3440` → `include/game/CCharClassKraidAttack.h`; it has no definition or unit in the source, so this is a best home (3).
- `SetWeakRefAt0ToObjectHandle` → `include/game/UnkWeakRefAt.h`, with the definition's types (2).
- `g_unk_7172a0a4a8` → `include/game/CCharClassStartPointComponent.h` (3).

How it was checked: each removal kept the compiled object identical (per-function code bytes and relocations, Clang 9.0.1), and every includer of every changed header was compared against `origin/main`: 1251 sources, all identical. `rename.py --check` passes. The full `decl_check --strict` was not rerun locally (CI's `policy` job runs it).

Found and left for later: `GetReflectedFieldTypedPtr`, `CShelmitPlasmaRayAttack_RemovePlasmaRayColliderAndEffects` and `fn_7101043f74` take different types at callers and definition; `fn_7100f849d0`, `fn_7100d5a304`, `g_unk_7172795e08` and `g_unk_717269bb48` need their local types or aliases shared first. Worker branches `claude/decls-g50`, `g51` and `g53` hold six more moves that conflicted with this one in the same headers; they go in the next batch.

## Progress

No function changes status: declarations only.

**Steering forms, round 3: single-value stores in src/game (#806, 2026-12-01).**

Before: in 14 files under `src/game`, a single pointer or id is stored with `__builtin_memcpy` or cleared with `__builtin_memset`.

After: those are plain assignments, and no compiled object changes. Round 3 of the steering-forms work (siblings: claude/steering-forms-5 to -9).

- String ids: 11 copies of a string-pool entry pointer into an id slot are now `->data =` stores (UnkTU2624, UnkTU2577, UnkTU2523, UnkTU207 (two), UnkTU2564, UnkTU426, UnkTU70, UnkTU83, `CRenderRes` data, UnkTU2563).
- `CPerceptionComponent` map: `ptr = nullptr`; `CShockWaveComponent` and `CShockWavePoolComponent`: `node->next = nullptr` (the comment that described the old form went with it); `CMinimapData_3`: `*slot = value`.

What stays: block copies, string-id bit moves and stores whose comments say they drop alias information on purpose; the keyed-word pushes (Shinespark, BossRush), the breakable-hint key push, the animated camera's `on_end` and the billboard collision value move all change the object as plain assignments.

How: each edit was kept only when `tools/objsame.py compare` printed UNCHANGED in exact mode; final check against `0f217e33`: 0 changed. `struct_check.py --base`, `policy_check.py` and `fakematch.py --unset --strict` pass (decl_check left to CI). No game data was used.

**Steering forms, round 3: offset casts (part 3 of the file list) (#788, 2026-12-01).**

Before: on main, `tools/fakematch.py` counts 362 offset-cast hits in hand-written sources (`*(T*)((char*)p + 0x60)` standing for a struct member).

After: 11 of those hits in 11 files read the member at that offset instead, and no compiled object changes. Round 3 of the steering-forms work after #650 and #651, split by file list across sibling branches (claude/steering-forms-5, -6, -8).

How: each edit was kept only when `tools/objsame.py compare` printed UNCHANGED in exact mode for the edited file and every hand-written includer of an edited header. Final check of this branch against `a09262bf`: 11 files, 0 changed. No game data was used.

- `include/game/UnkMediaStream.h`: `field_0x60` split out of padding (size and other offsets unchanged), used by `UnkMovieStreamCollect`.
- Existing members used in place of the byte pointer: `CScaredAction` (`owner->animation`), `UnkTU356` (`query[0x80]`), `UnkTU2577` (`field_0x158`), `UnkTU437` (`&self->filter`), `SGUISoundEventsSelector` (`&data->string`), `UnkTU2559` (`&name->id->string`), `UnkTU204` (`&key->data->string.key`).
- Local structs gained placeholders: `UnkTU122` (`field_0x8`), `UnkTU2611` (a `CRntString field_0x10`).

What stays, and why:
- `NON_MATCHING` files, and bases already out of scope in #650 (reflected objects, `UnkNamedClassInfo`, raw `char*`).
- A typed member changes the code (alias information): pointer arrays after counts (UnkTU811, UnkTU2702, UnkTU437 AddDefault), UnkTU1176, UnkTU2666, UnkTU260 +0x124, CScaredAction's weak ref.
- Constructors called by offset on purpose, with comments saying so: CEmmySearching, CYamplot, UnkTU329.
- Target type incomplete or defined only in another `.cpp`: UnkFrameMetrics, UnkUnit1161, UnkTU2553, UnkTU2577 +0x9e0.
- Second-base +8 casts or overlapping layouts (UnkTU2739, UnkTU2566, the navmesh path payload), and members that would change a struct's size (UnkToggle, UnkTrack, UnkGuiDisplayObject, UnkTU2550).

**Audit the overnight names: revert 8 vague of 101 (#795, 2026-12-01).**

Before: about 100 inferred function names that the overnight naming sessions merged (PRs #760, #763, #764, #766, #769, #770, #773) had not had an independent read.

After: all 101 were read blind (address, name and source file only; the reason column of `data/names.csv` was not opened) in four parallel batches. 93 hold up; 8 are vague and go back to `fn_<addr>` with an `audit 2026-12-01` reason. None were judged wrong.

How: each judge read the function's source, its callers, its unit (`tools/tu_map.py --function`), the class's reflected fields and, where it helped, the original instructions of the supplied 2.1.0 main, then gave right, vague or wrong. The 8 were reverted with `tools/rename.py --revert`.

## Tallies per PR

| PR | names | right | reverted |
|---|---|---|---|
| #760 | 30 | 27 | 3 |
| #763 | 8 | 8 | 0 |
| #764 | 16 | 15 | 1 |
| #766 | 11 | 10 | 1 |
| #769 | 8 | 8 | 0 |
| #770 | 15 | 12 | 3 |
| #773 | 13 | 13 | 0 |
| total | 101 | 93 | 8 |

Per prefix class (a to d): not produced. `tools/name_prefix_check.py --origin` needs `build/ghidra_export/2.1.0/main_functions.jsonl`, and the Ghidra export could not be run in this session. The judges applied the same test by hand (vtable slot, `this` typed as the class, or reflection registration).

## Reverted

- `0x71005db590` CAcidBlobsLaunchPattern_InitStatics (#760): the unit is shared with CCharClassKraidAcidBlobsAttack, so the class is not shown.
- `0x710066a624` CRodotukSuckAttack_Reset (#760): base teardown then clears effect, timeline and outlines; reads as an end.
- `0x710069afac` CScourgeTongueSlashAttack_UpdateAim (#760): angles from owner position and facing; "aim" is guessed.
- `0x71005f4444` CKraidFierceSwipeAttack_Reset (#764): unnamed base slot; releases a handle and sets a flag, could be an end or stop.
- `0x71004c7864` CCooldownXBossLavaDropsAttack_Reset (#766): slot shown, body is end-of-attack cleanup.
- `0x71004280e0` CChozoCommanderAuraScratchAttack_ComputeHyperDashPosition (#770): overrides the desired-attack-position slot; "hyper dash" is guessed.
- `0x710042eea8` CChozoCommanderKiCounterAttack_ComputeHyperDashPosition (#770): same slot, same guess.
- `0x7100494578` CChozoWarriorDeflectorShieldAttack_ComputeTimelineMotionAbsZ (#770): body fits, but not virtual and the class rests only on the unit.

## Patterns

- **Reset vs End:** three of the eight are attack slots named `Reset` whose bodies read as end-of-attack cleanup. Other `Reset` names in the same slot (CSluggerSpitAttack, CObsydomithonAttack) were judged right, so the slot's name across CAttack subclasses is worth settling once.
- **Slot names embellished:** two overrides of the base `ComputeDesiredAttackPos` slot were renamed `ComputeHyperDashPosition`; the slot's base name would have been safe.
- **Prefix from the unit:** two names took their class from the unit alone (a shared unit, a non-virtual helper).
- The `InitStatics`, `Destroy`/`DeletingDestroy` and `CanStart` names, the bulk of the batch, held up.

## Checks

- `tools/rename.py --check`: 1819 names, 0 problems.
- `tools/struct_check.py --base origin/main`: pass.
- `tools/decl_check.py --strict --base origin/main`: pass, none new.
- `python -m unittest discover -s tools/tests -t .`: 1655 tests OK.
- `tools/check.py --update` was not run locally (it needs the recon outputs); the `check` job covers it.

---
_Generated by [Claude Code](https://claude.ai/code)_

**Steering forms, round 3: one dead barrier and stores outside src/game (#802, 2026-12-01).**

Before: on main, the matrix constructors in `src/game_s1` and a few other functions outside `src/game` clear or copy a single typed value with `__builtin_memset`/`__builtin_memcpy`, and `UnkSmRequest_A5_b73.h` carries an empty asm barrier with no comment.

After: those are plain code, and no compiled object changes. Round 3 of the steering-forms work (siblings: claude/steering-forms-5 to -8).

- Barrier: `asm("" : "+r"(next))` in `src/game/UnkSmRequest_A5_b73.h` is gone; its 13 includers compile to identical objects. It is the only one of 202 barriers tried one by one across 168 eligible `.cpp` files (and 4 in headers under `src/`) whose removal changes nothing; every other one still steers the code. barrier 239 -> 238, barrier-no-comment 148 -> 147.
- Untyped stores outside `src/game`, 147 -> 135: the eight 4x4 matrix constructors in `src/game_s1` use `: m{}`; `UnkMatrixOrtho` uses `UnkMatrix44 r = {};`; `fn_71001cb604` assigns `values[2]` and `values[3]`; `fn_7100b8a134` copies the key with `*dst = *old;`.

What stays: array grow and copy calls (real block copies), bit casts, stores whose comments say they drop alias information on purpose, clears of `u8` placeholder arrays (a plain store would need the header retyped), and the `UnkUnit259` two-word clear, which changes the object as an assignment.

How: each edit was kept only when `tools/objsame.py compare` printed UNCHANGED in exact mode; final check against main: 0 changed. `struct_check.py --base`, `policy_check.py` and `fakematch.py --unset --strict` pass. No game data was used.

**fakematch: a union kind, in the headline's steering forms (#784, 2026-12-01).**

`tools/fakematch.py` gets a `union` kind, and `progress.STEERING` takes it, so the headline (`progress.py --quality`) and the `reflection-*` sub-families (`refl_families.py`, which takes its steering forms from `progress.STEERING`) both count a union that steers. Until now fakematch had no union detector, so a union around a member (CLAUDE.md, "Order: behaviour, then readability, then bytes": such a function is tier 2) went through as clean.

**What counts as a steering union:**
- a union, named or anonymous, with **one data member**: `union { s32 ref_count; };`. Member functions (a slot's empty constructor and destructor) are not data members, so `union Slot { CStrId id; Slot() {} ~Slot() {...} };` counts too: it wraps the member to take its lifetime out of the language's hands.
- a union whose members are **all scalars of one width, none a pointer to another's type**: `void* object; u64 raw;`, `A* owner; B* weak_owner;`, `bool empty; u8 shown;`. Here a cast would say the same thing.

**Not counted:** a value or a pointer to it (`u64 key; const u64* key_ref;`, a by-value-or-by-reference slot), a float beside an integer (a bit cast, like the `untyped-store` bit casts), and arrays or aggregates (storage of one of several kinds, such as `Value value; Ref ref;` or a small-buffer `u8 inline_data[8]; u8* data;`).

**Where a hit goes:** a union in a function body is a hit in that function. A union in a type of the file is a hit at its declaration (`Type::(member)`, as other kinds report a type's members). Each function of the file that reaches it also gets a hit:
- by a member's name after `.` or `->` (the variable's name for `union {...} u;`), when the function also names the type or a type of the file that holds it, derives from it or aliases it. A name like `id` is no proof alone.
- by the union's own name, for a named union.
- by the bare member name, in a function of that type.

The parser is a small brace-and-head scanner, `fakematch.blocks`. It classifies each block as a function body, a type or other, and keeps a constructor's head across its initializer braces.

`refl_families.open_tokens` adds a `union` token for each steering union in a reached declaration's text.

**Brief G batch 4: one declaration for four more globals and functions (#801, 2026-12-01).**

Before (on top of #793): `g_unk_7101a48270`, `g_unk_710164a7ac`, `g_unk_7101649c88` and `fn_71002a6124` were each declared in two or three source files.

After: each has one declaration, in the header of its unit, and 9 copies are gone.

Brief G, batch 4. This branch is built on #793, so its diff includes that PR until it merges; the change of its own is the last commit.

- `g_unk_7101a48270` → `include/game/UnkTU341.h` (3 copies removed).
- `g_unk_710164a7ac` → `include/game/UnkTakumakuDir_b58.h`, next to `g_unk_710164a7a0` (2).
- `g_unk_7101649c88` → `include/game/CDredhedAIComponent.h`, next to `g_unk_7101649c98` (2).
- `fn_71002a6124` → `include/game/UnkTU365.h`, with the `UnkKeys_ovb0229` alias its definition uses (2 copies, plus 2 alias copies). The alias copy in the defining file stays: removing it changed that file's object.

Also found this round, not changed:
- `fn_7100ae986c` and `fn_710111b230` can't share one declaration yet: the game bytes show some callers were compiled as if the pointer argument can't escape (`noescape`) and others not. For `fn_710111b230` the callers that need it are in the defining unit (2703), so the compiler likely inferred it there; for `fn_7100ae986c` the open step is source for `fn_7100aec000` that keeps the id in a register without the attribute.

How it was checked: each removal kept the compiled object identical (per-function code bytes and relocations, Clang 9.0.1), 9 includers of the edited headers are identical, and `tools/trymatch.py --version 2.1.0` shows MATCH for `UnkTU365_InsertPoint_l2a5e50.cpp`, `CTakumakuDashAttack_Start_b58.cpp` and `CDredhedAIComponent_Timeline_b60.cpp`. `rename.py --check` passes. The full `decl_check --strict` was not rerun for this commit (CI's `policy` job runs it).

## Progress

No function changes status: declarations only.

**Steering forms, round 3: offset casts (part 2 of the file list) (#786, 2026-12-01).**

Before: on main, `tools/fakematch.py` counts 362 offset-cast hits in hand-written sources (`*(T*)((char*)p + 0x90)` standing for a struct member).

After: 6 of those hits in 6 files read the member at that offset instead, and no compiled object changes. This is round 3 of the steering-forms work after #650 and #651, split by file list across sibling branches (claude/steering-forms-5, -7, -8).

How: each edit was kept only when `tools/objsame.py compare` printed UNCHANGED in exact mode for the edited file and every hand-written includer of an edited header. Final check after merging current main (which had already typed the Scorpius gas attack's weak handle, so that edit was dropped): 10 files, 0 changed. No game data was used.

- `CEmmyAIComponent` near-check: the part at +0x14780 is `field_0x14780` (only its address is used).
- `CPlayerLifeComponent`, `CParams` enter: read existing members `field_0x2410` / `field_0x2444`.
- `include/game/UnkPlayer.h`: `field_0x1d8` split out of padding (size and other offsets unchanged); `CForcedMovementAreaComponent` uses it, and the `CProjectileMovement` function uses `ref_count`.

What stays, and why:
- A typed member changed the object (alias or register differences): HyperBeamBlock, MagmaKraidPiston, MenuAnimationChange, MissileBaseGun, SamusStand, Hecathon ctor, SPBGun, StandaloneFX.
- Bases already listed as out of scope in #650: `UnkTunable` globals, `UnkRefCounted` +0x10, reflected objects, string pool, `UnkActor`, `UnkGameManager` +0x29a0, raw `char*`.
- Files with `NON_MATCHING` were left alone.
- Types that are incomplete here or shared with other units (`UnkDoorLock`, `UnkListedObj`, `UnkAnimationComponent`, the Hydrogiga entry) need a wider header change; Gooplot ctor and Dropter overlap other placeholders.

**Steering forms, round 3: offset casts (part 1 of the file list) (#789, 2026-12-01).**

Before: on main, `tools/fakematch.py` counts 362 offset-cast hits in hand-written sources (`*(T*)((char*)p + 0x1c)` standing for a struct member).

After: 14 of those hits in 16 files read the member at that offset instead, and no compiled object changes. Round 3 of the steering-forms work after #650 and #651, split by file list across sibling branches (claude/steering-forms-6, -7, -8).

How: each edit was kept only when `tools/objsame.py compare` printed UNCHANGED in exact mode for the edited file and every hand-written includer of an edited header. Final check of this branch against `a09262bf`: 912 files (the edited sources and every includer of the three changed headers), 0 changed. No game data was used.

- Header members split out of existing padding (sizes and other offsets unchanged): `UnkCollisionRecord::field_0x1c` (the record clears in `CCollisionComponent`), `UnkGlobal2::field_0x80` (CooldownX lava carpet start), `UnkActor::field_0x258` (lava drops update).
- Local struct members: the zipline links in the CooldownX lava carpet and wind tunnel attacks, the door lock at +0x30 in `CCentralUnitComponent`, an entry `field_0x28` in `fn_71008651c8.cpp` and the identical copy in the CooldownX phases unit, `UnkComponent665::field_0x14bf0` in the Chozo commander.
- Existing members: the landing slam reads its position from `field_0x44`; AreaFX and Chozombie FX take the item from `&model->field_0x8`.

What stays, and why:
- A typed member changes the code: CActionSet, SoundProof links, CAutoolAI reset, PackManager busy flag, AIAttack handle slot, BreakableTileGroup, SoundSystemATK +0xac, the five +0x161c register lists.
- Generic bases (reflected objects, `UnkTunable`, `CType`, `UnkRefCounted`, `UnkWeakTarget`, `UnkPropertyEx`, template `T`) and raw `char*` bases (`UnkUnit269`): out of scope as in #650.
- A member there would mislead: a different type at that offset (RumbleManager map, BeamBurst +0x18), inside the SDK base (RumblePlayer reset), unaligned pointers (records +4), arithmetic on a vtable pointer (DeviceQueue).
- The deliberate volatile store (Autsniper), `At<>` stores (CentralUnitAI), the wide-text false positives, `NON_MATCHING` and reflection files.

**Brief G batch 3: one declaration for 48 more shared symbols (#793, 2026-12-01).**

Before: 226 symbols were declared in more than one file, with 353 copies beyond the first (`tools/decl_check.py`, main at #780).

After: 179 symbols in more than one file, 280 extra copies (73 fewer), no conflicting signature, nothing new (`decl_check.py --strict --base origin/main` passes).

Brief G, batch 3: 48 more shared symbols get one declaration in an `include/` header, using the definition's types, and one definition is corrected so a declaration can be shared. Each new header declaration has a one-line comment. 13 small unit headers are new (vtables and constants, named for their class from `data/tu_map.csv`).

- **Vtables and unit constants.** `g_unk_7101aa9140` (CLightsDef.h), `g_unk_7101a48248` (CEmmyOverrideDeathPositionDef.h), `g_unk_7101a20090` (UnkTU270.h), `g_unk_71726f37a0` (CKraidAIComponent.h), `g_unk_7101aa1be8` (new CCharClassSetRelativeCameraAnimationBaseEvent.h), `g_unk_7101a47c98` (behaviortree/CEmmyPatrolBaseAction.h), `g_unk_7101a36718` (new CChozoCommanderZeroLaserGroundedAttack.h), `g_unk_7101a35130` (new CChozoCommanderAirChargeAttack.h), `g_unk_7101a21498` (new querysystem/CMinTargetDistanceFilter.h), `g_unk_710164ba64` (CBreakableTileGroup.h), `g_unk_710164a7a0` (UnkTakumakuDir_b58.h), `g_unk_7101648ff8` (CAbilitySpeedBooster.h), `g_unk_7101a72d70` (CEmmyWakeUpComponent.h), `g_unk_7101a6da30` (UnkTU1161.h), `g_unk_7101a31160` (new CBigkranXMagmaRainAttack.h), `g_unk_7101caa308` (new CHearingSensor.h), `g_unk_7101a49310` (UnkTU811.h), `g_unk_7101a3c8b8` (CChozoWarriorGlaiveSpinAttack.h), `g_unk_7101a35e48` (CChozoCommanderLandingSlamAttack.h), `g_unk_7101a25a60` (new behaviortree/CChaseTargetAction.h; the unit's other header is under `include/reflected/`), `g_unk_710164c2d4` (UnkTU2647.h), `g_unk_710164b648` (CUsableComponent.h), `g_unk_7101649988` (CChozoWarriorXUltimateGrabAttack.h), `g_unk_7172751a60` (UnkTU1600.h), `g_unk_7101d60e78` (UnkTU83.h, by the `.data` unit order), `g_unk_7101a358f8` (new CChozoCommanderHypersparkAttack.h), `g_unk_7101a36190` (new CChozoCommanderTriComboAttack.h), `g_unk_7101a3d4d0` (new CChozoZombieXPoisonClawsAttack.h), `g_unk_7101a2fa38` (new CBigFistAttack.h), `g_unk_7101a6ec50` (new UnkTU1175.h), `g_unk_7101649c98` (new CDredhedAIComponent.h), plus `g_unk_7101aa50e0` (CActionInstance.h), `g_unk_7101a190e8` (animation/CAnimationSkeletonTransformer.h) and `g_unk_71727bcac0` (UnkTU2544.h).
- **Contact tests and the SDK heap (`include/game/malloc.h`).** `fn_710012b330`, `fn_7100126bf0`, `fn_7100127720` with a forward-declared `template <u32 N> struct UnkContactBuffer`, and `g_unk_710ab70000`.
- **Functions in unit headers.** `fn_7100760774` (CBreakableTileGroupComponent.h), `fn_71002a5fe8` with its `UnkPoints_ovb0229` alias (UnkTU365.h), `fn_7100117f98` with its filter and visitor aliases (UnkPolygonEdgeQuery.h), `fn_71000730a0` (UnkNodeOwner.h), `fn_710009c460` (UnkTU80.h), `fn_7100395d3c` (behaviortree/CBehavior.h), `fn_71002d3b70` (animtree/CAnimatedNodeDef.h), `fn_71011cd5dc` (UnkTU2747.h, with the `noescape` every caller used).
- **`Vec2_ebfa7c`.** Declared once in `UnkNavMeshManager.h`; `navmesh/CNavMesh.h` and `UnkTU2568.h` include it instead of repeating it.

Settled with the game executable (2 of the 7 whose types disagreed):
- `CAttack_MakeIdWithAnimState`: its definition returned a file-local struct with CStrId's layout; it now returns `CStrId`, still 5/5 MATCH (`tools/trymatch.py`). It is declared once in `CAttack.h` and the three callers' copies are gone.
- `fn_71011cd5dc`: see above.

Left for later (types or layouts need reconciling first, no cast added):
- `fn_7100ae986c`, `fn_710111b230`: callers disagree on `noescape`; with it in the header some callers stop matching (one drops to 56.5%), without it others change. Needs the reason found.
- `CAttack_GetPreset`, `fn_710050e8e4`, `ConstructErasedValueVectorFromArray`, `fn_7101043f74`, `fn_71003606c8`, `fn_7100f85f00`, `fn_71000db40c`, `fn_7100354e10`, `fn_7100256810`: callers name different types from the definition; settling them moves struct layouts into `include/`.
- `fn_710009ffd4`, `fn_7100097f80`, `CEnumType_GetNameOfValue`, `fn_710013c7e0`, `g_unk_710164b8ab`: their home is under `include/base/reflection/`.
- `fn_7100ae31f8`: parameters are file-local templates.
- `g_unk_7101a20300`: outside every unit's span; the two copies' comments disagree.

How it was checked: every changed source and every includer of every changed header was compiled with the project compiler (Clang 9.0.1) on `origin/main` and on this branch, and the per-function code bytes and relocations compared: 895 sources, all identical. With the game executable, `tools/trymatch.py --version 2.1.0` shows MATCH on the spot-checked files, including the corrected `CAttack_MakeIdWithAnimState`. `struct_check`, `rename.py --check` and the unit tests (1655) pass.

## Progress

No function changes status: declarations only.

**Three more type copies use their headers (pool slot, UnkPathKey, UnkMovedPairRef) (#792, 2026-12-01).**

Stacked on #785: until that merges, this diff also shows its commits. The three commits of its own:

Before:
- `UnkStruct_0x48`, the 0x48-byte slot of `UnkPool_0x48`, and its 12-byte `UnkStruct_0xc` entry were written out in `fn_7100124344`, `fn_71001243ac` and `fn_710012431c`, while `include/game/UnkPool_0x48.h` only forward-declared the slot.
- `fn_7100f00af4` wrote out `UnkPathKey`, which `include/game/UnkPathKey.h` already holds.
- `fn_71008947b8` wrote out `UnkMovedPairRef`, which `include/game/UnkMovedPairRef.h` already holds.

After:
- `UnkPool_0x48.h` defines the slot and its entry, and the three pool sources use it.
- The other two sources include the existing headers. Both headers forward-declare the type they point to, and each source still defines that type itself.

| `tools/struct_check.py` | origin/main | this PR (with #785) |
|---|---|---|
| names in more than one file | 177 | 156 |
| definitions beyond the first | 335 | 302 |
| same text everywhere | 58 | 37 |
| different texts | 119 | 119 |

How it was checked: every changed source compiles to identical x86-64 disassembly and relocations on origin/main and on this branch, using the host Clang with the port sweep's flags. The byte proof is CI's `check` job.

**Name CBaseObject's ApplyDefaultValues slot and CGameObject's weak handle (reflection-open) (#781, 2026-12-01).**

Two placeholders that every reflected class under `CGameObject` reached:

- **`CBaseObject::vf_0x18` is `ApplyDefaultValues`** (name inferred). Slot 3 of the virtual table of
  `base::core::CBaseObject` and of all its subclasses (1,120 tables hold `fn_7100023854` there; CGameObject's
  is 0x7101a218d8) is `fn_7100023854`: it runs `fn_71000e7b5c` over each field entry of the object's class,
  and that sets a field from its `DefaultValue` attribute (the key the reflection's string table
  `fn_7100031894` keeps at +0xda8; `src/base/reflection/UnkReflFieldWalk.cpp`) and enters fields of class
  type. Constructors call it directly right after construction. `data/class_methods.csv` names the slot;
  `tools/rename.py` names the function `CBaseObject_ApplyDefaultValues` (a free function, since its 40
  callers are constructors that call it directly on their own views), and its definition calls the getter
  through the declared `base::core::CBaseObject` instead of a private view of the virtual table. The two
  hand-written calls through the slot (`CCameraFX_OscillationShake`, `CCameraFX_RandShake`) were renamed
  where Clang reported them (host Clang, the port sweep's flags).
- **`CGameObject::pad_0x8` is `WeakHandle* weak_handle`.** The constructor `fn_7101043904` zeroes it, the
  destructor `fn_7101043934` clears the handle's back-pointer at +0x10 and drops a count (calling slot 2
  when it reaches zero), and slot 5 (`fn_7100233f40`, in 670 tables) returns its address: it is the
  counted weak handle the tree already describes in `game_s2/UnkWeakHandle.h` (vtable, count at +8,
  target at +0x10, created on first use). That type is reused, not viewed again; it is renamed
  `WeakHandle` (inferred) in the 785 files that use it, and its header is now `game_s2/WeakHandle.h`.
  `gen_classes.py` gains one spelling, `WeakHandle*`, written with a forward declaration ahead of the class
  rather than an include (a pointer member needs no more); a test covers it.

**Briefs I and J for 2026-12-01 (#783, 2026-12-01).**

Two briefs for the Duet channel, each due by 07:50 US Eastern on 2026-12-01:

- `I_overnight_name_read.md` ($25): a blind read of the ~100 inferred names cloud sessions landed overnight (#760, #763, #764, #766, #769, #770, #773), with reverts.
- `J_equiv_digest_type_renames.md` ($25): make equivalence digests survive a type rename inside mangled names, which forced re-judging after #721, #724, #733, #746 and #774.

No code, data or generated file changes.

**StrIdInline constructors in their own header, included only by their callers; their callers counted steered (#780, 2026-12-01).**

The string-id constructors that take the tag `StrIdInline` (`StrIdBase`'s, `CStrId`'s, `CFilePathStrId`'s) carry `always_inline`. Their in-class definitions put that attribute in reach of every source that names `CStrId`: about 3,400 generated reflection functions that never call them were kept out of `reflection-declared` by it (`refl_families.py --census`, first blocker "CStrId: `__attribute__((always_inline))`"). On the coordinator's terms (the same as #777):

- **Declared in the class, defined elsewhere.** `include/base/global/CStrId.h` and `CFilePathStrId.h` keep the three constructors declared, with no attribute and no body. Their `__attribute__((always_inline)) inline` definitions move, unchanged, to a new header, `include/base/global/StrIdInline.h`.
- **Only their callers include it.** 22 hand-written sources that build the tag (and the 25 drafts that do, so they keep compiling as they were graded); two sources that only had an unused `using base::global::StrIdInline;` lose that line. `CClass.h` and `ReflectedClass.h`, whose `*_INLINE_NAME` class macros pass the tag, do not include it.
- **The generator emits the include** in exactly the 14 generated files that use the tag or an `_INLINE_NAME` macro (the six base library getters, seven default-value files, `registration_02.cpp`): `gen_reflection.with_strid_inline_include` in the final pass and in its own trial compiles; `refl_attrs` includes it in its candidate scratch build. Unit tests: `StrIdInlineInclude` in `tools/tests/test_gen_reflection.py`.
- **The steering form still counts where it is used.** `tools/fakematch.py`, kind `inlining`, now also finds a call of a header's inlining definition chosen by a tag: a tag is an empty struct that is a parameter type of a definition with an inlining attribute in a header under `include/` (today exactly `StrIdInline`); building one (`StrIdInline()`, `StrIdInline{}`) is a hit in the function it is in, and when it is in a type the file defines (a constructor or a default member initialiser), a hit in each function of the file that builds an object of that type (`UnkTip`, `UnkSanc_A3_b71`, `env_move::CEnvironmentData`). Tests in `tools/tests/test_fakematch.py`.
- **`progress.py --quality` sees functions known by an alias.** `CFilePathStrId::CFilePathStrId(const char*, bool)` is in check.py's cache as `fn_71000166c8`, an `__attribute__((alias(...)))` its source sets (Clang 9 ignores an asm label on a constructor), so no hit attributed to the constructor reached it. `quality_by_address` now reads a source's aliases and matches a hit under the name of the function the alias stands for (`progress.aliases`, tested). This also moves `UnkRegistryEntry::UnkRegistryEntry` (`fn_710002003c`, `src/base/UnkResFactoryRegistry.cpp`), whose own `inlining` attribute had gone uncounted for the same reason.

Every function that builds the tag is now `match_steered` (or not `O` at all): 22 hand-written functions, checked with `progress.quality_by_address` (17 that only the tag steers, plus `fn_71004ff028`, already steered by its `flatten`, and `fn_7100f44fd8`, `fn_71000f7800`, `fn_71001c8294`, which do not match). In the 14 generated files the attribute is in reach through the included header (`refl_families.reach` finds it at step 1 in `CAreaFXComponent::refl_AddFields`), so none of their functions is counted `reflection-declared`.

### The steering form remains in those callers

No attribute-free form matched. With one inline header constructor and no attribute, `-Rpass=inline` gives: the null-string sites cost 235 or 250 against a threshold of 250 (eight would inline, the five at 250 would not); every literal or runtime string costs 450 to 485, including the tagged literal sites the original does inline (the six base-library reflection getters, `CVariable`'s and the sound system's initialisation, the host arguments, the Lua path ids), while game code's literal sites call the constructor out of line; and the out-of-line copy is one function (`fn_71000003d4`, and `fn_71000166c8` on the file-path pool), which an inline header definition would emit in every object that uses it. So the attribute stays, in those callers only, and counts against them.

### Generator repair found on the way

`verify.py --regen gen_reflection` failed on `main` before this branch: since the value-type getters were spelled by type and `UnkReflTypeOf.h` deleted, nothing declared the twelve value-type getters (`fn_7100009658`, `fn_710000abbc`, ...) that `refl_attrs`'s candidate attribute functions call by address, so the candidate build did not compile. `refl_attrs` now declares them as it declares every other type getter, and `gen_reflection.types_by_type` drops a keyed getter's declaration that nothing else names (the field macros had already written its uses by name) instead of adding an unused explicit instantiation declaration for it (test `test_a_getter_only_declared_loses_its_declaration`). With both, the regenerated tree is the committed one plus the 14 includes and five lines fewer: two files lose an orphaned `extern template` declaration and its forward declaration (`CFadeScreenTrack.cpp`, `CLogicShapeComponent.cpp`); a second pass changes nothing.

### Headline (`progress.py --quality`), a correction

| | Matching and clean in form | Hand-written with a steering form |
|---|---|---|
| `main` (97cd407eb plus #779) | **22.29%**, 12,527 functions | 550 functions, 1.01% |
| this branch | **22.21%**, 12,507 functions | 570 functions, 1.09% |

The headline goes **down by 20 functions (0.08 points)**. That is a correction, not a loss: these functions were counted clean while the attribute that makes them match sat in a header the tool did not read. 18 of the 20 are the tag's callers that `O` matched with no other form (including `fn_71000166c8` through its alias); the other is `fn_710002003c`, whose own attribute the alias reading now sees. No match is lost (`lost_matches.py`: none; `check.py --update`: O 96,186 -> 96,186).

### Reflection sub-families (`refl_families.py --census`)

| Sub-family | `main` | this branch |
|---|---|---|
| `reflection-declared` | 1,506 functions, 16,064 bytes | **4,084 functions, 411,832 bytes** |
| `reflection-open` | 8,747 | 6,169 |

The next five first blockers in reach: `CBehavior`: `pad_0x10` (610 functions), `name`: `UnkStrId` (593), `CCharClassComponent`: `pad_0x30` (502), `CComponent`: `pad_0x30` (145), `CParams`: `pad_0x8` (128).

### Gates

`verify.py --version 2.1.0 --regen gen_reflection`: PASS (gen_classes, gen_reflection, gen_lift; check.py --update O 96,186 -> 96,186, 0 regressions; policy 0 problems; decl_check; name_check). `lost_matches.py`, `decl_check.py --strict`, `struct_check.py` (all `--base origin/main`), `fakematch.py --base origin/main` (the new `inlining` hits are the tag's callers), `fakematch.py --unset --strict`, `rename.py --check`, `rename_global.py --check`, `gen_classes.py --check`, `gen_commands.py --check`, unit tests: pass.

**refl_families: inlining attributes through fakematch's kind, not a pattern of its own (#779, 2026-12-01).**

A follow-up to #775 and #777. `tools/refl_families.py` carried its own `_INLINING` pattern for `always_inline`, `noinline` and `flatten`, because `tools/fakematch.py` had no kind for them. #777 added that kind, `inlining`, to `fakematch.PATTERNS` and to `progress.STEERING`, which the rule already reuses. So the rule's own copy is removed, and the rule now takes inlining attributes from `fakematch.py`'s detector like every other steering form. The docstring says so.

No change in behaviour. The tool unit tests pass unchanged, including the rule's `test_steering_forms`, which covers every attribute spelling. `refl_families.py` gives the same table: `reflection-declared` 1,506 functions (16,064 bytes), `reflection-open` 8,747. `gen_commands.py --check` passes.

**CStrId: typed CRntString in the pool entry; no union casts in the string-id moves (#778, 2026-12-01).**

`include/base/global/CStrId.h` loses its casts and steering unions where a typed form compiles to the same bytes. Bytes are identical (`check.py`).

- **`StringPoolEntry` holds a typed `CRntString string`** at 0x10 to 0x40, in place of six loose fields (`text`, `length`, `allocator`, `owns_allocator`, `u32 hash[2]`, `borrowed`). The comment already said the original has a `CRntString` there. `Key()` returns `string.key`, and `String()` returns `string`: no `reinterpret_cast` is left in either. The two-word bucket hash (`hash[0] ^ hash[1]`) is now `StringPoolEntry::Hash()`, `(u32)(key ^ (key >> 32))`, which Clang 9 compiles to the same `ldp` + `eor`. `CStrId::Hash`, `CFilePathStrId`, `CRntDictionary` and six sources use it. 24 sources that read `->text` now read `->string.data`. Two `reinterpret_cast<const CRntString*>(&...->text)` in sources became `->string`. `CStrId.h` now includes `CRntString.h`.
- **The `union Slot` casts are gone.** With the project's flags (`-fno-strict-aliasing`, and the sources' own `build-flags`), a plain `other.data = &g_string_pool->empty` compiles identically in all 46 users. That made `ReleaseAndTakeReloading` the same as `ReleaseAndTake`: all 16 of its users compile identically with either. So the member is removed and its callers use `ReleaseAndTake`. `MoveConstructReloading` becomes `MoveConstruct`, since "reloading" no longer describes anything. The rename is scripted over 46 files and checked by the build.
- In `CBossAIComponent_StartCombat_l3b0754.cpp` and `UnkTU1176_StartCombat_l77561c.cpp`, a local `TextOf` returns the entry's pointer by `const char* const&` to a callee that takes it by reference. Now that the member is `char*` (`CRntString::data`), binding that reference needs the same `reinterpret_cast<const char* const&>` the call already uses for `tag.data`; without it a temporary is made and both functions stop matching. The cast moves out of the shared header into these two helpers, with a comment.

**Brief F: two partial views merge into one layout (#772, 2026-12-01).**

Before: two placeholder structs were written out as a full layout in one file and as opaque padding (with at most one named byte) in the others:
- `UnkWaterPuzzle_b43a3`: the full 0x40-byte layout in `UnkUnit371_Init_b48.cpp`; padding with one `bool field_0x14` in `CWaterPlatformUsableComponent_b43.cpp`.
- `UnkStruct_0x48`: `UnkStruct_0xc* entries` plus padding in `src/compiler_id/fn_71001243ac.cpp`; 0x48 bytes of padding in `fn_7100124344.cpp` and `src/game_s7/fn_710012431c.cpp`.

After: each file carries the full layout. `UnkWaterPuzzle_b43a3` now lives in `include/game/UnkWaterPuzzle_b43a3.h`, and the b43 file's one access uses the full view's name (`flag_0x14`). `UnkStruct_0x48` has the same text in its three files (with a forward declaration of `UnkStruct_0xc` where the file doesn't define it); it stays in the sources because the header move needs `UnkStruct_0xc`, which only one file defines.

| `tools/struct_check.py` | origin/main | this PR |
|---|---|---|
| names in more than one file | 203 | 202 |
| definitions beyond the first | 416 | 415 |
| same text everywhere | 75 | 76 |
| different texts | 128 | 126 |

How the merge was checked: the host Clang's record layouts for every file before and after, every named field at its old offset, the merged size equal to the largest view's; then each changed source's x86-64 disassembly and relocations are identical before and after. The byte proof is CI's `check` job.

**CRntVector: drop the GrowAt hook for flatten; fakematch counts inlining attributes as steering (#777, 2026-12-01).**

`CRntVector::GrowAt` had an inlining hook, `UNK_VECTOR_GROW_AT_ATTR`. The header defined it empty; 35 sources defined it as `__attribute__((always_inline))` before including the header (one more defined it empty). The hook was an `Unk`-named macro and a steering form, and it sat in the class block, which puts it in reach of every function that holds a `CRntVector` (2,236 `reflection-declared` functions, through `CType::m_derivedTypes`). This change removes it. `GrowAt` is now a plain member. The 42 functions that need it inlined carry `__attribute__((flatten))`, with a one-line comment above each. Bytes are identical.

**The steering form remains in those 42 functions. No attribute-free form matched.** `flatten` is an inlining attribute, so these functions are steering-form functions, and this pull request makes the tools say so (below). The hook is gone from the shared header, so code that never inlines `GrowAt` no longer has a steering form in reach.

### Why no attribute-free form

The hook's 35 users fall into two groups:
- **The out-of-line copies (35 functions in 27 files; `fn_7100122590` already had `flatten`).** Each is `fn_<addr>(CRntVector<T>* v, u32 i) { return &v->GrowAt(i); }`: the original's out-of-line `GrowAt` for that `T`, one copy per unit. The tree names the copy by address with a wrapper, so the wrapper has to contain `GrowAt` whole. Clang 9 does not inline it unprompted: with the hook removed, `-Rpass-missed=inline` reports costs of 355 to 630 against a threshold of 250.
- **Real callers that inline it (7 functions in 5 files).** These are `fn_71007a9048`, `fn_7100fdcf2c`, `fn_7100e7a110`, `fn_71000e1518`, `fn_71000e1660`, `fn_71001fcf54` and `fn_71001fd330`, over `u8` or pointer elements. Their cost is 320 against 250. The functions that call `GrowAt` out of line, as the original does, cost 345 to 350, plus one at 285 in `fn_710013b0e0` (minor, non-matching). A single threshold could separate these groups (an explicit `inline` would give the 325 hint threshold), but it would also inline the 285 site, whose source (a minor non-match whose note says it has the original's calls) calls `GrowAt`. The wrappers would still need forcing. I did not look for a rewrite of `GrowAt` that is 70 cost units cheaper with the same code; the wrappers would need it forced in any case.

So the inlining stays a steering form, now on each function it steers (where a reviewer sees it) rather than as a header-wide hook. `flatten` reproduces the forced inlining exactly: every function in all 36 files compiled identically before and after, compared with disassembly and relocations. It also has precedent in the tree (`fn_7100122590`, and `fn_710105fb10` in `SLogicPathNode_Paths_ovb0030.cpp`). The header comment on `GrowAt` records the costs.

Four files defined the hook but never inline `GrowAt` (`sound/CMusicManager.cpp`, `UnkTU2621_Save`, `UnkTU277_Conditions`, and `UnkTU252_Setup`, which defined it empty). Their definition is removed. Six comments that only described the hook are removed with it.

**Brief F: nine same-text types move to headers (#771, 2026-12-01).**

Before: nine types were written out, with the same text, in more than one source file each: `UnkBoundValueArray`, `UnkBoundValueString`, `UnkFreedVectorRecord`, `UnkVectorPair`, `UnkIdListOwner` (template), `UnkClassEntryContext`, `UnkReleasedStrId`, `UnkReleasedStrIdT` (template) and `UnkIdValues`.

After: each lives in one header (`include/game/UnkBoundValueArray.h`, `UnkBoundValueString.h`, `UnkFreedVectorRecord.h`, `UnkVectorPair.h`, `UnkIdListOwner.h`, `UnkReleasedStrId.h`, `UnkReleasedStrIdT.h`, `UnkIdValues.h`, and `include/base/UnkClassEntryContext.h`), and the 18 sources that wrote one out include it instead.

This branch is built on #767 (the five renames apart), so until #767 merges its diff shows that commit too. The new commit is "Nine same-text types move to headers".

| `tools/struct_check.py` | origin/main | this PR |
|---|---|---|
| names in more than one file | 203 | 190 |
| definitions beyond the first | 416 | 389 |
| same text everywhere | 75 | 67 |
| different texts | 128 | 123 |

Why these could move now: `UnkReleasedStrIdT`'s second, different text is renamed apart in #767, which left every remaining copy of it the same, and a rerun of the move on the current tree took these nine. The other 67 same-text names stay put, mostly because their copies sit in files that already get the type from a header under another name, inside `#pragma pack`, `#if` or an anonymous namespace, in `src/` headers, or in the reflection files this brief stays out of.

Acceptance test: every changed source compiles with the host Clang and the port sweep's setup, and its x86-64 disassembly and relocations are identical to origin/main's. The byte proof is CI's `check` job.

**refl_families: placeholders in any case and steering forms in reach open a function (#775, 2026-12-01).**

`tools/refl_families.py` decides which generated reflection functions may count toward the headline once their read passes (`reflection-declared`: nothing unreadable in reach). A pre-read spot check found the rule passing things a strict reader would fail: the hook `UNK_VECTOR_GROW_AT_ATTR` in `CRntVector::GrowAt` (in reach of 2,236 declared functions through `CType::m_derivedTypes`), because `progress.PLACEHOLDER` matches `Unk` only in mixed case, and the `__attribute__((always_inline))` constructors of `StrIdBase` and `CStrId`, because the rule looked for no steering form other than an offset cast.

Placeholders and forms the rule now treats as unreadable anywhere in reach (`OPEN`):
- placeholder names in any case: `UNK_...`, `Unk_...`, `FN_<addr>`, `FIELD_...`, `VF_<slot>`, alongside `progress.PLACEHOLDER`'s own spellings. `UnkNoArg`, `Unknown` and `unknown` still pass.
- the headline's steering forms, `progress.STEERING`, matched by `tools/fakematch.py`'s own detectors (`fakematch.PATTERNS`; offset cast, `volatile`, empty block, asm barrier). They are reused, not copied. The `asm(` label pattern now also catches `asm volatile(`.
- an inlining attribute: `__attribute__((always_inline|noinline|flatten))` and `[[gnu::...]]`. CLAUDE.md lists inlining attributes as a steering form, but `fakematch.py` has no kind for them, so this pattern lives in the rule. `fakematch.py` and `progress.py` are unchanged.

Not detected: steering unions (the anonymous unions around `StringPoolEntry::ref_count` and `reads`, and `union Slot`) and a plain `reinterpret_cast` with no offset. No textual test separates these from honest uses. The `CStrId.h` pull request deals with the ones in reach.

Unit tests use made-up text: placeholders in any case, each steering form (and things that must not match: `aligned`, `__builtin_memcpy`, an empty `for (;;) {}`, a plain `reinterpret_cast`), and a class whose by-value member's type carries the hook or an `always_inline` constructor.

Because the rule's commit changed, any `family_reads.csv` row for these sub-families becomes stale, as it should.

**Types F11: UnkWidgetMember from the binary, UnkReleasedStrId records to headers (#776, 2026-12-01).**

Before:
- `UnkWidgetMember` was written out in eleven `src/game_s1` widget constructors and in `include/game/UnkWidgetMember.h`, as 8 bytes in three files and 0x38 bytes in the rest. `fn_710020d0dc.cpp` named a byte at +8 of it. A twelfth copy had been renamed apart as `UnkWidgetMember_710020a18c`, in a header of its own.
- The CCollider (`fn_7100d3d424`), CGameBlackboard (`fn_7100aee918`), CFXPool (`fn_710104f600`, `fn_710104ee34`) and `fn_7100241948` copies of one assignment family each wrote out the same eleven records built on a string id: `UnkCountedIds`, `UnkIdValues`, `UnkIdValues4`, `UnkIdArrayOwner`, `UnkIdPairValue`, `UnkValuesIdRecord`, `UnkValuesIdArrayRecord`, `UnkValueIdIdArrayRecord`, `UnkFreedIdArray`, `UnkIdArrayRecord` and `UnkIdValuesBlock`. Three of them, and CTunable's `fn_71001358e0`, also wrote out that id (`UnkReleasedStrId`). The two CFXPool files named it through their own template alias.
- `UnkPlayerObject` was three partial views in the `fn_710048a*` files of CChozoWarriorXUltimateGrabAttack: `field_0x50` in one, `field_0x54` in another, two virtual-call helpers in the third.

After:
- `UnkWidgetMember` is one 8-byte definition in its header, and every widget constructor includes it. The size comes from the game binary: each of the widget factories `fn_7100151090`..`fn_7100151360` allocates an object and stores only its pointer into the returned member. The byte that `fn_710020d0dc` wrote now belongs to the widget, as `field_0x110`. `UnkWidgetMember_710020a18c` (same text) folds back into `UnkWidgetMember`, and its header is removed.
- `UnkReleasedStrId` moves to `include/base/UnkReleasedStrId.h`, and the eleven records move to `include/game/UnkReleasedStrIdRecords.h`. The CFXPool files keep their template for their other pool's id.
- `UnkPlayerObject` has one layout, with both fields and both helpers, in `include/game/UnkPlayerObject.h`.

| `tools/struct_check.py` | origin/main | this PR |
|---|---|---|
| names in more than one file | 199 | 185 |
| definitions beyond the first | 409 | 351 |
| same text everywhere | 76 | 64 |
| different texts | 123 | 121 |

How it was checked: each changed source's x86-64 disassembly and relocations are identical before and after, using the host Clang with the port sweep's flags. The byte proof is CI's `check` job.

Left as they were: the remaining different-text names are mostly generic placeholders (`UnkOwner`, `UnkSelf`) that name unrelated objects. Renaming those apart changes function signatures that headers declare. The others are partial views that give one offset two different pointer types.

**Name 13 functions in 10 classes of naming range 2 (inferred) (#773, 2026-12-01).**

Before: 13 functions in 10 classes of naming range 2 (0x710058a369 to 0x710079f5c0, by each class's lowest function address) were still called `fn_<addr>`.

After: they carry inferred names (`name_source` `inferred`), applied with `tools/rename.py` with one reason each. Names only: no code, layout or struct changes.

**How the functions were chosen.** Every function in range 2 that is still `fn_<addr>` on today's main, matched, not referenced from a generated directory and not judged in an earlier batch (#658, #663, #760, #764): the 204 functions left in the higher classes of the range (33 class groups, some holding functions from other units). I re-checked each was still unnamed on main before drafting. 13 got names; the other 191 are declined below with a reason each. Most of what was nameable is destructors tied by vtable and unit initialisers; most declines are library and container code, free helpers, and overrides whose verb rests only on unnamed callees.

**Class-prefix gate (#742).** `tools/name_prefix_check.py` could not run here: it needs the Ghidra export (`build/ghidra_export/2.1.0/main_functions.jsonl`), which this environment cannot download. I applied its rules by hand, and so did both reviewers: every prefix below rests on (a) a vtable tie to the class's `refl_Construct`, (b) a first parameter of the class whose highest offset is past every base class and inside the reflected size, or (c) being the static initialiser of a unit whose first class hint is the class. Names whose prefix rested on unit membership alone were declined. Please rerun the gate where the export exists.

**Names** (evidence is what the code shows; offsets are into the object named):

| address | name | evidence |
|---|---|---|
| `0x71006d40e4` | `CTakumakuAIComponent_Destroy` | destructor: stores the vtable g_unk_7101a67e00+0x10, destroys the CTakumakuDashAttack embedded at +0x146d0 (its vtable g_unk_7101a67a90+0x10, listener at +0x40, then fn_71003606c0) and ends in the base destructor fn_7100369380. Prefix (a): CTakumakuAIComponent::refl_Construct (0x71006d62bc) stores the same vtable g_unk_7101a67e00+0x10 |
| `0x71006d4188` | `CTakumakuAIComponent_DeletingDestroy` | same body as 0x71006d40e4 (vtable g_unk_7101a67e00+0x10, attack at +0x146d0, base fn_7100369380) followed by operator delete of self. Prefix (a): same vtable as CTakumakuAIComponent::refl_Construct (0x71006d62bc) |
| `0x71006ef2c0` | `CYamplotXAIComponent_Destroy` | destructor: stores the vtable g_unk_7101a6ae18+0x10, destroys the member at +0x147c8 (fn_71002b6094), releases the ref-counted pointers at +0x14778 and +0x14770, runs fn_71003606c0 on the attacks at +0x146f8 and +0x146c8, then the base destructor fn_7100369380. Prefix (a): CYamplotXAIComponent::refl_Construct (0x71006f3190) stores the same vtable g_unk_7101a6ae18+0x10 and builds the same members (+0x146c8, +0x146f8, +0x147c8) |
| `0x71006ef388` | `CYamplotXAIComponent_DeletingDestroy` | same body as 0x71006ef2c0 (vtable g_unk_7101a6ae18+0x10, members +0x147c8/+0x14778/+0x14770/+0x146f8/+0x146c8, base fn_7100369380) followed by operator delete of self. Prefix (a): same vtable as CYamplotXAIComponent::refl_Construct (0x71006f3190) |
| `0x71006e5b10` | `CXParasiteAIComponent_InitStatics` | static initialiser of unit 1101: registers the enum "CXParasiteAIComponent::EXParasiteBehaviorType", inits the class id "CXParasiteAIComponent" and the ids "v3StayPos", "v3PowerBombPos", "fInitTime", "fWanderTime", "bCanBeAbsorbed", "bIsBeingAttracted", "sEntityName", "bResetWanderCenter", "Speed", "Angle", "AbsorptionAngle", "traileffect" into g_unk_717270b898, then calls CXParasiteAIComponent::refl_GetClass (fn_71006e5f28) and the header registration fn_710009ec00. Unit 1101 holds only this function; its hint comes from that getter call, and the class's methods sit in unit 1102. Prefix (c): tools/tu_map.py gives unit 1101's first class hint as CXParasiteAIComponent |
| `0x71006eb628` | `CXParasiteAIComponent_SetBeingAttractedToPowerBombPos` | zeroes +0x146f0 (u64) and +0x146f8 (u32) (meaning not shown), then, in the blackboard section g_unk_71726b7cb8 when the blackboard's lock byte +0xe8 is clear, sets the bool id g_unk_717270b8e0 (= g_unk_717270b898+0x48, inited "bIsBeingAttracted" by 0x71006e5b10) to true and the vector id g_unk_717270b8c0 (= +0x28, "v3PowerBombPos") to the given position. Prefix: it sits in unit 1102 (CXParasiteAIComponent) and uses the ids CXParasiteAIComponent_InitStatics sets up; (b) highest offset +0x146f8 is past CBehaviorTreeAIComponent's 0x146c8 and inside CXParasiteAIComponent's reflected 0x147c0 |
| `0x710073043c` | `CCharClassBillboardComponent_ReadFromFile` | calls the base read fn_71011aced4(self, file) (the same base CCharClassCollisionComponent_ReadFromFile 0x710079a840 calls) and, when it succeeds, reads from the CRntFile with CRntFile_ReadCString/CRntFile_Read: a name stored as a string id at +0xd0, a count of requests (an id string, then 4,4,4,1,4,4,4-byte values) each handed to the unnamed object g_unk_71726da048 via fn_7100e1cd34, then a second name string (the id at +0xd8 is built from the first name), a count of records (id string, 1-byte flag, a count of 12-byte offsets) each handed to fn_7100e1cfec; returns the base result; the class's own constructor fn_710072f1a4 builds the ids at +0xd0 and +0xd8; (b) reaches +0xd8, past CCharClassCollisionComponent's 0xd0 too, beyond CCharClassComponent (0x58) and inside CCharClassBillboardComponent (0x168) |
| `0x71007462fc` | `CSwarmAttackComponent_Destroy` | Complete-object destructor: stores g_unk_7101a6da50+0x10 at +0x0 and g_unk_7101a6da50+0x1f0 at +0x40, the same two vtable stores CSwarmAttackComponent::refl_Construct (0x71007468a4) makes; drops the counted reference at +0x140 (calls its slot 0x10 when the count reaches zero), then calls the base destructor fn_7101135ff0. Its deleting twin is fn_7100746368. Prefix: (a) vtable tie. |
| `0x71008a3540` | `CLandmarkComponent_InitStatics` | Unit static initialiser (COMPONENT_TU_INIT): InitHeader on g_unk_717272dea0, calls CLandmarkComponent::refl_GetClass (0x71008a2d70), registers the header type (+0x28) in list g_unk_717272de88, builds the component id g_unk_717272dec0 from the string "LANDMARK" and registers its CStrId_Destroy at exit. Same macro as CCameraRailComponent_InitStatics. Prefix: (c) tu_map unit 1353, first hint CLandmarkComponent, initialiser = this address. |
| `0x7100911630` | `CLogicCameraComponent_InitStatics` | Unit static initialiser (COMPONENT_TU_INIT): InitHeader on g_unk_7172735888, calls CLogicCameraComponent::refl_GetClass (0x7100910320), registers the header type in g_unk_7172735660, builds the id g_unk_71727358a8 from "LOGICCAMERA" with an at-exit CStrId_Destroy. Prefix: (c) tu_map unit 1399, first hint CLogicCameraComponent, initialiser = this address. |
| `0x7100912900` | `CLogicPathComponent_InitStatics` | Unit static initialiser (COMPONENT_TU_INIT): InitHeader on g_unk_7172735b70, calls CLogicPathComponent::refl_GetClass (0x71009120e4), registers the header type in g_unk_7172735b68, builds the id g_unk_7172735b90 from "LOGICPATH" with an at-exit CStrId_Destroy. Prefix: (c) tu_map unit 1401, first hint CLogicPathComponent, initialiser = this address. |
| `0x7100a10980` | `CSonarTargetComponent_InitStatics` | Unit static initialiser (COMPONENT_TU_INIT): InitHeader on g_unk_7172743a50, calls CSonarTargetComponent::refl_GetClass (0x7100a10580), registers the header type in g_unk_7172743a48, builds the id g_unk_7172743a70 from "SONAR_TARGET" with an at-exit CStrId_Destroy. Prefix: (c) tu_map unit 1521, first hint CSonarTargetComponent, initialiser = this address. |
| `0x71007937f0` | `CCharClassMultiModelUpdaterComponent_Destroy` | Destructor body: stores g_unk_7101a6f6b8+0x10 at +0x0, the vtable CCharClassMultiModelUpdaterComponent::refl_Construct (0x7100793918) stores (not CMultiModelUpdaterComponent's, despite the file it sits in); clears the id table at +0x80 (fn_71000db40c), releases the two handles still held through the registry at +0xa0, then calls the base destructor fn_7100792448. Its deleting variant is the already-named CCharClassMultiModelUpdaterComponent_DestroyAndDelete (0x710079385c), which runs the same steps. Prefix: (a) vtable tie. |

**Declined** (left as `fn_<addr>`):
- CRedenkiSwarmControllerComponent: `0x710064f3b4` (reset-like override (base fn_7100747f74, zeroes +0x530/+0x538, empties a list); verb rests on unnamed calls); `0x7100655e80` (state handler moving toward a goal/area; purpose not plain from unnamed callees); `0x710065adec` (per-dt state handler with timers and path distances; verb rests on shape); `0x7100656bd0` (looks up an effect via unnamed manager and passes it to fn_710074e190; purpose not plain); `0x710064fe44` (takes dt, accumulates time inside an area then calls unnamed base; verb rests on shape); `0x7100658944` (returns 1000 or a 200-400 blend of an angle; meaning of the value is a guess); `0x7100655280` (sets up a member with an effect from unnamed manager; purpose not plain); `0x7100650d20` (switch on state calling per-state slots with dt; verb rests on shape); `0x7100650158` (returns a tuning table entry in mode 2 else unnamed base; purpose not plain); `0x71006503ac` (after unnamed base, starts accepted group members; verb rests on unnamed calls); `0x7100655390` (route check via unnamed fn_710073cbe4 with player-state gating; purpose not plain); `0x7100656238` (distance check that changes state; purpose not plain); `0x7100658310` (appends a route from unnamed fn_710073cbe4 to a path; prefix and verb not earned); `0x710065a37c` (sets up a member's effect, duration and timing; purpose not plain); `0x710065a7dc` (container helper (grow-and-index of 0x28-byte cells), not the class); `0x710065ab50` (member message handler over unnamed base fn_710074ddd8; purpose not plain); `0x710065b430` (container instantiation (vector reserve), not the class); `0x710065b578` (container instantiation (vector resize), not the class); `0x7100650260` (after unnamed base, mode-2 point search; verb rests on unnamed calls); `0x710065b01c` (free helper on two vectors (no self); prefix not earned); `0x71006524d8` (unnamed check then sets mode and target or calls a slot; purpose not plain); `0x7100657440` (one-line forward to unnamed fn_7100657478 with extra fields; verb rests on unnamed callee); `0x7100650ce4` (sets +0x25c then calls one of two slots; purpose not plain); `0x71006572f0` (stores a state at +0x530 and runs a per-state handler, but no string or reflected member names the state; the name would rest on shape).
- CTakumakuAIComponent: `0x71006d56d0` (toggles animation id 0x200 from an unnamed above-check; prefix not earned (base offsets only)); `0x71006d57f8` (height comparison with target; prefix not earned (base offsets only)); `0x71006d4d4c` (placement-new of a request struct, not the class); `0x71006d45f0` (distance check over unnamed calls; prefix not earned); `0x71006d4fdc` (animation motion reach; prefix not earned (owner only)); `0x71006d5990` (picks a timeline id per event; prefix not earned (owner only)); `0x71006d6038` (sets a layer node value; prefix not earned (owner only)); `0x71006d5bf8` (sends an animation id and sets timer fields; purpose not plain); `0x71006d5d68` (distance > 10 check over unnamed call; prefix not earned); `0x71006d5ba8` (event-6 dispatch to 0x71006d5bf8; callee unnamed, prefix not earned); `0x71006d58f4` (id comparison helper ignoring self; prefix not earned); `0x71006d58b0` (id comparison helper ignoring self; prefix not earned); `0x71006d445c` (unnamed base fn_7100369650 then resets +0x14748/+0x14750; verb rests on unnamed base); `0x71006d5da4` (shifts a point and sets its y from target fields; purpose not plain); `0x71006d4940` (message handler over unnamed base fn_710036974c; purpose not plain).
- CVulkranAIComponent: `0x71006dc870` (picks an animation id for kind 6; prefix not earned (owner/tuning only)); `0x71006dcdec` (emits a track value once and sets fields; purpose not plain); `0x71006dcfa8` (registers owner with an unnamed manager; verb rests on unnamed callees); `0x71006dd0c0` (timeline id setter via unnamed getters; purpose not plain); `0x71006dd25c` (timeline id setter via unnamed getters; purpose not plain).
- CXParasiteAIComponent: `0x71006e892c` (sets a blackboard vector after unnamed mode call; key not identified, prefix not earned); `0x71006eba00` (sets two fields then calls unnamed fn_71006ea3fc; purpose not plain); `0x71006e7754` (branch over unnamed calls and state 7; purpose not plain); `0x71006eb590` (reads bIsBeingAttracted and checks state; what the result means is not plain).
- CYamplotXStepAttack: `0x71006ed69c` (start check over fn_7100360b84 but reaches only +0x8; no vtable tie available, prefix not earned); `0x71006ed934` (base start fn_71003608ac override; declined by rule); `0x71006edb88` (builds params and calls unnamed fn_71006f4b0c; prefix and purpose not earned).
- CYamplotXAIComponent: `0x71006ef568` (unnamed base fn_7100369650 then resets state; verb rests on unnamed base); `0x71006f0f00` (melee override over unnamed base fn_71011065bc; purpose not plain); `0x71006f2fdc` (message handler that clears blackboard bCombat; reaches base offsets only, prefix not earned); `0x71006f0bc0` (navmesh query wrapper over unnamed calls; purpose not plain); `0x71006f2de0` (nearest of three candidates after unnamed base; prefix not earned); `0x71006f1ed8` (releases a target under animation-id conditions; purpose not plain); `0x71006f1d30` (scales an output after unnamed base; purpose not plain); `0x71006f0cc4` (update-like override over unnamed calls; verb rests on shape); `0x71006f2974` (scales a vector by 1.5 under an unnamed check; purpose not plain); `0x71006ef458` (init-like override over unnamed base fn_7100369490; verb rests on unnamed base); `0x71006ef540` (unnamed base fn_71003695fc then clears base offsets; prefix not earned).
- CAINavigationComponent: `0x71006f5104` (prefix not earned: self reaches only the owner at +0x30 (inside CComponent, 0x40); finds the index of the path point nearest the owner); `0x71006f4e78` (picks a path from a record kind (1, 7, 2) through unnamed tables and fn_71006fce10; purpose not plain and self typed only by placeholders); `0x71006f4d84` (verb rests on unnamed type check (fn_710009d50c against g_unk_717270d1c0) and unnamed fn_71006f4b0c; prefix not earned); `0x71006f4344` (destructor of a listener object (counted link at +0x18), not the component; no refl_Construct vtable tie); `0x71006f538c` (deleting form of the listener destructor 0x71006f4344; no class tie); `0x71006f540c` (forwards a value to every entry of the set at +0xb0 through unnamed vtable slot 0x68; verb not shown); `0x71006f549c` (same as 0x71006f540c through unnamed vtable slot 0x70; verb not shown).
- CPullOffGrapplePointComponent: `0x710082e1cc` (no vtable tie or reachable offsets for the class (self untyped, only the base test fn_710082cb24 and a message check); prefix not earned); `0x710082dad4` (copy of a listener destructor (counted link at +0x18), not the component; no class tie); `0x710082eec0` (deleting form of the listener destructor 0x710082dad4; no class tie); `0x71006f552c` (copy of the generic weak-handle helper fn_7100316018 (unnamed); free helper); `0x71006f5630` (copy of the generic weak-handle helper fn_7100316018 (unnamed); free helper); `0x710082efe8` (copy of the generic weak-handle helper fn_7100316018 (unnamed); free helper).
- CGrappleBeamComponent: `0x7100819798` (verb rests on the unnamed classifier fn_7100ac82bc and unnamed listener slots 0x160/0x168/0x170); `0x710081c3b0` (prefix not earned: self reaches only through unnamed fn_710081b920 (offsets +0x230 and below, inside CWeaponMovement)); `0x710081c15c` (destructor of a fixed-capacity list of 0x48-byte records (vtable g_unk_7101a75548); container, no refl_Construct tie); `0x710081c770` (deleting form of the record list destructor 0x710081c15c; container); `0x710081c124` (hands the grappled target to an unnamed visitor slot 0x180; verb not shown); `0x710081b920` (queries an unnamed owner component (fn_710117364c) with ids from unnamed tables; purpose not plain, reaches only +0x230); `0x7100700d58` (copy of the record array destructor fn_7100331700 for another type; container instantiation); `0x71007bafa8` (copy of the record array destructor fn_7100331700 for another type; container instantiation); `0x710081cad8` (copy of the record array destructor fn_7100331700; container instantiation); `0x71008da4f0` (copy of the record array destructor fn_7100331700 for another type; container instantiation); `0x710097e418` (copy of the record array destructor fn_7100331700 for another type; container instantiation); `0x710098caac` (copy of the record array destructor fn_7100331700 for another type; container instantiation); `0x7100820bc0` (libc++ std::sort helper for 0x48-byte entries; library instantiation); `0x7100821080` (libc++ std::sort helper for 0x48-byte entries; library instantiation); `0x710081bcd0` (the "hit" reading rests on an earlier inferred callee name and three unnamed class getters).
- CAIGotoPointNavigationState: `0x7100702618` (state class has no refl_Construct or vtable tie; params handler verb rests on unnamed fn_71007038f4/fn_710037c884); `0x7100702564` (generic delegate call on a holder of a reflected STarget value; no class tie); `0x71007021e8` (destructor storing vtable 0x7101a6bb48, which no refl_Construct stores (STarget has none); class not tied); `0x7100702238` (deleting form of 0x71007021e8; class not tied); `0x71007026f0` (verb rests on unnamed fn_7100703990; object class not tied).
- CAlternativeActionPlayerComponent: `0x7100711c88` (prefix not earned: reaches only the owner (+0x30) and its animation; request built from unnamed track slot 0x18); `0x71007121e0` (constructor of a request record (name, flags, descriptors), not the component); `0x710071263c` (reserve of a parallel-array container (rects plus string ids); container helper).
- CSamusAlternativeActionPlayerComponent: `0x7100712e04` (prefix not earned: class is the same size as its base (0xa8) and only the owner is reached; no vtable tie); `0x7100712fe4` (prefix not earned: reaches only the owner's inventory; class same size as base, no vtable tie).
- CCharClassProtoEmmyChaseMusicTriggerComponent: `0x7100717108` (prefix not earned: highest offset +0x9b8 is inside CBaseTriggerComponent (bCheckAllEntities at +0x9bc); update override after an unnamed base call).
- CAudioComponent: `0x710071f574` (verb rests partly on unnamed fn_7100719064; clears the levels at +0x118 but the rest is not shown); `0x7100719444` (reserve of the 0xb0-byte link array at +0x70; container helper); `0x710071cca8` (constructor of a 0xb0-byte sound link element, not the component); `0x710071f878` (clean-up of a 0xd0-byte sound slot element, not the component); `0x710071f97c` (copy of a 0xb0-byte sound link element, not the component); `0x710071e4ac` (verb rests on unnamed sound manager calls fn_710010807c/fn_7100108084); `0x710071faf4` (copy of a 0xd0-byte sound slot element, not the component); `0x710071f5ac` (copies a 32-byte block from +0x138 back to +0x118; "restore" and "group levels" rest on an inferred sibling name and unnamed callees (both reviews)).
- CAutofocusAimCameraCtrl: `0x7100723120` (first parameter is the camera holder (list at +0x58), not the ctrl; prefix not earned); `0x7100723408` (tunable members used (+0x24, +0x2c) are unnamed; purpose not plain).
- CBillboardCollisionComponent: `0x71007251e0` (verb rests on unnamed collider slot 0x78 (update override); placement purpose not proven).

(The rest of this description is in pull request #773.)

**Spell the twelve value-type getters by type; delete UnkReflTypeOf.h (reflection-open) (#774, 2026-12-01).**

The twelve value-type descriptor getters that `include/base/reflection/UnkReflTypeOf.h` declared by address
(`fn_7100005178` "unsigned", `fn_7100014768` "int", `fn_710000abbc` "float", `fn_710000d228` "bool",
`fn_7100009658` CStrId, `fn_7100007f84` CRntString, `fn_710000ad9c` CFilePathStrId, `fn_710000fd7c` CName,
`fn_71000081e8` "char const*", `fn_7100024504` / `fn_71000246e4` / `fn_71000248c4` CVector2D/3D/4D) are now
spelled by type in every hand-written source and draft: `base::reflection::ValueType<T>()`, the form
`ReflectedAttributes.h` already declares (`&PrimitiveType<T>::Get()`, or `PointerType<const char*>::Get()`).
The header is deleted; `ReflectedAttributes.h` no longer includes it. Its `UnkReflTypeOf<T>` map had no users.

- Plain calls: `fn_710000abbc()` becomes `base::reflection::ValueType<f32>()`.
- Template arguments: `TypeOf<fn_7100005178>`, `Set<fn_710000d228>`, `ReadInto<u32, fn_7100005178>` and the
  other local templates that take a getter now take `base::reflection::ValueType<T>`. These change the
  mangled names of the instantiations, but each is inlined where it is used; `check.py` shows no
  function's status changing and no relocation mismatch.
- 1,059 replacements in 355 files (297 under `src/` and `include/`, 58 drafts), made by a script over code
  only (comments and strings untouched). Comments that cite a getter's address as evidence are left as
  they are.
- `tools/equiv_test.py`: a callee named `PrimitiveType<T>::Get` (or `PointerType<T>::Get`) now resolves
  to the function `data/functions/` calls `refl_GetType<T>`, through `asmdiff.name_aliases`, as
  `check.py` already does. Without it the rejudged verdict of `fn_7101110e18` was "inconclusive";
  with it, it passes again (digest updated in `data/equivalence.csv`).

The generated sources that declare some of these getters by address themselves (`src/clones/`,
`src/reflection_statics/`, `src/reflection_types/enum_types_00.cpp`, `src/lifted/`) do not use the header
and are not changed here.

**Rename apart five file-local types sharing a placeholder name (Brief F, part 6) (#767, 2026-12-01).**

Before: five placeholder names were each used for unrelated types in different files: `UnkReleasedStrIdT`, `UnkBlock`, `UnkRecordIdArray`, `UnkRefListOwner` and `folded` (the holder whose static member stands for a getter the linker folded).

After: the file-local copy that differs from the others gets its file's suffix (the brief's rename-apart rule):
- `UnkReleasedStrIdT` in `src/game_s1/fn_71000d0378.cpp` → `UnkReleasedStrIdT_71000d0378`
- `UnkBlock` in `src/game_aca57c/fn_7100eac4c8.cpp` → `UnkBlock_7100eac4c8`
- `UnkRecordIdArray` in `src/game_aca57c/fn_7100e5f64c.cpp` → `UnkRecordIdArray_7100e5f64c`
- `UnkRefListOwner` (template) in `src/game_7100ece7fc/fn_7100f02528.cpp` → `UnkRefListOwner_7100f02528`
- `folded` in `CLogicCamera_TargetTyped_b49.cpp`, `CDisplayObjectContainer_TargetTyped_b49.cpp` and `CCollider_TargetTyped_b46.cpp` → `folded_b49`, `folded_b49_2`, `folded_b46` (comments that name the type follow it)

| `tools/struct_check.py` | origin/main | this PR |
|---|---|---|
| names in more than one file | 203 | 199 |
| definitions beyond the first | 416 | 409 |
| same text everywhere | 75 | 76 |
| different texts | 128 | 123 |

Why these five and not the other 77 single-file copies: a rename is kept only where every function head in the file that names the type is a function that no other file declares with that type name (so `decl_check --strict` has no new definition that names a type differently), no other type written in several files names it, and every symbol whose name changes still carries the `fn_<addr>` or `g_unk_<addr>` that `check.py` maps it by. 46 failed the first test, 6 the second, 2 the third (`UnkName`'s and `UnkValue`'s constructors, which carry no address), and 23 are in files the host build cannot compile or stop compiling once renamed.

Acceptance test: each changed source compiles with the host Clang and the port sweep's setup, and its x86-64 disassembly and relocations are identical to origin/main's once the new name is mapped back to the old (only mangled names change). The byte proof is CI's `check` job.

**Name the string pool's unread byte unused_flag (reflection-open, CStrId.h) (#761, 2026-12-01).**

`StringPool::unk_0x8` (`include/base/global/CStrId.h`) is `unused_flag` (inferred): a byte the pool's constructor
clears and nothing in the binary reads.

Evidence: the only access to it is the constructor's store (fn_710007fe68, at 0x710007fe94). None of the pool's
own functions (insert 0x71000801e4, find 0x71000804f8, release 0x71000803a4, destructor 0x7100080004) touches it,
and a scan of the whole text section that follows every load of either pool pointer through its GOT slot
(8,868 loads) finds no read of a byte at +8. The comment on the member says so. Declared rather than left as a
gap, because the matched constructor stores it (the coordinator's decision).

It was the last placeholder of `CStrId.h` and `CRntVector.h` that the waiting reflection functions reach (#755,
#756, #758, #759 cleaned the rest).

**Name 16 functions in 10 classes of naming range 2 (inferred) (#764, 2026-12-01).**

Before: 16 functions in 10 classes of naming range 2 (0x710058a369 to 0x710079f5c0, by each class's lowest function address) were still called `fn_<addr>`.

After: they carry inferred names (`name_source` `inferred`), applied with `tools/rename.py` with one reason each. Names only: no code, layout or struct changes.

**How the functions were chosen.** Every function in range 2 that is still `fn_<addr>` on today's main, matched, not referenced from a generated directory and not judged in an earlier batch (#658, #663, #760): 106 functions in 49 classes. I re-checked each was still unnamed on main before drafting. 16 got names; the other 90 are declined below with a reason each. Most of what was nameable is destructor pairs tied by vtable, attack overrides with the established `_Reset`/`_Update`/`_CanStart` forms, one constructor and one unit initialiser.

**Class-prefix gate (#742).** `tools/name_prefix_check.py` could not run here: it needs the Ghidra export (`build/ghidra_export/2.1.0/main_functions.jsonl`), which this environment cannot download. I applied its rules by hand, and so did both reviewers: every prefix below rests on (a) a vtable tie to the class's `refl_Construct`, (b) a first parameter of the class whose highest offset is past every base class and inside the reflected size, or (c) being the static initialiser of a unit whose first class hint is the class. Names whose prefix rested on unit membership alone were declined. Please rerun the gate where the export exists.

**Names** (evidence is what the code shows; offsets are into the object named):

| address | name | evidence |
|---|---|---|
| `0x71005eaafc` | `CCharClassKraidSpinningNailsAttack_Construct` | constructor: runs the shared base constructor fn_71005dbdd4, stores the vtable g_unk_7101a538e0+0x10 and sets up two empty vectors (capacity 10, growth 15, default allocator) at +0xf0 and +0x118; a second copy of the constructor body; CCharClassKraidAIComponent's constructor calls it on its member +0x630, the reflected oKraidSpinningNailsAttackDef of this type; (a) CCharClassKraidSpinningNailsAttack::refl_Construct (0x71005ef79c) calls the same base and stores the same vtable, and the class reflects tPatternsPhase1 (+0xf0) and tPatternsPhase2 (+0x118). Not CKraidSpinningNailsDef: its refl_Construct (0x71005ed0b4) stores g_unk_7101a538b8+0x10 |
| `0x71005f2f5c` | `CKraidBouncingCreaturesAttack_Update` | takes dt and first calls fn_71005f201c(self, dt), a 4-byte pass-through to the base attack update fn_71003609a8; then counts the timer at +0x40 down by dt and, when it runs out, reads the entry at (+0x38, +0x3c) of the list at +0xf8 of the object at +0x30 and sends an action to the owner's +0x220 component; (b) reaches +0x40, beyond CKraidAttack (0x30) and inside CKraidBouncingCreaturesAttack (0x68) |
| `0x71005f4444` | `CKraidFierceSwipeAttack_Reset` | releases the weak handle at +0x50 (first unhooking the link at +0x38 from its target via fn_710117b3f0), calls fn_71005f2020 (a 4-byte pass-through to the attack reset part fn_71003609b8), then sets byte +0x149e1 of the owner's AI component cast to CKraidAIComponent (fn_71005fac74, no null check); no vtable store; (b) reaches +0x50, beyond CKraidAttack (0x30) and inside CKraidFierceSwipeAttack (0x58) |
| `0x710062a768` | `CObsydomithonAttack_Reset` | calls the attack reset part fn_71003609b8 first, then zeroes +0x50, releases the weak handle at +0x48 (unhooking +0x30 from its target), sets +0x58 and +0x5c to -1 and clears +0x61, and zeroes +0x1479c/+0x147a0 of the owner's AI when it is the Obsydomithon AI; no vtable store; (b) reaches up to +0x61, beyond CAttack (0x28) and inside CObsydomithonAttack (0x68) |
| `0x710116d120` | `CCharClassStartPointComponent_InitStatics` | static initialiser of unit 2717 (tu_map.py: initialiser 0x710116d120; hints CCharClassStartPointComponent first, then CStartPointComponent): registers both classes (fn_710116aaa0, fn_710116ade8), the type "TCheckpointOffset" and the property "LastCheckpointOffset"; prefix by (c) |
| `0x710116ba70` | `CStartPointComponent_Destroy` | puts back the vtable g_unk_7101cb41c0+0x10, which CStartPointComponent::refl_Construct (0x710116cdf0) stores; releases the string id at +0x70 (sOnTeleportLogicCamera), destroys the string at +0x40 (sOnTeleport), then the base destructor fn_71010c4194; prefix by (a) vtable tie |
| `0x710116baf4` | `CStartPointComponent_DeletingDestroy` | the same destruction as 0x710116ba70 (vtable g_unk_7101cb41c0+0x10 from CStartPointComponent::refl_Construct 0x710116cdf0), then operator delete; prefix by (a) vtable tie |
| `0x71006b91a8` | `CCharClassShelmitAIComponent_Destroy` | puts back the vtable g_unk_7101a63ad0+0x10, which CCharClassShelmitAIComponent::refl_Construct (0x71006b94c8) stores; releases the id at +0x6a8 (sNodeToDrop inside the reflected oRegularShelmitMeleeChargeShotDropProbabilities at +0x648), destroys the member at +0x510 (reflected oShelmitPlasmaRayAttackDef) with fn_71006b2dc0, then the base destructor fn_7100416e80; prefix by (a) vtable tie |
| `0x71006b922c` | `CCharClassShelmitAIComponent_DeletingDestroy` | same destruction as 0x71006b91a8 (vtable g_unk_7101a63ad0 from CCharClassShelmitAIComponent::refl_Construct 0x71006b94c8), then operator delete (fn_7100083c00); prefix by (a) vtable tie |
| `0x71006c54dc` | `CCharClassSluggerAIComponent_Destroy` | puts back the vtable g_unk_7101a64f60+0x10, which CCharClassSluggerAIComponent::refl_Construct (0x71006c5618) stores; releases the id at +0x640 (sAcidBallCharClass in the constructor), destroys the member at +0x510 (oSluggerSpitAttackDef) with fn_71006c0074, then the base destructor fn_7100416e80; prefix by (a) vtable tie |
| `0x71006c5560` | `CCharClassSluggerAIComponent_DeletingDestroy` | same destruction as 0x71006c54dc (vtable g_unk_7101a64f60 from CCharClassSluggerAIComponent::refl_Construct 0x71006c5618), then operator delete (fn_7100083c00); prefix by (a) vtable tie |
| `0x71006c8970` | `CSpitclawkAIComponent_Destroy` | puts back the vtable g_unk_7101a65cd8+0x10, which CSpitclawkAIComponent::refl_Construct (0x71006c96c4) stores; drops each counted reference in the array at +0x146f8 (also set up by that constructor) and frees it, then the base destructor fn_710067c3f8; prefix by (a) vtable tie |
| `0x71006c8a28` | `CSpitclawkAIComponent_DeletingDestroy` | same destruction as 0x71006c8970 (vtable g_unk_7101a65cd8 from CSpitclawkAIComponent::refl_Construct 0x71006c96c4), then operator delete; prefix by (a) vtable tie |
| `0x71006c39cc` | `CSluggerSpitAttack_Reset` | calls the attack reset part fn_71003609b8 first and stores no vtable; then unlinks and releases the listener at +0x38 (its owner at +0x50), when the owner and its object at +0x2d0 exist, hands that object to fn_71009f92d0, and calls fn_71006c0930; +0x50 is beyond CAttack (0x28) and inside CSluggerSpitAttack (0xe8); prefix by (b) |
| `0x71006c1044` | `CSluggerSpitAttack_CanStart` | calls the base attack start check fn_7100360b84 with (arg, mode), needs a target (fn_7100d7c990) and the state at +0x70 of the object reached through +0xe0 to be 2 (or the chain to be incomplete), then, when the owner's AI component is a CSluggerAIComponent (getter fn_71006c577c), defers to fn_71006c1108, otherwise returns the target and state result; +0xe0 is beyond CAttack (0x28) and inside CSluggerSpitAttack (0xe8); prefix by (b) |
| `0x71006c25d0` | `CSluggerSpitAttack_Update` | runs the base attack update fn_71003609a8 with dt; in state 2 (+0x30) passes the owner's angles to fn_71006c0e38, turns the angle at +0xd4 toward +0xd0 by at most pi*dt while +0x80 is set, and writes it in degrees every frame of that state to the owner's property bag; +0xd4 is beyond CAttack (0x28) and inside CSluggerSpitAttack (0xe8); prefix by (b) |

**Declined** (left as `fn_<addr>`):
- CCharClassGoliathAttack: `0x710058d9c4` (prefix not earned: reaches only fMaxDistance (+0x44) of the base CCharClassAttack; purpose (a distance from tunables and the AI's reach) not plain).
- CCharClassGoliathAIComponent: `0x710059049c` (purpose not shown: returns a code 1-3 from unnamed checks on the actor's Goliath AI and a flag at +0x50c).
- CGooplotUndoJumpAttack: `0x7100596914` (start override (sets position, direction, an animation angle); what it sets up is not plain).
- CCharClassGooplotAIComponent: `0x7100599230` (does not use its first parameter; returns 1 or 2 from unnamed actor checks).
- CGooplotAIComponent: `0x7100599e0c` (verb not shown: runs unnamed base fn_7100369650, adds the actor to a lazily made manager and resets fields; slot unknown); `0x710059bdec` (purpose not shown: runs an unnamed base handler and builds a request with unnamed calls); `0x710059bb18` (purpose not shown: picks one of three ids from movement/animation state; id meanings unknown); `0x710059a0a8` (verb not shown: runs unnamed base fn_71003695b8, frees a list and resets part colours; slot unknown); `0x710059aa2c` (mixed effects (zeroes velocity, clears flags, calls owner virtual 0x180); no single plain verb).
- CGooshockerAIComponent: `0x710059e298` (verb not shown: runs fn_7100599e0c then binds a callback and resets fields; slot unknown); `0x710059ea38` (purpose not shown: handler over an unnamed base with an event flag); `0x710059f058` (verb not shown: one-shot guard that resets a timer and calls fn_710059e4f0(self, 1)); `0x710059e4f0` (prefix not earned: reaches only the owner's timeline component; ids played not known); `0x710059e384` (takes dt and counts timers, but the base it calls first is unmatched, so "update" rests on shape alone).
- CBaseGroundShockerAIComponent: `0x71005a25b0` (prefix not earned: reaches only the owner (base offsets); purpose of the output adjustment not plain).
- CCharClassGroundShockerAIComponent: `0x71005a3a60` (does not use its first parameter; returns 1 or 7 by an id compare); `0x71005a3cd8` (does not use its first parameter; returns one of two tunables).
- CHydrogigaAttack: `0x71005b2f74` (prefix not earned: reaches only the owner; sends an unnamed animation request).
- CHydrogigaPolypsAttack: `0x71005b6274` (start check whose prefix rests on the unit alone: reaches only the owner); `0x71005b63fc` (does not use its first parameter; sets colours on a model by hashed names of unknown text).
- CHydrogigaTentacleBashAttack: `0x71005b6f9c` (prefix not earned: reaches only the owner; sends an action by hashes of unknown text).
- CInfesterReloadAttack: `0x71005c55f4` (start check whose prefix rests on the unit alone: reaches only the owner); `0x71005c54e4` (base start override; what it sets up is not plain).
- CCharClassInfesterBallLifeComponent: `0x71005ce70c` (does not use its first parameter; prefix rests on the unit (returns "death" or "death_nodrop")).
- CKraidBackSlapAttack: `0x71005f2624` (start check whose prefix rests on the unit alone: reaches only the owner).
- CKraidFierceSwipeAttack: `0x71005f42c8` (update whose prefix rests on the unit alone: reaches only the owner).
- CKraidFlyingSpikesAttack: `0x71005f513c` (start check whose prefix rests on the unit alone: reaches only the owner); `0x71005f5250` (verb not shown: picks "kraidspike"/"kraidspike2"/"kraidspike3" by +0x38 and passes an unnamed lookup's result to unnamed fn_71005f535c).
- CKraidTripleFlyingSpikesAttack: `0x71005f7d60` (base start override (via pass-through fn_71005f2018); what it sets up is not plain); `0x71005f7f40` (start check whose prefix rests on the unit alone: reaches only the owner).
- CKraidAcidBlobsMovementComponent: `0x7100604be8` (prefix not earned: highest offset +0x230 is inside CProjectileMovement (0x5d0)).
- CKraidNailMovementComponent: `0x7100606934` (purpose not shown: calls unnamed fn_7100ac4184 when +0x5d0 is -1).
- CObsydomithonAttack: `0x71006298d4` (prefix not earned: reaches only the owner and a virtual); `0x7100629b14` (base start override; what it sets up is not plain).
- CCharClassPoisonFlyAIComponent: `0x71006386cc` (purpose not shown: returns a mode from frostbite/animation checks or +0x15c).
- CCharClassQuetzoaXAIComponent: `0x710063ee0c` (purpose not shown: returns a code 2/3 from flags and unnamed checks).
- CQuetzoaChargeAttack: `0x7100644d0c` (prefix not earned: reaches only the owner); `0x7100644d80` (prefix not earned: reaches only the owner).
- CQuetzoaEnergyWaveMovementComponent: `0x710064c664` (verb not shown: runs unnamed base fn_7100ac3184 and clears +0x5d8..+0x5e8; slot unknown); `0x710064cb94` (purpose not shown: collision-style handler over unnamed callees).
- CRobotAIComponent: `0x7100661eb8` (prefix not earned: reaches only the owner; blackboard property name text unknown).
- CRodomithonXSuckAttack: `0x7100664aa8` (reset-like but reaches only the owner, so the prefix rests on the unit); `0x7100664bcc` (update whose offsets (+0x30..+0x38) are inside base CRodotukSuckAttack (0x190), so the prefix is not earned).
- CKraidShockerSplashMovementComponent: `0x7100607270` (takes dt and counts timers, but the base it calls first is unnamed, so "update" rests on shape alone).
- CCharClassSabotoruAIComponent: `0x7100677398` (purpose not shown: returns code 1 or 4 by an unnamed check; meaning of the codes unknown).
- CCharClassSclawkAIComponent: `0x710067b8b8` (self unused, prefix rests on the unit; returns 0/4/5 by a track id hash whose text is not known).
- CCharClassScorpiusDraggedBallPrickAttack: `0x710067fa34` (self unused, prefix rests on the unit; a distance from an unnamed virtual's values).
- CScorpiusPoisonousSpitAttack: `0x710068ae0c` (reach test after an unnamed base check (fn_71006865a8); reaches only base offsets, so prefix rests on the unit).
- CScorpiusSpikeBallPrickAttack: `0x710068b9a0` (reaches only the owner (+0x8); starts through unnamed fn_7100686960 with an id whose text is not known); `0x710068bad4` (countdown at +0x30 whose role is not shown; plays a track value through unnamed fn_7100686960).
- CScorpiusTailSmashAttack: `0x710068c284` (reaches only the owner; the decision is the unnamed fn_7100696088).
- CScorpiusAIComponent: `0x71006977b8` (purpose not shown: clamps two caller values by an unnamed virtual's heights; only base offsets); `0x7100696c54` (purpose not shown: layer weight and sound calls with ids whose text is not known); `0x7100696d68` (purpose not shown: layer weight, tree restart and a parameter block to an unnamed callee); `0x7100695f64` (purpose not shown: timeline ids whose text is not known, then an unnamed virtual); `0x7100696b48` (purpose not shown: sets flags and a timeline id whose text is not known); `0x7100693150` (event handler whose event ids are not shown as text; stage entry via unnamed callees); `0x7100697ce0` (state entry with several branches; no single plain role); `0x7100694ea8` (the defeat role rests on strings and an unnamed base handler; left for a clearer tie).
- CCharClassScourgeAIComponent: `0x710069e88c` (self unused, prefix rests on the unit; a 1/2 code whose meaning is unknown).
- CShakernautDoubleGroundShockAttack: `0x71006a5040` (reaches only the owner (+0x8); shared body with 0x71006a7dc8, prefix rests on the unit); `0x71006a7dc8` (reaches only the owner (+0x8); sits in the CShakernautPiercingLaserAttack unit, prefix unsettled); `0x71006a5258` (state step through ids whose text is not known; what triggers it is not shown); `0x71006a4260` (reaches only the owner; picks among ids whose text is not known); `0x71006a441c` (base start fn_71003608ac override; what it sets up is not plain).
- CCharClassShakernautAIComponent: `0x71006ace64` (self only passed on to the unnamed base fn_710041b180; codes unknown); `0x71006acd1c` (self unused, prefix rests on the unit; picks one of four path ids whose text is not known); `0x71006acdc0` (identical copy of 0x71006acd1c; same reasons).
- CShakernautAIComponent: `0x71006b1fbc` (message handler after unnamed base; sets a timeline id whose text is not known); `0x71006af848` (reaches only base offsets; reach test through unnamed area lookup); `0x71006ae194` (sends id 4 or 8 after an unnamed base step; meaning of the ids unknown); `0x71006b14ec` (first parameter is an impact record, not the component; effect id text not known); `0x71006b0e98` (update role rests on unnamed base fn_71010c424c; mode values unknown); `0x71006b1d64` (picks one of four ids whose text is not known); `0x71006b1f04` (reaches only the owner; compares against an unnamed movement limit).
- CCharClassStartPointComponent: `0x710116c388` (reaches only +0x18 (owner); prefix not earned beyond the unit); `0x7100b03744` (destructor whose vtable g_unk_7101a9a200 is stored only by unnamed fn_7100b02f20, no refl_Construct tie); `0x7100b037c8` (deleting pair of 0x7100b03744; same missing vtable tie).
- CCharClassShelmitAIComponent: `0x71006b92b8` (self unused, prefix rests on the unit; codes 0..4 whose meaning is unknown).
- CSluggerSpitAttack: `0x71006c0e38` (stores results of unnamed fn_71006c1c04; purpose not shown).
- CCharClassSluggerAIComponent: `0x71006c53a8` (self unused, prefix rests on the unit; a 1/2 code whose meaning is unknown).
- CSluggerAIComponent: `0x71006c6a78` (forwards an event of unknown kind after an unnamed base handler).
- CSpitclawkAIComponent: `0x71006c8ce0` (after unnamed base step fn_71010ff2b8 deletes handle objects of unknown kind; role not shown).
- CSpittailMagmaBallMovementComponent: `0x71006ca588` (purpose not shown: unnamed base fn_71006dfa84 then unnamed fn_71006ca5d4); `0x71006caaf8` (contact handler whose trigger is not shown; base fn_71006dfa88 and player test unnamed); `0x71006caf80` (first parameter is a resource holder, not the component; a copied loader).
- CSunnapAIComponent: `0x71006cba4c` (sends a hash whose text is not known after an unnamed base step).
- CSwifterAIComponent: `0x71006cd8bc` (update role rests on unnamed base fn_7100369c44; not an attack override); `0x71006cd5c8` (sends a track id whose text is not known; start role rests on unnamed base).
- CStartPointComponent: `0x710116c128` (writes LastCheckpointOffset when bSaveGameToCheckpoint is set, but its last call is not understood, so a name would be partial).

**Independent review.** The batch is small, so two fresh subagents that had not seen my reasoning each reviewed all 16 names (shuffled with seeds 20261203 and 20261204), told that a prefix must be earned (a, b or c above) and that #743's audit found about 1 in 4 unprefixed inferred names vague or wrong. Before review I had already dropped four drafted names whose verb rested on an unnamed base call or on shape alone (in the declined list).
- First review: 16 right, 0 vague, 0 wrong. It found five evidence gaps; corrected.
- Second review: 16 right, 0 vague, 0 wrong. Its evidence notes (conditions left out, an unexplained offset, the constructor's caller) were corrected.

**Cost.** This session so far, all four batches and their reviews included: about $111 at the pilot's rates, about $1.09 per name over the 102 names in #658, #663, #760 and here.

**Notes for later.**
- The Shelmit and Slugger destructor pairs are defined through `UNK_NAMED_DTORS` in `src/game/CCharClassStartPointComponent/fn_710116baf4.cpp`, a file for another unit, so a `grep` for their names finds no definition there.
- `CCharClassKraidSpinningNailsAttack_Construct`'s file comment and parameter type (`UnkLaunchPattern_b62a3`) still call it a launch pattern; both are stale.
- Outside this batch: `0x710116bb80` (`CCharClassStartPointComponent_CopyProjectOnFloorFromCharClass`) writes `self+0x79`, CStartPointComponent's `bProjectOnFloor`, so its prefix may be the runtime class's. Left alone.

**Name 15 of the last unnamed functions in range 1 classes (range 1, batch 7) (#770, 2026-12-01).**

Before: Fourteen range 1 classes whose last few functions were still unnamed (CAnimTreeRes, CAutomperAutomaticIrradiationAttack, CChozoCommanderAuraScratchAttack, CChozoCommanderEnergyShardsAttack, CChozoCommanderKiCounterAttack, CChozoCommanderEnergyShardsFragmentMovementComponent, CChozoRobotSoldierDashSlashAttack, CChozoWarriorDeflectorShieldAttack, CCharClassCooldownXBossLavaCarpetAttack, CCharClassDaivoAIComponent, CDaivoAIComponent, CDredhedDiveAttack, CDropterDiveAttack, CGobblerBiteAttack) had 48 hand-written functions still named `fn_<addr>`, not counting those referenced from generated directories.

After: 15 of them carry inferred names (name_source `inferred`), recorded with their evidence in `data/names.csv` through `tools/rename.py`; the rest keep their placeholders. Code is unchanged apart from the names.

This is naming session 1 of 4, batch 7, chosen and checked as in #655 (the generated-directory rule applied per function, as in the #649 pilot).

| Address | Name | Evidence in the code |
|---|---|---|
| `0x71002e0090` | `CAnimTreeRes_ReadFromFile` | Opens the file at the resource's path (+0x10) in mode "rb", builds a read target from the object's own reflected type (vf_0x0) and parses the file into it with this unit's parse callbacks, returning whether the parse succeeded. It sits in the same vtable slot as CPlaythroughDef_ReadFromFile, in the unit of animtree::CAnimTreeRes. |
| `0x71003be028` | `CAutomperAutomaticIrradiationAttack_SetIrradiationDamage` | When the request's source (+0x60) has the id at index 0x1d9 of the string id table, it stores the unit static g_unk_71726be008 (0x71726bdfe8+0x20, which the unit's initialiser fn_71003be3b0 sets to "fDamageAutomperAutomaticIrradiation") at the request's +0xb8, sets the request's value (fn_71008c1538) to what fn_7100789f5c gives for that id and sets +0xc8 to 1; same pattern as CChozoZombieXPoisonClawsAttack_SetPoisonClawsDamage. |
| `0x7100428010` | `CChozoCommanderAuraScratchAttack_StartKiGrabIfTargetOnFacedSide` | Gets the owner's target (fn_7100d7c990); when the sign of the owner matrix's m[2] equals the sign of the target's x (+0x44) minus the owner's x, and the target's +0x1b8 object fails fn_7101161088, it passes the owner's +0x240 component, if it is a CChozoCommanderAIComponent (getter fn_710044e708), to CChozoCommanderAIComponent_StartKiGrabUnlessInUltimateGrab. |
| `0x71004280e0` | `CChozoCommanderAuraScratchAttack_ComputeHyperDashPosition` | Returns false unless the owner's +0x240 is a CChozoCommanderAIComponent with its flag +0x15ed0 clear and the definition's (+0x50) fMinHyperDashDistance (+0xf4) is above 0 and there is a target, the same gates as CChozoCommanderKiStrikeAttack_ComputeHyperDashPosition in the same vtable slot; it then writes the owner's position with x set to whichever of CAIComponent_GetPathFirstLegStartX and fn_71010fc284's x is farther from the target's x. |
| `0x710042b1a0` | `CChozoCommanderEnergyShardsAttack_ComputeDesiredAttackPos` | Override of the vtable slot that CChozoCommanderGroundAttack_ComputeDesiredAttackPos fills, which it calls as its fallback. With the commander AI's range (+0x15d1c, ends at +0 and +8) it computes the middle; when the owner's x lies on the side of the middle its facing (the sign of its matrix's m[2]) points to it writes x halfway between the middle and the opposite end and the owner's y, and returns true. |
| `0x710042eea8` | `CChozoCommanderKiCounterAttack_ComputeHyperDashPosition` | Same body as CChozoCommanderKiStrikeAttack_ComputeHyperDashPosition without its +0x68 offset: gated on the commander AI (+0x240, flag +0x15ed0) and fMinHyperDashDistance (+0xf4) > 0, it steps the owner's position back along its facing column by the fn_71010fc778 distance clamped to fMaxHyperDashDistance (+0xf8), or else sets out.x to the target's x plus a clamped offset signed by the facing. |
| `0x710045984c` | `CChozoCommanderEnergyShardsFragmentMovementComponent_FillDamageParams` | Slot 80 of the vtable 0x7101a37480 that this unit's fn_7100459a14 installs, the slot where the sibling movement components have FillDamageParams. It sets the second argument's +0xc8 to 1, passes it and the float at +0xa0 of tunable g_unk_7172716160 to fn_71008c1538, copies g_unk_71726c9c80 into its +0xb8, sets bit 0x4000000 of +0xb4, gives it the direction (1,1,0) or (-1,1,0) by the sign of the first argument's +0x40, and sets +0x49. The unit's static initialiser fn_7100459a60 fills g_unk_71726c9c68+0x18 (0x71726c9c80) with the id "fDamageChozoCommanderEnergyShardsFragment". |
| `0x71004682a8` | `CChozoRobotSoldierDashSlashAttack_CanStart` | Slot 11 of the attack vtable 0x7101a384a8 (installed by this unit's fn_7100468210), overriding the base start check fn_7100360b84, which it calls first; other attacks' overrides of this slot are named CanStart. It returns false unless the base check passes, the robot soldier manager holds this attack's actor, the CChozoRobotSoldierAIComponent at +0x240 passes its state tests, and the actor's target is not busy (target +0x208, state 9). |
| `0x7100494578` | `CChozoWarriorDeflectorShieldAttack_ComputeTimelineMotionAbsZ` | Clears +0x4c (which this class's constructor zeroes and its slot-6 function 0x7100494210 uses as a limit); when the owner's (+0x8) +0x220 object has the timeline 0x04dc4c0c7b23af17 (fn_7101176e0c, the same hash slot 6 sends), it evaluates the motion over the whole timeline (fn_71007142e8, fn_7100b8b3bc from 0 to frame_count) and stores the absolute value of its third translation component (m[2][3]) at +0x4c, as CChozoCommanderAirChargeAttack_ComputeTimelineMotionOffset does for all three. |
| `0x71004a4ffc` | `CCharClassCooldownXBossLavaCarpetAttack_Construct` | Calls the CCharClassCooldownXBossAttack constructor fn_71004a09b4, stores vtable g_unk_7101a3dfc0+2, constructs an empty CRntVector at +0x100 and sets +0x128 to 0.1 and +0x12c to 0.5. Those offsets are CCharClassCooldownXBossLavaCarpetAttack's reflected tPatterns (0x100), fBreatheSpeedFactor (0x128) and fTimeToPuddleDamage (0x12c); that class is 0x130 bytes with base CCharClassCooldownXBossAttack. The unit is tu_map's CCooldownXBossLavaCarpetDef one, but that class is only 0x20 bytes. |
| `0x71004de93c` | `CCharClassDaivoAIComponent_ClassifyByAllowCrazyOrRevertMeleeDamageTrack` | Slot 14 of CCharClassDaivoAIComponent's own vtable (g_unk_7101a40860+0x10). Looks up the argument's +0x220 with fn_710117b348 against CCharClassAllowCrazyTrack::refl_GetClass (returns 2) and CCharClassRevertMeleeDamageTrack::refl_GetClass (returns 7); returns 1 when neither matches or +0x220 is null. |
| `0x71004df6b8` | `CDaivoAIComponent_UpdateSpitAttackCooldown` | Slot 21 of CDaivoAIComponent's vtable (g_unk_7101a40960), takes dt. Counts the float at +0x14880 down by dt; holds it while the link at +0x14890 has an object, and when the hold ends resets it from fAttackCoolDown (+0xec) of the object at +0x148b8 cast to CCharClassDaivoSpitAttack. |
| `0x71004e460c` | `CDredhedDiveAttack_CanStart` | Slot 11 of CDredhedDiveAttack's vtable (g_unk_7101a418d0), the slot where other attacks have CanStart. Returns false unless the base attack start check fn_7100360b84 passes and fn_71004e468c fails, and false when the target's life component (+0x1c0) value at +0x68 exceeds half the attack's +0x4c. |
| `0x71004e997c` | `CDropterDiveAttack_StartAndRecordDirectionToTarget` | Slot 5 of CDropterDiveAttack's vtable (g_unk_7101a42548). Runs the base start fn_71003608ac, takes the target's "Chest001" collider position (or the target's own position), rounds it, stores the owner's position at +0x40 and the normalized flat (z=0) direction to that point at +0x58, then enters state 0 via fn_71004e9b20. |
| `0x71005802e8` | `CGobblerBiteAttack_CanStart` | Slot 11 of CGobblerBiteAttack's vtable (g_unk_7101a4a688), the slot where other attacks have CanStart. Returns true only when the base attack start check fn_7100360b84 passes, the owner (+0x8) has a target (fn_7100d7c990), and fn_710058033c passes. |

Declined (placeholder kept):
- `0x71003b2090`: Returns 2/0 by event flags and a collider id compared with an unidentified global; the meaning of the result codes is not visible.
- `0x71003ba368`: State code 1/2 or the base code by the actor's character-class track; the codes' meaning is not visible.
- `0x71003ba3f4`: Returns one of two unidentified singleton parts (+0x23a8/+0x23b0) by the AI's state; what they are is not visible.
- `0x71003bd180`: Unexplained state codes 3/4; body identical to fn_71003c87e8 in another class's unit.
- `0x71003c87e8`: Unexplained state codes 3/4; body identical to fn_71003bd180 in another class's unit.
- `0x71003dbd9c`: Base state code overridden to 2 by an unidentified flag (+0x179d); codes' meaning not visible.
- `0x7100408824`: Returns 3/2/1 by a hit flag and an unidentified CCentralUnitAIComponent byte (+0x146f8); meaning of the codes not visible.
- `0x710041b180`: State code 4/5 from the actor's +0x2f8 component test (fn_710092b6f8, unnamed); meaning of the codes not visible.
- `0x71004446d4`: Calls an unnamed, undefined function (fn_7100444378) under hit-direction and fMinTrackingTime conditions; its effect is not visible.
- `0x710044e264`: Charclass vtable slot 12: returns g_unk_71726c9250 in phase 1 of the ChozoCommander AI, else id-table +0x23a8; what the returned id means is not shown.
- `0x7100468c94`: Attack slot 18: sends an action under unnamed hashes to the owner's +0x220 object while +0x44 is set; purpose not plain from hashes.
- `0x7100468de0`: Attack slot 24: same hash send as 0x7100468c94 behind an AI check; purpose not plain from hashes.
- `0x710046e74c`: Charclass slot 15: returns 2 or 3 from bit 15 of the argument's +0xb4; meaning of the returned value unknown.
- `0x7100482624`: Attack slot 5 (start) doing several things (base start, track action by hash, AI scale from timeline motion, callback hook); no single verb phrase without guessing.
- `0x710048cbe8`: Attack slot 5 (start) doing several things (base start, parameter block to effect sink, AI facing call, scene-object creation); not summarisable without guessing.
- `0x710049069c`: Movement slot 11: base call then creates and configures a scene object sized from a named collider; slot role and object's purpose not shown.
- `0x7100494210`: Attack slot 6: once, sends a track action when an AI-provided distance is within +0x4c; the meaning of the AI values is not shown.
- `0x710049770c`: Charclass slot 14: returns 2/4/7 by track class, facing and shield collider; the meaning of the returned enum is not shown.
- `0x710049f93c`: Charclass slot 14: returns 2/4/5 by track class and a flag bit; the meaning of the returned enum is not shown.
- `0x71004a01e4`: AI slot 88: after base call, sends an unnamed hash action to the animation unless in Turn/Bumped/Attack/Push track; slot role and action not plain.
- `0x71004d685c`: Slot 49: base call then, on result 0/1, sets a timeline id on a global instance's actor; purpose not plain.
- `0x71004d9274`: Returns 1 or 2 from an unreflected bit at +0xb4 of the fourth argument; the flag's meaning is not shown.
- `0x71004df7fc`: Extends an unnamed base handler fn_7101108c9c (shared with CGooplotAIComponent) by notifying the spit object's CONTROLLER; the event it handles is not shown.
- `0x71004e5c60`: Generic refl_EmitU32 forwarder to owner+0x220 under a caller-supplied hash; not in a vtable, no callers, class prefix not earned.
- `0x71004f2c60`: Sets or clears id 0x40 on owner+0x220 depending on an unnamed game-manager predicate, then the base; meaning of the id and predicate not shown.
- `0x71004f7c08`: State-change override doing several things around an unnamed fn_71004f7570 and a mark record; cannot summarise without guessing.
- `0x710051ed5c`: Shared by 8 vtables, self unused; returns one of several unnamed CStrId globals by movement, nav cell and target state; what the id is for is not plain.
- `0x710056a64c`: Two calls of unnamed collision function fn_71008659c4 with masks then a base step; purpose not shown.
- `0x7100571808`: Probes along a direction (default down) within 30 units and passes any hit to unnamed vf_0x218; purpose of that call not shown.
- `0x71005769d8`: Frees a node list in the actor's AI component and calls its unnamed vf_0x210 with the preset; what vf_0x210 does is not shown.
- `0x7100579d08`: Message handler doing several things (sign flip, flag clear, billboard effect start, float set) for an unnamed message hash.
- `0x7100589b94`: Destroys only CCharClassWeaponMovement members (sCollisionMask, sDamageID, sDamageSource) and is in 3 vtables and inlined as a base destructor in CCharClassProjectileMovement's unit: a base class's destructor, not this class's.
- `0x7100589cb8`: Identical body to 0x7100589c20 (already named DestroyAndDelete); two identical deleting destructors cannot be told apart by name.

**Independent review.** A fresh subagent judged all 15 proposals: 15 right, 0 vague, 0 wrong. One reason was reworded (the facing test in `0x710042b1a0`). The four class (d) names had the evidence check; the weakest prefix is `CChozoWarriorDeflectorShieldAttack_ComputeTimelineMotionAbsZ`, which rests on member fit (its `+0x4c` is zeroed by the class's constructor and read as a limit by the class's slot-6 function with the same timeline hash) and its unit, not on a caller.

**Cost.** About 0.76M subagent tokens for this batch (three naming workers and one review), about 50k per landed name. The bill itself is not visible from this session.

**Selection.** The last unnamed functions of range 1: classes whose lowest address is in range 1, every function status `O`, none in `data/equivalence.csv`, with 1 to 40 placeholders left, functions referenced from generated directories excluded, and nothing this session had judged before. 48 functions in 40 classes; 15 named, 33 declined. Fourteen classes in one PR, two over the usual twelve, rather than two PRs of seven.

**Class-prefix gate (#742).** Every proposal was classified with `name_prefix_check.classify` and `name_batch.gate_of`, using the virtual tables from `tools/vtables.py` but no Ghidra call graph (callers empty, which only makes the gate stricter). None was in the reject set.

**For a later look.** The naming worker for this batch noted that `0x7100589b94` tears down only `CCharClassWeaponMovement` members, sits in three tables and is inlined as the base destructor in `CCharClassProjectileMovement`'s unit, which suggests table `g_unk_7101a4bcf8` belongs to `CCharClassWeaponMovement`. If so, the existing name `CCharClassGoliathXBurstProjectionBombMovement_DestroyAndDelete` on `0x7100589c20` may be wrong. Not changed here.

**Name CTypedValue's value word and by-reference flag (reflection-open, CTypedValue.h) (#768, 2026-12-01).**

`base::reflection::CTypedValue` (`include/base/reflection/CTypedValue.h`), the value type of every attribute and
of every reflected property read, names its two placeholder members. They were the only placeholders left in
reach of 2,201 waiting reflection functions (`refl_families.py`'s placeholder sets).

- `data` (+0x0, was `field_0x0`): the value word. The constructor (fn_71000a18d4) stores the caller's pointer
  there when the value is held by reference; otherwise it copies the value with its type's copy function into
  these 8 bytes when the type's size is 8 or less, else into a block from the default allocator whose address
  it stores there. The default construction (fn_71000a2014) and the destructor (fn_71000a1c60) read it the same
  way.
- `by_reference` (+0x14, was `field_0x14`): the constructor's last argument. 1 means `data` points to a value the
  caller owns, which is neither copied nor destroyed (fn_71000a2014 destroys and frees the old value only when it
  is 0); every reader takes the value through `data` when it is 1 or the type is larger than 8 bytes.

Both names are inferred. `type` (`const char*`) and `kind` keep their declarations.

The uses follow the compiler, so only `CTypedValue`'s members change (other structs' `field_0x0` and
`field_0x14` keep theirs): every error "no member named 'field_0x0|field_0x14' in 'CTypedValue'" from the host
Clang with the port sweep's flags over `src/` had its token replaced at its column, until none was left; then
by hand the four that the errors name only indirectly (a macro in `src/game_s1/fn_71001109c4.cpp`, and three
classes derived from the value: `UnkOwnedReflValue_7100095bdc`, `UnkHeldValue_ovb0171`,
`UnkTunableReflValue`); then every draft that spells either token, through `trymatch.py`'s Clang 9 errors.
No generator spells them. About 200 sources and headers and 52 drafts.

**Name 8 functions in E.M.M.I., Core-X and Goliath X classes (range 1, batch 6) (#769, 2026-12-01).**

Before: Twelve boss and E.M.M.I. classes (CCoreXAIComponent, CDropterAIComponent, CEmmyCaveAIComponent, CEmmyProtoAIComponent, CEmmySancAIComponent, CEmmyOverrideDeathPositionDef, CFulmiteBellyMineAIComponent, CGobblerAIComponent, CGoliathXBurstProjectionBombsAttack, CGoliathXSlamAttack, CCharClassGoliathXAIComponent, CGoliathXBurstProjectionBombMovement) had 31 hand-written functions still named `fn_<addr>`, not counting those referenced from generated directories.

After: 8 of them carry inferred names (name_source `inferred`), recorded with their evidence in `data/names.csv` through `tools/rename.py`; the rest keep their placeholders. Code is unchanged apart from the names.

This is naming session 1 of 4, batch 6, chosen and checked as in #655 (the generated-directory rule applied per function, as in the #649 pilot).

| Address | Name | Evidence in the code |
|---|---|---|
| `0x71004d9728` | `CCoreXAIComponent_Destroy` | Slot 1 of the table at g_unk_7101a3fc88+0x10 (data in CCoreXAIComponent's unit 759); stores that vtable, destroys the listener at +0x149d8 and the ref member at +0x149d0 (the class is 0x149f8 bytes), then calls the CBossAIComponent base destructor fn_71003ac388. |
| `0x71004d9800` | `CCoreXAIComponent_DestroyAndDelete` | Slot 2 of the same CCoreXAIComponent table; same body as the slot-1 destructor (vtable store, listener +0x149d8, ref member +0x149d0, base fn_71003ac388) followed by operator delete(self). |
| `0x71004f1820` | `CEmmyCaveAIComponent_InitStatics` | tu_map gives it as the initialiser of unit 782 (CEmmyCaveAIComponent); takes no arguments and only runs InitHeaderIds, InitId("EMMY_CAVE"), InitProperty for "ForceGrab2" and the class registration. |
| `0x71004f2d5c` | `CEmmyForestAIComponent_SendDefeatedMessageAndCallOnEmmyForestDead` | Sends a message with CStrId "#MLOG_DEFEAT_EMMY_FOREST" to the game manager's set at +0x2128, then calls the script "CurrentScenario.OnEmmyForestDead"; slot 262 of the table in unit 784 (CEmmyForestAIComponent), the slot CEmmyCaveAIComponent_SendDefeatedMessageAndCallOnEmmyCaveDead fills for Cave. Defined in the Cave source file but lives in the Forest unit. |
| `0x71004f7a30` | `CEmmyLabAIComponent_SendDefeatedMessageAndCallOnEmmyBaseLabDead` | Sends a message with CStrId "#MLOG_DEFEAT_EMMY_LAB" to the game manager's set at +0x2128, then calls the script "CurrentScenario.OnEmmyBaseLabDead"; slot 262 of the table in unit 787 (CEmmyLabAIComponent), as the Cave sibling. Defined in the Cave source file but lives in the Lab unit. |
| `0x71004f934c` | `CEmmyMagmaAIComponent_SendDefeatedMessageAndCallOnEmmyMagmaDead` | Sends a message with CStrId "#MLOG_DEFEAT_EMMY_MAGMA" to the game manager's set at +0x2128, then calls the script "CurrentScenario.OnEmmyMagmaDead"; slot 262 of the table in unit 789 (CEmmyMagmaAIComponent), as the Cave sibling. Defined in the Cave source file but lives in the Magma unit. |
| `0x71004ff94c` | `CEmmySancAIComponent_SendDefeatedMessageAndCallOnEmmySancDead` | Sends a message with CStrId "#MLOG_DEFEAT_EMMY_SANC" to the game manager's set at +0x2128, then calls the script "CurrentScenario.OnEmmySancDead"; slot 262 of the table in unit 793 (CEmmySancAIComponent), as the Cave sibling. Defined in the Cave source file but lives in the Sanc unit. |
| `0x710058a668` | `CGoliathXBurstProjectionBombMovement_ResetState` | Calls the CBombMovement-unit base function fn_7100aaa024 (which itself clears and releases base fields) and then re-initialises this class's own members: zeroes +0x4c0, +0x4f4, +0x4f8, +0x4fc, +0x500, +0x508, +0xd28, +0xd70..+0xd80 and +0xda8, sets +0x4f0 from +0x100 of the object at +0x4e0, sets +0x504 to 1 and copies the zero vector g_unk_710164779c into +0xd9c. Same shape as CPowerBombMovement's fn_7100aadd14 (base call, then own fields reset). |

Declined (placeholder kept):
- `0x71004d99d4`: Start step doing several unrelated things (copies a queried target's four values, stores the offset to the target, hooks callback fn_71004db7f8); no single verb phrase without guessing.
- `0x71004db51c`: Hit check returning 1 with *out=0 for hits on the "block_plasma" collider, else base fn_71011061ac; meaning of the flags/out/return is not shown, so ignore vs block vs filter would be a guess.
- `0x71004ec434`: After the base step loads two resources at +0x14870/+0x14878 by path and zeroes their colour; what the resources are (effects vs models) is not shown by the code.
- `0x71004ee434`: Base step, conditional effect-hash claim and timeline mask, sets a flag at +0x14738+0x128 and calls unnamed fn_71004ee590; purpose unclear.
- `0x71004eeed0`: After base, if the actor is the owner's target and four unnamed animation track classes are not playing, runs unnamed fn_71004ee590 and sends an animation hash; purpose not plain.
- `0x71004f05a0`: Forwards to base fn_7100540238, then calls unnamed fn_71004f0648 on +0x2a700 (unreflected) with the other's string id; role unknown.
- `0x71004f0a6c`: Predicate: unnamed fn_71005436e8 and not the unreflected flag at +0x27720; meaning not shown.
- `0x71004fae68`: Base fn_7100541974 then detaches a callback record at +0x2a6f8 whose purpose is unknown; would be a guess beyond 'detach'.
- `0x71004fb4c4`: Base fn_71005417b0 then clears two unidentified game-manager words at +0x720/+0x728; purpose unknown.
- `0x71004ffedc`: Checks whether the target's current movement state refers (via +0x30 equality) to an actor of tFast4LegTransformationMagnet (+0x2a700), else base fn_7100552314; the relation is not plain enough to name without guessing.
- `0x7100536550`: Unit initialiser, but it registers EIceMode, EMinimapMode, CEmmyAIComponent::ETargetPerceptionType, several CEmmy*Def vectors and many E.M.M.I. strings/sounds, so which class owns the unit (tu_map hint CEmmyOverrideDeathPositionDef vs CEmmyAIComponent) is unclear.
- `0x710057c778`: Tests the owner's position against the shape of a component found through a global registry; neither that registry object nor the purpose is identifiable from the body, and nothing shows self is the component beyond owner at +0x30.
- `0x710057ec5c`: Sends a caller-given action hash to the owner's +0x220 when a flag at +0x54c of the object at +0x146d0 is set; that object is not shown to be the char class (bPlayReboundActions would only be a guess), so the purpose is not plain.
- `0x71005816d4`: Returns codes 2/4/5 from several checks on an actor, another object and an argument; self is unused and the meaning of the codes is not shown, so no class prefix is earned and no plain verb fits.
- `0x71005820c4`: Update override doing several things (base update, conditional animation calls with 0xb, a distance-scaled property set); not summarisable without guessing.
- `0x71005823a4`: Damage/message filter override returning codes from the base handler, flag masks, a source-id test and an EyeOpen track test, plus a life-factor scaling; several roles and unexplained return codes.
- `0x71005824cc`: Predicate combining an opaque id test on the argument (+0x20 against two globals) with a CCharClassGobblerEyeOpenTrack check; what the argument and the two ids are is not shown, so a name would guess.
- `0x710058252c`: Override running an unidentified base handler, then calling fn_7101126af4 on a CGobblerSpawnPointComponent and signalling a timeline id on its linked actor; purpose not plain.
- `0x7100586a30`: Attack update with base call, AI value comparison and two different action sends; several steps whose intent is not shown.
- `0x7100588858`: Message handler with flag tests, side check, track test, one of three action sends and an owner rotation; too many roles to name without guessing.
- `0x710058b4ac`: Waits on +0x500 or decrements a counter at +0x504 and signals a timeline id; what the counter and the delay mean is not shown.
- `0x710058beec`: Generic CRntVector-layout constructor from an array of 12-byte values (allocator, reserve, push-back loop): container code.
- `0x710058c55c`: Weak-handle assignment to +0x230 (same shape as fn_710097a58c): generic helper per convention.

**Independent review.** A fresh subagent judged all 8 proposals: 8 right, 0 vague, 0 wrong, with no reason errors. Four names put another E.M.M.I. class on functions whose source sits in CEmmyCaveAIComponent's `UnkEmmyDefeatedMessage_b42.cpp`; the review found the prefix earned (each address lies in its class's unit, and each sits in slot 262 of that class's own virtual table, which `tools/vtables.py` confirms). The file placement is the anomaly, not the names.

**Cost.** About 0.54M subagent tokens for this batch (two naming workers and one review), about 68k per landed name. The bill itself is not visible from this session.

**Class-prefix gate (#742).** Every proposal was classified with `name_prefix_check.classify` and `name_batch.gate_of`, using the virtual tables from `tools/vtables.py` but no Ghidra call graph (callers empty, which only makes the gate stricter). All 8 are class (a), (ab) or (c); none was in the reject set.

**Bar.** Proposed under the stricter bar after #743's blind read: 23 of 31 still-unnamed functions declined. The other 23 of these classes' 54 candidates were already named on main by other work and were skipped.

**Name 11 functions in Chozo warrior, zombie and Cooldown X boss classes (range 1, batch 5) (#766, 2026-12-01).**

Before: Eleven Chozo warrior, Chozo zombie and Cooldown X boss classes (CChozoWarriorXAIComponent, CChozoWarriorGlaiveWalljumpAttack, CChozoWarriorAIComponent, CChozoZombieXPoisonClawsAttack, CCooldownXBossLavaDropsMovementDef, CCooldownXBossFireBallDef, CCooldownXBossLaserBiteAttack, CCooldownXBossStrongWhipAttack, CCooldownXBossLavaDropsAttack, CCooldownXBossWindTunnelAttack, CCooldownXBossFireBallMovementComponent) had 48 hand-written functions still named `fn_<addr>`, not counting those referenced from generated directories.

After: 11 of them carry inferred names (name_source `inferred`), recorded with their evidence in `data/names.csv` through `tools/rename.py`; the rest keep their placeholders. Code is unchanged apart from the names.

This is naming session 1 of 4, batch 5b, chosen and checked as in #655 (the generated-directory rule applied per function, as in the #649 pilot).

| Address | Name | Evidence in the code |
|---|---|---|
| `0x7100495740` | `CChozoWarriorGlaiveWalljumpAttack_CanStart` | a bool check over (arg, mode) that first requires CChozoWarriorAttack's own check fn_7100493b00 (which chains to CAttack's fn_7100360b84, the base check whether an attack may start, game/CAttack.h), then the owner's life (+0x1b8, value at +0x54) above zero and, for a CChozoWarriorAIComponent owner AI (+0x240, fn_7100497f2c), more than 100 from the limit fn_710049b2fc/fn_710049b360, facing straight along x (/m[2]/ >= 0.99) and either fn_710049cbd8 outside fn_7100df5630 or the target in front, never while fn_7100df5a4c. |
| `0x7100499f78` | `CChozoWarriorAIComponent_SignalShieldImpactAndPickAttack` | When the hit's object id (+0x20) is the unit's "shield" id (0x71726d1260) it sends the owner's +0x220 component 0x972422f600dd3f97, the CRC64 string id of "shield_impact"; if no attack is stored at +0x14b30 and fn_7101136308 on the owner's +0x278 is false, stores the attack at +0x14ae0 (built from oChozoWarriorDeflectorShieldAttackDef, +0x708) at random when +0x14999 is set, else the one at +0x14a30 (oChozoWarriorGlaiveSpinAttackDef, +0x528). Then calls the base fn_71011088e4. |
| `0x710049b2fc` | `CChozoWarriorAIComponent_GetOffsetPathEndX` | Returns the x of the last leg's end of the component's AI path (fn_71010fc284) plus (vf_0x3c8() minus half the reach radius of the owner's +0x1f8 object, fn_7100977b90). Sibling of 0x710049b360, which uses the path's first point. |
| `0x710049b360` | `CChozoWarriorAIComponent_GetOffsetPathStartX` | Returns the x of the first leg's start of the component's AI path (fn_71010fc31c) minus (vf_0x3c8() minus half the reach radius of the owner's +0x1f8 object, fn_7100977b90). Sibling of 0x710049b2fc, which uses the path's last point. |
| `0x710049cbd8` | `CChozoWarriorAIComponent_IsTargetHighEnoughToForceGlaiveSpinAttack` | With the target actor (fn_7100d7c990 of the owner +0x30) and its +0x208 object passing the flag/count/query checks, and the component's AI path (+0x68 points, +0x70 count, +0x94 loop) having a leg, returns true when the target's translation y (+0x54) minus the first leg's start y reaches +0x7fc of the char class at +0x149d0 (fn_7100498a38 stores the CCharClassChozoWarriorAIComponent there), i.e. fTargetMinDistanceToFloorToForceGlaiveSpinAttack. |
| `0x710049d630` | `CChozoWarriorAIComponent_InitStatics` | No-argument static initialiser of the unit: InitHeaderIds, InitId for "shield", "shieldgrapple", "block_ghost_aura", "transformation" and others and "CChozoWarriorAIComponent", builds the "attack_walljump_end1..3" id list with its atexit destructor, calls the class getter fn_7100497f2c, registers it (fn_710009ec00) and InitEnum for "CChozoWarriorAIComponent::ETransformationType". |
| `0x710049e6b8` | `CChozoZombieXPoisonClawsAttack_Start` | Runs the base attack start fn_71003608ac, sets the state word at +0x30 to 1, keeps the object the owner (+0x8) tracks at +0x220 in +0x58 and hooks the listener at +0x38 (callback fn_710049f42c) to it through the weak handle at +0x50, then hands the owner's +0x298 object a kind-5 parameter block (fn_71006f4b0c). |
| `0x710049e7d4` | `CChozoZombieXPoisonClawsAttack_CanStart` | Overrides the attack's may-start check: calls CAttack's base check fn_7100360b84 with its arguments, then returns true only when the owner (+0x8) has a target (fn_7100d7c990) and the squared distance between the owner's and the target's positions (+0x44/+0x54/+0x64) is within the square of the range at +0x60 (which fn_710049e578 fills from the owner's animation). |
| `0x710049f440` | `CChozoZombieXPoisonClawsAttack_InitStatics` | The static initialiser of unit 735 (tu_map lists it as the init): no arguments, InitHeaderIds, the CChozoZombieXPoisonClawsAttack class getter fn_710049de64, InitEnum "CChozoZombieXPoisonClawsAttack::EState" and InitId "attack_1_init" and "fDamageChozoZombieXPoisonClaws". |
| `0x71004c274c` | `CCooldownXBossLaserBiteAttack_Start` | Runs the CCooldownXBossAttack base start fn_71004c1944 (which runs the attack start fn_71003608ac), sets +0x70 to -1, clears +0x74 and hooks the listener at +0x78 (callback fn_71004c31f8) to the object the owner (+0x8) tracks at +0x220 through the weak handle at +0x90. |
| `0x71004c7864` | `CCooldownXBossLavaDropsAttack_Reset` | Runs the CCooldownXBossAttack base step fn_71004c196c (built on the shared attack reset fn_71003609b8), unhooks the listener at +0x328 from the target of the weak handle at +0x340 and drops the handle, requests state 1 of the state machine at +0x68, releases the render item at +0x348, sets the fixed id g_unk_7101649b00 on the owner's timeline (+0x2e8) and switches the object at +0x320 off. |

Declined (placeholder kept):
- `0x710048e38c`: base step fn_7100498e44 then fn_7100da928c on the AI manager; neither callee nor the slot is known, and the manager tail is shared with CChozoCommanderAIComponent and CPoisonFlyAIComponent steps
- `0x710048e3e4`: several unrelated effects after an unnamed base step (music tracks, an ability-list key at 2.3, id 0x2000 in one scenario without the power bomb); no single verb phrase without guessing the slot
- `0x710048e5b4`: several effects after an unnamed base step (removes the ability key, clears id 0x2000, puts every X parasite in state 6); the slot's role is not shown
- `0x710048ecbc`: switches off four owner parts by hash and passes two handle targets to the unknown fn_7100232c68; what the parts are and what fn_7100232c68 does are not shown
- `0x710048f258`: wraps the unnamed base fn_7100499a88 with a check against the object fn_710049b3cc returns and an unknown request update; purpose not plain
- `0x710048f2f4`: passes 0.26 or 0.1 by the hit's flags (+0xb4) to the AI manager's fn_7100da929c unless fn_7100da9254; what that manager value is is not shown
- `0x710048f5cc`: two limits from fn_71010fc31c/fn_71010fc284 ordered by facing and narrowed by 190; those callees read path data, so what the limits are is not established
- `0x710048f8b0`: after the unnamed base fn_7100498db8, emits zero under an unknown hash to the owner's +0x220 while eTransformationType (+0x149cc) is non-zero; the emitted property's meaning is not shown
- `0x71004954d4`: after the base fn_71003608ac (used as both start and end by other attacks), sends a kind-3 parameter block, has the AI pick an id and hooks a callback to the tracked object; several steps and the slot is not certain
- `0x7100495954`: returns CAttack's entry value fn_7100362648, zeroed when the char class's bUsesShield (+0x7f8) is set and the unreflected byte +0x14999 is clear; what the value and the byte mean is not shown
- `0x7100497e30`: Three-string-id destructor that is one of identical copies (fn_7100c896a4, fn_7100726674); generic, not class-specific.
- `0x71004994f4`: Does several things (runs fn_710049d094 and fn_7100498db8, sends 9 under the +0x14b40 hash, turns the owner a quarter turn, sets eTransformationType to 3); no single verb phrase without guessing.
- `0x7100499e2c`: Calls vtable slot 0x838 with +0x1499c and sends "crazy" then the behaviour-tree base; the slot's role is unknown.
- `0x710049a178`: Override whose trigger is unknown: slot 0x838 with a tuning float, then sends shield_impact 0 and picks an attack when +0x14999 is set; too close to guessing.
- `0x710049aab4`: Two unrelated adjustments to a request (kind 5 for block_ghost_aura collider, fixed direction under an unidentified track hash); request's meaning not shown.
- `0x710049abf8`: Hit filter writing 0/2 to *out for "shield"/"shieldgrapple" ids; the meaning of the out value is not shown.
- `0x710049acd8`: Runs 0x71004996b0 once the timer at +0x14a1c reaches 0.2; depends on an unnamed callee whose purpose is unclear.
- `0x710049ad04`: Reset branch clears state and sends an unidentified hash, else runs 0x71004996b0; purpose of the state is unclear.
- `0x710049b874`: Per-frame override: base step, resolves the link around +0x149e0 into +0x14a10, then runs unnamed fn_710049b920; several steps, no plain verb phrase.
- `0x710049c1a8`: Predicate mixing a +0x218 component state, eTransformationType == 1 and a facing-vs-target test; meaning cannot be summarised without guessing.
- `0x710049d094`: Sends ids 0x10/0x20 to the +0x220 component through two unnamed functions chosen by +0x14999 and a query; the ids' meaning is not shown.
- `0x710049ece8`: Destructor/reset body repeated verbatim in other classes' units (fn_71005c7210, fn_71006a55e8, fn_71006a9208); shared code.
- `0x71004b3200`: proposed CCooldownXBossLavaDropsMovementDef_InitStatics; review: vague, the initialiser sets up all four reflected classes of its unit, so the MovementDef prefix is only a hint
- `0x71004ba10c`: Generic row/column pool accessor, a copy of fn_71005d6c38 in CAcidBlobsLaunchPattern's unit.
- `0x71004c2814`: Per-frame override with several branches (two vtable calls per branch, a gated send to the animation with unknown hashes); not summarisable without guessing, and a bare Update is not allowed.
- `0x71004c2aa8`: Fills unnamed request fields (+0x49, +0xc8, a vector at +0x4c, 1.0 at +0x50) of an unknown request type; purpose not plain, and StrongWhip's fn_71004ca9e0 has the same body with other constants.
- `0x71004c31f8`: Identical body to fn_71004cb0e8 (same event handler template in two units); identical bodies cannot be told apart by name.
- `0x71004ca9e0`: Same request-filling body as LaserBite's fn_71004c2aa8 with other constants; request fields unnamed, purpose not plain.
- `0x71004cb480`: Constructor body identical to fn_71004cc988 (CCooldownXBossWindTunnelAttack::refl_Construct); identical bodies cannot be told apart by name.
- `0x71004cbaa8`: Sets an unknown timeline hash 0x370180b673bdeb7f on an entity reached through the AI component's +0x15690 handle, or switches it off; the purpose of the id and entity is not shown.
- `0x71004cbc28`: Sets the unknown timeline key g_unk_7101649b40 on the owner's timeline; only a vague name (SetTimelineKey) is possible without knowing the key.
- `0x71004cc42c`: Multi-step end routine (base step, game manager value, AI calls, head_cool_shinespark collider off, timeline reset, request with unknown hash to fan_cooldown_000); cannot summarise without guessing the slot role.
- `0x71004cc644`: Sets an unknown timeline key on the owner and sends the fan_cooldown_000 entity's character class a request with an unknown hash; the request's meaning is not shown.
- `0x71004d767c`: After base fn_71010d1a90, compares the actor's +0x44 with 1200 and calls unnamed fn_71004d43dc/fn_7100232c68; purpose of the threshold and callees not shown.
- `0x71004d771c`: Flag-gated (+0x5d8) AI notify (fn_71004d43dc), fn_7100232c68 and forward to unnamed base fn_7100ac4c04; nearly the same body as fn_71004d77f4 and the base role is unknown.
- `0x71004d77f4`: Same shape as fn_71004d771c but forwards to unnamed base fn_7100ac4c60; the two cannot be told apart without knowing the base slots.
- `0x7100726674`: Identical copy of the same three-id destructor; its unit is CBillboardCollisionComponent's, not this class's.

**Independent review.** A fresh subagent judged all 12 proposals: 11 right, 1 vague, 0 wrong. The vague one (`0x71004b3200`, an initialiser that sets up all four reflected classes of its unit) was reverted, and two reasons were corrected. The three class (d) names had the evidence check: each is passed this class's component only after a reflection test against its getter, and the offsets fit the reflected layout.

**Cost.** About 0.95M subagent tokens for this batch (two naming workers in November, one review today), about 85k per landed name. The bill itself is not visible from this session.

**Class-prefix gate (#742).** Every proposal was classified with `name_prefix_check.classify` and `name_batch.gate_of`, using the virtual tables from `tools/vtables.py` but no Ghidra call graph (callers empty, which only makes the gate stricter). None was in the reject set; the three class (d) proposals got the evidence check in review.

**Superseded.** Seven names this batch first proposed were landed on main by other work in the meantime (main's names kept): `0x710049ab8c`, `0x710049ec34`, `0x71004c0de0`, `0x71004ca700`, `0x71004d78dc`, `0x71004d7980`, `0x71004d7d80`.

**Name 8 functions in Chozo attack and movement classes (range 1, batch 4) (#763, 2026-12-01).**

Before: Ten Chozo commander, robot soldier and warrior attack and movement classes (CChozoCommanderZeroLaserGroundedAttack, CChozoCommanderSentenceSphereMovementComponent, CChozoCommanderEnergyShardsSphereMovementComponent, CChozoRobotSoldierCannonShotPattern, CChozoRobotSoldierCannonShotAttack, CChozoRobotSoldierUppercutAttack, CChozoRobotSoldierBeamMovementComponent, CChozoWarriorXChangeWallAttack, CChozoWarriorXGlaiveSpinAttack, CChozoWarriorXSpitAttack) had 33 hand-written functions still named `fn_<addr>`, not counting those referenced from generated directories.

After: 8 of them carry inferred names (name_source `inferred`), recorded with their evidence in `data/names.csv` through `tools/rename.py`; the rest keep their placeholders. Code is unchanged apart from the names.

This is naming session 1 of 4, batch 4b, chosen and checked as in #655 (the generated-directory rule applied per function, as in the #649 pilot).

| Address | Name | Evidence in the code |
|---|---|---|
| `0x71004488b8` | `CChozoCommanderZeroLaserGroundedAttack_Destroy` | Complete destructor: stores the vtable g_unk_7101a36718 (the vtable CChozoCommanderZeroLaserGroundedAttack::refl_Construct fn_7100448a48 stores), destroys the listener at +0xa0, frees the CRntVector at +0x78 and calls fn_71003606c0 (an empty function); fn_7100448964 is the same plus operator delete. |
| `0x7100448964` | `CChozoCommanderZeroLaserGroundedAttack_DestroyAndDelete` | Deleting destructor: the same steps as fn_71004488b8 (vtable g_unk_7101a36718 of CChozoCommanderZeroLaserGroundedAttack::refl_Construct, listener at +0xa0, vector at +0x78, empty call fn_71003606c0), then operator delete on the object. |
| `0x710045ab60` | `CChozoCommanderEnergyShardsSphereMovementComponent_InitStatics` | The static initialiser of unit 671 (tu_map lists it as the init of CChozoCommanderEnergyShardsSphereMovementComponent's unit): no arguments, InitHeaderIds, InitId "chozocommanderenergyshardsfragment" and "fDamageChozoCommanderEnergyShardsSphere", InitClassId "CChozoCommanderEnergyShardsSphereMovementComponent", then the class getter fn_7100459b48. |
| `0x710045bd10` | `CChozoCommanderSentenceSphereMovementComponent_GetClampedTargetPosition` | Returns the position (+0x44/+0x54/+0x64) of the owner's (+0x30) target actor (fn_7100d7c990); when the actor reached through +0x230 then +0x10 has a CChozoCommanderAIComponent (refl getter fn_710044e708) at +0x240, x and y are clamped to stay the radius (+0x5dc) plus 25 inside the four bounds at +0x15d1c of that component. |
| `0x710045cb00` | `CChozoCommanderSentenceSphereMovementComponent_InitStatics` | The static initialiser of unit 673 (tu_map lists it as the init of CChozoCommanderSentenceSphereMovementComponent's unit): no arguments, InitHeaderIds, InitId "damage", "fDamageChozoCommanderSentenceSphere", InitClassId "ChozoCommanderSentenceSphereMovementComponent", three sentence_sphere .bcptl path ids, then the class getter fn_710045b404. |
| `0x710046a394` | `CChozoRobotSoldierUppercutAttack_CanStart` | Returns false unless CAttack's base start check fn_7100360b84 passes with the same arguments, the owner is the actor of the shared game manager g_unk_71726af468 and none of four state tests on the CChozoRobotSoldierAIComponent (fn_710046ea2c) hold; when the target's +0x208 reports fn_71009e12d0 it returns the AI's flag at +0x3f, else true. |
| `0x710046ad08` | `CChozoRobotSoldierUppercutAttack_SendAttackUppercutInit` | Sends the owner's (+0x8) +0x220 component the value 1, with a parameter block holding 12.0, under 0x76e5ef8727346470, which is the CRC64 string id (StringCrc64) of "attackuppercutinit". |
| `0x7100479480` | `CChozoRobotSoldierBeamMovementComponent_TriggerImpact` | Once (flag at +0x5da): sets the flag, clears +0x4b8 and +0x4c0 and sets on the owner's (+0x30) timeline (+0x2e8) the id 0xd3ff1fc021c49baa or 0x2b5ea1fd8a588e4a (by the charged flag at +0x5d8), the CRC64 string ids of "onimpactcharged" and "onimpact". |

Declined (placeholder kept):
- `0x71004466d0`: Constructor body identical to CChozoCommanderZeroLaserGroundedAttack::refl_Construct fn_7100448a48 (same 116-byte inline body); identical bodies cannot be told apart by name (as b3b's 0x710042c930).
- `0x71004467a4`: Start-like virtual override (base step, random 1..3 at +0x60, state clears, callback hookup, request 0x8f4e8a524ebacc1b) on unreflected fields; slot role not reflected, too many steps for one verb phrase.
- `0x71004468a8`: End-like virtual override (request 0xd20a8883f919f07e, base step, collider registry removal, list clearing, handle release); slot role not reflected, several steps.
- `0x7100459e6c`: Several steps (game-manager registration, base fn_7100ac3880, a value from the "damage" collider into unreflected +0x5f0, clears +0x600, sets a flag); slot role not shown.
- `0x710045a754`: Base update plus setting a timeline key when the owner's +0x1b8 object is in state 2 and id 0x793b324db7dc1890 is absent; what the state and key mean is not shown.
- `0x710045a8b4`: proposed CChozoCommanderEnergyShardsSphereMovementComponent_SetDamage; second review: vague, it ignores this and fills the damage request passed in, so SetDamage misleads
- `0x710045b780`: Start-like override of base fn_7100ac3880 doing several steps (radius from fInitialRadius, ApplyRadius, timeline key, game-manager registration, unreflected clears); slot role not shown.
- `0x710045c8dc`: Forwards to the base handler fn_7100ac4ec0 and calls unnamed fn_710045c5e8(1) when the first argument is the owner's target; neither callee's purpose is shown.
- `0x7100461590`: proposed CChozoRobotSoldierCannonShotPattern_InitStatics; second review: vague, the unit's initialiser sets up three types and more plausibly belongs to CCharClassChozoRobotSoldierCannonShotAttack
- `0x710046514c`: proposed CChozoRobotSoldierCannonShotAttack_GetAdjustedTargetPosition; independent review found the class prefix unearned (only the shared CAttack owner at +0x8 is read, no member of this class)
- `0x7100466a1c`: Sends mode 2/0 under hash 0xc0f66394be5c6740 (string not recovered) and bumps +0x38/+0x40/+0x5d; purpose not plain from the code.
- `0x710046aa10`: Once-only send of 0 under hash 0xde6f5a5d963ca497 (string not recovered) unless the +0x28 track plays; purpose not plain.
- `0x710046ab68`: Same once-only send as fn_710046aa10 behind a CChozoRobotSoldierAIComponent fn_71004745a8 test; hash unknown, purpose not plain.
- `0x71004795cc`: Override of CProjectileMovement's handler fn_7100ac4c60 that then triggers onimpact; the base slot's role is not reflected, so a name would guess.
- `0x7100479708`: Long override of CProjectileMovement fn_7100ac4ec0 (filters, records hit, notifies AI, sets onimpact); slot role unreflected, several things at once.
- `0x71004806fc`: After base fn_71003608ac (role unestablished: start vs restart) sends the AI-chosen id in mode 2 and hooks a callback; cannot name without guessing.
- `0x710048098c`: Body identical to 0x7100482a44 and 0x7100484a68 (shared inline can-start test); identical bodies, decline all.
- `0x71004817f4`: Calls its base fn_7100494c90 (a thunk to fn_71003608ac) and hooks the callback fn_7100482254 to the owner's +0x220 object; nothing in the code establishes what fn_71003608ac's slot is (sources call it start in some places and restart in others), so the role would be a guess.
- `0x71004818b0`: Runs fn_7100494c98 and then unlinks +0x50 from the target of the weak handle at +0x68 and drops it; it never writes a vtable, so it is not shown to be a destructor, and which slot it fills (reset or end) is not established; the same shape repeats in other units (fn_71005c7210 and copies).
- `0x7100482a44`: Identical body to 0x710048098c/0x7100484a68, and its unit (716) is CChozoWarriorXLandAttack's, not ChangeWall's.
- `0x7100483be8`: Base fn_71003608ac and then sets many unreflected fields (+0x48, +0x4c/+0x50, a random 1 or 2 at +0x54, clears +0x68..+0x8b, the sound handle at +0x98) and hooks fn_7100485918; it is plainly an initialising override, but the slot (start vs restart) is not established by the code and none of the fields has an engine name.
- `0x7100484a68`: Identical body to 0x710048098c/0x7100482a44, and its unit (717) is CChozoWarriorXSpitAttack's, not ChangeWall's.
- `0x71004850c8`: An event handler keyed on unresolved hashes (0xe0d27fab456b7e6a source, 0xf4061ff25a2163d6 emit kind) that sets unreflected fields; what event it answers and what it sends cannot be stated without guessing.
- `0x71004c98dc`: Lies in CCooldownXBossReaperAttack's unit (tools/tu_map.py unit 749), not CChozoWarriorXGlaiveSpinAttack's; it is the same base-then-hook-callback shape as 0x71004817f4 (base fn_71004c1944, callback fn_71004ca35c), and its slot role is just as unestablished.
- `0x71005f420c`: Lies in CKraidFierceSwipeAttack's unit (tools/tu_map.py unit 915), not CChozoWarriorXGlaiveSpinAttack's; it is the same base-then-hook-callback shape (base fn_71005f2018, which CKraidAttack.h calls a restart, callback fn_71005f4d14), and its slot role is not established.

**Independent review.** A fresh subagent judged all 11 first proposals: 10 right, 0 vague, 1 wrong. The wrong one (`0x710046514c`, a CannonShotAttack prefix on a function that reads only the shared CAttack owner) was dropped, and three reasons were corrected. A second fresh subagent then judged all 10 remaining: 8 right, 2 vague, 0 wrong; both vague names were reverted (`0x710045a8b4`, `0x7100461590`) and one more reason corrected.

**Cost.** About 0.95M subagent tokens for this batch (two naming workers in November, two reviews today), about 120k per landed name. The bill itself is not visible from this session.

**Class-prefix gate (#742).** Every proposal was classified with `name_prefix_check.classify` and `name_batch.gate_of`, using the virtual tables from `tools/vtables.py` but no Ghidra call graph (callers empty, so class (c) by callers and `no-caller-in-unit` were unavailable, which only makes the gate stricter). None was in the reject set; the two class (d) proposals got the evidence check in review, and one of them is the name dropped as wrong.

**Superseded.** Seven names this batch first proposed were landed on main by other work in the meantime (main's names kept): `0x710045b8e0, 0x710045c930, 0x710045ee14, 0x710045ef18, 0x71004791d0, 0x7100479c90, 0x7100481914`.

**Converge 26 more type copies and move nine names to headers (Brief F, part 5) (#765, 2026-12-01).**

Before: after #762, 130 type names had different definitions in different files, and 82 were written out with the same text in several files.

After: two more steps on the same lines.
- 26 more copies take a text their name already has. #762 tried only the fullest copy's text; this tries every copy's text as the target and keeps a file's edit only where its host objects stay identical. Names: 
`UnkContactPoint` (1), `UnkDialogText` (2), `UnkElement` (1), `UnkMaskedId` (2), `UnkOwner` (6), `UnkPart48` (1), `UnkPolygon2D` (1), `UnkStrId_71005077f8` (1), `UnkSubAreaRecord_0x188` (1), `template UnkIdList` (2), `template UnkReleasedStrIdT` (2), `template UnkValuePairRef` (6)
- Nine names whose copies are now identical (from #762 and the first commit here) move to one header each: `game/UnkAtkLoader.h`, `game/UnkEntry_cu.h`, `game/UnkNamedObjectPtr_b190.h`, `game/UnkRecord60.h`, `game/UnkReflValueArg.h`, `game/UnkStepCallback.h`, `base/UnkAssetKeyedMap.h`, `game/UnkValuePairRef.h`, and the template `UnkIdList` as `game/UnkIdNodeList.h` (the existing `game/UnkIdList.h` is a different, non-template type).

| `tools/struct_check.py` | origin/main | this PR |
|---|---|---|
| names in more than one file | 212 | 203 |
| definitions beyond the first | 441 | 416 |
| same text everywhere | 82 | 75 |
| different texts | 130 | 128 |

Acceptance test, as in #762: every changed source and header compiles with the host Clang and the port sweep's setup, and each changed source's x86-64 disassembly and relocations are identical to origin/main's (66 sources). The byte proof is CI's `check` job; any edit it reports as a regression is backed out before merge.

**Give 23 differing type copies their name's one text (Brief F, part 4) (#762, 2026-12-01).**

Before: 144 type names had different definitions in different files. In many of them a source wrote out its own version of a type that a header under `include/` already defines, or two sources carried slightly different texts (a missing inline helper, `typename` against `class`, a shorter member list) of one layout.

After: 41 copies in 38 sources take the one text their name already has. A copy that differs from its name's header copy is dropped and the source includes the header; where no header has the name, the copy takes the fullest copy's text. 14 names now have one text everywhere, and 9 more have fewer texts.

- `UnkAssetResRef` (1 file): now includes `base/UnkAssetResRef.h`
- `UnkAtkLoader` (1 file): takes the fullest copy's text
- `UnkBox2D` (1 file): now includes `game/UnkBox2D.h`
- `UnkCameraCtrl` (1 file): now includes `game/UnkCameraCtrl.h`
- `UnkContact2D` (2 files): now includes `game/UnkContact2D.h`
- `UnkElem40_b42a3` (1 file): now includes `game/UnkElem40_b42a3.h`
- `UnkEntry_cu` (1 file): takes the fullest copy's text
- `UnkNamedObjectPtr_b190` (1 file): takes the fullest copy's text
- `UnkQueryObj` (2 files): now includes `game/UnkQueryObj.h`
- `UnkRecord60` (1 file): takes the fullest copy's text
- `UnkRecord80` (1 file): now includes `game/UnkRecord80.h`
- `UnkRef_c3` (1 file): now includes `game/UnkRef_c3.h`
- `UnkReflValueArg` (1 file): takes the fullest copy's text
- `UnkS12` (1 file): now includes `game/UnkS12.h`
- `UnkS16` (2 files): now includes `game/UnkS16.h`
- `UnkStepCallback` (1 file): takes the fullest copy's text
- `UnkSubAreaRecord_0x188` (1 file): takes the fullest copy's text
- `UnkVec3` (2 files): now includes `game/UnkVec3.h`
- `UnkVec3f` (6 files): now includes `game/UnkXformNode.h`
- `template UnkAssetKeyedMap` (1 file): takes the fullest copy's text
- `template UnkFreedVector` (7 files): now includes `base/UnkFreedVectorPair.h`
- `template UnkMovedArray` (3 files): now includes `base/UnkFreedVectorPair.h`
- `template UnkReleasedStrIdT` (2 files): takes the fullest copy's text

| `tools/struct_check.py` | origin/main | this PR |
|---|---|---|
| names in more than one file | 219 | 212 |
| definitions beyond the first | 472 | 441 |
| same text everywhere | 75 | 82 |
| different texts | 144 | 130 |

How the candidates were chosen: every differing copy outside this week's off-limits files was tried (263 edits in 220 sources). Kept only the edits where the source still compiles with the host Clang and the port sweep's setup, and its x86-64 disassembly and relocations are identical to origin/main's. `UnkNode`'s copy in `fn_710037ca84` passes that test but regressed on the check job in #754, so it is left out. The byte proof is CI's `check` job; any edit it reports as a regression is backed out before merge.

**Name 30 functions in 25 classes of naming range 2 (inferred) (#760, 2026-12-01).**

Before: 30 functions in 25 classes of naming range 2 (0x710058a369 to 0x710079f5c0, by each class's lowest function address) were still called `fn_<addr>`.

After: they carry inferred names (`name_source` `inferred`), applied with `tools/rename.py` with one reason each. Names only: no code, layout or struct changes.

**How the classes were chosen.** The per-function rule from #649: functions that generated directories reference are skipped, and the rest of each class was read. Most of this batch is unit static initialisers (`_InitStatics`), where the unit's class hint in `data/tu_map.csv` names the class and the body registers it.

**Class-prefix gate (#742).** `tools/name_prefix_check.py` could not run here: it needs the Ghidra export (`build/ghidra_export/2.1.0/main_functions.jsonl`), and this environment cannot download it. So I applied its rules by hand and had both reviewers do the same: every prefix below rests on (a) a vtable tie to the class's `refl_Construct`, (b) a first parameter of the class whose highest offset is past every base class and inside the reflected size, or (c) being the static initialiser of a unit named for the class. Names whose prefix rested on unit membership alone were dropped (see Declined). Please rerun the gate where the export exists.

**Names** (evidence is what the code shows; offsets are into the object named):

| address | name | evidence |
|---|---|---|
| `0x71006225e0` | `CNailongAIComponent_InitStatics` | static initialiser of the unit: the id "CNailongAIComponent Custom wings layer freeze", CNailongAIComponent registration (fn_710061f464) and the enum CNailongAIComponent::EType |
| `0x71005d6c38` | `CCharClassKraidAcidBlobsAttack_GetLaunchPattern` | returns the pattern at (row, column) of the vector of vectors at +0x110, which reflection names tLaunchPatterns (CRntVector<CRntVector<unique_ptr<CAcidBlobsLaunchPattern>>>) on CCharClassKraidAcidBlobsAttack; null when either index is out of range |
| `0x71005db590` | `CAcidBlobsLaunchPattern_InitStatics` | initialiser of unit 902 (hints CAcidBlobsLaunchPattern, CCharClassKraidAcidBlobsAttack): registers CAcidBlobsLaunchPattern and its collection types, CCharClassKraidAcidBlobsAttack (fn_71005d6288) and its tunable |
| `0x710058f690` | `CGoliathAttack_InitStatics` | static initialiser of the unit: registers the enum CGoliathAttack::EGoliathAttackState and the ids attack_init, attack_init_nearwall and floorshockwave |
| `0x710060b274` | `CNailongThornsAttack_CanStart` | the base attack start check (fn_7100360b84) with (arg, mode); unless the flag at +0xec of the object at +0x28 is set, it also computes a string id (fn_710060b344) into +0x78 and needs it not empty; +0x78 is beyond CAttack and inside the class's reflected size |
| `0x710060ddb0` | `CNailongThornsAttack_InitStatics` | static initialiser of the unit: registers the enum CNailongThornsAttack::EState and the ids attack_charge_loop, attack_release, attack_release_end, attack_release_relax, attack_release_relax2charge_loop, relax and damage |
| `0x7100625ba0` | `CNailuggerAcidBallsAttack_InitStatics` | static initialiser of the unit: registers the enum CNailuggerAcidBallsAttack::EState and the id nailuggeracidball |
| `0x710063904c` | `CPoisonFlyAIComponent_Destroy` | restores the vtable that CPoisonFlyAIComponent::refl_Construct stores (g_unk_7101a58510), destroys the embedded attack at +0x146c8, then runs the base destructor |
| `0x7100649430` | `CCharClassQuetzoaAIComponent_InitStatics` | static initialiser of the CCharClassQuetzoaAIComponent unit: the header ids, the tunable, the enum CCharClassQuetzoaAIComponent::ESubspecies and the class (refl_GetClass fn_7100648ce0) |
| `0x7100661340` | `CRinkaUnitComponent_InitStatics` | initialiser of unit 981 (CRinkaUnitComponent): the header ids, the class, the enums CRinkaUnitComponent::ERinkaType and ECentralUnitType, the ids rinkainitloop and rinkaspawningloop and the path rinka_init.bcptl |
| `0x7100668660` | `CCharClassRodomithonXAIComponent_InitStatics` | initialiser of unit 987 (CCharClassRodomithonXAIComponent): the header ids, the class, the enum CCharClassRodomithonXAIComponent::SFirePillarConfig::EType, the struct SFirePillarConfig and the TVFirePillarConfigs collection types |
| `0x7100671920` | `CCharClassRodotukAIComponent_InitStatics` | initialiser of unit 991 (CCharClassRodotukAIComponent): the header ids, the classes, the tunable, the enum CCharClassRodotukAIComponent::SAbsorbConfig::EType and the struct SAbsorbConfig |
| `0x710066a4b0` | `CRodotukSuckAttack_DeletingDestroy` | restores vtable g_unk_7101a5da10 (the one CRodotukSuckAttack::refl_Construct, 0x710066c81c, stores), destroys the +0x70 member (fn_7100d62bd8) and the list member (vtable g_unk_7101a5db18), then CAttack's part (fn_71003606c0), then operator delete |
| `0x710066a624` | `CRodotukSuckAttack_Reset` | runs the attack reset part (fn_71003609b8, which other attacks reset/end overrides also call); if the pending effect flag is set it stops the player-info effect (fn_7100f0dd3c) and clears the flag; sends the timeline a fixed id with all flags; calls fn_710066a760, fn_7100d633ec and the AI component's fn_71010fa790; resets its own fields at +0x68 and +0x70; no vtable store |
| `0x710066a9e0` | `CRodotukSuckAttack_Update` | runs the base attack update (fn_71003609a8) with dt; in mode 1 either runs its own step (slot 0xe8) with dt or sends a message and sets state 3 (slot 0xf0) |
| `0x710066ab68` | `CRodotukSuckAttack_SetState` | stores the given state at +0x60, then runs that state's entry: state 0 sends an action chosen by the Rodotuk AI's mode to the owner's animation component, state 1 clears the effect flag and the counter, state 3 stops the player-info effect if it is pending and calls fn_710066a760 |
| `0x71006741d0` | `CSabotoruTurnInDoorAttack_InitStatics` | static initialiser of the unit: the header ids, the class, the enum CSabotoruTurnInDoorAttack::EState and the id initattack |
| `0x71006783a8` | `CSabotoruAIComponent_Destroy` | restores vtable g_unk_7101a5e9d8 (the one CSabotoruAIComponent::refl_Construct, 0x710067a5cc, stores), destroys the embedded CSabotoruTurnInDoorAttack at +0x14780 (its listener, then CAttack's part), then the base (fn_7100369380) |
| `0x710067844c` | `CSabotoruAIComponent_DeletingDestroy` | the same destruction as CSabotoruAIComponent_Destroy, then operator delete |
| `0x710069afac` | `CScourgeTongueSlashAttack_UpdateAim` | with a CScourgeAIComponent owner AI and its character class, updates the aim angle (+0x64) and distance (+0x68) and hands them to the AI (stored at +0x14748 while CCharClassScourgeBlockAimTrack holds, else fn_710069f604) |
| `0x710069cd80` | `CScourgeTongueSlashAttack_InitStatics` | static initialiser of the unit: the header ids, the class, the enum CScourgeTongueSlashAttack::EState and the ids tongue_slash_attack_init, tongue_slash_attack_1 and TongueBreakableTileBlocker |
| `0x71006a6de4` | `CShakernautPiercingLaserAttack_Construct` | the same inlined body as CShakernautPiercingLaserAttack::refl_Construct (0x71006a9400): the attack base constructor fn_710036069c, vtable g_unk_7101a62b48 and the listener's vtable |
| `0x71006a9a70` | `CShakernautPiercingLaserAttack_InitStatics` | initialiser of unit 1042 (CShakernautPiercingLaserAttack): the header ids, the class, the enums CShakernautPiercingLaserAttack::EState and ESide and the ids such as right_attack_piercinglaser_relaxtoattack |
| `0x71006b6e50` | `CShelmitPlasmaRayAttack_InitStatics` | initialiser of unit 1049 (CShelmitPlasmaRayAttack): the ids plasma_ray and Angle, the shelmit impact and destruction path effect paths and the enum CShelmitPlasmaRayAttack::EAttackState |
| `0x71006bcc90` | `CShelmitAIComponent_InitStatics` | initialiser of unit 1054 (CShelmitAIComponent): the ids Angle, Factor, unsheltered_relax, flee2patrol_walk and fDamageShelmitExplosion, fDamageShelmitDefault and the like, and the enum EShellState |
| `0x71006d0e30` | `CTakumakuDashAttack_InitStatics` | initialiser of unit 1075 (CTakumakuDashAttack): the header ids, the class and the enum CTakumakuDashAttack::EState |
| `0x71006dae40` | `CCharClassVulkranAIComponent_InitStatics` | initialiser of unit 1083 (CCharClassVulkranAIComponent): the enums CCharClassVulkranAIComponent::EDir and ESubspecies and the animation ids turn2walk, burrowloop, patrol2combat and the like |
| `0x710070ce40` | `CTentacle_InitStatics` | initialiser of unit 1133 (CTentacle): calls CTentacle::refl_GetClass (fn_7100708410) and registers the CRntVector<std::unique_ptr<CTentacle>> collection types |
| `0x71007618d0` | `CBreakableTileGroupComponent_InitStatics` | initialiser of unit 1167 (CBreakableTileGroupComponent): the ids TILEGROUP, TileStates, FakeHusks and MINIMAP_TILES and the types CBreakableTileGroupComponent::STileInfo and SMinimapTileState |
| `0x7100763a90` | `CBreakableVignetteComponent_InitStatics` | initialiser of unit 1168 (CBreakableVignetteComponent): the id OCCLUDER_VIGNETTES and the class CBreakableVignetteComponent |

**Declined** (left as `fn_<addr>`; functions referenced from generated directories were skipped and are not listed):
- CGoliathAttack: `0x710058e488` (the bodies reach only base-class offsets, so the class prefix rests on unit membership alone; left for a vtable-slot check); `0x710058e67c` (what the body does is not plain enough for a name).
- CNailongAIComponent: `0x7100620e0c` `0x7100620ba0` `0x7100621020` `0x7100621d38` `0x710061ff98` `0x7100621174` `0x71006219f4` `0x71006220bc` (what the body does is not plain enough for a name).
- CPoisonFlyDiveAttack: `0x71006312bc` (the bodies reach only base-class offsets, so the class prefix rests on unit membership alone; left for a vtable-slot check); `0x7100633198` `0x71006331ec` `0x710063302c` `0x7100632ee4` (what the body does is not plain enough for a name).
- CPoisonFlyAIComponent: `0x7100639274` `0x71006394d0` `0x7100639ec0` `0x71006392cc` `0x71006396dc` `0x710063970c` `0x71006395fc` (what the body does is not plain enough for a name).
- CCharClassQuetzoaAIComponent: `0x71006eeb40` (what the body does is not plain enough for a name).
- CRinkaAIComponent: `0x710065e31c` (the bodies reach only base-class offsets, so the class prefix rests on unit membership alone; left for a vtable-slot check); `0x710065e238` `0x710065e014` (what the body does is not plain enough for a name).
- CRinkaUnitComponent: `0x710065f364` `0x710065f250` (what the body does is not plain enough for a name).
- CCharClassRodomithonXAIComponent: `0x7100666a90` `0x7100666ad0` (what the body does is not plain enough for a name).
- CRodotukSuckAttack: `0x710066c7b0` `0x710066aee8` (what the body does is not plain enough for a name).
- CCharClassRodotukAIComponent: `0x710066fbc0` (what the body does is not plain enough for a name).
- CSabotoruTurnInDoorAttack: `0x7100673a18` (what the body does is not plain enough for a name).
- CSabotoruAIComponent: `0x7100679e38` (what the body does is not plain enough for a name).
- CScourgeTongueSlashAttack: `0x710069a7ac` (a thin wrapper whose start-check role and prefix rest on the unit alone; its vtable slot could not be checked here); `0x710069b178` `0x710069a7e4` (what the body does is not plain enough for a name).
- CShakernautPiercingLaserAttack: `0x71006a8fd8` (what the body does is not plain enough for a name).
- CShelmitPlasmaRayAttack: `0x71006b6dc8` `0x71006b46c8` `0x71006b6508` `0x71006b638c` (what the body does is not plain enough for a name).
- CShelmitAIComponent: `0x71006bb110` `0x71006bb668` `0x71006bc918` `0x71006bc004` `0x71006bb7bc` `0x71006ba4fc` `0x71006b9ec4` `0x71006b9f94` `0x71006ba298` (what the body does is not plain enough for a name).
- CTakumakuDashAttack: `0x71006d06bc` `0x71006d0244` `0x71006cdecc` `0x71006cfcac` (what the body does is not plain enough for a name).
- CTentacle: `0x710070a5f8` (what the body does is not plain enough for a name).
- CCharClassBreakableScenarioComponent: `0x7100751a60` (the unit calls both classes' getters and lists the CCharClass first, so the prefix is unsettled); `0x710075163c` `0x7100751708` (what the body does is not plain enough for a name).
- CBreakableTileGroupComponent: `0x7100760bf0` `0x71007613d8` (what the body does is not plain enough for a name).

**Independent review.** Two fresh subagents that had not seen my reasoning each got the sources and 25 names drawn at random, with the instruction that a prefix must be earned (a, b or c above) and the audit finding from #743 that about 1 in 4 unprefixed inferred names were vague or wrong.
- First review (seed 20261201, 25 of 35): 25 right, 0 vague, 0 wrong on the names, but it rated three prefixes as resting on the unit alone; those three were dropped (`0x71006312bc`, `0x710058e488`, `0x710065e31c`). Five reasons it found incomplete were corrected.
- Second review on a new sample (seed 20261202, 25 of 32): 23 right, 2 vague, 0 wrong. Both vague names were reverted (`0x710069a7ac`, whose start-check role rests on the unit alone, and `0x7100751a60`, whose unit lists the CCharClass first). Five reasons it found incomplete or overstated were corrected.

**Cost.** This session so far, all three batches and six reviews included: about $87 at the pilot's rates, about 1.01 per name over the 86 names in #658, #663 and here.

**Note for later.** `0x71006390f0` is named `CPoisonFlyAIComponent_DestroyAndDelete` (from another session); the convention elsewhere is `_DeletingDestroy`. Left alone here.

**Name what CStrId.h still had by address: the pool's storage, capacities and globals (reflection-open, CStrId.h) (#758, 2026-12-01).**

`include/base/global/CStrId.h`, the string-id header that 6,795 of the waiting reflection functions reach
(`tools/refl_families.py`), loses the placeholders that have evidence for a name. No function changes status
(`check.py`: 0 regressions; `lost_matches.py`: none lost).

### The pooled string and the pool

- `StringPoolEntry` (0x48 bytes) is laid out whole: `heap_copy` (0x0, the pool's own copy of the text, allocated
  by StringPool_Insert when its last argument is set and there is text, freed by StringPool_Release), `ref_count`,
  the string at 0x10 to 0x40 as `CRntString`'s own members (`text`, `length`, `allocator`, `owns_allocator`,
  `hash`, `borrowed`; declared one by one because the id code reads `text` and `hash` through this struct's own
  access paths), `copy_text` (0x40, StringPool_Insert's last argument; set in the empty entry) and `reads`.
- `StringPool::published_in`: the global the pool is published in (the constructor stores its second argument
  there, the destructor clears it).
- `StringPool::unk_0x8` keeps its placeholder: the constructor clears the byte and nothing reads it (not the
  pool's insert 0x71000801e4, find 0x71000804f8, release 0x71000803a4 or destructor 0x7100080004, nor any
  matched source). The comment says so.
- The `UnkHashedString` alias goes; its two sources and four drafts name `StringPoolEntry`.

### The pool's storage

- `StringPoolStorage` (was `UnkStringPoolHolder`; inferred): the 0xe8 bytes the pool is built in, the
  function-local static that `EnsureStringPool` and `EnsureFilePathPool` create. Its constructor (0x710007fe68)
  takes the capacity and the global it publishes the pool in; the source file is renamed to match
  (`src/base/global/StringPoolStorage.cpp`). The raw storage is `bytes`, with a comment pointing at the layout
  (`base/global/UnkStringPoolBody.h`).
- The constructor's and destructor's addresses are named in trailing comments (`// fn_710007fe68`), which
  `tools/dread/asm_labels.py` already reads, instead of `asm(...)` labels, which Clang 9 ignores on special
  members anyway. Without the labels the port's Clang emits the mangled names too, so the two aliases that give
  the definitions their address names are now emitted by every Clang (`port_sweep.py` compiles the sources
  touched).
- `StringPool_Capacity` (0x7100080568, returns 45,000) and `FilePathPool_Capacity` (0x7100080570, 44,000),
  through `tools/rename.py`: the bucket and node counts the two pools' storage is built with (the constructor
  passes the value to the set's setup, fn_7100080578, as both counts). The lifted copies keep their address
  names (generated).

### The globals, by the global name map (#751)

`tools/rename_global.py` puts `g_string_pool` (0x7101d47108), `g_file_path_pool` (0x7101d47200), `g_empty_text`
(0x710162e2ed) and `g_empty_str_id` (0x7101d470e0) into `data/global_names.csv`. The header's four `asm(...)`
labels go, and every hand-written use of the address names is renamed (283 uses of the empty id in 217 files,
three draft uses of the pool; generated sources keep the placeholders, which the tools resolve to the same
address). All names are inferred.

### What is left in the header, and what it costs

- `StringPool::unk_0x8` keeps its placeholder, as asked: the pool's constructor clears the byte (the only store,
  0x710007fe94) and nothing reads it. Besides the pool's own functions (insert 0x71000801e4, find 0x71000804f8,
  release 0x71000803a4, destructor 0x7100080004), a scan of the whole text section that follows every load of
  either pool pointer through its GOT slot (8,868 loads) finds no byte read at +8. It is now the only
  placeholder in the header that the waiting functions reach: alone it blocks 342 of them (3,648 bytes), and
  2,578 (395,768 bytes) once the `CRntVector` and `IAllocator` pull requests land (`refl_families.py`'s
  placeholder sets, counted per function). Not declaring the byte (an unnamed gap before `empty`, whose offset
  is asserted) would free them; that is the owner's or the coordinator's call, so it is not done here.
- `UnkStrId` (the id type of a reflected function's name): this tree's second destructor form of the same id,
  not an engine type, and with no name that has evidence; the 1,006 functions that reach it also reach type
  getters by address.

`refl_families.py --census`: `reflection-declared` 1,506 before and after (the first placeholder of the 342
functions that stopped at the storage type is now `unk_0x8`).

**Type CType's attribute container, registry link and derived types; drop the views over them (reflection-open, CClass.h) (#755, 2026-12-01).**

`include/base/reflection/CClass.h`: three of `CType`'s members get their types, and the code that read the
first through private views now reads its real members (`Attributes` as #746 declares it).

### `CType`'s members

- `m_attributes` (0x80) is `Attributes*`: the container `TypeAttributes` (fn_710009dd6c) creates on first use.
- `m_nextRegistered` (0x88) is `CType*`: the next type in the registry's list (fn_710009ec00 links it; the list
  head `g_unk_7101d5bdc0` is declared `CType*` where it is used).
- `m_derivedTypes` (0x90) is `CRntVector<CType*>`: the types derived from this one (the drafts of the
  registry's start-up pass and of `CPointerType`'s referred types read it).

### No more views

`src/base/reflection/CType.cpp` and `src/base/reflection/CType/CType_Helpers_ovb0053.cpp` read the attribute
container through three private structs reached by `reinterpret_cast` (`UnkReflAttrsInit`,
`UnkTypeAttrs_ovb0053`, `UnkAttrTable_ovb0053`). They are gone: the creation on first use stores
`Attributes`' own fields (the dictionary's, `default_type`, `target = EAttributeTarget::Type`), the release
walks `attrs->values`' keys and values, and the lookup is `attrs->values.Find(key.name)` against
`attrs->values.End()`. Every function keeps its status: `CType_Helpers_ovb0053.cpp` 10 of 10 match,
`CType.cpp` 3 of 4 (fn_710009d7a8 stays at 16.4%, as on `main`); fn_710007fe68 (98.1%) and fn_71002fc970 (0.0%)
are unchanged.

Drafts: `fn_710009deb0` (the same lookup, `UnkAttrTable_l09deb0` gone) and `fn_71000a4b60` (walks the typed list
and pushes the derived type as a `CType*`; its void* list head and casts go) keep their grades
(`drafts.py grade`: control flow 97.9%, operations 62.0%).

**One declaration each for 21 more shared symbols (Brief G, batch 2) (#752, 2026-12-01).**

Before: 246 symbols were declared in more than one file, with 422 copies beyond the first (`tools/decl_check.py`, main after #750).

After: 226 symbols in more than one file, 353 extra copies (69 fewer), no conflicting signature, nothing new (`decl_check.py --strict --base origin/main` passes).

Brief G, batch 2: 21 more shared symbols get one declaration, in the header of the unit that defines them (by `data/tu_map.csv` for functions, by the unit order of `.data` and the code that stores them for vtables). Each new header declaration has a one-line comment.

- **Vtables (4).** `g_unk_7101a21af8` (CBoneControlDef, new `include/game/animtree/CBoneControlDef.h`), `g_unk_7101a21fc8` (laid out with CLookAtPosControlDef's data, new `include/game/animtree/CLookAtPosControlDef.h`), `g_unk_7101a1a138` (CTrack's: the base destructor in unit 44 resets to it; `include/base/global/timeline/CTrack.h`), `g_unk_7101a3c6c8` (CChozoWarriorAttack's, `include/game/CChozoWarriorAttack.h`).
- **Lua helpers (2).** `fn_71010bf400` and `fn_71010c0cd0` in `include/game/UnkTU2677.h`.
- **Energy wave constants (2).** `g_unk_7101648d28`, `g_unk_7101648d18` in `include/game/CAbilityEnergyWave.h`.
- **Collision collector (1).** `CCollisionComponent_CollectRecordsBySecondaryId` with its result vector alias in `include/game/CCollisionComponent.h`.
- **Navmesh (2).** `CNavMesh_GetVertex` in `include/game/navmesh/CNavMesh.h`, `fn_71002afcd8` (the crossing test) in `include/game/UnkNavMeshCell.h`.
- **Light event and wide text (3).** `fn_7100066698`, `fn_710006669c`, `g_unk_7101647684` (the empty wide string) in `include/base/global/timeline/CEvent.h`.
- **Unit headers (4).** `CSubAreaManager_Reset` (`UnkTU2577.h`), `fn_710002d3e0` (`UnkTU36.h`), `fn_710008c174` (`UnkTU67.h`, with the file-path id alias its definition uses), `fn_7100a68fb0` (`CWaterTriggerChangeComponent.h`).
- **.rodata constants (2).** `g_unk_71016477b4`, the zero CVector4D (new `include/base/math/UnkZeroVector4.h`), and `g_unk_7101647774`, a 0.001 tolerance (new `include/base/math/UnkScaleTolerance.h`), next to the existing zero and one vectors.

Declarations whose types changed (the definition's types won; no cast added):
- `CNavMesh_GetVertex`: `src/game/UnkNavMeshCellLoad.cpp` and `src/game/navmesh/CNavMesh.cpp` called it through an opaque `struct Mesh`, so the call named `_Z18CNavMesh_GetVertexP4Mesht`, which nothing defines. Both now alias `Mesh` to `UnkNavMesh`, the definition's type, and the call names the definition's symbol. Code bytes are unchanged; only that relocation's name moved, in `fn_71002b0880`.
- `fn_71010c0cd0`: callers declared the last parameter `UnkPropBag*`, the definition `void*`; callers now pass their `UnkPropBag*` to the definition's `void*`.

Left for a later batch:
- `fn_7100e59d18`, `fn_7100e5854c`, `fn_7100e588d0`, `fn_7100e5a114` (dictionary helpers): each caller builds the parameter type from its own copy of the record and key types, so one declaration needs those types shared first (type-name work).
- `CAttack_GetPreset`, `CAttack_MakeIdWithAnimState`, `fn_710050e8e4`, `ConstructErasedValueVectorFromArray`: the callers name different parameter or return types from the definition, and the call sites would need a cast or a shared type; not settled without the binary.
- `fn_7100126bf0`, `fn_71001271d0`, `fn_7100128510`, `fn_7100129910`, `fn_710012b330` (contact tests): the callers define their own `UnkBox2D`, `UnkCircle2D` and `UnkContactBuffer`, which clash with the `include/` ones.
- `fn_710013c7e0`: `UnkTU112.h` forward-declares a global `UnkTunableRegistry`, while the callers use `base::reflection::UnkTunableRegistry`.
- `CEnumType_GetValueByNameIdOrMinusOne`, `fn_7100097d18`, `fn_7100095e98`, `fn_7100adc1d8`: their home is under `include/base/reflection/`, which this brief stays out of.
- `g_unk_7101a72d70`, `g_unk_7101a20090`: the owning unit isn't clear from the data order.
- The `UnkEnumType` globals and getters (`g_unk_7101d60e78`, `g_unk_7172735f58`, `g_unk_71729f0220`, `fn_710009ffd4`, `fn_710009fb38`, `fn_7100231b40`, `fn_7100231c1c`): the callers use several unrelated `UnkEnumType`s.
- Template-typed helpers (`fn_71007ed25c`, `fn_7100241b30`, `fn_7100f6e784`, `fn_7100f5db00`, `fn_71000d99d0`, `fn_7100ae31f8`, `fn_7100440f5c`, `fn_71007d70d8`): parameters are local templates over local tag types.

How it was checked without the game files: every file this branch changes, and every hand-written includer (transitively) of every header it changes (995 sources), plus the 1509 generated sources that include them, was compiled with the project compiler (Clang 9.0.1, `tools/buildcfg.py` flags) at `origin/main` and on this branch, and the per-function code bytes and relocations compared (callee names reduced to their `fn_`/`g_unk_` token): all identical except the one relocation name in `fn_71002b0880` described above. The self-hosted `check` job is the byte proof against the original.

**Name IAllocator's slots: Allocate, Free, GetAllocationSize, the owner thread and the rest (reflection-open, CRntVector.h) (#759, 2026-12-01).**

`base::IAllocator` (`include/base/global/CRntVector.h`), the allocator interface every `CRntVector` and
`CRntSmallDictionary` allocates through, gets its slots named. Stacked on #756 (`CRntVector::grow_on_access`); until that merges its commits show here too.

### The slots

Named from the two implementations behind the interface, the default allocator (vtable 0x7101a1ac38,
`base::UnkDefaultAllocator`, which `GetDefaultAllocator` hands out) and its sub-allocators (vtable 0x7101a1ab48,
`base::UnkSubAllocator`); all names are inferred:

| Slot | Name | Evidence |
|---|---|---|
| 0x0, 0x8 | `~IAllocator()` | both implementations' first two slots are their complete and deleting destructors |
| 0x10 | `Initialize(begin, end, name, arg)` | the sub-allocator creates its heap over [begin, end) and becomes ready; the default allocator carves its four sub-allocators from the range |
| 0x18 | `Finalize()` | the sub-allocator clears its ready flag; the default allocator forwards to its four |
| 0x20, 0x28 | `SetAllocationDisabled(bool)`, `IsAllocationDisabled()` | the flag the sub-allocator's allocate (fn_71000813e4) tests before anything else: while set it returns null; the default allocator ignores the set and reads false |
| 0x30, 0x38 | `SetOwnerThread(void*)`, `GetOwnerThread()` | they store and return the word at sub-allocator +0x28 (-1 at first; the default allocator ignores the set and reads -1); fn_71000813a4, which the default allocator's Allocate (fn_71000831a8) calls for each sub-allocator, accepts one when the word is -1 or equal to `nn::os::GetCurrentThread()` |
| 0x40 | `Allocate(size, align, flags)` | |
| 0x48 | `Free(ptr)` | |
| 0x50 | `GetAllocationSize(ptr)` | the usable size of an allocation (the default allocator asks the sub-allocator that owns it) |

Nothing in the tree calls slots 0x0 to 0x38 through the interface, so only their declarations change. (The
sub-allocator's own `field_0x28` in `base/UnkDefaultAllocator.h` is that owner thread; it is left for that
class's own change.)

### The call sites

About 1,640 calls of `Allocate`, `Free` and `GetAllocationSize` in about 690 sources and headers, and those of the
drafts. The rename follows the compiler, so a call through another class's slot of the same number (the
sub-allocators' own, local mirrors of an allocator, function-pointer tables) is unchanged: every error
"no member named 'vf_0x40|48|50' in 'base::IAllocator'" from the host Clang with the port sweep's flags over
every file of `src/` had its token replaced at its line and column, until none was left; then four templates no
source instantiates (their receiver is a `CRntSmallDictionary` or a struct whose `allocator` is declared
`base::IAllocator*`); then every draft that spells one of the three tokens, through `trymatch.py`'s Clang 9 errors
the same way. `tools/gen_tables.py` emits `Allocate` in the one generated table that allocates
(`src/tables/video_map_7100ef378c.cpp`, regenerated).

Every source compiles for both compilers (`port_sweep.py`); no function changes status.

**Shared members in UnkActor, UnkAIComponent and the GUI state; fn_7100b73624; screen refuses the second views round 4's readers caught (#757, 2026-12-01).**

**Members carved out of padding in the shared placeholder types that round 4's readers (PRs #741, #748) and the held first drafts pointed to, the functions they make honest, one new match (`fn_7100b73624`), and a screen in `tools/match_batch.py` that refuses the second-view forms the readers caught by hand.** Every layout keeps its size and offsets (asserts added); no function changes status except `fn_7100b73624` (U to O).

### Members

- `UnkActor` (`include/game/UnkActor.h`):
  - +0x1c0 `CLifeComponent*`, the life component: `fn_7101161088` (in the unit `tools/tu_map.py` names after CLifeComponent) tests it, and `fn_710116a170` and `fn_7101167da0` (CPlayerLifeComponent's unit) take the player's.
  - +0x1d0 `void*`: the Shelmit grab reads two flag bits at its +0x248.
  - +0x1f0 `void*`: the follow-path actions copy 12 bytes from its +0x40; the Shelmit grab and Kraid read it as their own types (two sources from main read it through the padding).
  - +0x200 `UnkPlayerMovementCache*`, the movement: the player's goes to `fn_71010d7a6c` and `fn_71010d7aac` (CPlayerMovement's unit).
  - +0x278 `UnkAttackComponent*`, a new header (`include/game/UnkAttackComponent.h`): `fn_7101136308` (CAttackComponent's unit) reads its flag at +0x48, +0x1a0 is the attack it runs, and slot 0x178 is called by the GoliathX and Autsniper AI components.
- `UnkAIComponent` (`include/game/UnkAIComponent.h`) now spans CAIComponent's reflected size, 0x146b0: +0x1610 the range source, +0x14678 a word and 12 bytes (the follow-path actions of the behaviour tree store an id and a position there; the GroundShocker stores -1 and a direction), +0x1468c to +0x14694 a value and its two edges. The view `fn_71010fa828` derived from it with padding is gone.
- `UnkSource` (`include/game/UnkSource.h`, which nothing included): the three follow-path files use it instead of three identical local copies.
- `UnkGuiObjectState`: the anchor at +0 (`fn_71011f6344` turns it into a position), the size at +0x14 and the scale at +0x1c as 2D values. `UnkGuiDisplayObject`: the parent at +0x120 (the full-name builder of CDisplayObject walks it).
- `UnkGuiPos` is now `UnkLabelVec2` under another name: `fn_7100b73624` passes `fn_71011f6344`'s result straight to the frame scaling `fn_71011b80b8`, so the two are one type.

Not done: `UnkTrackRecord` at +0x18. It is `base::global::timeline::CTrack` (0x18 bytes, its floats at +0x10 and +0x14), and +0x18 is the first member of whichever track class the query asked for: a `CStrId` in CCharClassOverrideSamusMeleeActionTrack, `EWings` in CCharClassCommanderWingsTrack. The honest form is `UnkTrackQuery::result` as a `CTrack*` with a downcast per class, across some twenty files; left for a pull request of its own.

### Functions

- Matched, new: `fn_7100b73624` (GUI::CScene3D: fits the scene's viewport into its parent's), in the unit's existing file beside its caller, through the two header changes the first-draft run asked for.
- Offset casts removed, all still `O`: `fn_7100387680`, `fn_71003dd084`, `fn_710060e888` (the follow-path actions), `CCooldownXBossStrongWhipAttack_UpdateCountdownAndEmitOnExpiry`, `fn_71005cb394` (Infester), `fn_71006d57f8` and the Takumaku's flipped twin, `fn_7100588858` (GoliathX), one of `fn_71004c4fac`'s two and one of `fn_71004c8428`'s three (their tunable reads remain). In the changed files `fakematch.py` counts offset casts 14 -> 3.
- Second views removed: `fn_71010fa828`'s derived AI view, CLabel's width view and byte index, `fn_71011ff97c`'s reads of the state now name the size and scale.

### Retries (`match-c15`, clean pool, `--again`)

Six functions whose blocking type this changes, at round 4's settings (effort medium, K=3, a 32,000-token cap): $0.98, 4 kept by the compile, 3 landed ($0.33 each):
- `CChozoCommanderAIComponent_StartKiGrabUnlessInUltimateGrab`: the barrier becomes a null-tolerant getter of the running entry; the candidate's changed parameter type was left out (it matches with the file's own).
- `fn_71011b8344` (UnkTU2744): the barrier goes; the bucket search is a `for` loop that keeps the previous node, and the unlink an if/else.
- `fn_7100600b94` (Kraid): the candidate kept the offset as the third slot after `field_0x1d8` (refused); written by hand through the new `UnkActor::field_0x1f0`.
- Refused on reading: `CAutsniperShootAttack_SendLaserDamageRequest` (a view of the life component with 49 placeholder virtuals, and a tunable view of a global). Not kept: `fn_71004c8428`, `fn_71004c4fac` (their tunable reads).

### The screen

`form_checks` (the clean and first-draft pools share it) now also refuses, each counted against the text replaced:
- a cast to a struct the candidate defines of a member, a call's result or a global whose type the file or the headers define whole (`second_views` saw only a variable);
- a struct the candidate derives from such a type whose own members start with padding;
- `__atomic_*`/`__sync_*` builtins other than the acquire load of a static local's guard byte, and `__builtin_assume`;
- a void*, byte or padding-only member that the text only takes the address of, casting it or comparing it.

The request rules say the same. A unit test per form. Run over round 4's 137 compile-kept candidates without asking anything: it refuses 25 of the 59 the readers rejected, and flags 4 of the 78 landed, each a part the readers had removed by hand or a form the rules now name (a member read through `__atomic_load_n`, a tunable view).

**Name CRntVector's grow-on-access flag (reflection-open, CRntVector.h) (#756, 2026-12-01).**

`CRntVector::field_0x14` is `grow_on_access` (inferred): whether `GrowAt` grows the array to an index past its
end. `GrowAt` (fn_71000305d8, fn_71002b9ed8 and their copies) is the only code that reads the byte; the
constructors set it (true by default) and the copies and moves carry it over. `include/base/global/CRntVector.h`
is in reach of 5,597 of the waiting reflection functions (`tools/refl_families.py`), and this byte was the first
placeholder for 2,283 of them.

The rename follows the compiler, so only `CRntVector`'s member and that of classes derived from it change (other
structs with a `field_0x14` keep theirs): the header first, then every error "no member named 'field_0x14' in
'base::global::CRntVector<...>'" (or in a class derived from it) that `tools/port_sweep.py` reported over `src/`,
then the same through `trymatch.py`'s Clang 9 over every draft that spells the token. 95 sources and headers, 32
drafts, three comments; no generator spells it (the generated sources compile unchanged). `include/game/UnkMovedVec.h`,
a separate struct of the same layout, keeps its own placeholder and reads the vector's flag by its new name.

Every source compiles for both compilers (`port_sweep.py`: 9,855 of 9,855); no function changes status.

**Merge four partial type views into their fuller layout (Brief F, part 3) (#754, 2026-12-01).**

Before: 148 type names had different definitions in different files. For four of them, one file's copy was only a leading part of the other's: the same members at the same offsets, with fewer trailing members, or without the inline helpers (a destructor, `operator()`, `PushBack`) the fuller copy has. In `UnkArgument` the only difference was `template <typename T>` against `template <class T>`.

After: those four (`UnkArgument`, `UnkNavMeshCallback`, `UnkClearedArray`, `UnkSortedList_ovb0229`) each have one definition, the fuller one, in a header under `include/game/` (`UnkArgument.h`, `UnkNavMeshCallback.h`, `UnkClearedArray_untyped.h`, `UnkSortedList_ovb0229.h`), included by the 15 sources that wrote them out. The first commit gives the shorter copies the fuller text; the second moves the now-identical copies into the headers. `UnkClearedArray_untyped.h` sits beside the existing `UnkClearedArray.h`, which defines a different array type.

| `tools/struct_check.py` | origin/main | this PR |
|---|---|---|
| names in more than one file | 223 | 219 |
| definitions beyond the first | 486 | 475 |
| same text everywhere | 75 | 75 |
| different texts | 148 | 144 |

Tried and not included:
- **`UnkNode`** (backed out in the third commit): the same move made the check job report `fn_710037ca84` as a REGRESSION (was O), though the host build's objects were identical. That file's comment says its shorter view keeps the zero stores in the matching order, so both files keep their own copies, as on main.
- **Renaming apart** (per-file suffix such as `_ovb0183` or the `fn_` address): of 93 single-file differing copies, none passed all of these. 78 appear in a function signature shared with another file (`decl_check --strict` flags the definition), or are named inside another type that is itself written in several files, so a rename makes that other name's copies differ more (`struct_check --base` fails). Of the 15 left, 12 are in files the host build cannot compile, so the objects cannot be compared, and 3 change a mangled symbol name (`folded::fn_7101050878`, `UnkMovedArray`, `UnkRecordIdArray` in function names), which would change what the check job matches.
- **Seven other partial views** (`UnkPolyVector`, `UnkPointSet_b61`, `UnkTarget108`, `UnkNavVec_b65a4`, `UnkColor_710050f26c`, `UnkSetupNamedDef`, `UnkContact_710012be70`): the fuller text does not compile in, or changes the objects of, the file with the shorter copy.

Acceptance test, with no game data: every changed source and header compiles with the host Clang and the port sweep's setup, and each changed source's x86-64 disassembly and relocations are identical to origin/main's (15 sources). The byte proof is CI's `check` job.

**Retire UnkReflNames.h: the last sources and the two generators name ReflectedObject (#753, 2026-12-01).**

The last step of Brief A2's object rename (`briefs/A2_reflection_compat_sweep.md`), after #721 and #724: nothing names `UnkReflObject`, `UnkReflObjectB`, `UnkReflAttrKey`, `UnkReflAttrs` or `UnkReflValueRef` any more, and `include/base/reflection/UnkReflNames.h` is deleted (with its include from `CClass.h`).

- **Templates and generators, together:** `UnkReflCast.h` (`refl_CastTo`, `refl_CallAndCastArg`, `refl_SetDynamicValue` and the copy helpers), `UnkReflStatics.h` (`refl_FindTyped`, `refl_FindTypedHidden`) and `UnkCloneHelpers.h` now take and return `ReflectedObject*` and call `refl_GetDynamicClass()`; `tools/gen_statics.py` and `tools/gen_clones.py` emit the same type in their explicit instantiations and declarations, and `src/clones/` and `src/reflection_statics/` are regenerated. The regenerated diff is that rename and nothing else (checked line by line: the removed lines with the type renamed are exactly the added lines). The generators report gen_statics 865 of 865 candidates byte-identical and gen_clones 6,570 of 6,583.
- **The sources the slices left:** 26 in `src/game`, 1 in `src/game_hi`, 24 in `drafts/game` and two headers `main` gained meanwhile (`include/game/UnkSphereEntry.h`, `include/game/UnkBeamAnimation_ovb0138.h`): the explicit specializations and callers of those templates, which had to move with them, plus a few files the earlier slices missed. The five names were replaced word for word; the forwarder calls `vf_0x0()` / `vf_0x18()` that then no longer compiled were found by the compiler (its "no member named" errors, file, line and column) and replaced by `refl_GetDynamicClass()` at those places only, so a file-local struct with its own `vf_0x0` is untouched.
- **One hand edit,** in a draft (`drafts/game/UnkTU818/fn_7100573a60.cpp`): a file-local template called `vf_0x0()` on two types, one a reflected component (now `ReflectedObject`) and one a file-local AI struct whose own slot-0 virtual was named `vf_0x0`; that virtual is renamed `refl_GetDynamicClass` (it is the class getter) so both resolve.
- `tools/tests/test_gen_clones.py` expects the new spelling.
- **No declaration kept the old spelling for its symbol's sake.** Every function named `fn_<addr>` maps by name; the template instances in `src/clones/` map by their tag. `check.py` reports no relocation mismatch and no `EQUIV` row went stale here.

**Name map for globals: data/global_names.csv, resolvers, tools/rename_global.py (#751, 2026-11-30).**

Globals get readable names the way functions do. Until now a global named in source had to be bound to its
address by an `asm("g_unk_<addr>")` label on its declaration, and the readability rule (`tools/refl_families.py`)
counts any `asm(` label as a placeholder, so no global could count as named. This adds a name map for globals
and teaches every resolver to read it.

**`data/global_names.csv`** (`tools/dread/global_names.py`): `address,name,name_source,reason`, the conventions of
`data/names.csv`. `name` is the qualified name the declaration demangles to (`g_foo`, or `ns::g_foo`);
`name_source` is `inferred`, or `string|rtti|reflection` when the binary's metadata names it. A name may not also
be a function's name in `data/functions/`.

**Resolvers taught the map** (a mapped name resolves exactly as `g_unk_<addr>` does):
- `tools/asmdiff.py`: new `name_address(name)` (TARGET_RE, then the map), used by `target_resolver` and
  `default_resolve`. Through it: `tools/check.py`'s relocation check, `tools/ref_check.py` and
  `tools/name_check.py` (both use `check.diff_with_targets`), and the generators' strict verification
  (`gen_clones`, `gen_lift`, ... call `asmdiff.diff_object(strict=True)`).
- `tools/port_link.py`: `Resolver.reference` (rule `global_name`), the classification of undefined symbols, and
  the DATA class (`is_data_name`), so a named global's references and definitions are data at its address.
- `tools/port_lift.py`: its relocation-name resolver.
- `tools/equiv_test.py`: `Context.address_of`; and the digest (`equiv_test.digest`, `drafts.py`) through
  `dread.names.normalise_symbol`, which now spells a mapped global as its placeholder, so naming a global changes
  no verdict.
- `tools/data_map.py --address` takes a mapped name.
- `tools/decl_check.py` tracks mapped globals like named free functions (one declaration per symbol), and reads
  the base tree with today's global names (`global_renames_since`), so a rename alone adds nothing.
- Worker context (`tools/match_batch.py` `ref_name`, `tools/batch/lean/context.py`, `prepare.py`, `similar.py`)
  names a mapped global by its name instead of `g_unk_<addr>`, and the header index finds its declaration.
- Not changed: `tools/gen_lift.py`'s `defined_outside` maps hand-written *function* definitions only; a global is
  never a function, and the generators keep emitting `g_unk_<addr>` in their own outputs (as they keep `fn_` for
  renamed functions), which every resolver still maps to the same address. `tools/gen_clones.py` and the other
  generators only emit placeholders; their strict check goes through `asmdiff`.

**`tools/rename_global.py <addr> <name> --reason ... [--source S] [--dry-run] | --revert <addr> | --check | --list`**:
writes the row, rewrites every hand-written use (src/, include/, drafts/, port/ outside the generated
directories; comments and strings left alone) from `g_unk_<addr>`/`unk_<addr>` or an earlier name to the new
one, and drops the asm labels that name the address. It refuses a function-local static (its symbol carries
its function's, so it keeps its label), a name whose qualifier is not the scope the declarations are written
in, a name a function or another global has, a name already spelled in the tree, and a placeholder spelled in
a string literal. `--revert` is the exact inverse in the code. `--check` (new step in the `policy` job, next to
`rename.py --check`) fails on a bad row and on hand-written code that still spells a mapped global's placeholder
or asm label.

**Proof on one global**: `0x71016477a8` -> `g_vector3d_one` (inferred: three floats (1, 1, 1) in .rodata just
after the two zero vectors, the default scale several units copy; read from the dump). Declared once in
`include/base/math/UnkOneVector3.h`; 22 uses in 10 sources and 3 drafts rewritten; no generated file in src/ but
one lift (`src/lifted/`, which keeps its placeholder) uses it. Not in `CStrId.h` or `CFilePathStrId.h`.
- `check.py --version 2.1.0 --update` (after merging main): no REGRESSION, DUPLICATE or RELOC, no stale
  verdict, `data/functions/` unchanged; `lost_matches.py --base origin/main`: none lost.
- The new reference is checked, not skipped: `trymatch.py` on `UnkTU54_Decompose_l077620.cpp` matches, and with
  the row's address deliberately changed it prints a RELOC line for `g_vector3d_one` (row restored).
- `fn_7100572a68` (minor, registers-only, with a `pass` verdict) uses it: `equiv_test.py` still passes and
  `check.py` finds its verdict current, so the digest is unchanged by the name.
- `decl_check.py --strict --base origin/main`, `struct_check.py --base origin/main`, `rename.py --check`,
  `rename_global.py --check`, `policy_check.py`: pass.
- Dry runs on the `CStrId.h` labels (`g_string_pool`: 1 label dropped, 3 draft uses rewritten; `g_empty_text`:
  1 label) and a refusal on a function-local static's label; nothing written there (next PR).

Tests: `tools/tests/test_global_names.py` (23 tests, made-up rows and a made-up tree): the map's rules, lookup
and normalisation, each resolver path (asmdiff, check, port_link, equiv_test, data_map, worker context),
decl_check's tracking and base renames, and the tool (labelled global moved into the map, namespaced global,
refusals, dry run, revert as inverse, `--check` flagging stale spellings). Full suite green; `docs/commands.md`
regenerated.

Next (second PR, after `claude/refl-open-4` merges): `g_string_pool`, `g_file_path_pool`, `g_empty_text` and
`g_empty_str_id` into the map, dropping their labels in `CStrId.h`.

**Move src/game and drafts off the old reflection spellings (#724, 2026-11-30).**

Slices 2 to 5 of Brief A2 (`briefs/A2_reflection_compat_sweep.md`), after #721 (slice 1), in one pull request. They were #724 (`src/game`, first half), #725 (`src/game`, second half), #726 (drafts, first half) and #727 (drafts, second half); #725 to #727 are merged into this branch and closed in favour of it, so `main` takes one more CI round instead of four.

Before: 663 hand-written files (366 in `src/game`, 296 in `drafts/`) still spelled the reflection base types by their placeholder names (`UnkReflObject`, `UnkReflObjectB`, `UnkReflAttrKey`, `UnkReflAttrs`, `UnkReflValueRef`) and called the non-virtual forwarders `vf_0x0()` / `vf_0x18()`.

After: they use the names PR #688 gave them: `ReflectedObject`, `ReflectedObjectDestructorFirst`, `refl_GetDynamicClass()`, `AttributeKey`, `Attributes`, `TypedValueRef`. No code changes meaning; the compatibility headers still keep the old spellings compiling for what is not moved yet.

- **Replaced:** the five type names word for word, and only the `vf_0x0()` / `vf_0x18()` calls the compiler resolves to the forwarders (found by marking them deprecated in a scratch tree and compiling every source), so file-local structs with their own `vf_0x0` are untouched.
- **Left for the generator PR:** explicit specializations and calls of `refl_FindTyped` / `refl_CastTo` and friends keep `UnkReflObject`, because `UnkReflCast.h` / `UnkReflStatics.h` and the generated `src/clones/` / `src/reflection_statics/` instantiate them with that type.
- **Drafts** are not built or counted, so CI proves nothing about them; every draft that compiled with the host clang before still does.

**One declaration each for the attack vtables and 14 more shared symbols (Brief G, batch 1) (#750, 2026-11-30).**

Before: 265 symbols were declared in more than one file, with 574 copies beyond the first (`tools/decl_check.py`). The five attack-class vtables alone had 116 local copies, one `extern void* g_unk_...[];` per copy constructor.

After: 246 symbols in more than one file, 422 extra copies (152 fewer), no conflicting signature, nothing new (`decl_check.py --strict --base origin/main` passes).

Brief G, batch 1: one declaration per shared symbol, in the header of the unit (or class) that defines it.

- **Attack vtables (5 symbols, 116 copies).** The copy constructors of CAttack's subclasses store the vtables layer by layer, and the reflected sizes fix which layer is whose: CAttack is 0x28 bytes and CChozoCommanderAttack 0x48, and the constructors copy 0x8 to 0x28 under the first vtable and 0x28 to 0x48 under the second. So `g_unk_7101a24060` is CAttack's vtable (`include/game/CAttack.h`), `g_unk_7101a35248` CChozoCommanderAttack's, `g_unk_7101a356c8` CChozoCommanderGroundAttack's (every ground attack stores it third), `g_unk_7101a35018` CChozoCommanderAirAttack's (every air attack, ZeroLaser included, stores it third), and `g_unk_7101a3e3a8` CCooldownXBossAttack's (next to its subclasses' vtables already declared there). The generated clones still declare `g_unk_7101a24060` as `char[]`; none of them includes these headers.
- **14 symbols from `tools/decl_plan.py --write`** (of the 24 it planned), moved with `tools/hub_migrate.py`, and the files it left finished by hand: `fn_7100017390`, `fn_7100089ef4`, `g_unk_71726e8d00`, `g_unk_717273b7c0`, `fn_71009a1f40`, `g_unk_717273c650`, `fn_71009b0800`, `g_unk_7101d4d828`, `fn_7100d7c42c`, `fn_7100ee6884`, `fn_7100faa3d8`, `fn_7100fcdf00`, `fn_710007ca94`, `fn_71000fbce0`. Each new header declaration has a one-line comment.

Declarations whose types changed at a call site (the definition's types won; no cast added):
- `fn_71000fbce0` in `CSoundSystem_Groups_ovb0074.cpp`: the file's own `struct UnkSoundSystemATK;` became `using base::snd::UnkSoundSystemATK;`, the type the header and the definition use.
- `g_unk_71726e8d00` in the three `CHecathonAIComponent` files: they named it `base::reflection::UnkTunable`, the definition's unit the global `UnkTunable` of `game/UnkTUProperty.h`. The three files only take its address, so they now include `game/CCharClassHecathonAIComponent.h` and drop their alias.

Left for a later batch:
- `fn_7100d59994`, `fn_7100d5a304` (the collision tracker calls): main renamed their parameter type to `base::reflection::ReflectedObject` while this batch ran (#747), so they wait for that work to settle.
- `fn_7100ae986c`, `fn_710111b230`, `fn_71011cd5dc`: moving them changed the code of a function in an includer of their header (`CGameBlackboard_Maps_ovb0064.cpp`, `CSpawnGroupComponent_Holders_ovb0065.cpp`, `UnkTU2747_Lists_ovb0182.cpp`), so the header declaration is load-bearing there; not settled without the binary.
- `g_unk_71727bca40`, `g_unk_71727bca80`, `g_unk_71727bcac0`, `g_unk_71727bcb00`: `src/game_s7/fn_7100db69a8.cpp` brings in these names with a `using` declaration that conflicts with a global one.
- `g_unk_710b371058`: `src/engine/SystemStartup.cpp` defines its own `Uuid`, which `game/malloc.h`'s chain redefines.

How it was checked without the game files: every file this branch changes, and every hand-written includer (transitively) of every header it changes, 648 sources in all, was compiled with the project compiler (Clang 9.0.1, `tools/buildcfg.py` flags) at `origin/main` and on this branch, and the per-function code bytes and relocations compared (callee names reduced to their `fn_`/`g_unk_` token, since a parameter type changes the mangling): all identical. The self-hosted `check` job is the byte proof against the original.

Reusable: `hub_migrate.has_include` matches an include by its file name only, so a file that includes `game/CSamusHangMovementState/CParams.h` counts as already including `game/CSamusMovementState/CParams.h`; the files it left with "use of undeclared identifier" were that.

**Declare Attributes and AttributeKey's flags; name CTypedValue (reflection-open, item 3) (#746, 2026-11-30).**

Item 3 of the reflection-open pass: the attribute container and the attribute key are declared, so the 602
`src/reflection/` functions whose only placeholders in reach were `AttributeKey::field_0x14` and
`Attributes::unk_0x0` move to `reflection-declared` (`tools/refl_families.py`: 4,164 -> 4,766 functions,
418,452 -> 554,392 bytes; reflection-open 6,089 -> 5,487).

### `base::reflection::CTypedValue` (the engine's name)

The 0x18-byte value the tree called `UnkReflValue` is `base::reflection::CTypedValue`. The reflection registers
`base::global::CRntSmallDictionary<base::global::CStrId, base::reflection::CTypedValue>`; that dictionary's
destroy (fn_71000d7ef8) destroys values of 0x18 bytes with fn_71000a1c60, the destructor the attribute
insertion calls on these values, and an element's attributes are exactly such a dictionary (below). The class
is now in `include/base/reflection/CTypedValue.h` (a `class` with `public:` members, as the generated sources
forward-declare it); `UnkReflValue` stays as an alias in `UnkReflValue.h` for the sources that still spell it.
Its members keep their placeholder names. Mangled names that took the old type now say `CTypedValue`.

### `Attributes` (0x38 bytes)

`values` (`CRntSmallDictionary<CStrId, CTypedValue>`), `default_type` and `target`, from the constructors
(TypeAttributes, fn_710009dd6c: an empty dictionary with step 10 and flags 0x3e, null type, target 0; the field
constructor fn_71000e6e4c: the field's type and target 1 in its first container, null and 1 in its second) and
from the insertion (src/base/reflection/UnkReflAttrs.cpp: a new value is converted to `default_type` when the
registry names no type for its key, and taken only when the key's targets have the bit of `target`).

`EAttributeTarget` is declared with its four values, `Type`, `Variable`, `Function`, `FunctionParameter` (0-3),
the names and values the enum's registration (src/game_s1/fn_7100094300.cpp, through fn_7100093f60) gives.

### `AttributeKey`'s u16 at +0x14: two flags

The attribute registry keeps a copy of every key: fn_710008f3b0 hands each key getter's result to
fn_71000a5174, which appends the key's five members to the registry's keys by name.
- `editor_only` (+0x14, inferred name): fn_71000a5174 sets it when the key is registered while
  g_unk_7101d5bdd8 (the "_EditorOnly" default, which also marks the types registered then "_EditorOnly",
  fn_710009ec00) is on; SetAttribute takes no new value under a key whose registry copy has it.
- `hashed` (+0x15, inferred name): HashFlaggedAttributeKeysAndValues hashes the key and value of exactly the
  attributes whose registry copy has it. The 13 keys built with 0x100 there set it (Version, Name, IsLink,
  Persistence, sSerializationType, sBinaryDeserialize, bBinaryDumpable, eLinkTarget, ...).

Splitting the u16 into two bools leaves the key getters' bytes as they were: `tools/gen_statics.py` now
emits `HashedAttributeKey` / `refl_GetHashedAttrKey<G>` (formerly `UnkReflAttrKeyFlags` /
`refl_GetAttrKeyFlags<G>`, which stored the u16), keeps only a u16 of 0x100 (a test covers the other values),
and wrote all 13 getters again, byte-identical.

### Users moved

- `HashFlaggedAttributeKeysAndValues` (src/game/UnkTU70/UnkTU70_Digest_l093bb8.cpp) reads `Attributes` and the
  registry's `AttributeKey::hashed` instead of its two private views; still matching.
- `SetAttribute` (src/base/reflection/UnkReflAttrs.cpp) keeps its private views: written over `Attributes`
  it compiled further from the original (frame 0x80 against 0x70), so it stays as it was (minor, unchanged).

### Not done

`CVariable`'s first 0x38 bytes and its second container (`attrs_0x70`, which holds the attributes of a collection
field's elements: TypeSelectionEnabled, eLinkTarget, AfterElementDeserialization, FileFilter on vectors) are the
next blockers of 90 + 108 functions; its layout from the constructor fn_71000e6e4c is name, offset, type, two
16-byte typed index words (getter and setter), the two containers and a u16 at 0xa8 nothing is seen reading.

**One header for 8 more identically written-out types (Brief F, part 2) (#749, 2026-11-30).**

Before: after #747, 83 type names were still written out with the same text in several files.

After: 8 more of them have one definition in a header under `include/` (new: `base/UnkFilePathList_71000839a0.h`, `game/UnkBuiltId.h`, `UnkEntityBox.h`, `UnkFilePathList_b0248.h`, `UnkPartsRecord.h`, `UnkSoundHandle_ovb0126.h`, `UnkStrIdField.h`, `UnkValuesIdArrays.h`), included by every file that wrote one out. No definition's text changed, apart from names that the sources reached through `using base::global::...` or `using namespace base::global;`, which the headers write out qualified.

| `tools/struct_check.py` | origin/main | this PR |
|---|---|---|
| names in more than one file | 231 | 223 |
| definitions beyond the first | 504 | 486 |
| same text everywhere | 83 | 75 |
| different texts | 148 | 148 |

Method as in #747. Held back from this batch, with the reason:
- `UnkReleasedStrId` and the records that hold one (`UnkIdValues`, `UnkIdValues4`, `UnkFreedIdArray`, `UnkIdArrayOwner`, `UnkIdRecord18`, `UnkKeyedThreeArrays` and others): other files use the same name for a typedef of a different string-id type, so one header would collide there. This is a renaming question (step 2), not a move.
- `UnkClassEntryContext`: moving it changed the host build's code for `CBaseObject`'s constructor files, so it stays until that is understood.
- the `UnkStatics_*` groups: their definitions need a header under `src/` (`UnkStaticInitS7.h`, `UnkStaticInit.h`).
- copies inside `#pragma pack`, `#if` or an anonymous namespace, copies whose local helper types differ, and copies in this week's off-limits files.

Acceptance test, with no game data: every changed source and header compiles with the host Clang and the port sweep's setup, and each changed source's x86-64 disassembly and relocations are identical to origin/main's (22 sources). The byte proof is CI's `check` job.

**Land twenty held first-draft matches, with the declarations they share moved to headers (#744, 2026-11-30).**

Lands matched texts that PR 737 (and PR 735) held outside the tree, rewritten onto the current names and headers, with the shared declarations they needed moved into unit headers. Each was built again with `trymatch.py` and read.

**String-pool group (14 of 16 landed, U to O, 5,596 bytes).** Rewritten onto PR 733's names (`StringPoolEntry`, `StringPool`, `StrIdBase`, `FilePathStrIdBase`, `g_string_pool`, `g_file_path_pool`, `g_empty_text`): `fn_71000e9730`, `fn_71002ecaec`, `fn_710086f870`, `fn_710086fb24`, `fn_71005fd134`, `fn_710061bf24`, `fn_71007754b8`, `fn_7100ca08b8`, `fn_71011ac570`, `fn_710114dd70`, `fn_7100e9c258`, `fn_7100acf988`, `fn_7100df60c0`, and `fn_7101041d34`. Changes beyond the renames:

- `fn_7101041d34` is the default constructor of the audio preset that `UnkTU2647_Copy_l036fb8.cpp` already describes; it is written there with that file's preset type, its guarded id table and its settings defaults, instead of a second view of the 0x5d0-byte value.
- `fn_7100df60c0` pushes through `CRntVector::PushBack` (the owner's +0xa0 is a vector) and reads the camera class's name as `CType::sName`, where the candidate spelled out the push and viewed the class through a struct of its own.
- `fn_71005fd134`'s empty first parameter is `UnkNoArg`, as its caller in `CKraidAIComponent_b35.cpp` declares it; the id's string is read through `StringPoolEntry::String()`.
- `fn_71011ac570` uses `base::IAllocator` instead of its own view of the allocator's slots.
- Declarations moved to headers so the new files add no copy: `g_unk_7101d676d8` (new `include/base/res/CRes.h`; `CRumbleManager.cpp` includes it), `fn_710086f9e0` (`UnkTU1325.h`), `fn_7100253834` (`CActorComponentDef.h`), `CCollider_SetShape` (`CCollider.h`, with the definition's types; `UnkShapeFactory.cpp` casts its owner and shape at the call), `fn_7100e9565c` (`UnkTU2566.h`, both copies in `UnkTU2566_Minimap_ovb0199.cpp` removed), `g_unk_71727c8390/8398/83a0` (`UnkTU2564.h`, removed from `game_s7/fn_7100e72680.cpp`), `fn_71011579c8` and `g_unk_7101cb38a8` (`CFXComponent.h`).

Held: `fn_71001b1b90` matches only with its own copy of the pair, file-info and registry types that `UnkTU25_FindNewest_l01a39c.cpp` defines for its sibling `fn_710001a39c`, and declares that sibling with its own return type. With the sibling's types (and a 0x30-byte file info) it is two instructions off: the original passes the query mask in an 8-byte stack slot. Landing it means moving that pair to a header and settling the mask's type. `fn_7100e1cd34` declares `fn_7100e1d620` with its own copy of the drop map; written against `UnkTU2560_Insert_le1d620.cpp`'s types it makes one call fewer, so it stays out until the two views are one.

**Callee declared in another source (6 of 7 landed, U to O, 2,584 bytes).**

- `fn_71000038f8` (the blend transformer's set-shared): its call to the base `CAnimationSkeletonTransformer_SetSharedPtr` loads -1.0 into the first float register, so the base takes a time (unused, like its flag and index). The definition gains `f32 time`; `fn_710014af54`, which leaves that register as it came, forwards a time like its neighbour `fn_710014b37c`. The flag is `s32` (with `bool` the store differs). Declarations in `include/base/animation/CAnimationSkeletonTransformer.h` (new) and `CAnimationBlendSkeletonTransformer.h`; `UnkUnit146_SetShared_b55.cpp` includes them.
- `fn_710046eefc`, `fn_7100498694` (CChozoRobotSoldier and CChozoWarrior AI components' constructors): `fn_71003ac064` in `CBossAIComponent.h`, `g_unk_7101a38c68` in `CChozoRobotSoldierAIComponent.h`, and the three warrior attacks' constructors in new unit headers (`CChozoWarriorDeflectorShieldAttack.h`, `CChozoWarriorGlaiveSpinAttack.h`, `CChozoWarriorGlaiveWalljumpAttack.h`); `fn_710049d418.cpp` and the soldier's destructor include them.
- `fn_71005d11fc`: `fn_71005d1be4` in a new `CInfesterBallAIComponent.h`.
- `fn_71009e801c`: calls `unk_prop_bag::fn_710033187c` through `game_s7/UnkPropBagS7.h` (the candidate declared it again with its own types); `UnkSamusSettings` gains `f32 field_0x68` (read as a float rate and multiplied by the frame time; it was inside `pad_0x3c`, layout unchanged).
- `fn_7100dddaa0`: `fn_7100dddc28` in a new `UnkTU2548.h`, removed from `CTunableCutscene_CallableCopy.cpp`.

Held: `fn_7100124170`. Its callee `fn_710011f1ec` is declared as a member (asm label) of three local polygon-array types in unit 108, and its array type is `UnkTileOutline` where unit 108 has `UnkPolygon_l11f6a8`; landing it honestly means moving that array to a header first.

**Refused forms, screen-refused matches and PR 735's three (none landed here).** Each wants a header change or a second view removed before it reads as source; none was rewritten in this PR.

- `fn_7100086fa0` reaches the cache's set at +0xb0 and its table of contents at +0x18 through the addresses of a `u64` and a `bool` member; it needs those two embedded objects in the device's layout.
- `fn_7100fc7268` gives its node list descriptive member names (the list has `base::UnkVtableList`'s shape), reaches the vtable by a byte offset and passes its vector to two callees through casts to their own element types.
- The seven screen-refused matches (`fn_71007c1d50`, `fn_7100979514`, `fn_7100b00b74`, `fn_71011a97ec`: second views of `UnkDropSpawnComp_ovb0096`, `UnkWeakHandle`, `UnkReflObject` and a member of the model manager; `fn_7100212794`, `fn_71002128f4`: a caller's by-value result type defined again; `fn_7100e56058`: an untyped store) were not rewritten.
- `fn_7100b73624` would read honestly with two small header changes: `UnkGuiObjectState` naming its anchor at +0 and its floats at +0x14 and +0x1c, and `UnkGuiDisplayObject` naming the display-object pointer at +0x120 (inside its padding). `fn_7100226d9c` (an embedded object reached through a byte member) and `fn_71011a1d00` (two members of `UnkGameManagerSub_0x608` and a caller that passes it) are as PR 735 left them.

**Clean pool, round 5: 42 more matching functions lose their steering forms (#748, 2026-11-30).**

**The rest of the clean pool of `tools/match_batch.py` (after #741): 42 more matching functions lose an offset cast, an asm barrier or an empty block, and stay `O`.** Four batches (`match-c11` to `match-c14`, 134 requests) at the settings of #741 (effort medium, K=3, a 32,000-token cap), with the requests that carry the forms not to copy and the function's declarations. With these the pool holds no function that was never asked about, except one in `src/base/reflection/`, left for the workers there.

### Landed: 42 functions

`match-c11` (16): `fn_7100066f68`, `fn_71002811b4`, `fn_71004467a4`, `fn_71004550f0`, `CEmmySancAIComponent_WriteTunableIfOutsidePhase2HeatShape`, `fn_710050eca0`, `fn_71005c54e4`, `CKraidSpinningNailsAttack_TakeNextPatternNailsDef`, `fn_7100687008`, `fn_7100698ff4`, `fn_71007c46b4`, `CMagnetSlidingBlockComponent_SetCollidersAndSpeed`, `fn_71009b0adc` (reads `CType::m_copyAssign`), `fn_7100a1f768`, `fn_7100aae6a8`, `fn_7101192944`.

`match-c12` (4): `fn_7100220228`, `fn_71005a0af4`, `fn_71009e5114`, `fn_7101105148`.

`match-c13` (12): `fn_7100066cac`, `CAbilitySpeedBooster_TryActivate`, `fn_71003ba368`, `CCooldownXBossFireBallMovementComponent_FillDamageParams`, `fn_71006051ec`, `CNailuggerAcidBallMovementComponent_FillSpitDamageRequest`, `fn_71006c79b4`, `fn_710086f6a8`, `fn_71008e7bc0`, `fn_71008e7f98`, `fn_7100bbd750`, `fn_71001bdd50`.

`match-c14` (10): `fn_71001bb60c`, `fn_710039f628`, `fn_710066fbc0`, `fn_71006ace64`, `fn_71006e0f30`, `fn_710071f5ac`, `fn_7100871d7c`, `fn_71008721e4`, `fn_71009e754c`, `fn_71001bc2dc`.

Most are typed reads of a tunable (a placeholder view of a type the tree only forward-declares), `StringPoolEntry::Key()` for a hash read at +0x30, or a barrier undone by a helper or a plainer branch. Changed by hand and built again with `trymatch.py`: two pairs of functions in one file each (`fn_71008e7bc0`/`fn_71008e7f98`, `fn_7100871d7c`/`fn_71008721e4`) were kept separately and are merged here; `fn_71001bdd50` and `fn_71001bc2dc` keep their own parameter types where the candidates took a caller's; two helpers got plainer names (one had a meaning nothing supports), and one C-style cast became a `reinterpret_cast`.

### Kept by the compile and rejected on reading: 30 functions

- A second view of a type a header or the file defines, by a cast or by deriving from it with padding (13): `fn_7100387680`, `fn_71003dd084`, `fn_710060e888`, `fn_7100600b94`, `fn_71006ded20`, `fn_7100c9fe00`, `fn_7100a3da50`, `fn_71006f230c`, `fn_7100a23220`, `fn_71007ec5e4`, `fn_710048da20`, `fn_7100db2468` (which also repeats a helper the file has), `fn_7101092690`.
- The offset kept in another form: a neighbouring member indexed past itself, integer arithmetic on the pointer, a `u32` array read as pointers (4): `fn_71006d57f8`, `fn_71005cb394`, `fn_71007e8804`, `fn_7100dad940`.
- `volatile` or a barrier replaced by `__atomic_load_n` (4): `CMultiLockOnPointComponent_MarkLockedInBlockOnHit`, `fn_7100a6a64c`, `fn_7100897458`, `fn_7100898498`.
- A barrier replaced by `__builtin_assume` (2): `fn_7100e5ee6c`, `fn_7100e60af4`.
- A member made up only to take its address (2): `fn_7101084270`, `fn_710104de9c`.
- A changed signature the function matches only with (5): `fn_710037a410`, `fn_7100861fc8`, `CChozoCommanderAIComponent_StartKiGrabUnlessInUltimateGrab`, `fn_7100e943a0`, `fn_71001ebb34`.

### Numbers

| Run | Requests | Cut off | Cached share of input | Kept by the compile | Landed | Dollars | Per landed function |
|---|---|---|---|---|---|---|---|
| `match-c11` | 45 | 0 | 16% | 24 | 16 | 7.16 | 0.45 |
| `match-c12` | 36 | 0 | 24% | 14 | 4 | 5.58 | 1.40 |
| `match-c13` | 29 | 0 | 23% | 19 | 12 | 3.12 | 0.26 |
| `match-c14` | 24 | 0 | 29% | 15 | 10 | 2.16 | 0.22 |
| this pull request | 134 | 0 | 21% | 72 | 42 | 18.02 | 0.43 |
| with #741 (`match-c8` to `match-c14`) | 264 | 0 | 16% | 137 | 78 | 44.89 | 0.58 |

The smaller functions cost less per request ($0.09 to $0.16 in the last two batches against $0.17 to $0.25 for the largest) and matched more often. Of 137 compile-kept functions over both pull requests, 59 were rejected on reading (43%); the commonest refusal is a second view of a defined type that the screen cannot see, because the cast is from a member, a call's result or a global, or the view derives from the type.

**One header for 76 types written out identically in several files (Brief F, part 1) (#747, 2026-11-30).**

Before: 159 type names were written out with the same text in two to eight files each (634 definitions beyond the first, counting the differing ones).

After: 76 of them have one definition in a header under `include/`, and every file that wrote one out includes that header instead. No definition's text changed.

| `tools/struct_check.py` | origin/main | this PR |
|---|---|---|
| names in more than one file | 307 | 231 |
| definitions beyond the first | 634 | 504 |
| same text everywhere | 159 | 83 |
| different texts | 148 | 148 |

How (Brief F, step 1): for each same-text name, the definition, its comment and any out-of-line members it has were cut from every source and written once: into the header that already held a copy (20 names, e.g. `game/UnkAssignedSlot.h`, `base/UnkValues2.h`), else into a new header named for the type (61 new headers, `include/game/` or, when every user is under `src/base/`, `include/base/`). A local typedef or helper type the definition needs, written the same way in every copy (for example `typedef u32 a_u32` beside `UnkMinimapRect`), moved with it. Names a source brought in with `using base::global::CStrId;` and the like are written out qualified in the header. Each new header's includes are the ones every user shared, then cut to what it needs to compile on its own.

Layouts of real classes go in a header of their own, since a unit header stays declarations only: `CChozoCommanderGroundAttackLayout.h`, `CGooplotJumpAttackLayout.h`, `CHydrogigaAttackLayout.h`. The `void*` `UnkArray` three sources share is in `game/UnkArray_untyped.h`, apart from the template in `game/UnkArray.h`; the 0x7101cab338 specialisation of `UnkIdValueVecSize_b43a3` is in `game/UnkIdValueVecSize_b43a3_cab338.h`.

Left for later PRs (83 same-text names), with the reason:
- the copy sits inside `#pragma pack` or `#if` in some file, or in an anonymous namespace (moving it would change its packing or linkage);
- the definition needs a local type that differs between the copies, a header under `src/` (`UnkStaticInitS7.h`, `UnkStaticInit.h`), or names that a `using namespace` brings in;
- the type is defined in an off-limits file this week (`include/base/reflection/`, `CStrId.h`).

Acceptance test, with no game data: every source and header this branch changes compiles with the host Clang and the port sweep's flags (`tools/port_sweep.py`'s setup), and for each changed source the x86-64 object's disassembly and relocations are identical to origin/main's (122 sources). A first try that moved types out of `#pragma pack(4)` regions changed field offsets there; the test caught it and those names were taken out. The byte proof is CI's `check` job.

Reusable: a definition between `#pragma pack(push)` and `pack(pop)` cannot move to a plain header; compare objects before and after any such move.

**name_batch: gate proposed names on the evidence for their class prefix (#742, 2026-11-30).**

Before: `tools/name_batch.py` sent every proposed name to a reviewer that saw the same evidence as the proposer. Audits of about 2,100 landed names found one dominant failure it passed: `<Class>_<Rest>` on a function that is not that class's method (container instantiations, a neighbour's method named for a smaller reflected class, a derived prefix on a base method, free helpers). 109 such names were reverted (#715, #718).

After: the evidence of `tools/name_prefix_check.py` (#714) decides what happens to a proposal before review, and again at apply (Brief E, items 1 to 7).

The rules:

1. **Classify.** `build-review --proposals` (now with `--version`) classifies every proposed name with `name_prefix_check.classify`, imported, under the placeholder its definition carries now. The source index and the rest of the context are built once per run.
2. **Reject before review.** Class (d) with any of `container-verb`, `container-ctor`, `view-unsized`, `exceeds-class-size`, `table-conflict`, `typed-as`, `more-tables-than-subclasses`, `ambiguous-class` gets no review request. It is recorded in the review run's `gate.csv` (and `meta.json`, `rejected`) with the reason, and offered one second proposal: a propose run `<run>-second` is built alongside, whose requests say the first name was rejected for its prefix and ask for a name without a class prefix, the container's own operation, or a decline. A second proposal goes through the same gate when its own review is built; rejected again, it is recorded and not offered a third.
3. **Mandatory evidence review.** Every other class (d) proposal is reviewed with an "Evidence check" block: the class's reflected size, the first parameter's type and the extent its view shows, the units of the direct callers, and the flags. Its schema puts `about_this` first (named so it stays first in `requests.jsonl`, which is written with sorted keys); a verdict of `right` with `about_this` empty is counted as `vague` when results are read (`verdicts.csv` gains a `this` column).
4. **Classes (a) to (c)**, and names with no known class prefix, are reviewed exactly as before.
5. **Apply.** `apply` now takes `--version` (required) and classifies each name it is about to rename again, under the name its function carries on the tree being renamed; a name in the reject set is refused and listed in `apply.md`, whatever `verdicts.csv` says.
6. **Report.** The build summary prints the counts per class (a, b, c, d, none), rejected before review, sent to evidence review and second proposals offered; `apply.md` and `applied.json` add the second proposals that landed; `cost` prints a gate line under each run that has one.
7. **Tests** in `tools/tests/test_name_batch.py`, on made-up sources (no network, no game data): the gate for each class and each reject flag, one context per run built from the placeholders, `--version` required, the rejection recorded with its second-proposal run and instruction, no third proposal, the evidence block and the `about_this` schema, `right` without `about_this` read as vague, apply refusing a reject-set name, and the counts in the summary and in `cost`. `docs/commands.md` regenerated.

`tools/name_prefix_check.py` gains a `defined_as` argument to `classify` (a proposal's definition still carries its placeholder) and two small helpers, `flag_kind` and `facts`; its report is unchanged.

Not tested without game files: building the real context (`build_context` reads the Ghidra call graph and `tools/vtables.py`'s tables; run `python tools/vtables.py --version 2.1.0` first), how often each class occurs on real proposals, whether the model fills `about_this` usefully, and whether second proposals land.

A 50-function trial, for the maintainer:

```sh
python tools/name_batch.py build-propose --run trial-p --pool 1 --limit 50          # then submit, status, fetch
python tools/name_batch.py submit --run trial-p --budget 180
python tools/name_batch.py fetch --run trial-p
python tools/name_batch.py build-review --run trial-r --proposals build/name_batch/trial-p/proposals.csv --version 2.1.0
python tools/name_batch.py submit --run trial-r                                      # and trial-r-second, if it was built
python tools/name_batch.py fetch --run trial-r
python tools/name_batch.py fetch --run trial-r-second                                # then build-review it as trial-r2
python tools/name_batch.py apply --run trial-r --version 2.1.0                       # on a clean origin/main branch
python tools/name_batch.py cost
```

The gate line of `build-review` and `cost` gives the counts per class; `build/name_batch/trial-r/gate.csv` lists every proposal with its class, flags and outcome.

**refl_families: follow member types, inline code and asm labels (reflection-declared 4,164 -> 1,506) (#745, 2026-11-30).**

`tools/refl_families.py` follows what a strict reader follows. The read of `reflection-declared` on 2026-11-30 (#738, `data/family_reads.csv`) failed 11 of 20. The reader counted placeholders the rule did not reach: the types of the class's members, the inline code that `CStrId(#T, true)` and the `CClass` constructor run, and the `asm` labels and `g_unk_` globals that this code names.

### The rule change

Reach is now a closure with no depth bound. These are added to what the rule already followed (declarations, the types they name, bases all the way up):
- **Member types, transitively.** A reached type brings its data members (its bases' members too). A member held by value, or an array of them, brings its statement, so its type and that type's members in turn. A pointer or reference member brings only its initializer, because the pointee is not part of the object. This is why `CTrack::cls`, a `CClass*`, does not open every track, as the reader judged.
- **Inline code.** A function that a header defines and that code names brings its head and body: in its class's block or out of it, inline or a template. It also brings its class. Every reached type brings the constructors and destructor a header defines for it, and its bases' (a temporary's destructor, a base's constructor). What these bodies name goes on: functions, globals and their declarations, `asm` labels included. A body's own parameters and locals, and its class's data members, are not looked up by name.
- **Not followed:** a function body in the source itself (the generated source's other functions are read on their own text), and a member function's name in a block that no code names.

New helpers: `definitions()` (bodies with their owner class; constructors carry their initializers), `members()` (data members, value or pointer) and `own_names()` (parameters and locals). Unit tests on made-up text cover each step: a member's type, transitively through a base; a pointer member not followed; a base class's out-of-class constructor; a temporary's inline destructor; an inline getter defined out of its class; the source's own function not followed; and `--census`, which now also tries the unbounded rule. The docstring is the rule. `docs/reference.md`'s decision entry gets one sentence.

**Check against the failed read.** Under the new rule, the 20 functions of that read's sample (seed 2026113001 over the old pool) split 11 `reflection-declared` and 9 `reflection-open`. These are exactly the reader's 11 passes and 9 failures, the 3 doubtful ones included. They now fail on their `CStrId` members. The 11 are `refl_Hash`, `refl_Equals` and `refl_Destroy` of tracks and events with `bool`/`f32` members.

### The sub-families on main (`4da55daf5`)

| Sub-family | Before: functions | Bytes | Share | After: functions | Bytes | Share |
|---|---|---|---|---|---|---|
| `reflection-declared` | 4,164 | 418,452 | 9.17% | **1,506** | **16,064** | **0.35%** |
| `reflection-open` | 6,089 | 786,096 | 17.22% | 8,747 | 1,188,484 | 26.04% |
| `reflection-functions` | 79 | 187,412 | 4.11% | 79 | 187,412 | 4.11% |
| `reflection-undeclared` | 11,888 | 1,979,464 | 43.37% | 11,888 | 1,979,464 | 43.37% |
| `reflection-other` | 3,870 | 1,192,472 | 26.13% | 3,870 | 1,192,472 | 26.13% |
| all | 26,090 | 4,563,896 | 100% | 26,090 | 4,563,896 | 100% |

The 1,506 left are almost all the one-line `refl_Hash`/`refl_Equals`/`refl_Destroy` of timeline tracks and events whose members are plain values.

### Blockers now

By the first placeholder found (`refl_families.py --census`, the place it is in; the functions it is first for):

| # | Place | Placeholder | Functions | Bytes |
|---|---|---|---|---|
| 1 | `CRntVector` (`include/base/global/CRntVector.h`) | `field_0x14` | 2,288 | 400,188 |
| 2 | `Attributes` (`ReflectedAttributes.h`) | `unk_0x0` | 635 | 142,584 |
| 3 | `CBehavior` | `pad_0x10` | 590 | 65,464 |
| 4 | `CCharClassComponent` | `pad_0x30` | 515 | 46,108 |
| 5 | `EnsureStringPool` (`CStrId.h`) | `UnkStringPoolHolder` | 342 | 3,648 |
| 6 | `CComponent` | `pad_0x30` | 139 | 26,656 |
| 7 | `CStrId::Empty` (`CStrId.h`) | `g_unk_7101d470e0` | 128 | 85,168 |
| 8 | `CParams` | `pad_0x8` | 128 | 11,200 |
| 9 | `CFilter` | `pad_0x8` | 112 | 11,588 |
| 10 | `CCharClassUsableComponent` | `pad_0x1b4` | 95 | 14,892 |

The first placeholder is only one of a function's blockers. Per header, over all placeholders in reach (8,747 open functions):
- `CStrId.h` is in reach of 6,795 functions: `StringPoolEntry`'s and `StringPool`'s `unk_` arrays, `g_string_pool`'s `asm` label, `UnkStringPoolHolder`, `fn_7100080568` and `g_unk_7101d470e0`.
- `CRntVector.h` is in reach of 5,597: `field_0x14` and `IAllocator`'s `vf_` slots, reached through `Reserve`/`Free`.
- `CBaseObject.h` (`vf_0x18`) is in reach of 4,582 and `CGameObject.h` (`pad_0x8`) of 3,349.

Naming the placeholders of `CStrId.h` alone would free 342 functions. Naming those of `CStrId.h` and `CRntVector.h` together would free **2,578 functions (395,768 bytes)**. The next headers, greedily, add about 100 functions each (`CParams.h`, `CFilter.h`, `CTriggerLogicAction.h`, `CFilePathStrId.h`, `CClass.h`).

### Reads and headline

`data/family_reads.csv` is unchanged. `tools/refl_families.py` is among `GENERATORS["reflection"]`, so this commit makes `generator_state` report "changed" for both `reflection-declared` rows (checked: "1 commit ... since 9955d5975fe8"). A pass would be stale by itself. The latest row is a fail, which never counts, so the sub-family stays "read and failed" until a new read of the new pool.

Headline (`progress.py --quality`): before **22.70%** (12,714 functions), after **22.70%** (12,714). Among the matching functions, `reflection-declared` goes from 4,164 to 1,506 and `reflection-open` from 6,089 to 8,747.

Gates: `python -m unittest discover -s tools/tests -t .` (1,595 tests, OK), `gen_commands.py --check` (current), `policy_check.py` (0 problems). No source changes.

**Clean pool, round 4: 36 matching functions lose their steering forms; clean requests carry the forms not to copy and the declarations (#741, 2026-11-30).**

**The clean pool of `tools/match_batch.py` again, largest functions first: 36 matching functions lose a steering form (an offset cast, an asm barrier, `volatile`, a `goto` or an empty block), and stay `O`.** Three batches (`match-c8` to `match-c10`, 130 requests), run at the settings PR #737 found cheapest per match: effort medium, K=3, one 32,000-token output cap.

### The tool

- Clean-pool requests now carry what the first-draft requests got in #736: the list of forms not to copy from the sources shown, and the declarations other files have of the function (a header's, its callers'), with the rule that they fix its types.
- `--max-tokens` applies to every pool, not only first drafts.
- The screen was already shared: the clean pool goes through the same `form_checks` as first drafts (second views, repeated structs, empty member types, invented names, the hidden offset forms).

### Landed: 36 functions

As the compile kept them (26): `fn_71001bffc8`, `fn_71007e7c08`, `fn_71008be25c` (two gotos and a barrier become one if/else), `fn_7100b475d4`, `fn_7100cb5cbc`, `fn_710118ae80`, `fn_7100428af4`, `fn_71006d5e54`, `fn_7100831aa0`, `fn_710096aadc`, `CSPBTutoLogicAction_ResolveCentralUnitLinksAndRunSPRTuto`, `fn_7100a5f210`, `fn_7100eeaa48`, `fn_710110603c`, `fn_7100104940`, `fn_71001bbd6c`, `fn_71001e8e7c`, `fn_71002fe318`, `CChozoCommanderBeamBurstAttack_SignalBeamBurstStart`, `fn_71005c05b0`, `CKraidAcidBlobsMovementComponent_InitCharClassAndDamageId`, `fn_710086eb44`, `fn_7100918dbc`, `fn_7100a42b48`, `fn_7100ca35ec`, `fn_7100e9be04`.

Taken in part, then built again with `trymatch.py` (10):
- `CSwitchBetweenAIModesAction_Start`, `fn_7100429d10`: the barrier goes into a helper (the unhook of the old track), and the two gotos of `fn_7100429d10` become plain branches; the candidates' new vtable views (a struct of 195 placeholder virtuals, a view of a component the file already types) were left out, so the existing indexed calls stay, and `fn_7100429d10` keeps its one offset cast (its record type in `include/game/UnkAnimationComponent.h` has a string id where this function reads a word).
- `fn_7100c1dc78`, `fn_7100c27628`, `fn_7100d22174`: the candidates read the id's text and read count through a new view; written instead with `StringPoolEntry`'s own `text` and `reads` (`include/base/global/CStrId.h`), which also drops two `memcpy` stores each.
- `fn_7100fdd2b4`, `ZeroHeldOwnerCountIncrementOthersAndReleaseHandle`: the candidates changed the parameter type to a caller's declaration; the definition keeps its own.
- `fn_71005735b8`, `fn_710096b5a4`: the barrier is gone; the candidates' other changes (a vector view over two `u32` members, loops for `memset`) were left out.
- `fn_7100a1d23c`: the helper renamed from an `Unk` name to `OtherTrackHash_b56`.

### Kept by the compile and rejected on reading: 29 functions

- A second view of a struct a header or the file defines, through a cast or by deriving from it with padding (the screen does not see it when the cast is from a member or a call's result): `fn_710007454c`, `fn_7100440f5c`, `fn_7100586d0c`, `fn_7100a443c8`, `fn_7100fac824`, `fn_71011841b4`, `CCooldownXBossStrongWhipAttack_UpdateCountdownAndEmitOnExpiry`, `fn_71004cbaa8`, `fn_710107d680`, `fn_7100ee4550`, `fn_71002d596c`, `CAutsniperShootAttack_SendLaserDamageRequest`, `fn_7100aca6e0`, `fn_71010e655c`, `fn_7100775358`, `fn_71001dba58`.
- An offset kept in another form (indexing a word array, a neighbouring member indexed past itself, `this + 1`, an `At<>` helper, a one-element trailing array, `&count + 1`): `fn_71004cc42c`, `fn_71001dbe3c`, `fn_71004c8428`, `fn_7100dada0c`, `fn_71004076e4`, `fn_71009e51dc`, `fn_710014ce5c`.
- `volatile` replaced by `__atomic_load_n`: `fn_710077418c`, `fn_7100a6a4bc`.
- A padding-only struct made a member's type to take its address, or a `void*` member made up for the same: `fn_7100eead58`, `fn_7100a27884`.
- A changed signature the function matches only with: `fn_7100ab6a60`, `fn_71007fa610`.

### Numbers

| Run | Requests | Cut off | Cached share of input | Kept by the compile | Landed | Dollars | Per landed function |
|---|---|---|---|---|---|---|---|
| `match-c8` (largest 40) | 40 | 0 | 10% | 19 | 12 | 9.95 | 0.83 |
| `match-c9` | 40 | 0 | 17% | 19 | 10 | 8.53 | 0.85 |
| `match-c10` | 50 | 0 | 12% | 27 | 14 | 8.39 | 0.60 |
| together | 130 | 0 | 13% | 65 | 36 | 26.87 | 0.75 |

At effort medium no request was cut off. Of 65 compile-kept functions 29 were rejected on reading (45%, against about 20% in the earlier clean rounds): these are the larger functions, and most refusals are a second view the screen cannot see.

**Take back 117 unprefixed inferred names a blind read did not support (#743, 2026-11-30).**

Before: 522 inferred names that do not start with a class the binary names had only been checked in 15-name samples.

After: all 522 have been read, and the 117 the code does not support are back to `fn_<addr>` (data/names.csv goes from 1,841 to 1,724 inferred names). No code changes: every use is spelled as the placeholder again.

**journal_sync: keep at most 20 KB of a description, name the pull request for the rest (#740, 2026-11-30).**

Before: `tools/journal_sync.py` copied a merged pull request's "What this changes" section into `docs/JOURNAL.md` whole. One naming round's name tables add about 0.5 MB to the journal, which is split into files of at most 1 MB.

After: a description longer than `--limit` bytes (UTF-8, default 20 KB, Brief E item 8) keeps its first part, cut at the last line break inside the limit (at the limit itself when there is none, never inside a character), followed by one line: "(The rest of this description is in pull request #N.)". Shorter descriptions are unchanged.

How: `shorten()` in `tools/journal_sync.py`, applied by `entry()`; `--limit` on the command line. Tests in `tools/tests/test_journal_sync.py` on made-up text: a short description kept whole, a 2,000-line table cut at a line with the pointer line, a two-byte character not split, and the limit applied through `entry()`. `docs/commands.md` regenerated. `docs/JOURNAL.md` itself is not edited.

Nothing here needs game files.

**Move the first slice off the old reflection spellings (include/, src/base and tied files) (#721, 2026-11-30).**

Before: 132 hand-written files in `include/`, `src/base`, `src/engine`, the small `src/game_*` directories and the `src/game` files tied to those headers still spelled the reflection base types by their placeholder names (`UnkReflObject`, `UnkReflObjectB`, `UnkReflAttrKey`, `UnkReflAttrs`, `UnkReflValueRef`) and called the non-virtual forwarders `vf_0x0()` / `vf_0x18()`.

After: they use the names PR #688 gave them: `ReflectedObject`, `ReflectedObjectDestructorFirst`, `refl_GetDynamicClass()`, `AttributeKey`, `Attributes`, `TypedValueRef`. No code changes meaning; the compatibility headers still keep the old spellings compiling for the files not yet moved.

First slice of Brief A2 (`briefs/A2_reflection_compat_sweep.md`).

- **Replaced:** the five type names, word for word, and only those `vf_0x0()` / `vf_0x18()` calls that resolve to `UnkReflObject::vf_0x0` / `UnkReflObjectB::vf_0x18`. The calls were found by the compiler, not by text: the two forwarders were marked deprecated in a scratch tree and every source compiled, so a file-local struct with its own `vf_0x0` is untouched. One call inside a macro (`CLandmarkComponent_Find_b49a4.cpp`) was moved by hand; macro continuation backslashes were re-aligned.
- **Files:** 132 (6 `include/base`, 29 `include/game`, 19 `src/base`, 3 `src/engine`, 5 `src/game_*`, 62 `src/game`, 8 `drafts/game`). The `src/game` and `drafts` files are here because a header in this slice declares their functions, so declaration and definition move together (`decl_check --strict` passes only that way).
- **Kept for the generator PR:** `UnkReflCast.h`, `UnkReflStatics.h`, `UnkCloneHelpers.h` and every explicit specialization or call of `refl_FindTyped`, `refl_CastTo` and friends still name `UnkReflObject`, because the generated `src/clones/` and `src/reflection_statics/` instantiate those templates with that type. They move with `gen_statics.py` / `gen_clones.py` in a later PR.
- **Symbols:** functions named `fn_<addr>` map by name with the parameters stripped, so a parameter type change does not move them; CI's `check` job is the proof for the rest. No declaration was kept in its old spelling for a symbol's sake in this slice.
- **Checks run:** `decl_check --strict --base origin/main` PASS, `struct_check --base origin/main` PASS, `rename.py --check` 0 problems, `fakematch.py --base origin/main` nothing new; tool tests have the same 45 import errors as main locally (no capstone/pyelftools here); every source that compiled before still compiles with the host clang.
- No script is added: the sweep was a one-off.

**Read reflection-declared again: fails 11 of 20 (CStrId and CRntVector placeholders) (#738, 2026-11-30).**

Adds one row to `data/family_reads.csv`: a new independent read of `reflection-declared`, the reflection sub-family that `tools/refl_families.py` defines. **The read fails, 11 of 20**, so the sub-family still does not count, and the headline does not change. The 2026-11-29 pass stays in the file as history. It covered 131 functions under generator `dd76befa325c`.

### The sub-families on main (`bf7163a13`, generator commit `9955d5975fe8`)

| Sub-family | Functions | Bytes | Share of the family's bytes |
|---|---|---|---|
| `reflection-declared` | 4,164 | 418,452 | 9.17% |
| `reflection-open` | 6,089 | 786,096 | 17.22% |
| `reflection-functions` | 79 | 187,412 | 4.11% |
| `reflection-undeclared` | 11,888 | 1,979,464 | 43.37% |
| `reflection-other` | 3,870 | 1,192,472 | 26.13% |
| all | 26,090 | 4,563,896 | 100.00% |

PRs #733 and #734 named the string-pool types and described `CTrack` and `CEvent`. That took `reflection-declared` from 131 to 4,164 functions. Almost all of them are the value operations and getters of the `CCharClass...Event` and `CCharClass...Track` timeline classes.

### Census

`refl_families.py --census`: 10,253 functions belong to a declared class and register nothing. 6,089 of them have a placeholder within the rule's reach, and all 6,089 are `reflection-open`. So `reflection-declared` has **0** by construction, as intended.

### Spot check (mine, seed 113001, 10 functions)

The 10 functions: 3 refl_Hash, 2 refl_TypeOf, 2 refl_Destroy, 1 refl_Equals, 1 empty refl_AddFields and 1 `CClass::CClass<T::refl_Description>`. Their classes are 6 timeline events and 4 tracks. I opened each source, the class header, `CEvent`/`CTrack` (roots), `ReflectedClass.h`, `CClass.h` (`CType`, `CClass`, `ClassDescription`) and `CStrId.h` (`CStrId` and its base `StrIdBase`).
- No placeholder token appears in any function's text, its class header or its base chain, or in the blocks of `CType`, `CClass` or `StrIdBase`. The rule's reach is clean.
- Some placeholders sit one step outside the rule's reach. `StrIdBase::data` points to `StringPoolEntry`, which has `unk_` arrays. The rule does not follow member types. Elsewhere in `CClass.h`, `ReflectedObjectDestructorFirst::vf_0x10` and the `fn_`/`UnkRefl_` macros are present, but these classes do not reach them.
- `CType`'s `void* m_attributes` and `m_nextRegistered` are untyped.

The independent reader also judged these outside-reach places, and that is where the read failed.

### The read

One fresh, read-only subagent was given only the readable test from `CLAUDE.md`. It was told to count placeholders in the types and declarations a function's text uses, and in all their base classes. It was given the sample `refl_families.py --sample reflection-declared --seed 2026113001` (20 of 4,164). It read each source, class header and base chain.

**11 of 20 passed.** All 9 failures came through two library types, not the reflection sources:
- **`base::global::CStrId`** (`include/base/global/CStrId.h`):
  - `g_string_pool` is declared with an `asm("g_unk_7101d47108")` label.
  - `CStrId::Empty()` returns `g_unk_7101d470e0`.
  - `StrIdBase::data` is a `StringPoolEntry`, with `unk_0x0`, `unk_0xc`, `unk_0x18` and `unk_0x38` arrays.
  - `StringPool` has `unk_0x0`.
- **`CRntVector` / `IAllocator`** (`include/base/global/CRntVector.h`): `field_0x14`, and `IAllocator`'s `vf_0x0` to `vf_0x50`.

The failures by function:
- **4 `CClass::CClass<T::refl_Description>` (EndGrabEvent, FlyingTrack, StopCameraAnimationEvent, AllowShinesparkTrack).** They fail on both types. The constructor copies the name `CStrId` into `CType::sName`, builds `CType::m_derivedTypes` (a `CRntVector`), and builds the allocators of the `UntypedSmallDictionary`.
- **2 `refl_GetClass` (ShowMessageEvent, KraidBellyGrabTrack).** They fail on the `CStrId(#T, true)` temporary and its inline destructor.
- **3 (ShowTutorialMessageEvent::refl_Equals, ForceChangeToSubareaEvent::refl_Hash, FXSetAutoManagedEvent::refl_TypeOf).** They fail only because the class or its base `ICharClassFXSetAutoManagedEvent` has a `CStrId` member, which their text never touches. The reader flagged these as doubtful. Under the lenient reading the count would be 14 of 20, which still fails.

The 11 passes are refl_Hash, refl_Equals and refl_Destroy of tracks and events whose members are `bool` or `f32`.

The reader noted these but did not count them in the verdicts:
- `CType`'s `void*` members and the untyped `UntypedSmallDictionary`.
- Placeholders in `CClass.h` and `CStrId.h` that the sample does not reach.
- `CEvent::props`, a plain `u32`, although its comment calls it a `TEventPropsFlags`.
- The null `T* extra` parameter, which the `CClass` constructor uses only to deduce `T`.

### What this means for the rule

The read and `refl_families.py` disagree on two points:
- **Whose member types count.** The rule follows only what the text names and those types' base classes. The reader also counted the class's own (and inherited) members' types, and anything an inline constructor or destructor reaches.
- **What the `CStrId` and `CClass` lines expand to.** The rule does not follow these expansions.

The fix is to name `CStrId`'s pool pieces and `CRntVector`/`IAllocator`. Widening the rule to cover member types would move most of the 4,164 functions to `reflection-open`. Neither is done here.

### Headline

Before: **22.68%** (12,708 functions). The 2026-11-29 pass was stale, since 4 commits had touched the generators. After: **22.68%**. `reflection-declared` is "read and failed (2026-11-30), not counted".

Gates: `python -m unittest discover -s tools/tests -t .` (1,592 tests, OK) and `python tools/policy_check.py` (0 problems). No source changes.

**Duet briefs for 2026-11-30: E, F, G, H; retire A2 and C (#739, 2026-11-30).**

Briefs for the Duet credit to be spent by 08:00 US Eastern on 2026-11-30, each with its cap and that deadline:

- `E_name_batch_prefix_gate.md`, $60 (unchanged; not yet run)
- `F_type_name_conflicts.md`, $60: the 153 same-text and 148 different-text duplicate type names `struct_check` reports
- `G_one_declaration_per_symbol.md`, $50: functions declared in more than one file
- `H_unprefixed_name_read.md`, $30: a full blind read of the ~520 inferred names without a class prefix

Retires A2 (taken over by a local worker after its PRs failed the byte check) and C (landed as #716, #732, #736). No code, data or generated file changes.

**Third first-draft run: six matches, twenty-four drafts, and what effort, cap and K cost (#737, 2026-11-30).**

The third run of the first-draft pool (`tools/match_batch.py`, after PR 736): the 158 ready, never-attempted functions of 256 to 511 bytes left after the first two runs, in four batches, and a pilot of 20 ready functions of 512 to 1,023 bytes. Six functions match here, twenty-four drafts are filed, and twenty-five more matched texts are held outside the tree (listed below with why).

**Matched (6, U to O, 2,244 bytes).**

- `fn_71005d1ff0` (CInfesterBallAIComponent): the candidate passed a getter's address to its cast helper; written with the helper calling the getter, which gives the same code.
- `fn_710069f92c` (CScourgeAIComponent): the candidate read the actor's member at +0x210 by indexing past `field_0x208`; `UnkActor` now names that member (`include/game/UnkActor.h`, the padding there becomes `void* field_0x210`, same layout) and the text reads it.
- as generated: `fn_71006b2318` (a vector's reserve, CShakernautAIComponent), `fn_710020974c` (a fade step, unit 286), `fn_71002b2c80` (a nav-mesh cost, unit 371), `fn_7100f12b18` (a list's release, unit 2594).

Each was built again with `trymatch.py` and read.

**Drafts (24, tags `fd-r3a` to `fd-r3d` and `fd-p5a`).** Only drafts at 75% or closer are filed: 15 at 90% or better, 9 between 75% and 90%; 17 differ in registers or order only. They passed the tool's reading screen; they were not each read by a person, unlike the matches. 64 graded drafts under 75% were not filed.

**Matched and held (25, texts kept outside the tree).**

- *They use the string-pool types* (`CStrId`, `UnkStringData`, `UnkPooledStrId`, the file-path ids), which another branch is renaming tree-wide this week (16): `fn_71000e9730`, `fn_71002ecaec`, `fn_710086f870`, `fn_710086fb24`, `fn_71001b1b90`, `fn_71005fd134`, `fn_710061bf24`, `fn_71007754b8`, `fn_7100ca08b8`, `fn_71011ac570`, `fn_710114dd70`, `fn_7100e1cd34`, `fn_7100e9c258`, `fn_7101041d34`, `fn_7100acf988`, and the pilot's `fn_7100df60c0`.
- *They declare a callee that another source already declares*, so `decl_check.py` counts a new copy until the declaration moves to a header (7): `fn_71000038f8`, `fn_710046eefc`, `fn_7100498694` (two boss components' constructors), `fn_71005d11fc`, `fn_7100124170`, `fn_71009e801c` (which also wants a member at +0x68 in `UnkSamusSettings`), `fn_7100dddaa0`. Three of them also differ from the other copy's signature.
- *A form the reading refused* (2): `fn_7100086fa0` reaches an embedded set through the address of a `u64` member; `fn_7100fc7268` has descriptive member names and forms a vtable address by a byte offset.

Seven more functions match only in a candidate the screen refused (a second view of a struct a header defines: `fn_71007c1d50`, `fn_7100979514`, `fn_7100b00b74`, `fn_71011a97ec`; a caller's by-value result type defined again: `fn_7100212794`, `fn_71002128f4`; an untyped store: `fn_7100e56058`). Their texts stay in the run's results.

**Numbers.**

| | pilot | run 2 | run 3 (256 to 511) | pilot, 512 to 1,023 |
|---|---|---|---|---|
| requests | 30 | 81 | 158 | 20 |
| cut off by the output cap | 1 | 13 (16%) | 16 (10%; all at effort high: 16 of 80) | 0 |
| dollars lost to cut-offs | | about 10 | 16.34 | 0 |
| cached share of input | 35% | 34% | 26% (by batch: 34%, 31%, 20%, 18%) | 55% |
| functions matched by the tool | 5 (17%) | 18 (22%) | 30 (19%) | 1 (5%) |
| landed after reading | 7 | 15 | 6, and 24 held | 0, and 1 held |
| dollars | 9.95 | 37.11 | 65.24 | 5.77 |
| dollars per request | 0.33 | 0.46 | 0.41 | 0.29 |
| dollars per function the tool matched | 1.99 | 2.06 | 2.17 | 5.77 |
| dollars per landed match | 1.42 | 2.47 | 10.87 (2.17 once the held ones land) | none landed |

Run 3 by batch:

| batch | requests | effort, K, cap | cut off | dollars | per request | tool matches | refused by the screen |
|---|---|---|---|---|---|---|---|
| `fd-r3a` | 20 | high, 4, 64,000 flat | 3 (15%), $4.16 lost | 14.74 | 0.74 | 3 (15%) | 41% |
| `fd-r3b` | 60 | high, 3, sized 37,910 to 64,000 | 13 (22%), $12.18 lost | 35.31 | 0.59 | 11 (18%) | 21% |
| `fd-r3c` | 40 | medium, 3, 32,000 | 0 | 7.51 | 0.19 | 6 (15%) | 33% |
| `fd-r3d` | 38 | medium, 3, 32,000 | 0 | 7.68 | 0.20 | 10 (26%) | 33% |

**What the batches showed.**

- *The cap does not cure cut-offs; the effort does.* A flat 64,000-token cap cut off 15% of requests against run 2's 16%, and each cut-off cost $1.39 instead of about $0.77: at effort high the thinking grows into whatever room it has. K=3 with the sized cap cut off 22%. At effort medium no request of 98 was cut off, a request cost a third (median output about 7,100 tokens against 22,000 to 29,000), and the match rate was not lower: 16 of 78 (21%) against 14 of 80 (18%). Per function the tool matched: $0.95 at medium, $3.58 at high.
- *The forms.* No candidate called a virtual function through an indexed table or defined a union, and four added an attribute (these forms were 53 of run 2's 95 refusals). What the screen still refuses is mostly a second view of a struct a header defines (79 of 136 refusals), then a type name the tree already has (13), an untyped store (11) and offset arithmetic (10).
- *Caching.* Cut on unit boundaries, the first batch had every request sharing its unit's block and got 34% of its input from the cache where 65% was possible by characters: a batch's requests start together, so several write the same prefix before any can read it. The band's later batches were units of one function (18% to 20%, the rules alone). The pilot's twenty, 19 of them sharing a unit, got 55%.
- *Declarations.* None of the 30 matched definitions disagreed with a declaration its callers already had (10 of 18 in run 2); one, `fn_71000038f8`, disagrees with a header. What blocks landing now is the callee side: a callee that only another source declares is declared again in the new file, which is one more copy for `decl_check.py`.
- *The named-reference test* graded no candidate "wrong reference" in these batches.
- *512 to 1,023 bytes:* one function of twenty matched (5%), two more drafts are within eight instructions, registers or order only.

**Also here:** the request's wording for a caller's by-value type (define a type of its own under its own name, never the caller's name; four candidates of the first batch reused the name and were refused).

**Declare the members of timeline::CTrack and CEvent (reflection-open, item 2) (#734, 2026-11-29).**

`base::global::timeline::CTrack` and `CEvent` are the roots of more than 400 track classes and of every timeline event class, and each declared its data as one pad (`pad_0x8[0x10]`, `pad_0x8[0x4]`). The pad is the only placeholder in reach of 2,807 `reflection-open` functions, and with the string-id types of #733 the only one left for 1,200 more.

Before: two pads. After: four typed members, declared through `data/class_members.csv`; `include/reflected/` is regenerated, not edited. `tools/gen_classes.py` learns one spelling, `const base::reflection::CClass*` (a test covers it). No pad is left in either class.

| Member | Evidence |
|---|---|
| `CTrack::cls` (0x8, `const base::reflection::CClass*`) | The root's constructor `fn_710006afb8` stores its second argument at 0x8, zeroes 0x10 and sets the vtable; the track classes' default constructors pass it the class object from their class getter (the matched views in `src/game/CCharClassFireActionTrack/fn_7100cf7214.cpp`, whose `fn_7100cf7214` itself is `CCharClassFireActionTrack::refl_CopyConstruct` and copies the word with the rest of the root). The matched search `fn_710006bb80` (`src/game/nn/time/time_Timeline_ovb0044.cpp`) compares the word at 0x8 with the class it is asked for; its callers pass a class getter's result (`fn_710106b2bc` in `src/game/CCutscene.cpp`). `CSamusModelUpdaterComponent_GetModelOffset` does not call it: it hands the class to `fn_710117b08c` in an `UnkTrackQuery` and reads the record that comes back. |
| `CTrack::start` (0x10, `f32`), `CTrack::end` (0x14, `f32`) | `fn_710006bb80` returns the first track of the class with `start <= time` and `time < end` (the end included only at the timeline's last frame). `CSamusModelUpdaterComponent_GetModelOffset` (`fn_710093ab9c`, matched) computes how much of the track is left as `1 - (t - start) / (end - start)`. The reader `fn_710006afd4` (not matched; read in Ghidra) fills both from two 32-bit counts of tenths in the file. Two matched views already called them `start` and `end`. |
| `CEvent::props` (0x8, `u32`) | The matched dispatch `fn_7100068bec` (`src/base/UnkEventDispatch.cpp`) tests the word at 0x8 of each event of a timeline's lists: bits 0x100 and 0x200 exclude it from a pass, the low byte is matched against the dispatch's layer mask. The same unit registers the enum `EEventProps` and the flag set `TEventPropsFlags`, whose values (mercury-engine-data-structures 0.36.2, `dread_types.json`) are `Layer_0`..`Layer_7` = 0..7, `Discardable` = 8, `DiscardableOnSync` = 9: the bits the dispatch tests. The reader `fn_710006790c` (not matched) reads the four bytes straight from the file. That the objects the dispatch walks are `CEvent`s is not shown by a type anywhere; it rests on this layout argument alone: its set has the timed events at 0x0 with their count at 0x10 and a second list at 0x78, which are `fn_7100068f5c`'s (matched, `src/base/global/UnkTimelineEvents.cpp`) timed list and `lists[2]`. |

**The four names are inferred** (the reflection describes no member of either class, and MEDS calls the file's fields `unk`); each row's note says so. They are plain words, not the engine's Hungarian style, so that nobody takes them for the engine's. The types are what the code shows: `props` is declared `u32`, not `TEventPropsFlags`, because that type exists only inside the generated `src/reflection_types/flagset_types_00.cpp`; giving it a header is a generator change of its own.

**Name the string-id pool types and the two pools (reflection-open, item 1) (#733, 2026-11-29).**

`base::global::CStrId` is in reach of 3,231 of the 10,122 `reflection-open` functions (every `refl_GetClass` and descriptor constructor names it through the class macro), and its class block carried eight placeholders, not one: `UnkStrIdBase`, `UnkStringData`, `UnkStringPool`, `UnkHashedString`, `UnkStrIdInline`, `UnkEnsureStringPool`, `g_unk_7101d47108` and `g_unk_710162e2ed` (`CFilePathStrId`, in reach of 160, has the file-path pool's counterparts and an `asm` label on a constructor). `refl_families.py --census` prints only the first placeholder per function, so "425 functions behind `UnkStrIdBase`" understated the type's reach and overstated what naming it frees: only 26 functions have nothing else in reach.

Revised after the independent review (its seven points are answered under "Review").

**1. Types and helpers: a whole-token replacement, tree-wide, no other change.** By script, word-bounded, over `include/`, `src/` (not `src/lifted/`), `drafts/`, `tools/`, `docs/reference.md` and `docs/known_declaration_faults.md`:

| Was | Is | What it is, from matched code (`include/base/global/CStrId.h`, `src/base/global/`) |
|---|---|---|
| `UnkStrIdBase` | `StrIdBase` | what `CStrId` and the function-name id type share: the pointer to the pooled entry and the constructor `CStrId_Construct` |
| `UnkFilePathStrIdBase` (`base::global`'s) | `FilePathStrIdBase` | the same for `CFilePathStrId` |
| `UnkStringData` | `StringPoolEntry` | one entry of the pool: a reference count at 0x8 (copies and destructors count it), the `CRntString` at 0x10, a read count at 0x44 |
| `UnkStringPool` | `StringPool` | what `StringPool_Find` / `StringPool_Insert` / `StringPool_Release` (names of `data/names.csv`) take; its empty entry is at 0x10 |
| `UnkStrIdInline` | `StrIdInline` | the tag that selects the constructor's always-inline definition (a device of this tree; its comment says so) |
| `UnkEnsureStringPool`, `UnkEnsureFilePathPool` | `EnsureStringPool`, `EnsureFilePathPool` | create the pool when there is none yet |

**2. The three globals: the same kind of replacement, about 1,510 files** (review point 5, option a):

| Was | Is |
|---|---|
| `g_unk_7101d47108` | `g_string_pool` |
| `g_unk_7101d47200` | `g_file_path_pool` |
| `g_unk_710162e2ed` | `g_empty_text` |

Their one declaration each, in `CStrId.h`, binds the name to the original's object with an asm label (`extern base::global::StringPool* g_string_pool asm("g_unk_7101d47108");`), the form the tree already has for `TypeObject<T>::object`. The object files' symbols are therefore unchanged and `check.py` resolves them as before; only the mangled names of templates that take a pool as an argument change (they carry the C++ name), which costs nothing: 0 regressions, no `RELOC`. The `inline constexpr` aliases of the first version are gone. Not replaced: `src/lifted/`, `src/reflection_statics/` and `tools/gen_lift.py` (the `lift_guard` namespace's own declarations by address), `tools/tests/` (sample strings), `data/`, the journal. `tools/gen_clones.py` built the pools' names from their addresses in four places; it now writes the declared names (`pool_name`, with a test).

One thing to know about the split: `refl_families.py` counts an `asm(...)` label as a placeholder, but the labels are on the three declarations, which a function reaches only when its own text names a pool. A function that reaches `CStrId` through the class macro sees the class block, where the pools now have names. The address of each pool is written in exactly one place in the tree.

**All names are inferred, not sourced** (no RTTI, no reflection, no string, nothing in mercury-engine-data-structures 0.36.2), plain in style, and each header now says so in a block comment at its top; none takes the engine's `C` prefix or its `g_p`/`g_sz` style.

Purity of both replacements, as #695: the reverse replacement over the same files gave back the tree before it exactly (`git diff --quiet`), each time before any hand edit.

**3. By hand** (bytes unchanged): the three declarations and the comments in `CStrId.h` / `CFilePathStrId.h`; `Hash()` reads `data->hash` directly (the cast to `UnkHashedString`, an alias of the same type, did nothing); `CFilePathStrId`'s constructor names its address in the comment only (Clang 9 ignores an asm label on a constructor; `tools/dread/asm_labels.py` reads the comment); `include/base/global/UnkStringPool.h` is `StringPool.h` (24 includes named it by the type).

**Equivalence verdicts.** 14 rows of `data/equivalence.csv` went stale, because a verdict's digest covers the mangled names of what the function calls; the code did not change. Judged again with `equiv_test.py --write`: 10 `pass` and 4 `behaves` (with `--any-kind`), the same verdicts. For the 4 `behaves` rows the note's kind changed with the verdict unchanged: `0x71002d57ac`, `0x7100b41e84` and `0x7100fa6954` from "operations" to "control", `0x7100ffb1a4` from "operations" to "calls". The run also judged `fn_7100017948` of `src/base/UnkAssetRecordMap.cpp`, which had no row: one new `pass` row. A fifteenth row, `0x71005c4494` (`pass`, landed on `main` with #735 after the first version), was judged again for the same reason: `pass`.

**First-draft pool: forms not to copy, the function's own declarations, named references in the match test (#736, 2026-11-29).**

Six changes to the first-draft pool of `tools/match_batch.py`, from what its second run showed (PR 735, "Open"), before the third run of the 256 to 511 byte band. Each has a unit test in `tools/tests/test_first_draft.py`.

**The request**

- **Every request says which forms of the sources shown a new text may not copy** (`NO_COPY`, in the function's own part of the request, directly before its listing): a virtual call through an indexed pointer table, a union the text defines, attributes, `volatile`, barriers, offset casts and byte pointers, a callee called through a cast of its address, a second or copied struct of an object a header describes. In the second run the two-form version of this sat at the end of the rules and reached only the last five requests; 35% of that run's candidates were refused for forms the unit's own sources have. Checked on the twenty requests built for the next batch: all twenty carry it.
- **The function's own declarations are shown and fix its types** (`own_declarations`): what a header and the files of its callers already declare it as, one row per different signature (parameter names and spacing aside), headers first. The request says the return and parameter types are fixed by them and a conversion belongs inside the body; a caller's declaration comes with the types of its file that it names, to be forward-declared and not defined again. Where the declarations disagree, all are shown and the request says so. Ten of the second run's eighteen matches had types of their own and were reconciled by hand. Eight of the next batch's twenty functions have such a declaration.
- **A union is refused only when the candidate invents it** (`fd.invented_unions`): a definition, named or anonymous, is refused as before; the name of a union type a header shown defines is not. The rules say both.

**Harvest**

- **A byte match that names another address than the tree is "wrong reference", not a match** (`named_references`, `tree_names`, `stray_names`): for each reference of a matching candidate to a name `check.py` cannot resolve (a vtable by class name, a named constructor), the address the original has there is compared with where the tree's matching functions' references to that name point, which is `tools/name_check.py`'s test, run before the candidate is written. Addresses with the same code count as one, as there. It reads the objects `check.py` built and says so when there are none. The second run's `fn_7100a3ba90` (the other callback-set class's vtable) is the case. `tools/ref_check.py`'s test compares the references of functions that do not match, so it has nothing to add to a match test and is not wired in.

**Batches**

- **`fetch` prints the dollars lost to cut-offs** (the usage of every request that stopped at `max_tokens`, at the batch rates) and writes them and the batch's dollars to `fetch.json`.
- **`build --whole-units`** cuts a batch on unit boundaries, the units with the most functions first, each whole; a unit that would pass `--limit` waits for a later batch while a smaller one still fits. `build` prints how many requests share their unit's block with another request of the batch. The next batch of twenty: every request shares its unit's block (six units, the largest four), and a cache could serve 65% of the input by characters, against 34% served in the second run.

`docs/commands.md` regenerated.

**Second first-draft run: fifteen matches and twenty-three drafts from 81 functions of 256 to 511 bytes (#735, 2026-11-29).**

The second run of the first-draft pool (`tools/match_batch.py`, after PR 732): 81 ready, never-attempted functions of 256 to 511 bytes that were not in the pilot, K=4, default model, effort high, in four batches (`fd-r2a` to `fd-r2d`: 44, 20, 12 and 5 requests). The run was planned at about 100 functions; the budget of $40 ended it at 81, because these functions cost $0.46 each where the pilot's thirty smallest cost $0.33 (see "Numbers"). Fifteen functions match and twenty-three first drafts are filed.

**Matched (15, U to O, 4,784 bytes).** From the batches' candidates, after reading:

- as generated: `fn_71006a20a0`, `fn_71006a22b0` (list pushes of a counted weak reference), `fn_7100b03c88` (an animation player's step), `fn_710006d9bc`, `fn_710006f044` (the input map's erase and an axis read), `fn_7100324470`, `fn_71003245a4` (a tunable value by gun class), `fn_7100812c1c` (appended to the unit's existing file, on that file's own types), `fn_7100e15bb0`, `fn_7100f04cfc`, `fn_71005fe518`, `fn_710090d1bc`;
- `fn_71003aa7c4`: the candidate defined a file-level `static bool g_unk_…`; the flag is a function-local static, which gives the same code and claims no address;
- `fn_710066cb5c`: kept with a comment that its plain members are read before they are stored because the original copies them as two blocks whose types are still to find (a struct per block, assigned whole, is 97.8% and not the same code);
- `fn_7100a3ba90`: the candidate copy-constructed an `UnkCallbackSetElem`, which compiles to the same bytes and names the other callback-set class's vtable. `name_check.py` caught it after `check.py` passed. It is written like its twin `fn_710090d1bc`, on the array's own element type, and names the right vtable.

Six of them take the parameter types their callers already declare and convert to their own type inside; `fn_710006d9bc`'s caller declared it `void` and now declares the entry it returns; `fn_71005fe518`'s caller names the definition's type instead, because the conversion inside the definition changed its code. Three callees two sources declared are now declared once, in `include/game/CStandaloneFXComponent.h` and `include/game/logic/collision/CPolygonCollectionShape.h`.

**Matched and held (3, not in this PR):** `fn_7100226d9c` reaches an embedded object through the address of a byte member; `fn_7100b73624` views the state `fn_71011cde14` returns, which `UnkGuiObjectState` already describes, through a struct of its own; `fn_71011a1d00` needs two members in `UnkGameManagerSub_0x608` and a caller that passes it. Each wants a header change first.

**Drafts (23, tag `fd-run2`).** 4 at 90% or better (98.6, 93.8, 93.2, 90.9), 7 between 75% and 90%, 7 between 45% and 75%, 5 below. Ten graded drafts were not filed after reading: a callee called through a cast of its address to another signature, a vtable typed as a table of function pointers and indexed, a byte pointer plus a constant, a second view of `CClass` through an expression, four that call the wrong functions or sit under 12%, and two unread ones under 12%. The first three forms are refused by the screen since PR 732's last commits.

**What the non-matches miss.** As in the pilot: a helper written out where the original inlined one, or the reverse (list erase and push, a vector's grow); the order in which members of a record are copied; a variant's two storage forms. New at this size: loops over a container whose end is reloaded, and constructors whose member order differs from the store order.

**Numbers (the pilot's beside them).**

| | pilot | this run |
|---|---|---|
| requests | 30 | 81 |
| cut off by the output cap | 1 (3%) | 13 (16%) |
| input from the cache | 35% | 34% (46% in the batch with most shared units, 19% in the two small ones) |
| output tokens per request, median | 13,217 | 16,903 |
| candidates | 116 | 272 |
| compiled / did not build / refused | 75 / 8 / 33 | 177 / 0 / 95 |
| functions matched by the tool | 5 (17%) | 18 (22%) |
| landed after reading | 5, and 2 by hand | 15 |
| drafts graded / filed | 17 / 12 | 30 and 3 regraded / 23 |
| dollars | 9.95 | 37.11 |
| dollars per request | 0.33 | 0.46 |
| dollars per function the tool matched | 1.99 | 2.06 |
| dollars per landed match | 1.42 | 2.47 |

What changed between the two: no candidate failed to build (the declarations are now there), and the match rate rose from 17% to 22% on larger functions (the pilot took the thirty smallest, 256 to 268 bytes; this run 268 to 496). The screen refused more (35% of candidates against 28%): the request now shows the unit's own sources, and candidates copied forms those sources have, a virtual call through an indexed table above all (20 candidates), and unions and attributes (33). Thirteen requests thought to their cap and returned nothing, about $10 of the $37; the cap that grows with a function's references did not predict them.

**Found on the way, fixed in PR 732:** a hidden-visibility `extern` declaration is no longer refused as an attribute (four functions had lost every candidate; three were regraded, two filed here as drafts); three more screen forms; the rules name the two forms a text may not copy from the sources shown.

**Open:** harvest's "match" does not check the vtable a constructed type names (`name_check.py` does, after `check.py`); a definition whose callers already declare it is written with types of its own, which `decl_check.py` refuses until reconciled by hand (ten of the eighteen matches); a two-member `union` is refused like the single-member steering form (three functions lost every candidate to a variant's storage).

**First-draft requests: a sibling's own types, invokers, the most readable match, and the screen's gaps (#732, 2026-11-29).**

The request, selection and screen changes the first-draft pilot (PR 731) recommended for `tools/match_batch.py`, before the next run of the 256 to 511 byte band. Each has a unit test (`tools/tests/test_first_draft.py`, `test_match_batch.py`).

**The request**

- **A matched function of the unit comes with what its file gives it.** A short file (up to 3,500 characters) is shown whole; of a longer one, the types, helpers and declarations the function uses, and those they use, come before it (at most 7,000 characters, else the function alone as before). The pilot's examples read `self->Reserve(n)` with no struct, and the model invented the object the unit already describes. The request says these are local to their file: a text that works on the same object defines its own type with the same members.
- **A reflected function's invoker is recognised from its listing** (the result pointer kept from x8 near the start, the empty value's two-word constant) and gets `include/base/reflection/UnkReflValue.h` whole, a paragraph on `refl_ArgValue` and `refl_EmptyValue`, and one matched invoker as an example. Five of the pilot's thirty functions had this shape and four of its seven matches came from it, two only after a hand rewrite onto that type.
- **The output cap grows with what the function refers to**: 1,500 tokens of thinking room for each callee, global and import beyond four (the pilot's one cut-off and its four longest answers were constructors and callers with many references). The bounds stay 32,000 to 64,000.
- **The cache entries of a first-draft batch take the 1-hour lifetime** (`--ttl`, default `1h`; `5m` is still there). The estimate and the cap check price a 1-hour write at its own rate (2x input), `fetch` prints how many write tokens were billed at it and records them in `fetch.json`; the ledger's dollars already came from the per-lifetime breakdown in each result's usage.

**Harvest**

- **Among candidates of one grade the most readable is kept**, not the first: fewest pointer casts, fewest types of its own, then the shortest text. The pilot kept a virtual call through an indexed table over the same function's candidate with real virtual declarations.

**The reading screen** (all pools)

- A second view through a template argument (`CRntVector<View>*` of a `CRntVector<Real>*`).
- A second view through the address of a member of a struct the headers define whole.
- A second view hidden by a parameter of the same name in another function of the text: every declaration of the name counts.
- A struct with the member types, in order, of a struct a header shown defines (four members or more): the existing type is the one to use. Types seen only in a matched function's own file are not counted, since a copy of those is what the request asks for.
- A virtual call through an entry of a pointer table (`reinterpret_cast<void (*)(T*)>(vtable[0x168 / 8])(self)` and the C-style form).
- The value of a member of a whole struct may now be viewed (the type of the member is not resolved; the old screen refused it by the type of the object, which cost one pilot function all four candidates).

Run against the pilot's 116 candidates, the new screen refuses the three drafts the reading rejected and the seven texts with table calls, and passes the four the old one refused for a member's value.

**Runs**

- A first-draft run may be named `fd-<something>` as well as `match-<something>`; the stop rule and the asked-before list find runs by their kind, not their name.
- The cap is the pool's own (clean 80, near 80, first-draft 150 dollars; `--cap` overrides): what another pool's runs spent no longer counts against it. The shared ledger's `--budget` is unchanged.

`docs/commands.md` regenerated.

**Read the reflection family as sub-families; reflection-declared (131 functions, bases counted) passes its read (#729, 2026-11-29).**

The owner's decision of 2026-11-29, "Split the reflection family for the read.": `src/reflection/` is read as sub-families defined by a rule on the generated text, each pass or fail on its own. **This changes how the headline is counted, so it is for the coordinator to merge; I have not.**

Revised after review: a base class's layout is in reach, the read was redone on the new membership, and `origin/main` (with #728) is merged in. All figures below are on the merged tree.

### The rule (`tools/refl_families.py`, new; its docstring is the rule)

Every function of a `src/reflection/` object is put in exactly one sub-family, by the first of these that applies. The unit is the function, not the file or the class: a file holds several classes of different shapes, and one class's `refl_AddFields` can register functions by address while its `refl_Equals` is one plain line. A function's own text is its definition; for the two functions the class macro makes (`refl_GetClass`, the descriptor constructor) it is the macro's line and the class's `refl_Description`.

| Sub-family | Rule | Functions | Bytes | Share of the family |
|---|---|---|---|---|
| `reflection-other` | its name is not `T::refl_<Role>` or `CClass::CClass<T::refl_Description>` for a `T` a class macro of the file names (type getters, pointer and collection type descriptors, names by address) | 3,870 | 1,192,472 | 26.13% |
| `reflection-undeclared` | `T`'s macro is not `DREAD_REFLECTED_DECLARED_CLASS` / `..._DECLARED_ROOT_CLASS` | 11,888 | 1,979,464 | 43.37% |
| `reflection-functions` | class declared; the text registers a reflected function or property | 79 | 187,412 | 4.11% |
| `reflection-open` | class declared; a placeholder in reach of the text | 10,122 | 1,202,924 | 26.36% |
| `reflection-declared` | the rest | 131 | 1,624 | 0.04% |
| all | | 26,090 | 4,563,896 | 100% |

(All functions with a source in check.py's cache; `progress.py --quality` counts the matching ones: 131 / 10,122 / 79 / 11,878 / 2,930.)

"In reach" is what a strict reader would open: the text itself; the declarations of the names in it, in the source and the headers it includes (a type's whole block; the statement declaring a function, member or variable; a macro's definition counts as the text); the blocks of the types those statements name (a member's type, a called function's return and parameter types); and, for every type block reached, the blocks of its base classes, all the way up, because a class's inherited members are its members. A name `DREAD_REFLECTED_FIELD_OF` gives as a string is looked up in `ReflectedTypes.h` as the source does. Placeholder: `fn_<addr>`, `Unk...`, `field_`/`unk_`/`g_unk_`/`vf_` names, any name carrying an offset (`pad_0x40`, `attrs_0x70`), an `asm(...)` label, an offset cast. Lookups are by name only, so the rule errs towards `reflection-open`.

### `data/family_reads.csv` and `tools/progress.py`

- A row whose `family` is a sub-family is a read of the functions the rule puts there (its scope glob does not widen it). The headline counts a sub-family only while its latest read is a pass and no later commit touched `tools/gen_reflection.py`, `tools/gen_classes.py` or `tools/refl_families.py` (the rule is part of the release).
- Rows about the whole of a split directory, by family name or by scope, stay as history and count for nothing, pass or fail.
- `--quality` prints each sub-family with its matching functions, bytes, share of code and read state.
- `tools/tests/test_progress_names.py`: `Report.test_rows` used a made-up `src/reflection/` tree with a whole-directory read that had to count; that is what the decision ends, so the test's made-up directory is now `src/tables/`, assertions unchanged. New: `tools/tests/test_refl_families.py` (11 tests on made-up text: each sub-family, the reach rule step by step including a pad two bases up, the declarations parser, and the counting).

### The placeholder census

Of the 10,253 functions (1,204,548 bytes) of a declared class that register nothing:

| A placeholder | Functions | Bytes |
|---|---|---|
| in their own text | 8 (0.08%) | 11,280 (0.94%) |
| or in a declaration the text names, bases included | 10,118 (98.68%) | 1,202,572 (99.84%) |
| or in a type such a declaration names, bases included (the rule) | 10,122 (98.72%) | 1,202,924 (99.87%) |

So nearly all of them are `reflection-open`. By the first placeholder found: `UnkStrIdBase` through `CStrId` (425 functions, 168 KB; every `refl_GetClass` and descriptor constructor reaches it through the class macro), `pad_0x8` of `CTrack` (552, 167 KB) and `CEvent` (176, 54 KB), `pad_0x10` of `CBehavior` under `CBaseAction` (532, 50 KB), `pad_0x30` of `CCharClassComponent` and `CComponent` (171, 48 KB), `pad_0x58` of `CCharClassAIComponent` (81, 20 KB). The first one found is not the only one: a function behind a pad is usually behind `CStrId` too.

What is left in `reflection-declared`: the `refl_Equals`, `refl_Hash`, `refl_TypeOf`, `refl_Destroy` and empty `refl_AddAttributes` / `refl_AddFields` of 25 classes whose own header and whole base chain have no undescribed member (20 root classes such as `COffset`, `CStimulusDef`, `base::file::IDevice`, and 5 derived ones such as the `animtree::C*NodeDef` classes under `CAnimTreeElementDef`). It is tiny because the bytes of a reflected class are in its registrations and descriptor constructor, and those are not honestly clean while `CStrId` has an `Unk` base and the hub bases have pads.

What the review change moved: the first membership had 4,445 functions (53,784 bytes); 131 remain and the rest are `reflection-open`. The same commit stopped a member defined out of its class from being taken for a declaration, which had let one class of a file reach its neighbours.

### The read

One fresh read-only subagent (not the first read's), given only the readable test, the instruction to be strict and to count placeholders in the types and declarations a function's text uses directly, the explicit line that inherited members count (a placeholder member in any base class fails the function), the seed and the 20 functions (`tools/refl_families.py --sample reflection-declared --seed 2026112902`, over the 131). **20 of 20 passed**, with no caveat: 6 `refl_Destroy`, 5 `refl_TypeOf`, 4 `refl_Equals`, 3 `refl_Hash`, 1 empty `refl_AddAttributes`, 1 empty `refl_AddFields`, of 17 classes (12 roots, 5 derived from a clean base); it read each class's header and base chain. It noted placeholders in the same files outside the sample (pointer-type blocks, a CTunable block's `asm` labels, bare-offset fields of namespace-form classes); those functions are in the other sub-families.

The row is `reflection-declared`, generator commit `dd76befa325c`.

Superseded: an earlier read on this branch (seed 20261129, 20 of 20 over the 4,445 functions of the first membership) passed with the reader's caveat that it had not counted base-class layout, and that two `refl_TypeOf` would fail on `pad_0x8` of `CTrack` / `CEvent` if it had. That membership no longer exists, so its row is not in the file.

### Headline, `python tools/progress.py --quality`

Before (origin/main's `progress.py` on the merged tree):

> **Matching and clean in form** (the headline): **22.65%** (12,686 functions): byte-matching, hand-written, no steering form 22.65% plus generated, read and passed (`data/family_reads.csv`) 0.00%.

After (this branch):

> **Matching and clean in form** (the headline): **22.66%** (12,817 functions): byte-matching, hand-written, no steering form 22.65% plus generated, read and passed (`data/family_reads.csv`) 0.01%.

So the split adds 131 functions and 1,624 bytes today. What it buys is the mechanism and the list: naming `CStrId`'s base and describing the pads of `CTrack`, `CEvent`, `CBehavior` and the component bases is what moves `reflection-open` (1.20 MB, 6.41% of all code) towards a read.

### Also

- `docs/reference.md`, "Decisions made": the decision, the owner's words, what it changes. `CLAUDE.md`: the one sentence on the sampled read.
- `docs/commands.md` regenerated for the new tool.
- The pass goes stale by design when `gen_reflection.py`, `gen_classes.py` or the rule changes, but not when only the data behind the class headers changes; membership then grows under the same read. `--quality` takes about 30 s longer.
- Gates run locally on the merged tree: unit tests (1,555), `gen_commands --check`, `policy_check`, `rename.py --check`, `decl_check --strict --base origin/main`; `check.py` passes (this branch changes no `src/`).

**First-draft pilot: seven matches, twelve drafts, and the request-builder fixes it found (#731, 2026-11-29).**

The first real run of the first-draft pool of `tools/match_batch.py` (PR 716): 30 ready, never-attempted functions of 256 to 511 bytes, without inline local statics, through the batch API with the original's listing, on a machine with the dump. Seven functions match, twelve first drafts are filed, and the defects the run found in the tool are fixed, each with a test.

**Matched (7, all 264 bytes, U to O).** Five came from the batch's candidates: `fn_7100095ff4` (resize of a vector of reflected values), `fn_71004166b8` and `fn_7100a4b41c` (reflected setters of a string id), `fn_7100513174` (a chase action's test), `fn_710115fd10` (a life component reading two inventory items). Three of the five were revised by hand before landing, and still match: the two setters invented a struct with the layout of `base::reflection::UnkReflValue` and now use that type with `refl_ArgValue` and `refl_EmptyValue`; `fn_710115fd10`'s first matching candidate called two virtual functions through a `void**` table indexed by offset, and the function's other matching candidate, with real virtual declarations, is the one kept. `fn_7100a4b41c` was appended to the unit's static-initialiser file by the tool; it is in a file of its own instead. Two more, `fn_7100416804` and `fn_710084dbc4`, were graded as distant drafts (their candidates wrote the argument unpacking as a chain) and match when written by hand in the shape of the matched setter.

**Drafts (12 filed under `drafts/`, tag `match-fd-pilot1`).** By kind: 2 registers or order (95.4% and 90.8%), 7 operations or control flow between 48% and 62%, 1 registers at 78%, 2 control flow under 10%. Three graded drafts were not filed after reading: one viewed an existing struct a second time through a template argument (the screen refused the function's other three candidates for the same thing), one viewed members of existing classes through casts the screen does not see (a parameter of the same name in a helper hid it), one viewed its own struct a second time to reach a member it had left in padding.

**What the non-matches miss, in words.** The control flow of an inlined helper the original wrote once and the candidate wrote out (or the reverse); the order two values are first read in; a struct copied member by member where the original copies it whole; constructors whose member order differs from the store order. Nothing in the kept drafts calls the wrong function or names the wrong global.

**Tool defects found and fixed** (`tools/match_batch.py`, `tools/dread/first_draft.py`, `tools/batch/lean/context.py`; tests in `tools/tests/test_first_draft.py` and `test_batch_lean.py`):

- Callee declarations. Only `fn_`/`g_unk_` names were looked up in headers, so 16 of the pilot's 64 callees came without a declaration: class getters that `UnkClassGetters.h` declares by placeholder while the function list has their real name, and named free functions. A callee is now given by the identifier a source writes, with the listing's name beside it, and found by the header that declares it.
- Callees and globals no header declares (17 of 64 callees, 11 of 31 globals) are shown as the source that defines or declares them writes them.
- The headers of the types those declarations name are added after the callees' headers, trimmed to the type.
- Headers are fitted shortest first, and a header left out for room is still included by the new file. Before, one long trimmed header pushed out the getters' header and all eight candidates of two functions failed to compile on a name the request itself had given them.
- A getter declared by placeholder no longer makes its class name wanted (that kept every declaration of a trimmed header that mentions the class).
- A function whose address the original takes is named and declared like a global; before, every candidate that used it was refused for a name nothing shown declares.
- An untyped store the original itself makes (it imports `memset` or `memcpy`) is not counted as one the candidate adds.
- The request named the unit's file as the new file; harvest writes `fn_<address>.cpp` in the unit's folder, and the request now says so.
- The lean kit's listing labelled an offset from a pointer loaded through the GOT as an offset from the page an earlier `adrp` put in the same register.
- A dry-run harvest closed its size band for the next submit.

**Checked and working as merged:** the ready filter (269 ready of 516 never attempted in the band, the survey's figure; no ready function has an unmatched callee by `ref_check`'s reading of the original, and one function it leaves out would pass that reading); the listing (all 30 are the function's own code, complete and bounded: instruction count, first and last address, and each instruction agree with an independent disassembly of `asmdiff.Original`'s bytes); unit siblings (74 shown, all status O, inside the unit, text identical to the current source); the virtual-slot sibling lookup (correct, but only one function of the band has a usable one); class layouts (verbatim `gen_fields.py`, absent for non-methods); the cached prefix (rules, then the unit's block, identical across a unit's requests); count_tokens, batch create, retrieve and results; harvest's compile of each candidate in a directory of its own; its grades (the five matches confirmed with `trymatch.py`; the seventeen drafts' rows equal `drafts.py grade`'s view).

**Open, reported and not fixed here:**

- When several candidates match, harvest keeps the first, not the most readable (it kept a virtual call through an indexed `void**` table over real virtual declarations).
- The screen does not see a second view through a template argument, a view of a member's address, or a view hidden by a same-named parameter of another function in the text; nor a struct that duplicates an existing one the request did not show.
- A method of a reflected class whose layout is one padding array cannot be written under the rules (all four candidates of `CEmmyValveComponent::refl_Construct` were refused for pointer arithmetic).
- Match runs must be named `match-…`; the run is `match-fd-pilot1`.
- The similarity figure is near 9% for texts that turned out one helper away from a match; `control flow` at a low percentage is not a measure of distance.

**Numbers.** 30 requests, model and K as the tool defaults (K=4): 29 answered with 4 candidates each, 1 cut off by its output cap (36,960 tokens). Input 319,947 tokens, 35% of it read from the cache (the build's estimate was 39%); output 453,158 tokens (median 13,217 per request, of which about 2,200 are the answer). $9.95, against a worst case of $24.01. 116 candidates: 75 compiled, 8 did not build, 33 refused by the screen. 5 of 30 functions matched from candidates ($1.99 each), 7 with the two written by hand.

**Move the UnkReflTypeOf users to ValueType (#730, 2026-11-29).**

Before: fifteen hand-written sources named a value type's descriptor as `UnkReflTypeOf<T>::Get()`, the compatibility map in `base/reflection/UnkReflTypeOf.h`.

After: they use `ValueType<T>()` from `base/reflection/ReflectedAttributes.h`, which returns `&PrimitiveType<T>::Get()` (or `PointerType<const char*>::Get()` for a string). Nothing outside the header names `UnkReflTypeOf` any more.

Brief A2, step 3 (part). The header stays for now. About 700 sources still call the twelve getters by address (`fn_7100005178()`, `fn_7100014768()`, `fn_710000d228()` and the rest), mostly through the include in `ReflectedAttributes.h`, and some pass them as template arguments (`refl_TypeOf<fn_7100014768>` in `include/game/UnkTUInit.h`). Moving those callers changes the callee name in every relocation, which makes the equivalence verdict of any judged function among them stale, and re-judging needs the game files. None of the fifteen files here defines a function with a verdict in `data/equivalence.csv`.

How: a mechanical rewrite of the call and its `using` line, then a syntax check of every changed file with clang and the repo gates.

**Split CFunction's field_0xb2 into returns_reference and returns_const (#728, 2026-11-29).**

`CFunction`'s `u16 field_0xb2` becomes two named byte flags, `bool returns_reference` (0xb2) and
`bool returns_const` (0xb3), and every registration sets them by name. No function changes status
(O 96131 -> 96131, 0 regressions).

### The evidence (names are inferred; the header says so)

- Four functions of the binary load these bytes. Two are virtuals of `CFunction` (slots 6 and 7 of the table
  at 0x7101a1b470, which `AddReflectedFunction`'s move constructor stores): slot 6 returns the byte at 0xb2,
  slot 7 returns "0xb2 set and 0xb3 clear". The third (0x710009a6e0) copies both; the fourth (0x7100e9e164,
  unmatched) reads 0xb2.
- 0xb2, the result is a reference: of the 1,117 registrations that set it, 1,116 have an invoker that ends by
  wrapping a pointer to the result in place (the result constructor at 0x71000a18d4 called with 1 as its last
  argument); every non-void registration that leaves it clear wraps a copy (0 there).
- 0xb3, the result is const: in matched `src/game/animtree/CAnimTreeDef/fn_71002db4a0.cpp` a dictionary's
  `TKeyElementIterator::value_type` registers its element getter with the first flag alone and its
  `TKeyElementConstIterator::value_type` registers it with both; across the binary 205 element getters each way.

### Source

- `include/base/reflection/ReflectedAttributes.h`: the two members with this evidence in a comment.
  `field_0x40` keeps its placeholder, now with what is known: matched
  `src/base/reflection/reflection_FunctionAttrs_ovb0102.cpp` passes it to the invoker as its first argument,
  every registration sets it null and every invoker ignores it.
- `include/base/reflection/ReflectedFields.h`: the third argument of `DREAD_REFLECTED_FUNCTION_DESCRIPTION` and
  `DREAD_REFLECTED_FUNCTION_OF` is a word instead of a literal: `ByValue` (was 0), `ByReference` (0x1),
  `ByConstValue` (0x100), `ByConstReference` (0x101), constants of a small `base::reflection::ResultPassing`
  whose two bools the macro assigns to the two members.
- Generated: 193 files of `src/reflection/` (2,868 registrations: 1,747 `ByValue`, 254 `ByReference`,
  4 `ByConstValue`, 863 `ByConstReference`). No other generated directory changes.
- Hand-written: 49 statements in 7 files; 48 in 6 files now set the two members (`fn->returns_reference = ...;
  fn->returns_const = ...;`); `src/base/reflection/fn_7100097550.cpp`'s own copy of the layout has the two
  members and asserts both offsets. Every function in the 8 files keeps its status
  (`trymatch.py` on each: all match).
- **No statement had to stay a 16-bit store.** The compiler merges the two byte stores into the original's one
  `strh` everywhere. One file needed a different change: `src/game/CActorLayer.cpp`'s local helper `AddGetter`
  stopped being inlined once it held two stores (0x71002584a0 no longer matched: calls 111 against 103). Its two
  uses are now `DREAD_REFLECTED_FUNCTION_OF(..., ByReference, ...)`, the form generated registrations use, and
  the helper is gone; the function matches again.

### Names (through `tools/rename.py`, inferred)

- 0x710009b688 -> `CFunction_ReturnsReference`
- 0x710009b690 -> `CFunction_ReturnsMutableReference`

Both are slots of `CFunction`'s own virtual table, so their argument is the `CFunction`. Their definitions are
still the lifted ones in `src/lifted/` (as for the other 23 named functions defined there).

### Tools

- `tools/refl_attrs.py`: `result_flags` (the stored 16-bit value as two bools, or None when a byte is neither 0
  nor 1), `result_statements` (the two statements) and `RESULT_WORDS`; both parsers emit the two statements and
  give a function up when the value is not two bools.
- `tools/gen_reflection.py`: `DESCRIPTION_RE` and `INIT_DESCRIPTION_RE` read the two statements and
  `functions_in_one_line` writes the word.
- Tests: `test_refl_attrs.ResultFlags` (4), and in `test_gen_reflection.FunctionsInOneLine` each pair of flags
  to its word, a non-bool flag left as statements, and the header declaring every word the generator writes.
- `.claude/skills/run-dread-decomp/smoke.py`: its broken copy flips `returns_reference`.

### Reusable

- An inline helper that sits at the inlining threshold stops being inlined when one store becomes two, even
  though the stores merge afterwards: write the registration in place (the macro) instead.

### Verified

`verify.py --version 2.1.0 --regen gen_class_getters,gen_classes,gen_reflection,gen_types,gen_statics,gen_clones`
twice: PASS, 0 regressions, second pass leaves the tree unchanged. After merging `origin/main` (no generator,
reflection header or generated source in the merge): `check.py --update`, `lost_matches.py`,
`decl_check.py --strict`, `struct_check.py`, `rename.py --check`, `gen_classes.py --check`,
`gen_commands.py --check`, `fakematch.py --unset --strict` and the tool tests all exit 0.

Not started: the invokers.

**Land seven held drafts: six matches and one verified equivalent (#723, 2026-11-29).**

Seven drafts that were proven but held out of `src/` on their declarations now land: six byte matches and one verified equivalent. Nothing was rewritten to match; the work was in the declarations.

**Matching (6 functions, 3,740 bytes)**

- `fn_710010df80` (476 B, unit 107): the box and the boxes' array get a layout header of their own, `include/game/UnkBoxVector_b0236.h`, with the growing read `BoxAt`. `UnkTU107_Boxes_ovb0236.cpp` and `fn_710010e15c.cpp` had two identical copies of the layout and the draft a third, different one; all three use the header now, and the draft reads a box the way `fn_710010e15c` does.
- `fn_71003b47bc` (508 B, CAutclastChargeAttack): `fn_71003b514c` is declared once, in `include/game/CAutclastChargeAttack.h`, instead of in the draft and in `CAutclastComputeAttackPositionAction_Start_ovb0088.cpp`.
- `fn_71007e9ee8` (872 B, CForcedMovementAreaComponent): `fn_71007ea32c` moves to `include/game/CForcedMovementAreaComponent.h` and `fn_7100eea7b0` to `include/game/UnkTU2577.h`; `CForcedMovementAreaComponent_Area_ovb0124.cpp` loses its copies.
- `fn_7100891690` (308 B, CShootActivatorComponent): `fn_71008e1174` is declared in `include/game/CItemLifeComponent.h` (its unit, with its definition's types); `CShootActivatorComponent_Sound_ovb0126.cpp` loses its copy.
- `fn_7100df34c8` (1,212 B, unit 2553): the ground probe `fn_7100977e50` is declared in `include/game/CCharacterMovement.h` and its five local copies are gone: `tools/hub_migrate.py` moved two, and the other three (`UnkTU1442_Steps_ovb0243.cpp`, `UnkTU2553_Relocate_ldf4610.cpp`, `UnkTU2702_Ground_ovb0146.cpp`) had a placeholder `struct CVector3D;` for its vector parameters, replaced by `base::math::CVector3D`. All five keep their statuses, and the definition's source includes the header.
- `fn_71011a5ac0` (264 B, unit 2737): its draft file was a copy of `UnkTU2737_Scheduler_ovb0253.cpp` with four more functions. The matching one is added to that source and the draft absorbed; the other three (`fn_71011a5798` registers only, `fn_71011a5bc8` and `fn_71011a5cdc` control flow) stay in the existing draft `drafts/game/UnkTU2737/fn_71011a5798.cpp`.

**Verified equivalent (1 function, 576 bytes)**

- `fn_71004ea104` (CDropterDiveAttack's update, registers only, 84.0%): the shared declaration was the wrong side here. `CDropterDiveAttack_Start_ovb0132.cpp` declared `fn_71004e9b20(self, bool, bool)`, and the update calls it with 2, which a `bool` cannot carry. It is now `fn_71004e9b20(UnkDropterDive_ovb0132*, s32 state, bool flag)` in `include/game/CDropterDiveAttack.h`; the start passes `0, true` and still matches. The start's and the update's two views of the attack are one layout, `include/game/UnkDropterDive_ovb0132.h`. `tools/equiv_test.py` passes on the edited text (row in `data/equivalence.csv`). `fakematch.py` lists one untyped store in it: a `memset` that zeroes a 16-byte member of the parameter block.

**Shared declarations corrected or added**

| Symbol | Before | Now |
|---|---|---|
| `fn_71004e9b20` | `(UnkDropterDive_ovb0132*, bool, bool)`, local | `(UnkDropterDive_ovb0132*, s32 state, bool flag)`, `CDropterDiveAttack.h` |
| `fn_7100977e50` | five local copies | `CCharacterMovement.h` |
| `fn_71008e1174`, `fn_71003b514c`, `fn_71007ea32c`, `fn_7100eea7b0` | two local copies each | their unit headers |
| `UnkBoxVector_b0236`, `UnkBox_b0236` | two identical definitions and a differing one | `UnkBoxVector_b0236.h` |
| `UnkDropterDive_ovb0132` | two partial layouts | `UnkDropterDive_ovb0132.h` |

**Still held, and why**

Each of these needs a caller's argument retyped or two layouts merged, not a declaration moved; none was given a cast to make a type fit.

- Matching: `fn_7100125a64` (the caller `fn_7100ebfa7c` passes its `Vec2_ebfa7c*` position where the function reads six floats), `fn_7100662110` (the caller declares one parameter, the function forwards a second, and passes its own struct), `fn_7100741aa8` (the caller passes `UnkSwarmHold_b66a4*`; the draft also redefines `UnkVec3Result`), `fn_7100e9c06c` (`fn_7100e957a8` takes `UnkMinimapOwner*`, whose layout is defined only inside `CMinimapManager.cpp`), `fn_7100494c9c` (matches as `u32` only; its matched caller needs `bool`).
- Equivalence passes: `fn_7100215ef4` (reads the pairs at +0x8/+0xc, +0x10/+0x14, +0x18/+0x1c, which `include/game/UnkPoolBox.h`'s minimum-then-maximum layout does not describe: the header's layout or the caller's idea of the function is wrong), `fn_7100935688` (`CCameraBoundaryCtrl` is defined in a source and the draft drops the `dt` the base update takes), `fn_7100e711dc`, `fn_71008625a0`, `fn_710002589c`, `fn_7100e13abc` (own copies of layouts the tree has, with untyped copies or unions), `fn_71001186d8` (the caller's types for all three parameters differ), `fn_7100ed6bc4` (its body is the reset `fn_7100ed6c08` already has inline and belongs in `CShotManager.cpp`, but its caller passes the `void*` global `g_unk_71726af0b0`), `fn_7101053968` (header and three callers have other parameter types; its pass is "both runs faulted" at 36.6%), `fn_71012129f0` and `fn_7100f86fec` (a second function of the file differs in more than registers, and three callee declarations or a generated declaration differ).
- `fn_7100426de4` has no matching text in the tree (the reordered-parameter candidate was not kept), and its draft's `self` is its own struct where the caller passes another. `fn_71006b0e10`'s candidate text is not in the tree either.

**Key the pointer types of a declared local class by their type (#722, 2026-11-29).**

Pointer types whose pointee is a class of the same translation unit ("local" pointer types, written in the
pointee's file under `src/reflection/`) are keyed by the type itself where that file declares the class, as
`src/reflection_types/` already writes the others:

    template <>
    struct base::reflection::PointerTypeDescription<CAcidBlobsLaunchPattern*> : base::reflection::ValueOpsDescription<CAcidBlobsLaunchPattern*> {
        static constexpr const char* name = "CAcidBlobsLaunchPattern*";
        ...
    };
    template base::reflection::CPointerType::CPointerType(const base::global::CStrId&, CAcidBlobsLaunchPattern**, void*);
    template const base::reflection::CType* base::reflection::PointerType<CAcidBlobsLaunchPattern*>::Get();

in place of two `UnkRefl_fn_<addr>` tags, a `PointerTypeGetter<UnkRefl_fn_...>` and nine value-operation slots
by address. The nine slots come from `ValueOps<T>` (`base/reflection/ValueOps.h`) and their `void fn_<addr>();`
declarations go.

**Result.** 38 of the 154 local pointer types, in 27 files: 34 plain pointers (`CFoo*`) and 4 element iterators
(`base::reflection::CollectionTypeMapper<base::global::CRntVector<SLogicPathNode>>::TElementIterator` and its
const twin, the same for `CCooldownXBossFireBallDef`). `src/reflection/` loses 76 `UnkRefl_fn_<addr>` tags and
342 `void fn_<addr>();` declarations (+286/-1,091 lines); 415 functions in `data/functions/` take a name by type
in place of `fn_<addr>`, all still `O`; `src/lifted/` loses the lifted copies of the value operations (-2,090
lines in 23 files). Depends on #717 (merged): the `gen_types` chain reruns `gen_clones`.

**How.**
- `gen_types.keyed_local_pointers`: the local pointer types that can be keyed by T: a name that parses
  (`pointer_value_type`: `T*`, `T const*`, an element iterator), every `CType` slot a function no hand-written
  source defines, the name one getter's in the original, and T no other pointer type's.
- `gen_reflection.local_pointers_by_type`, a last pass over each generated file: it rewrites a type only where the
  file includes the header of every class T names (the class is then a class there, not a namespace of its name),
  compiles the result and compares it with the original (getter, constructor and the nine value operations, with
  relocations); a type that does not come out byte-identical keeps its address form.
- `gen_types.reflection_names` reads `src/reflection/` too, so `data/functions/` names the functions
  `base::reflection::refl_GetType<T>`, `refl_InitType<T>` and `ValueOps<T>::<op>` (name source `reflection`), as
  it does for the types of `src/reflection_types/`. `gen_lift --prune` drops the lifted copies of the value
  operations the instantiation now defines.

**Take back 159 class (d) inferred names a blind reading did not support; every class (d) name is now read (#720, 2026-11-29).** Takes back 159 more inferred function names, each through `tools/rename.py --revert` (no code changes; `check.py --update` shows no REGRESSION). This finishes the blind reading of the names for which `tools/name_prefix_check.py` (#714) finds no evidence that the function is a method of the class in its name (class d): every class (d) name on `main` has now been read once by a reader that did not choose it.

**See hand-written definitions under mapped names in the generators' scan (#717, 2026-11-29).**

The "stale clones" on `main` are not stale: `tools/gen_clones.py` was wrong, and its regenerated output does not
pass `check.py`. This fixes the generator; `src/clones/` stays as it is.

**The defect.** `gen_lift.defined_outside` is the scan every generator uses to leave alone a function a
hand-written source already defines (`gen_clones`, `gen_lift --prune`, `gen_types`' "a slot a hand-written source
defines keeps its address", `port_lift`). It recognised a definition only by a `fn_<addr>` name at the start of a
line. `tools/rename.py` renames the definition itself, so every hand-written function `data/names.csv` names
became invisible to it: 2,106 of the 2,107 mapped functions have a status of O, m or M, and the scan found none of
them.

For one of them that mattered. `CStrId_Destroy` (0x710000051c, renamed in 1de1a1918) has the shape of the clone
kind `strid_dtor_at`, so `gen_clones` on clean `main` took it as a new candidate, `refl_StrIdDtorAt<UnkClone_fn_710000051c, ...>`;
the extra block shifted seven others across `clones_00..06.cpp` (7 files, +30/-28, the same on a second run).
`check.py --version 2.1.0 --update` on that output reports

    DUPLICATE  0x710000051c  src/clones/clones_00.cpp  src/game/UnkTU0/UnkTU0_AtExit_ovb0151.cpp

so the regeneration could not be committed as asked.

**The fix.** A definition at the start of a line under a name of the name map now counts as defining that
function (`mapped_names`, `MAPPED_DEF_RE`; the same brace-before-semicolon test as for a placeholder name). It
finds 2,012 of the mapped functions in hand-written sources; the other 94 are defined by generators
(`src/reflection_statics/`'s attribute keys, `src/lifted/`, `src/clones/`), which the scan reads by tag as before.
`gen_clones` then has 6,583 candidates in place of 6,593 (the ten were hand-written functions it should never have
tried) and writes `src/clones/` byte for byte as `main` has it.

Only names of `data/names.csv` are looked up, not every name of `data/functions/`: that is the class of
definition `rename.py` made invisible, and the smallest change that stops it.

**Add brief E: class-prefix gate in the naming pipeline (#719, 2026-11-29).**

Adds `briefs/E_name_batch_prefix_gate.md` (budget cap $60) and lists it in `briefs/README.md`.

The brief asks for `tools/name_prefix_check.py`'s evidence classes to be applied inside `tools/name_batch.py` before a name can land: proposals without evidence that the function is the named class's method are rejected before review when they carry a risk flag, and otherwise go to a review that must state what `this` is. It also asks for a length limit in `tools/journal_sync.py`, since a naming round's name tables overflow the journal's size limit.

No code, data or generated file changes.

**Take back 61 inferred names found through name_prefix_check.py (class d and container names) (#718, 2026-11-29).** Takes back 61 more inferred function names, each through `tools/rename.py --revert` (no code changes; `check.py --update` shows no REGRESSION). They are the names judged vague or wrong in the first blind reading that `tools/name_prefix_check.py` (#714) directed: names for which the tool finds no evidence that the function is a method of the class in its name (class d), and names with a container verb.

**Add a first-draft pool to match_batch for never-attempted functions (#716, 2026-11-28).**

Before: `tools/match_batch.py` could only rewrite code that already exists (the `clean` pool of matched functions with a steering form, the `near` pool of close drafts). The 2,317 functions nobody has attempted (status U, no row in `drafts/INDEX.csv`) had no batch route, and the screen let through the four ways an earlier pilot's compile-kept candidates hid an offset cast.

After: a third pool, `first-draft`, writes never-attempted functions from nothing, and harvest files each result where it belongs: a match into `src/`, the best compiling non-match into `drafts/` through `tools/drafts.py add`, and a function none of whose candidates built only counted. The screen now refuses the hidden offset forms in every pool.

How (Brief C, `briefs/C_first_draft_tooling.md`):

- **Pool** (`build --pool first-draft`): never-attempted functions, smallest first, with `--band LOW-HIGH`, `--subsystem`, `--unit` (index or class hint), `--ready` (reuses `tools/hubs.py`'s ready test), `--no-local-static` (leaves out functions whose original takes `__cxa_guard_acquire`; asked only of what the other filters keep), `--limit` and `--per-unit` (default 3: functions of one unit are taken together so they share a cached block). On the tree today: 2,317 never attempted, 516 of them in 256–511 bytes.
- **What a request carries**: the rules (with a new FIRST task paragraph), then one block per unit with the headers that declare the callees and globals and define the classes involved (from `include/`; a method's class layout from `include/reflected/`, else `tools/gen_fields.py` through `name_batch.reflected_members`), the unit's file when `tools/tu_map.py` names one that exists, and up to three matched functions of the unit with steering-free source. Last comes each function's own part: where it goes, its include lines, its callees and globals by name, a matched same-slot sibling (`tools/vtables.py`) and the original's listing. The listing comes from a listing source interface (`code`, `listing`, `refs`). `BinaryListing` in `tools/dread/first_draft.py` reads the dump through `asmdiff.Original`, the lean kit's `Binary.disasm` and `ref_check.original_refs`; tests use a fake. The listing exists only in `build/name_batch/<run>/requests.jsonl`.
- **Harvest grading**: each candidate is screened, then compiled at the end of the unit's file (kept only if the file's other functions keep their code) or in its own `fn_<addr>.cpp` beside it, under `src/<tu_map.source_folder>/`. Per function the best grade wins (match, then kind of difference, similarity, fewest differing instructions). A match is compiled again against the file as it is now before it is written. `first_draft.csv` is the results table (function, size, candidates, best grade, kept as match/draft/nothing, file, proposed name), `harvest.json` the run summary. `--dry-run` grades and writes nothing.
- **Reading screen** (`form_checks`, shared by all three pools, counted against the text being replaced): an offset through a byte array (`((u8*)p)[0x10]`), through indexing or arithmetic on a cast to a typed pointer (`((u32*)p)[4]`, `(f32*)q + 2`), through a byte-pointer local, a second view of a struct the file or headers define whole (an opaque pointer or `void*` may still be viewed), an empty struct used as a member type, and a new type or member name that is neither an `Unk…`/`field_0x…`/`pad_0x…` placeholder nor a name the project already uses. Each form has its own test. Prefix test (first-draft): a free function under another name is renamed to the listed name. The name it used is kept as a proposal only when every class it names is the first parameter's type or one of the classes in the function's vtable; otherwise the listed `fn_<addr>` placeholder stands. A new type whose name fails the test is renamed `Unk<n>_<addr>`. A method under another name is refused.
- **Caching**: requests are ordered by unit and address. The breakpoint goes after the rules and after the unit's block when more than one request shares it. `build` prints the share a cache could serve (by characters, against the earlier runs' ~20%); `fetch` prints and `cost` lists the share the API reported.
- **Output cap**: sized from the function's length, with thinking room growing with its instructions plus K texts, from 32k to 64k (`--max-tokens` overrides). `fetch` prints and saves (`fetch.json`) how many requests `max_tokens` cut off.
- **Stop rule**: `build --band` records the band, harvest prints matches per dollar for it, and `submit` refuses another batch of a band whose last harvest matched under `--min-band-rate` (default 3%) of its functions unless `--force-band`.
- 34 new tests in `tools/tests/test_first_draft.py` (made-up functions, units, sources, compiler and listing; no game bytes, no network). One existing view test now views a `void*`, since viewing `UnkFoo`, which the file defines, is now refused as a second view. `docs/commands.md` regenerated.

**Code paths not exercised without game files** (tests replace them with fakes):
- `first_draft.BinaryListing` (`code`, `listing`, `refs`): reads `orig/2.1.0/` through `asmdiff.Original`, `tools/batch/lean/context.py`'s `Binary.disasm` and `ref_check.original_refs`; needs pyelftools and capstone.
- `match_batch.init` / `first_setup` with the real listing source, and the real compile in `judge_first`, `write_first_match` and harvest's base compile (`compile_text`, `compile_source`; the project compiler and the dump).
- `tools/drafts.py add` as harvest calls it (it grades the draft against the dump).
- `first_pool --ready` (`callgraph.CallGraph` needs the Ghidra export).
- `vtable_info` (needs `build/vtables/2.1.0/slots.csv`).
- `name_batch.reflected_members` (runs `tools/gen_fields.py`).
- The API calls themselves: `count_tokens` in a non-dry-run build, batch create, retrieve and results.

`source_of`, `declarations`, the selection and `first_target` ran against the real tree in a smoke test without the dump: 2,317 never attempted, 516 in the 256–511 band, 30 chosen from 20 units, matched siblings found.

**Pilot: 30 ready functions of 256–511 bytes** (estimate first with `--dry-run`; drop it to count tokens through the API):

```
python tools/match_batch.py --version 2.1.0 build --run match-fd1 --pool first-draft --band 256-511 --ready --no-local-static --limit 30 --dry-run
python tools/match_batch.py --version 2.1.0 build --run match-fd1 --pool first-draft --band 256-511 --ready --no-local-static --limit 30
python tools/match_batch.py submit --run match-fd1
python tools/match_batch.py status --run match-fd1
python tools/match_batch.py fetch --run match-fd1
python tools/match_batch.py --version 2.1.0 harvest --run match-fd1
python tools/check.py --version 2.1.0 --update
```

**name_prefix_check.py: is a Class_Method name shown to be a method of Class? (#714, 2026-11-28).**

Adds `tools/name_prefix_check.py`, a report (not a gate): for every `inferred` name in `data/names.csv` that starts with a class the binary names (a reflected type, an RTTI class, a class of `data/class_members.csv`), what shows that the function is that class's method.

- **a**: it sits in a virtual table (`tools/vtables.py`) that other names tie to the class: a neighbour of the same class, or of a class related through the reflected parents in the direction the tables allow (a function held by more tables is the more basic one); no neighbour contradicts it, and it is not in more tables than the class has reflected subclasses.
- **b**: the first parameter of its definition is typed as the class (or as a view `data/member_names.csv` records for it) and the highest offset reached through it fits the class's reflected size.
- **c**: reflection registers it under the class: the static initialiser of a unit `tu_map` names for the class, a place in a table beside the class's generated `refl_` functions, or only those call it.
- **d**: none of these.

Flags say why a class was not reached or what else to read: `container-verb`, `container-ctor`, `no-caller-in-unit(N)`, `ambiguous-class(N)` (the nested `CParams`), `in-table`, `table-conflict:X`, `more-tables-than-subclasses`, `typed-as:X`, `exceeds-class-size(0xA>0xB)`, `view-fits`, `view-in-own-range`, `view-unsized`, `untyped-param`, `no-class-param`, `no-definition`, `unit-init-not-class`. Offsets come from the source text (`self->field_0x..`, the view's pads, fields and offset comments, a `static_assert` on its size), so the extent is a lower bound. `--origin` adds the pull request whose merge first carried each name. 32 unit tests on made-up classes; `docs/commands.md` regenerated.

**Take back 48 of pool 1's inferred names after an audit of #683, #686, #693 and #699 (#715, 2026-11-28).** Takes back 48 inferred function names that pool 1 of the naming pipeline added in #683, #686, #693 and #699, after an independent audit, each through `tools/rename.py --revert` (the functions are `fn_<addr>` again; no code changes, `check.py --update` shows no REGRESSION). The three declaration workarounds #708 added (`UnkTU2510_Collision_ovb0175.cpp`, `CParams_Surface_ovb0082.cpp`, `CSoundManager_update_ovb0039.cpp`) stay: taking them out makes four callers declare `fn_710092f0b4`, `fn_71009aefb8`, `fn_710102a344` and `fn_7101029ec8` with another pointed-to type than their definitions, which `decl_check --base` rightly counts as new against a `main` that has the workarounds.

**Add briefs/ with two job briefs: reflection compatibility sweep, first-draft tooling (#712, 2026-11-28).**

Adds `briefs/`, a directory of self-contained job briefs for worker sessions that run without the maintainer's local files. Each brief states its budget cap, the job, the checks, how to deliver and what to report. A brief is removed once its job has landed.

Two briefs to start:

- `A2_reflection_compat_sweep.md`: retire the two reflection compatibility headers that #688 left (about 840 hand-written files still use the old spellings).
- `C_first_draft_tooling.md`: a `first-draft` pool for `tools/match_batch.py`, for the 2,317 never-attempted functions, with harvest grading, a wider reading screen, batch-friendly caching and stop rules.

No code, data or generated file changes.
