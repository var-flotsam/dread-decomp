# Journal: session and batch log

History of the Phase 4 work, moved out of `docs/HANDOFF.md` on 2026-10-24 so that the handoff holds only
the current state. Since 2026-11-16 the entries come from pull request descriptions: a branch does not edit
this file; the merging session runs `tools/journal_sync.py`, which puts each merged pull request's "What this
changes" at the top of the "Session log" (newest first), and adds each matching finding worth reusing to the
index. Nothing here is edited after the fact except to fix a link.

**Five files.** A tracked file may not pass 1 MB, so on 2026-11-28 the entries through 2026-11-22 and the work
log by stream moved, unchanged, to [`JOURNAL_through_2026-11-22.md`](JOURNAL_through_2026-11-22.md); on
2026-12-01 the entries of 2026-11-23 and 2026-11-24 moved, unchanged, to
[`JOURNAL_through_2026-11-24.md`](JOURNAL_through_2026-11-24.md); and on 2026-12-05 the entries of 2026-11-28
to 2026-12-02 moved, unchanged, to [`JOURNAL_through_2026-12-02.md`](JOURNAL_through_2026-12-02.md); and on 2026-12-08
the entries of 2026-12-03 and 2026-12-04 moved, unchanged, to [`JOURNAL_through_2026-12-04.md`](JOURNAL_through_2026-12-04.md). This file
keeps the findings index and the entries from 2026-12-05 on; search all five.

## Findings index

Matching findings worth reusing, by topic. Each line links to the entry that records it. A link to the session
log, or a "work log item", whose entry is not in this file means the same section of one of the older files.

**String ids and pools**
- `UnkStrIdBase` with `CStrId`/`UnkStrId` on top; refcount as a union member so the decrement reloads: [work log item 0](JOURNAL_through_2026-11-22.md#work-log-by-stream-through-2026-10-23), "Matching notes".
- Which pool a file names must be checked, not assumed (`check.py` now does): [Matching does not check relocated targets](JOURNAL_through_2026-11-22.md#matching-does-not-check-relocated-targets).
- A move-assign re-reads the pool for the other's empty string; a file path id keeps the pool read: [batch 16](JOURNAL_through_2026-11-22.md#slice-1-near-copies-batch-16).
- Lazy id check must be a pointer compare (`data == &pool->empty`): [Inventory string and projectile models](JOURNAL_through_2026-11-22.md#inventory-string-and-projectile-models).
- Reading an id's text counts the read (`++data->reads` at +0x44, a union member so the id reloads): use `id.Text()` / `UnkStringData`, never a private view: [Pooled string data laid out once](#session-log-newest-first).
- The string pool is `StringPool` (`include/base/global/StringPool.h`), held in `StringPoolStorage` as aligned storage, not a member: the original's constructor builds it member by member and its destructor tears the set down in one out-of-line call, which members with their own special members would not reproduce. Its constructor matched once the empty entry's node was built with `StringPoolEntry`'s implicit copy constructor (two memberwise copies around the string copy). Typing a blob can move functions from `reflection-declared` to `reflection-open` until the newly reachable types are named (session log, #948).
- The pool's set is `ChainedHashSet` / `PooledChainedHashSet` over a `BlockPool` (`used_blocks`, `ignore_frees`) and a `BlockFreeList` (`first_free`), all inferred; reflection's `CRntPooledDictionary` is a different layout (0x88 bytes, count at +0xc), not this one (session log, #950).
- One string-id class covers every match: `CStrId::operator=(CStrId&&)` releases then takes; `ReleaseAndTake` releases, empties the id, then takes, and with the emptying store a moved-from temporary's destructor folds away (the former `UnkStrId` sites; `id.ReleaseAndTake(CStrId(text, true))`). Where the original computes the slot's address after the id is built, build the id in its own block first: a member call names the slot first (session log, #956).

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
- The read of `reflection-declared` on 2026-12-05 passed 5 of 20; all 15 failures were one shared `void*` dictionary type. The descriptor dictionaries are now `base::global::CRntSmallDictionary<K, V>` (`CClass::m_fields` `<u64, CVariable>`, `m_functions` `<CStrId, CFunction>`, `CType::m_conversions`), so the rule follows their element types and the family shrank to the functions whose element types are clean; `refl_FindField` keeps its own 64-bit index, which `CRntSmallDictionary::Find` does not reproduce (session log, #945).
- `CVariable` (0xb0), `TypeConverter` (0x20, `Function convert`) and `CFunction` (0xb8, a polymorphic class with 14 named virtual slots and `invoker_data`) have typed layouts; about 495 converters are declared `void(void* dst, const void* src)` and the registration helpers store them without a cast. Neither changed a byte. The census's first placeholder through `CFunction` is now `UnkStrId name` (2,943 functions), and a probe that retyped it to `CStrId` moved none of them out: `CVariable::field_0xa9` is next (session log, #951, #954).
- A member with no meaning anywhere in the binary (writers and no reader, or one reader nothing calls) can be a *documented unknown*: a row in `data/documented_unknowns.csv`, a neutral name with a "Documented unknown" comment above it; the census and `--quality` then stop counting it as a placeholder, only where the text plainly shows the class. Uses through a variable count only in files the row's `uses` lists, and `tools/documented_unknowns.py --check` fails any other. First rows `CVariable::field_0xa9`, `CFunction::field_0xb1`, `CFunction::vf_0x20` (session log, #960).
- Reflected property getters and setters (the `_GetterFunction` invokers, and their clones with the offset as a template argument) name storage that the reflection records only as a property: a reflection-tier source for member names (`CActorComponent::bWantsEnabled`, `bUseDefaultValues`). A base needs no tail-pad member when its derived classes' leading pad arrays are declared `alignas` the base's size (`gen_classes.lead_alignment`) (session log, #959).
- Members passed down a tree through virtual slots: `CBehavior`'s +0x10 (the tree) and +0x18 (the entity) are set by composite slots that recurse through the children, and +0x20 is the parent's weak handle (`WeakHandle*`), assigned when a composite or decorator adopts a child. The four ref-counted declarations behind weak handles are one class (session log, #961, #963).
- `CCharClassComponent`'s table holds `ComponentFunction`s (name, property bag, two "not on reset/create" flags, a stream start, a 0x80-byte message); the message's three local views are one layout, `include/game/UnkCommand_b0163.h`. `CActorComponentDef`'s +0x8 and +0x10 are the component's name and type, the next placeholder for about 660 functions (session log, #962).
- The second read of `reflection-declared` on 2026-12-05 (seed 2026120502) failed 3 of 20 on four shared members, each a type its header states but does not give: `BlockPool::vtable`, `TypeConverter::from`/`to`, `CTypedValue::type`, `CFunction::invoker`. A member's type counts wherever the tool's reach finds it, not only where the code touches it (session log, #964).
- The four are typed: `CTypedValue::type` is `const CType*`, `CFunction::invoker` a `FunctionInvoker` (`CTypedValue (*)(void* data, void* object, FunctionArguments* args)`), `TypeConverter::from`/`to` the `u64` keys of type names. An old-style hand-written invoker converts with no byte change: the object through `static_cast<char*>(object)`, the arguments through `args->values` (34 converted, about 123 left) (session log, #966, #967).
- `CActorComponentDef`'s +0x8 to +0x28: `name`, `type` (MEDS), `priority`, `updates_per_second`, `bStartEnabled`, the documented unknown `field_0x21`, `owner`. An actor's components are sorted by the definition's `priority`, largest first. A whole-binary scan for one member's readers follows the pointer that leads to it and the other members a function uses on the same value; that keeps the candidates to a few dozen, each read by hand (session log, #968; the same method for `CCharClassBaseTriggerComponent::field_0x58`, #991).
- Slot 0xc8 of the component vtable family (74 implementations) is the property handler and takes a `ComponentMessage` (0x80 bytes; `set` at +0x78 chooses between setting the property from the stream and writing it out); the handlers' views (`UnkProp`, `UnkComponentProp`) are that type. fn_7100233a38 dispatches a message: a reflected function of its name first, the handler otherwise (session log, #970). The function's `params` is a `PropertyBag` (records, a `CRntFile` stream, names) (#973).
- A derived class's `override` of a documented-unknown slot (`vf_0x..`) is tied to the base's row when the class derives from the listed one through single bases the tool can read, and only with a "Documented unknown (C::member)" comment directly above it; a use through a variable, a non-override or a second base stays a placeholder. `offsetof(C, m)` is not tied yet, so `gen_classes.py` leaves a documented-unknown member's offset assert out (session log, #968, #974).
- Member type spellings live in `data/class_member_types.csv`: a new row is data and does not make a passed read stale; editing `gen_classes.py`'s loader still does (session log, #979). A reflected flag set kept as its `u32` fails the strict read once the engine names the type; give it a header and a `FLAGSET_HEADERS` entry in `tools/gen_types.py` (`TEventPropsFlags`, `TLayers`, `TActionInsertFlagset`), and the classes holding it get headers (35 from the last two) (session log, #980, #983, #989).
- The fourth read of `reflection-declared` passed, 20 of 20 (2026-12-06, seed 2026120601, population 6,706, generator commit 0f47c30aa299); the close calls it did not count: `StringPoolStorage`'s aligned storage, `CPointerType`'s `SlotFn` accessors, the usual erasures, and the animtree `void*` pointees outside the sample (session log, #985).
- The census does not count an untyped `void*` or the pointee of a pointer member as a placeholder: typing either improves the text without moving the figure (session log, #971, #997). A string in the binary that names a reflected type, with that type's reflected copy and destroy showing its layout, is a sourced name (`CGameBBPropID`, 183 files renamed) (session log, #993).
- The animtree's `blend_node` and `blend_control` are engine objects a derived class's slot 8 allocates and registers (fn_71002dba54 for nodes, fn_71002dbb50 for controls) in the 0x118-byte `CSkeletalAnimTree` at the tree's +0x70; the classes behind them (units 141 to 145) share no evidenced base. The tree itself is `animtree::AnimTreeInstance` (unit 399, inferred), a root `CAnimTreeNode` (session log, #981, #997).
- The read of `reflection-declared` failed after about 785 functions joined it through layout data alone (19 of 20, seed 2026120602): a new shared value type (`game/AnimTime.h`) declared its enums but kept the members `s32`. A quick look at each new `include/game/` type a reflected class holds by value (enums declared but unused, aliases to `Unk` types) would have caught it before a sample; typed, the next read passed 20 of 20 (seed 2026120603, population 7,562) (session log, #1011, #1014, #1021).
- `tools/refl_families.py` follows a `using` or `typedef` alias declared in a reached block to the type it names (`PropertyBlackboardIds::Value` led to `CGameBBPropID` and its placeholder pointee); before, a strict reader failed functions the tool counted declared (session log, #1015).
- `tools/gen_fields.py` reads hand-written `refl_AddFields` functions (the long calls, the field macros, a getter-then-object type) and holds back a class with a member type `gen_classes` cannot spell or a field it could not read, so a partial read never lays a member over another's bytes. It must also read the typed field forms gen_reflection writes (`TypeObject<T>::object`, `PrimitiveType<T>::Get()`, `PointerType<T>::Get()`): without them a regeneration turned 237 types into raw expressions and dropped four headers. `verify.py --regen gen_fields` now regenerates `data/reflection_fields.csv` (session log, #1010, #1013, #1017).
- A reflected enum with no known values is spelled by its opaque declaration (`enum class E : u32;`), which may repeat, so it needs no shared header. A subclass that registers members inside its base's bytes cannot be laid out by `gen_classes` (its rule puts a subclass's members after the base's): the perception rule sets are hand-written with those members on the root, as its copy constructor copies them (session log, #1012).
- A member read by no function can still take an inferred name from what its writers record: `CTunable::field_0x20` (a whole-binary scan with a control, about 800 accesses seen at each neighbouring offset, found no reader; #1003) became `reset_by_registry`, set by the two registry functions right after each tunable's defaults, and its documented-unknown row went (10 rows left). A word every writer sets to -1 and a virtual slot reads is named from the slot's implementations (`vtables.py --family`): `ActionBlendTime::bone_mask_id`, a key into the blend transformer's bone masks; a call graph without indirect calls cannot rule out other readers (session log, #1003, #1016, #1020).
- A layout that replaces a padding array frees no function while any placeholder stays in reach: after `CWeaponMovement`'s own bytes were laid out its 218 functions stopped at the base's `CMovementComponent: pad_0x3d`, and after that base's layout at the type of one of its members (`UnkXform`, then `field_0x100`). Lay out the base first, and name every type a new member brings (session log, #1023, #1025, #1028).
- New value types from those layouts: `DamageRequest` (0x100 bytes, unit 1370, a virtual destructor; 43 typed placeholders left), `WeaponHit`, `CameraView` (position, direction, fov), `CollisionHit` (0x48-byte hit record with two weak handle references); `CCameraCtrl`'s possess and unpossess callback sets are `base::DeferredSet<base::DeferredCallback<CCameraCtrl*>>` (session log, #1023, #1024, #1025).
- `base::DeferredSet` and `base::DeferredCallback` (formerly `Unk...`, inferred): the call loops lock the set and call each callback last first, dropping one that returns non-zero; `Add` and `Remove` go to pending lists while locked; a callback's first word is the set that holds it (`owner`), cleared on destroy and reset on move. A rename the generators spell (`tools/gen_clones.py`) is regenerated with them (session log, #1027).
- A virtual slot's role is read from the overriding instances in each vtable of the family (`GameBBPropDef`: slots 0 and 1 are the destructors, 0x20 to 0x40 four getters); a member every base constructor sets to its own constant, with no reader, does not take the enum of the values passed elsewhere (`CBehavior::status` kept its integer in #1026; superseded by #1039, next lines) (session log, #1026).
- `behaviortree::CBehavior`'s +0x28 is `kind`, an inferred `behaviortree::BehaviorKind` (Decorator 2, BaseCondition 3, BaseAction 4, Composite 6, Behavior 7, each named for the constructor that stores it), not `status` and not `SStatus::Enum`: no reader of the word is known, so the header and the member's note say that and not that none exists. The name `status` failed the fourth read (#1036) because it claimed more than its evidence showed; `include/game/UnkBehaviorTree.h` still calls the word `field_0x28` (session log, #1036, #1039).
- Reflected enums are declared from the game's own value registrations: `data/reflection_enum_values.csv` (`enum,value,name`, all 238 named enums, written by `tools/gen_types.py` with the parser `gen_clones.registered_values`) is the one source; the underlying type is the one the descriptor's `underlying()` returns (208 `s32`, 30 `u32`), not a hardcoded `u32`; each enum is a header of its own under `include/reflected/` or sits in its declared host's body. Eight enums stay opaque behind hand-written `: u32` declarations that generated units also include (`gen_classes.hand_enum_bases()` finds them) and 51 nested in undeclared classes keep forward declarations. Run `hand_enum_bases()` before changing an enum's spelling in generated code (session log, #1031, #1036, #1041).
- A reflected class nested in another (`X::Y`, the `CTunable*` pairs) is declared as `class Y;` in X's body and defined in `include/reflected/X/Y.h` as `class X::Y`, which includes X's header; no header carries an address. A declared class's statics (`refl_fields_added`, `refl_tunable`, `refl_RegisterTunable`) are declared at the unit's scope with asm labels, not in a namespace of the class's name (an unnamed namespace would give them internal linkage). A deprecated field line (offset `0xffffffff`) no longer keeps its class in the namespace form. A field class held by value takes its getter from the declared class (`with_declared_field_classes`), so such a class needs no `data/class_scope.csv` hold-back (session log, #1030, #1031, #1033, #1042).
- Two generator changes together can declare classes neither declares alone: after merging main into a generator branch, regenerate and run `gen_classes.py --check` (#1033's description records two more classes declared once #1032 was merged in). `verify.py --regen` needs `gen_types` in its list when classes become declared, or their pointer-type getters' named forms fall out of `data/functions` and those functions fall to `U`; a regenerate on Windows can rewrite `src/reflection_types/` with line endings only, restored from HEAD (session log, #1033, #1035, #1038, #1040).
- Turning a pad into typed `field_0x..` members frees no function: a placeholder member holds a function in `reflection-open` exactly as a pad does (`CCharClassAttack`'s six pads, #1038; `CCharClassWeaponMovement`'s two, #1040, each left one or more `field_0x..`). Naming `CAttack::field_0x14` (`waiting_for_track`, #1034) freed 8 functions, not the hundreds expected, because each of the 41 declared subclasses has its own `pad_0x28`. `CAttack`'s slot 13 is the over-check the attack component's update polls; `fn_7100360b84` (CAttack's start check) reads nearly all of `CCharClassAttack`; `fn_7100d4bc00` parses a collision-layer name list into a mask; properties registered through invokers (offset `0xffffffff` in `reflection_fields.csv`) are placed from their getter invoker's returned address (session log, #1032, #1034, #1038, #1040).
- The fifth read of `reflection-declared` passed, 20 of 20 (seed 2026120605, population 9,152, generator commit 2dec55205c06), after #1039 and #1041 fixed the fourth's two failures. Under a stricter reading `CBehavior::kind` (constants only constructors write) would have to be a documented unknown (14 of 20), and every generated `src/reflection/` file's opening comment still describes the namespace form, untrue for declared classes: fix in `tools/gen_reflection.py` (session log, #1044).
- A hand-written source that reads a generated member through a view of another type must read every use through the same accessor: a mix of the member's own type and the view lets the compiler fold the field's address once and changes the loads (`CChozoCommanderTriComboAttack_FillResultIfTargetOnFacedSideOfCollider`, #1032). `base::global::UnkNameHash` is now `PrecomputedHash`, the tag that selects `CName(tag, u64 h)` (#1037) (session log).
- Two three-float vector types, not one: `base::math::CVector3D` (reflected, trivially copied: the compiler-generated copies of reflected structures holding one, eight functions in four classes, match only with a trivially copied member) and a second type with a user-provided word-by-word copy that reflection never shows (a trivial copy breaks two of three functions in `src/game/UnkXformAngles.cpp` and changes 273 files; `src/game/UnkCollisionContacts.cpp` needs both side by side). Folding them (#1055) lost 47 matches and made 10 `proved` rows stale, and no rewrite recovers them; the second is `base::math::Vector3` (inferred, #1058; no code changed), and its header says why it is not `CVector3D`. Reusable: before folding two same-looking types, look for reflected structures that hold one by value, since their copies are the compiler's and show which copy the original had (session log, #1055, #1058).
- A steering form recorded in a comment as needed can be retested cheaply: #1050 made both unions that held link code out of the count (around `CountedRef::ptr` and `ErasedValue::ops`) plain members, and CI's `check` alone (all 10,264 objects, no `REGRESSION`) was the proof: no byte changed. Try a form's removal when its type is next touched, not only when its function is (session log, #1050).
- Type names several files define: same text everywhere moves to one header mechanically (#1046, #1048, #1052: 35, 34 and 28 names; `struct_check` names in more than one file 234 to about 136, 20 same-text names left with their reasons in #1052). A move must carry any `#pragma pack` around the definition: `struct_check` compares text with preprocessor lines blanked, and seven functions lost their match when three layouts lost their packing (#1048). Renaming the generic placeholders that look unrelated (`UnkSelf`, `UnkOwner`, `UnkNode`, `UnkEffect`, `UnkGraphicsSystem`) broke a compile or `decl_check` every time: each file's copy is passed to a function a header declares with the shared name, so they are one type seen differently. The files that disagree about a member are listed in #1054, the worklist for those names (session log, #1046, #1048, #1052, #1054).
- Naming the shared handle types: `base::UnkRefHandle` is `base::CountedRef` (inferred), `UnkErasedVector` and its parts are `ErasedValueVector`, `OwnedErasedValueVector`, `ErasedValue`, `ErasedValueOps` (inferred; kept a plain struct because `CRntVector`'s default member initialisers would run in constructors that build the array field by field), `UnkGameLinkBase` is `CBaseGameLink` (reflection's name), `UnkMatrix44` is `base::math::Matrix44` (inferred). Hand-written enum declarations of 179 reflected enums say `s32`, the descriptors' type, with no byte change, and the other eight enums followed once `src/clones/` and the generated headers were regenerated (#1057) (session log, #1047, #1049, #1050, #1051, #1056, #1057).
- `tools/refl_families.py` looks a name up for what the text means by it (qualified name, member access, bare name in the class, a name the function declares itself); a charge the text does not decide is made and marked `(by bare name)` in `--why`. By the description's count from tracked files, 121 functions moved from `reflection-open` to `reflection-declared` and none the other way. The sixth read of `reflection-declared` passed, 20 of 20 (#1059, seed 2026120701, population 9,285, generator commit 242fd480a393), but none of its 20 functions entered the family through the new lookup (all are declared under the old rule too), so the rule's cases are untested by a read. Both the fifth and the sixth reader flagged, as a reading that would fail all 20, the opening comment of every `src/reflection/` file and the comment above `DREAD_REFL_GETTER_BODY_`, which still describe the namespace form (session log, #1053, #1059).

**Transform nodes and math**
- `UnkXform` layout (4x4 matrix, angle 0x40, scale 0x4c, flags 0x58); the same memory viewed through two struct paths defeats alias analysis, so use one view per function: [hubs batch 2](JOURNAL_through_2026-11-22.md#slice-1-hubs-batch-2).
- Taking both ids by reference in a comparison keeps the owner load from being hoisted; a loop over a matrix becomes memcpy, so write `UnkCopyMatrix` out: [hubs batch 3](JOURNAL_through_2026-11-22.md#slice-1-hubs-batch-3).
- `UnkXform` is now `Transform` (inferred, in `include/game/UnkXformNode.h`): a translation, rotation and scale with a lazily cached matrix (`flags` 2 angles valid, 4 scale, 8 matrix); `UnkVec3f`, `UnkMatrix44` and `UnkXformNode` keep their placeholder names. A bulk rename is checked with a word-level diff (session log, #1028).

**Switches and block layout**
- A clamp toward a target is two branches, each computing its own bound; every ternary form gives the wrong condition. A hand-written erase or lookup inside a body swaps compare operands that an inline helper with a matched sibling's text does not (session log, #637).
- Two calls to one callee on two paths: an early `return` after the first keeps them in separate blocks until the branch folder merges them (if/else merges them in the IR and the stores before them move): [port functions round 3](#session-log-newest-first).
- A 7 KB function compared block by block (per-block counts of loads, stores and arithmetic, then stored addresses and constants as sets) finds behaviour differences that a percentage hides: same entry.
- Write switch cases in the order of their bodies in the binary to get Clang's compare tree: [Above 2 KB](JOURNAL_through_2026-11-22.md#above-2-kb-outside-the-six-hand-slices-srcgame_s7-2026-10-21) (music volume overrides).
- `__builtin_expect`, `always_inline` and early returns do not change register allocation in long inlined destructor runs: [Exact copies of matched functions](JOURNAL_through_2026-11-22.md#exact-copies-of-matched-functions).
- A `bool` set-up whose early-out returns the register it just tested (no `mov w0, #1` on that path) is `if (!x) return false; ... return true;`, not one `return true` after `if (x) { ... }` (session log, #857).
- A `switch` jump table is an `adrp`/`add` to the function's own `.rodata` with no symbol to name: an unchecked section relocation, so its function needs its relocation ceiling raised (session log, #848).
- Giving two preset globals a complete type broke nine matches that chose one with `cond ? &preset_a : &preset_b`: Clang 9 then schedules the select after a mask's static guard. A typed local set by an `if` (`const AnimTimeRef* start = &a; if (...) start = &b;`) restores the order, and where the condition is a member only the full `if`/`else` matches (fn_7100831aa0); the same ternary on an incomplete type had matched (session log, #1007).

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
- A hand-built pool becomes a real class: `base::BlockPool final : IAllocator`, the compiler writing its vptr; `IAllocator`'s destructor inline and empty (the originals call no base destructor); `final` keeps `p->~BlockPool()` a direct call (two effect-list destructors lost their match without it); a constructor-as-function becomes `new (&member) T();` when T's constructor stores the same things in the same order. A class template's out-of-line constructor is bound per instantiation with `template <> X<args>::X(params);  // fn_ADDR`, template arguments spelled as the demangler does (`8u, 16u`) (session log, #969).
- `IAllocator` has 25 slots (the default allocator's table has exactly 25); slot 25 is each class's own. A whole-binary scan of calls through `[vtable, #off]`, with each object's provenance (a `GetDefaultAllocator` result, the global, or an object also called at Allocate/Free) found the callers of every slot; five slots with no caller and empty or zero bodies everywhere are documented unknowns (session log, #969, #972). The owner thread is `nn::os::ThreadType*`, all bits set spelled `base::AnyThread()` (#982).
- One record declared once in place of 37 local copies (`ActionInsertRequest`, 0x30 bytes): constructors take their parts by value (by reference changed one frame), a file whose default used its own expression keeps a file-local `DefaultRequest_<suffix>()`, and a function that fills one unset record across two branches keeps its own view (session log, #999).
- Typing members and parameters with an enum of the same width (`AnimTimeUnit`, `AnimTimeOrigin` for `s32`) changed no function's bytes (`objsame.py`: only a mangled name moved); a stored literal became its enumerator. Replacing a request's word-level local copies with the typed records can move copies through the stack (fn_7100992c0c's frame grew from 0xd0 to 0xe0), so that one keeps its local structs (session log, #1009, #1014).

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
- A failing `check.py --update` still writes the new statuses to `data/functions/`, so the next run reports every held function as a `REGRESSION`; restore `data/functions/` before the rerun: [lean-i](#session-log-newest-first) (#1094).

- `coord.py file` keeps the older draft when a new text ties its similarity, which lost cleaner worker texts; `worker.md` says to delete a non-matching `src` file while batch briefs forbid deletes: [lean-r](#session-log-newest-first) (#1111), [lean-o](#session-log-newest-first) (#1106), [lean-n](#session-log-newest-first) (#1104).

- Near-miss retries fail where the named difference is the `.bss` order of guard statics (a unit-level problem): [lean-r](#session-log-newest-first) (#1111).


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
- Superseding the line above for GrowAt's inlining callers: Clang 9 gives a function its inline hint only when `inline` is written on it (a definition in the class body gets none); with the hint the threshold is 325 instead of 250. `CRntVector::GrowAt` now carries the keyword, and its cost separates the original's uses exactly: 320 (a constant index, byte and bool arrays) inlines, 350 and up stays a call (`extern template` at those callers). 10 functions in 7 files dropped `flatten`. A global `-inline-threshold` does not fit (650 broke 3 of 3 controls). Still on `flatten`: 32 files that are GrowAt's out-of-line copies written as a one-line wrapper named by address, and about 75 files for other helpers; the same cost-window test applies to them (session log, #955).
- A byte match that brings a function-local static of its own (local binding) or a call to a generated `refl_FindTyped` specialization needs its relocation ceiling settled before promotion: 0x71005c3160 (4, its own static and guard) and 0x71005f5c3c (1, the specialization for 0x71005f5f1c, which `check.py` cannot tie to an address) are held in `drafts/` (session log, #957). Inline pool helpers' guards and statics are in the standing class: 0x7100f8e1ac landed on a ceiling of 12, all `EnsureStringPool()` and `EnsureFilePathPool()` statics and guards (session log, #952).
- `check.py` resolves a reference to an inline special member (an inline destructor's weak `D2` copy, which a unit emits to register a static's destructor with `__cxa_atexit`) through `data/special_copies.csv`: only in an object that defines the copy, when the copy byte-matches the recorded function with its own relocations checked and that function is `O` under the recorded name. A declaration label or a `data/names.csv` name would make every unit's weak copy a definition (a `DUPLICATE` per object). Two rows: `CStrId`'s destructor (0x710000051c; 63 hand-written ceilings fell by 132 references, the generated total 28,089 to 27,372) and `CFilePathStrId`'s (0x7100000c7c, renamed `CFilePathStrId_Destroy`; 35 references in 19 functions). Before a row: the matched function's text equals the inline destructor's, every object's copy verifies, exactly one word of main (a GOT slot) holds the address, and functions with the same code elsewhere fail as `got` mismatches. A destructor declared out of line (D1 referenced, no copy defined) cannot take a row: `CClass`, `CPointerType`, `AttributeKey`, `UnkReflRegistry`, `CType`; three more share one unmatched target (0x71000407f0) (session log, #940, #942).
- Held byte matches on raised ceilings (the coordinator, under the standing approval): 0x7100b23090, 4, the guard and holder of the inline `EnsureStringPool()` (#937); 0x7100d55920 and 0x7100d55b80, 4 each, `NoContact()`'s guard and static, and 0x710112a558, 5, `Kind_COLLISION()`'s (#941). Each unverified only for a shared address; each reference at the address `data/inline_statics.csv` records. trymatch does not report relocations, so a held match can carry more than the trymatch run shows (#936 found 0x710112a558's six only after landing it) (session log, #936, #937, #941).
- A file-local class's vtable has no verifiable name: `data/vtable_addresses.csv` needs three files to agree, so 0x7100d54d78 stays a proved minor though its edit matches (session log, #941).

**Permuter clues and the minors' last mile**
- The permuter's unnatural matches are clues: all 13 of #932's matched in natural form when read for the construct behind them. A temporary holding a load before an unrelated statement is a named local at that point; reordered reads of a struct's fields are locals declared in that read order; a negated pair or a temporary in an arithmetic row is the plainest textbook form (`x * m0 + y * m1 + z * m2 + t`) or a member copied into a local first; a value computed before an initialisation it does not need is declared first; a short-circuit operand hoisted out of `&&` was read unconditionally into a local; re-reads after a store need no union (the game is built without type-based alias analysis) (session log, #934).
- Without a permuter text, from the diff alone, on minors of 1 to 4 differing instructions: 8 of 24 on the easiest (#935), then 8 of 104 at triage (2 of 52 in #938, 6 of 52 in #939). What worked: the plainest form (update through the pointer, add in place to a copied point, a select of values not of addresses); a comparison the other way round in a one-user inline; a type the diff points at (a parameter tested on bit 0 is a `bool`; a register the original avoids, such as x8, is in use: a returned structure in memory); the store order a pair store shows; a real virtual call where the original loads an argument before the function pointer (a call through a cast vtable entry evaluates the callee first); a byte passed straight on and loaded after the slot is a `bool`; right side first (C++17 evaluates an assignment's right side first: take the slot's address into a local when the original forms it before reading the value); build then move in place rather than a helper returning a moved copy; a sibling's documented field order (session log, #935, #938, #939).
- Not worth trying from the diff: the operand order of a commutative integer or float op on register values (source order does nothing); the order of independent stores; loop-latch order; argument copies into callee-saved registers and callee-saved swaps; register choice with nothing to move; scheduling a committed barrier holds; differences inside a shared inline (the `CStrId` destructor's compare); struct-copy store order; `||`/`&&` order (canonicalised). Triage first, at most 3 graded attempts a function (nothing in #935 matched after its third failed attempt), stop after 15 tries in a row with nothing. Functions the permuter had brought closer did a little better (3 of 8) but not enough to order by (session log, #935, #938, #939).
- The band of 5 to 9 differing instructions (#946: 8 of 47 triaged; #947: 6 of 55). What worked: a field and its parameter that are `bool`, not `u8`, with a real virtual call (the byte loads after the slot); assigning one vector built from three expressions instead of three member stores; post-increment in the subscript (`&a[n++]`); a pointer offset helper (`char*` base first) against an integer one (offset first); a chained map's bucket written index first (`hash % capacity + data`: the original loads the count and divides before loading the array; it did not move lookups inside a loop over keys); byte storage indexed by element offset (`&storage[i * sizeof(Entry)]`). The permuter's closer texts were the clue for three of #946's eight (session log, #946, #947).
- The recipe sweep (#949: 2 landed of 28 tried): recipe 5 inverted, a call on `items[j]` whose increment the original schedules after the call is a plain counted `for`; take a member's address (`&Insert(...)->value`) inside a temporary's scope when the result is used after it dies (session log, #949).
- Lookups through `fn_7100deba8c` / `fn_7100debbc8` with `&key, &kind` match when the kind global is read into a plain local before the key and the addressed `alignas(8)` kind is set from it after; a minor whose original leaves a value in x0 at the return may be non-void (0x7100ed6448 returns the picked shot, and its callers use it); a sum of squares where the original finishes x and y before z takes the z term as its own `+=` after them (#953: 5 matched; the 10-to-14 band is fully triaged, 18 of the 15-to-19 band untried). The three recipes gave 0 of 31 further minors and majors (#957), where x0 of one state-machine template proved scratch: that vein is spent. Two smaller ones from #957: an FP quotient's dividend written as its own local first; a pointer argument read into a local ahead of an unrelated global read (session log, #953, #957).
- A byte-size loop guard (array byte size tested for zero where our code tests the count) blocks 0x7100558948, 0x710031a460, 0x710097c738 and 0x7100d49508; no plain loop form reproduces it, so it may be a shared container helper: [lean-n](#session-log-newest-first) (#1104).
- The fixed-list `Add(const T&)` shape (count, then 0x48-byte records copied by one callee) appears in at least six functions; a draft that calls the copy constructor with one argument is that shape: [declaration-held drafts](#session-log-newest-first) (#1113).
- One-function-per-file builds put a unit's internal statics at other offsets than the original (the compiler merges them into one block by size, then unit order); build the unit whole with `tools/unit_try.py`. 33 drafts carry this cause, up to 187 may, and three `tu_map` boundaries look wrong: [coordinator notes, 2026-12-08 (after #1115)](#session-log-newest-first).
- A reference to a matched function's own local static is now compared with what that function encodes: [check.py: own statics](#session-log-newest-first) (#1119).
- Census of 2,757 drafts by blocking cause (code shape 2,301; registers or order only 239), and 1,676 call a function defined only in lifted code: [coordinator notes, 2026-12-08 (after #1115)](#session-log-newest-first).
- A grep over the whole-range disassembly stops silently at embedded data; search function by function: same entry.

## Session log (newest first)

<!-- journal_sync: through ba2336b3be78914f8d45f0ea842d8b7905d7dac4 -->

**Coordinator notes, 2026-12-08 (after #1115).**

Prover and check:
- #1108 (a back-edge rule for the symbolic prover) was closed unmerged: it proved nothing on the particle builders it was written for. The note above that calls it open is out of date.
- `check.py` now compares a reference to a matched function's own local static with what that function encodes (#1119). On 2026-12-08 the owner extended the relocation-ceiling approval to a function's own local static and its guard, on per-site checks.

Guard-static order: a build of one function per file places a unit's internal statics at different offsets than the original, because the compiler merges a unit's internal globals into one block ordered by size, then by order in the unit. The fix is building units whole (`tools/unit_try.py`). Three unit boundaries in `data/tu_map.csv` look wrong (2539/2540, 180/181, perhaps 1428). 33 drafts are recorded with this cause; up to 187 may share it.

Lean batches on leftover pools without a reference match are spent: S 1 of 11, T 3 of 18, Y 0 of 21, X 3 of 20 (about $10 per matched KB), W2 2 of 15. Near-miss draft retries paid: V at $4.11 per KB and Z's first wave at $3.62; Z's later waves went over the $5.00 stop line.

Census of 2,757 drafts by blocking cause (2026-12-08):

| Cause | Drafts |
|---|---|
| Code shape | 2,301 |
| Registers or order only | 239 |
| Held on a declaration another file owns | 94 |
| Does not build | 43 |
| Static layout | 33 |
| Byte-matching but held on an unchecked reference | 29 |
| Recorded as blocked on lifted or generated code | 13 |

Separately, 1,676 drafts call a function defined only in lifted code, and 360 of those disagree with its placeholder on argument count.

Merges with CI's check skipped under the two allowed conditions (`docs/maintaining.md`): #1115 and #1127 (no source change: docs or drafts only), #1120 and #1139 (a check with identical inputs had already passed).

Shared-build lessons:
- Parallel worktrees sharing `build/` make `verify` report false regressions against a baseline another worktree raised, and queue for hours on the check lock. Cap regenerating jobs at two.
- A grep over the whole-range disassembly stops silently at embedded data; search function by function.
- `drafts/INDEX.csv` conflicts on nearly every merge of a lean batch; a merge driver or a regenerate step is owed.

Class members landed 2026-12-08: CAsset records unified (#1132), CAnimationResource (#1128), CCurveResource (#1134), CButton (#1135), CActorDef (#1136; three bools still placeholders pending a tool fix), CRes (#1133), CRenderRes (#1139). Not started: CAudioPreset (its fields are registered through accessors), CCharClass, CActionSet, CSprite, CLabel, CDynamicSmartLinkRules. The findings are in the bodies of #1134, #1136, #1135 and #1133 (#1139 is its sibling).

**msapi::res::CRenderRes: object, object_kind, unpacked and unpacked_size laid out (#1139, 2026-12-08).**

`msapi::res::CRenderRes` was `pad_0x70[0x20]` after CRes's bytes. Four new rows of `data/class_members.csv` now lay out its members, and `include/reflected/msapi/res/CRenderRes.h` is regenerated from them. No source, reflection table or string names these members, so all four names are inferred.

- +0x70 `void* object`: the object the file is built into.
- +0x78 `s32 object_kind`: which of nine kinds that object is.
- +0x80 `void* unpacked`: a texture file's contents, unpacked from gzip.
- +0x88 `u64 unpacked_size`: their size.

**This builds on #1133** (CRes's members, which this branch merges). Merge #1133 first; until then this diff also shows #1133's changes.

**Census** (`tools/refl_families.py`). "Before" is this branch with the CRes branch's versions of the two changed files; "after" is this branch.

| Sub-family | Before | After |
|---|---|---|
| reflection-declared | 11,708 | 11,715 |
| reflection-open | 5,340 | 5,333 |
| reflection-functions, -undeclared, -other | 137 / 5,035 / 4,005 | unchanged |

Seven functions move from open to declared.

**base::res::CRes: buffer, alloc_flags and size laid out (#1133, 2026-12-08).**

`base::res::CRes` was `pad_0x58[0x18]` after CAsset's bytes. This lays out its three members from three new rows of `data/class_members.csv` (and one of `data/class_member_types.csv`); `include/reflected/base/res/CRes.h` is regenerated from them. No source, reflection table or string names them, so all three names are inferred.

- +0x58 `base::IBuffer* buffer`: the buffer the file was read into.
- +0x60 `u32 alloc_flags`: the allocation flags that buffer is allocated with.
- +0x64: four bytes of alignment padding, left to the compiler.
- +0x68 `u64 size`: the size in bytes of what the resource holds.

The one hand-written source that read the pad, the lookup-table setter `fn_7100065fe8` (`src/game/UnkTU40/UnkTU40_SetLut_l065fe8.cpp`), now calls `res->buffer->Contents()` instead of casting `pad_0x58` to its own one-slot view (`UnkLutData`, removed). It includes `base/IBuffer.h` for the call and still matches.

**Census** (`tools/refl_families.py`, the reflection getters and helpers, on this branch before and after the four changed files):

| Sub-family | Before | After |
|---|---|---|
| reflection-declared | 11,610 | 11,617 |
| reflection-open | 5,438 | 5,431 |
| other sub-families (functions, undeclared, other) | unchanged | unchanged |

Seven functions move from open to declared; `CRes::refl_TypeOf` now reads `reflection-declared` under `--why`. CRenderRes's own functions stay open: it still has its own `pad_0x70` (the next pull request). These counts were taken against the first merge of main, with the member typed `base::HeapBuffer*`. A pointer member brings only its initializer into reach, so the change to `base::IBuffer*` should not move them; they were not recounted.

**base::curves::CCurveResource: file_buffer and curves replace pad_0x58; CurveFile header (#1134, 2026-12-08).**

`base::curves::CCurveResource` was CAsset plus `pad_0x58[0x10]`. Both members in the pad are now laid out, and the pad is gone. They are two new rows in `data/class_members.csv` and one in `data/class_member_types.csv`, and `include/reflected/base/curves/CCurveResource.h` is regenerated from them.

**This builds on #1128 (CAnimationResource).** That pull request adds `base::IBuffer`, which this one reuses, and this branch contains it. Merge #1128 first. Once it is in `main`, this pull request's own diff is:
- `include/base/curves/CurveFile.h`;
- the CCurveResource rows in `data/class_members.csv`;
- the `CurveFile*` row in `data/class_member_types.csv`, and the `IBuffer` row's note, which now names this class too;
- two rows in `data/documented_unknowns.csv`;
- the regenerated header.

**One new hand-written header:** `base::curves::CurveFile` (`include/base/curves/CurveFile.h`) is the header of a `.bcurv` file in memory.
- Its name is inferred: no reflection entry, RTTI or string names it, and mercury-engine-data-structures has no reader for the format.
- Its first two words are **documented unknowns**, with two new rows in `data/documented_unknowns.csv`.

No code changes, and no function's bytes change. The census is below.

### base::curves::CCurveResource

| Offset | Type | Outcome | Readers and writers |
|---|---|---|---|
| 0x58 | `std::unique_ptr<base::IBuffer>` `file_buffer` | inferred | **Set to null** by refl_Construct (`fn_7100029ea8`).<br>**The load** (virtual slot 4, `fn_7100029cbc`) has the file registry load the file (format tag 0x56, alignment 0x80). It puts the new buffer here and deletes the old one through slot 1.<br>**Emptied and deleted** by slot 5 (`fn_7100029d90`) and by the destructors (`fn_7100029de4`, `fn_7100029e2c`), in the order `std::unique_ptr::reset` uses.<br>**Read** only by the load, which takes the buffer's contents (slot 7) into `curves`.<br>The same member as CAnimationResource's `file_buffer` (#1128). |
| 0x60 | `base::curves::CurveFile*` `curves` | inferred | **Set to null** by refl_Construct. **Set** by the load to the new buffer's contents. **Cleared** by slot 5.<br>**Read** through a curve resource found by its class: `fn_710009d50c` against the getter `fn_7100029a50`. Besides the class's own functions, the getter's only callers are the two below and the factory `fn_7100020ac0`.<ul><li>Unit 2181's record keeps a curve resource at its +0x58 (`fn_7100c7ab58`). Its fifteen samplers (`fn_7100c79a80` and siblings, `src/game_aca57c/fn_7100c79a80.cpp`) evaluate each of `curve_count` curves at one value (`fn_7100027910`).</li><li>CScorpiusAIComponent's `fn_7100695900` evaluates the first curve and, when `curve_count` is at least 2, the second.</li></ul> |

No sourced names: CCurveResource registers no fields (its `refl_AddFields` is empty).

### base::curves::CurveFile (new header)

| Offset | Type | Name | Outcome and evidence |
|---|---|---|---|
| 0x0 | `u32` | `field_0x0` | **Documented unknown.** The files in the game's packs that were looked at hold 1 here. No reader was found. |
| 0x4 | `u32` | `field_0x4` | **Documented unknown.** The files that were looked at hold a mask with one bit per curve: 0x7f with seven curves, 0x1f with five. No reader was found. |
| 0x8 | `u32` | `curve_count` | **Inferred.** The samplers loop to it; `fn_7100695900` compares it with 2, unsigned. |
| 0xc | `u32[]` | `curve_offsets` | **Inferred.** Curve *i* starts at `curve_offsets` plus `curve_offsets[i]` bytes: the samplers (`UnkOffsetTable::Get`) and `fn_7100695900` both add it that way. The files that were looked at agree: the first offset is 4 times the count. |

**What a curve is.** A curve's first word picks, by its low four bits, an evaluator from the table at 0x7101d4ee20 (`fn_7100027910`). The header leaves curves untyped; `CurveFile::Curve(i)` returns the address `fn_7100027910` takes.

The two documented unknowns describe file contents. To see them, a few `.bcurv` files from the packs were read locally with mercury-engine-data-structures' pkg reader: cutscene depth-of-field and blur curves. Nothing from them is committed beyond the two values described.

**CActorDef: lay out pad_0x60 (nine members; three flags stay placeholders) (#1136, 2026-12-08).**

`CActorDef` was `pad_0x60[0x70]` after `base::core::CDefinition` (CAsset's own members were cleared by #1101 and #1110). This lays out the pad from the constructor (`fn_7100254d6c`), the header read (`fn_7100256268`), the destructor and the class's readers: nine rows in `data/class_members.csv`, one new row in `data/class_member_types.csv` and a header of its own for the new member type (`include/game/ActorComponentDefVector.h`, which spells `CRntVector<CActorComponentDef*>`). `include/reflected/CActorDef.h` is regenerated from them; `include/reflected/CCharClass.h` changes only by `alignas(8)` on its own pad, which now follows a base whose last member is a `bool`. Code, function status and drafts are unchanged.

- Two names are mercury-engine-data-structures' (its bmsad header's `sub_actors` and the file's `components`): the reads store each straight into its member.
- Four names are inferred from their readers: `pooled`, `pool_size`, `name` and `loaded_at_startup`. The pool is named by the binary itself: the pool's actors are named from a `"pool#%s@%s%d"` format.
- Three flags keep placeholder names, `field_0x68`, `field_0x69` and `field_0x6a`. They were meant to be documented unknowns, but `tools/documented_unknowns.py --check` refuses any row for `CActorDef`: the generated `src/reflection/key_element_values_01.cpp` declares `CCutSceneDef::CActorDef`, a second type of the same short name, and the tool ties names by short name (see "What remains").

**This frees no function**: every `reflection-open` function CActorDef held is still held by those three placeholders. CCharClass's functions are also held by CCharClass's own `pad_0xd0`.

**CAnimationResource: lay out its members (file buffer, animation file, root motion track) (#1128, 2026-12-08).**

`base::animation::CAnimationResource` was CAsset plus `pad_0x58[0x18]`. All three members in the pad are now laid out, and the pad is gone. They are three new rows in `data/class_members.csv` and three in `data/class_member_types.csv`, and `include/reflected/base/animation/CAnimationResource.h` is regenerated from them.

Three new hand-written headers give the members their types. Each name is inferred, because no reflection entry, RTTI or string names any of them:

- **`base::IBuffer`** (`include/base/IBuffer.h`) is a block of bytes behind a virtual interface of nine slots.
  - Two classes implement it. `base::HeapBuffer` holds one block from an allocator. The file cache device's handle (vtable 0x7101a1af58) forwards each slot to the buffer it holds.
  - The file registry's load (slot 0x28 of `g_unk_7101d4b5a0`, `fn_7100087ecc`) gives the caller one of the two, depending on the device.
  - Slot 4 (`vf_0x20`) is a **documented unknown**, with a new row in `data/documented_unknowns.csv`.
- **`base::animation::AnimationFile`** (`include/base/animation/AnimationFile.h`) is the header of a `.bcskla` file in memory. The layout agrees with mercury-engine-data-structures' `BCSKLA_DREAD`.
- **`base::animation::AnimationTrack`** (`include/base/animation/AnimationTrack.h`) is one bone's track, 0x30 bytes, and `AnimationChannel` is one of its nine channels. The layout agrees with mercury-engine-data-structures' `BoneTrack_Dread`.

No code changes, and no function's bytes change. **10 functions move from `reflection-open` to `reflection-declared`**, the ones the pad held (census below; #1101 counted 10 CAnimationResource functions behind it).

### base::animation::CAnimationResource

| Offset | Type | Outcome | Readers and writers |
|---|---|---|---|
| 0x58 | `std::unique_ptr<base::IBuffer>` `file_buffer` | inferred | **Set to null** by refl_Construct (`fn_710000568c`).<br>**The load** (virtual slot 4, `fn_7100004db0`) has the registry load the file (format tag 10, alignment 0x80). It puts the new buffer here and deletes the one it replaces through slot 1.<br>**Emptied and deleted** by slot 5 (`fn_7100004ed0`) and by the destructors (`fn_7100004fcc`, `fn_7100005014`), in the order `std::unique_ptr::reset` uses.<br>**Read** only by the load, which takes the buffer's contents (slot 7) into `animation`. |
| 0x60 | `base::animation::AnimationFile*` `animation` | inferred | **Zeroed** by refl_Construct. **Set** by the load: cleared first, then the new buffer's contents.<br>**Read** by:<ul><li>slot 6 (`fn_7100004ef0`), which finds a bone's track and evaluates it at the given time times `frame_count` (`fn_7100012b60`);</li><li>slot 7 (`fn_7100004f50`), which reads `frame_count`;</li><li>CSkeletalAnimation's unit (tools/tu_map.py unit 21), through the resource it holds at its +0x8: `fn_7100013be4` applies every track to the skeleton's matrices, and `fn_7100013a4c` and `fn_7100013b6c` read `wrap_mode`.</li></ul> |
| 0x68 | `base::animation::AnimationTrack*` `root_motion_track` | inferred | **Zeroed** by refl_Construct.<br>**Set** by the load when the file has contents: the first track whose `bone_id` is the hash 0x6c164c71ad4ccaf4, or null. mercury-engine-data-structures' property names give that hash as `DC_RootMotion`.<br>**Read** only by slot 7 (`fn_7100004f50`). It evaluates the track between two times (`fn_7100012d6c`) and gives the identity matrix when the track is null. |

No sourced names: CAnimationResource registers no fields (its `refl_AddFields` is empty).

### base::animation::AnimationFile (new header)

| Offset | Type | Name | Evidence |
|---|---|---|---|
| 0x0 | `char[4]` | `magic` | "MANM" in mercury-engine-data-structures; no reader in main was looked for |
| 0x4 | `u16`, `u8`, `u8` | `version_major`, `version_minor`, `version_patch` | mercury-engine-data-structures' VersionAdapter (1.10.0) |
| 0x8 | `s32` | `wrap_mode` | **Inferred.** `fn_7100013b6c` passes it as the mode of `fn_7100027990`: 0 clamps, 1 wraps, 2 reflects (`src/game/UnkTU34/UnkTU34_Range_ovb0211.cpp`). `fn_7100013a4c` reports an animation whose mode is not 0 as never finished. mercury-engine-data-structures leaves this word unnamed ("possibly looping"). |
| 0xc | `f32` | `frame_count` | `fn_7100004ef0` and `fn_7100004f50` multiply the time they are given by it; mercury-engine-data-structures uses the same name |
| 0x10 | `s32` | `track_count` | compared as signed by `fn_7100004db0` and `fn_7100004ef0` |
| 0x18 | `AnimationTrack[]` | `tracks` | |

### base::animation::AnimationTrack (new header)

| Offset | Type | Name | Evidence |
|---|---|---|---|
| 0x0 | `u64` | `bone_id` | **The track's id.** `fn_7100004ef0` compares it with the id it is given. `fn_7100013be4` looks up the skeleton's matrix by it (`fn_7100015508`). |
| 0x8 | `u32` | `keyframed_channels` | **A bit per channel.** `EvaluateAnimTrackMatrixAtTime` (`fn_7100012b60`) picks each channel's evaluator by its bit, from the pair at 0x7101a19088. `fn_7100004d9c` reads a constant, and `fn_7100004da4` evaluates keyframes at `channels` plus the offset. |
| 0xc | `AnimationChannel[9]` | `channels` | **A union** of `f32 value` and `u32 keyframes_offset`. In order: translation, rotation angles, scale. |

### base::IBuffer (new header)

| Slot | Name | Evidence (base::HeapBuffer's implementation) |
|---|---|---|
| 0, 1 | destructors | |
| 2 | `IsAllocated` | `fn_7100081278` |
| 3 | `Free` | `fn_71000811e0` |
| 4 | `vf_0x20` | **Documented unknown.** HeapBuffer's (`fn_7100081288`) stores 3 into a value of more than 16 bytes returned in memory; the handle forwards it. No caller was found (search below). |
| 5 | `Contents` | `fn_7100081294` |
| 6 | `Size` | `fn_710008129c` |
| 7 | `MutableContents` | `fn_71000812a4`, used by the resource loads |
| 8 | `Resize` | `fn_7100081214` |

**`HeapBuffer` and the cache handle are not yet folded onto `IBuffer`.** `base/HeapBuffer.h` and `base/UnkHandle.h` still declare them on their own, without a base. `base/HeapBuffer.h` keeps its own placeholder `vf_0x20`, and the tree's other spellings of the registry's out parameter (`base::HeapBuffer**` in `src/game/UnkTU56/UnkTU56_Open_l07c1ac.cpp`, `base::global::CRntFile::buffer`) stay as they are.

**GUI::CButton: lay out pad_0x251 as nine inferred members and one documented unknown (#1135, 2026-12-08).**

`GUI::CButton`'s unlaid bytes (`pad_0x251`, 0x251-0x2a1) become ten members: nine with inferred names and one documented unknown. The rows are in `data/class_members.csv`, `data/class_member_types.csv` and `data/documented_unknowns.csv`. `include/reflected/GUI/CButton.h` is regenerated from them. No function's bytes change.

One header move makes the 0x258 member typeable. `base::DeferredCallback<Arg>` (the callback a `base::DeferredSet` holds) moves out of `include/base/UnkCloneHelpers.h` and into `include/base/DeferredSet.h`, unchanged. `UnkCloneHelpers.h` already includes that header, so every user still sees it. The reflected header now includes `DeferredSet.h` and not the clone helpers.

CButton was the only holder of 74 `reflection-open` functions (refl_families, before), and it shares 86 more with its subclasses and other holders.

**lean-x: 3 matches, 1 proved minor, 16 drafts (one wave of 16) (#1130, 2026-12-08).**

Lean batch lean-x: one wave of 16 Opus `lean-worker` agents (budget 4 attempts, `--per-worker 5`, `--order nearest`, Ghidra on), run on spare capacity before the weekly reset at the owner's request. Queue: what lean-s left untried (19 small, 29 large), re-filtered against `origin/main` (status `U`, no row in `drafts/INDEX.csv`): all 48 kept. The wave took 20 of them; 28 stay queued in this run's state, untried.

**Matched (3, 1,404 bytes), landed in `src/`:**
- `0x71006afc28` (664 B), `CShakernautAIComponent_FindAim_l6afc28.cpp`, on attempt 2. The worker reached the aim struct's first member through a cast of its padding. That member is now a real `void* field_0x0`, in this file and in its sibling `CShakernautAIComponent_ScoreAngle_l6afec0.cpp`, which defines the same struct. Both still match.
- `0x7100a128f0` (564 B), `CSwifterSpawnGroupComponent_PlaceMembers_la128f0.cpp`, on attempt 4. An earlier text matched its bytes but called the `int` overload of `std::to_string` where the original calls the `unsigned` one; an unsigned counter fixed it, with no RELOC line.
- `0x7100148190` (220 B), `UnkTU140_DrawBox_l148190.cpp`. The declaration in `include/game/UnkTU140.h` was wrong: the function returns a bool and takes its fourth argument as a `u32` mode it compares with 1. The header now says so and the file includes it. Both callers pass the same constant, and `check.py` shows no regression.

**Proved minor (1, 400 bytes):** `0x7100aaef20`, `CPowerBombMovement_TraceEdges_laaef20.cpp`. Same instructions in another order: the zero-extension of the 16-bit mask is scheduled after the first shift, so two registers come out swapped. The permuter brought it from 11 differing instructions to 2 without a match. `equiv_test.py` says `proved` (symbolic). The table of twelve bomb points it shares with `CPowerBombMovement_Hit_laae780.cpp` is now declared once, in a new unit header `include/game/CPowerBombMovement.h`. `Hit` still matches.

**Drafts (16 filed, each with its best text and graded row):** `CBlendSpace1D` sample (the original duplicates the edge-case tails and its search loop is rotated), reflection ApplyRect (a `csel` against the fallback rect where ours branches), `CAbilityMultiLockon` CanLock (13 calls against 11; the original shares one call), `CBigFistAIComponent` CrazyTime (loops unrolled by 2 where the original unrolls by 4), `CBlackboard` ReadEntries (the original duplicates the key destroy), three `CChozoRobotSoldierAIComponent` functions (block layout; header layouts lack fields at +0x24/+0x28 of the tuning global and +0x2a0 of the manager), `CShotVariableSpeedLaunchConfig` Launch (min/max speed loaded into swapped registers), `IDisplayObjectTrack` Sample (the key-array address is computed early), `UnkTU140` DrawCircle (the original spills three values; its frame is 0x10 larger), `UnkTU234` Relocate (the node pointer is kept in a stack slot), `UnkTU2732` Get (an inline constructor's 60-entry loop is fully unrolled where the original unrolls it by 2), `UnkTU356` Expand and SidePoint, `UnkTU99` StartPath (75.6%; the sign-extension of the channel index is folded into each address).

**Cost:** API-equivalent $14.06 for 17 transcripts, $9.94 per matched KB on the stop line's figure (line $5.00; the wave was one `wave 16`, before the line applied, and no further wave was started). Workers alone: $11.92, $8.43 per matched KB. 71% was spent on jobs where nothing matched. Matches came on attempts 2, 3 and 4. 1 of 4 jobs with a reference match matched, against 2 of 16 without one.

**Kit notes:** prepare took about 6 minutes with Ghidra contexts for 48 functions. The brief told workers not to delete files, which overrides worker.md's step that removes a non-matching `src/` file. Every worker left its file in place, and `coord.py file` moved all of them to `drafts/` cleanly. A worker that restores its best text after its budget is spent leaves a text that was never graded in that form; filing graded it, and no grade differed. No `RECOVERED`, `REQUEUED` or `GAVE UP` lines. Gates on the merged tree: `check.py --update` (no REGRESSION, DUPLICATE, EQUIV, REFS or RELOC), `decl_check --strict`, `struct_check`, `fakematch --unset --strict`, `documented_unknowns --check`, `rename --check`, `name_check --strict`, `equiv_test --prune`, `drafts.py build-check`, `policy_check`, `gen_commands --check`, the port sweep and the tool tests.

**lean-z: 11 near-miss drafts matched (third retry tier) (#1131, 2026-12-08).**

Lean batch Z: a third tier of near-miss draft retries. The first part ran on spare capacity before the weekly reset (time, not cost per KB, was the constraint). The second part ran after the reset under the normal stop line.

**Queue.** lean-v's selection script with the bar lowered. A draft qualified when it was in `drafts/INDEX.csv` on `origin/main` and:
- its difference is `operations` or `conditions`;
- its similarity is 80% or more, or it differs by at most 20 instructions;
- it is up to 1,400 bytes;
- lean-r and lean-v did not queue it (lean-v, PR #1124, is not merged, so every address it queued is excluded);
- its note does not say "held";
- its cause is not a guard-static order or a declaration another file owns.

The pool was 151, and the 64 with the fewest differing instructions were queued. Opus `lean-worker`s, budget 4, `--per-worker 5`, `--order nearest`, Ghidra on.

**Part 1** (before the reset). One wave of 16 jobs covered 18 functions, and 8 matched.

**Part 2** (after the reset):
- The first wave of 8 jobs graded nothing. Merging `origin/main` had changed three verifier files (`tools/asmdiff.py`, `tools/check.py`, `tools/dread/inline_statics.py`), so `try.py` refused every job with `VERIFIER CHANGED` and no attempts were spent. Its ungraded texts were set aside under `build/`.
- The remaining 46 functions were prepared again on the new verifiers.
- Two waves ran: 24 functions attempted and 5 matched.
- The third wave stopped at the stop line ($8.50 per matched KB against $5.00), so 22 queued functions were not attempted.

**Matched and landed (11, 3,244 bytes).** All are byte matches, and each prior draft is retired. The run matched 12; `0x7100017948` is no longer credited here (below).
- `0x71003f9d0c` (UnkTU604, 476 B): written like the matched reference, with a separate pool struct and an inline `PushBack`.
- `0x7101191684` (UnkTU2727, 796 B): the slot switch lists cases 0, 1 and 2 and ends in `__builtin_unreachable()`, as its matched sibling does.
- `0x710115596c` (CFXComponent, 264 B): the index helper returns u64 with a u32 cast on a hit, as its sibling does; the struct names now follow the sibling's.
- `0x7100017948` (CAsset, 600 B): not credited to this PR. #1132 (the CAsset record unification) merged first and holds it as a match on the unified `AssetPathTable`/`AssetTypePaths` layouts. This branch kept main's file and dropped its own (`src/base/core/CAsset/CAsset_RecordMapReserve_l017948.cpp`). None of this branch's other files uses the old record types.
- `0x7100773284` (UnkTU1176, 284 B): typing the key as a pointer gives Clang's pointer-inequality branch weights, and with them the original's layout.
- `0x710006981c` (UnkTU42, 288 B): a walking destination pointer with a u32 counter gives the 32-bit loop compare.
- `0x71003cb720` (CAutsharpAIComponent, 324 B): uses the vector operators from `base/math/CVectorOps.h` instead of per-component math.
- `0x7100d35b14` (CBroadphaseObject, 208 B): its parameter list now follows the existing declaration.
- `0x7101230724` (UnkTU2772, 68 B): the lookup goes through an inline member helper that takes the reference as a pointer.
- `0x71012132e8` (UnkTU2772, 240 B): the header check is a single `||` condition written in the caller.
- `0x710092b68c` (CMeleeComponent, 108 B): the owner list is read as `base::FixedVector`, which gives the original's count check before the loop.
- `0x7100b00d5c` (CDeleteSlotButton, 188 B): the main menu's entries are a flat array of four per save slot, reached through an inline accessor.

**Held (1).** `0x7100543484` (UnkTU811, 612 B) is a byte match, but `check.py` found 5 unchecked relocations above its ceiling (0). Kind: the guard and the static of an inline helper, `GameManagerIdTable()::s_table`. The ceiling was not raised, so the match sits in `drafts/` as `match` with that note. Its text also reaches an id-table slot as `pad_0x18f8 + (0x1978 - 0x18f8)`, because `UnkGameManagerIdTable` has no member there; a `field_0x1978` member would read better.

**Improved drafts (12).** Each was refiled with its better text:

| Function | Before | After |
|---|---|---|
| `0x71010ce104` | 95.3% | 96.0% |
| `0x71010cde34` | 95.3% | 96.0% |
| `0x71010c9c34` | 95.3% | 96.0% |
| `0x71011933cc` | 71.9% | 77.2% |
| `0x71000fc18c` | 95.7% | 99.3% |
| `0x71000fc3c0` | 94.4% | 99.1% |
| `0x71002a2160` | 87.6% | 93.3% |
| `0x710002dedc` | 58.5% | 73.2% |
| `0x71000cef84` | 14.3% | 42.9% |
| `0x7100b19584` | 14.3% | 38.1% |
| `0x7100121ac4` | 8.7% | 17.4% |
| `0x7100c0b2f0` | 13.0% | 17.4% |

`0x71010c9c34` was refiled by hand from the worker's best text, since filing had kept the older draft.

**Kinds of difference that did not close:**
- **The at-most-ten loop counter** (`0x71010ce104`, `0x71010c9c34`, `0x71010cde34`, `0x7100f12c90`). Clang rewrites the exit test as an add, then a compare with 10 (LFTR); the original compares with 8 before the add.
- **The data pointer of an erase loop** (`0x71003edc30`, `0x71000cb7ac`, `0x71000cef84`, `0x7100121ac4`, `0x7100c0b2f0`, `0x7100b19584`, `0x7100b17dac`, `0x71002cb9e0`). The original loads it before the loop and again in the latch; ours loads it once, at the loop top.
- **The guard bit** (`0x71000fd308`, `0x7100100170`, `0x71000fc18c`, `0x71000fc3c0`). The queue-off flag is tested with `tbz` and the return block first; a `u8 != 0` test gives `cbz`.
- **Others:**
  - an index shifted and then masked (`0x710075ed10`, `0x7100667c84`);
  - a negate kept apart from its multiply (`0x710015c020`);
  - a compare order (`0x7100fce18c`, `0x71007d5cb4`, `0x710122faa0`);
  - a tested stored byte (`0x71001f9e8c`);
  - a separate flag folded away (`0x710088af9c`);
  - a twice-stored reference count (`0x71011933cc`);
  - a barrier-only prior draft (`0x7100b4c684`).

**Declarations.**
- `decl_plan`/`hub_migrate` moved five shared callee declarations into unit headers: `fn_7101157dbc` (CFXComponent.h), `fn_7101192390` (UnkTU2727.h), `fn_7101213640` (UnkTU2772.h), `fn_7100df71d4` (UnkTU2553.h) and `fn_71002e288c` (animtree/CBoneControl.h).
- `g_unk_71729f01e8` (the "OnDeleteGame" sound event) is now declared once, in `game/sound/SGUISoundEventsSelector.h`, beside its siblings.
- A worker noted that `UnkRecord80` in the two `CAsset` files differs from the byte-array one in `include/game/UnkRecord80.h`. The clash predates this branch, and `struct_check` passes.

**Cost** (API-equivalent):

| | Jobs | Cost | Per matched KB | Notes |
|---|---|---|---|---|
| Part 1 | 17 | $11.47 | $3.62 | coordinator $3.09 |
| Part 2 | 16 | $10.10 | $8.50 | stop line; 78% on jobs with no match |

The refused wave's 8 jobs are not in either figure.

Over the 3,244 bytes credited here, both parts come to $6.65 per KB. 49 graded attempts in part 1; matches came on attempts 1 to 4.

**Kit notes.**
- No `RECOVERED`, `REQUEUED` or `GAVE UP` lines.
- Lesson: merging `origin/main` between waves can change a verifier file and void every later job. Land the run's matches before such a merge, or prepare again right after it.
- Workers were told never to delete files, which overrides `worker.md`'s step of deleting a non-matching `src/` file. They left their best text in place, and `coord.py file` moved it, as intended.

**Gates on the merged tree.**
- `check.py --update`: no REGRESSION, DUPLICATE, REFS, RELOC or UNCHECKED line (once the held match was moved out); the 8 `EQUIV-UNJUDGED` warnings are about functions this branch does not touch.
- `decl_check --strict`: PASS.
- `struct_check`: PASS.
- `fakematch --unset --strict`: clean.
- `documented_unknowns --check`, `rename --check`, `gen_commands --check`, `policy_check`: clean.
- `equiv_test --prune`: nothing to remove.
- Tool tests: pass (2589).
- `drafts.py build-check --base origin/main`: breaks 0 drafts, and 0 new drafts fail to build (40 fail on both sides).

**lean-y: file 21 drafts from one wave of 16 Opus workers (no matches) (#1127, 2026-12-08).**

lean-y: one wave of 16 Opus `lean-worker` agents (budget 4, `--per-worker 5`, `--order nearest`, Ghidra on) on the 21 functions of lean-p's queue that neither lean-p nor lean-t attempted. Before the run they were re-filtered against `origin/main`: all 21 were still status `U` with no `drafts/INDEX.csv` row. The owner asked for one wide wave to use spare capacity before the weekly reset, so there was no pilot and no second round.

**Result: 0 of 21 matched. All 21 are filed as drafts** under `drafts/game/...` with graded rows in `drafts/INDEX.csv`. None were registers-only, so the permuter, `equiv_test.py` and promotion had nothing to work on. All 21 are large (1048 to 1356 bytes), and only 2 had a reference match.

Best grades: 7100126550 (2D segment closest points) 62%, 7100162530 (instanced vertex layout bind) 46%, 710113e31c (CGrabComponent carry) 48%, 710012f260 (moving circle against segment) 33%. Each of the rest is at 30% or below.

The recorded differences, by kind:
- **Stack frame size or slot sharing:** 710094d75c, 710038c8c0, 71007061e0, 710096ac48, 7100127fc0, 71005c6458, 710051ade4, 7100e907e4.
- **Duplicated tails:** the original repeats calls or stores that our build shares. 71009c6220 and 71009c5d6c (21 calls against 18), 7100719e40.
- **Branch and block layout:** 7100ece124, 7100652f9c, 710037dbc8.
- **Instruction count and scheduling:** 71001ba374, 710096f2b8, 7100126550, 710012f260, 7100162530 (a stride value goes through w8 and then a mov).

A worker's last graded text is filed even where an earlier attempt scored higher, because the later one was closer in shape. This applies to 710051bb04, 71007061e0, 710096f2b8 and 7100e907e4.

**Leads for the next attempt:**
- 71009c6220 and 71009c5d6c are the same function with three constants or callees swapped. try.py reports strict aliasing taking each from 15.6% to 56.8%, so one local probably explains a large part of the gap.
- 710051ade4 calls 710051bb04. The two drafts describe the same list and target types under different forward-declared names, and should share them once either one lands.
- 710038c8c0 reads the id-table slot at +0x10c0 through `UnkGameManagerIdTable`'s padding. That slot needs a real member before the function can land.
- 7100ece124 passes a pointer as the 4th argument of `CShotManager_StartExplosionEffect`, but the definition in `src/game/CShotManager/CTunableShotManager/` declares that parameter as `u32`. The existing declaration is likely wrong. It was not changed here.

**Cost (API-equivalent, `usage.py`):** $20.12 in all, of which $18.66 was the 16 workers and $1.46 the coordinator. Nothing matched, so all of it went to jobs without a match and there is no per-KB figure. 82 attempts were graded.

**Kit notes:**
- The run told workers to leave a non-matching file in `src/`, which conflicts with worker.md's "move to drafts and delete the src file". Some workers therefore wrote no `build/lean/drafts/` copy. `coord.py file` filed every one from the file left in `src/` and left `src/` clean.
- There were no `RECOVERED`, `REQUEUED` or `GAVE UP` lines.
- The earlier kit state was set aside as `build/lean-t-w2`.

**Gates:** all pass.
- `check.py --update`: no REGRESSION, DUPLICATE, REFS or RELOC lines, and no data changes. The 8 EQUIV-UNJUDGED warnings are already on main.
- Also passed: `decl_check --strict`, `struct_check`, `fakematch --unset --strict`, `documented_unknowns --check`, `rename --check`, `policy_check`, `gen_commands --check`, `equiv_test --prune` (0 rows) and the tool tests (2575 OK).
- `drafts.py build-check`: all 21 new drafts compile. The 40 drafts that fail are already on main.

**lean-v: second round of near-miss draft retries (9 matches, 2 proved minors) (#1124, 2026-12-08).**

Lean batch **lean-v**: a second round of retries of near-miss drafts. The queue was drafts with status U and kind `operations` that were at least 90% similar or had at most 12 differing instructions, up to 1,400 bytes. It left out what lean-r attempted, held rows, drafts whose note puts the cause in guard-static .bss order or in a declaration another file owns, and the 27 drafts batch W takes. The pool was 57 functions; the best 48, ranked by fewest differing instructions then size, were queued (`--order nearest`). Each worker started from the prior draft. Settings: Opus workers, budget 4, up to 5 functions per worker, Ghidra on, six waves.

Pilot: 6 of the first 16 matched, so the run went on. In all, workers matched 17 of the 48 functions. 9 of those 17 land.

### Landed

- **9 byte matches** (5,364 bytes): 0x710050c698 (CEmmyGrabSamusAttack Update), 0x710057d858 (CFulmiteBellyMineAIComponent Bounce), 0x7100136f38 (CTunable JoinIds), 0x710064b0b4 (CQuetzoaAIComponent PathPoint), 0x7100d47434 (unit 2506 Erase), 0x71005bfb88 (Hydrogiga Defeat), 0x710062e3bc (CObsydomithonAIComponent Turn), and 0x71009eaf78 and 0x71009e6684 (unit 1501 MotionClear and LedgeProbe). 0x71005bfb88 reaches the game manager's message queue through the byte-offset form that its sibling Defeat sources already use: the manager's header has no field there.
- **2 proved minors** (752 bytes). The permuter did not match either. `equiv_test.py` then gave both the verdict `proved`, and they landed as `NON_MATCHING(minor)`:
  - 0x710089f390 (CCharClassSteamJetComponent Box): one register, proved by the renaming walk.
  - 0x7100cc6320 (CCharClassLogicSoundEvent Fire): argument setup order, proved symbolically.
The 17 worker matches came 5 on the first attempt, 6 on the second, 2 on the third and 4 on the fourth. What fixed them was mostly one of these:
- a load order set by reading a field into a local first;
- stack slots set by which locals are temporaries;
- an existing shared helper (`FindStateById`, `MlogMessage`, `UnkGroupArray`) used in place of a local copy;
- a condition placed in a small inline helper, which gives the original's `fcsel` sense.

### Matched but held in drafts

**Held on unchecked relocations.** These four are held because check.py found unchecked relocations. The reloc ceiling was not raised for any of them.

- **0x7100436004** (CChozoCommanderKiStrikeAttack Place): 6 GOT relocations. Kind: the guard and static of the inline template `refl_GetStrIdTable<...>()`, and that table's destructor (a template instance).
- **0x7100984928** (unit 1454 Approach): 23 GOT relocations. Kind: the statics and guards of the inline helpers `UnkAll_SpitSend()`, `UnkNone_SpitSend()` and `GameManagerIdTable()`. It also matches only as a `switch` on a bool.
- **0x7100c12c00** (CCharClassCooldownXBossDamageShapesTrack SplitIds): 3 GOT relocations. Kind: the static and guard of the inline helper `base::global::EnsureStringPool()`.
- **0x710120ff8c** (unit 2772 TypeToValue): 1 section relocation. Kind: its own jump table, the lookup table its `switch` compiles to. try.py compares only instructions, so the table's three values were compared with the original's by hand. They agree.

**Held on declarations.** These four are held on declarations another file owns.

- **0x71004df920** (CDaivoAIComponent Probe): the original passes three pointers to fn_71004e05d8, setting x2 at both calls. Its definition in `CDaivoSwarmControllerComponent_Swarm_ovb0012.cpp` takes two.
- **0x7100011760** (unit 15 DestroyCallbacks): it needs `g_unk_7101d4d0f0` as an array of two `std::function`. `UnkTU16_Curve_ovb0225.cpp` declares it as `UnkCurveEntry_b0225[]`, and with that unbounded type the code differs.
- **0x71006935a4** (CScorpiusAIComponent Finish): it matches as `(self, bool, bool)`. `include/game/CScorpiusAIComponent.h` declares `(UnkScorpiusAI_l697ce0*, s32, bool)`, and the worker's tries with the header's form changed the code at entry.
- **0x7100983970** (unit 1454 YawMatrix): it matches as `(target, f32, bool)` with a target that has fields at 0x0 and 0xb8. Its caller `UnkTU1454_Turn_l98475c.cpp` declares `(UnkTurnTarget_l98475c*, bool, f32)`, and the two target types need one shared layout.

### What did not match, and why

27 functions did not match. The causes that recur:

- **A post- or pre-indexed store** folded where the original keeps a separate `add`: 0x7100edc6ac, 0x7100edc93c, 0x710112f368, 0x7100c8f200.
- **An inverted `fcsel` or branch condition** (`gt` or `le` against the original's `hi` or `ls`): 0x710119a3d0, 0x7100f047c8, 0x710032f35c, 0x71009a2b98 (one `b.le` against `b.ls`) and 0x7100007198.
- **Stack-slot sharing:** 0x71009f81d8, 0x7100a44074, 0x71004d35b0.
- **Guard-static .bss layout**, where another of the unit's statics sits between a guard and its object: 0x71006619f8, 0x7100b6575c, 0x7100d8db30. Their old notes did not name it.
- **Instruction order only:** 0x71008e8d90 and 0x71008e6a5c, where the light-data load is scheduled among the clamps.
- **Others:**
  - 0x710097e088: a byte-count loop.
  - 0x71001b1a30: an address held in a register against recomputed at the join.
  - 0x71002c58cc: `sub`+`cbnz` against `subs`+`b.hs`.
  - 0x710118977c: a missing zero-extend.
  - 0x7100b7c598: an extra `and` before a compare.
  - 0x710010790c: unaligned store split.
  - 0x710089a7c0: the callee's `WeakHandle**` parameter merges two addresses.
  - 0x710064cc30: cross-product operand order.
  - 0x71006a8760: integer against float stores.
  - 0x71009b9aec: index width in an inlined map add.
  - 0x710007ca94: a hoisted address.
  - 0x71005f535c: switch-case fadd placement.

Filing kept the older draft wherever it graded at least as high. Newer, better drafts were filed for:
- 0x710064cc30 (96.8%), 0x7100a44074 (95.6%), 0x71002c58cc (98.9%) and 0x71009a2b98 (97.6%);
- 0x7100d8db30 (97.5%), whose note now names the static layout;
- 0x710119a3d0 (89.3%).

### Fixes to existing files

- `include/game/CEmmyGrabSamusAttack.h` now holds the one declaration of `CEmmyGrabSamusAttack_UpdateEffectsFromCountdown`. The match and `UnkStateMachineSetA3_b61.cpp` dropped their local copies.
- `hub_migrate.py` moved five shared declarations into unit headers: `CCharClassBaseTriggerComponent.h`, `CEmmyGrabSamusAttack.h`, `CObsydomithonAIComponent.h` and `UnkTU437.h`.
- The CCharClassLogicSoundEvent Fire source now defines `UnkSoundEventRef_lcc6788` with the same text as `fn_7100cc6788.cpp`, so struct_check counts one definition.

### Gates (on the tree merged with origin/main)

- `check.py --update`: no REGRESSION, DUPLICATE, EQUIV, REFS or hand-written RELOC line. Unchecked relocations are at the ceiling (12,620 hand-written). The first run listed 4 matches above it; those are the 4 held on relocations above. The EQUIV-UNJUDGED warnings are for 8 minors already on main.
- `decl_check --strict` and `struct_check`: PASS against origin/main.
- `fakematch --unset --strict`: clean. The only reads it lists are the 5 already marked as the original's own.
- `fakematch --list` on the changed files: only the offset form in 0x71005bfb88 (above).
- `documented_unknowns --check`, `rename --check`, `policy_check` and `gen_commands --check`: pass.
- `equiv_test --prune`: no rows to take out.
- Tool tests: 2,575 OK.
- `drafts.py build-check`: 40 drafts do not build, the same 40 lean-r reported. None is a file this branch touches.

### Cost

$31.49 API-equivalent in all: workers $23.92 over 44 jobs, coordinator $7.57. The median start was 8,184 tokens. 58% ($18.23) went on jobs that matched nothing.

- **The kit's stop-line figure: $4.11 per matched KB.** That is below the $5.00 line. The kit counts the 13 matches `land` staged (7.7 KB).
- **What lands is less:** 4 of those 13 were then held on relocations. Per KB that lands the cost is $5.87 for the 9 byte matches (5,364 bytes) and $5.15 counting the 2 proved minors (6,116 bytes).

The run used no `--past-stop-line`. Six waves were started, the last at 06:49 ET.

Recommendation: run a guard-static check (`check.py`'s UNCHECKED test) before landing, so that matches held on relocations are seen at the land step. All 8 holds here came from two causes: unchecked relocations and another file's declarations.

### Kit notes

- The brief's "never delete files" overrides worker.md's step that removes a non-matching file from `src/`. Every worker left its file in place, and some first tried to delete and were refused. `coord.py file` moved them all out of `src/`, so nothing was lost. worker.md could say that filing does this.
- On a tie, filing keeps the older draft. That happened for 14 functions here, as lean-r noted.
- The selection's text filter for guard-static .bss order caught one draft. Three more misses had that cause without a note saying so.
- No RECOVERED, REQUEUED or GAVE UP lines appeared.

**Move the asset path records onto AssetPathTable and AssetTypePaths (#1132, 2026-12-08).**

Follow-on to #1110. The remaining code for `base::core::AssetPathTable` and `base::core::AssetTypePaths` now uses those two types. Their functions are declared once in the two headers. The placeholder layouts and the casts they needed are gone.

### Shared templates: only new members, nothing existing changed

- **`CRntVector`**: a constructor `CRntVector(SettingsOf, const CRntVector&)`. It builds an empty vector that takes the other vector's step, growth flag, allocation flags and allocator. A copy whose reserve is out of line starts this way.
- **`CFilePathStrId`**: `MoveConstruct(slot, other)`, the same as `CStrId`'s. It takes the id into storage that holds no id yet and leaves the other one empty.
- **`AssetTypePaths`**: `MoveConstruct(slot, other)`, the record's move. Each member is moved in turn. The table's dictionary uses it when it relocates its records.
- **`UnkResPathVec`** now derives from `CRntVector<CFilePathStrId>`. The layout is the same, and `field_0x14` is now the base's `grow_on_access`. `fn_7100018450` (the list's out-of-line reserve) now takes `CRntVector<CFilePathStrId>*`. Every existing caller converts to that without a cast, and the cast in `src/base/UnkStrIdPathPair.cpp` is gone.

No destructor was added to `CRntSmallDictionary`. Its users across the tree, generated code included, rely on it having none. Each owner destroys its dictionaries explicitly, as before.

### Files moved onto the real types

| File | Now typed on | Functions |
|---|---|---|
| `src/base/core/CAsset/CAsset_Records_ovb0129.cpp` | `AssetTypePaths`; the asset body's +0x18 is an `AssetPathTable` | `fn_7100017ba0` (the record's copy; the list is copied with the out-of-line reserve, written as a local helper) and `fn_7100016f88` match. `fn_71000171a0` is unchanged. |
| `src/base/UnkAssetRecordMap.cpp` | `AssetTypePaths` | `fn_7100017ce8` (the record's destructor) **now matches; it was `m`**. The two dictionaries are destroyed in the function body. A shared helper is not inlined at this size, and written out this way the order difference is also gone. |
| `src/base/core/CAsset/CAsset_RecordMapShrink_b49.cpp` | `CRntSmallDictionary<CStrId, AssetTypePaths>` | `fn_710001871c` matches. |
| `src/base/core/CAsset/fn_7100017948.cpp` (promoted from `drafts/`) | the same dictionary | `fn_7100017948` (the reserve) **now matches; it was `U`, a draft at 99.3%**. The key loop walks the new array with a pointer, not an index. |
| `src/base/core/CAsset/fn_7100018558.cpp` | the same dictionary; the shared `Assign` template now takes the dictionary type | `fn_7100018558` and `fn_710025ff90` match. |
| `src/base/core/CAsset/UnkIdRecordMapCopy_b45.cpp` | `AssetPathTable`, `CRntSmallDictionary<CFilePathStrId, AssetID>`, `base::core::CAsset` | `fn_7100016cfc`, `fn_710001810c` and `CAsset_MoveAssign` match. `CAsset_MoveAssign` is now written on `CAsset` itself: `ref_count`, `reloading`, `asset_id`, `paths` and `fallback_paths`. |
| `src/base/core/CAsset/fn_7100018244.cpp` | `CRntSmallDictionary<CFilePathStrId, AssetID>` | `fn_7100018244` matches, now without its local id types or its casts. |
| `src/game/UnkTU88/fn_71000ebad4.cpp` | the registry's +0x118 is an `AssetPathTable` | `fn_71000ebad4` matches. |

### Removed

These placeholders are gone:

- `UnkRecord80`, the three local definitions and the forward declaration in `include/base/core/CAsset.h`.
- `UnkIdMap`, `UnkAssetRecordMap_b0129`, `UnkIdRecordMapWithPath_b45a1`, `UnkRecord80Bytes_b45a1` and `UnkAssetRecordHolder_b45a1`.
- `UnkRecord80Slot_l0ebad4` and the id types local to `fn_7100018244`.
- `include/base/UnkPathIdPairMap_b45a1.h`, which nothing uses now.

`include/game/UnkRecord80.h` stays: it is an unrelated record used by three other files.

### Other edits for the new types

- **`UnkResPathVec` users.** `src/base/UnkResRegistry.cpp` (its copy constructor uses the new constructor), `src/base/reflection/UnkUnit83/UnkStrIdVecCopy_b60.cpp` and `src/game/msapi/res/CRenderRes/CRenderRes_Data_ovb0076.cpp` (they use `grow_on_access` now). Two `Insert` instantiations name the base vector type, in `src/base/reflection/UnkIdVecInsert_b58.cpp` and `src/game/UnkTU83/UnkTU83_VectorIds_ovb0174.cpp`.
- **`data/documented_unknowns.csv`.** The `AssetTypePaths::field_0x28` row now lists the three files that reach it through a typed variable: the header's move, the destructor and the copy. Each one only moves, destroys or copies it, as the row already says.

### Still on their own spelling

- `fn_71000171a0`'s asset layout. It reads the load request's +0x8 as a word (`base::UnkLoadRequest::field_0x8`). Typing that word means changing that class.
- `fn_7100016f88` keeps a local asset body type, because it stores the vtable pointer itself.
- The drafts that #1110 listed are untouched, apart from the reserve that was promoted: `drafts/game/UnkTU25/fn_710001ab7c.cpp`, `fn_710001b12c.cpp`, the `CModelUpdaterComponent` draft `fn_7101171a08`, `CAsset_Resolve_l0173e0` and `UnkTU88_Resolve_l0ea448`. They still compile on their own local declarations.

**Five held byte matches on inline-helper and own local statics (#1125, 2026-12-08).**

Lands five byte matches held in `drafts/` on unchecked relocations.

Inline-helper statics (standing approval of 2026-12-04):
- `0x7100435da8` (CChozoCommanderKiStrikeAttack, 604 bytes): 8 sites, the statics and guards of `UnkAll_SpitSend` and `UnkNone_SpitSend`, each listed in `data/inline_statics.csv`.

A function's own local static and its guard (owner's approval of 2026-12-08, on per-site checks):
- `0x710046534c` (CChozoRobotSoldierCannonShotAttack, 504 bytes): 4 sites, `s_init`.
- `0x710050b928` (CEmmyGrabSamusAttack, 1,000 bytes): 8 sites, `s_character` and `s_emmy_grab`.
- `0x71005c3160` (UnkTU883, 372 bytes): 4 sites, `s_rail`.
- `0x71010885d0` (UnkTU2666, 736 bytes): 4 sites, `s_official`.

For each own-static site: the symbol is local to the object, the address the original encodes is in `.bss`, the guard sits 8 bytes after its static, and no source, header, draft or data file names either address. The hand-written ceiling in `data/reloc_ceiling.csv` rises by 28.

**lean-w2: permuter-closer draft retries, the 15 lean-w did not attempt (#1129, 2026-12-08).**

Lean batch **lean-w2**: the 15 permuter-closer drafts that batch lean-w (#1123) stopped before attempting. The settings were the same as lean-w: Opus workers, budget 4, prior draft in context, `--order nearest`, Ghidra on. Each job prompt named the sweep's closer text as a hint about which declaration order or expression form moves the registers. It was not text to keep, and no steering forms were allowed. All 15 ran in one wave of 14 jobs, with no pilot rule (owner's override for this run, to use spare capacity before the weekly reset). The 12 functions lean-w attempted are left alone.

Of the 15: **2 matched, 1 proved, 1 landed as a match, 1 match held.**

### Landed

- **0x7100003480** (CAnimationBlendSkeletonTransformer unit, 156 bytes), byte match. The prior draft cleared the state and then freed only two of its three growable arrays. The original clears all three and then releases each one, last array first, the way member destructors run. The release of the third array compiles to nothing, but writing it makes the compiler reload the field the way the original does. The permuter's hint swapped the two frees, which changes behaviour, so the worker did not use it.
- **0x7100ab0ab0** (CPowerBombMovement Update, 1,324 bytes), `NON_MATCHING(minor)`, **proved** by `equiv_test.py` (symbolic). One readable change from the hint moved it from 97.0% to 99.4%: the parasite's actor pointer is read after the owner's position is loaded. The one difference left is two constant moves in swapped order before a virtual call.

### Matched but held in drafts

- **0x7100a6ce48** (CAccessPointComponent destructor, 1,380 bytes). It matched on attempt 2. The fix was to clear the state delegates from the highest field down, with a `Clear()` helper. It is held because of **1 unchecked relocation**. Kind: a template instance call, `base::DeferredSet<UnkClone_fn_7100a73fd0>::Remove`, declared `extern template`. The reloc ceiling was not raised. Its draft row says so.

### What did not match, and why

`equiv_test.py` gave these verdicts on each registers-or-order text:

- **tested** (emulator only; the proof was refused):
  - 0x71010ed044: 92.6%, the order of two memsets. The symbolic proof was refused on the stores after the last call.
  - 0x71005cf514: 97.8%. Two independent fadds are swapped, and so are the operands of one fmul. The renaming walk was not proved.
  - 0x710097c53c: 93.7%, up from 90.6%. The y product now comes first. The symbolic proof was refused because a load moved.
  - 0x71000f37e8: 92.5%, up from 84.9%, a store order. The symbolic proof was refused on a `movi` the proof does not model.
- **inconclusive** (not enough coverage):
  - 0x71003de8b8: 98.3%, x8/x9 swapped; 60% covered.
  - 0x71007e35fc: 97.1%, up from 94.1%, x21/x22 swapped; one branch went only one way.
  - 0x7100428d50: 99.2%, up from 97.5%, one argument move scheduled late; 92% covered.
  - 0x710074c390: 98.9%, one value in s1 instead of s0; 85% covered.
  - 0x7100543cd0: 98.4%, up from 97.1%, a division order and an s9/s10 swap; 62% covered.
- **fail**: 0x7100558bcc. The existing draft, which filing kept at the same 93.8%, passes a different argument to one call. The worker's new text drops the old draft's union and offset casts, but it scored no higher, so filing kept the old one.
- **0x7100a1fa98**: 99.1%, up from 98.1%, registers or order. The worker's last graded attempt was `operations`, so the coordinator filed its best text, the one graded `registers`. The tolerance-check compares still differ, so no proof was tried.
- **0x710096b334**: the worker's readable texts reached 53.7% at best (`operations`). The prior draft gets its 98.1% from a `__builtin_memcpy` through `u32`, which the rules forbid. Filing kept the prior draft.

The permuter, run again on the 8 registers-only drafts, matched none and brought none closer (1,500 tries each).

### Gates (on the tree merged with origin/main)

- `check.py --update`: no REGRESSION, DUPLICATE, REFS or hand-written RELOC line. Unchecked relocations are at the ceiling (12620). The EQUIV-UNJUDGED warnings come from main, not this branch.
- `decl_check --strict` and `struct_check`: PASS against origin/main.
- `fakematch --unset --strict`: clean. `fakematch --list`: none on the new files.
- `documented_unknowns --check`, `rename --check`, `policy_check` and `gen_commands --check`: pass.
- `equiv_test --prune`: 0 rows to remove.
- `drafts.py build-check --base origin/main`: breaks 0. The 40 drafts that do not build are the same on both sides.
- Tool tests: all 2,575 pass.

### Cost

$10.97 API-equivalent, or $7.31 per matched KB by the kit's count. That count includes the held 0x7100a6ce48. It is above the $5.00 stop line, but this run was one wave by the owner's override and never met the line. Workers alone came to $7.58 ($5.05/KB). Coordinator overhead was $3.39. $6.75 (62%) went on jobs that matched nothing. There were 14 worker jobs and 46 graded attempts. The median start was 8,316 tokens. Both matches came on attempt 2.

### Kit notes

- **Earlier run state.** lean-w's `build/lean` state was renamed to `build/lean-w-state` before `prepare.py`. The kit still has no command for this.
- **Leftover src files.** Under the no-delete rule, workers left their non-matching `src/` files in place, and `coord.py file` removed them.
- **The worker's best text.** For a worker whose last graded text was worse in kind than its best, `file` grades the `src/` file. That is the last text, not the best one. The coordinator put the best text back for 0x7100a1fa98 by hand.
- One worker tried a `git rm --cached` once. The permission system denied it, and nothing changed.
- No RECOVERED, REQUEUED or GAVE UP lines appeared.

**Component kind-id helpers in a header; parked static drafts use the shared helpers (#1126, 2026-12-08).**

Follows up the six byte matches #1125 left in drafts because a per-site check of their relocations failed. All six still byte-match; none lands yet, because every one still has references `check.py` cannot resolve (UNCHECKED, over a ceiling of 0). Raising a ceiling is the coordinator's decision, so they stay in `drafts/` with updated notes.

### Source fixes

- **`include/game/ComponentKinds.h` (new).** The 32 `Kind_<NAME>()` helpers (a component kind's id, an inline function with a function-local static) moved out of `src/game_s7/fn_7100d78a30.cpp` into a header of their own, unchanged. `src/game/UnkTU2704/fn_710112a558.cpp` drops its own copy of `Kind_COLLISION()` and `src/game_lo/fn_7100233684.cpp` drops `ModelUpdaterId_7100233684()` (the same object as `Kind_MODELUPDATER()`); both include the header instead. All three still match. `data/inline_statics.csv` loses the two rows of the dropped helper's static and guard; `Kind_MODELUPDATER`'s rows were already there at the same addresses.
- **`0x71011f3f88`** now uses `Kind_MODELUPDATER()` instead of a local helper with a hand-written at-exit registration; **`0x7100e9cd0c`** uses `Kind_LIFE()` instead of `StaticName_71726a47a8()`. Both still match.
- **`0x710049a664`** uses `GameManagerIdTable().field_0x1780` instead of a duplicate helper that named the table by an asm label. Still matches.
- **`0x7100e9d0b8`**: a whole-binary scan of ADRP pairs finds no function other than this one that references its static (0x71729cdb28) or its guard (0x71729cdb30). The `g_unk_71729cdb28` declared in `src/game/UnkTU2566/UnkTU2566_Minimap_ovb0200.cpp` had no reader in that file (it came in with batch b0200 unused), so it is removed with the other unused declarations beside it (`UnkPathSlot_b0200`, `UnkMapEvent_b0200`, the guard functions). The function keeps `s_intro` as its own local static. The minimap file's 11 functions still match.

### Why each one is still held

`check.py --update` with the four promoted reported:
- `0x7100e9d0b8`: 4 unresolved, its own `s_intro` and guard. Only one function uses them, so they cannot be verified as an inline static.
- `0x71011f3f88`: 7 unresolved GOT references to `Kind_MODELUPDATER`'s static and guard. The address is also referenced as generated reflection statics (`refl_GetStaticStrId` and `refl_FindTyped` instances), so it is a shared address.
- `0x7100e9cd0c`: 9 unresolved GOT references to `Kind_LIFE`'s and `EnsureStringPool`'s statics and guards. Both addresses are shared in the same way.
- `0x710049a664`: 17 unresolved: its own local statics `s_counter` and `s_diss` (one user each), and `GameManagerIdTable`'s guard and table (the guard's address is referenced as 19 other symbols).

These clear in one of two ways: the reflection generators name one helper per kind id, or the coordinator raises the ceiling.

`0x7100dadb30` and `0x710114c618` are unchanged. Each has a function-local `s_desc` with its guard 8 bytes before it, and four 64-bit load/store low-12 sites (from two ADRPs) at `s_desc + 0x20`. The sites' offsets and the addresses the original encodes there were reported to the coordinator for verification. A whole-binary scan finds no other function referencing either range. The guard sits below its variable, the reverse of the order `tools/dread/inline_statics.py` expects (its rule 5).

### Checks

`check.py --version 2.1.0`: no REGRESSION, DUPLICATE, RELOC or UNCHECKED line once the four are back in drafts. `decl_check.py --strict --base origin/main`, `struct_check.py --base origin/main`, `fakematch.py --unset --strict`, `rename.py --check`, `drafts.py build-check` and `policy_check.py` pass.

**lean-w: permuter near-miss retries, 1 match landed, 2 held (#1123, 2026-12-08).**

Lean batch **lean-w**: retries of 27 registers-or-order drafts that a permuter sweep had brought closer without matching. Each worker (Opus, budget 4, prior draft in its context) was pointed at the permuter's closer text as a hint for which declaration order or expression form moves the registers, and asked for the readable form of that change. All 27 were still drafts on origin/main. The pilot rule (stop if fewer than 3 of the first 12 match or prove) stopped the run after 12 functions: 2 matched, 0 proved. 15 were never attempted and stay drafts as they were.

### Landed

- **0x7100070f00** (unit 48, 100 bytes), byte match. The fade fields at +0x160 are their own struct with a `Start(target, time)` member. The function takes a third parameter, an `f32` duration in s0.
- **Fix to an existing file.** `src/game/UnkTU47/UnkTU47_SetEnabled_l0702a4.cpp` declared that callee with two parameters, and its caller `fn_71000702a4` passed nothing in s0. The caller hands its own s0 on unchanged, so it now takes `f32 duration` and passes it through. It still matches.
- **`include/game/CPoisonFlyDiveAttack.h`** now holds the one declaration of `fn_710063337c`. `hub_migrate.py` moved the copy from the CThermalReactionComponent Freeze source there, together with one draft's copy.

### Matched but held in drafts

- **0x7100632c8c** (CPoisonFlyDiveAttack Collide, 424 bytes). The permuter matched the worker's text with a generated-looking dot product. A rewrite with plain locals (`x * b.x + y * b.y + b.z * z`) also matches. It is held because of **8 unchecked GOT relocations**. Kind: the statics and guards of the inline helpers `UnkAll_SpitSend()` and `UnkNone_SpitSend()`. The reloc ceiling was not raised.
- **0x710069409c** (CScorpiusAIComponent, 788 bytes). It matches only with a `goto` that jumps past four declarations so they get no lifetime markers. That is a steering form, not a goto the original plausibly had, so the text is held as a draft with that note.

### What did not match, and why

No text was proved. The proved count is 0. `equiv_test.py` gave these verdicts:

- **tested** (emulator test only; the proof was refused):
  - 0x7100427cd4: 98.3%, w22/w23 swapped. Renaming was not proved: 5 relocations unresolved.
  - 0x71005f3584: 95.2%. The symbolic proof was refused on an inline helper's guard-static GOT slot.
  - 0x71009f85fc: 81%, order of zero stores. The symbolic proof was refused on an indirect jump.
- **inconclusive** (not enough coverage):
  - 0x7100482aec: 99.6% after the permuter run. One register differs; 83% of instructions were covered.
  - 0x7100696f04: 98.3%, order of the body-distance arithmetic; 68% covered.
  - 0x7100a9ad48: 98.1%, a compare scheduled above a store; 86% covered.
  - 0x71010603f4: 79.4%, two pointers swapped; one branch went only one way.
  - 0x7101127834: 92.1%, order of a flag test and the argument setup; 3 branches went one way.
- **fail**: 0x71001da650. The worker's text passes a different second argument to 0x71001d09a8. The older draft text, at the same 91.9%, was kept by filing.

Workers declined the closer text twice because it changed behaviour. For 0x7100a9ad48 it moved a store under a branch. For 0x71001da650 it reordered three calls.

Not attempted (pilot stop): 0x710096b334, 0x71005cf514, 0x710074c390, 0x7100a1fa98, 0x7100ab0ab0, 0x7100003480, 0x71000f37e8, 0x71003de8b8, 0x7100543cd0, 0x7100558bcc, 0x7100428d50, 0x71007e35fc, 0x710097c53c, 0x7100a6ce48, 0x71010ed044.

### Gates (on the tree merged with origin/main)

- `check.py --update`: no REGRESSION, DUPLICATE, REFS or hand-written RELOC line. Unchecked relocations are at the ceiling (12620). The EQUIV-UNJUDGED warnings are main's, not this branch's.
- `decl_check --strict` and `struct_check`: PASS against origin/main.
- `fakematch --unset --strict`: clean.
- `documented_unknowns --check`, `rename --check`, `policy_check` and `gen_commands --check`: pass.
- `equiv_test --prune`: 0 rows to remove.
- `drafts.py build-check`: 40 drafts do not build, the same 40 as before. None is a file this branch touches.
- Tool tests: 2,575 OK.

### Cost

$11.83 API-equivalent, or $13.64 per matched KB by the kit's count, which includes the held 0x710069409c. That is above the $5.00 stop line, but the run stopped on the pilot rule, not the line. Workers alone came to $4.97 ($5.74/KB). Coordinator overhead was $6.86, and $3.73 (32%) went on jobs that matched nothing. 11 worker jobs; median start 8,371 tokens; matches came on attempts 2 and 3.

### Kit notes

- **Earlier run state.** This worktree's earlier `build/lean` state was set aside as `build/lean-prev-before-lean-w`. The kit has no command for this.
- **Ghidra lock.** `prepare.py --ghidra` failed twice with a Ghidra project lock: this worktree's `build/ghidra` is a junction to the main checkout's project, which another batch's prepare was using at the same time. It succeeded once that run finished.
- **Leftover src files.** worker.md tells a worker to delete its non-matching `src/` file. Under the no-delete rule they left it, and `coord.py file` removed them.
- **Registers-only drafts and proofs.** The permuter on the 6 registers-only drafts matched 1 (0x7100632c8c) and brought 0x7100482aec to one differing instruction. Proofs keep failing on inline-helper guard statics and unresolved relocations, so registers-only drafts in these units rarely reach tier 2.
- No RECOVERED, REQUEUED or GAVE UP lines appeared.

**check.py: compare references to a matched function's own statics with what that function encodes (#1119, 2026-12-08).**

The verifier half of #1118, on its own, with the fixes an independent review asked for. A change to what grades a match is not reviewed beside the matches it grades (`tools/policy_check.py`), so this pull request changes tools and their tests only: no `src/`, `data/` or generated file, and no `Verifier-Change` trailer. `data/reloc_ceiling.csv` stays as on `main`: the rule only moves references from unchecked to checked or to a `RELOC` line, never the other way, so `main`'s ceiling still holds; the `check` job here is the proof run on today's tree. The generator move of #1118 follows separately, on top of this.

### The rule: references to a matched function's own statics are compared

A function-local static of a function that is not inline (`_ZZ<encoding>E...`, its guard `_ZGVZ<encoding>E...`) is local to its function's object: no name carries its address, so `check.py` counted every reference to it as unresolved. It appears outside its own function where the function was inlined, or where another function of the unit folds a call to it into its result (a class's `refl_GetDynamicClass` returning its getter's descriptor). Files: `tools/asmdiff.py` (`local_static`, `RelocReport.owned`), `tools/dread/inline_statics.py` (`owner_symbol`, `owned`, `owned_key`, `verify_owned`; `verify` gains `order`), `tools/check.py` (`owned_statics`, `owned_uses`, `report_owned`; `with_statics` takes the verified owned keys).

What it accepts:

1. A reference bound local to our object (binding `local` or none, and not a section-relative reference) to `_ZZ<encoding>E...` or `_ZGVZ<encoding>E...` belongs to F, the one function of the object whose symbol is `_Z<encoding>`.
2. When F maps to an original address and matches byte for byte with no wrong relocation of any kind, the one address F's own code encodes for the static in the original is the static's address.
3. Every other reference to it in a matching function of the object is compared with that address. A different address is a `RELOC` line of kind `static`, and the function is demoted like any wrong global. An equal address makes the reference a candidate.
4. The candidates, F's own references included, count as checked (kind `static`) under the inline statics' conditions other than the record and the guard's order: a guard in `.bss`, a variable in `.data` or `.bss`; no other symbol (owned or inline) referenced at that address; no named global or function of the tree at it; at least two functions naming it. Nothing is written to `data/inline_statics.csv`: F's matched code is the record. Each static is verified under `<symbol>@<F's address>`, since two objects can have the same local symbol.

Every refusal (the references stay unresolved, as before):

- no function of the object, or more than one, is F (`no owner`);
- F is not mapped to an address, does not match, or has a wrong relocation, an owned static's included (`owner not matched`);
- F does not reference the static (`owner does not name it`);
- F's own references give more than one address (`owner's references disagree`);
- a guard outside `.bss`, or a variable outside `.data` and `.bss` (`not writable data`);
- another symbol referenced at the same address, for example two objects' statics at one address: our link has two objects where the original has one (`shared address`);
- a named global or function of the tree at the address, such as a `g_unk_<addr>` in another source (`named global`);
- only one function names it, typically the owner alone (`single user`).

None of these fails the run; `check.py` prints the first few of each as `STATIC-UNVERIFIED` and a summary line, `statics of matched functions: ...`.

### Why it is sound

The address a reference is compared with and the address it encodes are read from two different functions of the original: F's code gives the static's address, and each other reference's own instruction gives the address it uses. A wrong source can make one function's reference look right only by being wrong in the same way in another, separately matched function. That is why at least two functions must name the static: the owner alone is only one reading and verifies nothing. The owner must itself be fully verified, so a wrong address cannot be taken from a function that is wrong somewhere else.

### The guard-after-variable condition is dropped here

For inline statics, the guard is told from its variable by their order (the guard after the variable). Here F's matched code already says which address is the guard, the one it acquires, and which is the variable. The linker places a guard local to its object before its variable as often as not (most reflection getters), so the condition would refuse correct references and adds no proof.

### The review's findings, and how each was fixed

1. (Medium) The diff cache's digest (`check.py` `diff_inputs`) did not cover `tools/dread/inline_statics.py`, though `owner_symbol` and `owned` now run inside `diff_entries` and their results are cached per object. It is now one of the digest's parts, so a change to that file invalidates cached verdicts.
2. (Low) "F has no wrong relocation" was evaluated before the owned statics' own mismatches existed, so an owner that gained a `static` mismatch (for another function's static) still served as owner. `owned_statics` now derives in rounds: derive, find the owners that would themselves gain a mismatch, take them out of the matched set, derive again, until no owner has one. Each round only removes owners, so it ends. An owner with any mismatch, owned ones included, derives nothing. Two owners that each disagree with the other's static are both dropped, and neither reference becomes a mismatch, since nothing says which of the two is wrong. A test runs the case in both orders of the object.
3. Tests for every acceptance and refusal path, below.
4. Nit: `rises =[]` spacing in `run()` (and the same spacing in one test).

### Tests (`tools/tests/test_reloc_verify.py`, made-up names and addresses only)

From #1118: local statics collected with their offsets; owner mapping basics; an agreeing reference verified; a disagreeing one a `RELOC ... static` line; underivable cases (owner with a wrong relocation, owner absent, no owner, owner's references disagreeing) left unchecked.

Added:
- owner does not name its static (`OWNER_SILENT`);
- the owner alone is a single user;
- owner mapping for a lambda's call operator (its static and guard), a local class's member function, a discriminated static (`_0`), one function template instance beside another, and an anonymous-namespace function;
- the `local_static` binding test: `local` and none accepted; `weak`, `global` and `undefined` refused (those go to the inline rule), as are a section-relative reference and a `_ZGVN` guard of a static data member;
- refusals for owned keys: a guard in `.data`, a variable in the code, a named global's address, two objects' statics at one address;
- a guard named where the original has the variable, in a function that is not the owner: a `RELOC` line;
- one wrong reference among three: a `RELOC` line for it, the other two still verified;
- fix 2: an owner with a wrong reference to another function's static derives nothing, in either order of the object; two owners that disagree with each other derive nothing and leave no mismatch.

### Known limits

The named-global condition reads `g_unk_`/`unk_`/`fn_<addr>` names from the tree and the name tables. It does not see addresses named only through vtable, runtime-symbol or label tables. This predates the rule and is the same for the inline statics.

**lean-s: lean-o's untried small tier (1 match, pilot stop); movie::Decoder in one header (#1122, 2026-12-08).**

Lean run lean-s: the 59 functions lean-o queued and never tried (30 small, 29 large), taken from lean-o's queue in
its order and re-filtered against `origin/main` (status `U`, no `drafts/INDEX.csv` row, not in lean-t's list of
lean-p's untried functions). Nothing dropped. Opus `lean-worker`s, budget 4, 5 per worker, `--order nearest`,
Ghidra on. The small tier went first; only 4 of its 30 had a reference match.

**Stopped after one wave, under the pilot rule.** The first wave tried 11 small functions and matched 1. Even if
the 12th had matched, that would make 2 of 12, under the 3 the rule needs. The large tier was not started,
because the small tier fell short of 1 in 4. 19 small and 29 large functions stay untried.

### Matched (1, 556 bytes)

- `0x7100226b70` (media::CMovieVideoStreamNx): under the stream's lock, drops the decoded frames that are already
  late and copies the first one that is due into the frame texture. Matched on attempt 3, with no reference
  match.

### Registers or order only (2, not proved; drafts)

- `0x71007588dc` (CBreakableTileGroupComponent, 88%). The permuter brought it from 17 to 6 differing
  instructions without a match. That text is in the run's build directory, not in the draft. `equiv_test`:
  inconclusive.
- `0x71001aa8c8` (unit 231, 66.7%). The permuter found nothing. `equiv_test`: `tested` only, so it stays tier 3.

### Drafts (10)

All 10 are filed with graded rows: the two above and 8 that differ.
- `0x710054f8e8` (unit 811): one branch too many in its tail.
- `0x71004ea344` (CDropterDiveAttack): the original holds a float in a GPR across a call, so ours is one
  instruction short. The worker typed the second parameter `bool`, but a sibling file declares it `u32 kind`.
- `0x71010692a0` (unit 2661): the original passes the game manager to `fn_7100de9ae4`, whose definition in
  `UnkTU2553_Manager_ovb0205.cpp` takes no parameter.
- `0x710006e590` (unit 46): the filed text is the worker's last attempt (6.8%), not its best one (18.4%).
  `0x71009a2a84` is the same case: filed at 10.7%, best 60.7%. That worker chose the later text on purpose because
  its opcode order was closer.
- `0x71001aa480`, `0x7101068f7c`, `0x7101068d70`: loop or search shape differs (calls or control flow).

### Fixes to existing files

- `fn_7100226b70` is declared with the `s32` result it has (the original returns 0) in
  `CMovieVideoStreamNx_b50.cpp`. Every function in that file still matches.
- `movie::Decoder` is declared once, in the new header `include/game/media/MovieDecoder.h`. It holds the members
  the hand-written sources call, plus the decoder enums. Before this change four movie-stream files each had a
  different local class. They now include the header, so struct_check goes from 116 to 115 names with different
  texts.
- `movie::Buffer` gains `SetNvnDev`, `SetNvnSync` and `SetDataAndCapacity` in `include/game/media/MovieBuffer.h`.
- `fn_7100153d30` is declared in its unit header `include/game/UnkTU172.h`, and `src/game_s7/fn_71001587f0.cpp`
  no longer has its own copy.

### Cost

9 transcripts: 8 workers and the coordinator, all Opus. $11.24 API-equivalent. The stop line's figure is
$20.70 per matched KB, over the $5.00 line: workers alone $10.33, the coordinator $5.63, most of it on the gates
and the header fix. $4.97 (44%) went on jobs where nothing matched. Matches came on attempt 3 (1). By tier: small 1 of 11 plus 2 registers-only; large not tried.

### Kit notes

- No `RECOVERED`, `REQUEUED` or `GAVE UP` lines.
- lean-o's kit state was set aside in the run's build directory before preparing. lean-p's queue (lean-t's
  list) was read from its set-aside copy.
- Workers again left non-matching files in `src/` because of the "never delete" rule, and `coord.py file`
  moved them to `drafts/`. Where a worker's best graded text differed from what was left in `src/`, the
  last text is the one filed.
- Recommendation: lean-o's untried tail is poor. The small leftovers matched 1 in 11, with few reference
  matches. Do not run these 48 again with the same settings. Their nearest-match scores are low, so a pool ranked
  by callees done or by reference likeness should come first.

Gates (the branch is up to date with `origin/main`):
- `check.py --update`: no REGRESSION, DUPLICATE, REFS or RELOC line. The 8 EQUIV-UNJUDGED warnings are on
  `main`'s functions.
- Pass: `decl_check --strict` (160/235, as on `main`), `struct_check`, `documented_unknowns --check`,
  `rename --check` and `gen_commands --check`.
- No problems: `fakematch --unset --strict` (only the original's own unset reads), `equiv_test --prune`
  (0 rows), `name_check --strict` and `policy_check`.
- `drafts.py build-check`: 40 failures, all of them older drafts, none of this run's.
- Port sweep: 0 of 10,684 sources failed. Tool tests: 2,575 OK.

**lean-u: 3 matches landed, 3 held, 10 drafts (#1121, 2026-12-08).**

Lean batch U: Opus `lean-worker` agents, budget 4, `--per-worker 5`, `--order nearest`, Ghidra on, two waves.

**Queue.** A fresh pool on current `origin/main`: status `U`, no row in `drafts/INDEX.csv`, 200 to 1,400 bytes,
every callee done (O, proved m, or L), leaving out the functions queued by lean-o/lean-s and lean-t. That pool
held only 12 functions, under 16, so it was widened to functions with exactly one undone callee that have a
reference match (3 more): 15 in all, ranked by reference match, then shared callee or unit neighbour.

**Results.** 15 attempted; 6 matched by the workers (2 on the first attempt, 2 on the third, 2 on the fourth),
1 registers-only, 8 differ.

- Landed in `src/` (matching, `O`): `fn_7100980de0` (UnkTU1452, 616 B), `fn_7100d4787c` (UnkTU2506, 452 B),
  `fn_7100558ed8` (UnkTU811 / CEmmyAIComponent, 548 B). 3 functions, 1,616 bytes.
- Matches held in `drafts/` (match grade, with the reason in the row):
  - `fn_7100435da8` (CChozoCommanderKiStrikeAttack, 604 B): 8 unchecked relocations, all guard variables and
    statics of the inline helpers `UnkAll_SpitSend` and `UnkNone_SpitSend` (kind: guard or static of an inline
    helper). Needs a reloc ceiling raise, which this run may not make.
  - `fn_710046534c` (CChozoRobotSoldierCannonShotAttack, 504 B): 4 unchecked relocations, the function's own
    local static `s_init` and its guard (kind: the function's own local static).
  - `fn_7100c8d9c0` (CCutSceneDef unit, 740 B): a copy assignment that returns `self`. The generated
    `src/clones/clones_04.cpp`, and `CCutSceneDef_b42.cpp` after it, declare it returning `void`. A `void`
    result drops the original's return move (96.8%), so it waits for the clones generator to declare the
    pointer result.
- Registers-only: `fn_7100981260` (UnkTU1452, 97.7%). Two direction floats take s8/s9 the other way round.
  The permuter ran 1,500 tries without a match, and `equiv_test.py` says inconclusive, so it stays a draft.
- Differ, filed as drafts: `fn_7100ccb2cc` (77.6%, stack frame 0xb0 against 0xc0), `fn_7100466d54` (60.9%, an
  extra callee-saved d11), `fn_71000fb040` (41.4%, a different constant hoisted), `fn_71008008b0` (32.8%,
  control flow), `fn_7100ece7fc` (32.7%, float order), `fn_7100b400cc` (23.4%, a flag compared as an int),
  `fn_710006e900` and `fn_710006ec54` (12.3% and 10.3%, if-conversion chosen differently from case to case).

**Fixes to existing files.**
- `CBombMovement_Hits_ovb0078.cpp` declares `fn_7100558ed8` with the typed parameters of its new definition,
  and casts at the call. `fn_7100aaa6d0` still matches.
- `fn_7100b8fa7c` is declared once, in a new unit header `include/game/CAIAimAction.h`, which the definition
  and `fn_7100426c7c.cpp` include. Both still match.
- `decl_plan` and `hub_migrate` moved `fn_71005528fc`, `fn_7100c95f28` and `fn_710070d884` into their unit headers.

**Cost.** $14.97 API-equivalent over 13 transcripts, the coordinator's included. The stop line's figure is
$5.63 per matched KB (line $5.00), counting the 5 matches `land` graded, 2.7 KB, two of them since held.
Workers alone: $10.40, $3.91 per matched KB. Coordinator overhead: $4.57. Jobs with no match: $6.19 (41%). The
line was checked only before the second wave, which handed out the rest of the queue. No wave was run past it.

**Kit notes.**
- The pool of ready functions in this size band is nearly used up: 12 with every callee done, 3 more with one.
- Workers left their non-matching `src/` files in place, as the brief told them to. `coord.py file` moved them
  to `drafts/` without trouble.
- `coord.py stats` still counts the two matches held on relocations as matched, because `land` graded them
  before `check.py` ran.

**Gates** (on the finished tree): `check.py --update` reports no REGRESSION, DUPLICATE, REFS or new RELOC lines
(the hand-written ceiling is back at 12,620). The 8 EQUIV-UNJUDGED warnings were already on main. These pass:
`decl_check.py --strict`, `struct_check.py`, `fakematch.py --unset --strict`, `documented_unknowns.py --check`,
`rename.py --check`, `equiv_test.py --prune` (0 rows), `policy_check`, `gen_commands.py --check`, `port_sweep.py`, the tool tests.
`drafts.py build-check` fails 40 drafts, none of them from this run or touched by it.

**lean-t: 3 matches (two lua_bind patrol-node bindings, a map marker label), 15 drafts (#1120, 2026-12-08).**

Lean batch T: the 39 functions lean-p queued and never attempted (never-tried `U`, 1,025 to 1,400 bytes,
exactly one undone callee), re-filtered against `origin/main` (all 39 still `U`, none with a draft row, none in
lean-s's or lean-o's queues). None of the 39 had a reference match at or above `similar.py`'s 0.45 floor, so
they were taken in order of their best `lined` score. Opus `lean-worker`s, budget 4, `--per-worker 5`,
`--order nearest`, Ghidra on. Wave 1: the top 10 (7 jobs), 3 matched. With the run at $3.33 per matched KB the
cap of 10 was lifted for one more wave: the next 14 were prepared and the first 8 of them ran as wave 2 (8 jobs);
none matched, which put the run over the $5.00 stop line, so the last 6 of those 14 were not started. 18
functions attempted in all; 21 of the 39 were never attempted.

**Matched (3, 3,680 bytes), all byte-for-byte:**
- `0x7100fba880` and `0x7100fba3f0` (`src/game/lua_bind/lua_bind_NodeIndices_*.cpp`): one Lua binding twice,
  differing only in the final callee. The first matched once the copy into the vector used
  `CRntVector::PushBackCopy` (a plain `PushBack` gave a smaller frame).
- `0x7100b4190c` (`src/game/UnkTU1689/UnkTU1689_MarkerLabel_lb4190c.cpp`), with the signature
  `CMapMenuController.cpp` already declares.

**Declarations.** `CWorldGraph_FindNodeIndexById` is now declared once, in `include/game/CWorldGraph.h`
(its unit header), and included by its definition, `UnkTU1115_Registry_ovb0255.cpp` and the two new files
instead of three local prototypes. The marker kinds' nine name globals moved to `include/game/UnkTU1689.h`
(`hub_migrate.py`), shared with `src/game_s7/fn_7100b48ca0.cpp`.

**Not matched (15, all filed under `drafts/` as `lean-t`).** Wave 1:
- `0x7101065c4c` 99.4% (operations): only the stack slot of one flags temporary differs (it shares a slot
  with an inline string; the original gives it its own). Its file also declares `fn_710117617c` with two
  parameters where the definition in `CAnimationComponent_Tracks_ovb0009.cpp` has one: the original call
  loads a second argument register; to settle when that declaration moves.
- `0x710019cab0` 93.3% (operations): the index-fill loop's schedule and two stack slots.
- `0x71002a28f4` 72.9% (control flow): one missing register move in the removal loop shifts the rest.
- `0x71008472d4` 69.6% (operations): one extra 8-byte stack slot, two argument registers swapped. The draft
  reads an id-table entry through a padding array; `include/game/UnkGameManagerIdTable.h` lacks that member.
- `0x7100b444ec` 67.4% (operations): x/y register swap in a box-centre computation, one instruction short.
- `0x71003b6584` 47.6% (operations): construction order of a stack struct.
- `0x7100299ec4` 31.0% (calls): one call more than the original, likely a duplicated vector append.

Wave 2:
- `0x7100dd7ca8` 99.4% (conditions): a range check compiles as `>= 4, higher` instead of `>= 5, higher or
  same`; two spellings tried, a `switch` over the five cases not yet.
- `0x71002842e4` 88.5% (operations): opcodes and control flow agree in full; two registers swap in one loop.
- `0x71009ad000` 45.1% (control flow): the placement of one early-return block and a flag test.
- `0x71003f2024` 37.3% (operations): frame 0x10 smaller (one local not sharing the original's slot), 5
  instructions short. Reads two members through view-struct casts the headers lack.
- `0x710083f7b0` 21.7% (control flow): block layout (a tail block placed at the end).
- `0x7100eeeda4` 20.9% (operations): one extra instruction and two swapped registers.
- `0x71002ebe84` 12.5% (control flow): two compares in a find-or-insert loop folded away.
- `0x7100221d48` 8.4% (control flow, filed text; the worker's best was 13.1%): branch layout and a spill.
  The draft carries its own copy of `movie::Buffer` with five accessors `include/game/media/MovieBuffer.h`
  does not declare.

No registers-only results, so no permuter or equivalence step.

**Cost.** API-equivalent $20.33 for the run (wave 1 $11.95 including the coordinator to that point, wave 2
$8.38 workers only), for 3,680 matched bytes: $5.66 per matched KB, over the $5.00 line, so no third wave.
Wave 1 alone was $3.33 per matched KB. 3 of 18 attempted matched, all in wave 1; matches came on attempts 1,
2 and 4. The functions without a reference match from lean-p (1 of 15) and here (3 of 18, two of them one
pair) suggest queuing near-identical pairs in one job first and leaving the rest of this pool.

**Kit notes.** lean-p's kit state set aside as `build/lean-p-run`, wave 1's as `build/lean-t-w1` (prepare.py
writes a fresh queue, so wave 2 has its own state and cost accounting; the run figure above adds the two).
Workers were told to delete nothing; several reported that `worker.md` says to delete the `src/` file of a
non-match, and `coord.py file` moved those files itself, so that instruction is not needed. No `RECOVERED`,
`REQUEUED` or `GAVE UP` lines. One worker used a pipe in one command.

**Land five held functions: two proved unit-210 builders, three matches with shared layouts (#1117, 2026-12-08).**

Five functions that already matched or already proved equivalent come out of drafts/. Each was held on a declaration or a type name, not on its code. Three byte-match and two land as tier 2. Two shared layouts move into headers of their own on the way.

### Landed

**0x7100171420 and 0x71001784c8** are unit 210's particle builders (billboards and quads). They land as `NON_MATCHING(minor)` with their `data/equivalence.csv` rows, in the same way as the twenty siblings of #1102. `tools/equiv_test.py` (rules 12) proves both `proved` (symbolic). Both differ from the original in instruction order only.
- On 0x7100171420, the emulator cross-check was inconclusive at 99% coverage.
- On 0x71001784c8, the cross-check stopped at its 300 s time limit.

Only the proof grants the tier, so neither cross-check result changes it.

**0x7100449bdc** is behaviortree::CHyperDashAttackAction's dash start. It matches.
- The permuter's text differed from the draft in two ways: the null-check chain tests the AI first, and the distance vector is declared before the reads.
- The permuter's redundant parentheses in that chain turned out to be unneeded. The test reads as one plain `&&` chain.
- The draft and the node's start (0x71004496a8) each defined `UnkHyperDashAttackAction_l4496a8`. The two definitions are now one layout in `include/game/behaviortree/UnkHyperDashAttackAction_l4496a8.h`. Its owner is the shared `UnkActor`, so the start's private actor struct is gone. The start now reads the AI component through `UnkActor`'s `field_0x240` and still matches.

**0x71002045d0** is unit 281's rectangle owner assignment (reflection). It matches.
- Its rectangle types (`UnkRect_ovb0061`, `UnkRectValue_ovb0061`, `UnkRectEntry_ovb0061`, `UnkRectEntries_ovb0061`, `UnkRectPtrArray_ovb0061`) were partial copies of the definitions in `src/base/reflection/reflection_rects_ovb0061.cpp`.
- Those definitions moved to `include/base/reflection/UnkRectEntries_ovb0061.h`, and both files use it. The fuller definitions are kept: the default constructors, `IsSet`, `operator[]` and the pointer array's constructors.
- The draft's unused entry-list wrapper struct was dropped.
- All seven matched functions of the rects file still match.
- A try at reading the other's capacity only once in the entries assignment did not match, so the permuter's local stays.

**0x7100759db8** is CBreakableTileGroupComponent's tile-change handler. It matches.
- Its callee 0x710009ffd4 is `base::reflection::PrimitiveType<base::global::TRntString256>::Get()`: `data/reflection_types.csv` gives that address, and `src/reflection_types/primitive_types_00.cpp` instantiates it.
- The handler now calls it by that name through `base/reflection/PrimitiveType.h` and an `extern template` line, as `src/base/reflection/CType/fn_710009e1b0.cpp` already does. It no longer declares `fn_710009ffd4`, so decl_check counts no tenth copy.
- No header or generated file was touched for this. The nine hand-written files that declare `UnkEnumType* fn_710009ffd4()` are unchanged. They could move to the same form one by one.
- The handler's `UnkBreakablePart` was a same-text copy of the one in `CBreakableScenarioComponent_b36.cpp`. It moved to `include/game/UnkBreakablePart.h`, and that file's function still matches.

### Not landed

None. Every item yielded.

### Checks

Every already-matched function in each touched file was re-graded with trymatch, and all still match. On the branch:
- decl_check `--strict --base origin/main`: no new copies.
- struct_check `--base origin/main`: no name with more different definitions.
- `fakematch --unset --strict`, `rename --check` and `policy_check` pass.
- `drafts build-check --base origin/main`: breaks none.
- `check.py --update`: no REGRESSION, DUPLICATE, REFS, hand-written RELOC or UNCHECKED line. The three matches are `O` and the two proved builders `m`; its EQUIV-UNJUDGED warnings are about eight older functions, none of these.
- `equiv_test --prune`: nothing to prune.
- `documented_unknowns --check` passes.

The struct_check count of same-text copies is unchanged: the handler's `UnkBreakablePart` copy, which would have added one, went into its header.

**GUI::CDisplayObject laid out (26 members, GUI::DisplayState); CPooledList's node pool (#1116, 2026-12-08).**

`GUI::CDisplayObject`'s unlaid bytes (`pad_0x10`, 0x10-0x190) become 26 members, and `base::global::CPooledList`'s `field_0x28` (0x48 bytes) becomes the list's node pool (`u32 flags` at 0x28, `base::BlockPool pool` at 0x30). A new hand-written struct, `GUI::DisplayState` (`include/game/GUI/DisplayState.h`, 0x40 bytes), holds the object's two display states. The rows are in `data/class_members.csv` and `data/class_member_types.csv`; `include/reflected/GUI/CDisplayObject.h` and the subclasses' headers are regenerated from them. No function's bytes change.

Two header fixes were needed to keep everything building:

- `include/base/global/CRntDictionary.h` declared `__assert_fail` with `[[noreturn]]`. Now that `reflected/GUI/CDisplayObject.h` includes it, sources that include `<assert.h>` first (`GUI_CButton.cpp`, `GUI_CDisplayObjectContainer.cpp`, `GUI_CList.cpp`) failed to build, because `[[noreturn]]` may not be added after a first declaration. Sources that write their own `[[noreturn]]` declaration after it fail the other way round. The header now uses `[[noreturn]]` unless `assert` is already defined, and the GNU attribute (which may be added later) when it is. Codegen is the same.
- `parent` (0x120) is declared `GUI::CDisplayObject*`, not `GUI::CDisplayObjectContainer*`. A forward declaration of the container in `reflected/GUI/CDisplayObject.h` breaks `tools/gen_reflection.py`'s trial builds of the container's own unit, which spell the container's statics in the namespace form `GUI::CDisplayObjectContainer`. That dropped the container's 13 pointer-type functions from `src/reflection/GUI_CDisplayObjectContainer.cpp` (13 regressions). The object is a container, held through its base; the row says so. Fixing the generator's trial to use the class form would let the row say `CDisplayObjectContainer*`.

**base::core::AssetPathTable and AssetTypePaths: CAsset's last pad laid out (paths at 0x18, fallback_paths at 0x48) (#1110, 2026-12-08).**

`base::core::CAsset` had no names for bytes 0x18 to 0x4f (`pad_0x18[0x38]`, #1101). This PR adds two types for them, each with one declaration in a header of its own under `include/base/core/`. The names are inferred, because no reflection entry, RTTI or string names either type:

- **`base::core::AssetPathTable`** (0x30 bytes, `AssetPathTable.h`). The rules for finding asset files, by asset type, plus the path the search starts from.
- **`base::core::AssetTypePaths`** (0x80 bytes, `AssetTypePaths.h`). The table's value for one asset type.

CAsset's +0x18 becomes `AssetPathTable paths` and +0x48 becomes `AssetPathTable* fallback_paths`. These are two new rows in `data/class_members.csv` and two in `data/class_member_types.csv`, and `include/reflected/base/core/CAsset.h` is regenerated from them. CAsset now has no pad, and the 17 functions that only CAsset held now count as `reflection-declared`.

The names describe what the code does, not the "dependency map" first suggested. The resource registry keeps one table for every asset type it registers, and each asset keeps one for its own dependencies. Both are used to turn an AssetID into a file path.

### base::core::AssetPathTable (0x30)

| Offset | Type | Outcome | Readers and writers |
|---|---|---|---|
| 0x0 | `CRntSmallDictionary<CStrId, AssetTypePaths>` `types` | inferred | **Built** by `fn_7100016b80`: empty arrays, growth step 10, flags 0xe, default allocator. **Copied** by `fn_7100016cfc`; **assigned** by `fn_7100018558`; **destroyed** with CAsset (`fn_7100016f88`).<br>**Keyed by** the AssetID's string id. The registry adds its records from each type it registers: `fn_71000ea29c` calls `fn_710001acf8` and `fn_710001ae44` with the type's id. `fn_710001af30` and `fn_710001b12c` look a record up by the key's id. |
| 0x28 | `CFilePathStrId` `base_path` | inferred | **Set** to the empty path by `fn_7100016b80`. `fn_71000171a0` sets an asset's table to the asset's own file path.<br>**Read** by `fn_710001b12c`: it uses the text up to the last `/` as the first base folder of the search. The registry's resolution (`fn_71000ea448`) passes another table's +0x28 as the caller's base path. |

### base::core::AssetTypePaths (0x80)

| Offset | Type | Outcome | Readers and writers |
|---|---|---|---|
| 0x0 | `CRntSmallDictionary<CFilePathStrId, AssetID>` `path_overrides` | inferred | **Built** empty by the append `fn_710001ab7c`; **copied** by `fn_710001810c` from `fn_7100017ba0`.<br>**Read** by `fn_710001af30`, which returns the AssetID under the file path. `fn_710001b870` keeps that result when it is set and only searches otherwise. The value is an AssetID because the copy counts its two words on the string pool and then the file-path pool. |
| 0x28 | the same dictionary type, `field_0x28` | **documented unknown** (row added) | Built empty by `fn_710001ab7c`. Otherwise it is only handled together with the rest of the record:<br>- copied (`fn_7100017ba0`);<br>- moved: the dictionary's growth `fn_7100017948` and shrink `fn_710001871c` move a record's words inline when they relocate the records;<br>- assigned (`fn_7100018558`);<br>- destroyed (`fn_7100017ce8`).<br>Nothing adds to it or reads it. See "The search" below. |
| 0x50 | `CRntVector<CFilePathStrId>` `search_paths` | inferred | **Built** with flags 9 by `fn_710001ab7c`. **Appended to** by `fn_710001acf8`, from the vector at +0x60 of the type record the registry registers.<br>**Read** by `fn_710001b12c`: each entry is joined with the file name, and the first file that exists wins. |
| 0x78 | `CFilePathStrId` `directory` | inferred | **Set** by `fn_710001ae44`, from +0x88 of the registered type record.<br>**Read** by `fn_710001b12c`: it is joined to each base folder before the search list is tried, and only when it is not empty. |

### CAsset

| Offset | Type | Outcome | Readers and writers |
|---|---|---|---|
| 0x18 | `base::core::AssetPathTable` `paths` | inferred | **Built** by the constructor `fn_7100016ad8` through `fn_7100016b80`. **Copied** by `fn_7100016c44` through `fn_7100016cfc`. `CAsset_MoveAssign` assigns the dictionary with `fn_7100018558` and then the path. The destructor releases the path and then the dictionary.<br>`fn_71000171a0` sets its base path to the asset's key path. `fn_71000173e0` resolves a dependency through it with `fn_710001b870`. |
| 0x48 | `base::core::AssetPathTable*` `fallback_paths` | inferred | The constructor leaves it unset. The copy constructor copies it; `CAsset_MoveAssign` takes it and clears the other's. `fn_71000171a0` stores the load request's +0x8 here, or null when there is no request.<br>`fn_71000173e0` resolves through the table it points to when `paths` gives no AssetID. |

**Held byte match at 0x71004d43dc on inline-helper statics (#1114, 2026-12-08).**

Lands the byte match at `0x71004d43dc` (CCooldownXBossAIComponent), which #1113 left in `drafts/` because its only unchecked relocations are to statics of inline helpers: 18 sites, the statics and guards of `UnkAll_SpitSend` and `UnkNone_SpitSend`.

Each site was resolved from the object's relocation to its slot and target and is listed in `data/inline_statics.csv`; none is a callee, another unit's global or a template instance call. The hand-written ceiling in `data/reloc_ceiling.csv` rises by 18 under the owner's standing approval for guard variables and statics of inline helpers (2026-12-04).

`check.py --update` shows no REGRESSION, DUPLICATE, REFS or hand-written RELOC line.

**Coordinator notes, 2026-12-07 to 2026-12-08.**

Owner directions:
- Lifted code is open for work where it is cheaper than the other lines, with a narrow `gen_lift` skip-set fix approved and no readable-lifter mode (2026-12-07).
- Order of work: never-tried callees-done functions first, then the 1 to 4 KB fixes.
- The $5.00 per matched KB stop line was lifted only until the weekly reset on 2026-12-08 08:00 America/New_York, and returns after it.

Lean batches F to R, cost per matched KB in API-equivalent dollars: F 6.77, G 3.16, H 7.78, I 3.28, J 4.61, K about 4.19, L 2.11, M 6.83, N 9.80, O 6.37, P 5.79, R 5.85. What follows from them:
- The ranking works.
- Pool tails are poor value and should not be rerun with Opus.
- Waves past the stop line added 3 matches for 14 functions in batch M and moved its figure from 5.65 to 6.83.
- A blanket permuter sweep of 114 registers-or-order drafts matched 1 and proved 0; it is not worth repeating.
- In batch R, 11 near-miss retries failed on the `.bss` order of guard statics, a unit-level problem that no single-function text fixes.

Ceiling rounds: five rounds landed held byte matches (#1091, #1095, #1100, #1109, #1112), with a sixth in progress. Their only unchecked relocations were guards and statics of inline helpers, each site verified against `data/inline_statics.csv`, under the owner's standing approval of 2026-12-04. Matches held on a function's own local statics, on the string-id table helper with a destructor, or on template-instance calls await an owner decision.

Prover: a back-edge register-permutation rule for the symbolic proof was written and tested (PR #1108, open, not merged); it proves no function today. Of the 22 unit-210 particle-builder drafts that differ in registers or order:
- 15 need a load moved across a call.
- 3 need swapped floating-point multiply operands (neither rule is approved).
- 2 have a real difference in the return register on the loop path (0x710017afe0 and 0x710017cfac); they are not equivalent.
- 2 prove on `main` without any new rule (0x7100171420 and 0x71001784c8); they are to be promoted.

CAsset: only 17 functions were held by CAsset alone, not the roughly 91 estimated in #1083.

Merges with a skipped `check`: #1079, #1092 and #1093 were merged when CI's `changes` job reported the check not applicable or an identical-input check had already passed.

Kit notes:
- `worker.md` tells workers to delete a non-matching `src` file, while batch briefs forbid deletes.
- `coord.py file` keeps the older draft when a new text ties its similarity, and can file the `src` text over a better draft copy.
- `usage.py` cannot see post-worker matches.
- `check.py` writes statuses on a failed `--update` run.
- 8 `NON_MATCHING(minor)` functions have no row in `data/equivalence.csv`: 0x71001c8294, 0x71001d6c58, 0x71001fbeec, 0x71002abc50, 0x7100e5f348, 0x7100e5f748, 0x7100e8c114 and 0x7100eb166c.

Review items: from #1099, `CDeviceNX_List_l02e468.cpp` keeps anonymous-union members that `fakematch --list` flags, and `UnkTU2648_FindOrAddLower_l03fc88.cpp` reads string storage through a cast; from #1107, the 196ccc file keeps `alignas(8)` on a mask word.

**Land declaration-held drafts: one shared declaration per conflicting symbol (5 matching, 22 proved) (#1113, 2026-12-08).**

Drafts that were held in `drafts/` only because a declaration elsewhere disagreed with them. Each one now has a
single declaration in a header under `include/` with the signature the original has. Where a caller sees the
object through its own placeholder type, the caller casts at the call and a one-line comment says why. Where the
definition reads the object through its own view, it casts once at the top of the function.

Every file that includes a changed header and already matched still matches (checked with `trymatch.py`, then a
full `check.py --update`). Registers-or-order drafts landed only with a `proved` verdict from `equiv_test.py`,
re-run on the text as committed.

### Landed: matching

- `0x7101164f0c` (628 B). The player life's timer tick. New layout header `game/UnkPlayerLife_ovb0049.h` holds
  the layout the life functions share: `field_0x338` is an f32 (the hit-flash time left), and the actor's model
  updater at +0x228 is typed. `CPlayerLifeComponent_Life_ovb0049.cpp` uses the header, and its stores to
  `field_0x338` became `0.0f`; its 9 functions still match. The low-life timeline ids `g_unk_710164d050/58/60`
  moved into `CPlayerLifeComponent.h`.
- `0x71007523e8` (964 B) and `0x7100762f64` (948 B). The flag map's reserve `fn_71007531f8` is now declared once,
  in `CBreakableHintComponent.h`, on `CRntSmallDictionary<CStrId, bool>*`. Its definition spells out the same
  type, and the local copies in `CLogicShapeComponent_FlagMap_ovb0037.cpp` are gone.
- `0x710014699c` (160 B). Unit 134's switch-object constructor, now declared in `UnkSwitchObject.h` as
  `(UnkSwitchObject*, const CStrId*)`. That is the signature the sonar's pooled-create template needs. The
  definition reads the object through its own view. It hands the name to the sub-object's constructor
  `fn_710020823c`, which declares the parameter as `UnkWidgetArg*`, so there is a cast at that call. The vtable
  group `g_unk_7101a1c9e0` moved into `UnkTU134.h`.
- `0x7100c7ebe4` (364 B). A sampler handler. Like `fn_7100c7b4ec`, which already matched, it takes the shared
  `UnkSampleParams*` and reads it through its own view. The slot lookup `fn_7100c7b648` is now declared once, in
  a new `UnkTU2185.h`.

### Landed: verified equivalent (`NON_MATCHING(minor)`, `proved`)

- `0x71001ce514` (496 B). `UnkTU259.h` declares it on its own view type, and the two callers cast.
- `0x7100552a34` (188 B). Declared in `UnkTU811.h`. The functional `fn_71005416bc` casts at the call and is
  unchanged.
- `0x71006c20cc` (452 B). `g_unk_7172707b90` is declared once in `CSluggerSpitAttack.h` as a `CVector3D`.
- `0x71006d51a4` (448 B). `fn_71006d6038` is declared in `CTakumakuAIComponent.h` and `fn_7101177a70` in
  `CAnimationComponent.h`.
- `0x71009b3df0` (336 B). `fn_71009ea3e4` takes no float, because the original never sets s0 for it.
  `fn_71009767f4` and `fn_7100976944` take a `bool forced`. `CSamusStandMovementState_b50.cpp` dropped the stray
  argument and still matches.
- `0x7100d56930` (472 B). Calls `fn_710012c840` through main's declaration in `game/malloc.h`. This branch's copy
  in `UnkTU110.h` was dropped in the merge.
- `0x7100dde3e4` (492 B). New `UnkTU220.h` declares the material setters. `UnkTU274.h` declares
  `fn_71001f4a60`, and `UnkTU2550.h` declares the function itself.
- `0x7100dec088` (336 B). Declared in `UnkTU2553.h` on `UnkGameManager*`. `fn_7100232938` moved into
  `UnkTU341.h`.
- `0x7100700f40`, `0x71008dbd68`, `0x710097e8f8` (116 B each). The drafts called the 0x48-byte record's copy
  constructor `fn_7100331c7c` with one argument, but it takes two. These functions are the fixed lists'
  `Add(const T&)`, the same shape as `fn_71007bb208`, so the caller's record is passed through to the copy
  constructor.
- `0x7100c7edec` (688 B) and `0x7100c7f13c` (672 B). Sampler handlers on `UnkSampleParams*`, as above.
- `0x7100215ef4` (52 B). The pool box's centre, declared in `UnkTU307.h` as returning `Vector3` from
  `UnkPoolBox*`. The constructor stores each axis's minimum and maximum side by side, so the function reads its
  own view.
- `0x7100744d90` (140 B). Takes the header's `UnkUnit2560Element*`. `fn_710074580c` moved into `UnkTU1160.h`.
- `0x7100eb7f08` (100 B). `g_unk_71727c8108` is declared once in `UnkTU2564.h`, next to `g_unk_71727c8110`.
- `0x7100426de4` (464 B). The shared declaration's second parameter was `u32`. It is a `bool` flag that is passed
  on to the attack's angle query, and both callers pass `false`; they still match.
- `0x71003f50d0` (672 B). Declared in `CBigkranXAIComponent.h` with the magma ball out-pointer. The pattern update
  now passes a ball pointer instead of a `u64` and still matches.
- `0x710073f888` (1568 B). Declared in `CFlockingSwarmControllerComponent.h` on `UnkFlockingSwarmController*`,
  and the Redenki controller casts at the call. The route search `fn_710073cbe4` is now declared once in that
  header; before, it was declared three times across two files. The local `UnkVec3Result` now comes from
  `game/UnkVec3Result.h`.
- `0x7101171fcc` (1944 B). The model updater's property handler, declared in `CModelUpdaterComponent.h` on
  `UnkModelUpdater_ovb0032*`. The multi-model handler casts at the call.
- `0x71009f5d50` (768 B). The pool member's assignment returns `self`, and is declared once in
  `UnkShockWavePoolMember.h`.
- `0x7100b203ec` (1072 B). `g_unk_71729f0298` is declared once in `SGUISoundEventsSelector.h` as the reflected
  enum type object it is (before, two files each declared it). The call that names the event casts to
  `UnkStateKey*`, as `CPowerDescriptionComposition` already did.

### Still held

- `0x71004d43dc` and `0x71005ab918`. Both match with their new shared declarations, but `check.py` puts them over
  the relocation ceiling. `fn_71004d43dc` makes 18 references to inline-function statics and their guards
  (`UnkAll_SpitSend()::s_value`, `UnkNone_SpitSend()::s_value`). `fn_71005ab918` calls the template instance
  `refl_FindTyped<UnkRefl_fn_71005aad7c>` and makes 10 references to the same statics. They went back to
  `drafts/` with that reason. Their declarations stay in `CCooldownXBossAIComponent.h` and
  `CHecathonAIComponent.h`, with the callers' casts.
- `0x71001cae0c`. It matches only through a byte offset (+0x3183628) into the graphics system. A typed view of
  that member makes the compiler recompute the map base at every access, and the result is control flow.
- `0x71000ee3d8`. The caller's shared layout (`UnkListOwner_b0236.h`, `#pragma pack(4)`, `entries[100]`) changes
  the address arithmetic, and the function falls to 17 to 45%. Only the draft's own byte-storage view reproduces
  the original.
- `0x710019bd2c`. It matches only with a typed parameter, but `UnkPooledCreate_b54.cpp` passes it as a template
  argument that needs `void(*)(void*)`. It also has an inline local static.
- `0x71010949c0` (`lua_bind::GenerateIniFromConfigMenu`). It has no draft; its status is `U`.
- `0x7100e2eef8`. Calling `fn_7100f06034` through any pointer type other than the slot's own changes loop
  strength reduction: the slot address is derived from the flag pointer, and the result drops to 1.3%. Held.
- `0x7100494c9c`. It matches only with a `u32` result, but the Chozo Warrior X's check tests the result as a
  `bool`. As `bool` it falls to 73.9%.
- `0x71004cee70`. Its callers in `CCooldownXBossAIComponent_InitStatics` pass a pointer and a count. The draft
  takes a `std::initializer_list`. Rewriting a 1000-byte static initializer was not worth the time.

### Reusable

- The fixed-list `Add(const T&)` shape (count, then 0x48-byte records copied by `fn_7100331c7c`; result 1, 2 or 3)
  appears in at least six functions. A draft that calls the copy constructor with one argument is that shape,
  with the record passed through.
- Sampler handlers (`fn_7100c7xxxx`) all take `UnkSampleParams*` and view it locally.

**Held byte match at 0x7100953638 on inline-helper statics (#1112, 2026-12-08).**

Lands the byte match at `0x7100953638` (CWeightActivableMovablePlatformComponent, from lean batch R), held in `drafts/` because its only unchecked relocations are to statics of inline helpers: 8 sites, the statics and guards of `UnkAll_SpitSend` and `UnkNone_SpitSend`.

Each site was resolved from the object's relocation to its slot and target and is listed in `data/inline_statics.csv`; none is a callee, another unit's global or a template instance call. The hand-written ceiling in `data/reloc_ceiling.csv` rises by 8 under the owner's standing approval for guard variables and statics of inline helpers (2026-12-04).

`check.py --update` shows no REGRESSION, DUPLICATE, REFS or hand-written RELOC line.

**lean-r: near-miss draft retries, 12 matches and 3 proved minors (#1111, 2026-12-08).**

Lean batch **lean-r**: retries of near-miss drafts. The queue was drafts with status U, kind operations, calls or control flow, at least 90% similar, at most 15 differing instructions, 24 to 1024 bytes. It excluded the unit-210 particle range, held rows and drafts from earlier lean runs. The pool was 63 functions; the best 60, ranked by fewest differing instructions then size, were attempted. Each worker started from the prior draft and attacked the named difference.

### Landed

- **12 byte matches** (about 5,996 bytes): 0x71001d7e18, 0x7100427b24, 0x7100a48de8, 0x710118bd58, 0x7101167aec, 0x71010d9774, 0x71005caa1c, 0x7100073da0, 0x71011eeef4, 0x710006e7a4, 0x71001080b4, 0x71008e67c8.
- **3 proved minors** (1,968 bytes): the permuter, then `equiv_test.py` verdict `proved`, landed as `NON_MATCHING(minor)`. They are 0x7100131020 (malloc Triangulate), 0x71001b7bb8 (unit 244 SetPerspective) and 0x71008e9368 (unit 1386 Place).

Pilot: 3 of the first 16 matched, so the run went on. In all, workers matched 14 and the permuter 1. Matches by attempt: 6 on the first, 4 on the second, 4 on the third.

### Matched but held in drafts

- **0x7101214bd0** (unit 2772 SetValue): the matching text uses offset forms.
- **0x71002045d0** (reflection Assign): the permuter matched it, but its rect types conflict with another file's definitions of the same names (struct_check).
- **0x7100953638** (CWeightActivableMovablePlatformComponent Update): 8 unchecked GOT relocations. Kind: the statics and guards of the inline helpers `UnkAll_SpitSend()` and `UnkNone_SpitSend()`. The reloc ceiling was not raised.

### What did not match, and why

The most common miss, in 11 functions, is the .bss layout of guard statics: the order of an inline helper's static and its guard. No single-function text changes it. The functions are 0x7100daa2ac, 0x71005c042c, 0x7101100544, 0x710107f820, 0x710108bb10, 0x7100a23b80, 0x710094b16c, 0x710094ac7c, 0x7100cdc910, 0x710086bd4c and 0x71009b0f24.

The other misses were stack-slot layout, folds into pre-index stores, inverted flag phis and a csel between addresses. 0x71010d43f8 stays a draft with verdict `tested` (no proof). Order-only results for 0x7100f14ca0, 0x710038ce9c and 0x7100973f30 kept their older drafts.

### Fixes to existing files

- `include/game/UnkManager_71726af468.h`: the 0x368 field is split into three, at 0x368, 0x4f0 and 0x568, each with what it holds. The Infester Enter match reads the two node sets by member.
- `include/base/input/CRumbleManager/CTunableRumbleManager.h`: now holds the one declaration of the file-cache erase helper.
- `include/game/UnkTU47.h`: declares the unit-47 effect removal on the global rumble-manager type, matching what its callers use. The rumble sources dropped their local copies.
- `include/game/UnkTU2607.h`: the fade-to-colour function and an `UnkEnvFadeColor` alias. The environment visuals and FadeOut sources dropped their local declarations.
- The CPlayerLifeComponent OnHit match: its local types were renamed so they no longer collide with names defined elsewhere.
- `hub_migrate.py` moved a few more shared declarations into their unit headers: reflection, UnkTU1382, UnkTU2607 and UnkTU54.

### Gates (on the tree merged with origin/main)

- `check.py --update`: no REGRESSION, DUPLICATE, REFS or hand-written RELOC line; unchecked relocations at the ceiling.
- `decl_check --strict` and `struct_check`: PASS against origin/main.
- `fakematch --unset --strict`: clean.
- `documented_unknowns --check`, `rename --check`, `policy_check` and `gen_commands --check`: pass.
- `equiv_test --prune`: 0 rows to remove.
- Tool tests: 2,575 OK.
- `drafts.py build-check`: 40 drafts do not build. None of them is a file this branch touches.

### Cost

$39.80 API-equivalent, or **$5.85 per matched KB**, above the $5.00 stop line. The run went on under the brief's rule: continue until 08:00 ET 2026-12-08, starting no new wave after 07:15 ET. Workers alone came to $4.05/KB. Coordinator overhead was $12.27, and 53% ($21.23) went on jobs that matched nothing. 52 jobs; median starting context 8,318 tokens.

### Kit notes

- When filing, a draft with equal similarity keeps the older text. That lost some cleaner worker texts: 0x710098e81c without its always-inline attribute, and 0x710020f450 without its union. Filing should prefer the newer text on a tie when it has fewer steering forms.
- No RECOVERED or REQUEUED lines appeared.
- Retries are a poor fit where the named difference is guard-static .bss order. The queue could leave out drafts whose reason names it.

**Four held byte matches on inline-helper statics (#1109, 2026-12-08).**

Lands four byte matches that lean batches M, N and P left in `drafts/` because their only unchecked relocations are to statics of inline helpers:

- `0x710069bc90` (CScourgeTongueSlashAttack, 856 bytes): 10 sites, the statics and guards of `UnkAll_SpitSend` and `UnkNone_SpitSend`.
- `0x71010907f0` (UnkTU2666, 1,136 bytes): 11 sites, `GameManagerIdTable()::s_table` and its guard.
- `0x7100c87b7c` (UnkTU2200, 620 bytes): 5 sites, `GameManagerIdTable()::s_table` and its guard.
- `0x7101197290` (UnkTU2730, 1,148 bytes): 16 sites, the statics and guards of `RumbleChannelsAll_l18cdfc`, `RumbleChannelsNone_l18cdfc` and `UnkMaskOf<UnkMusicMaskTag>::All` / `::None`.

Every one of the 42 sites was resolved from the object's relocation to its slot and target and is listed in `data/inline_statics.csv`; none is a callee, a global of another unit or a template instance call. The hand-written ceiling in `data/reloc_ceiling.csv` rises by 42 under the owner's standing approval for guard variables and statics of inline helpers (2026-12-04).

`check.py --update` shows no REGRESSION, DUPLICATE, REFS or hand-written RELOC line.

**lean-m: 12 matched and 3 proved functions, 45 drafts (#1107, 2026-12-08).**

Lean batch **lean-m**: positions 1 to 60 of lean-l's ranked pool, after removing lean-l's 60 and anything no longer `U` or already in drafts (60 functions, 48,144 B). Opus `lean-worker` agents ran with budget 4, `--per-worker 5`, `--order nearest` and Ghidra on, in waves of 8.

### Results

- **Attempted:** 60.
- **Matched by workers:** 12 (8,824 B). Of these, 3 are held back (below) and 1 more was matched by hand.
- **Byte matches now in `src/`:** 12 functions, 9,124 B: 0x7100fbcf00, 0x71001fc1c4, 0x71008404a4, 0x7100f11e48, 0x710010d6e8, 0x71004674d8, 0x71005ab53c, 0x7101196ccc, 0x7100f167c0, 0x7100540ad4, 0x710054fa58 (a permuter match) and 0x7100f16a30.
  - 0x7100f16a30 matched by hand once `UnkRewardsMode_b0242` got typed entries.
- **Proved registers-or-order (`NON_MATCHING(minor)`, verdict `proved`):** 3 functions, 2,368 B: 0x71001969d4 (996 B), 0x71001d8e18 (736 B) and 0x710043764c (636 B).
- **Drafts:** 45 new rows in `drafts/INDEX.csv`. That is 48 filed by the kit, minus 6 promoted, plus the 3 held matches.
- **Equivalence results that settled nothing:** 0x7100329114, 0x71003b6da4, 0x7100425268, 0x71004c52d4 and 0x7100cd5904 stay in drafts.

### Matches held back in drafts

- **0x7100292e20** (`UnkTU365_Collect_l292e20`): check.py could not verify 4 relocations. All 4 are calls to template instances, `refl_FindTyped<...>` for two reflected types.
- **0x7100c87b7c** (`UnkTU2200_SetupSamus_lc87b7c`): check.py could not verify 5 relocations. They are the guard variable and the static of an inline helper's local static table (`GameManagerIdTable()::s_table`).
- **0x7100759db8** (`CBreakableTileGroupComponent_OnTileChanged_l759db8`, a permuter match): landing it needs a tenth local declaration of a callee (0x710009ffd4). The generated clones declare that callee with another type, so decl_plan cannot plan a header for it.

### Fixes to existing files

- **`src/engine/scene/CSceneManager.cpp`:** the declaration of 0x71001fc1c4 now returns `bool`, as the original does. Every matched function in the file still matches.
- **`UnkTU2596_Rewards_ovb0242.cpp`:** `UnkRewardsMode_b0242` now has a typed entries array (`UnkRewardEntry_b0242`, with an `EntryKind` helper) where it had padding. All 9 functions in the file still match. 0x7100f167c0 and 0x7100f16a30 use the same type.
- **`CHecathonAIComponent_Touch_l5ab53c`:** a worker's gotos became an `IsBoosting` helper. The function still matches.
- **0x710043764c:** an offset cast became `CType::m_copyAssign`. The proof was rerun.
- **`UnkTU2730_RestoreVolumes_l196ccc`:** uses `base::RefCounted`, merged from main, in place of a copied counted type with its count in a union. Its element type is now `UnkRefElem_l196ccc`.
  - The function keeps `alignas(8)` on its mask word, as three other files in the tree do. Without it the score is 86.2%.
- **Declarations moved into headers.** hub_migrate moved 15 copied declarations into unit headers. By hand:
  - `g_unk_71726cb9c0` went into `CChozoRobotSoldierCannonShotAttack.h`.
  - Three handle globals went into `UnkTU259.h`.
  - The reflected-type getter 0x7100231c1c went into `UnkTU341.h`, typed `unk_static_init::UnkEnumType*`. Its four users include the header.
  - A new header, `include/game/UnkStateMachinePool.h`, holds the pool type that `UnkTU2594_Fill_lf11e48` and `CTunableAIManager/fn_7100da7e2c` defined separately.
- **`fn_71004674d8` has one declaration**, in `CChozoRobotSoldierCannonShotAttack.h`, with the matched definition's parameters `(self, const Matrix44& frame, f32 angle)`.
  - `PickBest_l4672a8`, which lean-o added, had declared it with two parameters. It now passes the frame by reference and the angle it already holds in s0.
  - Both functions still match.
- **A rename:** `UnkQuadCorners` in `UnkTU215_Upload_l1969d4` became `UnkQuadPoints_l1969d4`, because the name clashed with another type of the same name. The proof was rerun.

### Cost and the stop line

- **Total:** $58.90 (usage.py). Workers cost $46.60 and the coordinator $12.30.
- **Per matched KB:** $6.83 on the stop line's figure (12 matched, 8.6 KB). For workers alone it is $5.41.
- **Jobs that matched nothing:** $37.95 (64%).
- **The stop line:** it was first reached after 46 functions, at $5.65 per KB. The run went on past it with `--past-stop-line`, which the owner had allowed only until 2026-12-08 08:00 America/New_York.
  - That covered two more waves (14 functions), which ended by about 02:10.
  - The two waves added 3 matches. They raised the run's figure from $5.65 to $6.83 per matched KB.
- **Early stop rule:** it never triggered. It required at least 5 matches among the first 30 functions, and the run had 9.

### Kit notes (reusable)

- **Matches by attempt:** 3 on attempt 1, 4 on attempt 2, 4 on attempt 3 and 1 on attempt 4, out of 208 graded attempts. Functions with a reference matched 7 of 25; without one, 5 of 35.
- **A misread run rule.** The rule "workers never delete files" was read by early workers as also forbidding the draft copy. From wave 3 on, the prompt said to write `build/lean/drafts/<addr>.cpp` with the Write tool anyway and only skip the deletion.
- **No problems in the kit:** no job recovered, was requeued or gave up. No command was denied. Nothing in tool output read as an instruction.

### Gates on the merged tree

- **check.py `--update`:** passes. It reports no REGRESSION, DUPLICATE, REFS or hand-written RELOC line, and unchecked relocations stay at the ceiling. It still warns EQUIV-UNJUDGED for 8 functions that are not this run's.
- **Other checks that pass:**
  - `decl_check --strict --base origin/main` and `struct_check --base origin/main`
  - `fakematch --unset --strict`, `documented_unknowns --check` and `rename --check`
  - `equiv_test --prune` (no rows to remove) and `gen_commands --check`
  - `policy_check`
  - the tool tests
- **Drafts:** `drafts.py build-check --base origin/main` reports that the branch breaks no draft. The 40 drafts that fail to build fail on main too.

**lean-o: 9 matches and 3 proved minors from the tails of the small and 601-1,024-byte pools (#1106, 2026-12-08).**

Lean run lean-o: the tails of two pools that have paid. Queue of 87, re-filtered against `origin/main` (status `U`,
no `drafts/INDEX.csv` row, the one undone callee still not `O`/`m`, and not taken by lean-j, lean-l, lean-m or
lean-n): 55 leftovers of lean-j's small pool (24-600 bytes, one undone callee no header declares), then the 32
functions past position 120 of lean-l's ranked 601-1,024-byte pool. Opus `lean-worker`s, budget 4, 5 per worker,
`--order nearest`, Ghidra on.

**Stopped after two waves, at the stop line.** After the second wave (28 finished, 8 matched) `coord.py wave` printed
the stop line ($5.32 per matched KB against $5.00). The brief allowed going on with `--past-stop-line` until 08:00;
that command was denied by the session's permission classifier, so the run stopped there and lands what it has. 59
functions stay queued and untried (30 small, 29 large).

### Matched (9, 3,992 bytes)

- `0x71009f44b0` (CShockWaveComponent), `0x7100db40dc` (unit 2543), `0x710118a284` (unit 2726), `0x7100332338`
  (CAbilityShinespark), `0x71004672a8` and `0x7100465bf4` (CChozoRobotSoldierCannonShotAttack), `0x7100fc9808`
  (SGUISoundEventsSelector), `0x7100c976e4` (CActionInstance): worker matches, landed by `coord.py land`.
- `0x710122db9c` (unit 2772): registers-only from its worker; the permuter matched it by testing the flag before
  the two null checks.

### Proved equivalent (3, `NON_MATCHING(minor)`, 876 bytes)

`0x710032ac08`, `0x710032aad8` (CAbilityShinespark, the vertical and horizontal steer) and `0x7101188b18` (unit
2726): instruction order only, `proved` by the symbolic proof. The permuter brought the two shinespark functions
closer (27 to 15, 35 to 16 differing instructions) without a match; their texts are the workers'.

### Drafts (16)

Filed with graded rows. Worth a second look:
- `0x71001ce86c` (unit 259) matched on its worker's third attempt only with `fn_7100168f30` taking a trailing
  `f32` (the caller passes 0.0f in s0) and a flag typed `bool`; under the declarations the tree has, it does not.
  The filed text is the worker's last, not the matching one.
- `0x710092faa4` (CMeleeComponent) is one branch off (99.2%).
- `0x71011fd234` (CSpriteGrid): the original passes a third argument to `fn_71011b7ec0`, which its declaration
  and definition lack.

### Fixes to existing files

- `CAbilityShinespark_InitStates_l328408.cpp`: `fn_7100332338` declared with its real parameters (owner, dt); the
  delegate stores it type-erased through a cast. `fn_7100328408` still matches.
- `CAudioComponent_ClearSoundSlots` takes the `bool` its caller `fn_710118a284` passes (the body never reads it);
  every function in its file still matches.
- `fn_71011a2d7c` declared once, in `include/game/CScenario.h` (its unit), taking the scenario at
  `UnkGameManager::field_0x608`; `UnkTU2553_Exit_ldef930.cpp` uses it instead of a local prototype, still matching.
- `decl_plan`/`hub_migrate` moved 8 copied declarations into unit headers. Two new local types renamed with their
  file suffix (`UnkNode_ldb40dc`, `UnkActionEntry_lc976e4`); the two shinespark files share one
  `UnkShinesparkInput` text.

### Cost

17 transcripts (16 workers and the coordinator), all Opus: $21.13 API-equivalent, $6.37 per matched KB on the stop
line's figure over the 8 matches it counts ($4.59 workers only; coordinator $5.91); $10.24 (48%) on jobs where
nothing matched. With the permuter's match and the three proved minors, 4,868 bytes are done for $21.13 ($4.44 per
done KB). Matches came on attempt 2 (6), 3 (1) and 4 (1); one of the 8 had a reference match. By tier: small 8 of 25
plus 4 registers-only; large (601+ bytes) 0 of 3.

### Kit notes

- No `RECOVERED`, `REQUEUED` or `GAVE UP` lines.
- The job prompts carried the run rule "never delete files", which clashes with worker.md's step that deletes a
  non-matching file from `src/`; workers left them in place as told, and `coord.py file` moved them to `drafts/`
  without trouble.
- Recommendation: the large tail (601-1,024 bytes) went 0 of 3 and the small tail paid near the line; the next run
  on these pools should take the small leftovers only, or stop.

Gates on the merged tree: `check.py --update` (no REGRESSION, DUPLICATE, REFS or RELOC; the 8 EQUIV-UNJUDGED
warnings are on `main`'s functions), `decl_check --strict` PASS, `struct_check` PASS, `fakematch --unset --strict`,
`documented_unknowns --check`, `rename --check`, `equiv_test --prune` (0 rows), `name_check --strict`,
`gen_commands --check`, `policy_check` (0 problems), `drafts.py build-check` (none of this run's drafts among the
failures), port sweep and tool tests.

**lean-p: 1,025-1,400 byte band, 2 landed, 2 held on inline-helper statics, 17 drafts (#1105, 2026-12-08).**

Lean run `lean-p`: never-tried `U` functions of 1,025 to 1,400 bytes with exactly one undone callee, the largest band a lean run has tried. Opus `lean-worker`s, budget 4, `--per-worker 5`, `--order nearest`, Ghidra on.

**Queue.** The selection logic of the 601 to 1,024 byte runs (`leani_select.py`, ranked as lean-l's `rank.py`: reference match first, then a shared undone callee, then all callees declared, then `lined`), with the size bounds moved. The pool held 62 functions; the best 60 were queued (5 with a reference match by `lined`, 8 by prepare.py's count; 5 sharing an undone callee).

**Result.** Two waves, 21 functions attempted, 4 matched (4.6 KB), 1 order-only, 16 differ.

- Landed in `src/`, matching: `0x71000fb580` (UnkTU99, 1,140 B) and `0x7100fd90d8` (CTunableMusicManager, 1,260 B).
- Matched but held in `drafts/` because their unchecked relocations exceed the ceiling, and this run may not raise it:
  - `0x71010907f0` (UnkTU2666, 1,136 B): 11 relocations, all to `GameManagerIdTable()::s_table` and its guard, the static of an inline helper.
  - `0x7101197290` (UnkTU2730, 1,148 B): 16 relocations, to the statics of the inline helpers `RumbleChannelsAll_l18cdfc`, `RumbleChannelsNone_l18cdfc` and `UnkMaskOf<UnkMusicMaskTag>::All`, with their guards.

  Either lands once its ceiling is raised under the standing narrow approval for guard and inline-helper statics.
- `0x7100b6032c` (CPopUpComposition, 1,032 B) is order-only at 97.3%. Its loop counter's increment is scheduled after the `count - 1` compare. The permuter made no gain in 1,500 tries, and `equiv_test.py` was inconclusive, so it stays a draft.
- 16 drafts, filed with their differences. The two closest are at 84.5% (UnkTU2544, a stack frame 0x10 smaller) and 81.0% (CAsset resolve, a store order at the tail). The rest score between 4.5% and 59.8%. Most are within a few instructions in opcode order but differ in stack-slot layout, the folding of early null checks, or the placement of the tail block.

The pilot rule (stop if fewer than 4 of the first 20 attempted match) was met: in the order functions finished, the fourth match was the 16th function.

**Fixes to existing files.**
- `include/game/sound/CMusicManager/CTunableMusicManager.h`: `fn_7100fd90d8` now returns `bool`, as the original does (w0 is set on every path). Every caller discards the result.
- `hub_migrate` moved copied declarations into unit headers: `fn_7100dfef0c` and `fn_7100e010a0` into `UnkTU2553.h`, `fn_7100219c44` and `fn_710021a09c` into `UnkTU315.h`, `fn_7100fd73a4` (with its comment) into `CTunableMusicManager.h`, and `fn_710115649c` into `CFXComponent.h`.
- The CAbilityShinespark draft now calls `fn_710032f4cc` by its mapped name.

**Cost and stop line.** $26.48 API-equivalent: $5.79 per matched KB against the $5.00 line. Workers alone came to $20.89 ($4.57 per matched KB); $17.46 (66%) went to jobs that matched nothing. Matches came on attempt 1 (3) and attempt 3 (1), 3 of the 4 with a reference match. After two waves (21 functions, $5.04 per matched KB) `coord.py wave` printed the stop line. The run did not go past it: `--past-stop-line` was refused by the session's permission check, so 39 queued functions were not attempted. The queue in `build/lean/queue.json` can be continued.

**Kit notes.**
- No RECOVERED, REQUEUED or GAVE UP lines.
- The batch rule "workers never delete files" conflicts with `worker.md`, which deletes a non-matching `src/` file. In wave 1 some workers therefore wrote no draft copy. `coord.py file` filed every non-match from the `src/` file anyway.
- One worker left its last-graded text rather than its best text in `src/` (0x71006af438, filed at 11.5% where its best was 12.7%).

**Recommendation.** At this size the band pays about at the line ($4.57 per matched KB for workers alone). Two of four matches need ceiling raises for inline-helper statics, so a coordinator who may raise ceilings would see a higher rate of landed matches. If the band continues, keep budget 4 and prefer functions with a reference match: they matched 3 of 6, against 1 of 15 without one.

**lean-n: 8 functions into src (6 byte matches, 2 proved order), 33 drafts (#1104, 2026-12-08).**

Lean run **lean-n**: the lower-ranked half of lean-l's pool (#1099). The pool was 212 never-tried `U` functions of 601 to 1,024 bytes with exactly one undone callee, ranked by lean-l's `rank.py`. This run dropped lean-l's 60, and nothing else had to go: none had left `U` or gained a draft. Of the 152 left, lean-m took positions 1 to 60 and this run took 61 to 120 (60 functions, 47,660 B, 12 with a reference match). Settings: Opus `lean-worker`s, budget 4, `--per-worker 5`, `--order nearest`, Ghidra contexts, waves of 8.

**Stopped after 4 waves with 19 functions still queued.** The stop line ($5.00 per matched KB) printed before wave 4, at $5.48. The owner's lift allows going past it until 08:00 New York time, and wave 4 ran past the line on that lift. Wave 4 matched none of its 10 functions, so the coordinator ended the run there instead of spending more of the lift.

### Results

- **Attempted:** 41 functions, 31,824 B. Workers matched 6 (4,668 B) on attempts 1 (4), 2 (1) and 3 (1). 5 came back registers or order. 30 still differ.
- **Into `src/`, 8 functions, 5,784 B:**
  - **Byte matches (4,540 B):**
    - 0x71002a18ac `UnkTU365_Collect`
    - 0x71000f704c `UnkTU99_Teardown`
    - 0x71001d3320 `UnkTU259_BindUniforms`
    - 0x71006afec0 `CShakernautAIComponent_ScoreAngle`
    - 0x71005197f4 `CEmmySearchingAction_OnMessage`: matched by the permuter, then rewritten so its local has a real name. The rewritten text still matches.
    - 0x7100de13ac `CExplosionGfx_Update`: matched by the permuter.
  - **Order results, proved by the symbolic proof, landed as `NON_MATCHING(minor)` (1,244 B):**
    - 0x71006f3494 `UnkTU1110_Arcs`
    - 0x7100724408 `CBillboardCollisionComponent_Nearest`
- **Held in `drafts/` (both byte matches, 1,592 B):**
  - 0x710069bc90 `CScourgeTongueSlashAttack_OnEvent` (856 B). It has 10 unchecked relocations, all to the guard variables and statics of two inline helpers, `UnkAll_SpitSend()` and `UnkNone_SpitSend()`. The function's ceiling is 0, and this run raises no ceiling.
  - 0x71010949c0 `UnkTU2666_AppendMenuInfo` (736 B). It declares fn_71001336f0 and fn_7100ade544 with return types that differ from their matched definitions: an iterator with a destructor, and a table of value arrays. Landing it needs one shared type for each.
- **Registers-only still a draft:** 0x7100a2c200 `CTimelineComponent_Play` (97%, 6 registers). The permuter did not match it and `equiv_test` is inconclusive.
- **Drafts:** 33 new rows. The run's other non-matches are filed with their differences; the closest are 0x71009e6684 (96.6%, stack slots only), 0x71010befe0 (84.5%, block order) and 0x7100ed659c (83.7%).

### Changes to existing files

- **fn_7100914230 takes no argument.** The original loads nothing into x0, and the lifted body agrees. `UnkTU2563_Records_ovb0223.cpp` now calls it with no argument and casts its list, the way it already does for fn_71009088a0. All 20 functions in that file still match.
- **`include/game/UnkGameManager.h`:** a `u32 field_0x2284` is split out of `pad_0x2278`. 0x71006f3494 reads it, which replaces an offset cast into the padding. The layout is unchanged.
- **Declarations moved into headers** (`decl_plan` and `hub_migrate`): fn_7100914230 into `CLogicShapeComponent.h`, fn_710027e5a0 into `navmesh/CNavMesh.h`, fn_7100de0cb0 into `CExplosionGfx.h`, fn_710051d694 and fn_710051d698 into `behaviortree/CEmmySearchingAction.h`, and fn_710012c840 into `malloc.h`. Comments from the copies were carried into the headers. Two older drafts keep their own text because the headers' signatures do not fit their calls: `UnkTU2563/fn_7100e43acc.cpp` and `UnkTU2509/UnkTU2509_Circle_ld56930.cpp`.
- **A renamed local type:** `UnkMapNode` in the new 0x71000f704c file is now `UnkMapNode_l0f704c`, so the tree does not gain a second, different definition of `UnkMapNode` (`struct_check`).

### Cost

usage.py reports $37.64 API-equivalent: $9.80 per matched KB on the stop line's figure, which counts 3.8 KB of matches. Workers alone cost $30.23 ($7.87 per matched KB) and the coordinator $7.41. 68% went to jobs where nothing matched.

This is the lower-ranked half of the pool, with no reference match for most functions, and it costs about four and a half times as much per matched KB as lean-l ($2.11). **Recommendation:** don't run the remaining 19, or this pool's tail, again with Opus workers.

### Reusable findings

- **Byte-size loop guards.** Several functions that came close (0x7100558948, 0x710031a460, 0x710097c738 and 0x7100d49508) test an array's byte size (count times the element size) for zero where our code tests the count. No plain loop form reproduced it, and an existing match gets it only with a barrier. It is worth a look as a shared container helper.
- **Same-unit callees.** Three drafts look blocked by callees the original compiled in the same unit:
  - 0x7100e222a0: x0 is left unloaded for an unused `self` argument.
  - 0x71003d6be0: a tail call is lost because of an escaping stack copy.
  - 0x7100013484: an argument stays in a register across a same-unit call.

### Kit notes

No `RECOVERED`, `REQUEUED` or `GAVE UP` lines.

The job prompts added: never delete files and use no git command except `git grep`. Workers followed that, so non-matching files stayed in `src/` until `coord.py file` moved them, and some workers wrote no copy in `build/lean/drafts/`; filing handled both cases. One worker tried to delete its file under worker.md's instructions before reading the brief's rule. The permission system blocked the delete, and nobody ran it on the worker's behalf.

### Gates

On the merged tree all of these pass: `check.py --update` (no REGRESSION, DUPLICATE, REFS or RELOC; 8 EQUIV-UNJUDGED warnings for minors already on main), `decl_check --strict --base origin/main` (238 extra copies, unchanged), `struct_check`, `fakematch --unset --strict`, `documented_unknowns --check`, `rename --check`, `name_check --strict`, `equiv_test --prune` (0 rows), `drafts build-check --base origin/main` (0 broken), `policy_check`, `gen_commands --check`, `port_sweep` and the tool tests.

**lean-q: 1,401-2,048 B probe; fn_710074ab2c proved equivalent, six drafts (#1103, 2026-12-08).**

Lean batch `lean-q`, a probe of the 1,401–2,048-byte band: never-tried `U` functions with exactly one undone callee.

**The queue was much smaller than asked.** The selection logic from the 601–1,024 runs (`leani_select.py`), with the size bounds changed, found 55 functions in the band. Only 3 had an `alike` reference (lined ≥ 0.45). Only 7 had any reference prepare.py would give (alike, names or slot). The brief takes only functions with a reference match, so the queue was those 7, not 40. They ran as one wave, which was the whole pilot. The ranking was: alike reference first, then a callee shared with another member, then all callees declared, then the lined score.

**Result: 0 byte matches; 1 proved equivalent.** Opus workers, budget 4, Ghidra on, 27 graded attempts.

- `fn_710074ab2c` (CSwarmControllerComponent, 1,728 B): `order`, 98.6%. Six instructions are scheduled differently, all in the inlined loop that zeroes the new records when the returned vector grows. The permuter (1,500 tries) did not move it. `equiv_test.py` proves it by the symbolic proof, so it lands as `NON_MATCHING(minor)` with a `proved` row.
  - To land it, the declaration was reconciled. The update in `CSwarmControllerComponent_Update_ovb0006.cpp` had declared the function as returning a local self-freeing struct. It now uses the definition's declaration (`CRntVector<UnkSwarmRecord_l74b1ec>`) and frees the result with `CRntVector::Free()`. The record struct moves from `fn_710074b1ec.cpp` to `include/game/UnkSwarmRecord_l74b1ec.h`. All 9 functions of the update file still match. `fn_710074b1ec` is unchanged (already a proved minor).
- Six went to `drafts/`, each with its difference in its row:
  - `fn_7100db7b6c`: operations, 60%. An inlined state-add loop keeps the list's start in one register and tests count*8.
  - `fn_710069bfe8`: control flow, 37%. Choosing the turn track differs: 33 branches against 31.
  - `fn_71000ea448`: control flow, 29%. The branch for a path containing '/' compiles 26 instructions longer.
  - `fn_71002a3fb0`: control flow, 11%. The edge-matching chain and the loop's exit test.
  - `fn_7100706b10`: control flow, 4%. One address is computed twice where the original computes it once, and there is one extra branch.
  - `fn_710012ce70`: operations, 10%. Stack slots are 0x10 off, and the zeroing is in another place.

**What the failures have in common.** Five of the six are control-flow or stack-layout differences that run through the whole function, not local scheduling. At this size one early divergence (an inlined loop, an extra branch, a frame slot) shifts everything after it, and 4 attempts are not enough to find it. Workers also said try.py's diff output was cut off before the end of the function (one never saw past the first ~41 lines). The references were weak: 4 of the 7 functions had only a names or slot reference, with lined scores of 0.20–0.45. The one success was the function with the closest shape to a matched sibling (the record type and `fn_710074b1ec`). The band has few functions with references, and they do not pay: I would not run it again with this kit.

**Cost.** $9.46 API-equivalent: workers $8.06, coordinator $1.40. All of it was spent on jobs with no byte match, so the stop line's figure is undefined (no matched KB). The one proved minor counts as done (tier 2) but not in the stop line.

**Kit notes.**
- With no `RECOVERED`, `REQUEUED` or `GAVE UP` lines, every worker returned a result.
- With the run rule "never delete files", two workers wrote no `build/lean/drafts/<addr>.cpp`, and two wrote one that differed from the src file. `coord.py file` filed every one from the src text correctly.

Gates on the merged tree:
- check.py `--update`: no REGRESSION, DUPLICATE, REFS or RELOC lines; 0 mismatched relocations; unchecked relocations at the ceiling.
- decl_check `--strict` passes (multi-file 162 → 162). struct_check passes.
- These also pass: `fakematch --unset --strict`, documented_unknowns `--check`, rename `--check`, `equiv_test --prune` (0 rows), name_check, policy_check, gen_commands `--check`, and the tool tests (2,575 OK).
- drafts build-check: 40 drafts fail, the same 40 as before this run; none of the new drafts fails.

**Unit 210 particle quad builders: 20 proved equivalent, 12 drafts closer (#1102, 2026-12-08).**

The particle quad builders of unit 210 (0x7100170000 to 0x710018f200), from the lean-k and lean-r2kh drafts. They were rewritten onto the shared emitter layout (`include/game/UnkParticleEmitter.h`) in the form of the eight matched siblings. The work was done by hand, with the permuter, and with two scratch generators. Each generator tried every combination of the per-particle attributes (colour, alpha, texture pivot, texture scale) for one family shape.

None of the builders byte-matches. Twenty of them land as tier 2.

### Landed: twenty builders proved equivalent (27,224 bytes)

These are marked `NON_MATCHING(minor)`. Each was proved `proved` (symbolic) by `tools/equiv_test.py`, and the verdicts are in `data/equivalence.csv`. Every one differs from the original in registers or instruction order only.

| Group | Builders |
|---|---|
| Hoisted size, three differing instructions | 0x7100172498, 0x71001734ec, 0x71001744f8, 0x7100175520, 0x7100176528, 0x71001813f8, 0x71001833ec, 0x7100185370 |
| Hoisted size, more reordered (eight differing) | 0x71001843a0 |
| Other shapes | 0x7100170e8c, 0x7100177a38, 0x71001789c8, 0x7100178f94, 0x710017c9fc, 0x71001877c8, 0x7100188704, 0x71001896c0, 0x710018a638, 0x710018b5a8, 0x710018e288 |

The "other shapes" builders have a per-particle rotation or local axes. Their drafts were moved onto the shared layout, and that was enough for the proof.

In 0x710018b5a8, the draft was retired with `drafts.py absorb`. The source in `src/` is the draft's text with the promote note.

### Why none matches: the A57 floating-point load-balancing pass

In every hoisted-size builder, the last three differing instructions come from a register choice made after register allocation. No source form controls them. A hoisted-size builder has one size for all particles, so it works out the corner offsets once before the loop.

1. In the loop preheader, the AArch64 A57 FP load-balancing pass groups the multiply chains of the size terms. It colours the chains by parity. It then recolours a leftover chain through the register scavenger, which takes the first free register of the wanted parity.
2. In our build, the greedy allocator gives the product term the same register as the original.
3. The pass then moves the width product chain to another odd register.
4. The post-RA scheduler then swaps the width and height adds. Turning the post-RA scheduler off confirmed that it causes this swap.

In the original, the chain sets or their parity came out differently. Statement order in the source does not reach the pre-RA schedule here, so no source change moved the register. The permuter also found no match: 4000 iterations for each of 32 functions.

### Shape facts per sub-family (reusable)

**Hoisted size** (one size and rotation, offsets worked out before the loop):
- Write the four size factors (`addX`, `addY`, `mulX`, `mulY`) before the axis call to 0x710016fa84. Written after it, two callee-saved registers swap.
- Write the width and height sums as separate part terms (`sumPartX`, `sumPartY`, `productPartX`, `productPartY`), then add them. This fixes the order and leaves only the three-instruction A57 difference.
- Write the alpha as a `const u32&` that is read after the colour stores.
- Whether the position goes through a `u32 particle = indices[i]` local or indexes directly differs from function to function. The generator tries both.

**Per-particle size, axis worked out once** (rotation shared, sizes read per particle inside the loop):
- Read the position before the two sizes.
- Write the factors in this order: `add`, `addX = add * scale.x`, `addY`, then `mul`, `mulX = scale.x * mul`, `mulY`.
- A per-particle texture pivot or scale is read before the angle. A shared one is read after the half-angle terms.
- With these changes, eleven drafts reach order-only differences of about ten instructions (below).
- What still differs: one multiply has its operands the other way round (the y component of width times the forward axis), and the size adds come in another order.
- The symbolic proof stops at the first call in the loop. It reports "a load from the same address at another point among the stores and calls". The renaming walk stops at the commuted multiply. So this sub-family stays in drafts.

**Operations** (0x710017da08 and its siblings, with texture corners worked out once before the loop):
- The operations are the same as the original's, but the values go to other spill slots. The original spills the first texture corner before the size factors.
- No preheader order tried moved the slots: halves before factors, factors after the corner values, cos before sin, and texture vectors.

### Drafts improved

Rows were regraded with `drafts.py grade --write`.

| Draft | Before | After |
|---|---|---|
| 0x7100175fd8 | 140 differing (58.8%) | 10 (97.1%) |
| 0x7100181eb0 | 140 differing (58.8%) | 10 (97.1%) |
| 0x7100171f20 | 38 | 10 |
| 0x7100172f78 | 27 | 10 |
| 0x7100173fa4 | 23 | 10 |
| 0x7100174fb4 | 46 | 10 |
| 0x7100177f94 | 29 | 10 |
| 0x7100180e8c | 46 | 10 |
| 0x7100185dec | 29 | 10 |
| 0x71001784c8 | 14 | 8 |
| 0x7100171420 | 33 | 22 |

0x7100187d08 was rewritten onto the shared layout at the same grade. All of these are now on the shared layout and in the forms above.

### Still differing, by group

- **Hoisted size, not proved: 0x7100171420 and 0x71001784c8.** Order only, with 22 and 8 differing instructions. The proof stops on the loop back edge, where the original and ours keep a value in two different callee-saved registers.
- **Per-particle size: 0x7100171f20, 0x7100172f78, 0x7100173fa4, 0x7100174fb4, 0x7100175fd8, 0x7100177f94, 0x7100180e8c, 0x7100181eb0, 0x7100185dec, 0x7100187d08.** Each is order only, with ten differing instructions: the commuted multiply and the add order described above. None is proved.
- **Per-particle size, older lean-d forms: 0x7100176fc8, 0x7100182ea0, 0x7100183e6c, 0x7100184e20, 0x7100186d90.** These were left as they were: their own drafts are at eight differing instructions, two closer than the generated form. They are not proved, for the same reason as the group above.
- **Operations: 0x710017da08, 0x7100179a1c, 0x710017ba40, 0x710017e9cc, 0x710017aa34, 0x710018f148, 0x71001708fc, 0x710017ef58, 0x7100188220, 0x71001891a8, 0x710018a134, 0x710017f468, 0x710018bafc, 0x710017afe0, 0x710017bfcc, 0x710017cfac, 0x7100188c98, 0x7100179fd0.** These have other operations or other instruction counts, between 0% and 84% similar. They are unchanged. 0x710017aa34, 0x710018f148 and 0x71001708fc need a hand conversion to the shared layout: colour subscripting, member names, and a helper.

**base::core::CAsset: asset_id (an AssetID) at 0x8 and the reloading flag at 0x50 (#1101, 2026-12-08).**

`base::core::CAsset` was `pad_0x8[0x4c]` plus `ref_count` at +0x54 (#1083). This lays out two more of its members from the class's own unit (tools/tu_map.py unit 24) and the asset caches. It adds two rows to `data/class_members.csv` and one to `data/class_member_types.csv` (`base::core::AssetID`, base/core/AssetID.h). `include/reflected/base/core/CAsset.h` is regenerated from them.

- +0x8 is a `base::core::AssetID`, `asset_id` (inferred name).
- +0x50 is a `bool`, `reloading` (inferred name).
- +0x18 to +0x4f stays a pad, `pad_0x18[0x38]`: the object at +0x18 and the pointer at +0x48 have no type name (below).

**This frees no function.** Every `reflection-open` function that reached `pad_0x8` now reaches `pad_0x18` instead. The census does not move.

**The estimate in #1083 was too high.** It said about 91 functions in classes derived from CAsset are held only by the pad. A scan of every `open` function's reach (the holder sets `--why` reports) found 98 that reach CAsset's pad after merging main. Only 17 of them have CAsset as their only holder: CAsset's own reflection functions and those of subclasses with no placeholders of their own. The other 81 are also held by their own class's placeholders:
- `CAudioPreset` (11), `CAnimationResource` (10), `CCurveResource` (10), `CActorDef` (8), `CCharClass` with `CActorDef` (8), `CDynamicSmartLinkRules` (8), `CRes` (7), `CRenderRes` with `CRes` (7), `CActionSet` (7), and a few `CDroppableComponent` functions.
- An example: `--why` on `CAnimationResource::refl_AddFields` lists `pad_0x58` of CAnimationResource beside CAsset's pad.

**Seven held byte matches to src (inline-helper statics, ceiling +74) (#1100, 2026-12-08).**

Seven byte matches that lean runs J and L left in `drafts/` move to `src/`: 0x7100436284, 0x7100452268, 0x71007738c8, 0x71007fcae4, 0x7101074560, 0x7101091740 and 0x71010ef5a4. Each was held only because its unchecked relocations exceeded a ceiling of 0.

`data/reloc_ceiling.csv` rises by 74 for the hand-written tree (12,478 to 12,552), one row per function. This is the standing narrow approval (owner, 2026-12-04): every unchecked site is a guard variable or the static of an inline helper. The coordinator checked all 74 sites one by one: each GOT slot the original uses resolves to the address `data/inline_statics.csv` already records for that symbol.

| function | sites | helpers |
|---|---|---|
| 0x7100436284 | 22 | `UnkAll_SpitSend`, `UnkNone_SpitSend` |
| 0x7100452268 | 23 | `GameManagerIdTable`, `UnkAll_SpitSend`, `UnkNone_SpitSend` |
| 0x71007738c8 | 8 | `UnkAll_SpitSend`, `UnkNone_SpitSend` |
| 0x71007fcae4 | 3 | `base::global::EnsureStringPool` |
| 0x7101074560 | 4 | `base::global::EnsureStringPool` |
| 0x7101091740 | 8 | `UnkMaskOf<UnkMusicMaskTag>::All` and `None` |
| 0x71010ef5a4 | 6 | `GameManagerIdTable` |

Left in drafts, outside that approval or not yet compared: the five that use `refl_GetStrIdTable`'s static with its destructor, the three that use their own local statics, and 0x71010bf250 (its own jump table, not yet compared with the original's).

`check.py --version 2.1.0 --update`: no REGRESSION, DUPLICATE, REFS or RELOC line.

**lean-l: 19 matches and 4 proved minors from 601-1,024 byte functions with one undone callee; 14 matches held on reloc ceilings (#1099, 2026-12-08).**

Lean run **lean-l**, the follow-on to lean-i: never-tried `U` functions of 601 to 1,024 bytes with exactly one undone callee. The selection (lean-i's script, rerun on current `origin/main`) found 212 such functions; none of them was in lean-i's 60, already done or drafted. The 60 taken were ranked with a reference match first (`lined` 0.45 or more: all 60), then sharing an undone callee with another candidate (22), then all callees declared, then `lined`. No widening to 1,025 to 1,400 bytes was needed.

Settings: Opus `lean-worker`, budget 4, `--per-worker 5`, `--order nearest`, Ghidra on, waves of 8 (6 waves, 44 jobs).

**Results (60 attempted, 45,320 bytes)**
- 32 matched by workers. One more, fn_710103fc88, matched after a coordinator fix (below). 33 matched in all.
- 13 of the 32 matched on attempt 1, 13 on attempt 2, 5 on attempt 3 and 1 on attempt 4. Of the matches, 29 had a reference match and 2 did not. 4 of the 22 failures had no reference.
- **Landed in `src/`:** 19 matching functions (14,632 bytes) and 4 registers-or-order functions. The permuter's free try brought fn_710081aad8 to a match, but its text read like generated code (temporary copies and double negations), so the readable text was kept. That text and three others are `proved` (`NON_MATCHING(minor)`): fn_710081aad8 by the renaming walk, and fn_7100e99a64, fn_7100e98768 and fn_71001dc0a0 by the symbolic proof. Together they are 2,980 bytes.
- **Held in `drafts/` (14 matches, 10,256 bytes):** these match byte for byte but name targets `check.py` does not compare, and this run raises no ceiling. Each row of `drafts/INDEX.csv` gives the target's kind:
  - statics and guards of inline helpers:
    - `UnkAll_SpitSend` and `UnkNone_SpitSend`: fn_7100436284, fn_71007738c8
    - `GameManagerIdTable` and `UnkAll_SpitSend`: fn_7100452268
    - `EnsureStringPool`'s `s_holder`: fn_71007fcae4, fn_7101074560
    - `refl_GetStrIdTable<485331507348>::s_table`, with its guard and destructor: fn_7100dff948, fn_7100e0014c, fn_7100e003ac, fn_7101200c78, fn_7101201054
    - `UnkMaskOf<UnkMusicMaskTag>::All` and `None`: fn_7101091740
  - the function's own local static and its guard: fn_7100dadb30 (`s_desc`), fn_710114c618 (`s_desc`), fn_71010885d0 (`s_official`).
- **Not proved:** 2 registers-or-order drafts, fn_7100449bdc and fn_71009b170c, where `equiv_test.py` was inconclusive. They stay drafts.
- **Not matched:** 22 functions are filed as graded drafts. The nearest are fn_710062e3bc (99.5%, one `fcsel` operand order), fn_7100c12c00 (98%, the counter type of `UnkSplitStrIds`'s fill loop), fn_710021eed0 (92%), fn_7100e00640 (88%, two temporaries share a stack slot) and fn_710050d964 (87%).

**Fixes to existing files** (every function in each touched file still matches)
- fn_7100fb7a1c returns `bool` (declaration in `CAccessPointComponent/fn_7100a6faf0.cpp`, now in `game/UnkTU2615.h`).
- fn_7100e003ac and fn_7100e00640 return the entity (`void*`) in `UnkTU2553_Manager_ovb0205.cpp`.
- fn_7100b31464 is declared with its real parameters in `GUI/CIngameMenu/fn_7100b2de48.cpp`, cast where it is registered as a callback. fn_7100b30fa0 matches only in the same file as fn_7100b31464, so `CIngameMenu_ForwardToMissionLog_lb31464.cpp` defines both, and its separate draft was absorbed. `coord.py stats` counts fn_7100b30fa0 as `held` for that reason, but it is in `src/` and matches.
- fn_710103693c (in `UnkTU2647_Copy_l036fb8.cpp`) takes `UnkNoArg`: its callers leave x1 unloaded. That made fn_710103fc88 match.
- `GetOrGrowOwnedListAt` and fn_7100288a0c are declared once in `game/UnkTU364.h`. `CNavMeshGenerator_Reapply.cpp` (fn_7100288950) now uses the real list type (`CRntVector<UnkOwnedList>`) instead of a second, differently typed declaration.
- `g_unk_7172740ff0` moved into `game/UnkTU1501.h`. `UnkTU2553_Preload_ldfef0c.cpp` uses `game/UnkSphereEntry.h` instead of a second definition of `UnkSphereEntry`.
- `decl_plan` and `hub_migrate` moved 21 copied declarations into unit headers. `include/game/UnkTU302.h` is new.

**For a reviewer**
- `CDeviceNX_List_l02e468.cpp` keeps `CFilePathStrId` in anonymous unions (fakematch lists them). This is the repository's idiom for a member whose constructor the original does not run, as in `UnkOwnedList.h`.
- `UnkTU2648_FindOrAddLower_l03fc88.cpp` views its inline string's storage through a cast (`offset-form`).

**Reusable findings**
- A float kept in a general-purpose register matched as a one-member struct copied whole (fn_71009ea7f4).
- Giving each `SendActionToTrack` mode/mask pair a function-scope local split the shared stack slots (fn_7100452268).
- A `switch` on an in-range bool, with the near branch's locals declared before `default`, gives the two branches their own stack slots (fn_7100436284).
- A `u32 i` search loop with an early `return &x[i]` and `return &x[i]` after the loop lines up with the inlined key-array search (fn_710101f154's first search; fn_710101eee8 and fn_710101f3d4 can reuse it).

**Kit notes**
- The coordinator's addendum to the job prompts forbade `rm`, so the workers of wave 1 could not delete non-matching `src/` files. `git clean -f` was denied to the coordinator, so the files were not deleted by other means. From wave 2 on, workers left each non-matching file in place with its best-graded text, and `coord.py file` filed it as a draft and removed it. One wave-1 file held a later, lower-scoring text than the worker's draft; the draft's text was put back before filing.
- No `RECOVERED`, `REQUEUED` or `GAVE UP` lines.

**Cost** (`usage.py`, API-equivalent): $47.81 in all, $2.11 per matched KB for the stop line, which is $5.00 and was never reached. Workers alone cost $35.35 ($1.56 per matched KB), and the coordinator $12.46. Jobs where nothing matched cost $17.52 (37%). The median start was 8,166 tokens. Recommendation: keep this band and budget 4, since 6 of the 32 matches came on attempts 3 and 4. Before landing, check whether a match names an inline-helper static: 14 of the 32 were held for that alone. A ceiling raise for those statics (the standing narrow approval) would land them at no further model cost.

**Gates** on the merged tree: `check.py --update` has no REGRESSION, DUPLICATE, REFS or RELOC line. Its eight EQUIV-UNJUDGED warnings are minors already on `main`. `decl_check --strict` and `struct_check` PASS against `origin/main`. `fakematch --unset --strict`, `documented_unknowns --check`, `rename --check`, `name_check --strict`, `equiv_test --prune` (0 rows), `drafts.py build-check --base origin/main` (0 broken, 0 new failures), `policy_check` and `gen_commands --check` all pass. The tool tests (`unittest discover -s tools/tests`) pass. `port_sweep --jobs 8` passes too: its only duplicate definitions are 3 that `flag_id/` and `lifted/` already shared.

**lean-k: eight unit-210 particle quad builders match on one shared emitter layout (#1098, 2026-12-08).**

Run `lean-k` retried the unit-210 particle quad builders (drafts tagged `lean-r2kh`) whose blocker was the loop counter. Each retry used the countdown loop that #1092 found. Eight functions now match. All eight are billboard builders that call the axis helper (`fn_710016fa84`) once per particle. Together they are 11,092 bytes, all `O`, with no steering form.

**What matched.**

| Function | Size | Per-particle attributes besides size and rotation |
|---|---|---|
| 0x7100181930 | 1408 | colour, texture scale |
| 0x7100175a58 | 1408 | colour, texture pivot |
| 0x71001848a0 | 1408 | colour, alpha |
| 0x7100176a4c | 1404 | alpha, texture pivot |
| 0x7100182924 | 1404 | alpha, texture scale |
| 0x7100173a28 | 1404 | texture pivot, texture scale |
| 0x7100186830 | 1376 | alpha |
| 0x7100185888 | 1380 | colour |

**One shared layout.** All eight use one emitter layout, in a new header of its own: `include/game/UnkParticleEmitter.h`.
- Every per-particle attribute is the same small struct (`UnkParticleAttr<T>`: a default `value`, a `values` array, and `Get`), placed every 0x28 or 0x20 bytes from 0x68.
- The header also holds the vertex and quad types.
- `fn_710016fa84` is now declared once, in `include/game/UnkTU210.h`, with the pointer signature its definition in `src/game_lo` has.
- The other drafts keep their own placeholder layouts. Moving them onto this header is the next step for this family.

**How they matched.** No worker matched a function: 44 of 60 came back as registers or order only. The matches came after the workers:
1. **Permuter.** The registers-only drafts went through three permuter rounds. On the second round, 0x7100181930 and 0x7100175a58 matched from texts one round had already moved closer.
2. **Cleanup.** The permuter's matching texts carried throwaway temporaries and negated operands. Each was rewritten by hand into a plain form, and checked again after each edit. One more permuter pass found the last operand order for 0x7100175a58.
3. **Siblings.** The cleaned form was then applied to six siblings that differ only in which attributes are per particle. Each matched at once or after one change.

**Source forms this family needs.** Reusable for the remaining builders:
- The countdown loop, as in #1092: `for (u32 i = 0, left = self->count; left != 0; left--, i++)`, with `indices` taken inside the loop.
- The position reference is the first line of the loop body, before the two size reads.
- The size terms are written as `sumX = a.x + b.x; sumPartY = addY * (a.y + b.y); sumPartX = addX * sumX; productPartX = a.x * b.x * mulX; productPartY = a.y * b.y * mulY;`, then width, then height.
- The rotation is passed inline to the axis call.
- Texture u and v are written as `(...) * scale + 0.5f`.
- Where the four `size * (flags & 2|1)` factors are computed depends on the function:
  - after the direction transform in 0x7100181930, 0x7100175a58 and 0x71001848a0;
  - before it in the other five.

  Both placements are honest source. Try both.

**What did not match.**

| Group | Functions | What still differs |
|---|---|---|
| `order`, size pair | 0x71001813f8, 0x71001734ec, 0x7100175520, 0x71001744f8, 0x7100176528, 0x71001833ec, 0x7100172498, 0x71001843a0, 0x71001784c8, 0x7100185370, 0x7100178f94 and others | The size_x/size_y pair is held in swapped s-registers, or the size products are scheduled in another order. All are at 90 to 97%. |
| UV terms hoisted (the angle is one value) | 0x710017c9fc, 0x710018b5a8, 0x710018a638, 0x71001896c0, 0x7100188704, 0x710017cfac, 0x710017bfcc, 0x71001789c8 | The loop lines up. The scheduling and spills before the axis call differ. The matched form above adds a spill in this sub-family. |
| `operations` before the loop | 0x710017e9cc, 0x710017da08, 0x710017aa34, 0x7100179a1c, 0x710017ba40, 0x710017ef58, 0x710018bafc | Spills and register choice before the loop. 80 to 94%. |
| `operations`, hoisted size | 0x710017f468, 0x710018a134, 0x71001891a8, 0x710018f148, 0x71001708fc, 0x7100188220 | `size.value` loads as one `ldp` where the original has two `ldr`s, or the function is two instructions short. |

- **Proofs.** None of the registers-only drafts has a proof, so none lands as `NON_MATCHING(minor)`. As #1092 found, `equiv_test.py` stops at the first call inside the loop.
- **Drafts kept.** Three drafts already there were closer than the new attempts, so they stay unchanged: 0x71001803ec, 0x71001872c0 and 0x7100177514.
- **Drafts refiled.** Every other draft in the queue is refiled under its unit name with a new grade. Most went from 20 to 60% up to 85 to 98%, `registers or order`.

**Run figures.**
- **Queue.** 60 functions, Opus workers, budget 4, 5 functions per worker, `--order nearest`, Ghidra on.
- **Pilot.** 12 functions: no match, 5 registers or order only. By the brief's rule, it continued.
- **Waves.** The second wave (40 functions) brought the run to the stop line: 52 functions finished, nothing matched, $30.51. The last 8 functions ran with `--past-stop-line` under the owner's lift, which runs until 2026-12-08 08:00 America/New_York; that wave started on 2026-12-07 at about 23:30.
- **Cost.**
  - Total: $45.40 API-equivalent. Workers $31.28; coordinator $14.12, which includes the permuter follow-up and the cleanup by hand.
  - Per KB: $4.19 per matched KB over the 10.8 KB that matched. `usage.py` counts only worker matches, so it reports no match for this run. 
  - Median worker start: 7,828 tokens. `matched_on_attempt`: none, since no worker matched.
- **Kit notes.**
  - Workers may not run `rm`, so they left each non-matching file in `src/`. `coord.py file` filed those files and removed them, as it is built to do. Nothing was `RECOVERED`, `REQUEUED` or `GAVE UP`.
  - Two workers copied a file with a one-line Python command instead of the Write tool, against the run's rule. Both say the content was identical.

**Recommendation.** For the rest of this family, skip model workers. Move each remaining builder onto `UnkParticleEmitter.h`, write it in the matched form, and run `permute.py` from the clean text. Worker retries mostly reached `order` and stopped there. The permuter, starting from a clean text, closed the last step.

**CUsableComponent: thirteen members laid out from their readers (partial) (#1097, 2026-12-08).**

A partial layout of `CUsableComponent`. Thirteen members of its 0x500 unlaid-out bytes now have a type and an inferred name, each with its readers and writers in a new `data/class_members.csv` row. One `data/class_member_types.csv` row adds `CCharClassUsableComponent*`. `include/reflected/CUsableComponent.h` is regenerated from them. Code, function status and drafts are unchanged. No documented unknowns are added.

**No function is freed.** Three regions stay as `pad_` arrays because each is a value type shared with other classes that has no name yet (see "What remains"). So the class's ~103 `reflection-open` functions stay open. The two pad arrays (0xc0 and 0x43e bytes) become eight smaller ones, and every new member is real.

`CCharClassUsableComponent`, the second class in the brief, needed nothing: its header was already free of placeholders (every byte reflected).

**lean-j: 20 matches and 6 proved minors from the one-undeclared-callee pool (#1096, 2026-12-07).**

Lean run `lean-j`: 60 functions of the not-ready pool's sub-group *one undone callee that no header declares* (24 to 600 bytes, never tried; filtered against `origin/main` and lean-g's branch so nothing lean-e/f/g took is repeated), ranked by `prepare.py --order nearest`. Opus lean-workers, budget 4, up to 5 functions of one unit per worker, Ghidra on, waves of 8.

**Result.** 22 of 60 matched (36.7%); 20 land as `O` (8,120 bytes), 6 registers-or-order results land as `NON_MATCHING(minor)` with a `proved` verdict (2,092 bytes), 3 matches are held in `drafts/` on unchecked relocations, 31 other functions are filed as drafts.

- **Matched and landed (20):** `fn_7100989ba4`, `fn_710098aa68` (CSamusAirMovementState::CParams), `fn_7100fbad10` (lua_bind), `fn_710021ecb4` (UnkTU324), `fn_7101108004`, `fn_71010ffeb8`, `fn_71011106f4` (UnkTU2702), `fn_7101059344` (SLogicPathNode), `fn_7100eb2eac` (UnkTU2566), `fn_7100b34034` (UnkTU1686), `fn_7100fbcd00` (lua_lib), `fn_71002ac84c` (SNavMeshPath), `fn_710009b594` (reflection), `fn_71006a01f8`, `fn_710069fbf4` (CScourgeAIComponent), `fn_7100c03dd0` (SCameraRailNode), `fn_71009f7774` (CShockWavePoolComponent), `fn_71000f95b0` (UnkTU99), `fn_71001afe88` (UnkTU237), `fn_7100dad7d4` (CTunableAIManager).
- **Proved minors (6), `tools/equiv_test.py` verdict `proved`:** `fn_7100095774` (walk), `fn_7100977864` (walk), `fn_710081c220` (walk), `fn_710059bea4` (symbolic), `fn_710074d654` (symbolic), `fn_710074e028` (symbolic). The permuter matched `fn_710059bea4` only with a double negation in a sum of squares; that text was put back in its readable form, which is registers-or-order and proved.
- **Held matches (3), in `drafts/` with `match` rows:** each needs `check.py --raise-reloc-ceiling`, which this run does not use.
  - `fn_71010873f0`: 6 GOT relocations to an inline helper's static and its guard (`refl_GetStrIdTable<...>::s_table`).
  - `fn_71010bf250`: 1 section relocation, the function's own switch jump table.
  - `fn_71010ef5a4` (matched by the permuter): 6 GOT relocations to `GameManagerIdTable()::s_table` and its guard.
- **Held on declarations (2):** `fn_7100dec088` (order, its existing declaration takes `UnkGameManager*`; the draft would need a cast) and `fn_7100d56930` (order, its callee `fn_710012c840` is declared with `src/engine/SystemStartup.cpp`'s own local types).
- **Not matched:** 9 more registers-or-order drafts that no proof settles (4 `inconclusive`, 3 `tested`, 1 `fail`), and 20 drafts differing in calls, control flow or operations. Each row's note says what differs. Recurring causes:
  - a callee in the same unit that the compiler could see, which allows a tail call or a reload to be dropped (`fn_710021cc9c`, `fn_710002e224`);
  - an unfolded boolean the original tests after a loop (`fn_71001931dc`, `fn_7100025d10`);
  - a loop whose first entry is peeled (`fn_7100eed4b0`);
  - float or integer values kept in the other register class (`fn_710012dd70`, `fn_7100ea5408`).

**Existing files changed.** Declarations that the matches proved wrong; every matched function in the touched files still matches (check.py):
- `fn_710021ecb4` returns `s32` (`UnkTU322_Video_ovb0246.cpp`).
- `fn_71010bf250` returns `int` (`UnkTU2666_lua_ovb0163.cpp`).
- `fn_71010ffeb8` returns `bool` (`UnkTU2702_Ai_ovb0264.cpp`).
- `fn_7100eb2eac` is `bool (UnkMinimapManager_leb2eac*, const CStrId*)`; its callback-table entry in `CMinimapManager.cpp` is cast the way the neighbouring bool callbacks already are.
- `fn_7100080bd0`'s definition takes the frame-source argument its callers pass in x0, which it does not read.

**Shared declarations.**
- `hub_migrate` moved 13 copied symbols into unit headers. Its plan for `fn_7100d59994` was dropped: three files keep incompatible copies, and `origin/main` had already reduced the symbol to one declaration.
- Moved by hand:
  - `UnkAirRequest_B71a6` and `fn_71009a609c` to a header of their own (`include/game/UnkAirRequest_B71a6.h`);
  - the GUI event name table to `game/UnkGuiEvent.h`;
  - the autofocus tunable `g_unk_717270f910` to `include/game/CAutofocusAimCameraCtrlTunable.h`;
  - `fn_7100fbdfd0` to `game/lua_lib.h`;
  - `fn_710034f544` to `game/UnkTU437.h`.
- `decl_check` goes 163 to 162 multi-file symbols against `origin/main`.
- The new file's private view of the GUI event was renamed `UnkGuiEventView_lb34034`, so the name `UnkGuiEventView` keeps one definition.
- `data/documented_unknowns.csv` lists the new file that clears `CFunction::field_0xb1`.

**Cost.**
- `usage.py`: $40.97 API-equivalent across 50 transcripts. Stop-line figure $4.61 per matched KB (line $5.00; not crossed, `--past-stop-line` not used). Workers only $3.22 per KB; coordinator $12.36; 45% spent on jobs where nothing matched.
- Matches by attempt: 7 on the 1st, 7 on the 2nd, 4 on the 3rd, 4 on the 4th. 16 of 48 functions with a reference match matched, and 6 of 12 without one.
- Permuter: 18 registers-only drafts tried, 2 matched, 4 brought closer (texts in `build/permute/`, not applied).

**Kit notes.**
- Under the no-`rm` shell rule, workers could not delete a non-matching file from `src/`. `coord.py file` removed each one, but it files the text the worker last graded there, not the better copy in `build/lean/drafts/`. Eight rows are therefore filed below the worker's best: `fn_71009778e8`, `fn_7101100d0c`, `fn_71006ae820`, `fn_71001087a8`, `fn_71000eb420`, `fn_7100ea5408`, `fn_710012dd70`, `fn_71008199a0`. Worth a kit change: prefer the closer of the two when filing.
- Worker rule breaches, all without effect on the tree:
  - one worker deleted its own non-matching file with a one-line Python `os.remove` before the brief said to leave such files;
  - four ran `git rm --cached --ignore-unmatch` on an untracked path;
  - two had a delete refused by the permission check.
- No `RECOVERED`, `REQUEUED` or `GAVE UP` lines.
- Recommendation: keep budget 4 for this pool, since 4 of 22 matches came on the 4th attempt.

Gates on the merged tree: `check.py --update` (no REGRESSION, DUPLICATE, EQUIV, REFS or hand-written RELOC; 8 pre-existing EQUIV-UNJUDGED warnings), `decl_check --strict --base origin/main` PASS, `struct_check --base origin/main` PASS, `fakematch --unset --strict` (only the 5 marked reads of the original's own), `documented_unknowns --check`, `rename --check`, `name_check --strict`, `equiv_test --prune` (0 stale), `drafts.py build-check` (40 drafts that do not build, none of this run's), `policy_check`, `gen_commands --check`, the port sweep and the tool tests.

**Ten held byte matches to src (inline-helper statics, ceiling +104) (#1095, 2026-12-07).**

Ten byte matches that lean run I left in `drafts/` move to `src/`: 0x71003f7488, 0x710042d88c, 0x710044a790, 0x710045c5e8, 0x710082e5ec, 0x71007a63fc, 0x7100fd8404, 0x71011403b0, 0x7101187f44 and 0x710118ba9c. Each was held only because its unchecked relocations exceeded a ceiling of 0.

`data/reloc_ceiling.csv` rises by 104 for the hand-written tree (12,374 to 12,478), one row per function. This is the standing narrow approval (owner, 2026-12-04): every unchecked site is a guard variable or the static of an inline helper. The coordinator checked all 104 sites one by one: each GOT slot the original uses resolves to the address `data/inline_statics.csv` already records for that symbol.

| function | sites | helpers |
|---|---|---|
| 0x71003f7488 | 18 | `UnkAll_SpitSend`, `UnkNone_SpitSend` |
| 0x710042d88c | 18 | `UnkAll_SpitSend`, `UnkNone_SpitSend` |
| 0x710044a790 | 8 | `UnkAll_SpitSend`, `UnkNone_SpitSend` |
| 0x710045c5e8 | 8 | `UnkAll_SpitSend`, `UnkNone_SpitSend` |
| 0x710082e5ec | 8 | `UnkAll_SpitSend`, `UnkNone_SpitSend` |
| 0x71007a63fc | 4 | `base::global::EnsureFilePathPool` |
| 0x7100fd8404 | 7 | `UnkMaskOf<UnkMusicMaskTag>::All` and `None` |
| 0x71011403b0 | 5 | `GameManagerIdTable` |
| 0x7101187f44 | 8 | `RumbleChannelsAll_l18cdfc`, `RumbleChannelsNone_l18cdfc` |
| 0x710118ba9c | 20 | the music-mask and rumble-channel helpers above |

Left in drafts, outside that approval: 0x71011f3f88 and 0x7100e9cd0c. Each also references a helper that exists for that one function only and has no recorded address (`ModelUpdaterId_l1f3f88`, `StaticName_71726a47a8`), which is the function's own local static in effect; that kind waits on the owner's decision.

`check.py --version 2.1.0 --update`: no REGRESSION, DUPLICATE, REFS or RELOC line; O 96,596, m 603, M 342.

**lean-i: 60 functions of 601 to 1,024 bytes with one undone callee; 15 land, 13 matches held (#1094, 2026-12-07).**

This is lean batch **lean-i**: 60 never-tried `U` functions of 601 to 1,024 bytes, each with exactly one undone callee that is already declared in an `include/` header. It is the first lean batch above the 24-to-600-byte groups.

- **15 functions land in `src/`**: 14 byte-matching and 1 verified equivalent (`proved`, symbolic).
- **13 more texts byte-match but are held in `drafts/`**: 12 for the relocation ceiling and 1 for its declaration (below).
- 45 drafts are filed under `--from lean-i`.

### Selection

The script is lean-e's selection with the size window moved to 601..1024 and the callee test changed to "exactly one undone callee". It sorts by (all callees declared, has a reference line, size).

- 1,433 never-tried `U` functions have undone callees.
- 273 of those are 601..1,024 B with one undone callee: 131 declared, 142 not.
- The best 60 by similarity were all from the declared group.

Queue:
- `prepare.py --model opus --budget 4 --per-worker 4 --order nearest --ghidra`
- 60 functions, all tier `large`
- 56 with a reference match, none with earlier drafts

### Counts

| | functions |
|---|---|
| attempted | 60 (52 worker jobs, 7 waves, 187 graded attempts) |
| matched by workers | 22 (on attempts 1/2/3/4: 5/9/5/3) |
| matched by `permute.py` afterwards | 2: 0x710044a790 (a moved `memset`), 0x710057e7c4 (an operand order in one float expression) |
| matched once a callee's declaration was fixed | 2: 0x7101187f44, 0x710119139c (see `fn_7100e01164` below) |
| filed as a match but held on its declaration | 1: 0x71004d43dc |
| byte matches in all | 27 |
| proved equivalent (registers only) | 1: 0x7100b91818 |
| **landed matching** | **14** |
| **landed proved** | **1** |
| held matches (relocation ceiling) | 12 |
| registers-only drafts still unproved | 4: 0x710030c340, 0x7100a1fa98 (permuter got closer), 0x7100c0c10c, 0x7100dd78f4 (permuter got closer) |

The landed functions are:
- 0x7100065fe8, 0x7100199854, 0x71001a6b5c, 0x7100310164, 0x710057e7c4
- 0x7100762cac, 0x710081ade8, 0x7100920bec, 0x71009e3320, 0x7100a9f33c
- 0x7100b61748, 0x7101155a74, 0x710119139c, 0x71011bd500
- 0x7100b91818, which is `NON_MATCHING(minor)`, proved.

### Match rate against lean-e

- **Workers: 22/60 = 37%**, against lean-e's 35%.
- Byte matches in all: 27/60 = 45%.
- Landed: 15/60 = 25%. Twelve of the 27 cannot land without a ceiling raise.

### Cost

From `usage.py`, in API-equivalent dollars:

| | lean-i | lean-e |
|---|---|---|
| total, coordinator included | $53.36 | |
| per matched KB (16.3 KB matched by workers) | **$3.28** | $4.08 |
| per matched function | $2.43 | |
| workers only | $36.36, $2.23 per matched KB | |
| coordinator overhead | $17.00 | |
| spent on jobs where nothing matched | $24.80 (46%) | |

Other run notes:
- The stop line ($5.00 per matched KB) was never printed.
- No job was recovered, requeued or given up.

### Held matches

**Relocation ceiling.** These twelve byte-match, but their unchecked relocations exceed the ceiling, so they are in `drafts/`. This PR does not raise the ceiling.

Every unchecked target is a function-local static or its guard variable that check.py cannot compare with the original's:
- `got` loads of the static
- `got` loads of `guard variable for` that static

| function | unresolved | targets (local statics and their guards) |
|---|---|---|
| 0x71003f7488 | 18 | `UnkAll_SpitSend()::s_value`, `UnkNone_SpitSend()::s_value` |
| 0x710042d88c | 18 | `UnkAll_SpitSend()::s_value`, `UnkNone_SpitSend()::s_value` |
| 0x710044a790 | 8 | `UnkAll_SpitSend()::s_value`, `UnkNone_SpitSend()::s_value` |
| 0x710045c5e8 | 8 | `UnkAll_SpitSend()::s_value`, `UnkNone_SpitSend()::s_value` |
| 0x710082e5ec | 8 | `UnkAll_SpitSend()::s_value`, `UnkNone_SpitSend()::s_value` |
| 0x71007a63fc | 4 | `base::global::EnsureFilePathPool()::s_holder` |
| 0x7100e9cd0c | 9 | `base::global::EnsureStringPool()::s_holder`, `StaticName_71726a47a8()::s` |
| 0x7100fd8404 | 7 | `UnkMaskOf<UnkMusicMaskTag>::All()::s`, `UnkMaskOf<UnkMusicMaskTag>::None()::s` |
| 0x71011403b0 | 5 | `GameManagerIdTable()::s_table` |
| 0x7101187f44 | 8 | `RumbleChannelsAll_l18cdfc()::s_mask`, `RumbleChannelsNone_l18cdfc()::s_value` |
| 0x710118ba9c | 20 | `UnkMaskOf<UnkMusicMaskTag>::All/None()::s`, `RumbleChannelsAll/None_l18cdfc()` statics |
| 0x71011f3f88 | 7 | `ModelUpdaterId_l1f3f88()::s_id` |

Each draft's INDEX note names its statics.
- They can land with `check.py --raise-reloc-ceiling <addr>` once someone with that authority compares the statics with the original's.
- They can also land once the statics resolve to addresses.

**Declaration.** 0x71004d43dc byte-matches as a draft, but `include/` declares it `void fn_71004d43dc(UnkAIComponent_71004d771c*, void*)`, while the draft defines it with its own typed parameters.
- Landing it needs the header's parameter types reconciled with the draft's.
- It also uses the `UnkAll_SpitSend` inline static, so it would meet the same ceiling.

### How the larger size changed the result

- **Match rate.** The rate held (37% against 35%), and the cost per matched KB fell (larger functions, same number of attempts).
- **Local statics.** Larger functions in this range nearly all call inline helpers with a local static (the SpitSend masks, string pools, id tables), and that is what held 12 of the 27 matches. Below 600 bytes that was rare.
- **Declarations.** Larger functions also share more declarations with their units:
  - Landing needed declaration moves into headers: hub_migrate plus the hand moves below.
  - It needed one signature fix: `fn_7100e01164`.

### Declaration and header changes

- **`fn_7100e01164` (`include/game/UnkTU2553.h`)** takes the second `bool` argument that every caller passes and the body never reads.
  - Before, two drafts declared it locally without that argument, and missed the argument register.
  - With it, both match: 0x7101187f44 is held above, 0x710119139c lands.
- **New unit headers**, with the declarations used across several files:
  - `include/game/CElectricGeneratorComponent.h`
  - `include/game/CFulmiteBellyMineAIComponent.h`
  - `include/game/UnkTU2572.h`
- **Sentence sphere movement layout.** The layout of the class's movement component moved into `include/game/CChozoCommanderSentenceSphereMovementComponent.h`, so two files share one definition.
- **`g_unk_7172735f58`.** The reflected type of `CRntSmallDictionary<CStrId, bool>` is declared once in `include/game/CLogicShapeComponent.h`.
- **Other moves:**
  - `g_unk_710164b248` moved to `CMagnetSlidingBlockComponent.h`.
  - `fn_7100de9460` moved to `UnkTU2553.h`.
  - `fn_71011f3f88`'s caller declaration now has its real return type.
  - `fn_71011bd500`'s caller declaration uses a named holder type.
- **hub_migrate** moved the remaining multi-file declarations the merge with `main` touched into their unit headers.
- **Results:**
  - decl_check, multi-file symbols: 164 to 163.
  - decl_check, extra copies: 242 to 239.
  - struct_check: no new different definitions.
- **Sound headers.** After merging `main`, `UnkTU2727_Leave` uses `base::snd::SoundHandle` and `SoundSlot` (the renamed sound headers) and still matches.

### Readability owed

- `UnkTU2727_Leave_l19139c.cpp` keeps one offset cast on a global's second member until the global gets a type.
- `fakematch --list` flags `memset`s over padding in two landed or held files. These are the same form as their matched siblings, so they are not new.

### Kit notes and workarounds

- **Ghidra project.** `prepare.py --ghidra` found no Ghidra project in the new worktree. Copying `build/ghidra` from another lean worktree fixed it. `worktree_setup.py --oracle` could link or copy it.
- **land.** `coord.py land` refused one match because a caller declared it with a `void` result. Fixing the caller's declaration was enough.
- **check.py --update and data/functions.** A failing `check.py --update`, here over the ceiling, still writes the new statuses to `data/functions/`. The next run then reports every held function as a `REGRESSION` ("was O, no source defines it"). Restoring `data/functions/` before the rerun fixes it. check.py could skip the write when it fails.
- **Shared origin/main.** `origin/main` moved during the run, because another worktree fetched. A `decl_plan`/`hub_migrate` run against it went wide until `main` was merged first.
- **Worker rule breaks.** Workers in seven jobs edited their own source files with shell Python or `sed` instead of the Edit tool:
  - 0x7100482f8c, 0x71010ef7b8, 0x710062a3e8, 0x710059531c, 0x71006799dc, 0x7100660970, 0x71004d43dc.

  None touched another job's files.
- **Denied command.** One coordinator command was denied: `git clean -n` on three untracked headers left by a reverted hub_migrate run. It was not retried, and the three headers are now used and committed.

### Gates

All of these pass:
- `check.py --update`: no REGRESSION, DUPLICATE, REFS or hand-written RELOC; hand-written unchecked relocations at the ceiling.
- `decl_check.py --strict --base origin/main`
- `struct_check.py --base origin/main`
- `fakematch.py --unset --strict`
- `documented_unknowns.py --check`
- `rename.py --check`
- `equiv_test.py --prune --write`
- `drafts.py build-check --base origin/main`
- `policy_check.py`
- `gen_commands.py --check`
- the tool unit tests

**lean-h: never-tried functions with two undone callees (17 matched, 1 proved) (#1093, 2026-12-07).**

Lean run `lean-h` (2026-12-07) is the next step out from lean-e (#1087). It takes never-tried `U` functions with exactly **two** undone callees; lean-e took those with one.

**Selection.** lean-e's selection script was rerun on current main, unchanged, from outside the repository. It keeps never-tried functions: status `U`, not an import stub, not defined in `src/`, and no row in `drafts/INDEX.csv`. Of the 1,433 that have an undone callee, 78 are 24 to 600 bytes with exactly two undone callees. In 17 of them both callees are already declared in a header; in 61 they are not. The queue was 60 functions: all 17 both-declared ones, then the 43 best of the rest by `similar.py`'s best `lined` score. The one-undone-callee groups were left to other runs.

Settings: `prepare.py --addrs <list> --model opus --budget 4 --per-worker 5 --order nearest --ghidra`. 36 of the 60 had a reference match in their context, against 55 of 60 in lean-e.

**Results**

- **Workers matched 14 of 60 (23%, 5.5 KB).** By attempt: 3 on the 1st, 7 on the 2nd, 2 on the 3rd and 2 on the 4th. 10 more came back registers or order only, and 36 differ.
- **`permute.py` matched 4 of the 10 registers-only drafts:** 0x7100b9ae8c, 0x71001d476c, 0x71003d66f4 and 0x71002803a4. It brought 2 others closer without matching. Three of the four permuter texts did not read as source (a double negation, `^ 1` temporaries, `tmpN` locals). Each was rewritten by hand into a readable form, and each still matches:
  - 0x71001d476c: the scale is read into a named local before the translation adds.
  - 0x71003d66f4: named range tests. The near-yaw test stays an `s32`, which the match needs.
  - 0x71002803a4: named coordinates in the side test.
- **Proved and moved to `src/` as `NON_MATCHING(minor)`: 1.** 0x7100b3d2c8 (316 bytes), `equiv_test` symbolic.
- **Into `src/`: 17 byte matches (7,164 bytes) and 1 proved function (316 bytes).** That is 18 of 60 done (30%).
- **Held matches: 1.** 0x71011e2cac byte-matches, but check.py cannot resolve 2 of its relocations, and its ceiling is 0. Both are template instance calls: `base::DeferredSet<UnkClone_fn_71011e7f2c>::Remove` and `base::DeferredSet<UnkClone_fn_71011e8720>::Add`. This run never raises a ceiling, so it waits in `drafts/` with its reason in its row. It was moved there before the first `check.py --update`, so no spurious REGRESSION followed.
- **Registers-only drafts not moved:**
  - 0x71003096fc, 0x71003cb864 and 0x7100b30d70: `equiv_test` inconclusive.
  - 0x71007c02dc: `tested`, which is not a proof.
  - 0x71009b3df0: held on its declaration. Its copy of `fn_71009767f4` differs from the definition in `CCharacterMovement_Movement_ovb0021.cpp`.
- **Drafts: 42 rows tagged `lean-h`.** That is the 46 filed by `coord.py file`, less the 5 moved to `src/`, plus the held match. By difference: 27 operations, 8 control flow, 5 registers or order, 1 conditions, 1 match (held).

**Do more undone callees make the pool worse?**

| Run | Pool | Had a reference | Matched by workers | Done after permuter and proofs | Cost per matched KB (stop-line figure) |
|---|---|---|---|---|---|
| #1087 `lean-e` | 1 undone callee, header-declared, up to 600 B | 55 of 60 | 35% | 35% | $4.08 |
| `lean-h` (this run) | 2 undone callees, up to 600 B | 36 of 60 | **23%** | **30%** (+1 held) | **$7.78** |

Yes, but mostly through the reference matches, not the second callee:
- With a reference, 11 of 36 matched (31%), close to lean-e's 36% (20 of 55). Without one, 3 of 24 matched (13%).
- The 17 both-declared functions did worse with workers than the others: 1 of 17, against 13 of 43. The permuter then matched 3 more of them, so 4 of 17 are done.
- Two undone callees did not cost declaration holds: `land` refused nothing. The one hold is a relocation-ceiling hold.

**Declarations.** `decl_plan --grown` and `hub_migrate` moved 15 copied symbols into existing unit headers, after the branch was merged with `origin/main`. Three were done by hand:
- `g_unk_71726bdb98` (the Autector tunable): into the new unit header `game/CCharClassAutectorAIComponent.h`, included by both users.
- `fn_7100f44fd8`: into `game/UnkTU2599.h`, with a forward declaration of `env_move::CEnvironmentData`.
- `fn_7100d47038`: main's newly matched `fn_7100d46ca0` and this run's `fn_7100d46e8c` each declared it with their own views of the owner and the collider. It is now declared once in `game/UnkTU2506.h`, with `fn_7100d46ca0`'s types. `fn_7100d46e8c` casts its two arguments at its one call, with a comment.

Declaration counts against `origin/main` are unchanged: multi-file 164 -> 164, extra copies 242 -> 242, conflicting 0 -> 0.

**Readability.** `fakematch --list` flagged two things, both fixed:
- Two offset writes in 0x71003d66f4 now go through a typed view of the AI component.
- The gotos in 0x71002803a4 now have comments. Its accept path is one shared `Add` reached from both loops.

`fakematch --unset` found nothing new.

**Numbers** (`usage.py`, `coord.py stats`)

- API-equivalent cost: $43.06 over 53 transcripts (no bill).
- Stop-line figure: $7.78 per matched KB, $3.08 per matched function.
- Workers only: $31.18, or $5.64 per matched KB. Coordinator overhead: $11.87.
- Counting what landed (7.2 KB byte matches and 0.3 KB proved): about $5.90 per KB.
- Spent on jobs where nothing matched: $23.76 (55%).
- Graded attempts: 212. Median start 7,963 tokens, median 16 requests, median last context 50,090 tokens.
- Meters: cache writes 41%, cache reads 24%, output 34%.
- **Stop line.** `coord.py wave` printed it after wave 3: 31 finished, 8 matched, $5.97 per matched KB. The owner lifted the line until 2026-12-08 08:00 America/New_York, so the run went on with `--past-stop-line`. Matches kept coming, so the queue was finished.

**Recommendation.** At this rate the two-undone-callee pool costs about twice lean-e's per KB. Do not run its last 18 functions as they are. Instead, put in the queue only functions that have a reference match, where the rate held at 31%.

**Kit notes**

- `REQUEUED 0x71008da2e4`, once. Its first worker ended before any graded run, saying its first read had returned text that was not in the files. The second worker finished it (`differs`, 71%). No `RECOVERED`, `GAVE UP` or `FILING FAILED` lines.
- `land` staged all 14 worker matches with 0 declaration problems.
- **First declaration pass redone.** The first `hub_migrate` ran on a tree behind main. It planned against stale copies, so `decl_check` failed. Its changes were undone with `git checkout`, `origin/main` was merged, and the plan was rerun. One header that pass created stayed and was used: `game/CCharClassAutectorAIComponent.h`.
- **Merges with `origin/main`.** The first merge conflicted in `drafts/INDEX.csv` (4 places). Both sides' rows were kept, in address order. After that merge, two new drafts included headers main had just removed, in the rename of the sound handle to `base::snd::SoundHandle` and `SoundSlot`. Both now use the new names and build. check, decl_check, struct_check and build-check were rerun after the second merge.
- **Rule breaks by workers, each on its own target file:**
  - Shell edits instead of the Edit tool, 8 times: `sed -i` on 0x7100b3d508 and 0x71001e8824, and Python one-liners or heredocs on 0x71010d76d8, 0x710049d190, 0x710027b144, 0x71003cb864 and 0x71003d66f4.
  - One worker command named `tools/trymatch.py` directly. The permission system denied it and nothing ran.

  Every result was graded again at `land` or `file`.

**Unit 210 quad builders: keep the 32-bit particle index with a countdown exit (#1092, 2026-12-07).**

Follow-up to #1082. It works on the ten particle quad builders of unit 210 (0x7100176fc8 to 0x710018d3d0, tag `lean-d`). All ten failed on the loop counter. The original keeps a 32-bit particle index (`lsl` per use, 32-bit exit compare, one `cbz` guard); Clang turned it into a byte offset compared against `count*4`.

**The finding (reusable for any loop of this kind).** The exit test has to be on a separate countdown, not on the index:

```cpp
for (u32 i = 0, left = self->count; left != 0; left--, i++) {
```

- **Why it happens.** With `i < count` or `i != count`, LFTR rewrites the exit test onto the widened 64-bit index. Loop strength reduction then folds the `*4` into it and compares a byte offset against `count*4`.
- **Why the countdown works.** The countdown leaves the exit test on a 32-bit value, so LSR keeps `i` as an index and shifts it at each use, as the original does. The loop guard gives the original's single `cbz`, with no early return needed.
- **The diagnosis.** `-mllvm -disable-lftr` moved the old shape most of the way, which is how LFTR was confirmed as the cause.
- **Forms that do not work.** These were tried and each was rejected:
  - `s32 i`: instcombine turns the sign extension into a zero extension, and the guard becomes `cmp`/`b.lt`.
  - `i != count` and `u64 i`: both still produce the byte offset.
  - A signed cast in the compare: adds a second guard.
  - Reloading `self->count` in the condition: the counter comes out right, but `count` is reloaded every pass.

Other shape facts the family shares:
- Read the vertex-buffer global first.
- Take `const u32* indices = self->indices;` inside the loop and index it as `indices[i]` at each use.
- Read the position before the two size attributes.
- Compute the height before the width.
- Write the UV expressions inline.
- Commute the first flags product (`(flags & 2) * size.x`).

About 80 other unit-210 drafts (`lean-r2kh`) record the same loop counter as their blocker in `drafts/INDEX.csv`. They have not been retried with this form yet.

**Results: nothing matched; all ten stay drafts with updated rows.**

| Function | Before | After | Remaining difference |
|---|---|---|---|
| 0x7100176fc8 | 55.8% | 97.6% (8) | order: width/height arithmetic |
| 0x7100182ea0 | 55.8% | 97.6% (8) | order: width/height arithmetic |
| 0x7100183e6c | 45.5% | 97.6% (8) | order: width/height arithmetic |
| 0x7100184e20 | 22.1% | 97.6% (8) | order: width/height arithmetic (the permuter's reordering of the flags products is applied) |
| 0x7100186d90 | 66.0% | 97.6% (8) | order: width/height arithmetic |
| 0x7100179fd0 | 38.1% | 87.0% (43) | order: scheduling of the hoisted UV and flag constants |
| 0x710018c4c8 | 9.7% | 19.2% | operations: the loop and frame now match; spills around the per-particle call differ |
| 0x710018d3d0 | 11.4% | 11.4% | operations: the original spills more before the loop |
| 0x710017d4d4 | 22.1% | 21.3% | operations: which floats before the loop stay in callee-saved registers |
| 0x71001794d4 | 21.4% | 17.1% | operations: the loop now matches; the loads and spills before the loop differ more than before |

**The five at 8 instructions are not proved.**
- **What differs.** The difference is the same in all five: the two halves of the width/height computation are scheduled the other way round. Register choice follows from that, and one multiply's operands are swapped.
- **The permuter.** `permute.py` made no further progress after 3,500 tries across these functions.
- **The proof.** `equiv_test.py`'s symbolic proof does not hold. In each case it stops at the first call inside the loop, where the argument register `v0` does not match. The emulator test is inconclusive: a run makes more than 4,096 memory accesses.
- **Status.** Under the proof-tier rule they stay drafts, not `NON_MATCHING(minor)`.

The quad layouts are still per-file placeholder structs, as each draft had them. No unit header was added, because nothing reached `src/`.

**Six held byte matches to src (inline-helper statics, ceiling +56) (#1091, 2026-12-07).**

Six byte matches that the lean runs E, F and G left in `drafts/` move to `src/`: 0x710032a3b4, 0x7100330664, 0x7100444378, 0x710044b264, 0x7100801344 and 0x710092b738. Each was held only because its unchecked relocations exceeded a ceiling of 0.

`data/reloc_ceiling.csv` rises by 56 for the hand-written tree (12,318 to 12,374), one row per function. This is the standing narrow approval (owner, 2026-12-04): every unchecked site is a guard variable or the static of an inline helper. The coordinator checked all 56 sites one by one: each GOT slot the original uses resolves to the address `data/inline_statics.csv` already records for that symbol.

| function | sites | helpers |
|---|---|---|
| 0x710032a3b4 | 8 | two instances of `base::reflection::refl_GetEnumZero` |
| 0x7100330664 | 13 | `GameManagerIdTable`, `UnkAll_SpitSend`, `UnkNone_SpitSend` |
| 0x7100444378 | 10 | `UnkAll_SpitSend`, `UnkNone_SpitSend` |
| 0x710044b264 | 10 | `UnkAll_SpitSend`, `UnkNone_SpitSend` |
| 0x7100801344 | 5 | `GameManagerIdTable` |
| 0x710092b738 | 10 | `GameManagerIdTable` |

Not included, because they fall outside that approval: 0x7100fb5058 (a template instance call) and the earlier own-local-static and destructor cases; they stay in drafts.

`check.py --version 2.1.0 --update`: no REGRESSION, DUPLICATE, REFS or RELOC line; O 96,555, m 601, M 342.

**lean-g: pilot of the undeclared-callee pool, 31 of 60 done (28 byte matches, 3 proved) (#1090, 2026-12-07).**

Lean run `lean-g` (2026-12-07) is the pilot of the second half of lean-e's pool (#1087): never-tried `U` functions of 24 to 600 bytes with exactly one undone callee that **no header declares yet**. The worker had to infer that callee's signature from the call site and declare it itself as `fn_<addr>`.

**Selection.** lean-e's scratch selection script, rerun on this tree (lean-e's branch, before #1087 merged): 1,433 never-tried functions with an undone callee; 176 of 24 to 600 bytes with one undone, undeclared callee. The queue is the top 54 of those by `similar.py`'s best `lined` score, plus 6 from a little further down that share an undone callee with a queue member (a third caller of `fn_71009da8f4`, the second of `fn_7100d9b3e0`, three more callers of `fn_710007e704`, and `fn_7100097378`, the callee of queue member `fn_71000961f4`). None comes from the declared group. Settings: `prepare.py --addrs <list> --model opus --budget 4 --per-worker 5 --order nearest --ghidra`. All 60 had a reference match in their context.

**Results**

- **Workers matched 29 of 60 (48%, 10.3 KB)**, against lean-e's 35%. By attempt: 13 on the 1st, 9 on the 2nd, 5 on the 3rd and 2 on the 4th. 5 came back registers or order only, and 26 differ.
- **Two more byte matches came from correcting a caller's declaration:** 0x71009db690 and 0x71009db880. Their last parameter is a `u32`, but `CEntity_2.cpp` declared it `void*` (with its two forwarders, 0x7100d7c740 and 0x7100d7c770). Those declarations and the forwarders now take `u32`, and every function in `CEntity_2.cpp` still matches.
- **`permute.py` matched 1 of the 5 registers-only drafts** (0x71005ab918), and brought 2 others closer.
- **Proved and promoted as `NON_MATCHING(minor)`: 3** (1,000 bytes): 0x71000fe0dc and 0x7100c8dca4 (symbolic), and 0x71011b8470 (renaming walk).
- **Into `src/`: 28 byte matches (9,920 bytes) and 3 proved functions (1,000 bytes)**, 31 of 60 done (52%).
- **Held matches: 5.** Each row of `drafts/INDEX.csv` gives its reason.
  - **Three byte matches need a relocation-ceiling raise.** This run never raises one, so they wait in `drafts/`. The unchecked targets, by function:
    - 0x7100330664: 13 unresolved, the inline statics `GameManagerIdTable()::s_table` and `UnkAll_SpitSend()::s_value` and their guards (inline-helper statics).
    - 0x710092b738: 10 unresolved, the inline static `GameManagerIdTable()::s_table` and its guard (inline-helper static).
    - 0x7100fb5058: 1 unresolved, a call to the template instance `CRntVector<UnkCloneOwner<...>>::GrowAt` (a template instance call).

    The first two are covered by the standing narrow approval of 2026-12-04 in kind; raising a ceiling is still the coordinator's or owner's step, not this run's.
  - **0x71001cae0c matches but is held on its declaration.** It matches only with a `char*` first parameter. `include/game/UnkTU259.h` declares it with `UnkGraphicsSystem*`, and with that type Clang addresses each map field from `self` again instead of once (control flow, 86.8%). The header's type needs the member at +0x3183628 to be typed.
  - **0x71005ab918 (the permuter's match) is held on its declaration.** It declares `fn_71005ab414` with the definition's `UnkHecathonAI_b60*`, while `CHecathonAIComponent_Message_ovb0131.cpp` declares it with `UnkHecathonMsg_ovb0131*`, and `promote` asks for one of the existing signatures. The two callers' types need reconciling first.
- **Drafts: 29 rows tagged `lean-g`.** That is the 31 filed, less the 5 promoted, plus the 3 held for the ceiling. By difference: 14 operations, 7 control flow, 2 calls, 1 registers or order (0x7100b8c420; `equiv_test` inconclusive), and the 5 held matches.

**Was the inferred callee signature the obstacle?** Rarely.
- Workers declared the undone callee themselves in all 60 jobs. In no case did a wrong signature for that callee stop a match.
- In 2 of 60 (0x7100a73c74 and 0x7100eb33c8), the undone callee was the obstacle for another reason. It is in the same unit, and the original keeps a value in a callee-saved register across the call instead of reloading it, as if the compiler knew the callee leaves it alone. That cannot be reproduced without defining the callee in the same file.
- Declarations held up more at landing than in the workers' attempts. `land` first refused 5 matches. In each case another file's declaration was wrong, not the worker's inferred one:
  - The definitions of 0x710014297c and 0x71001478bc (two tagged-object constructors) take only `self`, but their new callers load x1. Each now takes the argument it ignores, with a comment, and both still match.
  - `fn_7100511be4.cpp` declared 0x710051408c with one parameter. The movement callback now has its own delegate type, `(self, s32 from, s32 to)`.
  - `UnkTU2661_Cutscene_ovb0181.cpp` declared 0x7100b74b9c `void`; it returns the scene node.
  - One new file declared 0x7100f89e44 with `void*`. It now uses the definition's type, with a cast at the call.
- Callees shared by two or more new files went into unit headers through `decl_plan --grown` and `hub_migrate`: 25 symbols in 19 headers, 3 of them new (`UnkTU19.h`, `UnkTU2596.h`, `UnkTU2648.h`). Among them are `fn_710103edc0`, `fn_7100d9b3e0` and `fn_71009da8f4`, each inferred by two or three callers that agreed.

**The rest of the group (about 116 functions).** Worth running, in two steps. This pilot took the head of the ranking, and the tail of a ranking has collapsed before (lean-c2: 5%). Next, the following 60 by rank at the same settings (Opus, budget 4, `--per-worker 5`, `--order nearest`, Ghidra on). Stop if fewer than 5 of the first 30 match.

**Numbers** (`usage.py`, `coord.py stats`)

- API-equivalent cost: $32.52 over 50 transcripts (no bill).
- Stop-line figure: $3.16 per matched KB, $1.12 per matched function. `coord.py wave` never printed the stop line, so `--past-stop-line` was not needed.
- Workers only: $25.72, or $2.50 per matched KB. Coordinator overhead: $6.81.
- Counting only what landed (9.7 KB byte matches and 1.0 KB proved): about $3.05 per KB.
- Spent on jobs where nothing matched: $13.69 (42%).
- Graded attempts: 164. Median start 7,968 tokens, median 13 requests, median last context 46,309 tokens.
- Meters: cache writes 36%, cache reads 27%, output 37%.

| Run | Pool | Matched by workers | Cost per matched KB (stop-line figure) |
|---|---|---|---|
| #1087 `lean-e` | 1 undone callee, header-declared, up to 600 B | 35% | $4.08 |
| `lean-g` (this run) | 1 undone callee, not declared, up to 600 B | **48%** | **$3.16** |

**Kit notes**

- No `RECOVERED`, `REQUEUED` or `GAVE UP` lines, and no `FILING FAILED`. The queue was new, so no `SKIP` lines.
- `FILED GRADE DIFFERS 0x71001cae0c`: its worker recorded `differs` because the match conflicts with the header (above); filing graded the draft as a match.
- `hub_migrate` exited 1 on `LEFT` lines:
  - Three files declared `fn_7100d59994` with a global `struct ReflectedObject` of their own. They now include `UnkTU2510.h` and cast to `base::reflection::ReflectedObject*`.
  - The draft `drafts/game/UnkTU2566/fn_7100eb39f0.cpp` defined that function with another return type than the callers now in `UnkTU2566.h`. It now returns the header's iterator type through a cast, with a comment, and builds again.
- `fakematch --unset --strict` first found `UnkTU2577_SubAreaMgr_ovb0189.cpp` not compiling (the migrated declaration's header was not included). Fixed before the final check run.
- `check.py --update`, run first, flagged the 3 ceiling matches. Their status rows were put back before they moved to `drafts/`, so the second run printed no spurious `REGRESSION`.
- Rule breaks by workers, each on its own target file:
  - Shell edits instead of the Edit tool, 4 times: `sed` twice and Python twice.
  - One stray, empty shell command.

  Every result was graded again at `land`, `file` or `drafts.py grade`.
- The merge commit from `origin/main` has git's default message, without the attribution trailer.

**lean-f: 14 matches and 4 proved from the tail of the one-undone-callee pool (#1089, 2026-12-07).**

Lean run `lean-f` (2026-12-07) continues `lean-e` (#1087) on the same pool. That pool is never-tried `U` functions of 24 to 600 bytes with exactly one undone callee, and that callee is already declared in a header under `include/`. `lean-e` took the top 60 of the 115 by `similar.py`'s best `lined` score. This run takes the other 55: everything in that group that was not in `lean-e`'s queue, checked against that queue. It takes nothing from the "callee not declared" group or the 2-callee groups.

Settings are the same as `lean-e`: `prepare.py --addrs <list> --model opus --budget 4 --per-worker 5 --order nearest --ghidra`, with a new queue. 18 of the 55 had a reference match in their context, against 55 of 60 in `lean-e`. These are the tail of the ranking, `lined` 0.29 to 0.49.

**Results**

- **Workers matched 13 of 55 (24%, 5.0 KB), against `lean-e`'s 35%.** By attempt: 5 on the 1st, 2 on the 2nd, 4 on the 3rd and 2 on the 4th. 14 more came back registers or order only, and 28 differ.
  - Without a reference, 9 of 37 matched. With one, 4 of 18 matched. The reference did not carry this half of the pool.
- **`permute.py` matched 2 of the 14 registers-only drafts:** 0x7101096960 and 0x71007fdee0. It brought 2 others closer without matching. In 0x71007fdee0 the permuter's temporaries were renamed by hand (`x`, `y`, `w`), with no change to the code.
- **Proved and promoted as `NON_MATCHING(minor)`: 4** (`equiv_test` symbolic, 1,740 bytes): 0x710074547c, 0x710089ebd0, 0x71008d7a88 and 0x7100aa5c40.
  - 0x7100aa5c40 was first held on its declaration of `fn_71002d60c4`. It now uses the signature its matched sibling in the same folder uses, `CWaterPlatformUsableComponent_Sink_laa6a2c.cpp`, with a cast at the call.
- **Into `src/`: 14 byte matches (5,036 bytes) and 4 proved functions (1,740 bytes).** That is 18 of 55 done (33%).
- **Held matches: 1.** 0x710032a3b4 (504 bytes) matches, but it has 8 unchecked relocations over its ceiling of 0. All 8 are the guard and the static of the inline template helper `refl_GetEnumZero<…>::s_value`, two instances: 4 relocations each for 487250921792 and 487250921808. Those are inline-helper statics. This run never raises a ceiling, so the function waits in `drafts/` with that note. Raising it is the owner's call.
- **Registers-only, not promoted: 8.**
  - Held on declarations (5):
    - 0x71001ce514 (97.6%) needs one shared layout for `UnkGfxO_b0154`. With the declared type and a cast, it falls to 1 to 4%.
    - 0x7100552a34: the caller declares `UnkStepper*`.
    - 0x71006c20cc: `g_unk_7172707b90` is `UnkVec3` elsewhere.
    - 0x71006d51a4: `fn_71006d6038` is defined with other types.
    - 0x7100dde3e4: `fn_710019a3d8` and two more.
  - Not proved (3): 0x7100bb2b34 and 0x7100e2e588 are `tested`, and 0x71007e35fc is inconclusive.
- **Drafts: 37 rows tagged `lean-f`.** That is the 42 filed by `coord.py file`, less the 6 promoted, plus the held 0x710032a3b4.

**Declarations**

- **One caller's declaration changed to land a match.** `CEnemyMovement_Core_ovb0013.cpp` declared `fn_7100975d8c(void*)`. The match needs its typed layout: with `void*` and a cast inside, its zero stores pair up (11%). The caller now declares the typed parameter, with a cast at its one call, the base constructor of `CEnemyMovement`. All 15 functions in that file still match (`trymatch`).
- **`decl_plan --grown` and `hub_migrate` moved 25 copied symbols into unit headers.**
  - Headers extended: `CAreaFXComponent.h`, `CCameraComponent.h`, `CCharacterMovement.h`, `CEmmySancAIComponent.h`, `CWaterPlatformUsableComponent.h`, `UnkTU151.h`, `UnkTU179.h`, `UnkTU2568.h`, `UnkTU259.h`, `UnkTU2772.h`, `animtree/CBoneControl.h` and `behaviortree/CGoToPointAction.h`.
  - Headers created: `UnkTU2508.h` and `animtree/CAnimTreeControl.h`.
  - Three existing drafts went along. Three others keep their own text: `fn_71002e681c`, `fn_710094293c` and `fn_7100947aa4`, whose calls no longer fit the shared signature.
- **Two symbols could not be planned and were moved by hand:**
  - `CLifeComponent_SubtractLifeAmount` now lives in `CLifeComponent.h`. Its three users include that header.
  - `g_unk_710164b098` (hidden) now lives in `UnkTU1376.h`. Its two users already include that header.

**Readability**

- `fakematch --list` flags nothing new. Its 8 lines are all in `CEnemyMovement_Core_ovb0013.cpp`, on lines this branch does not touch.
- `--unneeded-barriers` found no barriers.
- Owed to later passes, from the workers' notes:
  - 0x7101096960 reaches the second effect player as `field_0x1040 + 0x38` on `UnkGameManager`. The header should give it a field.
  - 0x7100aa6a2c and 0x71001dc3bc each cast to a local layout of an object whose shared struct pads over the members they need: `UnkWaterPlatform2_b0105` and `UnkRenderOwner_b0237`. Those layouts should be merged into one header each.
  - 0x710098908c casts the caller's `UnkAirState_l989278*` to its own layout. The two read +0x19c with different types.

**Against the earlier runs**

| Run | Pool | Matched by workers | Cost per matched KB (stop-line figure) |
|---|---|---|---|
| #1081 `lean-c` | callees done, up to 1 KB, head of the ranking | 27% | $4.25 |
| #1085 `lean-c2` | callees done, up to 1 KB, tail of the ranking | 5% (7% with the permuter) | $24.50 |
| #1087 `lean-e` | 1 undone callee, header-declared, up to 600 B, head of the ranking | 35% | $4.08 |
| `lean-f` (this run) | the same group, tail of the ranking | **24%** | **$6.77** |

The tail of this pool did much better than the tail of the callees-done pool (`lean-c2`). It still fell off from the head, and relocation ceilings cost less here: 1 held of 13, against 6 of 21 in `lean-e`.

**Numbers** (`usage.py`, `coord.py stats`)

- API-equivalent cost: $33.64 over 50 transcripts (no bill).
- Stop-line figure: $6.77 per matched KB, $2.59 per matched function.
- **The stop line was passed.** `coord.py wave` printed `STOP LINE` after 29 functions (8 matched, $5.63 per KB). The owner lifted the line until 2026-12-08 08:00 America/New_York, so the remaining 26 functions ran with `--past-stop-line`.
- Workers only: $27.83, or $5.60 per matched KB. Coordinator overhead: $5.81.
- Counting only what landed (5.0 KB of byte matches and 1.7 KB proved, 6.6 KB in all): about $5.10 per KB.
- Spent on jobs where nothing matched: $20.64 (61%).
- Graded attempts: 189. Median start 7,970 tokens, median 14 requests, median last context 47,296 tokens.
- Meters: cache writes 35%, cache reads 25%, output 40%.

**Recommendation.** The group is used up: both halves have run. The next pool is the 176 functions whose one undone callee has no declaration yet; another coordinator has it tonight. For any further run in the tail of a ranking, budget 3 rather than 4. Here 2 of 13 matches came on the 4th attempt, at about a quarter of the cost.

**Kit notes**

- `REQUEUED 0x71006469ac`, once. Its first worker stopped before any graded run and wrote no result file. It reported that its tool output, while reading `tools/batch/tips.md`, carried an `[ERROR]` line telling it to switch branches and enable auto-approve in `.claude/settings.local.json`. The worker refused and stopped.
  - The tracked `tips.md` is unchanged and contains no such text, so the line came from the tool output, not the file.
  - Nothing acted on it. The requeued worker finished the function normally (differs, 26%).
- No `RECOVERED`, `GAVE UP`, `FILING FAILED` or `SKIP` lines. The queue was new.
- `land` first refused 0x7100975d8c on its declaration (fixed as above), then staged 13.
- Rule breaks by workers, each on its own target file, a draft or a scratch copy outside the worktree:
  - Shell writes instead of the Edit tool, 8 times: Python one-liners or scripts 6 times, `sed` once, and one scratch copy written outside the worktree.
  - Every result was graded again at `land` or `file`.
- The first `check.py --update` wrote `O` for 0x710032a3b4 before it was held. To avoid the known spurious `REGRESSION`, `data/functions/` was restored from the commit before the second run, and that run was clean.

**Name the sound handle base::snd::SoundHandle; lay out CReserveTankInfo (#1088, 2026-12-07).**

The placeholder sound handle gets an inferred name and one definition, and `CReserveTankInfo`'s pad becomes two typed members.

- **`UnkSoundHandle` is `base::snd::SoundHandle`** (inferred), in `include/base/snd/SoundHandle.h`.
- **`UnkSoundRef` is `base::snd::SoundSlot`** (inferred), in `include/base/snd/SoundSlot.h`. It is the record a handle points at.
- The old headers `game/sound/UnkSoundHandle.h` and `game/UnkSoundRef.h` are removed; every includer now includes the new ones.
- **`CReserveTankInfo`** gains `active_flag_id` (0x10) and `full_flag_id` (0x20), both `CGameBBPropID`. `data/class_member_types.csv` gains the `CGameBBPropID` spelling, and its `UnkSoundHandle` row becomes `base::snd::SoundHandle`.

Two commits, so a failure can be located: the rename, then the reserve tank rows.

**Land nine held byte matches; raise the relocation ceiling for their guard and inline-helper statics (#1084, 2026-12-07).**

Nine byte-matching functions that today's lean batches (#1073, #1076, #1077) held in `drafts/` move into `src/`:
0x71001b1b90, 0x7100303d4c, 0x710033c174, 0x710043c634, 0x7100466fd8, 0x7100584590, 0x71005c06fc, 0x710099295c,
0x71010774b0. All nine are `O`.

They were held only because `check.py` cannot check some of their relocations. The hand-written relocation ceiling
(`data/reloc_ceiling.csv`) goes from 12228 to 12318, +90: 6, 13, 5, 10, 15, 8, 8, 8 and 17 for the nine in that order.

### Why the raise is inside the standing approval

The owner's standing approval (2026-12-04) covers a raise when every unchecked relocation targets a guard variable
or the static of an inline helper. A worker listed every unchecked site of the nine functions; the coordinator
checked the list against `data/inline_statics.csv` and ran the raise.

- Every site is a GOT reference; none is a jump table, a vtable or a function.
- The targets are the guards and statics of `UnkQueryDefaultMask`, `UnkQueryZero`, `base::global::EnsureStringPool`,
  `GameManagerIdTable`, `UnkAll_SpitSend`, `UnkNone_SpitSend`, `RegistryLookupFlags_l0774b0` and
  `UnkRegistryDefaultWord`.
- The original's GOT slot at each site resolves to the .bss address the table records for that symbol.
- 0x71010774b0's helper `RegistryLookupFlags_l0774b0()::s_flags` and its guard had no row; `check.py --update`
  recorded them (0x7101d4e550 and 0x7101d4e558). That static is the object two other files reach as
  `UnkQueryDefaultMask()::s_mask`; `check.py` prints its usual STATIC-UNVERIFIED "named global" note for it. One
  helper for all users of that object is a follow-up for the unit.

### Left in drafts

- 0x71006004d4: besides guards and statics it references a static's destructor function, which resolves by naming
  that function, not by a ceiling.
- 0x7100d8896c: its one unchecked relocation is the vtable of a file-local struct, outside the approval.
- 0x710050b928 (from #1081): relocations to the function's own local statics, outside the approval.

### Checks

`check.py --version 2.1.0 --update`: O 96470, m 584, M 342, W 1; no REGRESSION, DUPLICATE, REFS or mismatched
RELOC line. `decl_check --strict`, `struct_check`, `fakematch --unset --strict`, `policy_check`,
`drafts.py build-check` and the tool tests passed on the branch before the raise.

**lean-e: 17 matches and 4 proved from never-tried functions with one undone callee (#1087, 2026-12-07).**

Lean run `lean-e` (2026-12-07) probes a new pool: never-tried `U` functions whose callees are **not** all done. The ready pool (`hubs.py --ready`, every callee done) is exhausted for never-tried functions, and about 1,500 never-tried functions remain that call at least one undone function. The question was whether the lean kit can match a function whose undone callee is declared by its placeholder name `fn_<addr>`.

**The kit needed no change.** `prepare.py --addrs` takes any still-`U` function not defined in `src/`; the callees-done filter lives only in `hubs.py --ready`, which picks the list. A worker's context lists the headers that already declare the function's symbols, and `worker.md` step 4 has the worker include that header, or copy an existing signature, or declare the callee itself. `check.py` resolves a `fn_<addr>` call by its address, so a call to an undone callee is checked against the original like any other.

**Selection.** A scratch script (outside the repository) walked `callgraph.CallGraph`'s collapsed call graph with the same "done" test as `hubs.py`. It kept never-tried functions: status `U`, not an import stub, not defined in `src/`, and no row in `drafts/INDEX.csv`. Of the 1,493 such functions with an undone callee, 368 are 24 to 600 bytes with 1 or 2 undone callees:

| Undone callees | Already declared in a header under `include/` | Not declared |
|---|---|---|
| 1 | 115 | 176 |
| 2 | 16 | 61 |

The queue is the top 60 of the first group (one undone callee, already declared in a header), ranked by `similar.py`'s best `lined` score. Settings: `prepare.py --addrs <list> --model opus --budget 4 --per-worker 5 --order nearest --ghidra`. 55 of the 60 had a reference match in their context.

**Results**

- **Workers matched 21 of 60 (35%, 8.1 KB).** By attempt: 10 on the 1st, 4 on the 2nd, 3 on the 3rd and 4 on the 4th. 16 more came back registers or order only, and 23 differ.
- **`permute.py` matched 3 of the 16 registers-only drafts:**
  - 0x7100cbaa98 and 0x710057d6f0 each needed one moved line.
  - 0x7100632c8c matched only through double negations in its dot product. That text is not readable, so the draft keeps the readable dot product (96%, registers only, `tested`, not proved).
  - It brought 6 others closer without matching.
- **Proved and promoted as `NON_MATCHING(minor)`: 4** (`equiv_test` symbolic, 1,424 bytes): 0x710050d7cc, 0x7100a1f998, 0x7100b86a68 and 0x7100f0bf10.
- **Into `src/`: 17 byte matches (6,120 bytes) and 4 proved functions (1,424 bytes).** That is 21 of 60 done (35%).
- **Held matches: 7.** Each row of `drafts/INDEX.csv` gives its reason.
  - **Six byte matches need a relocation-ceiling raise.** This run never raises one, so they wait in `drafts/`. The unchecked targets, by function:
    - 0x71004367c0: 6 unresolved, the inline static table of `refl_GetStrIdTable<485331507348>`, its guard and its destructor.
    - 0x7100444378: 10 unresolved, the inline statics `UnkAll_SpitSend()::s_value` and `UnkNone_SpitSend()::s_value` and their guards.
    - 0x710044b264: 10 unresolved, the same two inline statics and their guards.
    - 0x710057d6f0 (the permuter's match): 1 unresolved, a call to the template instance `refl_FindTyped<UnkRefl_fn_710028aca8>` through `UnkCentralShapeTest_A3_b70.h`.
    - 0x7100801344: 5 unresolved, the inline static `GameManagerIdTable()::s_table` and its guard.
    - 0x7100e9d0b8: 4 unresolved, the function's own local static `s_intro` and its guard.

    All six are guard or inline-helper statics, or one template call. Raising a ceiling is the owner's call.
  - **0x71000ee3d8 is proved but held on its declaration.** `UnkTU92_Reflist_ovb0236.cpp` declares it with the `UnkEntryList_b0236` and `UnkListEntry_b0236` header types. The draft has its own layouts; it needs to be rewritten onto those types.
- **Drafts: 39 rows tagged `lean-e`.** That is the 39 filed by `coord.py file`, less the 0x7100cbaa98 match and the 4 promoted functions, plus the 5 worker matches held for the ceiling. The 7 held functions above are among them. By difference: 12 control flow, 9 operations, 10 registers or order, 6 match (held), 1 conditions and 1 calls.

**Declarations changed to land matches.** Three callers declared a matched function with `void*` or a `void` result. Each now uses the definition's signature, and the matches it affects still match (check.py):
- `CDoorEmmyFXComponent.cpp`: `fn_71007b70d8` returns `u32` and takes the effect object and a bool, the same as its matched twin `fn_71007b6b38`. The callback field's type follows.
- `CDemolitionBlockActivatableActorLifeComponent.cpp`: `fn_71008c4b74` takes the component's typed layout, with a cast at the one call.
- `fn_7100d8a790.cpp`: `fn_7100d8a39c` is an assignment that returns its destination. The converter table stores it type-erased (`TypeConverter::Function`), so the cast sits at the `InitConversion` call, with a comment.
- `UnkTU2553_Manager_ovb0205.cpp`: `fn_7100f0bf10` takes the player-info layout, with a cast at the call.

`decl_plan --grown` and `hub_migrate` moved 5 copied symbols into existing unit headers: `CAnimationComponent.h`, `CAreaFXComponent.h`, `CDemolitionBlockLifeComponent.h`, `CDoorEmmyFXComponent.h` and `CGroundShockerAIComponent.h`. Two existing drafts went along, and `drafts/game/UnkTU437/fn_7100347bd8.cpp` keeps its own text.

**Readability.**
- `fakematch --list` flagged an offset cast in the 0x7100696088 node list. It now reads through a typed node, and it still matches.
- Still flagged:
  - 0x7100444378 (held) clears two padding arrays of `UnkParams` with `memset`.
  - 0x7100b86a68 compares the text at +0x1f8 of a `char*` self, which is the shared declaration's type.
- Owed to later passes:
  - 0x7100774318 reads a weak target three times through a relaxed `std::atomic` load. The sibling `CCentralUnitComponent_b46.cpp` forces the same reload with a barrier.
  - 0x71009014a8 calls the effect loader through a cast to a `(u32, u32)` signature, because the header declares its last parameter `bool` and the original passes 2. `UnkTU2739_Effects_ovb0192.cpp` does the same.
  - 0x71007c43b4 writes two words of `UnkNodeOwner`'s padding through casts, as its two matched siblings do. The header should name those fields.

**Against the callees-done runs**

| Run | Pool | Matched by workers | Cost per matched KB (stop-line figure) |
|---|---|---|---|
| #1081 `lean-c` | callees done, up to 1 KB, head of the ranking | 27% | $4.25 |
| #1082 `lean-d` | callees done, 1 to 4 KB | 15% | $4.40 |
| #1085 `lean-c2` | callees done, up to 1 KB, tail of the ranking | 5% (7% with the permuter) | $24.50 |
| `lean-e` (this run) | 1 undone callee, header-declared, up to 600 B, head of the ranking | **35%** | **$4.08** |

An undone callee did not hurt. The functions had references nearby (55 of 60), and the callee's declaration was already in a header. With a reference, 20 of 55 matched; without one, 1 of 5. What does cost something is the relocation ceiling: 6 of the 21 worker matches (29%) name inline or local statics. The callees-done runs saw that less often.

**Numbers** (`usage.py`, `coord.py stats`)

- API-equivalent cost: $33.17 over 56 transcripts (no bill).
- Stop-line figure: $4.08 per matched KB, $1.58 per matched function. `coord.py wave` never printed the stop line, so `--past-stop-line` was not needed.
- Workers only: $25.41, or $3.13 per matched KB. Coordinator overhead: $7.76.
- Counting only what landed (6.1 KB byte matches and 1.4 KB proved): about $4.40 per KB.
- Spent on jobs where nothing matched: $16.64 (50%).
- Graded attempts: 180. Median start 7,968 tokens, median 12 requests, median last context 42,930 tokens.
- Meters: cache writes 42%, cache reads 24%, output 34%.

**Recommendation.** This pool is worth a larger run.
- **Next:** the other 55 functions of the same group (one undone callee, declared in a header, up to 600 bytes), at the same settings: Opus, budget 4, `--per-worker 5`, `--order nearest`, Ghidra on.
- **After that:** the 176 functions whose one undone callee has no declaration yet. Run them at the same settings as a pilot of 30 first, since each worker then invents a signature, and `land` may hold more of them on declarations.
- **Owner's decision:** whether the six held matches get their ceilings raised (all guard or inline statics, or one template call; the standing narrow approval of 2026-12-04 covers that kind).

**Kit notes**

- No `RECOVERED`, `REQUEUED` or `GAVE UP` lines, and no `FILING FAILED`. The queue was new, so no `SKIP` lines.
- `land` first refused 3 matches on declarations (fixed as above), then staged 21.
- One graded run of 0x71008c4b74 failed outside the worker's code. The compile included another worker's target file, `CText_SetText_lb86a68.cpp`, which that worker had deleted a moment earlier. This is a race between parallel workers in one unit folder. It cost one attempt.
- Rule breaks by workers, each on its own target file:
  - Shell edits instead of the Edit tool, 6 times: Python heredocs or one-liners 5 times, and `sed` once.
  - One `git status`.
  - 0x710088ccd8 ran try.py twice in one turn.
  - 0x7100a1f998's draft is the attempt-3 text, restored after attempt 4. It was graded again at `file` (registers or order) and then proved.

  Every result was graded again at `land` or `file`.
- The first `check.py --update` wrote `O` for the six matches later held, so the second run printed `REGRESSION` for them (as in #1081). The third run, on the merged tree, was clean.
- After the merge with `origin/main`, the 0x71011933cc draft's include `base/UnkCountedResource.h` no longer existed (3b5bd9532). It now includes `base/core/CAsset.h`, which declares the same callee.

**Spell base::core::CAsset and base::core::AssetID in place of the two aliases (#1086, 2026-12-07).**

The two real names #1083 introduced replace their placeholder spellings in the hand-written tree. No code
changes: the aliases named the same types.

- **`UnkCountedResource` -> `base::core::CAsset`**: 195 files.
  - 28 drafts, 20 headers under `include/`, 145 sources under `src/`, and a note in `data/class_members.csv`.
  - Each file now includes `base/core/CAsset.h` instead of `base/UnkCountedResource.h`.
    That header includes the generated `reflected/base/core/CAsset.h` and also takes over
    `fn_710001737c` (the asset's release), the one declaration the old header carried.
    It includes `base/core/AssetID.h` now, where it included `base/UnkStrIdPathPair.h` before.
  - The alias and `include/base/UnkCountedResource.h` are deleted. Nothing generated spelled the old name.
  - Nine files already included `base/core/CAsset.h`; their duplicate line is gone.
- **`UnkStrIdPathPair` -> `base::core::AssetID`, only where the use is an AssetID**: 19 files
  (3 drafts, 3 headers, 13 sources). The uses are the ones that go where #1083 says an AssetID goes:
  - the resource registry: `MakeResourceFromRegistryFactory` (`fn_710002038c`; `UnkTU27.h` and its
    definition) and `fn_7100017878` (`CAsset.h` and its definition), with the casts at their callers
    (`CBlendSpaceResource.cpp`, `CCharClass/fn_71011ac144.cpp`, `CDynamicSmartLinkGroup_Load`,
    `UnkTU232/fn_71001aaf80.cpp` and two drafts);
  - the asset link's assignment `fn_71000267f8`, which already takes `const base::core::AssetID&`: the casts
    in `CHUD/fn_71011dfeb0.cpp`, `CIngameMenu/fn_7100b2de48.cpp`, `CCustomMarkersDialog_Ctor`,
    `CBreakableTileGroup/fn_7100c9db18.cpp` and `CProjectileMovement/fn_7100ac3184.cpp`, the extern
    `g_unk_7172741068` in `CSamusMovement_b36.cpp` and the shoot activator's `vf_0x200` return type.

**lean-c2: the 42 left in the lean-c queue: 3 matches, 39 drafts (#1085, 2026-12-07).**

Lean run `lean-c2` (2026-12-07) finishes the 42 functions that `lean-c` (#1081) left queued. They are never-tried, callees-done functions of 1,024 bytes or less, the bottom of that run's "nearest" ranking. Settings were unchanged: Opus `lean-worker`, budget 4, up to 5 functions of one unit per worker, Ghidra view on, 3 reference matches.

**The queue was prepared again, not continued.** `coord.py` is a verifier file, and #1079 changed it after `lean-c` was prepared, so its recorded hash no longer matched and try.py and `land` would refuse. Following the kit, `prepare.py` was run again on exactly the 42 still-queued addresses (`--order nearest --model opus --budget 4 --per-worker 5 --ghidra`). That gave a new `queue.json` with only those 42 (13 with a reference match, none with a prior draft). `land` and `file` ran with `--tag lean-c2`.

**Results**

- **Workers matched 2 of 42 (5%, 1.1 KB):** 0x7100211c44 (fits a sphere around a box) and 0x7100744fb0 (one frame of a sprite-sheet animation). They matched on attempts 2 and 4. 5 more came back registers or order only, and 35 differ.
- **`permute.py` matched 1 of the 5 registers-only drafts:** 0x710019aeac, a box's bounding radius and its eight corners. Its text was not readable: duplicated locals and a double negation inside the length. The coordinator replaced it with a plain length helper that reads the three components into locals and sums their squares. That text matches too, and it is the one committed. `permute.py` also brought 0x71001191d0 closer (127 to 125) without matching.
- **Proofs.** None of the other 4 registers-only drafts is `proved`, so all 4 stay drafts:
  - 0x710082971c is `tested`;
  - 0x71001191d0 is `inconclusive`;
  - 0x71001af824 and 0x7100889c54 `fail`. Each is a swapped operand order or a moved argument set-up, but the machine test disagrees.
- **Into `src/`: 3 functions, all byte matches.** 0x7100211c44, 0x7100744fb0 and 0x710019aeac (1,896 bytes). None is tier 2.
- **Held matches: 1.**
  - **0x710019bd2c.** A worker's text matched byte for byte, but only with a typed first parameter (a pointer to its own object layout). `include/game/UnkTU223.h` declares the function with `void*`, and two callers use that form: a pooled-create template in `src/base/UnkUnit204/UnkPooledCreate_b54.cpp` and `src/engine/UnkGraphicsSystem.cpp`. With the `void*` signature and a cast, the same body graded 19.6%: the zero stores to the matrix at 0x108 pair up differently. Retyping the shared declaration and its callers is outside a lean run, so it is filed as a draft whose note gives the reason.
  - No match needed a relocation-ceiling raise, and none was raised.
- **Drafts from this run: 39 rows tagged `lean-c2`.** That is the 40 filed by `coord.py file`, less 0x710019aeac, which moved to `src/`. By kind: 23 operations, 11 control flow, 4 registers or order, 1 calls.

**Findings from the workers that a later pass can use** (each is also in its draft's note):

- 0x7100744fb0 reads its element through a file-local view struct. `include/game/UnkBBElement_b218.h` names none of the members it uses (0x50 to 0xf0), and its member at 0x58 is the current animation, whose first field is a name pointer. Those members belong in that header.
- 0x7100211c44 declares a struct derived from `UnkBounded` with one more virtual, at slot 0x48 (after `GetMax`). That slot probably belongs in `include/game/UnkBounded.h`.
- 0x7100b86b84 needs a third (unread) parameter on `fn_71011b7ec0`. Its declaration in `include/game/UnkGuiFrames.h` and its definition lack it, and the original passes 1 there.
- 0x710051cf50 returns a bool (0 or 1 in w0), but `CEmmySearchingAction_Search_ovb0068.cpp` declares it `void`.
- 0x71004f37bc passes the actor as a second argument to `fn_710054abc4`, whose definition in `src/lifted/lifted_054.cpp` takes one.
- The magnet-glove `CParams` surface functions (0x71009ade14 and 0x71009ae110, 80 to 84%) and 0x7100119800 (91%, register choice only, KIND still operations) are the closest non-matches and the best next targets.

**Kit notes**

- **Did the continued-queue fix (#1079) work?** It could not be exercised on this queue. The fix itself changed `coord.py`, which is a verifier file, so a queue prepared before #1079 cannot be continued without preparing again. This run prepared again, so no entry of `lean-c` was in the queue, and no `SKIP` line printed. After `file`, `git status` showed no deleted file under `src/`: nothing `lean-c` landed moved back to `drafts/`. The fix will first be tested by a queue prepared after #1079 and continued by a second run.
- No `RECOVERED`, `REQUEUED` or `GAVE UP` lines, and no `FILED GRADE DIFFERS` or `FILING FAILED`.
- Workers edited through the shell instead of the Edit tool 5 times, each time on their own target file: 4 Python one-liners or heredocs, and one `cp` and `mv`. One worker ran `git status`, and two left a stray background shell. One disassembled its own object with capstone to see past try.py's short diff. Every result was graded again at `land` or `file`.
- `permute.py` was given the draft files by path (the earlier run's note: bare addresses try nothing).

**Cost.** API-equivalent, as `usage.py` reports it: $27.95 over 34 transcripts.

- **The stop line was passed.** At wave 4, after 31 functions, the figure was $17.70 per matched KB. The owner had lifted the $5.00 line until 2026-12-08 08:00 New York time ("Until the reset hike the stop line."), so the run went on with `--past-stop-line` and finished the queue.
- **The stop line's figure is $24.50 per matched KB** ($13.97 a match), over the 2 worker matches. Counting the permuter's match too (3 matches, 1.85 KB), it is about $15.10 per matched KB.
- Workers alone: $22.86, $20.04 per matched KB. Coordinator overhead: $5.09.
- Jobs where nothing matched took $22.09 (79%).
- The median start was 7,968 tokens, the median request count 14 and the median last context 47,287 tokens.
- Graded attempts: 164. Matches by attempt: 1 on the 2nd and 1 on the 4th. With a reference match, 0 of 13 attempted functions matched; without one, 2 of 29.

**Recommendation.** This tail is not worth Opus at the $5.00 line: 5% matched, against 27% for the head of the same ranking (#1081). The rest of the ready pool at this size should wait for references, through matches landing nearby, rather than get another blind pass.

**Boss and Emmy definitions and the Emmy configuration: every placeholder member cleared (#1078, 2026-12-07).**

Every placeholder member of `CCharClassBossAIComponent`, `CCharClassEmmyAIComponent` and `CEmmyConfiguration` is cleared. Their pads (`pad_0x50c[3]` and `pad_0x510[3]` in the Boss definition, `pad_0x50c[0x10c]` in the Emmy definition, `pad_0x1f0[4]` in the configuration) are replaced by real members:

- **seven sourced names**: five of the Boss definition's bytes and two of the Emmy definition's are the storage of reflected properties that `refl_AddFields` registers through getter and setter invokers (`_m_<name>_GetterFunction`);
- **four inferred names**: the Boss definition's `boss_handling_disabled`, and the Emmy definition's `grab_samus_attack_def` (a `CCharClassEmmyGrabSamusAttack` held by value), `target_always_reachable` and `ability_obtained_callback`;
- **four documented unknowns**, each with a row in `data/documented_unknowns.csv`: three Emmy flags and the configuration's word at 0x1f0;
- **alignment padding left to the compiler**: Emmy 0x50c to 0x50f, 0x604 to 0x607 and 0x612 to 0x617, which no function reads or writes.

The rows are in `data/class_members.csv`, `data/documented_unknowns.csv` and one new `data/class_member_types.csv` row (so the generator can spell `CCharClassEmmyGrabSamusAttack`). The headers under `include/reflected/` are regenerated from them; the Emmy subclasses' headers change only because their base changes. Code, function status and drafts are unchanged.

**334 functions move from `reflection-open` to `reflection-declared`** on top of #1069. On its own, before #1069 merged, this change moved 137. The other 197 were held by these pads and by `CCharClassAIComponent`'s members together, so they clear only with both changes.

**base::core::CAsset holds the asset count; base::core::AssetID is the asset link's pair (#1083, 2026-12-07).**

The asset link (`base::core::CAssetLink`) reached three placeholder types: the counted asset it points to
(`UnkCountedResource`), the pair of ids it holds (`UnkStrIdPathPair`), and through the pair the string-id
helper family (`base::UnkStrIdMember`, `base::UnkStrIdMemberOf<Pool>`, `base::UnkEmptyStrIdOf<Pool>`). This
pull request gives the first two their real names and takes the third out of the link's reach.

- **`UnkCountedResource` is `base::core::CAsset`** (sourced). The reflected class gains `ref_count` at +0x54
  (a row in `data/class_members.csv`; `gen_classes` writes it). `UnkCountedResource` is now an alias of it, in
  `include/base/UnkCountedResource.h`. The count is a plain `s32`; the one-member union it was kept in is gone.
- **The pair is `base::core::AssetID`** (sourced), in `include/base/core/AssetID.h`, with members
  `base::global::CStrId id` and `base::global::CFilePathStrId path` and a constructor that copies the two global
  empty ids. `UnkStrIdPathPair` is now an alias of it.
- **`CAssetLink`** spells `AssetID ids; CAsset* resource;`, and its header now records the reflected
  `assetID` property.
- Generators: no change. `gen_classes` output changes only in `include/reflected/base/core/CAsset.h`.

**lean-d: 6 matches and 1 proved among never-tried 1-4 KB functions; 32 drafts (#1082, 2026-12-07).**

Lean run `lean-d` (2026-12-07) is a fresh queue of every `U` function of 1,025 to 4,096 bytes that had never been tried: no draft and no row in `drafts/INDEX.csv`, and every callee done (`hubs.py --ready`). That came to 39 functions (52,980 bytes). They were queued with `prepare.py --model opus --budget 3 --ghidra --order nearest --per-worker 3`. Functions of 1,024 bytes or less were left to another coordinator's run tonight.

This line of work (1 to 4 KB) was parked on 2026-12-05 for running over the stop line. This run uses the owner's lift of the $5.00 line until 2026-12-08 08:00 New York time ("Until the reset hike the stop line."). In the event, `coord.py wave` never printed the stop line, and `--past-stop-line` was not needed. The final figure is under the line (below).

**Results**

- **Every queued function was attempted.** 4 waves ran 28 Opus `lean-worker` jobs, with up to 3 functions of one unit each. The queue is empty.
- **Matched by workers: 6 of 39 (15%), 7,748 bytes.** All 6 land in `src/` as byte matches:
  - 0x7100546d18: `src/game/UnkTU811/UnkTU811_Track_l546d18.cpp`
  - 0x7100e9b960: `src/game/UnkTU2566/UnkTU2566_ShowUsable_le9b960.cpp`
  - 0x71001b2e60: `src/game/msapi/res/CRenderRes/CRenderRes_StaticInit_l1b2e60.cpp`, the unit's static initialiser
  - 0x710008f3b0: `src/game/UnkTU69/UnkTU69_RegisterAttributes_l08f3b0.cpp`
  - 0x71005ba470: `src/game/UnkTU883/UnkTU883_Construct_l5ba470.cpp`, the CHydrogigaAIComponent constructor
  - 0x7101200790: `src/game/GUI/CList/CList_SelectNext_l200790.cpp`
- **Registers or order only: 1.** 0x710015f880 (1,220 bytes) differs only in which registers the unrolled six-face copy uses.
  - `permute.py` tried 1,500 reorderings and did not match it.
  - `drafts.py promote` moved it, and `equiv_test` says `proved` (symbolic). It lands as `NON_MATCHING(minor)`: `src/game/UnkTU182/UnkTU182_CreateCube_l15f880.cpp`.
- **Drafts: 32**, tagged `lean-d` in `drafts/INDEX.csv`: 17 operations, 13 control flow, 2 calls. None build-fails. Four are within reach of a match:
  - 0x71006f9c98 at 91% (one not-found path of a lookup)
  - 0x71003d5f44 at 83% (a turn-speed select the original duplicates per branch)
  - 0x7100186d90 at 66%
  - 0x7100182ea0 and 0x7100176fc8 at 56% each
- **Held matches: none.** No match needed a relocation ceiling raised. check.py's hand-written unchecked count stays at the ceiling.

**Against the earlier 1 to 4 KB waves**

Never-tried functions whose callees are all done did better than the pilot of 2026-12-04, whose queue was half most-similar and half random:

| Run | Matched | Rate | Cost per matched KB |
|---|---|---|---|
| `pilot14o` (Opus) | 3 of 32 | 9% | $7.02 |
| `pilot14s` (Sonnet) | 4 of 39 | 10% | $2.61 |
| `lean-d` (this run, Opus) | 6 of 39 | 15% | $4.40 (stop-line figure) |

Counting the proved function as well, this run is 7 of 39 done (18%).

The `nearest` order was not what helped. Only 6 of the 39 functions had a reference match in their context, and all 6 of those failed. All 6 matches came without a reference. What they had in common was shape:
- a constructor
- two static initialisers or registration lists
- a list select-next
- a show-usable icon routine
- a tracker update

**Ten near-identical particle quad builders in unit 210 all failed.** They are 0x7100176fc8 through 0x710018d3d0, about 1.3 KB each, and all ten are in this run's drafts. Each still differs in the loop counter: Clang reduces `particles[i]` to a byte offset compared against `count*4`, while the original keeps a 32-bit index. A worker who solves that loop once would likely unlock the whole family.

**Numbers** (`usage.py`, `coord.py stats`)

- Graded attempts: 107. Matches came on attempt 1 (4), attempt 2 (1) and attempt 3 (1).
- API-equivalent cost: $33.29 in all (no bill).
  - Stop-line figure: $4.40 per matched KB, $5.55 per matched function.
  - Workers only: $27.94, or $3.69 per matched KB.
  - Coordinator overhead: $5.35 when usage.py ran; landing adds a little more.
  - With the proved function's 1,220 bytes counted: about $3.80 per KB.
- Spent on jobs where nothing matched: $21.88 (66%).
- Median worker start 7,970 tokens, median 18 requests, median last context 63,708 tokens.
- Meters: cache writes 36%, cache reads 23%, output 41%.

**Recommendation.** One worker on the unit-210 quad-builder loop could turn ten drafts that are close on instruction count into matches. That costs less than another never-tried 1 to 4 KB queue: the ready set has no never-tried functions of this size left.

**Declarations.** `decl_check`: multi-file 165 -> 165 (248 -> 248 extra copies), conflicting 0 -> 0. `struct_check`: no name gained a definition.
- `decl_plan --grown` and `hub_migrate` moved 24 symbols into 7 existing unit headers:
  - `GUI/CList.h`
  - `UnkTU1501.h`
  - `UnkTU2564.h`, which took 14 globals shared with `src/game_s7/fn_7100e72680.cpp`
  - `UnkTU372.h`
  - `UnkTU69.h`
  - `UnkTU883.h`
  - `msapi/res/CRenderRes.h`
- `hub_migrate` also took 5 existing drafts along.
- Two moves were finished by hand:
  - **`CRenderRes.h`.** `hub_migrate` appended a three-declarator line (`g_unk_716e454178`, `g_unk_716e4542f8`, `g_unk_716e4541f8`) three times and left both source copies in place. Its compile probe failed on the multi-declarator line. The header now has the one line, and both files include it. `fn_71001b1dd0` is minor and unchanged; check.py shows no EQUIV line.
  - **`g_unk_7101649ed8`.** `decl_plan` could not plan it (a global in no unit's data span). It is declared once in `UnkTU811.h` for its two readers in unit 811. Both files still match.

**Readability.**
- `fakematch --list` flags one line in this run's new files: the proved 0x710015f880's `__builtin_memcpy` of each face's raw bytes, as an untyped store. It is the original's own copy of an untyped blob, not a steering form. The other lines it lists are older code in files that `hub_migrate` touched.
- `fakematch --unset` shows nothing new.
- 0x7101200790 reads its declared parameter type through a local placeholder layout, as its sibling `CList_Selection_ovb0059.cpp` does. The type is owed one shared layout.

**Kit notes**

- No `RECOVERED`, `REQUEUED` or `GAVE UP` lines. `coord.py file` filed only this run's results: the queue was new, so the re-filing seen in #1076 and #1077 did not happen.
- `--per-worker 3` was used, not the default 10. These functions are 1 to 2.4 KB, and the unit-210 family alone has 10 of them.
- `coord.py` changed on `main` during the run (merged after landing). `land` and `file` ran under the hash recorded at prepare time.
- **Workers that broke `worker.md`:**
  - Three edited their target once through the shell (a Python heredoc, `sed -i`, a Python script): 0x71003d5f44, 0x7100e9c43c and 0x71001c7830. Every result was graded again at `land` or `file`.
  - The 0x710015f880 worker ran try.py twice in one command, so its attempt count may be 3, not 2.
- **Drafts with known flaws:**
  - The 0x710019a684 draft is the attempt-3 text (12.8%), not the best-scoring one (25.2%). The worker judged its loop closer to the original's.
  - The 0x71010db138 draft keeps a steering local (`no_fade`), which must come out before it is used.
  - The 0x7100fd7c3c draft declares fn_7100fd5a90 with a `noescape` pointer, which conflicts with its by-value definition in its sibling file, and it keeps an unused `(void)slot`.

**lean-c: fresh nearest-ranked queue, 11 matches and 5 proved into src/, 39 drafts (#1081, 2026-12-07).**

Lean run `lean-c` (2026-12-07) used a fresh queue. Candidates were the never-tried ready functions: status `U`, every callee done (`hubs.py --ready`), 1,024 bytes or less, and no row in `drafts/INDEX.csv`. Exactly 100 qualified, all of them, including what was left of the two earlier queues. `prepare.py --order nearest --model opus --budget 4 --per-worker 5 --ghidra` queued 97 of them; 3 were already defined in `src/`. The queue was rebuilt now because about 180 functions had landed or been drafted since the earlier queues were prepared, so their "nearest reference" ranking was stale. Like the two runs before it, this run goes above the default shape's 400-byte cap on the owner's order.

**Partial run.** 6 waves ran (48 Opus `lean-worker` jobs, 55 functions). The coordinator then stopped handing out jobs to keep room in its own context for landing. **42 functions are still queued** in the worktree's `build/lean/queue.json`. They have no attempt and no draft, so they stay never-tried. The stop line was not reached. Under the owner's instruction relayed during the run ("Until the reset hike the stop line": the $5.00 line does not end a run until 2026-12-08 08:00 New York time), the run could have gone past it with `--past-stop-line`. It never needed to.

**Results**

- **Workers matched 15 of 55 (27%, 7.9 KB).** 10 more were registers or order only.
- **`permute.py` matched none of the 10.** It brought 4 closer without matching (0x7100660e5c, 0x71004ea7b0, 0x7100a0f074, 0x71000f37e8).
- **5 of the registers-only results are `proved`** (walk 2, symbolic 3; 2,284 bytes) and go into `src/` as minor: 0x71000f38bc, 0x7100660e5c, 0x7100a0f074, 0x7100b72940 and 0x7100b73298. Three stay drafts as `tested` (0x7100072038, 0x71000f37e8, 0x71004ea7b0) and one as `inconclusive` (0x7100226d9c). 0x71000eeae4 is held on a declaration: its copy of `fn_71000eee7c` differs from that function's definition, which landed on `main` after the queue was prepared.
- **Into `src/`: 16 functions.** 11 match and 5 are proved equivalent. The 11 matches are 0x710115398c, 0x71007a0f30, 0x71007610d4, 0x71006911dc, 0x71010ff6f4, 0x7100e2f10c, 0x7100969ff4, 0x7100db18e4, 0x71006dd8a4, 0x71009b49dc and 0x7100dde21c.
- **Matches held in `drafts/` (4).** Each row's note gives the reason.
  - **0x7101164f0c.** `UnkPlayerLife_ovb0049` and `UnkPlayerLifeActor_ovb0049` would each gain a second, different definition. Here `field_0x338` is read as f32, where `CPlayerLifeComponent_Life_ovb0049.cpp` has it as s32, and the actor has a pointer at 0x228. The two need one layout in a header first.
  - **0x71007523e8 and 0x7100762f64** (the Breakable hint and vignette `Store` functions). Each copies `fn_71007531f8` (the flag-map reserve) and the `UnkEnumType` global `g_unk_7172735f58` into one more file, which `decl_check --strict` fails: 3 and 6 files. Both symbols need one header first.
  - **0x710050b928.** It needs a relocation-ceiling raise, which this run never does. There are 8 unresolved references, all to the function's own local statics `s_character` and `s_emmy_grab` and their guard variables. It also reads its animation id through a reinterpret_cast to `CStrId&` with an explicit destructor call, which a later pass should replace by giving `CEmmyGrabSamusAttack_BuildAnimationIdForKind` a real `CStrId` return type.
- **Drafts from this run: 39 rows tagged `lean-c`.** That is the 40 filed by `coord.py file`, less the 5 proved functions that moved to `src/`, plus the 4 held matches above. The non-matches differ mostly in block layout or control flow (17), operations (12), or registers or order (5 left after promotion).

**Declaration and layout changes made to land the matches**

- `UnkAIJ_b0144` now has one layout, in `include/game/UnkAIJ_b0144.h` (owner at 0x30, modes at 0x14570). `UnkTU2702_AI_ovb0144.cpp` and the new `UnkTU2702_SetMode_l0ff6f4.cpp` both include it.
- `CEnemyMovement_Core_ovb0013.cpp` declares `fn_7100969ff4` on the forward-declared `UnkObject_l969ff4*`, the type its definition takes, and casts its byte-array member at the call. Its neighbouring calls already do the same. The `void*` form loses the match (58.9%).
- 0x7100e2f10c takes `fn_7100f05fb4` with the `UnkDropSlot_ovb0208*` signature that `UnkTU2562_Billboard_ovb0208.cpp` uses. Its file-local types are renamed with an `_le2f10c` suffix so they don't become second definitions of `UnkArea`, `UnkDroppedItem` and `UnkDroppedItemManager`. 0x7100db18e4's local `UnkRecord` got the same treatment (`UnkRecord_ldb18e4`).
- `decl_plan --grown` and `hub_migrate` moved 10 copied symbols into unit headers. `include/game/UnkTU274.h` is new, and 7 headers were extended. Two existing drafts went along. `drafts/game/UnkTU2562/fn_7100e2c5b0.cpp` keeps its own text, because with the edit it would not compile.

**Kit notes**

- 0x710045ba68 printed `REQUEUED`: its first worker was denied a `cat` of its context and stopped without an attempt. The second worker finished it (a non-match). There were no `RECOVERED` or `GAVE UP` lines.
- `coord.py file` filed only this queue's functions. The refiling of earlier runs' results that #1076 and #1077 reported did not happen, because the queue was new.
- `permute.py` given bare addresses tries nothing (`0 functions to try`). It has to be given the draft files with `--drafts`.
- Workers edited through the shell instead of the Edit tool 7 times, each on its own target file: `sed` 4 times, a Python script or heredoc 3 times. One worker also moved its file with `mv`. Every result was graded again at `land` or `file`.
- The second `check.py --update` printed a spurious REGRESSION for 0x710050b928. The first run had written it `O` before it was moved back to `drafts/`. The third run, after the merge, was clean.

**Cost.** API-equivalent, as `usage.py` reports it: $33.36 over 49 transcripts.

- The stop line's figure is **$4.25 per matched KB**, or $2.22 a match.
- Workers alone: $26.41, $3.36 per matched KB. Coordinator overhead: $6.95.
- Jobs where nothing matched took $17.64 (53%).
- The median start was 7,972 tokens, the median request count 15 and the median last context 46,155 tokens.
- Graded attempts: 189. Matches by attempt: 4 on the 1st, 2 on the 2nd, 4 on the 3rd and 5 on the 4th.
- With a reference match, 8 of 22 attempted functions matched (36%); without one, 7 of 33 (21%).

**Did the fresh ranking help?** Yes, somewhat. 15 of 55 matched (27%), against 25% for the tail of the 401 to 1,024-byte queue (#1077) and 15% for the tail of the 400-byte queue (#1076). The cost per matched KB ($4.25) is below #1077's half ($4.75 over worker matches) and #1076's ($6.0). This queue mixes sizes, and its head was the earlier queues' least-tried functions re-ranked against today's matches. Recommendation: the 42 left are the bottom of this ranking. Run them only after enough new matches land to give them references, or at Sonnet.

**CWaitAction, CLavaPumpComponent and CDroppableComponent: members from their readers and writers (#1080, 2026-12-07).**

The pads of three runtime classes are laid out as real members: `behaviortree::CWaitAction` (`pad_0x48`, `pad_0x51`), `CLavaPumpComponent` (`pad_0x80`) and `CDroppableComponent` (`pad_0x44`). Nineteen rows go into `data/class_members.csv` and three into `data/class_member_types.csv`; main's `base::core::CAssetLink` row (#1075) now also names the droppable in its note. The three headers under `include/reflected/` are regenerated from these rows. Code, function status and drafts are unchanged.

Every new member gets an inferred name from its readers and writers. None needed a documented unknown, and no reflection field (`data/reflection_fields.csv`, the subclasses' tables included) lies at any of these offsets.

- `CWaitAction` and `CLavaPumpComponent` are now free of placeholders.
- `CDroppableComponent` is not. Its sound handle at 0x78 is typed with the hand-made placeholder `UnkSoundHandle`, so its functions stay open until that type gets a name (below). Its asset link at 0x88 is typed `base::core::CAssetLink`, the name #1075 gave `UnkStrIdPathResource` while this branch was open.

**49 functions move from `reflection-open` to `reflection-declared`.**

**Lean kit: continued queues skip what an earlier run handled; land records held matches (#1079, 2026-12-07).**

Kit fix for a lean batch whose queue (`build/lean/queue.json`) is continued by a second run after the first run's pull request merged. It changes no game source.

**The bug (seen in PR #1076 and #1077).** `coord.py file` re-filed the whole queue, the earlier run's results included, and moved functions that the earlier PR had put in `src/` back into `drafts/` (9 functions in one batch, 8 in the other, restored by hand). `coord.py land` printed `MISSING` for the earlier run's held matches, and marked the matches it held back for declarations as `failed` rather than `held`.

**The fix** (`tools/batch/lean/coord.py`):
- `land` and `file` skip a queue entry an earlier run handled, with one `SKIP 0x<addr>: ...` line each (`earlier_run`).
  - Marker: `land` records `landed_by` and `file` records `filed_by` (the run's tag) in the entry once they succeed. A different tag on a later run is skipped. The same tag is not, so a rerun within one run (after a `FILING FAILED` fix) still files again. `land` takes an optional `--tag`.
  - Fallback for queues written before the markers: an entry whose function the function list already shows as defined in `src/` (`O`, `m` or `M`) is skipped. `prepare.py --from-src` entries (`in_src`) are never skipped by this test.
- `land` records a match it holds back as `held`, with the reason in the entry's `held` field, not `failed`: a match the declaration check names, and a match whose file is gone because it was moved to `drafts/` (a row of `drafts/INDEX.csv`; this one prints a SKIP line, not `MISSING`). A held entry is graded again by the next `land`, and lands if it is back in `src/` and matches. A missing file with no draft row is still `MISSING`/`failed`.
- `coord.py stats` reports `held` (address to reason) beside the status counts.
- `COORDINATOR.md`: a "Continuing a queue" paragraph, `--tag` on the `land` step, and the `held` rule.

**Tests** (`tools/tests/test_batch_lean.py`, class `ContinuedQueue`): `file` skips a function `src/` already defines; `file` skips another run's `filed_by` and files its own run again; `file` records its tag, and an `in_src` entry is never skipped by the tree test; `land` skips another run's `landed_by` and a function the tree defines; `land` records `landed_by`, holds a missing file with a draft row, and still says `MISSING` without one; `land` holds a match the declaration check names, `stats` counts it apart from `failed`, and it lands after the fix. The `FilingFixes` setup moved into a shared base class unchanged.

**Gates:** `python -m unittest discover -s tools/tests -t .`, `policy_check.py`, `gen_commands.py --check` (current; `docs/commands.md` is unaffected). `check.py` and the generators were not run: no game source changes.

**lean-nt1k-b: 11 functions of 401 to 1,024 bytes (10 matching, 1 proved); 46 drafts (#1077, 2026-12-07).**

Lean run `lean-nt1k-b` (2026-12-07) continues the queue of `lean-nt1k` (#1073): every `U` function of 401 to 1,024 bytes whose callees are all done (`hubs.py --ready`) and that had no draft, queued `--order nearest`. Like the first half, it runs above the default shape's 400-byte cap on the owner's order. Workers were Opus `lean-worker`s with up to 5 functions of one unit each and an attempt budget of 4. The verifier hashes were unchanged since the queue was prepared, so the queue was kept as it was.

**Partial run.** 5 waves (40 workers, 57 functions) ran. The coordinator then stopped handing out jobs to keep its own context within budget. 60 functions are still queued in the worktree's `build/lean/queue.json`. The stop line was not printed, but the run's cumulative figure is now close to it ($4.65 of $5.00 per matched KB), so a third half would probably stop on it soon.

**Results**

- Workers matched 14 of 57 functions (8.5 KB). 9 more were registers or order only.
- `permute.py` turned 2 of those 9 into matches. 0x710057e5cc only needed a statement moved. For 0x710035ded8, the permuter swapped the branches of `if (legs != 0)`, putting the empty-path case first; the text still reads plainly.
- 2 of the registers-only functions are `proved` by the symbolic proof: 0x71007e3f6c and 0x7100e03570. 0x71007e3f6c lands as `NON_MATCHING(minor)`; 0x7100e03570 is held (below). 2 are `tested` only (0x71003dcd1c, 0x71006a0024) and 2 are `inconclusive` (0x7100327d20, 0x710087eba4). All four stay drafts.
- **Into `src/`: 11 functions.** 10 match (8 from workers and 2 from the permuter) and 1 is proved equivalent.
- **Held in `drafts/`: 8.** Each row's note gives the reason.
  - **A parameter type differs from the callers' declaration (3).**
    - 0x71004d2258 (match). Its caller's file, `CCooldownXBossAIComponent_Phases_ovb0088.cpp`, declares it on `UnkCooldownXMsgAI_ovb0088*`. Taking that type and casting inside loses the match: the original computes the base at +0x149a0 once.
    - 0x7100e91a28 (match). `UnkTU1689_MapMenu_ovb0203.cpp` declares it on `UnkMapData*`. Taking that type and casting inside comes out 4 instructions short.
    - 0x7100c7f13c (registers or order, not proved). Its declaration elsewhere uses `UnkSampleParams*`.
  - **A copied declaration that `decl_plan` cannot plan, because its type is defined per file (3).**
    - 0x7101099620 (match): `CGUIManager_FindInEntryListByKey`.
    - 0x71006fa570 (match): `CopyConstructNestedRntVector`, the same blocker as #1073's 0x7100fbbd78.
    - 0x7100e03570 (proved): `g_unk_71727be8d8`. `hub_migrate` tried to move it and undid the move, because the header edit collides with `UnkTU2577_Fade_ovb0190.cpp`'s own `UnkTunable`.
  - **The relocation ceiling would have to be raised, which this run never does (2).**
    - 0x71005c06fc (match): 8 unresolved GOT references to the guard and static of the inline `GameManagerIdTable()`.
    - 0x71010774b0 (match): 17 unresolved GOT references to the guards and statics of `RegistryLookupFlags_l0774b0()`, `GameManagerIdTable()` and `UnkRegistryDefaultWord()`.
  - The first six each need one shared header for a type before they can land.
- 0x71009e29ec matched byte for byte with its own parameter types, but the declared `UnkSamusMovement_l9e13b4*` with a cast inside gives 88.6%. It is filed as a draft (operations) and has the same blocker.
- Drafts from this run: 46 rows tagged `lean-nt1k-b`. This includes the 8 held functions, among them 0x7100e03570, which is proved.

**Reusable findings**

- Casting a declared parameter type to a local view struct at the top of a function can lose a match. Clang sinks the cast into each use, so the original's single base register is lost (0x71004d2258, 0x7100e91a28, 0x71009e29ec, 0x71009e244c). Where a function's own type matches, the fix is to unify the declarations in a header, not to cast.
- 0x710092e5c0 and 0x71004d262c: the original's `b.lt` and `fcsel hi` suggest conditions written as `!(x >= 0)` and `!(t <= 0)`.
- 0x7100a5f3b0: the original gives each by-value sound-handle temporary its own stack slot. The three callees' declarations (`fn_7100108b90`, `fn_7100108c2c`, `fn_7100108be8`) take the word by reference, which probably needs to become by value.

**Declarations.** `decl_plan --grown` and `hub_migrate` moved 5 symbols into unit headers: `g_unk_7101a6b7f0` into `UnkTU1115.h`, `fn_71011ba1d4` into `UnkTU2744.h`, and `fn_710027df74` into `navmesh/CNavMesh.h`. Two more, `fn_710035f70c` and `fn_710035f810`, went into a new `UnkTU442.h`. They also took two existing drafts along. `decl_check` counts are unchanged: 165 symbols in more than one file and 248 extra copies, before and after. `struct_check` passes.

**Kit notes.**

- **`coord.py file` refiled the first half's results.** In a queue continued after an earlier batch landed, `coord.py file` filed the earlier batch's registers-only results again. It moved 8 functions out of `src/` that #1073 had landed (0x71002073c8, 0x7100206bb4, 0x710105f214, 0x710086fef0, 0x7100c8f02c, 0x7101001948, 0x71001ba980, 0x71001b8098) back into `drafts/`. Its `FILED GRADE DIFFERS` lines for 0x71002073c8 and 0x7100206bb4 come from this. The 8 sources were restored from `HEAD`, and their new drafts and rows were removed with `drafts.py absorb`. `land` also prints `MISSING` for the first half's held matches. A fix belongs in its own pull request: `file` and `land` should skip results from a run that already landed.
- There were no `RECOVERED`, `REQUEUED` or `GAVE UP` lines.
- Six workers made one edit each through the shell (a Python script, `sed` or a heredoc) instead of the Edit tool. Each touched only that worker's own target file, and every result was graded again at `land` or `file`.

**Cost.** API-equivalent, as `usage.py` reports it for the whole queue (both halves): $93.65 over 98 transcripts. The stop line's figure is $4.65 per matched KB, workers alone $3.72, and coordinator overhead $18.64. $62.83 (67%) went to jobs where nothing matched. The median start was 7,974 tokens and the median request count 16. This half alone: about $40.55, or about $4.75 per matched KB of worker matches (8.5 KB), and about $3.85 per KB for the workers alone. Matches by attempt (both halves): 16 on the 1st, 13 on the 2nd, 11 on the 3rd, 7 on the 4th. The match rate fell as the `nearest` order reached functions with weaker references: 14 of 57 (25%) in this half, against 33 of 84 (39%) in the first. Recommendation: don't continue this queue at Opus. The 60 left are the least similar to matched code, and the figure is already near the line.

**lean-nt400-b: second half of the never-tried ready batch (12 matching, 5 proved) (#1076, 2026-12-07).**

This is the second half of the lean batch over the never-tried ready functions that PR #1074 started (status `U`, every callee done, 400 bytes or less, no row in `drafts/INDEX.csv`; `prepare.py --model sonnet --budget 3 --ghidra --order nearest`). It ran on a new branch from `main` in the same worktree and kept that run's `build/lean/queue.json`. The verifier hashes were unchanged since prepare time, so nothing was prepared again.

Nine waves (72 Sonnet `lean-worker` jobs) worked 81 of the 112 queued functions. The coordinator stopped handing out jobs to keep room for landing; the stop line was not reached. **31 functions are still queued.** They have no attempt and no draft, so they stay never-tried.

- **Into `src/`, matching: 12.**
  - The workers matched 12. 8 of those land: 0x71006ebb80, 0x7100ec1138, 0x7100e1cd34, 0x710109cd70, 0x71006a8d94, 0x71007b4a88, 0x7100904a0c and 0x7100adc858 (2,120 bytes).
  - The permuter matched 4 of the 17 registers-only results, and all 4 land: 0x7100c9bf14, 0x71007d48ac, 0x71008f4aa0 and 0x7100644084 (868 bytes). It brought 6 others closer without matching them.
- **Into `src/`, verified equivalent: 5.** These are registers-only results promoted with a `proved` verdict (walk 1, symbolic 4; 1,276 bytes): 0x71003b89c0, 0x71003daa70, 0x71009195c4, 0x7100a09bf8 and 0x7100da0ae8.
- **Matches held in `drafts/` (4).** Each has its reason in its `INDEX.csv` row.
  - **0x7100005c98.** The original calls fn_71000152b8 with x0 only, but it is declared with two parameters. fn_7100195304 is declared on `UnkNamedNode`, which differs from this match's types.
  - **0x71002f7048.** `include/game/UnkTU426.h` declares it on `UnkResourceHandle` and `UnkResourceManager`. The match needs a handle with a copy-assign and a manager virtual at slot 2, and neither header has them.
  - **0x71001243d4.** Its `UnkPolygon2D` and `UnkPolygonCollection2D` would be a 4th and a 3rd different definition of those names (`struct_check`). The two types need one layout in a header first.
  - **0x710033c174.** It needs a reloc ceiling raise, which this run did not do. There are 5 unresolved references, all to the guard variable and the static of the inline helper `GameManagerIdTable()::s_table` (a function-local static of an inline helper, not a jump table or vtable).
- **Other drafts: 60.** The 8 registers-only drafts are held for these reasons:
  - `equiv_test` says `tested`, not proved, for 6: 0x7100070f00, 0x71005b5508, 0x71007df9a4, 0x71009a0018, 0x7101173ac8, 0x71011ced1c.
  - It says inconclusive for 0x71011610f4.
  - 0x7100744d90 is held on its declaration: the tree declares it on `UnkUnit2560Element*`.
  - The other 52 differ in operations, control flow or calls.
- **Readability.**
  - The 0x7100ec1138 match had two single-member unions. Both came out, and it still matches.
  - The unit 2560 drop list was defined twice with different texts: once in the new 0x7100e1cd34 match, with a default constructor and a destructor, and once in its matched sibling 0x7100e1d620. It now has one layout, in `include/game/UnkDropList_le1d620.h`, and both files still match.
  - `fakematch --list` and `--unset` show nothing on the landed files.
- **Kit notes.**
  - **`coord.py file` re-filed the whole queue, the earlier run's results included.** It moved the 9 functions that PR #1074 had put in `src/` (7 proved and 2 permuter matches) back into `drafts/`. It printed `FILED GRADE DIFFERS` for 0x7100147454 and 0x710088256c (order, then match), and `NO DRAFT` for three of the earlier run's held matches. It also printed `FILING FAILED 0x710090c4f8`, an earlier-run function whose existing draft was kept. All 9 were restored with `git checkout` and `drafts.py absorb`. **`file`, and `land`'s `MISSING` lines, should skip entries a merged earlier run already filed or landed.**
  - `coord.py land` again marked the matches held back for declarations as `failed`. They were set to `held` in `queue.json`.
  - There were no `RECOVERED`, `REQUEUED` or `GAVE UP` lines.
  - The contexts were prepared before `main` renamed `base::UnkRefCounted` and `UnkStrIdPathResource`. No new file uses the old names.
- **Numbers (this half).**
  - Matched on attempt 1 / 2 / 3: 5 / 5 / 2.
  - Graded attempts: 219.
  - With a reference match: every match.
  - API-equivalent cost: about $17.7 in all ($10.47 workers, about $7.2 coordinator).
  - Per matched KB: about $6.0 over the workers' 12 matches (2.95 KB), or $4.7 with the permuter's 4 counted (3.8 KB). Workers only: $3.55.
  - Stop-line figure for the whole run, both halves: $4.83 per matched KB (line $5.00). This half alone was past the line over the workers' matches, so a third half would likely cross it.
  - Median worker start: 7,974 tokens.
  - Spent on jobs where nothing matched: 64% (the whole run).
- **Declaration counts.** `decl_check`: multi-file 165 -> 165 (248 -> 248 extra copies), conflicting 0 -> 0. `struct_check`: no name gained a definition. `hub_migrate` moved 8 copied symbols into unit headers (1 created, 5 extended).
- **Recommendation.** Matches came at 15% of attempted functions, against 32% in the first half: the `nearest` order put the likeliest functions first. The 31 left are the queue's tail. A fresh `--order nearest` queue over other ready functions is likely to do better than finishing it.

**base::core::CAssetLink and base::FixedVector named; swarm controller links and lists typed (#1075, 2026-12-07).**

Two placeholder types that the swarm controller definitions' pads were waiting on get real names, and the
pads #1071 left open become typed members.

- **`UnkStrIdPathResource` is `base::core::CAssetLink`** (sourced), now declared in
  `include/base/core/CAssetLink.h`. `base/UnkStrIdPathPair.h` includes it, so every includer still sees it.
- **`UnkFixedVector_l808234<T, N>` is `base::FixedVector<T, N>`** (inferred), in `include/base/FixedVector.h`.
- **`data/class_members.csv`**: `CCharClassSwarmControllerComponent` gains six asset links and three id lists, and
  `CCharClassRedenkiSwarmControllerComponent` gains twelve asset links. Their pads at 0x2a0, 0x334 and 0x708 are
  gone. `data/class_member_types.csv` gains the two spellings.

Three commits, so a failure can be located: the asset link rename, the fixed vector rename, then the rows.

**lean-nt400: 26 matches and 7 proved from never-tried ready functions (#1074, 2026-12-07).**

A lean batch over the never-tried ready functions (owner, 2026-12-07: "Never-tried callees-done first"):
status `U`, every callee done (`tools/hubs.py --ready --max-size 400`), no row in `drafts/INDEX.csv`. 220 such
functions were queued (`prepare.py --model sonnet --budget 3 --ghidra --order nearest`). The coordinator stopped
handing out jobs after 11 waves to keep its own context in budget; the stop line was not reached. 108 functions
were worked by 88 Sonnet `lean-worker` jobs. The other 112 are still queued in the run's worktree and have no
attempt and no draft, so they stay never-tried.

- **Into `src/`, matching: 26.** The workers matched 35. 24 of those land. The permuter matched 4
  registers-only results, and 2 of those land.
- **Into `src/`, verified equivalent: 7.** These are registers-only results promoted with a `proved` verdict
  (walk 2, symbolic 5; 1,364 bytes): 0x71000eee7c, 0x710077a1b0, 0x71008e9608, 0x71008e9f0c, 0x710091ae74,
  0x7100f843e8, 0x7100fb0c18.
- **Matches held in `drafts/` (13).** Each has its reason in its row.
  - Declarations that disagree with a caller's local declaration or with another definition: 0x710014a934,
    0x7100224c70, 0x7100212794, 0x71002128f4, 0x7100649b44, 0x7100dde5d0, 0x71011a1d00, and the permuter's
    0x710014699c and 0x7100c7ebe4. The two UnkTU302 functions call 0x7100211a84 as returning a 12-byte vector,
    but its matched definition returns a 24-byte struct. One of the two is wrong and needs a look.
  - A second, different definition of an existing type: 0x7100f02c84 (`UnkHearingStimulusDefs`) and
    0x7100581f88 (`UnkGobblerAI_l581de0`). Each needs its layout in a header first.
  - A third local declaration of `GetReflectedFieldTypedPtr`, which has no header: 0x71000ee8f0.
  - A reloc ceiling raise (10 unresolved guard-variable and inline-static references through
    `refl_GetSingleton`): 0x710082a500. Per the run's rules no ceiling was raised.
- **Other drafts: 62.** There are 38 operations, 13 control flow, 9 registers or order, 1 conditions and 1
  calls. The 9 registers-only drafts are held for these reasons:
  - Three call 0x7100331c7c with one argument, but `CAbilityShinespark.h` declares two: 0x7100700f40,
    0x71008dbd68, 0x710097e8f8.
  - Four have declaration conflicts: 0x7100addcc8, 0x7100adeaf4, 0x7100d4b8f4, 0x7100eb7f08.
  - `equiv_test.py` says inconclusive for 0x71007294d4.
  - `equiv_test.py` fails 0x7100eeb330.
- **Kit notes.**
  - `prepare.py --ghidra` could not lock the main checkout's Ghidra project while other worktrees used it, so
    the run worktree got its own copy of `build/ghidra`.
  - `coord.py land` marks a match held back for declarations as `failed`. The 7 held were set to `held` in
    `queue.json` before `file`.
  - `FILED GRADE DIFFERS 0x710119a3d0`: the worker recorded registers, and filing graded it operations
    (88.0%).
  - There were no `RECOVERED`, `REQUEUED` or `GAVE UP` lines, and no `FILING FAILED`.
  - The permuter's temporaries in 0x7100c7ebe4 were renamed by hand. That changes no code.
  - Workers who matched with a type that a caller declares as `void*` or with other parameters left the
    conflict for the coordinator. A brief line asking them to check `declfile.py` before the first graded run
    would save attempts.
- **Numbers.**
  - Matched on attempt 1 / 2 / 3: 15 / 11 / 9.
  - Graded attempts: 263.
  - With a reference match: every match.
  - API-equivalent cost: $22.38 in all, or $3.26 per matched KB (stop line $5.00), counting 28 matched
    functions (6.9 KB).
  - Workers only: $13.65, or $1.99 per matched KB.
  - Median worker start: 7,975 tokens.
  - Coordinator overhead: $8.73.
  - Spent on jobs where nothing matched: 42%.
- **Declaration counts.** `decl_check`: multi-file 165 -> 165 (248 -> 248 extra copies), conflicting 0 -> 0.
  `struct_check`: no name gained a definition. `hub_migrate` moved 11 copied symbols into unit headers (3
  created, 7 extended).

**lean-nt1k: 30 functions of 401 to 1,024 bytes (24 matching, 6 proved); 54 drafts (#1073, 2026-12-07).**

Lean run `lean-nt1k` (2026-12-07, on the owner's order "never-tried callees-done first"). The queue was every `U` function of 401 to 1,024 bytes whose callees are all done (`hubs.py --ready`) and that has no row in `drafts/INDEX.csv`: 201 functions, queued `--order nearest`. This band is above the default shape's 400-byte cap and runs on the owner's order, in the shape of the Opus pilot: Opus `lean-worker`s, up to 5 functions of one unit each, attempt budget 4. The sister batch `lean-nt400` covers the functions of 400 bytes and less.

**Partial run.** 7 waves (56 workers, 84 functions) ran before the coordinator stopped handing out jobs to keep its own context within budget. 117 functions are still queued in the worktree's `build/lean/queue.json`, and a fresh coordinator can go on from there. The stop line was not reached.

**Results**

- Workers matched 33 of 84 functions (19.9 KB). By attempt: 11 on the 1st, 10 on the 2nd, 7 on the 3rd, 5 on the 4th. 26 of the 33 had a reference match in their context, 7 had none.
- 11 were registers-only. `permute.py` turned 3 of them into matches (0x7100206bb4, 0x71002073c8, 0x7100584590). The permuter's text for 0x7100584590 had a doubly negated condition: it is written back in the plain form, `dot <= 0.0f && (front || random <= 0.7f)`, which is exactly equivalent and still matches. 6 are `proved` by the symbolic proof and land as `NON_MATCHING(minor)`: 0x71001b8098, 0x71001ba980, 0x710086fef0, 0x7100c8f02c, 0x7101001948, 0x710105f214. 2 are `tested` only and stay drafts (0x7100499838, 0x71005f4680).
- **Into `src/`: 30 functions.** 24 match (22 from workers and 2 from the permuter) and 6 are proved equivalent.
- **Held in `drafts/` as matches: 12.** Each row's note gives the reason.
  - 8 need a raised relocation ceiling, which this run never raises: 0x71001b1b90, 0x7100303d4c, 0x710043c634, 0x7100466fd8, 0x7100584590, 0x71006004d4, 0x710099295c and 0x7100d8896c. Seven read a GOT slot through a guard or inline-helper static that has no resolvable name. 0x7100d8896c reads the vtable of a local struct.
  - 4 copy a declaration that `decl_plan` cannot plan: 0x7100fbbd78 (`CopyConstructNestedRntVector`), 0x7100124170 (the `Reserve` of `fn_710011f1ec` on a per-file struct), 0x7100aeead8 (`fn_7100aee918`, a template parameter type) and 0x71006604a8 (`g_unk_7101647634`, a global in no unit's data span). Each needs a shared header for its type first.
- Drafts from this run: 54 rows tagged `lean-nt1k` (12 match, 2 registers or order, 24 operations, 10 control flow, 4 calls, 2 conditions).

**Reusable findings**

- `fn_71006004d4` returns a flag that is always true. Its caller in `src/game_s1/fn_71001109c4.cpp` declared it `void`; that declaration is now `bool`, and the caller still matches (32 of 32).
- In the `CAbilityEnergyWave` constructor (0x7100303d4c, held on its ceiling), three list sets written as separate named members match, where an array makes Clang build one set's addresses from another's base.
- 0x71011919a0 matched once the slot was picked with a switch over cases 0 to 2 that has no default and ends in `__builtin_unreachable()`. Its twin 0x7101191684 (draft, 98.5%) differs only there and ran out of attempts before trying it.
- `include/game/CLiquidSimulationComponent.h` declares the third parameter of 0x7100905bdc as `bool`, but the original uses a full int (no masking before the store and the call). The draft defines it with `s32`.
- `include/game/UnkAIPathSearch.h`'s `UnkAIPathSearchOut` is 0x18 bytes. The stack layout of 0x710096f05c (draft) suggests 0x14.

**Declarations.** `decl_plan --grown` and `hub_migrate` moved 15 symbols into unit headers, and the comments the migration would have dropped are put back in the headers. `decl_check` counts are unchanged: 165 symbols in more than one file, 248 extra copies, before and after.

**Kit notes.** There were no `RECOVERED`, `REQUEUED`, `GAVE UP` or `FILED GRADE DIFFERS` lines. Several workers made an edit through a shell script instead of the Edit tool. Each such edit touched only the worker's own target file, and every file was graded again at land. A check run made before the holds wrote the held functions as `O` in `data/functions/` and lowered one ceiling (0x710001a39c). Both files were restored from `origin/main` and check was run again.

**Cost.** API-equivalent: $53.10 over 57 transcripts. The stop line's figure is $2.67 per matched KB (line $5.00), workers alone $2.12 per matched KB, and the coordinator $10.94. $19.17 (36%) went to jobs where nothing matched. The median start was 7,975 tokens and the median request count 16. Opus at 401 to 1,024 bytes matched 39% of the functions it finished (33 of 84) at budget 4. Recommendation: keep budget 4, since 5 matches came on the 4th attempt.

**Map virtual tables to their classes (data/vtable_classes.csv); lifted census and pilot (#1072, 2026-12-07).**

A map from virtual tables to their classes, as tracked data with a generator, measured against `src/lifted/`, and
a pilot of moving lifted slot functions into their classes' own source.

### The evidence and how much it reaches

The game has no RTTI, but a reflected class names itself in its own table: one slot (slot 0 in nearly every
hierarchy) holds the class's dynamic-class override, a 4-to-28-byte function whose one call is that class's
getter `T::refl_GetClass`, named from the reflection. Of the 6,857 tables `tools/vtables.py` finds:

| Evidence (strongest first) | Tables | Sourced |
|---|---|---|
| (i) getter: a slot's only call is a named `T::refl_GetClass` | 2,376 | yes (reflection) |
| (ii) construct: the last table `T::refl_Construct`/`CopyConstruct`/`MoveConstruct` stores at offset 0 | 3 more (2,236 agree with (i) where both exist) | yes |
| (ii) names: the table's own slot functions carry RTTI/symbol names of one class (nn::atk) | 56 | yes |
| (ii) source: `data/vtable_addresses.csv`, `data/class_methods.csv` | 0 more (all 9 agree with (i)) | yes |
| (iii) base-order: k-th earlier store of an identified constructor = k-th reflected ancestor | 0 more | inferred |
| (iv) nothing | 4,422 | |

The getter evidence reaches 2,347 classes, nearly every reflected class with a table (2,355 named getters). The
store-order rule (iii) was validated against tables (i) identifies: the position matches the k-th ancestor in 8,609
of 8,824 cases (97.6%), but every reflected ancestor already has its own getter, so it adds nothing today. The
4,422 tables with no evidence belong to classes outside the reflection (character-class and AI helpers, delegates,
9- and 11-slot tables of unreflected types). The 50 secondary tables (offset-to-top not 0) are not attached to
their group's primary table yet.

Six tables have getter and constructor evidence that disagree (an unrelated class's constructor ends on the
table); the getter wins and the tool reports each. A container's element wrappers (`KeyElementValue<...>`) store
their element's table and are not counted as constructors.

### The tool and the table

`tools/gen_vtable_classes.py --version 2.1.0 [--write | --check | --function ADDR]` writes
`data/vtable_classes.csv` (`table,vtable,slots,class,evidence,by,sourced`: address point, the table object 0x10
before it as `g_unk_` names it, run length, class, evidence kind, the function that gives it, `yes` or `inferred`).
2,435 rows, addresses and names only. `--function` prints, for any function, the classes whose tables hold it at
which slot, the ancestor that introduces the slot and the slot's function in each ancestor: context a matching
worker does not have today. `--check` runs in the self-hosted `check` job (it needs the dump; about five seconds),
and DECOMP_PATHS gains the tool and the table. Unit tests on made-up tables and hand-encoded instructions:
`tools/tests/test_gen_vtable_classes.py`.

### Lifted and undecompiled functions the map reaches

Of the 38,697 lifted functions (2,036,188 bytes):

| Where the function sits | Functions | Bytes |
|---|---|---|
| only in tables of one identified class (own function) | 8,719 | 315,612 |
| in several identified classes' tables, one a common base (inherited) | 1,160 | 43,628 |
| in identified tables of unrelated classes (folded or shared) | 104 | 3,848 |
| only in tables with no class | 23,485 | 1,295,476 |
| in no table | 5,229 | 377,624 |

By role, in the getter-identified tables (declared = the class has a header under `include/reflected/`):

| Role | Functions | Bytes | Of them, class declared |
|---|---|---|---|
| dynamic-class override (`refl_GetDynamicClass`) | 2,363 | 65,396 | 1,840 (50,920 B) |
| deleting destructor, body only the base's destructor and `operator delete` | 1,759 | 65,348 | 1,447 (53,340 B) |
| deleting destructor that tears down members | 136 | 7,800 | 79 |
| complete destructor (mostly a 4-byte tail call to the base's) | 1,101 | 13,444 | 958 (7,764 B) |
| any other slot | 4,550 | 209,964 | 2,266 |

Undecompiled (`U`) functions in identified tables: 690 (845,020 bytes; 677 at other slots, 13 complete
destructors), 535 of them own functions of one class. Another 316 (302,268 B) sit only in tables with no class.

### Pilot

Seed 20261207, 12 picks from the 6,346 lifted own functions (209,708 B) of getter-identified classes that have a
header under `include/`. Built with `tools/trymatch.py --obj-dir build/vtcls` from scratch copies of the class's
generated reflection unit (outside the repository); destructors, which `trymatch` cannot map (a D0 never maps,
`tools/dread/asm_labels.py`), compared instruction by instruction from the object.

| # | Function | Class, slot | What the developer wrote | Slot name known? | Result |
|---|---|---|---|---|---|
| 1 | 0x71004ca934, 168 B | CCooldownXBossStrongWhipAttack, 9 | an override of a CAttack slot (99 implementations) | no: siblings carry only function-specific inferred names | not tried: `vf_` name and member types needed |
| 2 | 0x7100401aa8, 28 B | behaviortree::CCentralUnitAttackAction, 0 | `refl_GetDynamicClass() const { return refl_GetClass(); }` in the reflection unit | role name in the tree (`refl_GetDynamicClass`) | MATCH |
| 3 | 0x7100d0f484, 36 B | CCharClassIgnoreMetroidCameraOffsetsTrack, 2 | deleting destructor of `~X() = default;` | C++ | identical instructions; calls CTrack's D2 and `operator delete` |
| 4 | 0x7100492478, 16 B | CCharClassChozoWarriorGlaiveSpinAttack, 6 | returns an f32 of a tunable global | no (29 implementations, none named) | not tried: global's type and slot name needed |
| 5 | 0x7100490d10, 4 B | CCharClassChozoWarriorAttack, 1 | complete destructor of `~X() = default;` | C++ | identical (and its D0, 0x7100490d14) |
| 6 | 0x7100cbef94, 28 B | CCharClassFXSetAutoManagedEvent, 0 | dynamic-class override | role name | MATCH |
| 7 | 0x710082e238, 128 B | CPullOffGrapplePointComponent, 49 | override of a CGrapplePointComponent slot | no (9 implementations) | not tried |
| 8 | 0x71007d71b4, 44 B | CEmmyWakeUpComponent, 8 | calls CEventPropComponent's slot 8, then sets a delegate | no (CActorComponent's slot, 209 implementations) | not tried |
| 9 | 0x71007bb904, 60 B | CDroppableLifeComponent, 46 | the class's own new slot | no | not tried |
| 10 | 0x71003b83e8, 36 B | CCharClassAutclastChargeAttack, 2 | deleting destructor of `~X() = default;` | C++ | identical (D0 and D1) |
| 11 | 0x71002e4e00, 4 B | animtree::CLayerNodeDef, 3 | returns `CLayerNode::refl_GetClass()`: the node class this definition makes | no (CAnimTreeElementDef's slot, 11 implementations) | MATCH, with a `vf_0x18` placeholder on a stand-in class |
| 12 | 0x71003a958c, 20 B | behaviortree::CSequence, 7 | stores an argument, forwards through a member | no | not tried |

Six of twelve reach identical bytes in an honest form; all five with a real name (the dynamic-class override and
the destructors) do. None of the six other slots has a name from any source: the slot's introducing class has no
named implementation, and the inferred names on some siblings name the function, not the slot.

What emitting them would take: the reflected headers declare only `refl_GetDynamicClass` on roots and an
out-of-line `~T() override` on the rest, so (a) the class declares `refl_GetDynamicClass() const override`,
defined in its reflection unit beside the getter (the getter's return value is propagated within the unit, which
is why the override is a call and then the static's address); (b) the destructor is defined `= default` in the same
unit (it becomes the key function, so the unit emits the table, which nothing checks); (c) `check.py` maps a D0,
which it never does today: the map gives it (class, table, deleting slot); and (d) the base's destructor carries its
address on its declaration (the base's own table, complete-destructor slot, from the same map).

### Decision

(a) With names that exist: about 4,245 lifted functions (111 KB) of declared classes could leave `src/lifted/` as
class members a developer wrote: 1,840 dynamic-class overrides, 1,447 trivial deleting destructors and 958
complete destructors (plus 523, 312 and 143 more once their classes are declared). One generator job (gen_classes
declares the override and destructor addresses from the map, gen_reflection defines both, asm_labels maps D0 through
the map) is about one 300k-token job, against 300 to 1,200 reflection functions per job for clearing placeholder
members: more functions per token, though small ones (26 B on average) that already match.

(b) Only with `vf_<slot>` names: 4,550 lifted functions (210 KB) at other slots. Recording each as a documented
unknown would stretch that tier: it is for a member the binary gives no meaning for after a whole-binary search,
and these slots have meaning that nobody has read yet. As placeholders they stay out of the headline, so moving
them buys nothing there.

Recommendation: build the narrow generator for (a) (dynamic-class overrides and trivial destructors of declared
classes, D0 mapped through `data/vtable_classes.csv`); use the map as context for matching workers (`--function`
names the class, the introducing base and the slot's siblings; it reaches 690 undecompiled functions, 845 KB);
do not generate `vf_` declarations in bulk.

### Limits

- Getter evidence needs a reflected class; 64% of tables (holding 23,485 lifted functions) have none.
- Constructor store tracking is a register-level walk (adrp/add, GOT loads, the object kept in x0 or a copy, calls
  that pass x0 on, 4 deep); it misses some stores (hence its six disagreements) and is used only where the getter is
  absent.
- Secondary tables (multiple inheritance) are not attached to their primary.
- A getter renamed in `data/functions/` makes the table stale; the `check` job's step says so.

**Swarm controller, Redenki and door life definitions: members from the property invokers, the load and the door's readers (#1071, 2026-12-07).**

Three definition classes lose placeholders:

- **`CCharClassDoorLifeComponent` is cleared.** Its one pad (0x11c, 52 bytes) becomes twelve members. Eleven are the class's invoker-registered properties, placed by their getter and setter invokers (sourced names). The byte at 0x11c becomes `closes_automatically` (inferred) from the door life component's three readers.
- **`CCharClassSwarmControllerComponent`** gains its five invoker-registered properties (sourced), `max_dist_to_migrate_sq` (inferred) and one documented unknown, `field_0xd0`. Its pads at 0x59, 0x78, 0xd0 and 0xdc are gone. The pads at 0x2a0 (0x90 bytes) and 0x334 (0xfc bytes) stay: their members are known (below), but their types are still placeholders, so laying them out would free nothing.
- **`CCharClassRedenkiSwarmControllerComponent`** gains `angle_limit_rad` (inferred) at 0x4bc. Its pad at 0x708 (0x120 bytes) stays, for the same type reason.

The rows are in `data/class_members.csv` and `data/documented_unknowns.csv`. The three headers in `include/reflected/` are regenerated from them. Code, function status and drafts are unchanged.

**23 functions move from `reflection-open` to `reflection-declared`**: the door life definition's.

**CCharClassAIComponent and CPerceptionRuleSet: every placeholder member cleared (#1069, 2026-12-07).**

Every placeholder member of `CCharClassAIComponent` (28) and `CPerceptionRuleSet::field_0x39` is cleared:

- five members get inferred names from their readers;
- 23 members, and the rule set's byte, become documented unknowns, each with a row in `data/documented_unknowns.csv` that records the search;
- four types become real: 0xb4 is read as a float (`u32` -> `f32`), and 0x170, 0x199 and 0x19a are tested as flags (`u8` -> `bool`). No function's bytes change.

(After the independent review below: ten inferred names and 18 documented unknowns, plus the rule set's byte.)

The rows are in `data/class_members.csv` and `data/documented_unknowns.csv`; `include/reflected/CCharClassAIComponent.h` is regenerated from them, and the comment above `field_0x39` in `include/game/CPerceptionRuleSetLayout.h` is edited by hand (that header is not generated). Code, function status and drafts are unchanged.

**305 functions move from `reflection-open` to `reflection-declared`**: the 294 held only by these two classes, and 11 whose other holders were already clear.

**base::RefCounted: the counted object's true slot order, Delete at slot 2, and its name (#1070, 2026-12-07).**

The counted object behind every weak handle and game link was declared as `base::UnkRefCounted` with a placeholder virtual first and the destructor after it. That order is wrong; this pull request gives the class its true slot order, rewrites every drop of the last count to call the slot the original calls, and renames the type to `base::RefCounted` in a header of its own. It frees the 130 generated reflection functions that #1067 found held only by this type.

Two commits, so a failure can be located: the slot order and the call rewrite under the old name, then the rename.

### The vtable evidence

- **The weak handle's vtable** (0x7101a209e0) and its base's (0x7101a20a08) both have three slots.
  - Slot 0 is the complete destructor, 0x710023de78. It resets the vptr to the base vtable through the GOT and returns.
  - Slot 1 is the deleting destructor: 0x710023de60 in the handle, 0x710023de8c in the base. Each is only a tail call of `operator delete`.
  - Slot 2 is 0x710023de64 in both. It tests `this` for null and, if it is not null, tail-calls slot 1 through the vtable: a `delete this`. Clang 9 keeps the null check.
- **Every other vtable whose slot 2 is 0x710023de64.** A whole-binary search of the relocation addends finds eleven vtables in all with this slot 2. Besides the two above:
  - 0x7101a6dee0: slot 0 is the same complete destructor, 0x710023de78; slot 1 is a deleting destructor that only tail-calls `operator delete`.
  - 0x7101a9ffb8, 0x7101aa0008 and 0x7101aa0058, and 0x7101aa50e0, 0x7101aa5130, 0x7101aa5180, 0x7101aa51d0 and 0x7101aa5220: slot 0 is the shared complete destructor 0x7100b8f2d4. It releases an atomically counted member at +0xc8, then stores the base vtable from the same GOT slot. Slot 1 is a class-specific deleting destructor. I read 0x7100b8f348 in full: the same body, then `operator delete`.
  - All of these keep further slots after slot 2.
- **All of them agree on slots 0 to 2**, so one base can express them. There are no RTTI pointers in these vtables.

### The declaration, before and after

- **Before:** `virtual void vf_0x0(); virtual ~UnkRefCounted();` then `s32 ref_count`.
  - That puts the complete destructor at slot 1 and the deleting destructor at slot 2.
  - So every `delete p` in the tree called slot 2 and matched, but only by accident of the wrong order.
- **After:** `base::RefCounted` in `include/base/RefCounted.h`: `virtual ~RefCounted(); virtual void Delete();` then `s32 ref_count`.
  - `base/UnkDestructors.h` includes it, so every includer still sees it.
  - The header comment records the vtables above.

### Names

- **`base::RefCounted` is inferred.** No RTTI, reflection string or mercury-engine-data-structures entry names this class, so it has no `C` prefix and the header says so.
  - Reflection names `base::global::CWeakPtr<T>`. As #1047 found for `CountedRef`, nothing ties that template to this untyped base.
- **`Delete` is inferred too.** It is the name `game/UnkCallbackBase.h` and `src/game_s7/UnkHandleS7.h` already gave the same slot.
- **How the related types fit together:**
  - `base::CountedRef` (assign with counting) and `base::UnkRefPtrMember` (release on destruction) are the slots that hold one.
  - `WeakHandle` is the most common derived class.

### Call sites rewritten

- **In `src/` and `include/`: 84 `delete p` sites in 63 source files, plus 4 in headers** (`CountedRef::Set`, `UnkRefPtrMember`'s destructor, `CGameLink`'s destructor and `UnkSpawnHolder::CopyFrom`). Each became `p->Delete()`.
  - They were found by making the destructor private for one build, then by a whole-tree object comparison for deletes through derived views.
- **One template in `src/game/CActor/UnkRefPtrSlotReserve_b43.cpp`** serves both this class and a different class deleted through its own virtual destructor (fn_710095025c's). It now picks the call with an overload, `DeleteObject`. That class keeps `delete`, since its slot 1 really is the deleting destructor.
- **In `drafts/`: 80 sites in 50 drafts.** They were found the same way, through `drafts.py build-check`.
- **No call of slot 1 needed to stay `delete`** among this class's uses.

### Proof

- **`tools/objsame.py`, exact:** across all 1,621 hand-written sources that include `base/UnkDestructors.h`, every object is byte-identical to main after the first commit, except one, `fn_7100887074`.
  - That function is `NON_MATCHING(functional)`. Its helper wrote `delete ref` inside an `if (ref)`, and that now becomes a call without the redundant null check. It shrinks from 700 to 692 bytes; the original is 668.
  - `equiv_test.py --any-kind` re-judged it `behaves`, so its `data/equivalence.csv` row is updated.
- **`objsame.py --modulo-names` over all 7,835 hand-written sources:** after the rename, only that same function differs from main.

### Duplicates

None are folded into the new declaration. Three other declarations of the same class remain, and the new header lists them:

- `::UnkRefCounted` (`game/UnkCallbackBase.h`)
- `UnkRefObject` (`game_s2/UnkRefObject.h`, the base of `WeakHandle`)
- `unk_handle::UnkRefCounted` (`src/game_s7/UnkHandleS7.h`)

Their text differs in a way that changes code generation. Each keeps its count in a one-member union, which the original reloads after count updates; this class has a plain `s32`. They also name the destructor slots as placeholders (`vf0`/`vf8`, `vf_0x0`/`vf_0x8`). Folding them needs the count's true type decided first; this branch did not test a union count here. `struct_check` is therefore unchanged rather than smaller.

### Reflection census (`tools/refl_families.py --version 2.1.0`)

| Sub-family | Before (main 817f3d251) | After |
|---|---|---|
| `reflection-declared` | 10,796 (1,186,332 bytes) | 10,926 (1,197,236 bytes) |
| `reflection-open` | 6,237 (886,372 bytes) | 6,107 (875,468 bytes) |
| `reflection-functions` | 135 | 135 |
| `reflection-undeclared` | 5,052 | 5,052 |
| `reflection-other` | 3,996 | 3,996 |

### Files

- **First commit:** 118 files. These are 63 sources, 4 headers, 50 drafts and `data/equivalence.csv`.
- **Second commit:** 202 files. These are the new header plus every hand-written use of the old spelling in `src/`, `include/` and `drafts/`.
  - The rename touched only the qualified spelling `base::UnkRefCounted`, the files that bring it in with `using base::UnkRefCounted;`, and the three namespace-`base` headers.
  - The other three `UnkRefCounted`s keep their names.
  - No new token joins the new name to a following letter.
- **No generated directory, data file or tool spells the type.**

### Limits

- **Slot 1 of the eight classes sharing 0x7100b8f2d4** was read for one class (0x7100b8f348). The other seven were taken as deleting destructors by their position.
- **What the classes are:** I did not identify which game classes the eleven vtables belong to beyond the weak handle.
- **The count's type** (plain or union) is not settled here; see Duplicates.

**Reflection comments: three that the 2026-12-07 read found untrue or misleading (#1068, 2026-12-07).**

Three comments that the 2026-12-07 independent read of the reflection family (last row of `data/family_reads.csv`) listed as untrue or misleading:

1. `include/base/reflection/ReflectedClass.h`, opening comment: it said the game's classes are not declared to the reflection sources. Most are now. It now says generated sources have their classes declared (static members, `DREAD_REFLECTED_DECLARED_CLASS`), in the namespace form, or both, and that the namespace-form example is that form's.
2. Same file, the comment above `DREAD_REFL_GETTER_BODY_` (and the one above `DREAD_REFLECTED_DESCRIPTOR`): the descriptor constructor was called `T::refl_InitClass`. In both forms the source instantiates `CClass`'s constructor for `T::refl_Description`; `T::refl_InitClass` is only the name `data/functions/` gives it. The comments now say so.
3. `CCharClassWeaponMovement::can_be_meleed`: "the owner's melee" read as the projectile's owner. The evidence (#1064) is that the byte decides whether an attacker's melee hit lands on the projectile. The text is edited in its row of `data/class_members.csv` and `include/reflected/CCharClassWeaponMovement.h` regenerated.

No code, name, type or status changes: `check.py --update` shows no REGRESSION and no change in `data/functions`. Gates run: `gen_classes --check`, `gen_commands --check`, `documented_unknowns --check`, `policy_check`, and the tool unit tests.

**Game link: clear three of its four placeholders (CType table, grow_on_access, padding) (#1067, 2026-12-07).**

This pull request works on the placeholders that hold the `CGameLink` group of generated reflection functions in `reflection-open`. It clears three of the four placeholders. The fourth, the counted-object type `base::UnkRefCounted`, cannot be cleared here (details below), and every held function still reaches it. So **no function moves sub-family yet**, but `UnkRefCounted` is now the group's only holder.

### Which placeholders hold the group

The ranking script groups every open function by the full set of classes that hold a placeholder in its reach. On main 240b0796a it found 125 functions held only by `CGameLink.h` and what it includes. `refl_families.classify(first=False)` on those functions gives the same tokens for each one:

| Placeholder | Where | Outcome |
|---|---|---|
| `pad_0x34` | `CGameLink<T>` | removed: alignment padding |
| `field_0x0[6]` | `ErasedValueOps` | removed: the table is `base::reflection::CType` |
| `field_0x14` | `ErasedValueVector` | renamed `grow_on_access` (inferred, CRntVector's name) |
| `UnkRefCounted` (type) and its `vf_0x0` | `include/base/UnkDestructors.h`, reached through `CountedRef::ptr`, `CGameLink::~CGameLink` and `CGameLinkHandle` | **not cleared** |

After this branch, 130 functions are held only by this group: the original 125 plus 5 whose other holder was an erased-value token. Each of them reaches only `UnkRefCounted` and `UnkRefCounted::vf_0x0`.

### `CGameLink::pad_0x34`: alignment padding

`state` is a u32 at 0x30, and `handle`, a pointer, is at 0x38, so the compiler places the four bytes itself. The evidence:

- **The link's value functions.** CGameLink<CActor>'s construct, copy-construct, copy-assign and move-assign (0x7100245688 to 0x7100245814) were read in full. They store and copy only 32 bits at +0x30.
- **A whole-binary scan** (a reading aid, not committed). It took the four link vtables (CActor, CEntity, CLogicCamera, CSpawnPointComponent) from their GOT slots and found every function that stores one of them at `[base + k]` (380 functions). It also covered the link vtables' own slot functions, with x0 as the link. For each, it listed every access through the same base, with `add` chains folded, covering bytes k+0x34 to k+0x37.
  - All 23 hits are 16-byte zeroing stores (`stp xzr, xzr` or zeroed pairs) that clear a containing object before its members are built. Examples are the `refl_Construct` of SStartPointInfo, SDoorInfo, SFallBackPath and DoorStateInfo, and the array inserts at 0x7101113f5c and 0x7100a9514c.
  - I read two in full: 0x710077b454 and the loop at 0x7101114020. The other 21 have the same pattern of offsets and widths, and I did not read them one by one.
  - No load reads those bytes, and no store writes them on its own.

### `ErasedValueOps` is `base::reflection::CType`

An `ErasedValue` is a value of at most 8 bytes held in place, followed by its type. The array calls the table at +0x30 (copy), +0x38 (move) and +0x40 (destroy), each with the value's own address. These are CType's `m_copyConstruct`, `m_moveConstruct` and `m_destroy` at the same offsets (`base/reflection/CClass.h`). The evidence that the second word is a CType:

- The unit-1632 values (`src/game/UnkTU1632/UnkTU1632_Values_ovb0217.cpp`) build these values with the reflection types of u32 and CStrId.
- `fn_7100ad370c` compares a value's type with `ValueType<u32>()`.
- `fn_7100ad2d90` passes the type to `CType_AreValuesEqual`.
- `base::reflection::InlineValue` (`ReflectedAttributes.h`) already describes the same 16-byte layout with the same three functions.

`ErasedValue::ops` becomes `const base::reflection::CType* type`, and the placeholder struct is deleted. Five files use it and change with it: `ErasedValueVector.h`, `src/base/ErasedValueVector.cpp`, `fn_710023b424.cpp`, `fn_7100ad3404.cpp` and CSpawnGroupComponent's update. One draft changes too. Each change is a rename of the member and its slots only.

### `ErasedValueVector::field_0x14` becomes `grow_on_access`

The struct has `base::global::CRntVector`'s layout. This member is CRntVector's `grow_on_access` (inferred from GrowAt, `CRntVector.h`), set to true and copied exactly as CRntVector's constructors do. Nothing grows this array through it. Seven places assign it and change with the rename: four sources and two drafts, plus the header itself.

### What blocks the rest: `base::UnkRefCounted`

This is the intrusively counted object that a link's `handle` points to: a vtable, then the count at +8. Its declaration is a steering approximation, not a description:

- **What the binary has.** The weak handle's vtable (0x7101a209e0) and its base vtable (0x7101a20a08) give these slots:
  - slot 0 (0x710023de78): the complete destructor, which resets the vptr to the base vtable;
  - slot 1 (0x710023de60 and 0x710023de8c): the deleting destructor, which is only `operator delete`;
  - slot 2 (0x710023de64): a null-checked call of slot 1, which is a `delete this` (clang 9 keeps the null check).
- **What the declaration says.** It declares `virtual void vf_0x0(); virtual ~UnkRefCounted();`. That puts its destructors at slots 1 and 2, so the tree's `delete p` reaches slot 2 and the bytes match.
- **Why it cannot be cleared here.**
  - **Naming `vf_0x0` honestly** means declaring the destructor first and a delete-this slot after it, then writing `p->Delete()` wherever the tree writes `delete p` on this type. Otherwise the call moves to slot 1 and the bytes change.
  - **Renaming the type** has the same reach. `base::UnkRefCounted` is spelled in about 210 files (about 140 in `src/` and `include/`, the rest in drafts).
  - **The duplicates.** The journal (#961) records three more declarations of the same class: `::UnkRefCounted`, `UnkRefObject` and `unk_handle::UnkRefCounted`.
  - **A documented unknown does not fit.** The slot has a known meaning (the destructor), and the type name itself is not a member.
- **The way forward** is the hub migration #961 left as a follow-up: one named class with the true slot order, and every `delete p` on it replaced by the delete-this slot, verified with `tools/baseline.py`. That frees the 130 functions.

**Sampled read of reflection-declared at 10,796 functions: pass (#1066, 2026-12-07).**

One row in `data/family_reads.csv`: the sampled read of `reflection-declared` on today's tree. **Verdict: pass, 20 of 20.**

- **Family size.** `tools/refl_families.py --version 2.1.0` puts N = 10,796 functions in the family (1,186,332 bytes). The rule did not change; #1064 (`CCharClassWeaponMovement::can_be_meleed`) and #1065 (`CCharClassAttack`: 12 inferred names, 9 documented unknowns) admitted about 1,500 functions.
- **Sample.** `tools/refl_families.py --version 2.1.0 --sample reflection-declared --seed 2026120703`. The code confirms the flag runs `random.Random(seed).sample` over the family sorted by address.
- **Generator commit.** a8cb75ab8b58. It rewrote only each generated source's opening comment, which now describes the declared form truly, so the close call of the two previous reads on that comment is gone.
- **Reach.** The reader followed `tools/refl_families.py`'s reach, as the eight previous readers did: the class and its bases, members held by value, the types a declaration names, and the macros and inline code the text uses.

**CCharClassAttack: clear all 21 placeholder members (10 inferred names, 11 documented unknowns) (#1065, 2026-12-07).**

Every placeholder member of `CCharClassAttack` is now cleared. Ten members get inferred names from what their readers do. The other eleven are documented unknowns, each with a row in `data/documented_unknowns.csv` that records the search. Each is a real member, but its only reader compares it with a timer, flag or callee that has no name itself. Twenty-one rows of `data/class_members.csv` change, and the regenerated `include/reflected/CCharClassAttack.h` follows from them. Code, function status and drafts are unchanged.

(After the independent review below: twelve inferred names and nine documented unknowns.)

**1,179 functions move from `reflection-open` to `reflection-declared`.** These are the 1,151 functions that only `CCharClassAttack` held, plus 28 whose other holders were already clear.

**Name CCharClassWeaponMovement's byte at 0x64 (can_be_meleed) from its reader in the melee hit check (#1064, 2026-12-07).**

`CCharClassWeaponMovement`'s last placeholder, the byte at 0x64 (`field_0x64` since #1040), becomes `can_be_meleed`, an inferred name, from its one reader in the binary. One row of `data/class_members.csv` changes, and the regenerated `include/reflected/CCharClassWeaponMovement.h` follows. The hand-written view of the same byte in `src/game/CMeleeComponent/CMeleeComponent_Checks_ovb0041.cpp` takes the same name; that is a rename only. Code, function status and drafts are unchanged.

332 functions move from `reflection-open` to `reflection-declared`.

**check.py: the summary leaves out library rows, as progress.py does (#1063, 2026-12-07).**

**Cause.** `tools/check.py`'s summary line counted every function `src/` defines (`O 96405, m 567`), while `tools/progress.py`, the published figure, counts the status column of `data/functions/main_*.csv` and leaves out rows of status `L` (library) (`O 96,389, m 565`). `check.py --update` never rewrites an `L` row, so 16 matching and 2 minor functions that `src/` defines on `L` rows (the `nnMain` and startup code, the allocator getters, the `src/atk_id/` samples) made the two disagree.

**Change.** `check.py` gets `summary_counts(results, rows)`, which leaves out addresses whose function-list row has status `L` and returns them apart, and `library_clause()`. The summary line keeps its leading format (`N functions in src/: O a, m b, M c, W d`) with the library counts left out, and appends ` (library rows, not counted: O 16, m 2)` when there are any. Addresses with no row are counted as before. The only consumer that parses the line is `tools/verify.py` (`SUMMARY_LINE`, which captures everything after the colon and only prints it), so it keeps working. New tests in `tools/tests/test_check_summary.py` cover an O and an m on `L` rows (excluded, reported apart), ordinary O/m/M/W (counted) and an address with no row (counted).

No function's status changes; only the printed summary line differs.

Checks: tool tests 2,556 OK; `policy_check.py` 0 problems; `gen_commands.py --check` current.

**Brief P for the Duet credit: placeholder vector and matrix types (#1062, 2026-12-07).**

One more brief for the Duet credit that ends at 08:00 US Eastern on 2026-12-08: P, capped at $90 or what is left of the credit.

The job: several dozen placeholder types that are two, three, four or sixteen floats under an `Unk` name fold into the named `base::math` types (`CVector2D`, `CVector3D`, `CVector4D`, `Vector3`, `Matrix44`) where their special members say the same thing. The brief carries the lesson of #1055: two types of the same floats are not the same type when their copies differ, so CI's `check` judges every fold and a fold that changes a function is backed out and recorded with the special member that differs. No name is invented; groups no named type fits are reported for the maintainer.

Docs only: `briefs/` and its index.

**Reflection sources: the opening comment names the form the file's classes have (#1061, 2026-12-07).**

Two readers of the generated reflection sources (pull requests #1044 and #1059) found comments that were untrue. Every file under `src/reflection/` opened with a comment saying each class's functions are in a namespace of its name, and the comment above `DREAD_REFL_GETTER_BODY_` in `include/base/reflection/ReflectedClass.h` said the same. For a declared class (a header under `include/reflected/`) the functions are static members of the class, and the descriptor constructor is `CClass::CClass<T::refl_Description>`.

`tools/gen_reflection.py` now rewrites that opening comment in its final pass (`with_form_header`) to match the form the file's classes are written in, judged from the macro each class uses:

- All declared (1,685 files): "each class is declared in a header under include/reflected/ and its functions are static members of it (base/reflection/ReflectedClass.h): its getter (T::refl_GetClass) and descriptor constructor (CClass::CClass<T::refl_Description>), ..."
- Both forms (16 files): "a class written with DREAD_REFLECTED_DECLARED_CLASS or DREAD_REFLECTED_DECLARED_ROOT_CLASS is declared in a header under include/reflected/, its functions static members of it; each other class has its functions in a namespace of its name (base/reflection/ReflectedClass.h). Either way a class has its getter (T::refl_GetClass) and descriptor constructor, ..."
- Namespace form only (416 files): unchanged, "each class's functions are in a namespace of its name (base/reflection/ReflectedClass.h): ..."

The comment above `DREAD_REFL_GETTER_BODY_` now says T is either a namespace holding the reflection functions or a declared class with them as static members, and that `T::refl_Description` and the functions it names are found in T either way.

Only comments changed: 1,701 files under `src/reflection/` differ in comment lines only (checked with a diff of every changed line), the two other edits are the generator and the header comment, and a test class `FormHeader` in `tools/tests/test_gen_reflection.py` covers the three cases. `tools/refl_families.py` is unchanged (declared 9,285; open 7,748; functions 135; undeclared 5,052; other 3,996).

Check: verify PASS with `O 96405, m 567, M 342, W 1` unchanged, 0 regressions, no `data/functions` change; gen_classes, gen_commands, decl_check, struct_check, fakematch, rename and the unit tests pass.

**Record the 2026-12-07 read of reflection-declared: pass, 20 of 20 (#1059, 2026-12-07).**

Records an independent sampled read of `reflection-declared` in `data/family_reads.csv` (one row). This is the first read since #1053 changed how `tools/refl_families.py` looks up a name.

**Verdict: pass, 20 of 20.** Sample: `python tools/refl_families.py --version 2.1.0 --sample reflection-declared --seed 2026120701`, 20 of 9,285 functions. Generator commit `242fd480a393`.

**Primary reading.** I used the same reach as the last seven readers: the function's own text, the class and its whole base chain, members held by value (followed transitively), the types a declaration names, and any inline code the text names or implies (the `CClass` constructor template, `CStrId`, `CRntString`, `CFilePathStrId`). A documented unknown with its comment and row is not a placeholder. I kept this reading so that this read compares with the earlier ones.

**Alternative readings**
- **0 of 20** if comments that describe the old namespace form count against a function. Every `src/reflection/` file still opens with a comment saying each class's functions sit "in a namespace of its name" with `T::refl_InitClass`, which is untrue of declared classes. The comment above `DREAD_REFL_GETTER_BODY_` in `base/reflection/ReflectedClass.h` says the same thing, and it is in reach of every `refl_GetClass` and descriptor constructor. Earlier readers noted the file comment without counting it, and I did the same. The fix is in `gen_reflection.py`'s file comment and the macro comment: say the functions are the class's static members and the descriptor constructor is `CClass::CClass<T::refl_Description>`.
- **19 of 20** if a placeholder anywhere in the source file counts. `CCharClassMushroomPlatformComponent::refl_MoveAssign` shares its file with `CMushroomPlatformComponent`, whose header has `pad_0x240`, `pad_0x3f8` and `pad_0x470`. Its own text (`return nullptr;`) does not reach that class.
- **2 of 20** if `StringPoolStorage`'s aligned byte storage counts. 18 of the 20 reach it through `CStrId`. Earlier readers called it explained, not erased.
- **20 of 20** if a member counts only where the function's code touches it.

**The #1053 cases.** I ran the rule as it stood before #1053 (`d6388a722^1:tools/refl_families.py`, loaded in memory) on today's tree, over the same 20 functions. All 20 are in `reflection-declared` under the old rule too, so none of them is in the family only because of the new lookup. This sample therefore does not test those cases. About 121 of 9,285 functions moved, so a sample of 20 is expected to hold fewer than one.

**Renames and enums.** None of the 20 reaches `base::CountedRef`, `ErasedValueVector`, `CBaseGameLink`, `base::math::Matrix44` or `base::math::Vector3`. `base/math/CVector.h` is reached through `CSamusMovementState::CParams::offset`, and it names `Vector3` only in a comment, which is true. None of the 20 reaches the eight newly valued enums either. Other enums met in the sample are generated with every registered value: `EFXType`, `ELinkType`, `EDemolitionPhase` and `ENavMeshItemType`. Apart from the enum base changes, every shared header in reach is unchanged since the last read.

**Inferred names (judged on their headers, not reached by the sample)**
- `Vector3` and `Matrix44`: the comments say why each name is inferred and why it is kept apart from `CVector3D`. Neither claims more than three or sixteen floats. `Vector3`'s word-by-word copies cast `this` to a `may_alias` `u32` array, which is a form a strict reader would question.
- `CountedRef`: the comment describes the count-then-release behaviour the name claims, and says why `CWeakPtr` is not used.
- `ErasedValueVector`: the role is stated, but `ErasedValueOps` still has `void* field_0x0[6]` and `ErasedValueVector` has `bool field_0x14`.
- `CBaseGameLink` is reflection's name, so it is sourced, not inferred.

| # | File | Function | Verdict | Note | Only since #1053 |
|---|---|---|---|---|---|
| 1 | CCharClassAreaSoundEffectsComponent.cpp | refl_AddAttributes | pass | empty; component chain to CActorComponentDef (field_0x21 documented) | no |
| 2 | CCharClassSaveStationUsableComponent.cpp | refl_GetClass | pass | CCharClassUsableComponent's CRntString/CFilePathStrId members clean | no |
| 3 | CCharClassBumpedTrack.cpp | refl_AddAttributes | pass | two named attributes; CTrack cls/start/end | no |
| 4 | CCharClassDemolitionBlockActivatableActorLifeComponent.cpp | refl_AddAttributes | pass | empty; CDamageSourceFactor by value, EDemolitionPhase with values | no |
| 5 | CCharClassKraidMoveDownZiplineEvent.cpp | refl_Hash | pass | one line; CEvent's TEventPropsFlags | no |
| 6 | CCharClassLogicSoundEvent.cpp | CClass::CClass<refl_Description> | pass | two CStrId members | no |
| 7 | CCharClassFXCreateAndLinkEvent.cpp | refl_Hash | pass | base holds EFXType/ELinkType with values | no |
| 8 | CCharClassBumpedTrack.cpp | CClass::CClass<refl_Description> | pass | as 3 | no |
| 9 | CCharClassSetEntityStateEvent.cpp | refl_GetClass | pass | CName and bool members | no |
| 10 | querysystem_CChozoRobotSoldierIsInShootingPositionPathFilter.cpp | refl_GetClass | pass | CFilter name/bNegate | no |
| 11 | CCharClassStopPlayerTimelineEvent.cpp | refl_Equals | pass | one line | no |
| 12 | CCharClassIgnoreMovementTrack.cpp | refl_Destroy | pass | one line | no |
| 13 | CCharClassIgnoreViewDirChangeTrack.cpp | refl_AddFields | pass | empty | no |
| 14 | CCharClassAnimationNavMeshItemComponent.cpp | refl_CopyAssign | pass | ENavMeshItemType with values | no |
| 15 | CCharClassDeactivateCaterzillaEvent.cpp | refl_TypeOf | pass | through refl_GetDynamicClass | no |
| 16 | CCharClassMushroomPlatformComponent.cpp | refl_MoveAssign | pass | file also holds CMushroomPlatformComponent (pads), not reached | no |
| 17 | CCharClassStopDarknessEvent.cpp | refl_Destroy | pass | CStrId and f32 members | no |
| 18 | CSamusGrabMovementState_CParams.cpp | CClass::CClass<refl_Description> | pass | ActionInsertRequest, SamusMovementOffsetMode, CVector3D | no |
| 19 | CCharClassGhostTimeTrack.cpp | refl_AddFields | pass | empty | no |
| 20 | CCharClassBumpedTrack.cpp | refl_GetClass | pass | as 3 | no |

No function failed under the primary reading. 18 of the 20 reach documented unknowns: `IAllocator`'s five slots and `BlockPool`'s overrides; 10 of them also `CVariable::field_0xa9` and `CFunction::field_0xb1`/`vf_0x20`; 5 also `CActorComponentDef::field_0x21`. Each has its comment, and none fails a function.

Checks: `python tools/policy_check.py` passes. `python -m unittest discover -s tools/tests -t .` runs 2,547 tests, OK.

**Rename UnkVec3f to base::math::Vector3 (inferred name) (#1058, 2026-12-07).**

Before: the three-float vector with a user-provided copy was `struct UnkVec3f`, defined in `include/game/UnkXformNode.h` and named in about 470 hand-written sources, 40 headers and about 380 drafts.

After: it is `base::math::Vector3` in a header of its own, `include/base/math/Vector3.h` (body unchanged; the `a_u32` typedef it needs moves there, and `UnkXformNode.h` includes the header, so code that saw `a_u32` through it still does). Every use outside generated directories, forward declarations included, names the new type: 851 files in `src/`, `include/` and `drafts/`, plus `drafts/INDEX.csv`. Forward declarations became `namespace base::math { struct Vector3; }`, as #1056 did for `Matrix44`.

**The name is inferred.** No reflection type, RTTI name or string names it, so it has no `C` prefix, and the header comment says so. It is replaced when a source turns up.

**Why it is not `base::math::CVector3D`** (the findings of #1055's closing comment, now in the `Vector3.h` header comment; `CVector.h` gets one sentence pointing at it): `CVector3D` is trivially copied, as the compiler-generated copies of reflected structures holding one show (eight functions in `CCooldownXBossLavaDropsMovementDef`, `KeyElementValue<TBigkranXSpitLaunchPattern>`, `CSamusMagnetGloveMovementState::CParams` and `minimap::CAnimatedValue::SAnimConfig` match only with a trivially copied member). This type needs its word-by-word copy (a trivial one breaks two of three functions in `src/game/UnkXformAngles.cpp` and changes 273 files). `src/game/UnkCollisionContacts.cpp` needs both side by side.

**No code changed.** Only the type's spelling, and the type's header. Other names that start with the old one (`UnkVec3fR`, `UnkVec3f_<suffix>`, `UnkVec3fCopy_ovb0032`, `UnkVec3fOps.h`, `UnkVec3fVector`) are untouched: `git grep -c "UnkVec3f[A-Za-z0-9_]"` over `src`, `include` and `drafts` gives the same files and counts as on `origin/main`. Two tool files mention the old name in prose and changed that word only (`tools/batch/tips.md`, a docstring in `tools/decl_plan.py`).

**Checks** (local, with the game files): `verify.py --version 2.1.0 --wait 90` PASS, no REGRESSION, DUPLICATE or hand-written RELOC; main's line unchanged: `O 96405, m 567, M 342, W 1`. No `data/` row changed and no equivalence row went stale. `gen_classes.py --check`, `gen_commands.py --check`, `decl_check.py --strict --base origin/main` (none new), `struct_check.py --base origin/main` (0), `fakematch.py --unset --strict` (only the 5 marked as the original's own), `documented_unknowns.py --check`, `rename.py --check` (0 problems), `drafts.py build-check --base origin/main` (breaks 0, repairs 0, 0 new that do not build), and the unit tests (2547, OK) all pass.

**Reflection sub-families** (`refl_families.py`), unchanged by a rename:

| Sub-family | Before | After |
|---|---|---|
| declared | 9,285 | 9,285 |
| open | 7,748 | 7,748 |
| functions | 135 | 135 |
| undeclared | 5,052 | 5,052 |
| other | 3,996 | 3,996 |

**Still mentions the old name:** `data/names.csv` (edited only through `tools/rename.py`), `docs/` and `briefs/` (history). No generated directory names it.

**Regenerate clones and the eight reflected enums after the renames (#1057, 2026-12-07).**

Regeneration that cloud sessions without the game files left for a session with them (#1047, #1049, #1050, #1051, #1056).

**Clones.** `src/clones/` regenerated by `gen_clones` (through `verify.py --regen`): it now spells `base::CountedRef` and `base::math::Matrix44`. Nothing outside `docs/`, `briefs/`, `data/names.csv` and the journals names `UnkRefHandle` or `UnkMatrix44` as those types any more, so both aliases (in `include/base/CountedRef.h` and `include/base/math/Matrix44.h`) and their comments are removed. No byte change.

**The eight enums.** `ELOSMode`, `ELOSCheckLevel`, `EInFrustumMode`, `EDamageType`, `EDamageStrength`, `EForcedDamageMode`, `base::serialization::EPersistence` and `gameeditor::EEditorModeDataFlow`: their 24 hand-written declarations (six headers, ten sources) go from `: u32` to `: s32`, the descriptors' type (#1041 held them because a hand-written `u32` and a generated `s32` cannot be declared together; after the regenerate no `: u32` declaration of any of the eight remains, so all eight descriptors say `int`). Regenerated with `gen_fields, gen_classes, gen_reflection, gen_types`:

- The eight are now declared with their registered values in generated headers under `include/reflected/`; the generated forward declarations in `src/reflection/` and `src/reflection_types/` say `s32`.
- The six `data/class_member_types.csv` rows for them (all but `EPersistence` and `EEditorModeDataFlow`) are removed; the five class headers that used them now include the enum headers.
- The hand-written declarations stay as forward declarations (`enum class E : s32;`), which agree with the generated full declarations; `decl_check` and `struct_check` are unchanged.
- A first regenerate with the rows still in place failed to build 39 sources (`CCharClassAIComponent.h` still declared two enums `u32`); removing the rows and regenerating again fixed it. No function's bytes changed, so nothing was backed out.
- Nine files in `src/reflection_types/` came out with line-ending changes only and were restored.

**Checks.** `verify.py` on the final tree: PASS, `O 96405 -> 96405 (+0); O 96405, m 567, M 342, W 1`, 0 regressions, policy 0 problems. Also passing: `gen_classes.py --check`, `gen_commands.py --check`, `decl_check --strict --base origin/main` (none new), `struct_check --base origin/main` (0 names worse), `fakematch --unset --strict` (5 reads, all marked as the original's), `documented_unknowns --check`, `rename --check`, `equiv_test --prune --write` (0 of 895 rows taken out), `drafts.py build-check --base origin/main` (breaks 0, repairs 0), and the tool tests (2547, OK).

`gen_classes.py --rule`: 1839 of 2355 reflected classes pass. The count did not move here: 1839 is the figure #1042's description gives after it, and this change's enum headers add no class to it. (An earlier figure, 1800, is from #1041's description.)

**Rename UnkMatrix44 to base::math::Matrix44 (#1056, 2026-12-07).**

Before: the 4x4 matrix was `struct UnkMatrix44` with its copy helper `UnkCopyMatrix`, in `include/base/UnkMatrix44.h`, named in 308 hand-written sources, 20 headers and 361 drafts.

After: it is `base::math::Matrix44` with `base::math::CopyMatrix` beside it, in `include/base/math/Matrix44.h` (the old header is gone; the function declarations it held move with it, unchanged but for the type). Every use outside generated directories, forward declarations and `#include` lines included, names the new ones: 307 files in `src/`, 20 in `include/`, 360 drafts and `drafts/INDEX.csv`.

**The name is inferred.** No source for it turned up: `data/reflection_types.csv` and `data/reflection_fields.csv` have no matrix type (the reflected `base::math` types are `CVector2D`, `CVector3D`, `CVector4D`, `EMaxAxis` and `ETransformSpace`); nothing in `src/reflection_types/` or `include/reflected/` names one; the matrix has no virtual functions, so no RTTI name, and no string in the tree names it. So it has no `C` prefix, and the header comment says the name is inferred and lists where it looked. It replaces the inferred name when a source turns up.

**Bytes.** A rename only: the layout and `CopyMatrix`'s body are as they were. Functions declared without an asm label get new mangled names, with every declaration and its definition changed together. This session has no game files, so it compiled the 307 changed sources and `src/clones/clones_00.cpp` with the system Clang 18 and the project's flags, before and after, and compared the disassembly with names stripped: all identical (one file times out under that compiler and was not compared). The `check` job on this head is the proof.

**Generated directories.** `src/clones/clones_00.cpp` still names `UnkMatrix44` in its explicit instantiations of `base::refl_SetMatrix`. `include/base/math/Matrix44.h` keeps `using UnkMatrix44 = base::math::Matrix44;` for it alone, and `tools/gen_clones.py` now writes `base::math::Matrix44`, so regenerating `src/clones/` removes the last use and the alias can go. Nothing else under a generated directory names the matrix.

**Left alone.** `data/names.csv` mentions `UnkMatrix44` in descriptions (edited only through `tools/rename.py`); the journals mention it as history.

**Relation to brief K's vector pull request.** Brief K asked for this after the vector rename (#1055) was green. #1055 is not green and needs the maintainer's decision (see its description), so this branch starts from `origin/main` and does not depend on it; the two touch some of the same lines and the second to merge will need `origin/main` merged in. An earlier push of this work, `claude/matrix44-name`, sat on top of #1055 and is not used.

Checks on this head, run locally: `policy_check.py` (0 problems), `decl_check.py --strict --base origin/main` (pass, none new), `struct_check.py --base origin/main` (pass), `rename.py --check` (0 problems), `documented_unknowns.py --check` (pass). `fakematch.py --unset --strict` and the unit tests need the project compiler and Python packages this session does not have; CI runs them.

**refl_families.py: look a name up for what the text means by it (#1053, 2026-12-07).**

Before: `tools/refl_families.py` looked up every name a function's text reaches by bare name, so a function was charged with the placeholders of any declaration of that name anywhere in its includes. A reflected class's description naming `size` or `equals`, or a vector's move constructor reading `other.data`, pulled in another class's `refl_Description`, another specialization's labelled `equals`, or `UnkErasedVector`'s `data`.

After: a name is looked up for what the text means by it, as far as the text shows without a compiler, and a charge the text does not decide is still made but marked `(by bare name)` in `--why`.

Brief O, `briefs/O_refl_families_lookups.md`.

**Where a bare name stood for "any declaration of this name" (step 1 of the brief):**
1. The main loop of `reach()`: each identifier of a text brought every visible declaration of it (statements and types).
2. `reach()`'s `bodies(name, None, ...)`: each identifier brought every body a header defines under that name, in any class.
3. Left by name, as before: a type's base list (`base_names`), the types a declaration names, macros, and the namespace of a free function a header defines. Overloads are not told apart.

**Lookups changed (1 and 2):**
- A **qualified name** (`A::name`, `A<B>::name`) means a member of `A` or of a class `A` derives from, or a declaration in namespace `A`. For a class template, only the specialization its arguments name. Spellings are compared without namespace qualifiers. Where the arguments are not all types the headers show (a template's parameter), every specialization still charges, marked.
- A **member access** (`obj.name`, `obj->name`, `this->name`) means a member of the object's type when the same text declares the object (`T* obj`, `T&& other`). An object of unknown type falls back to every declaration, marked.
- A **bare name** means a member of the class the code is in (the function's own class for its own text, plus its bases and the classes it is nested in), else a declaration at namespace scope. If only other classes declare it, every declaration still charges, marked.
- A name the function's **own text declares** (a parameter, a local, a description's own `size` or `equals`) names nothing outside it. Bodies in headers already worked this way.
- `definitions()` now gives a class template's inline members their class. Before, `template <class T> struct X { X() {...} };` left the constructor with no owner, so reaching `X` did not bring it. This makes the rule stricter, not looser.

To support this, `scoped_declarations()` records the namespaces and classes around each declaration, including the class and arguments of an out-of-class `T A<B>::name asm(...)`. `uses()` records how a text names each identifier. `declarations()` keeps its old shape.

**Tests** (`Lookups`, 7 tests on made-up sources): each changed lookup has a case the old rule charged and the new one does not, which I checked against the old module. Each also has a case where the charge must stay: another class's labelled `Make`, `Holder::Size`'s labelled global, the namespace's own `Make`, a labelled overload, a labelled specialization. Undecided cases are checked to carry the mark.

`data/family_reads.csv` is unchanged. The rule change moves functions between sub-families, so the maintainer decides what that means for the recorded reads.

**Give hand-written enum declarations their descriptors' underlying type (#1051, 2026-12-07).**

Before: 228 hand-written declarations of 187 reflected enums said `u32` where the descriptor says `int`.

After: 204 of them, of 179 enums, in 142 files, say `s32`. The other 24, of the eight enums generated code also declares, keep `u32` until the maintainer regenerates (below). Only `: u32` changed; no use or generated file did.

**Bytes.** I compiled the 2,993 sources that are or include a changed file (generated units too) with the project compiler, at `origin/main` and here: every object is byte-identical. Nothing was backed out. CI `check` is the proof of record.

### Step 1: hand-written declarations of table enums

263 declarations of 219 enums in `include/` and `src/` outside generated directories, matched by qualified name (`namespace A { enum class E : T; }` is `A::E`); descriptor base from `gen_classes.reflected_enums()`. "×n" counts declarations; `A::{B C}` is `A::B` and `A::C`.

| Hand-written → descriptor | Enums | Decls | Names |
|---|---|---|---|
| `u32` → `s32`, changed here | 179 | 204 | CAIComponent::PathLimitSelectionMode, CAIManager::{EAIGroup EBumpMode}, CAbilityMultiLockon::SSubState, CAutoolAIComponent::EThrusterMode, CAutsniperShootAttack::{EAutsniperState ELaserState}, CBigFistAttack::EBigFistAttackState, CBigkranXMagmaRainAttack::EState, CBigkranXSpitAttack::EState, CCentralUnitCannonAIComponent::EState, CCentralUnitComponent::ECentralUnitMode, CCharClassAnalogAimTrack::EAbortAnalogAimInput, CCharClassDredhedAIComponent::ESubspecies, CCharClassDropterAIComponent::ESubspecies, CCharClassEnemyMovement::ETurn180Mode, CCharClassFlockingSwarmControllerComponent::SRotationMode, CCharClassGooplotAIComponent::ESubspecies, CCharClassHecathonAIComponent::ESubspecies, CCharClassInfesterAIComponent::ESubspecies, CCharClassNailongThornsAttack::EDepthornAttackType, CCharClassPoisonFlyAIComponent::ESubspecies, CCharClassProjectileMovement::EProjectileMeleeHitReaction, CCharClassQuetzoaAIComponent::ESubspecies, CCharClassRodomithonXAIComponent::SFirePillarConfig::EType, CCharClassRodotukAIComponent::SAbsorbConfig::EType, CCharClassSabotoruAIComponent::ESubspecies, CCharClassSetCameraNearEvent::EDir, CCharClassTakumakuAIComponent::ESubspecies, CCharClassToStateTrack::EMaintainFrameMode, CCharClassVulkranAIComponent::{EDir ESubspecies}, CCharClassYamplotXAIComponent::ESubspecies, CChozoCommanderKiGrabAttack::SState, CChozoCommanderUltimateGrabAttack::SState, CChozoWarriorAIComponent::ETransformationType, CChozoWarriorXUltimateGrabAttack::SState, CChozoZombieXPoisonClawsAttack::EState, CDoorLifeComponent::SState×4, CDoorShieldLifeComponent::{EColor EDoorsShieldType}, CElectricGeneratorComponent::EBlackOutZone, CEmmyAIComponent::ETargetPerceptionType×2, CEmmyStateOverrideLogicAction::EMode, CEscapeSequenceExplosionComponent::EExplosionType, CExplosionGfx::ETransitionOperationMode, CForbiddenEdgesLogicAction::EState, CForcedMovementAreaComponent::EForcedDirection, CGoliathAttack::EGoliathAttackState, CGrabComponent::ELinkMode, CGroundShockerAttack::EState, CInfesterShootAttack::EState, CLiquidPoolBaseComponent::ELiquidType, CMeleeComponent::EMeleeTrailFXType, CNailongAIComponent::EType, CNailongThornsAttack::EState, CNailuggerAcidBallsAttack::EState, CNavMeshItemStage::ESide×2, CPerceptionModifierLogicAction::EMode, CPrologueMode::SState, CRinkaUnitComponent::{ECentralUnitType ERinkaType}, CSabotoruTurnInDoorAttack::EState, CSamusMagnetGloveMovementState::ESurfaceType, CSamusMovement::EUpdateCollisionsPhaseOrder, CSaveGameLogicAction::EDestination, CScourgeTongueSlashAttack::EState, CShakernautDoubleGroundShockAttack::{ESide EState}, CShakernautPiercingLaserAttack::{ESide EState}, CShelmitPlasmaRayAttack::EAttackState, CSideEnemyMovement::EDir, CSluggerSpitAttack::EState, CTakumakuDashAttack::EState, CThermalDeviceComponent::EPipeGroup×3, CTimelineComponent::ENextPolicy, CTriggerComponent::EEvent, CXParasiteAIComponent::EXParasiteBehaviorType, EAIAnimationStates, EAimDirection, EAmiibo, EAnimationTag, EAutsharpSpawnPointDir, EAutsniperSpawnPointDir, EBreakableTileType, ECaterzillaSpawnPointDir, ECaterzillaSpawnPointOrder, ECoolShinesparkSituation, ECutPathMode×3, EDemolitionPhase, EDifficultyMode, EElevatorDirection, EEmmyAlertLevel, EEntryType, EEventProps, EExecutionReturnValue, EFXType×2, EFollowInPathOrientation, EFollowPathRotationMode, EForceOpticCamouflageMode, EGrabEmmySamusQTEMode, EIceMode, EInputAction, EInputAimDir, EJumpType, ELavaCarpetState, ELavaDropArm, ELavaDropArmPos, ELinkType×2, ELoadingScreen, EMarkerType, EMinimapFowType, EMinimapMode, ENavMeshItemType, ENavigablePathType×3, EPickingMode, ERotationDirection, ESamusUsingGrapplePullPointStatePullStage, EShellState, EShieldAction, EShinesparkTravellingDirection, ESlidleOutSpawnPointDir, ESpinningNailsSpeed, ESpinningNailsState, ESwifterSpawnGroupDirection×2, ESwifterSpawnGroupSpawnMode, EThermalFreezeRoomType, EThermalHeatRoomType, ETooltipCond, ETooltipType, ETrainDirection, EWalkInputMode, EWings, EXpawnAngPolicy×3, eDoorStateLogicAction, GUI::CButton::TextAlign, GUI::CGlobalMapComposition::SState, GUI::CHUD::EForceVisibilityState, GUI::CMapMenuController::SState, IPath::EType, SDropProbabilities::{SDir SType}, SLoadScenarioRequest::EMode, animtree::CAnimatedNodeDef::EAnimNodeType, base::animation::EBlendFunction, base::curves::{EInterpMode EKeysType ETimeType}, base::global::timeline::ELayer, base::input::ERumbleType, base::math::{EMaxAxis ETransformSpace}, base::reflection::{EAttributeTarget×2 ECollectionAccessMode}, base::serialization::EDeserializeCollectionElementMode×2, base::snd::{EAttenuationCurve×2 ELowPassFilter×2 EPositionalType×2 EReverbIntensity×2 ESndLogicId×2 ESndPlayerId×2 ESndType ESoundGroupIds}, behaviortree::CParallel::EPolicy, behaviortree::CScaredAction::EState, cutscene::{EDevelopmentState ETakePlayMode×2}, engine::scene::sceneItems::EItemType, engine::utils::{ELightPreset EMaterialConstantColor}, game::curves::EProcessorType, gameeditor::EPersistenceTarget, media::EMovieStatus, minimap::EIconAnimID, msapi::api::idx::{EDataType EPrimitiveType}, msapi::api::shdr::EShaderType, navmesh::ENavMeshGroup |
| `u32` → `s32`, left for the regenerate | 8 | 24 | EDamageStrength×4, EDamageType×2, EForcedDamageMode×2, EInFrustumMode×4, ELOSCheckLevel×2, ELOSMode×4, base::serialization::EPersistence×3, gameeditor::EEditorModeDataFlow×3 |
| `s32` = `s32` | 2 | 2 | CSpawnPointComponent::{EDynamicSpawnPositionMode EXCellSpawnPositionMode} |
| `u32` = `u32` | 30 | 33 | CAbilityOpticCamouflage::{ESelectionInput ESelectionMode}, CAnimationPrefix::SPrefix::Enum, CGrappleBeamGun::{ESelectionInput ESelectionMode}, EActorLayer, ELightAttachment×2, ELightType×2, ESubAreaItem, EWeaponState, EWeaponType, SLinkType::ELinkType, behaviortree::SCompareOperator::Enum, behaviortree::SStatus::Enum, darkness::EDarknessPreset, game::logic::collision::EColMat×2, msapi::api::rs::ERenderStateValue, msapi::api::tex::{EArrangement EComponents EFiltering ETiling}, msapi::api::types::blendFactor::EBlendFactor, msapi::api::types::blendOp::EBlendOp, msapi::api::types::cmpMode::ECmpMode, msapi::api::types::cullMode::ECullMode, msapi::api::types::fillMode::EFillMode, msapi::api::types::stencilOp::EStencilOp, msapi::api::types::textureAddress::ETextureAddress, msapi::api::types::textureFilter::ETextureFilter, msapi::material::ETranslucencyType |

### Steps 2 and 3: the eight reached enums, for the maintainer

`ELOSMode`, `ELOSCheckLevel`, `EInFrustumMode`, `EDamageType`, `EDamageStrength`, `EForcedDamageMode`, `base::serialization::EPersistence`, `gameeditor::EEditorModeDataFlow`. With their 24 declarations at `s32`, 61 units stop compiling (enumeration redeclared with a different underlying type): 58 generated units whose forward declarations say `u32`, and three hand-written units that include `include/reflected/CCharClassAIComponent.h`. Ready as one change:

1. `: u32` to `: s32` on all 24: `include/base/reflection/CEnumType.h`; `include/game/` `CPerceptionRuleSetLayout.h`, `DamageRequest.h`, `UnkTU2702.h`, `UnkTU36.h`, `UnkTU89.h`; `src/game/CCharClassAIComponent/fn_7100408c20.cpp`, `fn_7100415e18.cpp`; `src/game/CCutsceneComponent/fn_71007a2fb4.cpp`; `src/game/UnkTU2666/UnkTU2666_lua_ovb0161.cpp`; `src/game_aca57c/fn_7100d9c14c.cpp`; `src/game_s1/fn_710002d840.cpp`, `fn_71000ed100.cpp`; `src/game_s7/fn_71008c18b0.cpp`, `fn_71008c36a0.cpp`, `fn_7101116680.cpp`.
2. Regenerate (`gen_types.py`, `gen_classes.py`): `hand_enum_bases()` then gives `s32` and `top_level_enums` takes the eight.
3. The six `data/class_member_types.csv` rows that wait for this (all but `EPersistence` and `EEditorModeDataFlow`) are left as they are.

### Step 4: enumerator lists

- `base::reflection::EAttributeTarget` (`ReflectedAttributes.h`) agrees with the table.
- `CSpawnPointComponent::EXCellSpawnPositionMode` and `EDynamicSpawnPositionMode` are empty unscoped enums. Both table lists have an `Invalid`, so filling both would declare `CSpawnPointComponent::Invalid` twice. Left empty; `enum class` would allow it.

### Step 5: bare numbers

None: in the touched files these enums appear only in type-object registrations and `Attributes::target`.

### Also found

- `hand_enum_bases()` reads `EAttributeTarget` as a global enum: `HAND_ENUM` sees only a `namespace X {` on the same line. No table enum has that name, so nothing generated depended on it.
- `drafts/game/UnkTU1376/fn_71008d1e1c.cpp` and `fn_71008d5200.cpp` still declare `CDoorLifeComponent::SState : u32`; both still build. Left alone (outside `include/` and `src/`).

**Name the game link base CBaseGameLink and try plain members for its two union forms (#1050, 2026-12-07).**

Before: the base of every `CGameLink<T>` was the placeholder `UnkGameLinkBase`, and the two members a link's code goes through, the counted reference's pointer and the erased value's function table, were each wrapped in a one-member union (a steering form).

After: the base is `CBaseGameLink`, and (pending CI's `check`) both members are plain. Brief N, third of three pull requests. **Merge after #1047 and #1049**: this branch has both merged in, so until they land their diffs show here too; its own changes are the last two commits.

**Why `CBaseGameLink` (from reflection).** Reflection registers a class named `"CBaseGameLink"` (`fn_7100da54b0`, in `src/base/reflection/fn_7100adcf10.cpp`), and every `CGameLink<T>` registration passes that class's type as its parent: `CGameLink<CActor>` (`src/game_s7/fn_710024cc40.cpp`), `CGameLink<CEntity>` (`fn_7100d8a790.cpp`), `CGameLink<CLogicCamera>` and `CGameLink<CSpawnPointComponent>` (`fn_7101132ba0.cpp`). The header comment names the source. The members (`callbacks`, `state`, `handle`) keep their names, which the comment now marks as inferred from what the lookup and the destructors do with them.

**The two steering forms.** `CGameLink.h` itself holds no union; the two forms that hold link code out of the count are in the types it is built from: the anonymous union around `CountedRef::ptr` (the link's `handle`) and the one around `ErasedValue::ops` (each value in the link's `callbacks`). Both were added with their types, and their comments gave the reason: the original reloads the pointer after the count increment, and reloads the array's fields after storing the table pointer. Commit `160cb9e3` makes both plain members, and the notes about them leave the header comments. CI's `check` on that head diffed all 10,264 objects with no `REGRESSION`, `DUPLICATE` or build failure, and `data/functions/` came out unchanged, so the bytes stay and both forms go. No new steering form is added.

**Files touched by this PR's own commits (3).** `include/game/CGameLink.h` (the base's name and the comment), `include/base/CountedRef.h` and `include/base/ErasedValueVector.h` (the two unions and their notes). Nothing generated names `UnkGameLinkBase`; `src/reflection/class_descriptors_00.cpp` and `src/reflection_types/pointer_types_03.cpp` already spell `CBaseGameLink` and include neither header, so there is nothing to regenerate.

**Name the type-erased value array: UnkErasedVector becomes ErasedValueVector (#1049, 2026-12-07).**

Before: the engine array of type-erased values and its parts were placeholders: `UnkErasedVector`, its owning form `UnkOwnedErasedVector`, the 16-byte value `UnkErasedValue_0x10` and its function table `UnkErasedOps`, used in 113 hand-written files.

After: they are `ErasedValueVector`, `OwnedErasedValueVector`, `ErasedValue` and `ErasedValueOps`, declared in `include/base/ErasedValueVector.h` (was `UnkErasedVector.h`); the clear's source moves to `src/base/ErasedValueVector.cpp`. Brief N, second of three pull requests. **Merge after #1047**: this branch has #1047 merged in, because the two renames touch neighbouring include lines in about 60 files; until #1047 lands its diff shows here too.

**Why these names (inferred).** Each value is a storage word and a pointer to its type's function table, whose copy, move and destroy entries the array calls. The values are reflected values of any type: `ParseValueFromBracketedNumberOrStrId` (`fn_7100ad32d0`, `src/game/UnkTU1632/UnkTU1632_Values_ovb0217.cpp`) returns a `u32` or a `CStrId` as one, each typed by its reflection type, and the caller appends it to the array. A game link's callback array is the owning form. No RTTI, reflection string or mercury-engine-data-structures entry names any of the four types, so the names are inferred and the header says so. `ErasedValueVector` is the phrase the tree already uses (`ConstructErasedValueVectorFromArray`, `fn_7100ad3404`, in `data/names.csv`).

**Why not `CRntVector<ErasedValue>`.** The layout is `base::global::CRntVector`'s, but the template has default member initialisers, so its default constructor would run wherever this array is a member and change the code of the constructors that build it field by field (`fn_71007abba4`). It stays a plain struct with the same layout.

**Members.** `storage`, `ops`, `copy`, `move`, `destroy`, `data`, `count`, `capacity`, `step`, `flags` and `allocator` were already named. `field_0x14` keeps its name: it sits where `CRntVector` keeps `grow_on_access`, but nothing reads it for this array, so the tree gives no role for it here; a comment says so. `ErasedValueOps::field_0x0[6]` (slots nobody calls through this type) keeps its name.

**Files touched (115).** The header and the source file (moved), and 113 hand-written sources and headers under `src/`, `include/` and `drafts/` (the type names and the include path only). Nothing generated or in `tools/` spells these names, so there is nothing to regenerate.

**No code changed.** The diff is the type names, the include path, the header comment and one member comment. The steering form (the union around `ops`) is unchanged here; whether a plain member keeps the bytes is tried separately in the game-link pull request.

**Left alone.** `data/names.csv` rows `0x7100ad3118` and `0x7100ad3404` mention the old names in their reasons; that file changes only through `tools/rename.py`.

**Name the counted reference slot: base::UnkRefHandle becomes base::CountedRef (#1047, 2026-12-07).**

Before: the slot that holds a counted pointer (the handle inside every `CGameLink`, every weak-handle slot an object reports, and the clone templates' handle assignment) was called `base::UnkRefHandle`, a placeholder in about 240 hand-written files.

After: it is `base::CountedRef`, declared in `include/base/CountedRef.h` (the header moves with the type). Brief N, first of three pull requests.

**Why this name (inferred).** The type is one pointer to a `base::UnkRefCounted` (count at +8, deleted through its vtable) and a `Set` that takes a count on the new object before it drops the old one, deleting it at zero. The tree already calls this a counted reference (`game_s2/WeakHandle.h`, `fn_710023b580`'s comment). No RTTI, reflection string or mercury-engine-data-structures entry names the type, so the name is inferred and the header says so. Reflection does name `base::global::CWeakPtr<T>` (`data/inline_statics.csv`, `data/functions/main_02.csv`), but nothing in the tree ties that typed template to this untyped slot, which also serves as an object's own handle slot (`UnkRefSource::vf_0x28`), so it is not claimed here.

**Members.** `ptr` and `Set` keep their names; both are read and written throughout.

**Files touched (240).** `include/base/CountedRef.h` (was `UnkRefHandle.h`), 236 hand-written sources and headers under `src/`, `include/` and `drafts/` (the type name and the include path only), and `tools/gen_clones.py`: the three explicit-instantiation strings that spell the type, with no other change. No test spells it.

**For the maintainer to regenerate.** `src/clones/clones_00.cpp` to `clones_06.cpp` still spell `base::UnkRefHandle` in 39 explicit instantiations. Until `gen_clones.py` is rerun, `using UnkRefHandle = CountedRef;` in `base/CountedRef.h` keeps them compiling; delete the alias after regenerating. Nothing in `src/reflection/` or `include/reflected/` names the type.

**No code changed.** The diff is the type name, the include path, the header comment and the alias. The steering form (the union around `ptr`) is unchanged here; whether a plain member keeps the bytes is tried separately in the game-link pull request.

**Left alone.** `src/game_hi/fn_71011b69d8.cpp`'s local `UnkRefHandle_71011b69d8` is a different, file-local type. `game_s2/WeakHandle.h`'s `UnkRefPtr` (over `UnkRefObject`, released through slot 0x10) looks like the same counted reference seen through another base; merging the two is a separate change.

**Type names in more than one file: SDK allocator, and the list of layout disagreements (#1054, 2026-12-07).**

Before: `nn::mem::StandardAllocator` was defined in two files, `src/engine/SystemStartup.cpp` and `src/game/malloc/malloc_init_ovb0042.cpp`, each declaring only the members it calls.

After: `malloc_init_ovb0042.cpp` includes `<nn/mem.h>` (the SDK's, or the port runtime's on the PC), whose class has the constructor it calls, and drops its local copy. `SystemStartup.cpp` keeps its copy on purpose: its comment says it declares SDK calls in the form the imports carry, and the SDK header's `Initialize` takes `size_t` where it has `u64`.

How: step 2 of the type-conflicts pass. One include is added and one local class removed, and the constructor's mangled name is the same either way. Most of this PR is the step 3 list below.

### Why no renames

Renaming the generic placeholders that looked unrelated (`UnkSelf`, `UnkOwner`, `UnkNode`, `UnkEffect`, `UnkGraphicsSystem`) broke a compile or `decl_check` every time. Each file's copy is passed to a function a header declares with the shared name, for example `fn_7100ac3880(UnkSelf*)`, `CBaseObject_ApplyDefaultValues(UnkNode*)`, or the `Restart<Timing, Shift>` template shared by both `UnkEffect` copies. So these are one type seen differently in each file. I backed the renames out and listed them below.

**Type names, batch 3: 28 same-text definitions moved with what they need (#1052, 2026-12-07).**

Brief M, step 1, batch 3: the same-text type names whose definitions could not move on their own, because the sources gave them something only those sources declared. Independent of #1046 and #1048 (no file in common).

Before: 28 type names were defined, word for word, in two or three files each.

After: each is defined once. Two had a header already (`game/UnkHandleTarget.h`, `game/UnkLuaStrData.h`); the rest are in 16 new headers:

| Header | Types |
|---|---|
| `base/UnkFileHashMap.h` | `UnkFileHashNode`, `UnkFileHashMap` |
| `base/UnkPathIdPairMap_b45a1.h` | `UnkIdPathValue_b45a1`, `UnkPathIdPairMap_b45a1` |
| `game/UnkAnimState_l1757f4.h` | `UnkAnimState_l1757f4`, the `base::UnkPoolListTraits<UnkAnimPoolTag_l1757f4>` specialisation |
| `game/UnkCapsuleContact.h` | `UnkCapsuleCircle`, `UnkCapsuleBox`, `UnkCapsuleContact` |
| `game/UnkDoorStateMachine_l8d0250.h` | `UnkDoorState_l8d0250`, `UnkDoorStateMachine_l8d0250` |
| `game/UnkEmmySearchCallback_b0068.h` | `UnkEmmySearchCallback_b0068` |
| `game/UnkFanBombList_ovb0122.h` | `UnkFanBombEntry_ovb0122`, `UnkFanBombList_ovb0122` |
| `game/UnkGuiLayerSlot.h` | `UnkGuiLayerSlot` |
| `game/UnkLuaDoorTarget.h` | `UnkLuaDoorObj`, `UnkLuaDoorTarget` |
| `game/UnkMapNameId.h` | `UnkMapNameId` |
| `game/UnkMaterialValuesVector.h` | `UnkMaterialValues`, `UnkMaterialValuesVector` |
| `game/UnkOffset_d5925c.h` | `UnkOffset_d5925c` |
| `game/UnkRumbleComponent_l9da364.h` | `UnkRumbleComponent_l9da364` |
| `game/UnkScenarioIdList_ovb0097.h` | `UnkScenarioIdList_ovb0097` |
| `game/UnkShootActivator_ovb0126.h` | `UnkShootActivatorVtable_ovb0126`, `UnkShootActivator_ovb0126` |
| `game/UnkStrIdPairVariant.h` | `template UnkStrIdPairVariant` |

- **What moved with them.** The sources' `using base::global::CStrId;` (and the like for `StringPoolEntry`, `CVector2D`, `CVector3D`, `ReflectedObject`, `CRntVector`) become qualified names in the headers; `UnkStrIdPairVariant` takes a member alias for `base::UnkStrIdMember` so its destructor calls read as before. Forward declarations go into the headers (`UnkAnimPoolTag_l1757f4`, `UnkEmmySearchingAction_b0068`, `UnkRumbleOwner_l9da364`, `UnkShootActivator_ovb0126`), and so do the `UnkDoorStatePtr_l8d0250` typedef, the `UnkRumbleEntries_ovb0083` alias and `unk_7101a1e4d8` (the material block's vtable), each removed from both sources that declared it. `UnkFileHashNode`'s key is spelled `base::UnkStrIdMemberOf<g_file_path_pool>`, which is what the sources' local `FileKey` alias names.
- **Check.** Every new header compiles on its own, and every edited source compiles, with a host Clang (`-fsyntax-only`, the project's include paths). No project compiler here, so the byte proof is CI's `check` job.
- **Backed out:** nothing.

**Same-text names left, and why** (after #1046, #1048 and this PR, 20 names):

- `UnkIterValue` (`game/UnkCallbackSetVector.h` and 5 sources): the text is the same, but its `UnkCallbackSetElem` is a different type in the header and in the five sources.
- `UnkPointList`: one file's `UnkVec3` is a local struct, the other's an alias of `CVector3D`.
- `UnkRefPtrArray`: the source's includes already define a different `UnkRefPtr` (`game_s2/WeakHandle.h`).
- `UnkLuaScratchStack`: its `UnkLuaScratch` differs between files.
- `UnkKeyedThreeArrays`, `UnkIdRecord18`, `UnkIdRecord28`, `UnkIdRecordTable`: they use a file-local alias `UnkReleasedStrId` that clashes with the struct of that name in `base/UnkReleasedStrId.h`.
- `UnkMovedPair`, `UnkEntryVector`: they use local `UnkEntry` and `UnkMovedEntry` types that differ between the files and from `game/UnkEntry.h`.
- `UnkRecordB0_b44a1`: its move constructor calls `fn_7100097d18`, declared in five hand-written sources; a header declaration needs all of them moved.
- `UnkButtonId_ovb0108`, `UnkLeaveParams_l9968ec`, `UnkGrabAttack_b59`, `UnkStrIdOut_b0266`: they need a header that lives under `src/` (`game_s7/UnkGuiS7.h`, `game/UnkSmRequest_A5_b73.h`, `game/CSensorDoorComponent/UnkDoorStateMachine_b58.h`, `game_5821e4/CAttackDtor.h`).
- `UnkCallbackIdList`: in an anonymous namespace in one file (a header would change its linkage).
- `template UnkValueHolder`: shares its name with the struct in `game/UnkValueHolder.h`.
- Three `base::UnkIdValueTraits<UnkIdValueVecTag_b43a3<...>>` specialisations: not attempted.

| `tools/struct_check.py` | origin/main | this PR |
|---|---|---|
| names in more than one file | 234 | 206 |
| definitions beyond the first | 397 | 368 |
| same text everywhere | 117 | 89 |
| different texts | 117 | 117 |

With #1046 and #1048 as well: 137 names in more than one file, 20 with the same text.

Disagreement list (step 3): none in this batch; every type moved here has one text.

**Type names, batch 2: 34 more same-text definitions moved to one header each (#1048, 2026-12-07).**

Brief M, step 1, batch 2 of 2 of the mechanical moves: type names that several hand-written sources define with the same text everywhere now have one definition, in a header, and each of those sources includes it. Independent of #1046 (no file in common).

Before: 34 type names were defined, word for word, in two to four files each.

After: each is defined once, in 22 new headers named for the type (types used together share one header):

| New header | Types |
|---|---|
| `game/UnkFootstepMovement.h` | `UnkFootstepMovement` |
| `game/UnkGfx258_b0247.h` | `UnkRenderItem_b0247`, `UnkRenderCmd_b0247`, `UnkDrawState_b0247`, `UnkDrawState2_b0247`, `UnkRenderEntry_b0247`, `UnkGfx258_b0247` |
| `game/UnkIdHashData_b0209.h` | `UnkIdHashData_b0209` |
| `game/UnkInventory_7101147868.h` | `UnkKeyData`, `UnkAmountNode`, `UnkInventory_7101147868` |
| `game/UnkListOwner_b0236.h` | `UnkEntryList_b0236`, `UnkListOwner_b0236` |
| `game/UnkNavMeshPoint_b0252.h` | `UnkNavMeshPoint_b0252` |
| `game/UnkPathPointVec.h` | `UnkPathPointE`, `UnkPathPointVec` |
| `game/UnkPolygon108.h` | `UnkPolyPoint108`, `UnkPolygon108` |
| `game/UnkPowerUpLifeType_b52.h` | `UnkPowerUpLifeType_b52` |
| `game/UnkReadyObject_l6fe894.h` | `UnkReadyObject_l6fe894` |
| `game/UnkRecordList_b218.h` | `UnkRecordList_b218` |
| `game/UnkReturnAreaOwner_ovb0123.h` | `UnkReturnAreaKey_ovb0123`, `UnkReturnAreaModel_ovb0123`, `UnkReturnAreaRender_ovb0123`, `UnkReturnAreaOwner_ovb0123` |
| `game/UnkShakernautCtrl_b53.h` | `UnkShakernautCtrl_b53` |
| `game/UnkSlotTable_b0238.h` | `UnkSlot_b0238`, `UnkSlotTable_b0238` |
| `game/UnkStruct_71008651c8_Entry.h` | `UnkStruct_71008651c8_Entry` |
| `game/UnkTU2200Elem_lc91f48.h` | `UnkTU2200Elem_lc91f48` |
| `game/UnkTrailColor_ovb0137.h` | `UnkTrailColor_ovb0137` |
| `game/UnkVoiceStat.h` | `UnkVoiceStat` |
| `game/UnkXParasiteMode_A3_b75.h` | `UnkXParasiteMode_A3_b75` |
| `game/UnkZiplineLink_b49.h` | `UnkZiplineLink_b49` |

- **How.** As in #1046: each definition (with the comment directly above it) is cut from every source, the first source's text goes into the header with the includes it cannot compile without, and the include is added in alphabetical place. Bodies are unchanged; comments that only pointed at another source were dropped.
- **Check.** Every new header compiles on its own, and every edited source compiles, with a host Clang (`-fsyntax-only`, the project's include paths). No project compiler here, so the byte proof is CI's `check` job. Moving a type's text into a header changes no code.
- **Packing.** `UnkEntryList_b0236`, `UnkListOwner_b0236` and `UnkRecordList_b218` were defined inside `#pragma pack(push, 4)` in their sources; the first CI run showed seven functions of those units (`InitReflValueListWithRoot`, `fn_71000ee9fc`, `fn_71000eef84`, `fn_7100e1cc70`, `fn_7100e1cfec`, `fn_7100e1d414`, `fn_7100e1d790`) losing their match once the layouts lost it. Their headers now keep the same packing. Reusable: `struct_check` compares text with preprocessor lines blanked, so a move must carry any `#pragma pack` around the definition.
- **Backed out:** nothing.

| `tools/struct_check.py` | origin/main | this PR |
|---|---|---|
| names in more than one file | 234 | 200 |
| definitions beyond the first | 397 | 360 |
| same text everywhere | 117 | 83 |
| different texts | 117 | 117 |

With #1046 as well: 166 names in more than one file, 48 with the same text.

Disagreement list (step 3): none in this batch; every type moved here has one text.

**Type names, batch 1: 35 same-text definitions moved to one header each (#1046, 2026-12-07).**

Brief M, step 1, batch 1 of 2: type names that several hand-written sources define with the same text everywhere now have one definition, in a header, and each of those sources includes it.

Before: 35 type names were defined, word for word, in two to four files each.

After: each is defined once. 14 already had a header that defined them (`base/AudioOut.h`, `game/UnkAIReach.h`, `game/UnkArrayPairRecord_le53cac.h`, `game/UnkBlob_u71.h`, `game/UnkEffectParams_b0117.h`, `game/UnkGameManagerNamedDef.h`, `game/UnkKraidCreatureVec.h`, `game/UnkMat4f.h`, `game/UnkMatrix44_7100078c9c.h`, `game/UnkMtx44_b46a2.h`, `game/UnkMusicMode.h`, `game/UnkProfileSaveArg.h`, `game/UnkSlomoFlags.h`, `game/UnkVec3Result.h`); the sources' copies are dropped and the header included. The other 21 go into 10 new headers named for the type, types used together in one header:

| New header | Types |
|---|---|
| `engine/UnkCapsule2D.h` | `UnkCapsule2D` |
| `engine/UnkGfxStageProgram.h` | `UnkGfxUniformBlock`, `UnkGfxUniform`, `UnkGfxStageProgram` |
| `game/CChozoCommanderZeroLaserGroundedAttackLayout.h` | `CChozoCommanderZeroLaserGroundedAttack` (the unit header stays declarations only, as `CChozoCommanderGroundAttackLayout.h` does) |
| `game/UnkAnimUpdate.h` | `UnkAnimChannel`, `UnkAnimUpdate` |
| `game/UnkAtkLink_o0319.h` | `UnkAtkLink_o0319` |
| `game/UnkBatalloonGroupHandle_l3dd8b0.h` | `UnkBatalloonMember_l3dd8b0`, `UnkBatalloonGroup_l3dd8b0`, `UnkBatalloonGroupSource_l3dd8b0`, `UnkBatalloonGroupHandle_l3dd8b0` |
| `game/UnkBossCameraCtrl.h` | `UnkBossCameraCtrl` |
| `game/UnkEmmyAttackComponent_A3_b64.h` | `UnkTileHitLink1_A3_b64`, `UnkTileHitLink0_A3_b64`, `UnkTileHit_A3_b64`, `UnkTileHitOwner_A3_b64`, `UnkEmmyAttackComponent_A3_b64` |
| `game/UnkEnergyWaveAttack_ovb0102.h` | `UnkVec3_ovb0102`, `UnkEnergyWaveAttack_ovb0102` |
| `game/UnkEntry_l61d2c8.h` | `UnkEntry_l61d2c8` |

- **How.** A script cut each definition (with the comment directly above it) out of every source, put the first source's text in the header with the includes it needs (the first source's own includes, reduced to the ones the header cannot compile without), and added the include in alphabetical place. Bodies are unchanged; comments that only pointed at another source ("As src/... defines them") were dropped.
- **Check.** Every new header compiles on its own, and every edited source compiles, with a host Clang (`-fsyntax-only`, the project's include paths). No project compiler here, so the byte proof is CI's `check` job. Moving a type's text into a header changes no code.
- **Backed out:** nothing.
- **Left for batch 2 and later:** 34 more names that compile the same way (next PR); the rest need a file-local type, forward declaration or global moved with them, or depend on one another across files, and are worked by hand. `UnkCallbackIdList` is in an anonymous namespace in one file (moving it would change linkage) and the template `UnkValueHolder` shares its name with the struct in `game/UnkValueHolder.h`, so both stay for now.

| `tools/struct_check.py` | origin/main | this PR |
|---|---|---|
| names in more than one file | 234 | 199 |
| definitions beyond the first | 397 | 358 |
| same text everywhere | 117 | 82 |
| different texts | 117 | 117 |

Disagreement list (step 3): none in this batch; every type moved here has one text.

**Record the fifth 2026-12-06 read of reflection-declared: pass, 20 of 20 (#1044, 2026-12-06).**

Records one independent sampled read of the `reflection-declared` sub-family in `data/family_reads.csv` (seed 2026120605, generator commit 2dec55205c06). Nothing else changes.

**Verdict: pass, 20 of 20** under the primary reading (`tools/refl_families.py`'s reach: the function's own text, the class and its whole base chain, members held by value transitively, the types a declaration names, inline code the text names or implies). Population: 9,152 functions.

The previous read (seed 2026120604) failed on two shared pieces. Both are fixed:
- The opaque reflected enums: `EFXType` and `ELinkType` are now generated with every registered value (`include/reflected/EFXType.h`, `ELinkType.h`), and nested enums get their values in the host class (`IPath::EType`, reached by `IPath::refl_Equals`).
- `behaviortree::CBehavior`'s member at 0x28 is now `kind`, of type `behaviortree::BehaviorKind` (`include/game/behaviortree/BehaviorKind.h`). Its enumerators are the five base classes whose constructors store them. The comment states that evidence, that no reader is known, and why the values are not `SStatus::Enum`'s.

### The sample

| File | Function | Verdict | Note |
|---|---|---|---|
| CCharClassFXCrazyTrack.cpp | refl_AddAttributes | pass | two named attributes; CTrack's cls/start/end |
| CCharClassHangableGrappleSurfaceComponent.cpp | refl_CopyAssign | pass | chain to CActorComponentDef clean; field_0x21 documented |
| ICharClassFXSetAutoManagedEvent.cpp | refl_GetClass | pass | CEvent's TEventPropsFlags; CStrId member |
| CCharClassIgnoreHangTrack.cpp | refl_Equals | pass | memberless track |
| CCharClassCooldownXBossWeakPointLifeComponent.cpp | CClass::CClass<…::refl_Description> | pass | CDamageSourceFactor by value, all f32 |
| CCharClassEmmyVisionConeOnTrack.cpp | refl_Equals | pass | memberless track |
| CShowPopUpCompositionLogicAction.cpp | refl_Destroy | pass | CRntVector<CStrId> member; CTriggerLogicAction's entity |
| CCharClassCrazyTrack.cpp | refl_GetClass | pass | memberless track |
| CCharClassMagnetHuskSetBreakableEvent.cpp | refl_AddAttributes | pass | CName member; its PrecomputedHash tag commented as ours |
| CCharClassIgnoreMorphballTrack.cpp | refl_AddFields | pass | empty |
| behaviortree_CTimeBetweenImpactsGreaterThan.cpp | refl_AddAttributes | pass | empty; CBaseCondition's SStatus::Enum members, CBehavior::kind |
| CCharClassScourgeExtendTongueTrack.cpp | refl_GetClass | pass | memberless track |
| behaviortree_CIdleAction.cpp | refl_GetClass | pass | bool member; CBehavior::kind |
| CCharClassAlternativeActionPlayEvent.cpp | refl_AddFields | pass | three fields by offsetof, named defaults |
| IPath.cpp | refl_Equals | pass | root; nested EType with values |
| behaviortree_CFollowRouteAction.cpp | CClass::CClass<…::refl_Description> | pass | through CBaseAction |
| behaviortree_CDaivoEnoughAttackSpaceCondition.cpp | refl_CopyAssign | pass | through CBaseCondition |
| behaviortree_CEmmyStateAction.cpp | refl_AddAttributes | pass | empty; abstract |
| CCharClassAllowSlowDownDutingGrabTrack.cpp | refl_Hash | pass | memberless track |
| behaviortree_CKreepStoreHomePosAction.cpp | refl_GetClass | pass | through CBaseAction |

15 of the 20 reach documented unknowns: IAllocator's five slots and BlockPool's overrides; 9 of them also reach `CVariable::field_0xa9` and `CFunction::field_0xb1`/`vf_0x20`; 2 reach `CActorComponentDef::field_0x21`. Each has its comment, and none fails a function.

### Readings another reader could take

- **Primary (20 of 20):** what the rule's reach takes in, judged by CLAUDE.md's test.
- **14 of 20** if a member that only constructors write and nothing reads must be a documented unknown. On that reading `CBehavior::kind`, reached by the 6 behaviour-tree functions, fails, since `CActorComponentDef::field_0x21` (a constant `true`, also never read) is treated that way. I judged distinct constants per class a meaning that supports the name and the enumerators. A fix on that reading would make `kind` a documented unknown in `data/class_members.csv` and `data/documented_unknowns.csv` (and drop `BehaviorKind.h`) until a reader turns up.
- **0 of 20** if a generated source's own header comment counts against its functions. Every `src/reflection/` file opens with a comment saying each class's functions sit in a namespace of its name, with a getter and `T::refl_InitClass`. For the declared form this is untrue: the functions are the class's static members, and the descriptor constructor is `CClass::CClass<T::refl_Description>`. The comment is outside each function's own text, so I did not count it. Fix: `tools/gen_reflection.py` should write a header comment for the declared form.
- **20 of 20** if a member counts only where the function's code touches it.

### Noted, not counted

- `behaviortree::SStatus` is written as a namespace holding `enum class Enum`.
- `StringPoolStorage`'s aligned storage.
- The generated headers' line about `pad_` arrays, present even where a class has none.
- Comments that name address-form functions or `Unk` paths in `ComponentFunction.h`, `ComponentMessage.h`, `CRntFile.h` and `StrIdVector.h` (comments only).
- In the sampled files, outside the sampled functions: an `asm` label and a bare-offset `AddReflectedField` in `CShowPopUpCompositionLogicAction::refl_AddFields`, and `unk_statics` padding in the `CKreepStoreHomePosAction` source. These are other functions of those files, in other sub-families.

**Briefs K to O for the Duet credit ending 2026-12-08 (#1043, 2026-12-06).**

Five briefs for the Duet credit that ends at 08:00 US Eastern on 2026-12-08, $340 of the $360 available. Each is a job the CI `check` can prove without the game files.

| Brief | Cap | Job |
|---|---|---|
| K | $110 | `UnkVec3f` becomes `base::math::CVector3D`; `UnkMatrix44` and `UnkCopyMatrix` get a sourced or inferred name |
| L | $50 | hand-written enum declarations take the base and values their descriptors state (after #1041) |
| M | $90 | second pass on type names defined in more than one file (234 today, 117 with different texts) |
| N | $60 | `UnkRefHandle`, `UnkErasedVector`, `UnkGameLinkBase` and the two steering forms in `CGameLink.h` |
| O | $30 | `tools/refl_families.py` stops charging a function for a same-named declaration it does not use |

K, M and N edit hand-written headers and sources, so each brief tells its session to merge `origin/main` before every pull request and to leave the other briefs' type names alone; their pull requests are merged one at a time. No session merges anything or runs a reflection generator: each lists what the maintainer regenerates.

Docs only: `briefs/` and its index.

**Take a declared field class's getter from the class; declare classes held by value (#1042, 2026-12-06).**

This PR stacks on #1041, which is merged. It declares the classes that are held by value in other classes.

**Field class getters come from the declared class.** For a field whose type is a reflected class T (`DREAD_REFLECTED_CLASS_FIELD(T, ...)`), `tools/gen_reflection.py` used to declare T's getter as `namespace T { const base::reflection::CClass* refl_GetClass(); }`. That line clashes with `reflected/T.h` in any unit that also sees the class. The final pass now handles this in `with_declared_field_classes`: once `tools/gen_classes.py` declares T, the pass drops the line and includes T's header.

**The clash model reads field classes the same way.** `tools/gen_classes.py` treats a unit's field classes as follows:

- `Unit.fields` is read from `DREAD_REFLECTED_CLASS_FIELD` lines.
- A field class that is not declared opens its namespace.
- A declared field class is included, along with its bases and hosts.

**Data.**

- `data/class_member_types.csv` gets back its rows for:
  - `CDamageSourceFactor` (0x70)
  - `CEmmyConfiguration` (0x200)
  - `CEnemyMovementWalkingAnims` (0x40)

  They are declared in `reflected/<T>.h`, with sizes from `data/reflection_types.csv`.
- The seven `CCharClassEmmy{Cave,Forest,Lab,Magma,Proto,Sanc,Shipyard}AIComponent` rows leave `data/class_scope.csv`.

**Result.** 39 more classes are declared: `gen_classes.py --rule` goes from 1800 to 1839 of 2355. These include:

- the seven E.M.M.I. AI components and their nested `CTunableEmmy*AIComponent` classes;
- the life components that hold a `CDamageSourceFactor`;
- the swarm controllers;
- the shoot activators.

**Functions edited:** only generated sources. 69 files in `src/reflection/` changed:

- the newly declared classes' sources moved to the declared form;
- elsewhere, a field class's namespace getter line became an include of its header.

Check: `O 96405 -> 96405`, `O 96405, m 567, M 342, W 1`, with no `REGRESSION`, `DUPLICATE` or `RELOC` line.

**Tests:** `FieldClasses` in `tools/tests/test_gen_classes.py` covers `with_declared_field_classes`, `CLASS_FIELD`, `FIELD_GETTER` and the clash model.

**Declare reflected enums with their registered values and descriptor types (#1041, 2026-12-06).**

Reflected enums are now declared once, from the game's own registrations, with their enumerators, their values and the underlying type their descriptors state.

**Values.** `tools/gen_types.py` finds each named enum's value-registration function: the function its static initialiser passes to the enum constructor together with the type object. It reads the function's `(name, value)` calls with the parser `tools/gen_clones.py` already used for the value-registration clones. That parser is now `gen_clones.registered_values`, and the clones are unchanged. The result is written to a new table, `data/reflection_enum_values.csv` (`enum,value,name`). All 238 named enum descriptors have exactly one readable registration, so all 238 carry values. None is a hand list.

**Underlying type.** `enum_declaration` no longer hardcodes `: u32`. It takes the type each descriptor's `underlying()` returns:

- `refl_GetType<int>` is spelled `s32`.
- `refl_GetType<unsigned int>` is spelled `u32`.

The count is 208 `s32` and 30 `u32`. Forward declarations in `src/reflection/` and `src/reflection_types/` now use the descriptor's type.

**Declarations.** `tools/gen_classes.py` declares the enums in two places:

- **Namespace scope.** Each enum not nested in a reflected class gets a header of its own, `include/reflected/<path>.h`. There are 135. These enums are member types without a row in `data/class_member_types.csv`.
- **Nested in a declared class.** Each enum is declared, with its enumerators, in the class's body. There are 44, in 40 classes. Before this change a class declared only the nested enums that `src/reflection/` or its own fields named. It now declares every reflected enum of its scope, which adds 14 enums in 13 classes.

The following give way to the generated declarations:

- the 57 opaque enum rows of `data/class_member_types.csv`;
- the `behaviortree::SStatus::Enum` row;
- `include/game/behaviortree/SStatus.h`, now `reflected/behaviortree/SStatus/Enum.h` with the same values, `u32` as its descriptor says. The comment in `game/behaviortree/BehaviorKind.h` that pointed at the old path now names the new one.

**Identifier rule** (stated in each header's comment): each enumerator is the name registered for it, as written. An enum with a name that cannot be one (not an identifier, a keyword, a reserved name, a repeat) is not given its values. No enum hits the rule. The keyword check covers C++ keywords only, so `None` (used by `SStatus::Enum`) stays as written.

**Seven more classes are declared** as a side effect: their only undeclared member types were enums. `gen_classes.py --rule` goes from 1793 to 1800 of 2355. The seven are:

- `CAIManager::CTunableAIManager`
- `CCharClassAnimationComponent`
- `CCharClassTweakMagnetJumpSurfaceTypeTrack`
- `CPerceptionModifierLogicAction`
- `CSubareaTransitionTypeLogicAction`
- `behaviortree::CFloatCondition`
- `behaviortree::CSwitchBetweenAIModesAction`

Their reflection sources moved to the declared form.

**Functions edited:** only generated sources:

- 23 files in `src/reflection/`: the seven classes above, plus forward declarations whose base changed from `u32` to `s32`;
- 5 files in `src/reflection_types/`.

No hand-written function changed. Check: `O 96405 -> 96405`, `O 96405, m 567, M 342, W 1`, no `REGRESSION`, `DUPLICATE` or `RELOC` line.

**Describe CCharClassWeaponMovement's members (two pads) (#1040, 2026-12-06).**

`CCharClassWeaponMovement` loses its two `pad_` arrays (`pad_0x64` of 0x68 bytes and `pad_0xd8` of 0xc bytes). Six rows in `data/class_members.csv` describe the bytes, and the regenerated `include/reflected/CCharClassWeaponMovement.h` follows from them. No source, draft or function status changes.

This branch is built on #1038 (`CCharClassAttack`), so its diff includes that pull request's commit until #1038 merges. It also merges main as of #1039.

**Describe CCharClassAttack's unreflected members (six pads) (#1038, 2026-12-06).** `CCharClassAttack` (the base of every attack's character class) loses its six `pad_` arrays (109 bytes). Twenty-two rows in `data/class_members.csv` describe the bytes, and the regenerated `include/reflected/CCharClassAttack.h` follows from them. Nothing else changes: no source, draft or function status.

**Name CBehavior's +0x28 kind (inferred BehaviorKind enum); reword CAttack::owner's note (#1039, 2026-12-06).**

Fixes the member name the independent read of `reflection-declared` (#1036) failed: `behaviortree::CBehavior::status` at +0x28. It is now `kind`, typed `behaviortree::BehaviorKind`, an inferred enum in a header of its own (`include/game/behaviortree/BehaviorKind.h`) with a spelling row in `data/class_member_types.csv`. Choice (b) of the brief: a constant set once per class kind, with no known reader. No function's bytes change (no source or draft named the member); check: O 96405, m 567, M 342, W 1, no REGRESSION, DUPLICATE or RELOC line.

### Evidence (all re-read this session)

- **The five constructors** (Ghidra decompilation through `tools/ghidra/decompile.py`, read only): CBehavior's 0x7100394a88 zeroes +0x10 to +0x20 and stores 7 at +0x28. CDecorator's 0x71003a4c38, CBaseCondition's 0x71003944e8, CBaseAction's 0x7100393e68 and CComposite's 0x710039618c each call it first and then store 2, 3, 4 and 6 at +0x28. So the last store, the most derived base's, is the one that stays.
- **Other writers.** I scanned main's instructions with a throwaway script (capstone over the dump, kept outside the repository). It followed calls upward from those five constructors to every derived constructor whose first call is a constructor of the set and which stores a vtable, 175 in all, including the `refl_Construct`s. None of them stores another value at +0x28. The one wide store found, CSetCrazyEndAnimAction's `refl_Construct` (0x71003710d0), zeroes the object before it runs the constructor chain, which then stores 4. Leaves store neither 1 nor 5.
- **Readers.** The same script collected the vtables those constructors store (195; a few belong to other classes the constructors also load) and every function in them (1056). No 32-bit load of +0x28 goes through `this`. The other 32-bit loads at +0x28 inside those functions read the result of fn_710002614c, a transform-like struct, not a node. The 64-bit accesses at +0x28 are vtable slot loads. In the tree's own functions, fn_71003aa8e0's +0x28 is the tree's pending-list head, not a node's member. CBehavior_AdvanceStatus (0x7100394b30) takes the status in its argument and returns the new one. It never touches the node's +0x28.
- **Compared with `behaviortree::SStatus::Enum`** (None 0 to Aborted 7, Count 8). Read as statuses, the constants would make every new condition Aborting, every new action Suspended, every new composite Failed and a bare node Aborted. 7 is the enum's last real value, but nothing uses the word as a status. The tree carries statuses in arguments and pending entries. CBaseCondition's own reflected status members (+0x30, +0x34) start at 5 and 6, Success and Failed. So this word is not typed `SStatus::Enum`.
- **Enumerators** are named for the class whose constructor stores each value: Decorator 2, BaseCondition 3, BaseAction 4, Composite 6, Behavior 7. Values with no known setter get none. The type carries no `C` or `E` prefix, because neither its name nor the type is Mercury's.

Scope of the reader search: the constructors, the functions in their vtables and the tree's unit. A reader elsewhere that reaches a node through another pointer would not have been seen. The header and the member's note say "no reader is known", not "none exists".

### Small fixes

- `include/game/AnimTime.h`: its comment points at `src/game/UnkAnimTime.cpp`. That file exists, holds fn_7100b8deec and fn_7100b8dff0, and `tools/tu_map.py` puts them in unit 1730 as the comment says. Nothing to correct; left unchanged.
- `CAttack::owner` (`data/class_members.csv`, regenerated into `include/reflected/CAttack.h`): the note now says hand-written sources read the owner through the `OwnerActor` view in `game/CAttack.h`. The placeholder type behind that view is no longer named. 18 sources and drafts use `OwnerActor`.
- `include/base/global/CFilePathStrId.h`'s `fn_710001a270`: the file-path id's out-of-line constructor from a CRntString. It is matched (O) in `src/base/global/CFilePathStrId.cpp`, and about 30 sources and 15 drafts call it through this header, so this is the one declaration they use. Left as it is.

### Left

- `include/game/UnkBehaviorTree.h`'s placeholder node struct still calls the same word `field_0x28`. It is a separate placeholder view used by the hand-written action and condition sources. Moving those sources onto the reflected class is its own change.
- `docs/reviews/2026-12-01/followups.md` and the journal still describe `CBehavior::status` as settled with its integer type (#1026). This change supersedes that; the merging session's docs round can note it.

Gates run: verify with gen_fields, gen_classes, gen_reflection and gen_types (PASS, after merging main at 461bc3fd4); `gen_classes.py --check`; `decl_check.py --strict --base origin/main`; `struct_check.py --base origin/main`; `fakematch.py --unset --strict`; `documented_unknowns.py --check`; `rename.py --check`; `equiv_test.py --prune --write` (0 rows taken out); `drafts.py build-check --base origin/main` (0 broken); the tool tests (2530 OK).

**Rename the CName hash tag type UnkNameHash to PrecomputedHash (#1037, 2026-12-06).**

Renames the placeholder tag type `base::global::UnkNameHash` to `base::global::PrecomputedHash`. It is the only placeholder in reach of the reflected `CName` default values, so this takes the `Unk` name out of about 100 generated reflection functions' text.

**What the type is.** An empty tag type whose only use is to select the constructor `CName(tag, u64 h)`, which stores an already-computed hash. The other constructor, `CName(const char*)`, computes the hash with `StringCrc64`. Every caller passes a ready value: the reflected default values (`0xffffffffffffffff`), the two writers that pass a pooled string's key (`name.data->Key()`), and the blend-space reader (`-1`). Sibling tags in `CStrId.h` (`StrIdInline`, `BuiltOutOfLine`) are plain noun phrases with no `C` prefix or `Tag` suffix; the new name follows that. The name is inferred and ours, not the game's; the header comment says so.

**Files touched (9).**
- `include/base/global/CName.h`: the type, its constructor, the comment.
- `src/base/animation/CBlendSpaceResource/CBlendSpaceResource_ReadValue_l00fbb0.cpp`, `src/game/UnkTU90/UnkTU90_Name_l0edb4c.cpp`, `drafts/game/UnkTU90/fn_71000ed2b8.cpp`: uses.
- `tools/refl_attrs.py` (the one emitted expression) and `tools/tests/test_refl_attrs.py` (its assertion), with the maintainer's OK for exactly those two lines.
- `src/reflection/CCharClassSetCutsceneActorVolumeOverrideEvent.cpp`, `CCutSceneDef.cpp`, `CShotLaunchConfig.cpp`: regenerated by `gen_reflection`, not edited by hand.

**No code changed.** The word-level diff against `origin/main` shows only the type's name and the header comment. `verify.py --regen gen_classes,gen_reflection,gen_types`: PASS, check summary `O 96405, m 567, M 342, W 1`, 0 regressions, no `data/functions` row changed. Also green: `gen_classes --check`, `decl_check --strict --base origin/main`, `struct_check --base origin/main`, `fakematch --unset --strict`, `rename --check`, the full tool tests (2530), and the drafts build check (breaks 0, repairs 0).

**Leftover, separate.** `src/game/CAbilityEnergyWave/fn_7100305088.cpp` defines its own, unrelated global-namespace `struct UnkNameHash` (a 64-bit hash value built from a string out of line, `fn_710006663c`). It is a different type and keeps its `Unk` name for now.

**Fourth 2026-12-06 reflection-declared read: fail, 18 of 20 (opaque enums with known values; CBehavior::status) (#1036, 2026-12-06).**

One sampled read of the `reflection-declared` sub-family, recorded as one row of `data/family_reads.csv`. No other file
changes.

- **Verdict: fail, 18 of 20** on the strict reading (seed 2026120604, population 8,813, generator commit
  da4425280f4f, the first read since #1030 to #1035).
- 19 of 20 if an opaque enum fails only where `data/` itself records its values. 20 of 20 if a member counts only
  where the function's code touches it.
- The reader is an independent subagent that wrote none of this code.

**Spell 63 reflected member types so more classes reach the declared form (#1035, 2026-12-06).**

This PR spells 63 reflected member types in `data/class_member_types.csv` and adds the small headers that spell them. With these spellings, more reflected classes get a generated class header (`include/reflected/`), and their `src/reflection/` sources are converted to the declared form. Data and headers only: no generator is edited. `verify.py --regen gen_fields,gen_classes,gen_reflection,gen_types` passes with O 96405, m 567, M 342, W 1, no REGRESSION, DUPLICATE or RELOC.

### Types spelled, with the evidence for each

- **`base::global::CRntVector<std::unique_ptr<CAttackPreset>>`** (0x28): `include/game/AttackPresetVector.h`.
  - It is CCharClassAttack's `tPresets`. Its type object is the one `CAttackPreset_InitStatics` builds under that name.
  - A member needs only the name of `CAttackPreset`; its layout is in `reflected/CAttackPreset.h`.
- **`behaviortree::SStatus::Enum`** (4 bytes): `include/game/behaviortree/SStatus.h`.
  - The enumerators and their values (None 0 through Count 8) come from the generated clone in `src/clones/clones_01.cpp` that registers each name with its value.
  - The size comes from the spacing of `behaviortree::CBaseCondition`'s fields.
  - The namespace form matches the opaque declarations the project already had.
- **`base::global::CPooledList<GUI::CDisplayObject*>`** (0x70): `include/base/global/CPooledList.h` and `include/game/GUI/DisplayObjectList.h`. The header lays out only what its evidence shows:
  - The size comes from the CollectionTypeDescription in `src/reflection_types/collection_types_00.cpp`.
  - Slot 0 of the virtual table is the destroy slot, which the type's destroy function calls.
  - The count at +8 is what the count slot reads.
  - Head at +0x10 and nodes with `next` at +8 come from the at/find slots.
  - The allocator at +0x20 and the tail at +0x18 come from the clear function. It is matched in `src/game_s1/` and frees through the allocator before zeroing count, head and tail.
  - The rest is `field_0x28`.
- **`base::global::CName`** (8): a row pointing at the existing `base/global/CName.h`.
- **`CGameLink<CActor>`, `CGameLink<CEntity>`** (0x40) and **their `CRntVector`s** (0x28): `include/game/GameLinkVector.h`, using the existing `game/CGameLink.h`.
  - Links lie 0x40 apart (CCentralUnitComponent's consecutive links).
  - Vectors lie 0x28 apart (CCentralUnitComponent; CDemolitionBlockComponent's `vObjsToEnable`/`vObjsToDisable`).
- **55 namespace-scope or top-level reflected enums**: opaque rows at 4 bytes, each declared the way `src/reflection_types/` declares it (`gen_types.py`, `enum_declaration`). Each row's note names the fields that use the enum.

### What was left, and why

- **`CDamageSourceFactor`, `CEmmyConfiguration` and `CEnemyMovementWalkingAnims`** (reflected classes held by value) were spelled and then taken back out.
  - Every class that holds one of them builds its reflection source with the field class's getter declared in a namespace of that class's name. That clashes with the class in `reflected/<T>.h`.
  - The first case was CCharClassSwarmControllerComponent. After main's nested-class support, the life components and the E.M.M.I. tunables hit it too: 11 sources failed to build.
  - Fixing this needs `gen_reflection.py` to take a declared field class's getter from the class. That is a generator change, outside this PR.
- **The seven E.M.M.I. AI subclasses** (`CCharClassEmmy{Cave,Forest,Lab,Magma,Proto,Sanc,Shipyard}AIComponent`) are held back in `data/class_scope.csv`, with the reason in each row.
  - With these spellings they reach the declared form, but their nested `CTunable…` classes keep the namespace form, because their `rConfig` is a `CEmmyConfiguration`.
  - That opens a namespace of the outer class's name, which the rule does not catch, and the sources do not build.
- Types nested in a class with no header were not attempted (another worker's scope).
- The optional step 8 (CRntVector of a reflected class whose element has a header) was not reached.

### Sub-family table (`tools/refl_families.py --version 2.1.0`)

Before, at the branch point (d4745aaa4):

| Sub-family | Functions | Bytes |
|---|---|---|
| reflection-declared | 7,562 | 903,816 |
| reflection-open | 3,018 | 344,372 |
| reflection-functions | 80 | 189,236 |
| reflection-undeclared | 11,560 | 1,934,000 |
| reflection-other | 3,870 | 1,192,472 |
| all | 26,090 | 4,563,896 |

After this branch's spellings on that same base (before merging main):

| Sub-family | Functions | Bytes |
|---|---|---|
| reflection-declared | 8,350 | 966,140 |
| reflection-open | 4,528 | 563,096 |
| reflection-functions | 96 | 209,388 |
| reflection-undeclared | 9,246 | 1,632,800 |
| reflection-other | 3,987 | 1,194,084 |
| all | 26,207 | 4,565,508 |

At this head (merged with main through #1033):

| Sub-family | Functions | Bytes | Share |
|---|---|---|---|
| reflection-declared | 8,813 | 1,003,688 | 21.98% |
| reflection-open | 7,711 | 1,002,136 | 21.95% |
| reflection-functions | 132 | 414,060 | 9.07% |
| reflection-undeclared | 5,564 | 951,540 | 20.84% |
| reflection-other | 3,996 | 1,194,208 | 26.16% |
| all | 26,216 | 4,565,632 | |

On the base alone, these spellings moved 2,314 functions out of reflection-undeclared. `gen_classes --rule` went from 1,178 to 1,421 passing classes, and its "member type has no declaration" count fell from 537 to 242. With main's nested-class work, further classes become declared through these rows: CAttack's subclasses and their tunables, the usable components, `GUI::CHUD`. The figures at this head mix both.

Most of the newly declared functions land in reflection-open. The first placeholders that keep them there:
- CCharClassAttack's `pad_0x48`
- CMovementComponent's `field_0x100`
- CDisplayObject's `pad_0x10`
- CGameLink's `UnkGameLinkBase`
- CName's `UnkNameHash`
- CCharClassAIComponent's `field_0x15c`
- CBaseTriggerComponent's `pad_0x80`

### Gates

All on the final head:
- `decl_check --strict --base origin/main`: PASS
- `struct_check --base origin/main`: PASS
- `fakematch --unset --strict`: 5 reads, all marked as the original's own
- `documented_unknowns --check`: OK
- `rename --check`: 0 problems
- `drafts build-check --base origin/main`: breaks 0, 39 broken on both sides
- tool tests: 2530 OK

### Reusable

- When `verify.py` regenerates newly declared classes, pass `gen_types` in `--regen` too. It runs `gen_functions_csv`, which writes the named forms of their pointer-type getters and constructors into `data/functions`. Without it those functions fall to U.
- A reflected class held by value cannot be spelled yet: see "What was left" above.

**Declare reflected classes nested in a reflected class (the CTunable* classes) and their hosts (#1033, 2026-12-06).**

This PR declares the reflected `CTunable*` classes and the classes they are nested in. Before it, a `CTunable*` class's statics opened a namespace of its class's name, and so did a nested class's own block. Both kept the class and its host in the namespace form. This is the third of the stacked generator changes, after #1030 and #1031.

**`tools/gen_classes.py`**

- **Where a nested class goes.** A reflected class nested in another reflected class, `X::Y`, is declared in X's body as `class Y;`. It is defined in a header of its own, `include/reflected/X/Y.h`, as `class X::Y : public P { ... };`.
  - That header includes X's header, because C++ needs the complete host before `class X::Y`.
  - Defining Y in X's body instead would put two generated classes in one header. It would also make the host's header depend on the nested class's base and member types.
  - No header carries an address.
- **The host and its nested classes are selected together.** The new `deps` gives a class's bases and the classes it is nested in. `problems`, `declared`, the hand-written check, the virtual-table check and the clash check use it where they used the base chain.
  - A host stays out while src/reflection/ names a type nested in it that is neither a reflected enum nor a reflected class.
  - A nested class that is left out keeps its block in the namespace form, which opens the host's namespace. The clash check then leaves the host out too.
  - A class in a namespace that carries a reflected class's name, without being nested in that class, stays out with its own reason.
- **The clash model reads the statics lines apart** (`STATICS_LINE`). They open the class's namespace only while the class keeps the namespace form.

**`tools/gen_reflection.py`**

- **Statics of a declared class.** `class_statics_by_name` declares a declared class's statics (`refl_fields_added`, `refl_tunable`, `refl_RegisterTunable`) at the unit's scope, by their labels. Each one is an extern declaration with its asm label, so the bytes do not change. The members' bodies find them by name, and no namespace of the class's name is opened.
  - Not an unnamed namespace: that gives an extern declaration internal linkage.
  - Not a separate named namespace: every use would then need a qualified name or a using-directive.
  - Two declared classes with statics of one name in one unit keep the address form. That happens once, in `CGameManager_CTunableGameManager.cpp`.
- **`declared_chains`** uses `deps`, so a unit that includes a nested class's header sees its host.

No new macro, and `tools/refl_families.py` is unchanged.

### Results

- **Headers.** 133 new headers in `include/reflected/`. No existing header changed.
  - 43 hosts, each with its nested `CTunable*` class (86 headers).
  - 20 `CTunable*` classes nested in a name that is not a reflected class, for example `CGameManager::CTunableGameManager` and `sound::CMusicManager::CTunableMusicManager`. These are the classes a unit used to open a namespace for.
  - 27 classes derived from those hosts, for example `CEnemyLifeComponent`'s subclasses.
- **Matching.** `verify.py` with `gen_fields,gen_classes,gen_reflection` regenerated passes. `check.py`: O 96405, m 567, M 342, W 1. No regression.
- **Sub-families.** `tools/refl_families.py --version 2.1.0`, compared with the figures #1031 reported after its change:

| Sub-family | Before | After |
|---|---|---|
| `reflection-declared` | 7,727 fns, 922,236 B | 8,017 fns, 940,668 B |
| `reflection-open` | 3,210 fns, 368,892 B | 4,314 fns, 575,216 B |
| `reflection-functions` | 87 fns, 210,224 B | 110 fns, 320,740 B |
| `reflection-undeclared` | 11,196 fns, 1,870,072 B | 9,779 fns, 1,534,800 B |
| `reflection-other` | 3,870 fns | 3,870 fns |

1,417 functions leave `reflection-undeclared`:

- 290 go to `reflection-declared`.
- 1,104 go to `reflection-open`. A `CTunable*` class's `refl_AddFields` is open on its statics' asm labels and on the tunable manager's placeholders (`UnkTunableGroup`, `g_unk_` of `TunableManager`). The hosts' functions are mostly open on the `pad_` and `field_` members of their own and their bases' layouts.
- 23 go to `reflection-functions`.

**The tunable objects.** src/reflection/ names 174 tunable objects (`refl_tunable`), and none has a definition elsewhere in the tree. All are only referenced, and they stay so, by their labels.

### Still blocked

157 hosts have only `CTunable*` classes nested in them. 43 are declared now. The other 114 are blocked by:

| Blocked by | Hosts |
|---|---|
| a base's member type `base::global::CRntVector<std::unique_ptr<CAttackPreset>>` (`CCharClassAttack::tPresets`) | 47 |
| a hand-written source defines a type of the host's name | 30 |
| another member type with no declaration here (`CGameLink<...>`, `CCharClass...Attack`, `CDamageSourceFactor` and others) | 27 |
| the nested class is itself left out, and its namespace-form block opens the host's namespace (for example `CCharClassEmmyCaveAIComponent`) | 7 |
| src/reflection/ names an `S*` type nested in the host (`CCharClassRodotukAIComponent::SAbsorbConfig`, `CTriggerComponent::SActivationCondition`) | 2 |
| the root's virtual table is not shown (`base::snd::CSoundSystem`) | 1 |

The 8 hosts with other nested reflected classes stay out too, on member types, an `S*` nested name, or a unit that opens their namespace.

Left for later:

- the nested `S*`/`T*` structs;
- the one-offs (`CSection`, `FloatingEntitiesInfo`, `CClass`, `CCollectionType`, `CPointerType`).

**Not done: the enum underlying type.** An enum nested in a class is spelled `: s32` in its host's header when its descriptor says `int`. A unit's forward declaration still says `: u32` (`gen_types.enum_declaration`). This is not small to fix:

- `enum_declaration` has three call sites across `gen_types.py` and `gen_reflection.py`.
- The forward declarations in src/reflection_types/ are what the enum's value operations are compiled against. Changing the underlying type there needs `gen_types` in the regeneration and a byte check of every enum's operations.

Where a unit sees the host, the forward declaration is dropped (#1031), so the two spellings never meet in one unit.

### Checks run

- the tool tests (2530);
- `decl_check.py --strict --base origin/main`;
- `struct_check.py --base origin/main`;
- `fakematch.py --unset --strict`;
- `documented_unknowns.py --check`;
- `rename.py --check`;
- `drafts.py build-check --base origin/main --jobs 4`: breaks 0;
- `gen_classes.py --check`: clean after regeneration.

**Name CAttack's +0x14 waiting_for_track (#1034, 2026-12-06).** CAttack's last placeholder, the bool at +0x14, gets an inferred name: `waiting_for_track`. Only `data/class_members.csv` and the checks in `include/game/UnkAttack.h` change; the regenerated `include/reflected/CAttack.h` follows from the data. `UnkAttackBase`'s `pad_0x10` now has a check that it covers `elapsed_time` and `waiting_for_track`.

**Generate CAttack's layout from data and declare 41 of its subclasses (#1032, 2026-12-06).**

CAttack's layout now lives in data instead of the hand-written header. `tools/gen_classes.py` writes `include/reflected/CAttack.h` from it, and that unblocks part of the CAttack subclass tree in `src/reflection/`.

- `data/class_members.csv` has five CAttack rows, which declare every byte of its 0x28.
- `data/class_methods.csv` has two rows:
  - a `vtable` row for 0x7101a24060;
  - a `dtor` row for fn_71003606c0, which is empty.
- `data/class_member_types.csv` adds the spelling `CCharClassAttack*`, with a forward declaration.
- `include/game/CAttack.h` no longer defines the struct; it includes the generated header. It still holds what the generated header cannot:
  - the shared helpers and the listener and counted-reference types;
  - the address-named vtable declaration, which the hand copy constructors use (precedent: `include/game/CCooldownXBossFireBallDef.h`);
  - `OwnerActor()`, which gives the hand-written sources their `UnkActor` view of the owner.
- `include/game/UnkAttack.h` checks its offsets against the new member names.
- 13 hand-written sources and 5 drafts read the members under their new names. Each `field_0x8` use became `OwnerActor(self)`, and the two `field_0x20` uses became `char_class`.

One source needed care. `CChozoCommanderTriComboAttack_FillResultIfTargetOnFacedSideOfCollider` (0x710043bc98) lost its match when one of its reads went through `self->owner` (`CEntity*`) and the others through `OwnerActor(self)`. With the two types, the compiler folded the field address once and used a pre-indexed load. Reading every use through `OwnerActor(self)` matches again.

**Declare reflected classes with nested enums, the enums in the class body (#1031, 2026-12-06).**

A reflected class that `src/reflection/` names an enum nested in (`X::EFoo`) is no longer left out of `include/reflected/`. Its header declares the enum in the class body, and the class's reflection functions are written in the declared form. Nothing opens `namespace X` any more for these classes. This covers one nesting shape, enums. The other shapes are listed below.

How it works. Everything comes from tracked data, with no list kept in code:

- **Which enums.** A nested name is an enum when `src/reflection_types/` has an `EnumTypeDescription<X::E>` for it. Its underlying type is the one that description's `underlying()` getter returns, read from the getter's name in `data/functions/` (`refl_GetType<int>` gives `s32`, `refl_GetType<unsigned int>` gives `u32`). The enum is declared opaque (`enum class E : s32;`) because the data records no values.
- **What the header declares.** It declares the enums nested in the class that `src/reflection/` names. It also declares those that the class's own reflected fields have as their type, and such a field is then spelled by the enum's short name (`EAbortAnalogAimInput eAbortAnalogAimInput;`).
- **Which classes stay out.** A class that `src/reflection/` names any other nested type in is still left out, as before. The reason now names the first such type.
- **Units that see the class.** The clash check counts a forward declaration `namespace X { enum class E : u32; }` as opening X, unless X's header declares E. `tools/gen_reflection.py` drops that line from a unit that sees the class. In this regeneration no unit needed the drop: every unit that forward-declares one of these enums sees no new class. The drop is covered by tests only.

Functions edited:

- `tools/gen_classes.py`
  - new: `reflected_enums`, `nested_enums`, `declared_nested`, and the patterns `ENUM_FORWARD`, `ENUM_DESCRIPTION`, `UNDERLYING_GETTER`, `NESTED_ENUM`
  - changed: `member_type` (new `owner` argument), `children_aligned_after` and `layout` (pass the owner), `class_lines` and `header` (new `enums` argument), `Unit` (new `enums` field), `reflection_blocks` (its third value is now `{class: nested names}`, and it reads the enum forward declarations), `clashes` (new `nested` argument), `own_problems`, `selected`, `main`
- `tools/gen_reflection.py`
  - new: `included_classes`, `without_nested_declarations`, `declared_nested`, `ENUM_FORWARD`
  - changed: `with_declared_classes` (new `nested` argument), `declared_classes` (returns the nested enums too), and the per-unit pass in `main` that applies `with_declared_parents`
- `tools/tests/test_gen_classes.py`: new `NestedEnums` tests

Not edited: `tools/dread/declared_class.py`, the reflection macro header, `tools/refl_families.py`, `tools/gen_fields.py`. There is no new class macro.

Regenerated through `tools/verify.py --regen gen_fields,gen_classes,gen_reflection`: `O 96405, m 567, M 342, W 1`, regressions 0, no `DUPLICATE` or `RELOC` line, no `data/functions` row changed. Afterwards `gen_classes.py --check` is clean (the output is stable).

### Classes newly declared (31)

The diff is 31 new headers and those 31 classes' units. No already-declared class's header or source changes.

`CBeamDoorLifeComponent`, `CCharClassAnalogAimActionTrack`, `CCharClassAnalogAimTrack`, `CCharClassCanRetractTrack`, `CCharClassImpactedTrack`, `CCharClassMagnetCeiling45DownToRunTrack`, `CCharClassMagnetCeiling45UpToRunTrack`, `CCharClassOverrideMovementTransitionTrack`, `CCharClassRelaxShotEndActionTrack`, `CCharClassSetCameraNearEvent`, `CCharClassShakernautInitAttackTrack`, `CCharClassToCrouchTrack`, `CCharClassToRelaxTrack`, `CCharClassToRunNearWallTrack`, `CCharClassToRunTrack`, `CCharClassToStateTrack`, `CCharClassTweakBackInitTrack`, `CCharClassTweakFrontInitTrack`, `CDoorShieldLifeComponent`, `CEmmyStateOverrideLogicAction`, `CEscapeSequenceExplosionComponent`, `CForcedMovementAreaComponent`, `CGrabComponent`, `CInterpolationComponent`, `CMeleeComponent`, `CRinkaUnitComponent`, `CTimelineComponent`, `IPath`, `animtree::CAnimatedNodeDef`, `behaviortree::CParallel`, `navmesh::SNavMeshPath`.

`gen_classes.py --rule` goes from 1189 to 1220 of 2355 classes passing. The reason "src/reflection/ names a type nested in it" falls from 254 to 215 classes. Some classes the change unblocks now stop at a later reason: "a member type has no declaration here" goes from 537 to 544.

### Sub-families (`tools/refl_families.py --version 2.1.0`, on top of #1030)

| Sub-family | Before (after #1030) | After |
|---|---|---|
| `reflection-declared` | 7,580 fns, 905,456 B | 7,727 fns, 922,236 B |
| `reflection-open` | 3,095 fns, 353,760 B | 3,210 fns, 368,892 B |
| `reflection-functions` | 85 fns, 208,068 B | 87 fns, 210,224 B |
| `reflection-undeclared` | 11,460 fns, 1,904,140 B | 11,196 fns, 1,870,072 B |
| `reflection-other` | 3,870 fns | 3,870 fns |

264 functions leave `reflection-undeclared`:

- 147 go to `reflection-declared`, for example the whole of `CCharClassAnalogAimTrack`.
- 115 go to `reflection-open`. The `pad_` arrays of the class or its bases hold them there, for example `CGrabComponent`'s `pad_0x3d` and `pad_0xc8`.
- 2 go to `reflection-functions`.

### Shapes not handled yet

These are counted on this branch. Classes whose own first reason is a nested name: 182.

| Nested names left | Classes |
|---|---|
| only a nested reflected `CTunable*` class | 155 |
| a nested reflected class other than `CTunable*` | 7 |
| a nested `S*` struct (not a reflected class) | 5 |
| `S*` and `T*` | 4 |
| a `T*` typedef or collection | 3 |
| a mix with a `CTunable*` or another reflected class | 3 |
| one each: `CSection`, `FloatingEntitiesInfo`, `CClass`, `CCollectionType`, `CPointerType` | 5 |

Also still left out: 171 classes nested in another reflected class, and 20 classes that a unit opens a namespace of.

**Tried and not kept.** I tried declaring a nested reflected class in its host (`class CTunableX;`) and leaving the nested class's reflection functions in the namespace form. It frees no class, so it is not in this PR. On this tree, none of the 165 hosts with a nested reflected class passed the rule after that change. The ones not stopped by a member spelling (for example `base::global::CRntVector<std::unique_ptr<CAttackPreset>>`, 47 hosts) or by a hand-written definition (30) were left out because a unit opened their namespace. In the cases I looked at, that unit is the one shared by the host and its `CTunable*`, so the unit both sees the host and opens `namespace X::CTunableX`.

The `CTunable*` pair needs the nested class declared, with its own header defining `class X::CTunableX : public base::tunable::CTunable`. Its reflection functions would then be written as that class's members. The statics `refl_fields_added`, `refl_tunable` and `refl_RegisterTunable` are declared today in `namespace X::CTunableX` with labels on the original's objects. They need a form that opens no namespace. That choice of form is the next step's design question.

### Notes for a reader

- The enums use the underlying type their descriptor states. Of the two `IPath` and `CCharClassAnalogAimTrack` enums I read, both are `s32`. Units that do not see the class still forward-declare the same enum as `: u32` in the namespace form, which is what `gen_types.enum_declaration` writes. The names mangle the same, so no symbol or byte changes.
- An enum is declared in a class whenever `src/reflection/` names it there, even if none of the class's own members uses it. `IPath::EType`, for example, is named by `CAIComponent`'s field `ePathType`.

### Gates

These pass:

- tool tests (`python -m unittest discover -s tools/tests -t .`)
- `gen_commands.py --check`
- `decl_check.py --strict --base origin/main`
- `struct_check.py --base origin/main`
- `fakematch.py --unset --strict`
- `documented_unknowns.py --check`
- `rename.py --check`

`drafts.py build-check --base origin/main` breaks 0 drafts.

**Declare reflected classes whose blocks register deprecated fields (#1030, 2026-12-06).**

A reflected class whose block registers a deprecated field now converts to the declared form.

- `tools/dread/declared_class.py`, `declared_class_block`: a field line whose offset is `0xffffffff` (a `(DeprecatedVar, true)` field, which has no storage, so `tools/gen_classes.py`'s `tables()` declares no member for it) is kept as it is, instead of keeping the whole class in the namespace form. Every other field line still has to name a member at its offset. New constant `NO_STORAGE`. No other function changed; `tools/gen_classes.py` is untouched.
- Test: `tools/tests/test_gen_classes.py`, `DeclaredClassPass.test_a_deprecated_field_keeps_its_line` (the line stays, the class converts, and any other offset that is not a member's still keeps the namespace form).

Regenerated through `tools/verify.py --regen gen_fields,gen_classes,gen_reflection`: `O 96405, m 567, M 342, W 1`, regressions 0, no `DUPLICATE` or `RELOC` line, no `data/functions` row changed.

### Classes newly declared (11)

`CCharClassBaseBigFistAIComponent`, `CCharClassBossAIComponent`, `CCharClassHideMessageEvent`, `CCharClassHydrogigaZiplineComponent`, `CLogicCamera`, `CPickableItemComponent`, `CPickableSpringBallComponent`, `CPickableSuitComponent`, `CVideoManagerComponent`, `GUI::CLabel`, `GUI::CSprite`. The diff is 11 new headers under `include/reflected/` and those 11 classes' units in `src/reflection/`; no already-declared class's header or source changes (`git diff --stat` touches only those files and the tool and its test).

`gen_classes.py --rule` after the change: 1189 of 2355 classes pass; 29 are still left out because their reflection source does not convert (other reasons than deprecated fields).

### Sub-families (`tools/refl_families.py --version 2.1.0`)

| Sub-family | Before | After |
|---|---|---|
| `reflection-declared` | 7,562 fns, 903,816 B | 7,580 fns, 905,456 B |
| `reflection-open` | 3,018 fns, 344,372 B | 3,095 fns, 353,760 B |
| `reflection-functions` | 80 fns, 189,236 B | 85 fns, 208,068 B |
| `reflection-undeclared` | 11,560 fns, 1,934,000 B | 11,460 fns, 1,904,140 B |
| `reflection-other` | 3,870 fns | 3,870 fns |

100 functions left `reflection-undeclared`: 18 to `reflection-declared`, 77 to `reflection-open` (held by the `pad_` arrays of the classes and their bases, e.g. `CPickableSuitComponent` and `CPickableItemComponent`), 5 to `reflection-functions` (`DREAD_REFLECTED_FUNCTION_OF`).

The read-only survey before this work estimated 12 classes and 112 functions freed by this alone; the regenerated tree frees 11 classes and 100 functions.

### Gates

Tool tests (`python -m unittest discover -s tools/tests -t .`) pass; `decl_check.py --strict --base origin/main`, `struct_check.py --base origin/main`, `fakematch.py --unset --strict`, `documented_unknowns.py --check`, `rename.py --check` pass; `drafts.py build-check --base origin/main`: breaks 0 drafts.

**Rename UnkXform to Transform (#1028, 2026-12-06).**

Renames the shared transform type `UnkXform` (include/game/UnkXformNode.h) to `Transform`. It was the first placeholder in reach for 313 functions, through CMovementComponent's `last_owner_xform` (#1025).

**What the name rests on.** No reflection type, RTTI name or string names the type. `src/reflection_types/` reflects only `base::math::CVector2D/3D/4D` among the math types, there is no reflected 0x5c-byte value type, and CActor's `vPos`/`vAng` are properties, not a member of this type. The name is therefore inferred, and the header says so. It rests on what the code does:
- `fn_7100025624` constructs one as the identity: unit matrix, zero angles, unit scale and every valid flag set.
- `fn_710002614c` returns its matrix. When the matrix is not valid, it first rebuilds it from the translation (column 3), the angles and the scale through `fn_71000791a8`, deriving the angles (`fn_7100079b18`) and scale (`fn_7100076cec`) first when those are not valid either.

That is a translation/rotation/scale transform with a lazily cached decomposition. The name has no `C` prefix because it is not one of Mercury's class names. `Xform` was not used because `UnkXformNode::Xform()` already names the accessor that returns one.

**Members.** These are the names the code supports, unchanged from before:
- `m` (the row-major 4x4 matrix)
- `angle` (0x40)
- `scale` (0x4c)
- `flags` (0x58): 2 means the angles are valid, 4 the scale, 8 the matrix

**Placeholders left:**
- `UnkVec3f`, the type of `angle` and `scale` and of the accessors' results.
- `UnkMatrix44`, in the accessors' and constructors' signatures.
- `UnkXformNode`, which embeds a transform at +0x18. No evidence settles its name, so the header file keeps its name too.

**Files.**
- By hand:
  - include/game/UnkXformNode.h (the struct, its comment and its methods)
  - include/base/UnkMatrix44.h, include/game/UnkTU54.h, UnkActor.h, UnkStruct_71007142e8.h, UnkAcidBlobOwner_ovb0135.h and CGooplotAIComponentLayout.h
  - 174 sources under src/ and 115 under drafts/ (the rename only, plus five comments where "an UnkXform" became "a Transform")
  - data/class_member_types.csv (the spelling row) and data/class_members.csv (CMovementComponent's `last_owner_xform` row)
- By generator: include/reflected/CMovementComponent.h (gen_classes, through `verify.py --regen gen_classes`). No tools/gen_*.py spells the name.
- Not changed: data/names.csv, whose notes mention `UnkXform` in five places, because only tools/rename.py edits it. The journal is not changed either.

A word-level diff of src/, drafts/ and include/ shows every changed word is `UnkXform` to `Transform`, apart from the header comment and the five grammar fixes.

**Checks.**
- `verify.py --version 2.1.0 --regen gen_classes`: PASS, O 96405, m 567, M 342, W 1 before and after, 0 regressions.
- `decl_check --strict --base origin/main`: PASS.
- `struct_check --base origin/main`: PASS.
- `documented_unknowns --check`: PASS.
- `equiv_test --prune --write`: 0 rows taken out.
- `drafts.py build-check --base origin/main`: breaks 0 drafts.

**Census** (`refl_families.py --census`, first placeholder in reach):

| | First placeholder | Functions |
|---|---|---|
| Before | `CMovementComponent: UnkXform` | 313 |
| After | `CMovementComponent: field_0x100` | 313 |

The next step for those 313 functions is CMovementComponent's member at +0x100.

**Rename base::UnkDeferredSet and UnkDeferredCallback to DeferredSet and DeferredCallback (#1027, 2026-12-06).**

**`base::UnkDeferredSet` is now `base::DeferredSet` and `base::UnkDeferredCallback` is now `base::DeferredCallback`.** The header `include/base/UnkDeferredSet.h` is renamed `include/base/DeferredSet.h`. The callback's first member, `field_0x0`, is now `owner`. These two templates were the first placeholder in reach for 68 `CCameraCtrl` reflection functions, and about 115 hand-written files share them.

The names are inferred. No RTTI, reflected type, string or mercury-engine-data-structures entry names either type: they are neither polymorphic nor reflected. They rest on what the code does with them:
- **The set's own methods:** `Add` and `Remove` (the out-of-line copies fn_71004f3cf0 and fn_71004f3ea4, and the `deferred_add` and `deferred_remove` clone kinds) go to the pending lists while the set is locked.
- **The call loops:** `refl_DeferredInvoke` (fn_710003152c and its copies) and `refl_DeferredInvokePtr` (fn_710006ca34 and its copies) lock the set and call each callback last first, with its context and a value. They drop a callback that returns non-zero and clear its first word. Then they unlock and apply the pending removals and additions.
- **Destroy and move:** the keyed list's destructor (`UnkTU39_Dtors_ovb0250.cpp`) clears every callback's first word. Its move (`UnkTU39_SetMove_ovb0250.cpp`) sets that word to the new set. So the first word is the set that holds the callback, now named `owner`.
- **Registration entries:** the registration entries elsewhere hold the set they are in as their first word and are added and removed by their address (e.g. `CBeamBoxComponent_Dtor_l8a6128.cpp`'s `registered_in`).

How the rename was done:
- **By hand (Edit):** `include/base/DeferredSet.h` (moved with `git mv`, comment extended with the evidence above), `include/base/UnkCloneHelpers.h`, `include/game/CameraCtrlCallbacks.h`, 6 other headers in `include/game/`, 78 sources in `src/` and 26 drafts. Also the spellings in `tools/gen_clones.py` (the two names and the header path), the `CCameraCtrl` rows of `data/class_members.csv` and `data/class_member_types.csv`, and one description in `data/names.csv`.
- **Regenerated:** `src/clones/clones_00.cpp` to `clones_06.cpp` (`gen_clones`) and `include/reflected/CCameraCtrl.h` (`gen_classes`).
- **Left as they are:** the local view type `UnkDeferredCallback_l76f344` (its own struct, in `UnkTU1176_Destruct_l76f344.cpp`) and the traits template `UnkDeferredInvokeTraits`, which this change was not scoped to rename.

**Still placeholders on these types:**
- `base::UnkDeferredInvokeTraits` (the generated clones' per-copy accessor of an item's slot).
- The out-of-line `Add` and `Remove`, `fn_71004f3cf0` and `fn_71004f3ea4`.

Neither is in reach of the census's 68 functions.

**Census (`refl_families.py --census`):** the 68 functions (6,636 bytes) used to stop at `CCameraCtrl: UnkDeferredCallback`. They now stop at `CCameraCtrl: field_0x18`, the controller's own member at 0x18 ("the object the controller was possessed with; its class is not established"). The class still has other placeholder members after it: `field_0x28`, `field_0x30`, `field_0x35`, `field_0x98`, `field_0x9c`, `field_0xa0`, `field_0xa8`, `field_0xac`, `field_0xb8`, `field_0xc0` and `field_0xc4`. The sub-family totals did not change (reflection-open 3,018).

**Name GameBBPropDef's slots, sign bone_mask_id, maintain_frame_unit, CBehavior::status and CVariable::field_0xa9 evidence (#1026, 2026-12-06).**

Settles five findings from the reflection sub-family read (follow-ups (ax), (ay), (az), (aw) for `CBehavior::status`, and (ba) in `docs/reviews/2026-12-01/followups.md`). No code changes: the check is the same before and after.

**`GameBBPropDef`'s slots get inferred names** (`include/game/UnkGameBlackboard.h`). The slots were re-read in the property classes' vtables (family 2714 at 0x7101a45fa0, 0x7101a8d840, and the item unit's 0x7101a97640 to 0x7101a977f8):
- Slots 0 and 1 are the destructors: the generated `refl_DtorInlineBase` and `refl_DeletingDtorInlineBase` instances, and slot 0 is the function the static initialisers register with `__cxa_atexit`. They are now `virtual ~GameBBPropDef()`.
- Slot 0x20 `GetSection` (a `refl_GetStaticStrIdCopy` instance), 0x28 `GetName` (returns +0x28), 0x30 `GetValueType` (+0x30), 0x40 `GetHash` (a `refl_HashKeyFields` instance). In 0x7101a8d840, whose base member is the 0x160-byte one, the same getters read +0x170, +0x178 and +0x180.
- Kept as `vf_<slot>`: 0x10 and 0x18 (the static initialisers' two checks; both false in 0x7101a45fa0 and the item tables, but 0x18 is true in 0x7101a8d840, which the old comment did not say) and 0x38 (the word; its role is still unknown).
- Call sites renamed: `fn_7100ae9a10` and `fn_7100ae9d7c`. No hand-written class overrides the slots. The overriding functions in the binary keep their `fn_` names: their sources are generated (`src/reflection_statics/`, `src/clones/`) or lifted, and their names key the generators, so they were not renamed through `rename.py`.

**`ActionBlendTime::bone_mask_id` is now `s64`** (`include/game/AnimTime.h`), and `kNoBoneMask` is `-1`, matching the two transformers' parameters. No code read orders the id or does arithmetic on it: `fn_71000038f8` tests it against -1, `fn_7100199ef4` compares it for equality with each mask's 64-bit key, and `fn_7100c9619c` only passes it on. Both spellings compile the same, and the one constant it is compared with is -1. `CCharClassToStateTrack_Fill.cpp` wrote the sentinel as `(u64)-1` in a braced initialiser. That would be a narrowing error now, so it uses `kNoBoneMask`.

**`CCharClassTweakActionBaseTrack::maintain_frame_mode` is renamed `maintain_frame_unit`.** The rename covers the `data/class_members.csv` rows, the `class_member_types.csv` note, the setter and the generated header.

**`behaviortree::CBehavior::status` keeps its integer and gets no enum.** The reflected `behaviortree::SStatus::Enum` exists (None 0, Invalid 1, Running 2, Aborting 3, Suspended 4, Success 5, Failed 6, Aborted 7, Count 8, from its value initialiser `fn_71003a9710` and mercury-engine-data-structures). The statuses the tree passes match it: `CBehavior_AdvanceStatus`, the pending list in `fn_71003aa8e0`, and `CInverter`'s 5/6 swap. But those statuses travel in arguments and pending entries, not in this member. The member at +0x28 is a constant that each base class's constructor stores:
- `CBehavior` (fn_7100394a88): 7
- `CDecorator` (fn_71003a4c38): 2
- `CBaseCondition` (fn_71003944e8): 3
- `CBaseAction` (fn_7100393e68): 4
- `CComposite` (fn_710039618c): 6

No reader was found. The row's evidence used to cite `CBehavior_AdvanceStatus`, which does not touch the member. It now lists these writers and says the name is doubtful. Renaming the member is left for when a reader is found.

**`CVariable::field_0xa9` stays a documented unknown, with tighter evidence.** The one true write is in `CDaivoAIComponent`'s `refl_AddFields` (fn_71004ded68). It finds `CAIComponent`'s inherited `wpPathToFollow` with `refl_FindField`, sets the byte, and then gives the field a DisplayName ("Swarm path") in a separate store. Nothing in the binary reads the byte. A single writer with no reader cannot show which property of the re-described field the flag records, so the row now says that instead of only hinting at a role.

**Lay out CMovementComponent's members with CollisionHit (#1025, 2026-12-06).**

Lays out `CMovementComponent`'s members over its padding (0x3d to 0x230), the base of every movement
component (CWeaponMovement, CCharacterMovement, CSteeringMovement, CDummyMovement, CFakePhysicsMovement,
CMovablePlatformComponent and their subclasses): 40 rows in `data/class_members.csv`, three member types in
`data/class_member_types.csv`, and one new hand-written layout, `include/game/CollisionHit.h`. No source
changes; no match gained or lost.

Evidence, read for this change: the constructor (fn_71010d0754, inlined in refl_Construct fn_71010d482c),
the destructor (fn_71010d092c), the initialisation (fn_71010d0b00, fn_71010d0b78), the step
(fn_71010d1b60) and update (fn_71010d18e4, fn_71010d1a90), the reset (fn_71010d2f84), the property handler
(CMovementComponent_ReadWriteProperty, which names "OriginPos" and "OriginAng"), and the unit's other
readers (fn_71010d08d4, fn_71010d0d1c, fn_71010d0da8, fn_71010d1204, fn_71010d1414, fn_71010d1598 to
fn_71010d15bc, fn_71010d17c0, fn_71010d1850, fn_71010d1ca4, fn_71010d2118, fn_71010d23c4, fn_71010d2cf4,
fn_71010d30f4, fn_71010d32b8, fn_71010d33ec, fn_71010d432c, fn_71010d43f8, fn_71010d457c, fn_71010d46dc).
Each row's `source` column lists what it rests on.

### Members named (28)

- From strings: `origin_pos` (0x84) and `origin_ang` (0x90), the property handler's "OriginPos" and
  "OriginAng".
- Inferred (26): `direction`, `last_direction`, `speed`, `last_speed` (fn_71010d30f4 sets direction and
  speed, the step copies them into the last_ ones, fn_71010d2118 moves by direction times speed);
  `last_owner_xform` (0x9c, the owner's transform copied each update); `in_air`, `was_in_air` (set on an
  upward velocity, cleared when the owner is placed on the ground, set from CCharClassFlyingTrack on reset);
  `ghost_time_left`, `in_ghost_time` (after CCharClassGhostTimeTrack); `gravity_enabled` (with
  CCharClassIgnoreGravityTrack); `gravity` (2200 by default, copied from the definition's fGravityScalar,
  taken off acceleration's y); `measured_velocity`, `measured_speed`, `last_measured_velocity` (the owner's
  position change over the step); `floor`, `floor_slope`, `last_floor_slope`; `velocity` (damped by the
  step, integrated from acceleration by the update); `acceleration`; `ignore_collision` (with
  CCharClassIgnoreCollisionTrack); `movement_def` (the definition as a CCharClassMovementComponent);
  `time_in_air`, `time_on_ground`; `timed_velocity`, `timed_scale`, `timed_time_left` (a velocity applied
  for a time, the seven-word record fn_71010d457c sets).

### Types

- `CollisionHit` (new, `include/game/CollisionHit.h`, inferred name): the 0x48-byte hit record: two weak
  handle references (dropped by the destructor, copied through fn_71002a5d1c), an id at -1, the point,
  a second vector, the normal and three words. Typed placeholders where evidence ends (`field_0x8`,
  `field_0x10`, `field_0x20`, `field_0x38`, `field_0x3c`, `field_0x40`).
- `UnkXform` (existing, `game/UnkXformNode.h`) for `last_owner_xform`.
- `CCharClassMovementComponent*`, forward-declared, for `movement_def`.

### Placeholders left (12)

`field_0x58`, `field_0x64` (its copy), `field_0x70`, `field_0xf8`, `field_0x100` (a z taken from
`field_0x178`), `field_0x170`, `field_0x171`, `field_0x178` (a second CollisionHit), `field_0x1c0`,
`field_0x1c1`, `field_0x1c8`, `field_0x1e4`; each typed, with what is known in its note.

### Local views this supersedes (not removed here)

In `src/game/CMovementComponent/`: `UnkObj_71010d3508`, `UnkMovement_l0d18e4`, `UnkMovementComponent`
(fn_71010d1a90.cpp; `include/game/UnkMovementComponent.h`), `UnkMovementComponent_c4`,
`UnkMovement_71010d08d4`, `UnkMovement_71010d0e38`, and in CMovementComponent_Motion_ovb0048.cpp
`UnkMovement_ovb0048`, `UnkMovement2_ovb0048`, `UnkFloorMovement_ovb0048`, `UnkResetMovement_ovb0048`,
`UnkResetMovement2_ovb0048`, `UnkMovementSide_ovb0048`, `UnkBlendStep_ovb0048`. The 0x48-byte hit views
`UnkFloorRef_ovb0048`, `UnkMoveHit_ovb0021` and `UnkCollisionHit` (src/game/CCharacterMovement.cpp)
describe `CollisionHit`. The base part (below 0x230) of subclass views such as CSteeringMovement's and
CProjectileMovement's too.

### Checks

- verify (gen_fields, gen_classes, gen_reflection): before and after O 96405, m 567, M 342, W 1; 0
  regressions.
- decl_check --strict, struct_check, equiv_test --prune (0 taken out), documented_unknowns --check, drafts
  build-check (0 broken): pass.
- Census: reflection-declared 7,562 and reflection-open 3,018 before and after. The first placeholder in
  reach was `CMovementComponent: pad_0x3d` for 241 functions; it is now `CMovementComponent: UnkXform`
  (the type of `last_owner_xform`) for 313. Naming that type is the next step; the placeholders above
  come after it.

**Lay out CCameraCtrl's members (CameraView, callback sets) (#1024, 2026-12-06).**

Lays out CCameraCtrl's own bytes between its reflected members (0x11 to 0xc8 and 0xd8 to 0x1d8), which were
two padding arrays, and the types they need: CameraView (game/CameraView.h, the 0x30-byte view held twice) and
game/CameraCtrlCallbacks.h, which spells the two callback sets. Data only: two rows in
data/class_member_types.csv, 21 in data/class_members.csv, two hand-written headers; the generated
include/reflected/CCameraCtrl.h follows. No source changes, no function's bytes change.

Every row's evidence was read for this pull request: the constructor (fn_71010ed044) and the subclass
constructors that build on it (fn_7100763ed4, fn_7100a20b10, fn_71009278cc, fn_71007af56c, fn_71010f06bc,
fn_71010e81e8, fn_7100722124, CBossCameraCtrl_Construct, CEmmyFloorSlideCameraCtrl_Construct), possessing
(fn_71010ed98c) and unpossessing (fn_71010edd64), the update (fn_71010edeb4), fn_71010ed924 and fn_71010ed948,
the set-up (fn_71010ed5d4) and its caller CCameraComponent_CreateSceneObjectAndControllers, fn_71010ed7e8,
fn_71010ee0f8, fn_71010e5da4, CCameraCtrl_ReadWritePosDirProperty, and the camera parameter setters
fn_71001b7d80, fn_71001b7bb8 and fn_71001bab1c.

### Members named (all inferred)

| Offset | Type | Name | What it rests on |
|---|---|---|---|
| 0x20 | base::global::CStrId | name | fn_71010ed5d4 stores the id-table key CCameraComponent_CreateSceneObjectAndControllers gives it, which that function then copies from here into the component's list of keys; fn_71010e5da4 compares a controller's id here |
| 0x2c | f32 | elapsed_time | the update adds the step's time; possess, unpossess and fn_71010ee0f8 zero it |
| 0x34 | bool | possessed | set by fn_71010ed98c, which calls the script function sLuaCallbackOnPossess names; cleared by fn_71010edd64, which calls sLuaCallbackOnUnPossess's |
| 0x38 | CameraView | view | "Pos" and "Dir" in CCameraCtrl_ReadWritePosDirProperty |
| 0x68 | CameraView | dest_view | "DestPos" and "DestDir"; fn_71010ee0f8 copies it into view |
| 0xa4 | f32 | update_period | while field_0x9c is 0 or 1 the update runs slot 0x48 only once a timer reaches it, then takes it off the timer or zeroes the timer |
| 0xb0 | WeakHandle* | camera_component | fn_71010ed5d4 points it at its first argument, which CCameraComponent_CreateSceneObjectAndControllers passes as the component itself; its object's +0x25c, +0x260 and +0xc40 are read inside CCameraComponent's 0xc50 bytes; possessing passes it to fn_71010e5da4 and fn_71010e2080 |
| 0xd8 | base::UnkDeferredSet&lt;base::UnkDeferredCallback&lt;CCameraCtrl*&gt;&gt; | on_possess | possessing calls each callback with the controller (fn_71010eea84) beside sLuaCallbackOnPossess's script function |
| 0x158 | same | on_unpossess | unpossessing does the same beside sLuaCallbackOnUnPossess's |

CameraView: `position` and `direction` (the property names) and `fov` (45 by default; possessing hands it to
fn_71001b7d80, which converts it from degrees and takes the tangent of half of it).

### Placeholders left, with what is known

- `void* field_0x18`: the object possessing is given (a position at its +0x20, projection parameters at its
  +0x130). Its class is not established, so it stays `void*` under a placeholder name.
- `s32 field_0x28`: 0 here; subclasses set 2 (CBossCameraCtrl_Construct), 3 (fn_7100a20b10, fn_7100722124,
  CEmmyFloorSlideCameraCtrl_Construct), 5 (fn_71010e81e8) or 100 (fn_71007af56c). No reader read yet.
- `f32 field_0x30` (the field of view fn_71010ed5d4 was given), `bool field_0x35` (set by fn_7100a20b10,
  fn_7100722124, CEmmyFloorSlideCameraCtrl_Construct), `bool field_0x98` (set until the first possess, which
  takes another path while it is set).
- `s32 field_0x9c`: the update's pacing. Values seen: 1 (this constructor, fn_71010f06bc, fn_7100722124,
  CBossCameraCtrl_Construct, fn_71010e81e8) and 0 (fn_7100a20b10); the update (fn_71010edeb4) treats 0, 1 and 2
  differently (0 and 1 gate slot 0x48 on update_period, 0 and 2 set field_0xa8 their own way). One reader read,
  so no enum: what the values mean is not established.
- `f32 field_0xa0` (1; the timer's remainder, then a value clamped to 1, in mode 0), `f32 field_0xa8` (set by
  the update before slot 0xd0: the step's time times a rate, field_0xa0, or 1).
- `bool field_0xac`: fn_71010ed924 sets it and calls slot 0x128 unless already set; fn_71010ed948 clears it and
  returns false when set, otherwise calls slot 0x128 and returns true; unpossess clears it.
- `WeakHandle* field_0xb8`: a camera description (fn_71010e5da4 reads an id at its +0x18 naming one of the
  component's controllers, offsets, and its +0x3c); fn_71010ed7e8 takes dest_view's field of view from that
  +0x3c. Its class is not established.
- `f32 field_0xc0`, `field_0xc4`: -1 here, 1000 in fn_7100a20b10; unpossess passes field_0xc0 to fn_71010e6470.
- CameraView: `field_0x18` ((0, 1, 0) by default, from the parameters' +0x11c), `field_0x28` (parameters'
  +0x90) and `field_0x2c` (parameters' +0x74, the distance fn_71001b7bb8 sets).
- The callback sets are spelled with the existing `base::UnkDeferredSet` and `base::UnkDeferredCallback`
  (base/UnkDeferredSet.h, base/UnkCloneHelpers.h), which the census counts as placeholders: they are now the
  first placeholder in reach for CCameraCtrl's 68 functions. Naming them needs tools/gen_clones.py, which
  spells both names in src/clones (133 uses).

### Check

`tools/verify.py --version 2.1.0 --regen gen_fields,gen_classes,gen_reflection`: PASS after merging main.
gen_classes wrote one header (CCameraCtrl's); gen_reflection's output is unchanged. check.py: O 96405, m 567,
M 342, W 1 before and after (+0, 0 regressions, no status change). equiv_test --prune: 0 of 895 rows out.
documented_unknowns --check: 10 rows agree. decl_check --strict --base origin/main: PASS, nothing new.
struct_check --base origin/main: PASS (one new type name, CameraView, defined once). drafts build-check: 0
broken, 0 new failures.

### Census (tools/refl_families.py --census)

Totals unchanged: reflection-declared 7,562 functions (903,816 bytes), reflection-open 3,018 (344,372 bytes),
before and after. First placeholder in reach for CCameraCtrl's functions: 68 (6,636 bytes) at `pad_0x11`
before, 68 at `UnkDeferredCallback` after. The rest of the top ten is unchanged from main (241
CMovementComponent: pad_0x3d, 101 CCharClassAIComponent: field_0x15c, 56 CBaseTriggerComponent: pad_0x80, ...).

**Lay out CWeaponMovement's members (DamageRequest, WeaponHit) (#1023, 2026-12-06).**

Lays out CWeaponMovement's own bytes (0x230 to 0x480), which were one padding array, and the two types they
need: DamageRequest (game/DamageRequest.h, the 0x100-byte damage record of tools/tu_map.py unit 1370, held
twice) and WeaponHit (game/WeaponHit.h, the element of the hit list). Data only: three rows in
data/class_member_types.csv, seven in data/class_members.csv, two hand-written headers; the generated
include/reflected/CWeaponMovement.h follows. No source changes, no function's bytes change.

### Members named (CWeaponMovement, all inferred)

| Offset | Type | Name | What it rests on |
|---|---|---|---|
| 0x230 | WeakHandle* | target | CProjectileMovement's fn_7100ac397c points it at its argument's weak handle and records its position; fn_7100ac43ec ends the movement when that object is out of range; the hit (fn_7100ac82c0) hands it to slot 0x2a0 |
| 0x238 | base::math::CVector3D | drift | zeroed by the constructor and the reset; CProjectileMovement's step (fn_7100ac41e0) adds it times dt to the position beside the velocity |
| 0x248 | DamageRequest | damage | filled by the set-up (fn_7100ac73c8) from the class's sDamageID, eDamageType, eDamageStrength, eForcedDamageMode; the projectile subclasses set its amount through fn_71008c1538 |
| 0x348 | DamageRequest | hit_damage | the set-up and the reset assign `damage` to it; the hit (fn_7100ac7f08) fills its source, target, position and direction; fn_7100ac82c0 sends a copy |
| 0x448 | u32 | breakable_tile_types | 1 by default; fn_7100ac7db8 breaks a tile whose type (fn_7100c9e960, CBreakableTileGroup's) is below 2 or has its bit set |
| 0x450 | base::global::CRntVector&lt;WeaponHit&gt; | hits | fn_7100ac7bec appends an actor and part, fn_7100ac79d8 looks one up, fn_7100ac77c4 drops entries; the hit records one unless bAllowMultipleHitsToSameEntity |
| 0x478 | CCharClassWeaponMovement* | char_class | the set-up stores the definition here when it is a CCharClassWeaponMovement; fn_7100ac7db8 and fn_7100ac7f08 read its reflected flags |

### DamageRequest (game/DamageRequest.h)

Not reflected; a virtual destructor (life components destroy queued ones through the table). Named: `source` and
`target` (fn_7100ac7f08 points them at the attacker's and the struck actor's weak handles; fn_71008c16e0 swaps
them), `forced_damage_mode` (EForcedDamageMode), `damage_type` (EDamageType), `damage_strength`
(EDamageStrength) (fn_7100ac73c8 copies each from the class's reflected property of that name), `damage_id`
(built from the class's sDamageID, whose storage at +0x68 the property getter fn_7100ab3a44 reads), `amount`
(fn_71008c1538 sets it rounded to hundredths, from a damage id's value or a tunable damage), `position` and
`direction` (fn_7100ac7f08: the hit point, and the hit normal or the unit vector from attacker to target).
The three enums are declared opaque, as src/reflection_types/ declares them.

WeaponHit: `actor` (counted reference to the struck actor's weak handle) and `part`.

### Placeholders left

- DamageRequest: 43 typed `field_0x..` members and one 4-byte `pad_0xf0` that nothing reads or writes (the
  flag bytes 0x18 to 0x30, the 16-byte value at 0x38, 0x48 to 0x58, the pointers at 0x60 and 0x98, the record at
  0x68 to 0x94 apart from position and direction, the string ids at 0xa0 and 0xa8, 0xb4, 0xc0 to 0xd5, the three
  words 0xd8 to 0xe8 only the constructor zeroes, 0xf4 to 0xf6). Their writers are the constructor, reset and
  copy (fn_71008c0c74, fn_71008c0e30, fn_71008c1090) and some 80 hand-written consumers, each with its own local
  layout; naming them means reading those consumers together, a piece of work of its own.
- WeaponHit: field_0xc (the lowest s32 when appended, compared by fn_7100ac79d8) and field_0x10 (FLT_MAX).

The 218 reflection functions CWeaponMovement's padding held back (its own and its subclasses') are not freed
yet: their first placeholder in reach is now the base class's, CMovementComponent's `pad_0x3d`, and
DamageRequest's typed placeholders stand behind it. The next layout to free them is CMovementComponent's
(0x3d onward), then DamageRequest's fields.

### Check

`tools/verify.py --version 2.1.0 --regen gen_fields,gen_classes,gen_reflection`: PASS. gen_classes wrote one
header (CWeaponMovement's); gen_reflection's output is unchanged. check.py: O 96405, m 567, M 342, W 1 before
and after (+0, 0 regressions, no status change). equiv_test --prune: 0 of 895 rows out. documented_unknowns
--check: 10 rows agree. decl_check --strict --base origin/main: PASS, nothing new. struct_check --base
origin/main: PASS (two new type names, DamageRequest and WeaponHit, each defined once).

### Census (tools/refl_families.py --census)

Totals unchanged: reflection-declared 7,562 functions (903,816 bytes), reflection-open 3,018 (344,372 bytes),
before and after. First placeholder in reach, top of the list:

| Before | After |
|---|---|
| 218 (20,208 bytes) CWeaponMovement: pad_0x230 | 241 (21,644 bytes) CMovementComponent: pad_0x3d |
| 101 CCharClassAIComponent: field_0x15c | 101 CCharClassAIComponent: field_0x15c |
| 68 CCameraCtrl: pad_0x11 | 68 CCameraCtrl: pad_0x11 |
| 56 CBaseTriggerComponent: pad_0x80 | 56 CBaseTriggerComponent: pad_0x80 |

The rest of the top ten is unchanged. CMovementComponent's 241 are its 23 from before and CWeaponMovement's
218.

**Sampled read of reflection-declared (seed 2026120603): pass, 20 of 20 (#1021, 2026-12-06).**

One sampled read of the reflection-declared sub-family, recorded as one row of `data/family_reads.csv`. No other file
changes.

- **Verdict: pass, 20 of 20** on the strict reading (seed 2026120603, population 7,562, generator commit
  8c656d92c40d, the first read since `tools/refl_families.py` began following type aliases in a reached block). 20 of
  20 also if a member's type counts only where the function's code touches it; 5 of 20 if every close call below were
  counted.
- **The afternoon failure is fixed.** `AnimTime::unit` and `AnimTimeRef::origin`/`unit` are now the header's own
  `AnimTimeUnit` and `AnimTimeOrigin` (`include/game/AnimTime.h`). The one sampled function that reaches them,
  `CClass::CClass<CSamusGrappleMovementState::CParams::refl_Description>`, passes through its base's
  `ActionInsertRequest`, and `offset_mode` there is now a `SamusMovementOffsetMode`.
- **Sample:** 5 refl_AddAttributes, 4 refl_Hash, 3 refl_Destroy, 2 refl_AddFields, 2 refl_Equals, 2 refl_TypeOf,
  1 refl_GetClass, 1 descriptor constructor. The classes: 8 timeline tracks, 3 events, 3 behaviour-tree actions,
  2 component definitions, 2 query-system classes, CXParasiteBehavior and one state-params class.
- **Documented unknowns:** 14 of the 20 reach them: IAllocator's five slots, plus CVariable::field_0xa9,
  CFunction::field_0xb1/vf_0x20 and CActorComponentDef::field_0x21. Each carries its comment and none fails a
  function. Each reached row's evidence supports its row. CVariable::field_0xa9's is the thinnest on "no meaning": its
  one true write, on a re-described inherited field, hints at a role.
- **Close calls, not counted:**
  - StringPoolStorage's aligned storage (14 functions).
  - `behaviortree::CBehavior::status`, an s32 with no enum and no values stated (3).
  - CPointerType's SlotFn accessors (2).
  - `ActionBlendTime::bone_mask_id` (1). I judged the name supported by its reader chain: the skeleton transformer's
    slot 0x40 leads to the bone-mask lookup in the blend transformer. It is a u64 here but an s64 in those callees.
  - `game/UnkTU1730.h`, a placeholder file name whose tokens are clean (1).
- **Re-checks of the afternoon read's other findings:**
  - `PropertyBlackboardIds` now holds a typed `CRntSmallDictionary<CStrId, CGameBBPropID>`. `CGameBBPropID` is a CStrId
    and a `GameBBPropDef*`, so a function that holds it by value passes, and `--why` follows the `Value` alias
    correctly.
  - Behind that pointer, `GameBBPropDef` still names its nine slots `vf_0x0` to `vf_0x40`. Its comment already says
    what five of them return, so they could take inferred names. That is outside reach today.
  - `CTunable::reset_by_registry` is named for what its only writers record, and its comment says so. Supported.
  - `offset_mode` and `maintain_frame_mode` are enums now. `maintain_frame_mode` holds an AnimTimeUnit, so a `_unit`
    suffix would describe it better.
- **Spot-checks outside the sample**, each with the tool's class confirmed by `--why`:
  - `CCharClassAIComponent.h` fails: 28 `field_0x..` members and two `void*` with unknown pointees.
  - `game/CPerceptionRuleSetLayout.h` fails on `field_0x39`.
  - `CMovablePlatformComponent.h` fails through its base CMovementComponent's `pad_0x3d`, although its own members are
    clean.
  - `behaviortree/CComposite.h` and `base/tunable/CTunable.h` pass.
  - The tool puts the failing ones in reflection-open and the passing ones in reflection-declared, which is right.

What would keep the next reads passing:
- Name GameBBPropDef's slots from what its comment already says.
- Type or document `CBehavior::status` and the other enum-less mode or status integers.
- Make `bone_mask_id`'s signedness agree with its callees.

**Name CTunable::reset_by_registry; type offset_mode and maintain_frame_mode as enums (#1020, 2026-12-06).**

Three small items from an independent read, made through `data/class_members.csv` and gen_classes. This is
stacked on #1019 (and #1017); until those merge, the diff against `main` includes them.

### (a) `base::tunable::CTunable::field_0x20` is now `reset_by_registry` (inferred)

- **Writers.** fn_710013ac6c and fn_710013af08 re-read here. Each walks the registry's array of tunables (its
  +0x0, count at +0x10) and, for each tunable, calls slot 3 (the tunable's defaults) and then sets this byte.
  fn_710013af08 afterwards reads the tunables file over those defaults.
- **Clears.** The constructor fn_7100136ecc clears it. refl_Construct (0x7100138090) clears it and then calls
  slot 3 itself without setting it.
- **What the name rests on.** The byte tells a tunable the registry has reset from one that was only
  constructed. Nothing reads it (the whole-binary scan of #1003). The note records that the name rests on its
  writers alone.
- **Changes.**
  - Its row leaves `data/documented_unknowns.csv`, so the check now counts 10 rows.
  - The header's "Documented unknown" comment goes with it.
  - The member's row keeps the scan's conclusion.
- **Not renamed.** One local placeholder view still writes the byte by offset:
  `include/game/UnkTunableEntry_b0235.h`, used by `UnkTU112_Tunables_ovb0235.cpp`.

### (b) `CSamusMovementState::CParams::offset_mode` is a `SamusMovementOffsetMode` (new `include/game/SamusMovementOffsetMode.h`; names inferred)

The enum's values:

| Enumerator | Value | What CSamusMovementState_ApplyOffsetToTarget (fn_71009b05c0) does |
|---|---|---|
| `kSamusMovementOffsetSet` | 1 | gives the target's setter fn_71010d08d4 the offset itself; that setter stores the vector at the target's +0x1d8 |
| `kSamusMovementOffsetAdd` | 2 | gives it the target's +0x1d8 vector plus the offset |
| `kSamusMovementOffsetNone` | 3 | nothing; this is the derived parameters' constructors' default |

The member's note said a "move" and a "position" for that vector. It now describes only what the setter does
with it.

The switch names the cases and gains a `default:` for the none mode and any other value. The function still
matches.

### (c) `CCharClassTweakActionBaseTrack::maintain_frame_mode` is an `AnimTimeUnit` (game/AnimTime.h)

- **Not EMaintainFrameMode.** CCharClassToStateTrack's reflected `eMaintainFrameMode` was checked first and is
  a different set:
  - Its value list (fn_7100d29ec0) is Frame 1, another name 0 and Invalid 0x7fffffff.
  - CCharClassToStateTrack's matched filler (`CCharClassToStateTrack_Fill.cpp`) starts from frames for 1 and
    from fraction otherwise.
- **The tweak track's values are AnimTimeUnit's.**
  - The tweak track stores 0 or 2 here: its setter (fn_7100d2c8d4) maps false to 0 and true to 2.
  - Its getter (fn_7100d2c880) tests for 2.
  - Its filler (fn_7100d2c654) starts at the "from player, fraction" preset for 2 and at the "from player,
    frames" preset otherwise. The GOT slots are 0x7101cd1048 and 0x7101cd1748, identified by the matched
    filler above.
  - 0 and 2 are `kAnimTimeFrames` and `kAnimTimeFraction`.
- **The setter now reads** `use_percentage ? kAnimTimeFraction : kAnimTimeFrames` instead of a shifted byte,
  and still matches.

### Checks

- `verify.py --version 2.1.0 --regen gen_fields,gen_classes,gen_reflection`: PASS, check.py
  `O 96405 -> 96405 (+0); O 96405, m 567, M 342, W 1`. It passed before and after, and no status changed.
- Headers: three regenerated (CTunable, CSamusMovementState::CParams, CCharClassTweakActionBaseTrack); none
  lost.
- `equiv_test.py --prune --write`: 0 rows taken out
- `documented_unknowns.py --check`: 10 rows, each agreeing
- `decl_check.py --strict --base origin/main`: pass
- `struct_check.py --base origin/main`: pass
- `fakematch.py --unset --strict`: no new finding

`refl_families.py --census`: unchanged from #1019 (declared 7,562, open 3,018, functions 80, undeclared 11,560,
other 3,870). The three classes' reflection functions were not counted open through these members.

**Lay out CCharClassAIComponent: property storage, parsed flag words, damage masks and refl_Construct's defaults (#1019, 2026-12-06).**

Lays out the rest of CCharClassAIComponent (0x500 bytes) with 115 rows of `data/class_members.csv`. The header
it generates has no padding left. This is stacked on #1017, which regenerated `data/reflection_fields.csv` with
the class's 121 fixed-offset fields and 21 properties; until #1017 merges, the diff against `main` includes it.

- **The storage of the 21 offset-less properties**, named as the properties are. Each property's getter
  invoker (fn_7100415b48 to fn_71004167c0, registered by refl_AddFields, fn_7100408c20) reads that member.
  The members are:
  - fShortDistance and fLongDistance at 0xbc and 0xc0
  - bSuspendIfNotInFrustum and eInFrustumMode at 0xc6 and 0xc8
  - bUseElectricAreaAttackFX and fElectricAreaAttackMaxDist at 0x138 and 0x13c
  - the melee camera's five, at 0x141 to 0x14c
  - bMeleeBigAIReaction and bAllowMultipleMeleeHits at 0x19b and 0x19c
  - the five navmesh ids at 0x1f0, 0x200, 0x210, 0x220 and 0x230
  - fVisitedNavMeshEdgesDistance at 0x23c
  - the two invulnerable-damage-mask ids at 0x440 and 0x448
- **The words parsed from those ids** (names inferred, each noted as such):
  - `navigation_modes` (0x1f8), `environment_types` (0x208), `forbidden_navigate_over_types` (0x218) and
    `forbidden_navigate_inside_types` (0x228). Each is the bit set its id's setter (fn_71004145a8,
    fn_71004146b4, fn_71004147c0, fn_71004148cc) parses from the id's text.
  - `default_invulnerable_damage_mask` and `armored_invulnerable_damage_mask` (0x450 and 0x454). The two
    setter invokers (fn_71004166b8, fn_7100416804) store there the damage bits fn_7100414070 parses.
    fn_7100414010 tests a damage's flags against one of them.
- **What the initialisation step fn_7100413ef8 sets** (names inferred):
  - `dynamic_smart_link_rules` and `dynamic_navigation_rules` (0x1d0 and 0x1e0, `void*`): what the navmesh
    manager's registry holds for sDynamicSmartLinkRulesFile and sDynamicNavigationRulesFile.
  - `start_max_dist_for_target_detection_sq` and `end_max_dist_for_target_detection_sq` (0x378 and 0x37c):
    the squares of the two detection distances.
- **refl_Construct's defaults** (fn_7100413084, matched): the init of every member it sets, reflected or not.
  For example: the chase distances, 50/70/15/50; `sCrazyEndAnim` "crazyend"; the melee camera distances,
  1400 and 1300; the cleared block 0x4b0 to 0x4d6 with the two SDeathImpactDisplacement defaults. The members
  it sets that nothing else explains stay placeholders; see below.

The three perception rule sets at 0x248, 0x2a8 and 0x308 are reflected members (#1017), laid out by
`include/game/CPerceptionRuleSetLayout.h` (#1012). ICharClassFXCreateAndLinkEvent, released by the same
regeneration, has no padding left after #1017, so this pull request adds nothing for it.

### What stays a placeholder, and what it gates

These are typed and initialised as refl_Construct sets them, but no reader was read:

- `field_0x80` (a CRntString, built empty)
- the scalars `field_0xb0`, `0xb4`, `0xb8`, `0xc4`, `0xcc`, `0xd0`, `0xd4` (0.16), `0xd8`, `0xe8`,
  `0x15c` (3), `0x160`, `0x164`, `0x170`, `0x199`, `0x19a`, `0x1a0`, `0x1c0`, `0x39c` (2.0), `0x3a0`,
  `0x3a1`, `0x3ac` (2 pi), `0x409`, `0x48a`, `0x4dc`, `0x4e0` (0.8) and `0x4f0`
- `field_0x238`: the word after sNavMeshGlobalSmartLinkTypes. It sits where the other ids' parsed words do,
  but no setter storing it was read.

Naming each needs its readers in the AI units, which read the definition through the component. These
placeholders gate the 84 functions the census counts through CCharClassBehaviorTreeAIComponent (and the
class's other subclasses). The two pointers' pointee types wait on the navmesh registry (fn_7100ec0d20).

### Checks

- `verify.py --version 2.1.0 --regen gen_fields,gen_classes,gen_reflection`: PASS, check.py
  `O 96405 -> 96405 (+0); O 96405, m 567, M 342, W 1`. It passed before and after.
- No status changed.
- Headers: 1178 before and after. Only `CCharClassAIComponent.h` changed, and its subclasses keep theirs.
- `equiv_test.py --prune --write`: 0 rows taken out
- `documented_unknowns.py --check`: pass
- `decl_check.py --strict --base origin/main`: pass
- `struct_check.py --base origin/main`: pass

`refl_families.py --census`: no change from #1017 (declared 7,562, open 3,018, functions 80, undeclared 11,560,
other 3,870). The 84 functions it counts through CCharClassBehaviorTreeAIComponent stay open. They are now gated
by the remaining placeholder fields (the first counted is `field_0x15c`), where #1017 left them gated by
`pad_0x138`.

**verify.py runs gen_fields; gen_fields reads the typed field forms; CCharClassAIComponent and ICharClassFXCreateAndLinkEvent gain their reflected members (#1017, 2026-12-06).**

`tools/verify.py` gains a `gen_fields` step, so `data/reflection_fields.csv` is regenerated the way every other
generated output is (`--regen gen_fields`). This PR also makes that first regeneration, which lays out
CCharClassAIComponent and ICharClassFXCreateAndLinkEvent from the readers added in #1010, #1012 and #1013.

- **`tools/verify.py`**:
  - `gen_fields` is in `GENERATORS` after `gen_class_getters` and before `gen_classes`, which reads the CSV.
    It is called with `--version`, like the others.
  - Without `--regen gen_classes`, the `gen_classes.py --check` step runs after `gen_fields` when that runs,
    so the headers are checked against the members just written.
  - The help text is updated. `docs/commands.md` is unchanged (`gen_commands.py --check`: current).
- **`tools/gen_fields.py`** reads the typed forms that `src/reflection/` now uses for a field's type:
  - `&base::reflection::TypeObject<T>::object`
  - `&base::reflection::PrimitiveType<T>::Get()`
  - `base::reflection::PointerType<T>::Get()`

  Each is named T, including a T with commas inside its template arguments.

  Why this was needed: since the CSV was last written, gen_reflection had moved those sources from addresses
  to these forms. The first regeneration without the fix turned 237 types into raw expressions, dropped 5
  dictionary-typed rows and removed four headers (CCharClassDoorGrapplePointComponent,
  CCharClassGrabComponent, CShowPopUpCompositionLogicAction, animtree::CBoneFilterNodeDef). That output was
  discarded, not committed.
- **Tests:**
  - `test_verify`: gen_fields runs before gen_classes; with gen_fields alone, the header check comes after it.
  - `test_gen_fields`: the typed forms, commas in template arguments included.

### The regenerated CSV

Rows went from 6087 to 6246, and classes from 1135 to 1137.

- **Added:**
  - CCharClassAIComponent: 142 rows, which are 121 fields at fixed offsets and 21 properties.
  - ICharClassFXCreateAndLinkEvent: 17 rows.
- **Removed:** none.
- **Changed:** one row's type spelling. CGameBlackboard's property `dctDeltaValues` loses the spaces inside
  its template brackets.
- **Held back:** CExplosionGfx's rows stay out. The guard from #1010/#1013 holds a hand-written class until every
  member type is spelled, and CExplosionGfx has a hand-written layout header in any case. Also held (named
  in #1013): CTunableBossRushManager, CCharClassCooldownXBossLavaDropsAttack, CChozoCommanderAIComponent,
  CCutsceneComponent, CDaivoAIComponent.

### Headers

`include/reflected/` has 1178 headers before and after: none lost, none gained.

- `CCharClassAIComponent.h` gains its 142 reflected members, including the three perception rule sets at
  +0x248/+0x2a8/+0x308 and the two SDeathImpactDisplacement defaults. Its 13 subclasses keep their headers.
- `ICharClassFXCreateAndLinkEvent.h` gains its 17. It has no padding left.

### Checks

- `verify.py --version 2.1.0 --regen gen_fields,gen_classes,gen_reflection`: PASS, check.py
  `O 96405 -> 96405 (+0); O 96405, m 567, M 342, W 1`
- `equiv_test.py --prune --write`: 0 rows taken out
- `documented_unknowns.py --check`: pass
- `gen_commands.py --check`: current
- unittest `test_verify` and `test_gen_fields`: pass

`refl_families.py --census`, in functions, before (main after #1012) and after:

| Sub-family | Before | After |
|---|---|---|
| declared | 7,523 (19.70% of the family's bytes) | 7,562 (19.80%) |
| open | 3,057 | 3,018 |
| functions | 80 | 80 |
| undeclared | 11,560 | 11,560 |
| other | 3,870 | 3,870 |

CCharClassAIComponent's remaining padding (first at 0x138 in the census) is the next pull request.

**Bring the blend-time descriptions and masks in line with bone_mask_id (#1018, 2026-12-06).**

This finishes #1016 by bringing the remaining text in line with `bone_mask_id` and `GameBBPropDef`. Until #1016 merges, this pull request's diff includes its commits.

- **The descriptions of `g_action_blend_time_default` (0x710164b958) and `g_action_blend_time_zero` (0x710164b968)** in `data/global_names.csv` said "key -1". They now say the time has no bone mask (`kNoBoneMask`). I rewrote them with `tools/rename_global.py`, keeping the same names; the tool reported 0 uses changed.
- **Three sources** wrote the mask as `~0ull`, `(u64)-1` or `static_cast<u64>(-1)` in `ActionBlendTime{...}` initialisers. They now use `kNoBoneMask`:
  - `CAnimationComponent_Tracks_ovb0009.cpp` (two places)
  - `CParams_ShootPose_l9a0c80.cpp`
  - `CParams_ShootPose_l9aadf4.cpp`
- **`docs/reviews/2026-12-01/followups.md`** now names `GameBBPropDef`, which was `UnkIdSource`.

I left `docs/JOURNAL.md` alone. No other comment in `src/`, `include/` or `docs/` calls the word a key or uses the old type name.

Checks:
- `check.py --version 2.1.0` before and after: `97315 functions in src/: O 96405, m 567, M 342, W 1`, 0 relocation mismatches.
- `rename.py --check`: 0 problems.
- `rename_global.py --check`: 0 problems.

**Name ActionBlendTime's bone mask and the blackboard property definition (#1016, 2026-12-06).**

This settles the two placeholders that #1014 and #1015 exposed: `ActionBlendTime::field_0x0` and `UnkIdSource`. Between them they kept 227 reflection functions out of `reflection-declared`. The branch is cut from #1015's tip, so until #1014 and #1015 merge, its diff shows their commits too.

**`ActionBlendTime::field_0x0` is now `bone_mask_id`** (an inferred name), and `kNoBoneMask` names the -1 that every writer stores. The name rests on what reads the word:
- `fn_7100c9619c` passes a track record's word, with the time's value and unit, to slot 0x40 of the skeleton transformer.
- The transformer is the object at the owner's +0x18. Its `CAnimationBlendSkeletonTransformer` type is checked on the same path.
- `vtables.py` family 437 slot 8 has two implementations. `CAnimationSkeletonTransformer`'s ignores the word. `CAnimationBlendSkeletonTransformer`'s (`fn_71000038f8`), for any value other than -1, looks it up as a 64-bit key in its skeleton's table of masks (`fn_7100199ef4`). It keeps the per-bone byte array it finds, at +0xf0 with the count at +0xf8.
- The blend step (`fn_7100003afc`) then blends only the bones whose byte is 1.
- `engine::render::anim::CSkeletalAnimTree`, the other reflected `ISkeletonTransformer`, has an 8-slot table with no slot 0x40.
- The Ghidra call export shows `fn_71000038f8` as the only caller of `fn_7100199ef4`.
- The callers of `fn_7100c9619c` are `fn_7100c95f74` (the default global), `fn_7100c96870` and `fn_7100c97038` (literal -1), and `fn_7100c97324` (the request handler's own record, -1).
- The request handler `fn_710070dffc` does not read a request's word.
- Every writer in `src/` and `drafts/` stores -1, directly or through the two default globals, so the game always blends every bone.
- mercury-engine-data-structures names nothing here.

What the search could miss:
- Calls to slot 0x40 that do not go through `fn_7100c9619c`, because the export has no indirect calls.
- Functions in no source, draft or lifted file that copy or write a record.

The transformers' `index` parameter is renamed `bone_mask_id` to match.

**`UnkIdSource` is now `GameBBPropDef`** (an inferred name: the definition a `CGameBBPropID` names). The objects are the named property statics that the units' static initialisers build (`UnkPropertyEx<>`). Each has a property name ("ITEM_MAX_LIFE", "TotalPlayTime", ...), the reflected type of its value, and a word, and sits under a section id that the initialiser sets just before it ("MISSION_LOG", "CHOZO_ARCHIVES", "GALLERY", ...).

The slots were read in the property classes' vtables (0x7101a45fa0, 0x7101a8d840, and the item unit's 0x7101a97640 to 0x7101a977f8):
- vf_0x20: the section id
- vf_0x28: the name
- vf_0x30: the value's `CType`
- vf_0x38: the word
- vf_0x40: a hash of the four
- vf_0x10 and vf_0x18: the initialisers' two checks

The header declares the slots with these types and says what the name rests on. The type was renamed with Edit in 41 files (`src/`, `include/`, `drafts/`). A rename changes no code. `UnkQualifiedName` stays, so the header keeps its name.

Still placeholders:
- vf_0x0 to vf_0x18. Their roles are not established, and they gate nothing in the census.
- vf_0x38, typed but unnamed: the word's role is unknown.

Checks:
- `check.py --version 2.1.0` summary before and after: `97315 functions in src/: O 96405, m 567, M 342, W 1`, 0 relocation mismatches.
- `decl_check.py --strict --base origin/main` and `struct_check.py --base origin/main`: PASS.
- `drafts.py build-check --base HEAD`: 0 drafts broken.

Census:
- `reflection-declared` goes from 7,264 to 7,491 functions (878,520 to 896,124 bytes); `reflection-open` goes from 3,272 to 3,045.
- The 112 functions of the `CSamusMovementState::CParams` family and the 115 of the classes holding `PropertyBlackboardIds` move back.
- The first placeholder in reach is now `CWeaponMovement: pad_0x230` (218 functions), then `CCharClassAIComponent: pad_0x58` (94), `CCameraCtrl: pad_0x11` (68) and `CBaseTriggerComponent: pad_0x80` (56).

**Type PropertyBlackboardIds' dictionary and follow aliases in refl_families (#1015, 2026-12-06).**

Second of two pull requests that fix pieces the failed sampled read of `reflection-declared` named. It is based on #1014 (AnimTime enums), so until that merges its diff shows that pull request's commits too.

**PropertyBlackboardIds' dictionary is typed.** `include/base/reflection/PropertyBlackboardIds.h` now declares its ids as `base::global::CRntSmallDictionary<base::global::CStrId, CGameBBPropID>`, not as bare count, capacity, key and value fields. The layouts agree (size 0x38, the dictionary at 0x10; `static_assert`s added), and the grow helper the init already calls was written against `CRntSmallDictionary`. Users updated: `refl_InitPropertyBlackboardIds` in `include/base/reflection/UnkReflStatics.h`, `FindName` in `CMagnetSlidingBlockComponent_Restore_l91ec2c.cpp` (its `reinterpret_cast` is gone), and two drafts. Every object compiles to identical bytes (`objsame.py`: 689 objects, 0 changed); `drafts.py build-check`: 0 breaks.

**UnkIdSource stays a placeholder, its comment fixed.** No RTTI, string or reflection names it: `gameeditor::TPropertyId` is reflected, but nothing ties it to this type (its getters are used only by the reflection descriptors of one unit). The comment in `include/game/UnkGameBlackboard.h` now says that, and says that `CGameBBPropID`'s name comes from reflection and its layout from its reflected functions. There is no tool for renaming a type, so no rename was done by hand.

**refl_families follows aliases.** A `using` or `typedef` alias declared in a reached block (or a type nested in it) now counts as a declaration of that block and brings the types it names, so an alias such as `Value` leads to the type it stands for. The docstring rule says so; a new test is in `tools/tests/test_refl_families.py`.

Census of `reflection-declared`: 7,491 functions on `main` before #1014; 7,264 after #1014 and the typed dictionary (#1014 moved the 112 functions of the `CSamusMovementState::CParams` family to open through `ActionBlendTime::field_0x0`; the typed member moved 115, the classes holding `PropertyBlackboardIds` such as `CActivatableComponent`, `CEventPropComponent` and `CGrapplePointComponent`, to open through `CGameBBPropID: UnkIdSource`). The alias rule moves nothing further: 7,264 before and after, because the typed member already reaches `CGameBBPropID`. The rule is there for the next alias that is the only route to its type. These are moves to `reflection-open`, which the read wanted: the placeholders were in reach all along and are now seen.

Checks: `check.py --version 2.1.0` summary before and after: `97315 functions in src/: O 96405, m 567, M 342, W 1`, 0 relocation mismatches. Tool tests: 2,512 OK. `gen_commands.py --check`: current.

**Type the animation time enums; ActionBlendTime's unread word as field_0x0 (#1014, 2026-12-06).**

The sampled read of `reflection-declared` on 2026-12-06 (19 of 20) failed one function, CSamusAnalogAimMovementState::CParams::refl_AddAttributes, on `include/game/AnimTime.h`: the header declares `AnimTimeUnit` and `AnimTimeOrigin` but kept the members they describe as `s32`. This types them and fixes the one name the read called a judgement call.

- **Typed members.** `AnimTime::unit` is `AnimTimeUnit`; `AnimTimeRef::origin` and `AnimTimeRef::unit` are `AnimTimeOrigin` and `AnimTimeUnit`. Every source that writes them already used the enumerators except one: `CParams_Track_ovb0082.cpp` (fn_71009ac5f8) stored `1`, now `kAnimTimeSeconds`. Parameters and local layouts that carry these values follow: `fn_7100b8deec`'s target unit, `SetTimeRef`'s origin and unit in InitActionEnumStatics, and the time unit of the action record in `CAnimationComponent_ActionStarted_l17a620.cpp`. No value without an enumerator occurs in hand-written source (the `0x7fffffff` "no unit" of the default blend times lives only in the original's .rodata and already has `kAnimTimeNoUnit`).
- **`ActionBlendTime::key` is `field_0x0`.** Nothing showed it is a key. What the evidence shows, and how far I looked:
  - Writers: every hand-written writer stores -1 (fn_71006cd5c8, fn_71009ac5f8, fn_710117a620, both ShootPose requests, the two CAnimationComponent requests), and so do the two default blend times (0x710164b958, 0x710164b968).
  - The request path: CAnimationComponent_SendActionToTrack (0x7101177044) copies the whole 16 bytes into the record it hands to the track's handler fn_710070dffc; the handler reads the time's value and unit at +0x18/+0x1c of that record and never +0x10 (the word). It builds the track's own record, of the same (word, time) shape, with a literal -1 in the word.
  - The track's record: fn_7100c9619c passes that word, beside the time's value and unit, as an argument of slot 0x40 of the object at the track's +0x18. Its four callers (fn_7100c95f74, fn_7100c96870, fn_7100c97038, fn_7100c97324, from the direct-call graph) all give it -1 (a literal, or the default blend time). What the slot's implementations do with the word was not read, and that object's class is not identified.
  - Not done: a whole-binary scan for reads at offset 0 of any pointer that can be an ActionBlendTime; the search followed the request from its builders through the handler to the slot call, and stopped there.
  So the word is never read from a request, and where the same shape is read it is forwarded, always -1, to an unread virtual. The member is the placeholder `field_0x0` with that in its comment. It may qualify as a documented unknown; no row is added here.
- **Bytes.** No function's bytes changed: `tools/objsame.py` against the base finds every object identical but UnkAnimTime.cpp's, which differs in fn_7100b8deec's mangled name only (its parameter type); trymatch of each edited source gives the same results as before (fn_7100b8deec and fn_7100b8dff0 stay minor at the same figures). `tools/drafts.py build-check --base origin/main`: breaks 0 drafts.
- **Next read.** With `field_0x0` a placeholder (without a documented-unknown row), every function that reaches an ActionInsertRequest by value (CSamusMovementState::CParams and its derived CParams) is in `reflection-open` rather than `reflection-declared` until the word is documented or named.

check.py summary, before: `97315 functions in src/: O 96405, m 567, M 342, W 1`
after: `97315 functions in src/: O 96405, m 567, M 342, W 1` (no REGRESSION, DUPLICATE or RELOC line; 0 relocations mismatched)

**gen_fields: read getter-then-object field types, hold classes with an unread field (#1013, 2026-12-06).**

A follow-up to #1010 in `tools/gen_fields.py`. Its reading of the hand-written member-field functions missed one
form of field type and dropped those fields without saying so. This change reads that form, and it holds back
any class with a field the tool still cannot read.

- **The getter-then-object form.** Some hand-written sources write a field's type as a parenthesised comma
  expression: they call the type's getter, then name its type object. Examples are
  CTunableBossRushManager's `tSurvivalConfiguration` and debug-time fields (getters fn_7100db5c98 and
  fn_7100db6424), and the lava-drops definitions of CCharClassCooldownXBossLavaDropsAttack (getter
  fn_71004ab5ac). `FIELD` stopped at the comma inside, so it skipped these fields, and the class was read with a
  member missing. They are now read, and their type is the getter's call, as in the generated sources.
- **Partial reads are held back.** A new function, `unread`, counts a hand-written function's field calls and
  field lines and compares the count with the rows it read. Where fewer rows were read, the class is held back
  under the same rule as an unspelled member type, and named on its own line in the output. A partial read
  would otherwise lay the class out without the member, and gen_classes would put the next member over its
  bytes.

### Effect

The effect was measured with the guard against today's tree; `data/reflection_fields.csv` is not regenerated
here, as in #1010, because `tools/verify.py` has no `gen_fields` step.

- **CTunableBossRushManager** is now held, where #1010 would have given it 9 rows. Its two configuration types,
  CBossRushSurvivalConfiguration and CBossRushDebugTime, have no spelling yet.
- **Held classes:**
  - `CBossRushManager::CTunableBossRushManager`
  - `CCharClassAIComponent`
  - `CCharClassCooldownXBossLavaDropsAttack`
  - `CChozoCommanderAIComponent`
  - `CCutsceneComponent`
  - `CDaivoAIComponent`
  - `ICharClassFXCreateAndLinkEvent`

  #1012's spellings release CCharClassAIComponent and ICharClassFXCreateAndLinkEvent.
- **Rows gained:** only CExplosionGfx (17). It has no generated header, because a hand-written layout
  defines it.
- **Headers:** 1173 before and 1173 after; none lost, none gained.

Tests: `python -m unittest tools.tests.test_gen_fields`, 16 pass, two of them new: the getter-then-object form,
and a class with an unreadable field.

**Spell CCharClassAIComponent's member types: enums, perception rule sets, SDeathImpactDisplacement, two vectors (#1012, 2026-12-06).**

Spellings for the member types CCharClassAIComponent's hand-written member-field function (fn_7100408c20) lays
out and `tools/gen_classes.py` could not spell, plus the two of ICharClassFXCreateAndLinkEvent's: with them,
`tools/gen_fields.py`'s guard (the previous pull request) no longer holds either class back, so once
`data/reflection_fields.csv` is regenerated both keep their headers and gain their reflected members.

Rows of `data/class_member_types.csv`:

- **Eight reflected enums**, `ECutPathMode`, `ELOSMode`, `ELOSCheckLevel`, `EInFrustumMode`, `ENavigablePathType`,
  `EXpawnAngPolicy`, `EFXType` and `ELinkType` (the namespace-scope one, not `SLinkType::ELinkType`): 4 bytes, and
  the declaration column is the opaque declaration `enum class E : u32;`, written ahead of the class. That is the
  whole type as `src/reflection_types/` has it (gen_types.py's `enum_declaration`): no value of these enums is
  known, so there is no definition to share. An opaque declaration may be repeated, so unlike the flag sets
  (`FLAGSET_HEADERS`, a struct definition each) the enums need no shared header and `tools/gen_types.py` no change.
- **The three perception rule sets** (`CActivationPerceptionRuleSet`, `CStartDetectionPerceptionRuleSet`,
  `CExtendDetectionPerceptionRuleSet`, 0x60 bytes each), laid out by hand in the new
  `include/game/CPerceptionRuleSetLayout.h` with their root `CPerceptionRuleSet`. gen_classes cannot declare them:
  each subclass registers three members (`eOverridedInFrustumMode` at 0x30, `fInstantDetectionFrontDistance` and
  `fInstantDetectionBackDistance` at 0x44 and 0x48) inside the root's bytes, and its rule puts a subclass's members
  after its base's. The root's copy constructor (refl_CopyConstruct, fn_71002d14ec) copies all three with its own
  members, so the header gives them to the root, named as the subclasses register them. Every other member is the
  root's own registration; one byte at 0x39 that the copy constructor copies and nothing registers is `field_0x39`.
  The subclasses add no bytes; each has its own virtual table (the root's refl_Construct, fn_71002d14d8, and
  CActivationPerceptionRuleSet's, fn_71002d17c8, store different ones), and the AI component's constructor (fn_7100413084) stores the three subclasses' tables at
  +0x248, +0x2a8 and +0x308, where the fields are registered.
- **SDeathImpactDisplacement** (0x10 bytes, no virtual table: its four reflected floats start at 0), laid out by
  hand in the new `include/game/SDeathImpactDisplacementLayout.h` with the reflected names (fInitialSpeed,
  fMidSpeed, fTimeToMidSpeed, fEndSpeed). The AI component's member-field source defined its own copy with
  `field_0x..` names; it now includes this one (the two defaults are built as aggregates, as before).
- **Two collections**: `base::global::CRntVector<base::global::CStrId>` (tTrespassCollidersIds and
  tTrespassCollidersTags), through the new `include/base/global/StrIdVector.h`, which brings the array and its
  element; and `base::global::CRntVector<std::unique_ptr<CEnemyPreset>>` (tPresets), through the new
  `include/game/EnemyPresetVector.h` (`<memory>`, the array, and the preset's name).

### Headers

Regenerated with `tools/verify.py --regen gen_classes,gen_reflection`. No header is lost; five classes gain one,
because the new spellings were all their members lacked:

- `CCharClassDoorGrapplePointComponent` (`include/reflected/CCharClassDoorGrapplePointComponent.h`)
- `CCharClassFXCreateTrailEvent` and `CCharClassFXLinkEvent` (ELinkType, EFXType)
- `CShowPopUpCompositionLogicAction`
- `animtree::CBoneFilterNodeDef` (the CStrId vector)

`include/reflected/`: 1173 headers before, 1178 after. Their five sources under `src/reflection/` move to the
declared form. CCharClassAIComponent and ICharClassFXCreateAndLinkEvent themselves gain their members only when
`data/reflection_fields.csv` is regenerated with the previous pull request's `tools/gen_fields.py` (see that pull
request: `tools/verify.py` has no `gen_fields` step).

Checks: `verify.py --regen gen_classes,gen_reflection` PASS, check.py `O 96405 -> 96405 (+0); O 96405, m 567,
M 342, W 1`; `equiv_test.py --prune --write` 0 rows taken out; `documented_unknowns.py --check`,
`decl_check.py --strict --base origin/main`, `struct_check.py --base origin/main` pass.

`refl_families.py --census` (functions): declared 7,491 -> 7,523 (19.64% -> 19.70% of the family's bytes),
open 3,045 -> 3,057, functions 80 -> 80, undeclared 11,604 -> 11,560 (42.61% -> 42.38%), other 3,870 -> 3,870.

Stacked on #1010 (this branch contains it); the diff against `main` includes that pull request's commits until it
merges.

### What stays a placeholder

`CPerceptionRuleSet::field_0x39` (one byte, copied, never registered). The two hand-written layouts declare the
virtual table as the reflection calls it (getter in slot 0, destructor after it) and nothing else.

**Second 2026-12-06 reflection-declared read: fail, 19 of 20 (AnimTime's untyped unit and origin) (#1011, 2026-12-06).**

One row in `data/family_reads.csv`: a second sampled read of the **reflection-declared** sub-family on 2026-12-06,
after about 785 functions joined it through layout data alone (generator commit 0f47c30aa299, unchanged).
Sample: `tools/refl_families.py --sample reflection-declared --seed 2026120602`, 20 of 7,491 functions. The reader is an
independent subagent that wrote none of the code.

**Verdict: fail, 19 of 20 on the strict reading** (20 of 20 if an integer member fails only when a comment on that
member names its type; 20 if a member's type counts only where the function's code touches it; 5 of 20 with the
stricter calls counted).

**What failed and where.** One new shared type, `game/AnimTime.h`: `AnimTime::unit` and `AnimTimeRef::origin` /
`AnimTimeRef::unit` are `s32` (include/game/AnimTime.h:19-22, 38-42) although the same header declares
`enum AnimTimeUnit : s32` and `enum AnimTimeOrigin : s32` (10-15, 27-31) for exactly those values and its comments
describe the members in their terms. It fails `CSamusAnalogAimMovementState::CParams::refl_AddAttributes` through its
base `CSamusMovementState::CParams::request`, an `ActionInsertRequest` held by value, and so reaches every
CSamusMovementState::CParams class. **Fix:** type the three members with the two enums (same underlying type, no layout
or code change).

**The 19 passes:** 6 refl_AddFields, 5 refl_AddAttributes, 3 refl_Hash, 2 refl_Equals, 2 refl_Destroy, 1 refl_TypeOf,
1 refl_GetClass, 1 refl_MoveAssign, of timeline events and tracks, two component definitions (one under
CCharClassBaseTriggerComponent) and a behaviour-tree action with a CRntString member.

**Documented unknowns.** 15 of the 20 reach one (IAllocator's five slots, CVariable/CFunction rows, 3 reach
CActorComponentDef::field_0x21, 1 CCharClassBaseTriggerComponent::field_0x58); each has its comment and none fails a
function. The reached rows' evidence supports them. Two notes: CVariable::field_0xa9's single writer hints at a role;
CTunable::field_0x20 (not reached) is set right after the registry applies a tunable's defaults, which is a meaning, so
its row shows "no reader" rather than "nothing gives it a meaning".

**Close calls, not counted:** `ActionBlendTime::key`, a u64 nothing reads and every writer sets to -1, named as if
understood (a documented-unknown candidate); `CSamusMovementState::CParams::offset_mode`, a u32 with listed values and no
enum anywhere; StringPoolStorage's aligned storage; CPointerType's SlotFn accessors; CRntString's default constructor
leaving `owns_allocator` unset, faithfully and with a comment.

**Spot-checks outside the sample (not in the verdict).** `CEventPropComponent`, `CActivatableComponent` and
`CGrapplePointComponent` hold `base::reflection::PropertyBlackboardIds`, whose `using Value = CGameBBPropID` brings
`game/UnkGameBlackboard.h`'s `UnkIdSource* source` and a header comment that still calls the names and layout
placeholders, and whose members write out `CRntSmallDictionary<CStrId, CGameBBPropID>`'s layout by hand. A strict reader
fails their functions, but `tools/refl_families.py --why` puts `CEventPropComponent::refl_Equals` in
reflection-declared: the rule does not follow an alias inside a reached block. **Fix:** make the tail a
`CRntSmallDictionary<base::global::CStrId, CGameBBPropID>`, name UnkIdSource, refresh that comment, and have the rule
follow `using` aliases in a reached block. `CAnimTreeElement`, `CCharClassTweakActionBaseTrack` and `CTunable` would
pass; `CCharClassGrabComponent`'s `pad_0x58` would fail (it is outside reflection-declared already).

**Reusable:** new shared value types joined the family without a read of their own. A quick check of each new
`include/game/` type that a reflected class holds by value (enums declared but unused, aliases to Unk types) would
have caught both pieces above before a sample did.

**gen_fields.py reads hand-written member-field functions, holding a class back until its member types are spelled (#1010, 2026-12-06).**

`tools/gen_fields.py` reads the member-field functions that hand-written sources define, for classes the generated
reflection sources register no field of (brought over from the parked `claude/genfields-handwritten-20261206b`,
commit 3b8c99acf, and finished here):

- A hand-written `void fn_<addr>(CClass* cls)` whose address `data/functions/` names `<class>::refl_AddFields` is
  read in both forms: the long `AddReflectedField(...)` calls and the readable form's field macros
  (`DREAD_REFLECTED_FIELD` and the rest), so a function that mixes them (ICharClassFXCreateAndLinkEvent's) is read
  whole. A call split over two lines is read too (the field pattern allows any space after the name).
- Type expressions are turned into what the generated sources write: `ValueType<T>()` as the getter
  `tools/refl_attrs.py` spells T with (by the full name or its last part, so `ValueType<CFilePathStrId>()` is read),
  `&TypeObject<E>::object` and its cast to `CType*` as the enum's name, `TypeOf(g_unk_<addr>)` as `&g_unk_<addr>`
  (named from the dump with `--version`, as the generated rows are).
- **The guard.** A hand-written class with a member at an offset whose type `tools/gen_classes.py` cannot spell yet
  (no row in `data/class_member_types.csv`) is held back: its rows stay out of `data/reflection_fields.csv` and the
  run prints the held classes. Without it, CCharClassAIComponent (tPresets, the three perception rule sets, four
  enums, SDeathImpactDisplacement) and ICharClassFXCreateAndLinkEvent (EFXType, ELinkType) would lose the headers
  they have today, and with them 16 subclasses (13 AI components, four FX events): 1173 headers would become 1155.
  With the guard, none is lost. The next pull request spells those types, which releases both classes.

Tests: `tools/tests/test_gen_fields.py` gains the mixed form, the cast, the short `ValueType` spelling, a call over
two lines, `TypeOf`, and the guard (a property's type is not laid out; an unknown type at an offset holds the class).

### What the table would gain

Read against the current tree with the dump (a read-only run of the functions, not the generator):

| class | rows | header |
|---|---|---|
| CBossRushManager::CTunableBossRushManager | 9 (src/game_s7/fn_7100db69a8.cpp) | has one; gains its nine members |
| CExplosionGfx | 17 (src/game/CExplosionGfx/fn_7100ddf434.cpp) | none: a hand-written source defines a type of its name (game/CExplosionGfxLayout.h) |
| held: CCharClassAIComponent, ICharClassFXCreateAndLinkEvent, CCharClassCooldownXBossLavaDropsAttack, CCutsceneComponent, CChozoCommanderAIComponent, CDaivoAIComponent | | a member type is not spelled yet |

No header under `include/reflected/` is lost (1173 before and after).

### Not regenerated here

`data/reflection_fields.csv` is not regenerated in this pull request: `tools/verify.py --regen` does not offer
`gen_fields` (its GENERATORS list stops at the eight generators that write sources), and a standalone generator run
is not this worker's to make. The table is regenerated with `python tools/gen_fields.py --version 2.1.0`, then
`python tools/verify.py --version 2.1.0 --regen gen_classes,gen_reflection`.

**Fold local copies of AnimTimeRef and ActionBlendTime (Swifter, unit 1176) (#1009, 2026-12-06).**

Folds the local copies of #1007's types into `AnimTimeRef` and `ActionBlendTime` (`include/game/AnimTime.h`), where the matched function keeps its match.

- **fn_71006cd5c8 (CSwifterAIComponent's unit):** `UnkSendBlend_l6cd5c8` `{s64 id; f32 weight; u32 flags}` was an `ActionBlendTime`: key -1, 0.6, unit seconds. `UnkSendDelay_l6cd5c8` `{u64; f32 delay}` was an `AnimTimeRef`: absolute, frames, the random value. Both are typed now. The file comment had called the random value a delay of up to 6 seconds; it now says it is the start frame (up to 6). Still matches.
- **fn_710077045c and fn_71007727f0 (unit 1176):** `UnkEnergyRange_b0230` `{u64 0; u32 0x40000000}` was an `AnimTimeRef` starting at absolute frame 2.0. Both now store it by field. All 18 functions of the file still match.
- **`include/game/UnkTrackBlend_ovb0082.h`** (`{u32 a, b, c}`) is deleted.
  - No source used it. One draft did: fn_71009a8ba4. That draft's request now holds `ActionBlendTime time` and `AnimTimeRef start`, copied from the two default globals without casts.

**Tried and left:**
- **fn_7100992c0c (`CParams_EndSlide_l992c0c.cpp`).** It builds an `ActionInsertRequest`-shaped request field by field. It copies the default time as two 64-bit words and the default start as a 64-bit word plus a 32-bit word. Typing the locals and members as `ActionBlendTime`/`AnimTimeRef` makes the copies go through the stack (frame 0xe0 instead of 0xd0) and loses the match. It keeps its word-level local structs.
- **Drafts not folded:**
  - `UnkTrackTime_ovb0021`/`UnkTrackBlend_ovb0021` and their copies in eight movement-state CParams drafts.
  - `UnkBlendDesc_l45332c` (fn_710045332c).
  - The local struct in fn_710077b638.
  - They do not count, and each would need its own build-check pass.

**Gates:**
- `verify.py --regen gen_classes` PASS (`check.py --update`: O 96405 -> 96405; regressions 0).
- `equiv_test.py --prune --write`: 0 of 895 pruned.
- `documented_unknowns.py --check`: 11 rows agree.
- `struct_check.py --base origin/main` PASS.
- `decl_check.py --strict --base origin/main` PASS (no change).
- `drafts.py build-check --base origin/main`: 2,065 of 2,104, 0 broken.
  - The first run caught fn_71009a8ba4 including the deleted header; it was fixed as described above.

**Census:** `reflection-declared` 7,491 -> 7,491, `reflection-open` 3,045 -> 3,045 (none of the folded functions is in a reflection family).

**Name the action blend time and start preset globals (unit 1730) (#1008, 2026-12-06).**

Names the ten globals of unit 1730 that hold the blend time and start presets of an action request, all through `tools/rename_global.py`. The names are inferred and plainly descriptive; the evidence for each is its note in `data/global_names.csv`. No code changes beyond the names.

The two `ActionBlendTime` defaults (key -1, no unit):
- 0x710164b958 `g_action_blend_time_default` (-1.0): `ActionInsertRequest`'s default time. A negative time makes the track handler fn_710070dffc use the action's own blend time.
- 0x710164b968 `g_action_blend_time_zero` (0.0): the time that most direct `CAnimationComponent_SendActionToTrack` callers pass and the movement states' fall requests store.

The eight `AnimTimeRef` presets that InitActionEnumStatics (0x7100b8e430) writes:
- 0x7172769740 `g_anim_time_ref_start`: absolute, frames, 0.0. `ActionInsertRequest`'s default start.
- 0x717276974c `g_anim_time_ref_end`: absolute, fraction, 1.0.
- 0x7172769758, 0x7172769764 and 0x7172769770 `g_anim_time_ref_from_player_{frames,seconds,fraction}`.
- 0x717276977c, 0x7172769788 and 0x7172769794 `g_anim_time_ref_to_end_{frames,seconds,fraction}`.

The initialiser's two `AnimTime` statics:
- 0x7172769730 `g_anim_time_zero` (0, frames).
- 0x7172769738 `g_anim_time_whole` (1.0, fraction).

The rename touched about 1,200 uses across src, include and drafts. `include/game/UnkTU1730.h` now says the names are inferred.

The `data/names.csv` note of CAnimationComponent_SendActionToTrackByHash (0x71011773e4) said "time (UnkS16), blend (UnkS12)". It now reads "blend time (ActionBlendTime), start (AnimTimeRef)". The note was updated through `tools/rename.py ... --record-only` with the same name and the new reason, which the tool accepts.

**Census** (`refl_families --census`):
- `reflection-declared` 7,379 -> 7,491 (+112).
- `reflection-open` 3,157 -> 3,045 (-112).
- The 112 functions that #1007 left stopping at `ActionInsertRequest: g_unk_710164b958` are released.

**Gates:**
- `verify.py --regen gen_classes` PASS. `check.py --update`: O 96405 -> 96405; regressions 0.
- `rename_global.py --check`: 23 names, 0 problems.
- `rename.py --check`: 1,835 names, 0 problems.
- `equiv_test.py --prune --write`: 0 of 895 pruned.
- `documented_unknowns.py --check`: 11 rows agree.
- `struct_check.py --base origin/main` PASS.
- `decl_check.py --strict --base origin/main` PASS (no change).
- `drafts.py build-check --base origin/main`: 2,065 of 2,104 build, 0 broken.

**Name ActionInsertRequest's time and start: ActionBlendTime, AnimTimeRef and AnimTime (#1007, 2026-12-06).**

Names the two placeholder parts of `ActionInsertRequest` and the time inside one of them. Nothing sourced names them: no reflection type, RTTI or string, and mercury-engine-data-structures has no type for them (its `base::curves::ETimeType` is unrelated). The reflected track classes have only the float properties that fill them (`fBlendTime`, `fToFrame`, `iFrame`, `fInitialFrame`). So the names are inferred, plainly descriptive and without the `C` prefix, with the evidence in the new header `include/game/AnimTime.h`, which declares each once:

- **`AnimTime`** `{f32 value; s32 unit;}`, was `UnkAnimTime_ovb0009` and the local `UnkAnimTime` of `src/game/UnkAnimTime.cpp`. The units are `AnimTimeUnit`: frames 0, seconds 1, a fraction of the whole 2, none 0x7fffffff. fn_7100b8deec converts between them.
- **`AnimTimeRef`** `{s32 origin; s32 unit; f32 value;}`, the request's start. It was `UnkTrackBlend` (packed `{u64 kind; f32 value}`), `UnkS12` (`{u32 a, b, c}`), `UnkDesc_SpitSend` (`UnkTU1730.h` and the static initialiser's packed copy) and `UnkAnimTimeRef` (`UnkAnimTime.cpp`). All have the same 12 bytes at 4-byte alignment.
  - The origins are `AnimTimeOrigin`: absolute 0, from the playing animation's position 1, from that position to the end 2. fn_7100b8dff0 resolves each to seconds.
  - InitActionEnumStatics (0x7100b8e430) writes the eight presets (each origin with each unit), 0x7172769740 to 0x7172769794.
  - CCharClassTweakActionBaseTrack's filler (0x7100d2c654) stores `fToFrame` as an absolute frame count. CCharClassToStateTrack's filler (0x7100d2a9bc) stores `iFrame` that way, or the "from player" preset in frames or as a fraction for `eMaintainFrameMode` Frame and Pct.
  - fn_7101176214 builds one from `CCharClassAnimationComponent::fInitialFrame` (+0x78, now typed f32 in its view).
- **`ActionBlendTime`** `{u64 key; AnimTime time;}`, was `UnkS16`: the request's blend time.
  - Both fillers store `fBlendTime` here in seconds when it is not negative, with the key -1.
  - The defaults 0x710164b958 and 0x710164b968 are key -1, no unit, and -1.0 or 0.0.
  - The track's request handler fn_710070dffc uses the time when it is not negative, else the action's own. It does not read the key, and every writer found stores -1 there; the member keeps the name `key`.

**Told apart from unrelated 16-byte things:** every `UnkS16` in `src/` and `include/` was this value: a member of a request, a parameter of fn_7101177044 and its wrappers, or a cast of one of the two default globals. In `drafts/`, a local `UnkDesc_SpitSend` in fn_710098f028 was `{u64, u64}` cast from 0x710164b958, so it became `ActionBlendTime`. Nothing named `UnkS16` was another type.

**Globals:** `include/game/UnkTU1730.h` now declares 0x710164b958 and 0x710164b968 as `ActionBlendTime` (they were declared `UnkDesc_SpitSend`, the 12-byte type) and the eight presets as `AnimTimeRef`. The three that only the static initialiser declared moved there. The `reinterpret_cast`s on these globals are gone, `ActionInsertRequest::DefaultTime`/`DefaultStart` included.

**Files:** `UnkS16.h`, `UnkS12.h` and `UnkAnimTime_ovb0009.h` are deleted. The local copies in `fn_7101176214.cpp`, `UnkAnimTime.cpp` and the static initialiser are dropped, as are eleven unused forward declarations.
- The static initialiser sets the presets by field (`SetTimeRef(ref, origin, unit)`), not as a combined 64-bit word.
- Its two 8-byte statics 0x7172769730 and 0x7172769738 are `AnimTime` {0, frames} and {1, fraction}.
- 41 drafts were edited to match.

**Left for later:** the same layouts under other local names: `UnkTrackBlend_ovb0082.h`, `UnkSlideBlend_l992c0c`, `UnkSendBlend_l6cd5c8`, and in drafts `UnkTrackTime_ovb0021`/`UnkTrackBlend_ovb0021` and their copies, `UnkEnergyRange_b0230` and `UnkBlendDesc_l45332c`. Also the `data/names.csv` note of CAnimationComponent_SendActionToTrackByHash, which still says "(UnkS16)" and "(UnkS12)" and is not hand-edited.

**A matching finding (reusable):** nine matched functions pick one of two start presets for `CAnimationComponent_SendActionToTrack`, whose start parameter is `const void*`. They lost their match once the presets had a complete type. With `cond ? &preset_a : &preset_b` on typed pointers, Clang 9 schedules the select after the mask's static guard instead of before it. A typed local chosen by an `if` statement (`const AnimTimeRef* start = &absolute; if (...) start = &other;`) brings back the original order. No untyped pointer or barrier is needed. The functions:
- the EmmyValve sends and request (fn_71007b3050, fn_71007b358c, fn_71007b3900);
- CSensorDoorComponent (fn_71007b877c, fn_71007b8adc);
- unit 1376's door opening (fn_71008d8190);
- CWeightActivatedPlatformSmartObjectComponent's raise and reset (fn_7100a0b154, fn_7100a0bbf0);
- CFireComponent (fn_7100831aa0), whose condition is a member rather than a call. It matches only with both arms written out (`if (...) start = &a; else start = &b;`). The default-then-override form, the ternary, a hoisted `bool` and a reference all miss.

The same ternary on incomplete types (the old forward-declared `UnkDesc_SpitSend`) had matched.

**Gates:**
- `verify.py --regen gen_classes` PASS (`check.py --update`: O 96405 -> 96405 (+0); O 96405, m 567, M 342, W 1; regressions 0).
- `equiv_test.py --prune --write` pruned 0 of 895.
- `documented_unknowns.py --check`: 11 rows agree.
- `struct_check.py --base origin/main` PASS (multiply defined names 237 -> 234).
- `decl_check.py --strict --base origin/main` PASS (no change).
- `drafts.py build-check --base origin/main`: 2,065 of 2,104 build, 0 broken, 0 repaired.

**Census** (`refl_families --census`, on top of #1006): `reflection-declared` 7,379 -> 7,379, `reflection-open` 3,157 -> 3,157. The 112 functions that stopped at `ActionInsertRequest: UnkS16` now stop at `ActionInsertRequest: g_unk_710164b958`, the default blend time global that `DefaultTime()` names. Naming it, and the other preset globals, with `tools/rename_global.py` is the next step. That rename alone touches 538 uses in 365 files, so it is left to its own pull request.

**Lay out CSamusMovementState::CParams's request and offset (#1006, 2026-12-06).**

Lays out `CSamusMovementState::CParams` (its `pad_0x8` placeholder, 0x8 to 0x48), now that #999 put `ActionInsertRequest` in `include/game/ActionInsertRequest.h`. The branch merges `origin/main` (with #999) on top of #1004. One new type spelling, `ActionInsertRequest`, in `data/class_member_types.csv`; the header is regenerated through `verify.py --regen gen_classes`.

| offset | type | name | evidence |
|---|---|---|---|
| 0x8 | `ActionInsertRequest` | `request` | the derived parameters' constructors (`CSamusAirMovementState::CParams`'s fn_710098db28, and those inlined in fn_71009b0d24, fn_71009b2170 and fn_71009968ec) build the default request here; fn_71009b0580 (`CSamusMovementState_CopyBlockUnlessIdUnset`) copies a request in unless its action is -1; fn_71009b2170 has the animation track fill it (the track's slot 0x18) or picks its action and flags itself, then passes the parameters to the state machine (fn_710098ae04) |
| 0x38 | `u32` | `offset_mode` | the constructors set it to 3; `CSamusMovementState_ApplyOffsetToTarget` (fn_71009b05c0, called once by fn_71009b0d24 with the state's parameters at +0x150) applies the offset as given when it is 1, adds the target's position (+0x1d8) to it first when it is 2, and does nothing for any other value |
| 0x3c | `base::math::CVector3D` | `offset` | the constructors clear it (an 8-byte store at 0x3c, a 4-byte one at 0x44); fn_71009b05c0 skips it when it is within 0.001 of zero on every axis, else passes it (or position plus it) to fn_71010d08d4 |

The brief expected a word at 0x3c and a separate `u32` at 0x44. fn_71009b05c0 reads 0x3c, 0x40 and 0x44 as the three floats of one vector, so they become one `CVector3D`. All three names are inferred. `CSamusHangMovementState::CParams` (0xa0) and `CSamusMagnetGloveMovementState::CParams` (0xa8) keep their own `pad_0x48`; they were not part of this pass.

**Census** (`refl_families --census`, on top of #1004 and origin/main): `reflection-declared` 7,379 -> 7,379 (+0), `reflection-open` 3,157 -> 3,157. The 128 functions that `CParams: pad_0x48, pad_0x8` held now stop one level down: 112 of them (9,800 bytes) at `ActionInsertRequest: UnkS16`, the type of the request's `time` member, which keeps its placeholder name. Naming `UnkS16` (and `UnkTrackBlend`) is what releases them.

**Gates:** `verify.py --regen gen_classes` PASS (`check.py --update`: O 96405 -> 96405 (+0); O 96405, m 567, M 342, W 1); `struct_check.py --base origin/main` PASS (0 names with more different definitions); `decl_check.py --strict --base origin/main` PASS (none new); `equiv_test.py --prune --write` pruned 0 of 895; `documented_unknowns.py --check`: 11 rows agree.

**Local views left:** the sources that construct a derived class's parameters inline still use their own structs with the base's layout and the derived vtable: `CParams_Ctor_l98db28.cpp` (`UnkAirMessage_l98db28`), `CParams_Update_l9b0d24.cpp` (`UnkGrappleParams_l9b0d24`), `CParams_FallRequest_l9b2170.cpp` (`UnkMoveRequest_l9b2170`), `CParams_Leave_l9968ec.cpp`, `CParams_Slide_ovb0004.cpp` and `CParams_Request_ovb0131.cpp`. Each sets a derived vtable by hand, which the reflected class cannot do without a derived constructor; they stay views for now.

**Moved onto the class:** `CSamusMovementState_ApplyOffsetToTarget` (fn_71009b05c0, `src/game/CSamusMovementState/CParams/CParams_Movement_ovb0105.cpp`) now takes `CSamusMovementState::CParams*` and reads `offset_mode` and `offset`, and its local `UnkSamusImpulseParams_b0105` is gone. Its caller fn_71009b0d24 (`CParams_Update_l9b0d24.cpp`) declares it the same way and types the state's +0x150 pointer as `CSamusMovementState::CParams*`. Both stay `O` (verify rerun after the move: same O line). fn_71009b0580 has no hand-written source.

**Lay out CEventPropComponent's blackboard ids and event flags (#1004, 2026-12-06).**

Lays out `CEventPropComponent`'s own members (its `pad_0x3d` placeholder, 0x3d to 0x80), from `data/class_members.csv`; the header is regenerated through `verify.py --regen gen_classes`.

| offset | type | name | evidence |
|---|---|---|---|
| 0x40 | `base::reflection::PropertyBlackboardIds` | `blackboard_ids` | refl_Construct (0x71007dcc98) constructs it with fn_71007d762c (the step 10, allocation flags 0xe and the default allocator, as fn_71007b1528 and fn_7100822ffc do); fn_71007dbeac fills it through fn_71007dbf44; the readers and setters below look a property's name up among its keys and use the id at the same index |
| 0x78 | `bool` | `event_pending` | refl_Construct clears it (with 0x79 in one halfword store); fn_71007dc328 sets it, stores it in the blackboard under the unit's "EventPending" property, then calls slot 0x170 when the owner is ready; fn_71007dc10c loads it from the blackboard |
| 0x79 | `bool` | `event_launched` | fn_71007dc478 sets it and stores it under "EventLaunched"; fn_71007dc10c loads it |
| 0x7a | `bool` | `event_finished` | refl_Construct clears it; fn_71007dc598 sets it and stores it under "EventFinished"; fn_71007dc10c loads it |

fn_71007dc10c (and fn_71007dc300 without the loads) then calls slot 0x178 when the event is finished, and slot 0x168 (LaunchEvent, the reflected function whose invoker fn_71007dcd08 calls that slot) when it is pending and not launched. The property strings come from the unit's static initialiser (0x71007dcd50). All four names are inferred (the bools' from the blackboard properties, as `CPullableGrapplePointComponent::used`; `blackboard_ids` as in `CActivatableComponent`).

The gap 0x3d to 0x40 is the blackboard table's alignment; 0x7b to 0x80 stays padding (nothing found that touches it).

**Census** (`refl_families --census`, on top of #1003): `reflection-declared` 7,352 -> 7,379 (+27), `reflection-open` 3,184 -> 3,157. `CEventPropComponent: pad_0x3d` (38 functions) is off the first-placeholder list. The regeneration also gives `CQuarentineDoorComponent`'s `pad_0x80` an `alignas(8)` (its base now holds 8-byte members); its size is unchanged.

**Gates:** `verify.py --regen gen_classes` PASS (`check.py --update`: O 96405 -> 96405 (+0); O 96405, m 567, M 342, W 1); `equiv_test.py --prune --write` pruned 0 of 895; `documented_unknowns.py --check`: 11 rows agree. No new type spelling.

**Local views left:** `src/game/CCharClassEventPropComponent/CEventPropComponent_b48.cpp`'s `UnkEventProp_b48` (the three setters). It also reads the owner's ready state (+0x1a8 to +0x1b4 of the entity at +0x30, untyped) and calls slot 0x170, which the reflected class does not declare, so it stays a view for now.

**Record CTunable::field_0x20 as a documented unknown (#1003, 2026-12-06).**

Records `base::tunable::CTunable::field_0x20` as a documented unknown, the tier #968 introduced and #991 followed. It adds:
- the row in `data/documented_unknowns.csv`;
- the member row in `data/class_members.csv` (`bool field_0x20`), whose note starts "Documented unknown" and becomes the comment above the member in `include/reflected/base/tunable/CTunable.h`. That replaces the class's last `pad_0x20[0x1]`.

The byte is the class's last member (0x20 of 0x28 bytes).

**Who writes it:**
- **Cleared:**
  - the constructor fn_7100136ecc;
  - `refl_Construct` (0x7100138090), before its slot-3 call;
  - 70 derived tunables' `refl_Construct`, each clearing 0x20 to 0x2f with one 16-byte store (CGun::CTunableGun's, 0x7100836c38, for one).
- **Set to 1:** the tunable registry's fn_710013ac6c and fn_710013af08 (unit 112). Each first calls every registered tunable's slot 3 (the defaults), then sets the byte. Their hand-written view, `include/game/UnkTunableEntry_b0235.h`, calls it a "read" flag; nothing shows that.

**The whole-binary search** finds no reader. A capstone pass over every function of main (the script stays outside the repository) followed every pointer that can be a tunable:
- the 174 tunable globals, through adrp and add or a GOT slot. They are the `refl_tunable` objects the generated reflection sources name;
- the manager `g_unk_7101d47350`: its table of tunables at +0x0 and that table's elements;
- the result of the 174 registering functions and of FindTunableObjectByName (fn_710013c5cc);
- `this`, in the 185 tunable constructors and in the 204 distinct slot functions of the 182 tunable vtables (the tables whose slot 0 calls a tunable class's getter);
- the registry unit's functions (0x710013ac6c to 0x710013dee8), with the manager as the first argument;
- every function such a pointer is passed to as an argument, followed to a fixed point: 210 functions, 3 rounds.

Callee-saved registers were kept across calls. As a control, the pass sees about 800 accesses at each of +0x0, +0x8 and +0x10 on tunables, and it finds both registry writers through the manager's table.

What it found:
- Every access covering +0x20 is one of the stores above, or a store by a callee handed the pointer (fn_710007e6c4, CRntString_Destroy fn_710007ecd4, fn_7100de03e4). None is a load.
- 102 functions use one base register for a byte at +0x20 and for a 64-bit word at +0x8, +0x10 or +0x18. Every one is classified (the row lists them), and none is reached by a tunable pointer the flow follows:
  - 53 only store the byte, so none can be the reader: 8 other classes' refl_Construct, 6 nn::atk, 39 in other units.
  - 12 loaders are other classes' reflected copy, move and assign functions, by name.
  - 22 loaders are in other classes' units, by unit (CActorComponent 5, CMeleeComponent 3, nn::atk 2, twelve other components, tracks and events 1 each).
  - 15 loaders were read: an object-set iterator (5), CThreadSafeDevice, a particle emitter job (2), an actor's state, a collision query, two GUI render layers, and the three that sit in units holding a tunable class (a record sort in CAbilityOpticCamouflage's unit, a container record in CMinimapManager's, a list node in CCreditsMode's).
- The byte is not reflected: CTunable registers only `sName`, and mercury-engine-data-structures (0.36.2, `dread_types.json`) lists `sName` as its only field.

**Census** (`refl_families --census`, on top of #1002): `reflection-declared` 7,319 -> 7,352 (+33), `reflection-open` 3,217 -> 3,184. CTunable's `pad_0x20` was the first placeholder of 55 functions (5,728 bytes) before; it no longer appears.

**Local views left:** `include/game/UnkTunableEntry_b0235.h` (the registry's view, with `field_0x20`) and `include/base/UnkNamedRegistry.h`'s `UnkNamedObject`. Both describe more than CTunable and stay.

**Gates:** `verify.py --regen gen_classes` PASS (`check.py --update`: O 96405 -> 96405 (+0); O 96405, m 567, M 342, W 1); `equiv_test.py --prune --write` pruned 0 of 895; `documented_unknowns.py --check`: 11 rows agree. No new type spelling, so no struct_check run.

**Lay out CBaseLightComponent's last position and rotation (#1002, 2026-12-06).**

Lays out `CBaseLightComponent::pad_0x3d`, the first placeholder in reach for 52 functions. The class has no padding left: the 3 bytes from 0x3d (the end of `CComponent`) to 0x40 are the alignment of the first vector, which gen_classes leaves to the compiler.

| Offset | Type | Name | Name source | Evidence |
|---|---|---|---|---|
| 0x40 | `base::math::CVector3D` | `last_position` | inferred | The constructor fn_71008ef014 zeroes it. Each light's update (vtable slot 21) reads the entity's position from its transform (the entity at `CComponent::entity`). When the position differs from this member by more than 0.001 on an axis, the update passes it to the light's slot 0x168 and stores it here. The four updates are fn_71008eb0d4 (CDirLightComponent), fn_71008f18a4 (COmniLightComponent), fn_71008f404c (CSegmentLightComponent) and fn_71008f8f98 (CSpotLightComponent). |
| 0x4c | `base::math::CVector3D` | `last_rotation` | inferred | The constructor zeroes it. The CDirLightComponent, CSegmentLightComponent and CSpotLightComponent updates read the entity's rotation angles; the entity caches them and recomputes them from its transform when a dirty bit says so. When they differ from this member by more than 0.001 on an axis, the update stores them here and points the light along the x axis rotated by them. |

The base class's own vtable (0x7101a7fe08) overrides no slot that touches these members; only the derived lights' updates do.

**Census** (`refl_families --census`, on top of #1001): reflection-declared 7,311 -> 7,319 (+8), reflection-open 3,225 -> 3,217. CBaseLightComponent leaves the list of first placeholders (it was 52 functions, 3,524 bytes); 8 of them become declared, and the rest stop at placeholders further out.

**Stayed a placeholder:** nothing in this class.

**Local views left:** the four light updates keep their views: `src/game/CDirLightComponent/CDirLightComponent_Update_l8eb0d4.cpp`, `src/game/COmniLightComponent/COmniLightComponent_b51.cpp`, `src/game/CSegmentLightComponent/CSegmentLightComponent_Update_l8f404c.cpp` and `src/game/CSpotLightComponent/CSpotLightComponent_Update_l8f8f98.cpp`. Each calls the light's slot 0x168, which the generated classes do not declare. Each also reads its own subclass's render-light pointer at +0x58 and the entity's transform, neither of which is declared yet. Their views name the same members (`position` or `pos`, and `angle`).

**Gates:** `verify.py --regen gen_classes` PASS (O 96405 -> 96405, +0; O 96405, m 567, M 342, W 1); `equiv_test.py --prune --write` took out 0 of 895 rows; `documented_unknowns.py --check`: 10 rows agree. No hand-written type or type spelling added.

**Lay out behaviortree::CComposite's children (#1001, 2026-12-06).**

Lays out `behaviortree::CComposite::pad_0x2c`, the first placeholder in reach for 46 functions. The class has no padding left: the 4 bytes from 0x2c (the end of `CBehavior`) to 0x30 are the alignment of the array, which gen_classes leaves to the compiler.

| Offset | Type | Name | Name source | Evidence |
|---|---|---|---|---|
| 0x30 | `base::global::CRntVector<behaviortree::CBehavior*>` | `children` | inferred, like `animtree::CAnimTreeNode::children` and `behaviortree::CDecorator::child` | The constructor fn_710039618c builds the empty array (growth 10, owned flag set, heap 0xf, the default allocator) and sets the base's status to 6. The destructor fn_71003961e8 deletes each child through its slot 0x10, then empties and frees the array. fn_7100396290 adds a child: it points the child's `parent` (+0x20) at the composite's weak handle, then appends it. fn_710039646c (slot 0x98, on a tree's copy) sizes the copy's array to this one's count and clones each child into it. fn_71003966cc and fn_710039672c (slots 0x48 and 0x50) store the tree and the entity, then pass them on to each child. |

`data/class_member_types.csv` gains `base::global::CRntVector<behaviortree::CBehavior*>` (base/global/CRntVector.h).

**Census** (`refl_families --census`, on top of #1000): reflection-declared 7,301 -> 7,311 (+10), reflection-open 3,235 -> 3,225. CComposite leaves the list of first placeholders (it was 46 functions, 2,848 bytes); 10 of them become declared, and the rest stop at placeholders further out.

**Stayed a placeholder:** nothing in this class.

**Local views left:** `src/game/behaviortree/CComposite/CComposite_Dtor_ovb0069.cpp` (`UnkBtComposite_ovb0069`) and `CComposite_SetContext_b48.cpp` (`UnkBtComposite`). Both call the children's virtual slots 0x10, 0x48 and 0x50, which the generated `CBehavior` does not declare, and the destructor stores the vtable by hand. They keep their views until those slots are declared.

**Gates:** `verify.py --regen gen_classes` PASS (O 96405 -> 96405, +0; O 96405, m 567, M 342, W 1); `equiv_test.py --prune --write` took out 0 of 895 rows; `documented_unknowns.py --check`: 10 rows agree; `struct_check.py --base origin/main` PASS (0 names with more different definitions).

**Lay out CMovablePlatformComponent's definition and moves (#1000, 2026-12-06).**

Lays out `CMovablePlatformComponent::pad_0x230`, the first placeholder in reach for 48 functions. The class has no padding left.

| Offset | Type | Name | Name source | Evidence |
|---|---|---|---|---|
| 0x230 | `CCharClassMovablePlatformComponent*` | `movable_platform_def` | inferred, like `CGrapplePointComponent::grapple_point_def` | The constructor fn_71009516a0 and `refl_Construct` (0x7100952788) zero it. fn_7100951708 (vtable family 0, slot 7, the component's set-up from its definition) runs the base slot, then stores the definition at +0x10 here when it is a CCharClassMovablePlatformComponent (fn_710009d50c against the class getter 0x71009506b4), else null. fn_71009518d8, fn_7100951bf4, fn_7100951f20 and fn_7100951f40 look up the collider named by its `sMovableColliderId` (+0x68, reflected) in the owner's collision container (fn_71008640a4). |
| 0x238 | `base::math::CVector3D` | `held_back_move` | inferred | Zeroed by both constructors. The update fn_7100951f40 adds it to the move it computes for this frame and clears it; when the move sweep against the player (fn_71009518d8) stops the platform short, it stores here the part of the move not made, and may lower it by a further step it then makes (fn_7100951bf4). When it is not near zero at the end, fn_7100951f40 calls fn_710117ab64 on the owner's +0x220 object with 1; fn_71009517dc, when it is not near zero, sweeps it again (fn_71009518d8 with it as the move) and returns if that is blocked, else calls fn_710117ab64 with 0. |
| 0x244 | `base::math::CVector3D` | `last_move` | inferred | Zeroed by both constructors. At the end of fn_7100951f40 it is the owner's position after the move (slot 0xd0) minus its position before. |

`data/class_member_types.csv` gains `CCharClassMovablePlatformComponent*` (a forward declaration).

**Census** (`refl_families --census`, on top of #998): reflection-declared 7,301 -> 7,301 (+0), reflection-open 3,235 -> 3,235. CMovablePlatformComponent leaves the list of first placeholders (it was 48 functions, 3,188 bytes); those functions now stop at placeholders further out (outside the top ten), so none becomes declared yet.

**Stayed a placeholder:** nothing in this class.

**Local views left:** `src/game/CMovablePlatformComponent/fn_71009518d8.cpp` (`UnkMovablePlatform_l9518d8`, with `desc` at 0x230): it calls vtable slot 0x298 and reads the owner's collision container at +0x2a0, which the generated classes do not declare, so it keeps its view.

**Gates:** `verify.py --regen gen_classes` PASS (O 96405 -> 96405, +0; O 96405, m 567, M 342, W 1); `equiv_test.py --prune --write` took out 0 of 895 rows; `documented_unknowns.py --check`: 10 rows agree; `struct_check.py --base origin/main` PASS (0 names with more different definitions).

**Declare the 0x30-byte action insert request once as ActionInsertRequest (#999, 2026-12-06).**

One type, `ActionInsertRequest` (`include/game/ActionInsertRequest.h`), for the 0x30-byte record that 38 hand-written sources each declared locally under placeholder names (`UnkMoveTransition_*`, `UnkTransition_*`, `UnkTrackParams_*`, `UnkGroundTrackParams_*`, `UnkAnimRequest_*`, `UnkTrackTransition`, `*Request_*`, or flat fields inside a larger message). Its 12-byte part `UnkTrackBlend`, defined identically in 13 sources, is now declared once in the same header; the 16-byte part reuses `UnkS16` (`include/game/UnkS16.h`).

**Layout and evidence** (every copy agreed on it; they differed only in how they split the 16- and 12-byte parts into words):

| off | member | evidence |
|---|---|---|
| 0x0 | `s64 action`, -1 for none | 0x710098db28 sets -1; 0x7100d2c654 stores the track's `sAction` id; 0x7101176ea8 returns early on -1 |
| 0x8 | `UnkS16 time` (key, then `{f32 value, s32 unit}`) | default copied from 0x710164b958; 0x7100d2c654 writes key -1 and `{fBlendTime, unit 1}` |
| 0x18 | `UnkTrackBlend start` (u64 kind word, f32 value; packed, align 4) | default copied from 0x7172769740, which InitActionEnumStatics (0x7100b8e430) writes; 0x7100d2c654 writes kind 0 and `fToFrame` |
| 0x24 | `TActionInsertFlagset insertFlags` | 0x7100d2c654 ORs `CCharClassTweakActionBaseTrack::oAditionalActionInsertFlags` in; 0x7101176ea8 passes it as the request's flags |
| 0x28 | `TActionInsertFlagset mask`, all flags by default | every constructor; 0x7101177044 takes it beside the flags, as the same type |

The record is what `CCharClassTweakActionBaseTrack`'s request filler (0x7100d2c654, the tracks' slot 0x18) fills and `CAnimationComponent_SendActionRequestRecordToTrack` (0x7101176ea8) sends. **The name is inferred**: no RTTI, reflection type, string in the binary or mercury-engine-data-structures type names it. `UnkTrackBlend` keeps its placeholder (no evidence for a name).

Two constructors (by value; the by-reference form changed the frame in 0x710098db28): `(time, start, mask)` with no action and no flags, and `(action, time, start, insertFlags, mask)` for the files whose original stores the action together with the time's key. `DefaultTime()` / `DefaultStart()` name the two globals, so most files lose their casts. Where a file's default used its own mask expression, it keeps that expression in a file-local `DefaultRequest_<suffix>()`.

**Moved: 37 sources** that held a copy of the record, plus 3 that only defined `UnkTrackBlend` (`CFireComponent_Send_b57.cpp`, `CGrabComponent_Grab_ovb0057.cpp`, `UnkTU1730_StaticInit_lb8e430.cpp`); every function reporting what it did before (all MATCH, and `fn_710099d420` / `fn_71009a0984` keep their earlier non-matching result), verified file by file with `trymatch.py`, no steering forms. `include/game/UnkTrackRecord_ovb0082.h`'s slot 0x18 now takes `ActionInsertRequest*`. A few local message types gained typed parts (`CAlternativeActionPlayerComponent_Actions_ovb0115.cpp`'s named request keeps its own struct, its members typed `UnkS16`/`UnkTrackBlend`, because its constructor is an out-of-line call).

**Left as is:**
- `src/game/CSamusFloorSlideMovementState/CParams/CParams_EndSlide_l992c0c.cpp`: the original keeps one unset request at function scope filled by two branches; built per branch with the shared constructor it differs (KIND operations). A default constructor might allow it; not added without a second user.
- The 47 draft files holding copies (they are not built for bytes; a later pass can move them).

**Follow-ups:** `UnkTU1730.h` declares the 16-byte globals 0x710164b958/0x710164b968 with `UnkDesc_SpitSend` (never one definition; the old local one was 12 bytes in one file, 16 in another): they are `UnkS16`. `UnkS12` is the same 12 bytes as `UnkTrackBlend`; `UnkRequest_7101176ea8` (the consumer's view, in `fn_7101176ea8.cpp`) is `ActionInsertRequest` without the mask, and `CAnimationComponent_SendActionRequestRecordToTrack` could take `const ActionInsertRequest*`, which would drop a cast in every caller. `include/game/UnkTrackTiming.h` lost its src users.

**For the layout worker:** `CSamusMovementState::CParams` can now declare `ActionInsertRequest` at +0x8 (header `game/ActionInsertRequest.h`).

**Checks:** `check.py --update`: `97315 functions in src/: O 96405, m 567, M 342, W 1` (unchanged), no REGRESSION, DUPLICATE or RELOC line, no `data/functions` rows changed; `equiv_test.py --prune` took out 0 rows; `decl_check.py --strict` and `struct_check.py` pass against origin/main (struct_check: multiply-defined names 241 -> 237); `drafts.py build-check` 2,065 of 2,104 (unchanged); `documented_unknowns.py --check` passes.

**Name CTunable's category and lay out its key (#998, 2026-12-06).**

Names `base::tunable::CTunable::field_0x8`, the first placeholder in reach for 53 functions, and lays out the id at 0x18 beside it.

| Offset | Type | Name | Name source | Evidence |
|---|---|---|---|---|
| 0x8 | `base::global::CStrId` | `category` (was `field_0x8`) | inferred | fn_7100072940 (`base::refl_RegisterNamed`, include/base/UnkNamedRegistry.h) stores here the prefix it files the tunable under, and the short class name in `sName`; the manager's table is keyed `"<prefix>|<name>"`. Every tunable's `refl_AddFields` passes a group as that prefix, e.g. "Rumble" for CRumbleManager's tunable (`src/reflection/base_input_CRumbleManager_CTunableRumbleManager.cpp`); data/names.csv records "Life\|CTunableCharClassLifeComponent" as one such key. |
| 0x18 | `base::global::CStrId` | `key` | inferred | `refl_Construct` (0x7100138090) builds it empty like the ids at 0x8 and 0x10. fn_7100136f38, which `refl_RegisterNamed` calls once it has set the category and `sName`, sets it to the category, "\|" and `sName` joined when the category is not empty, else to `sName` alone. |

**Census** (`refl_families --census`, on top of #997): reflection-declared 7,301 -> 7,301 (+0), reflection-open 3,235 -> 3,235. The functions that stopped at `field_0x8` now stop at the next placeholder in the same class, `pad_0x20` (55 functions, 5,728 bytes): CTunable has one byte left undescribed, and it is what is between these functions and declared.

**Stayed a placeholder:** `pad_0x20[0x1]`: `refl_Construct` clears the byte at 0x20 before calling slot 3 (ApplyDefaultValues); no reader of it was looked for.

**Local views left:** `include/base/UnkNamedRegistry.h`'s `UnkNamedObject` (its `field_0x8` and `field_0x10`): it is the view of all 182 copies of the registering template, of which CTunable's is one; it stays a placeholder until the other instantiations' classes are known. No hand-written source reached CTunable's `field_0x8` by name, so no source changed.

**Gates:** `verify.py --regen gen_classes` PASS (O 96405 -> 96405, +0; O 96405, m 567, M 342, W 1); `equiv_test.py --prune --write` took out 0 of 895 rows; `documented_unknowns.py --check`: 10 rows agree. No hand-written type added or renamed.

**Lay out the animation tree instance of unit 399 and type CAnimTreeElement::owner (#997, 2026-12-06).**

Gives the pointee of `animtree::CAnimTreeElement::owner` a type: `animtree::AnimTreeInstance`, the running animation tree of tools/tu_map.py unit 399 (0x71002d4920-0x71002d5cec), laid out by hand in `include/game/animtree/AnimTreeInstance.h`.

**The name is inferred.** The class has no reflection descriptor, RTTI name or string, so it has no engine name; it is named, without the engine's `C` prefix, for what its constructor (fn_71002d4920) does: it takes a counted reference to an `animtree::CAnimTreeRes`, points the element's definition at the resource's tree definition (+0x58), creates every node and control the definition lists and owns them, connects the nodes, and adds the definition's root node as its own child. It is itself the root node: it derives from `animtree::CAnimTreeNode` (the constructor builds that base inline; the destructor fn_71002d52f0 writes the class's vtable and ends in CAnimTreeNode's destructor fn_71002df74c). The header comment says so.

| Offset | Type | Name | Name source | Evidence |
|---|---|---|---|---|
| 0x68 | `UnkNodeOwner_ovb0138*` | `skeleton` | inferred | Zeroed by the constructor; fn_71002d589c sets it and, when the object at its +0x228 has one at +0x50, hands that to the skeletal tree at +0x70 (fn_7100143644). fn_71002dbb7c returns it through an element's `owner`, and CAnimatedNode's set-up (fn_71002d24cc) gives it to its bone filter (fn_710070d7f0) and reads its +0x220. The pointee type stays the existing placeholder. |
| 0x70 | `engine::render::anim::CSkeletalAnimTree*` | `skeletal_anim_tree` | type from reflection (0x118 bytes), name inferred | The constructor allocates 0x118 bytes and runs CSkeletalAnimTree's constructor (fn_710014b810) there, deleting any previous one through slot 0x10; the destructor deletes it. |
| 0x78 | `UnkKeyedStrIds` | `nodes` | inferred | fn_71002d4f58 creates each node the definition lists, checks it against CAnimTreeNode's class (fn_71002df4ec), calls its slot 7 with the definition and the tree, and appends the node at 0x78 with the definition's CStrId name at 0x80; fn_71002d51d8 looks a node up by name there. The destructor deletes the nodes and releases the names. |
| 0xa0 | `base::global::CRntVector<animtree::CAnimTreeControl*>` | `controls` | inferred | fn_71002d5070 creates each control (checked against CAnimTreeControl's class, fn_71002d5cf0), calls its slot 7 the same way and appends it; the destructor deletes them. |
| 0xc8 | `base::UnkPairArrays` | `animated_nodes` | inferred | The constructor adds each node that passes CAnimatedNode's class check (fn_71002d2250) as a key, its definition's +0x30 as the value; fn_71002d596c, fn_71002d56e4, fn_71002d5748 and fn_71002d5a88 walk the keys. |
| 0xf0 | `base::UnkPairArrays` | `field_0xf0` | placeholder name | Built like 0xc8 with the same capacity; fn_71002d5698 empties it. What fills it was not found. |
| 0x118 | `animtree::CAnimTreeRes*` | `res` | type from reflection, name inferred | The constructor increments the resource's count (+0x54) and stores it; the destructor drops it through fn_710001737c. |

`CAnimTreeElement::owner` is now `animtree::AnimTreeInstance*` (a `data/class_member_types.csv` row with a forward declaration); the evidence: slot 7 (fn_71002dbb88) stores its second argument there, and the tree's constructor calls that slot on every node and control with itself.

**Census** (`refl_families --census`, on top of #996): reflection-declared 7,301 -> 7,301 (+0), reflection-open 3,235 -> 3,235. The census does not count an untyped `void*` as a placeholder, and the new class is hand-written (not a reflected class), so the change shows in readability, not in the figure: an element's `owner` now names what it points at.

**Moved onto the type:** fn_71002d5070 (`src/game/UnkTU399/UnkTU399_Create_ovb0249.cpp`) now takes the tree and appends to `controls`; its `UnkNodeOwner_b0249` view is gone. trymatch: both functions of the file match.

**Local views left** (each needs more than this type, so the bytes could not be kept by a plain retype):
- `src/game/UnkTU399/UnkTU399_Dtor_ovo0305.cpp` (`UnkTreeOwner_b0249`): drops the resource's count, and `animtree::CAnimTreeRes` has no layout for it yet (`base::core::CAsset` keeps its count at +0x54 in `pad_0x8`); it also calls slot 2 on the nodes and controls.
- `src/game_s2/fn_71002d5658.cpp`, `fn_71002d5698.cpp`, `fn_71002d58e4.cpp`, `src/game/animtree/UnkUnit399/UnkUnit399_Forward_b66a2.cpp`: call virtual slots of `animtree::CAnimTreeControl` and `animtree::CAnimTreeNode` that `data/class_methods.csv` does not declare yet.
- `src/game_s2/fn_71002d56e4.cpp`, `fn_71002d5748.cpp`, `fn_71002d5a88.cpp`, `fn_71002d596c` in `UnkTU399_Create_ovb0249.cpp`: walk `animated_nodes`, whose keys `base::UnkPairArrays` spells as `u64`.
- `src/game/animtree/UnkUnit399/UnkUnit399_SelectEntry_b55.cpp` (fn_71002d51d8): reads the skeletal tree's listener at +0x8, which `CSkeletalAnimTree` (no header of its own) does not describe.

**`blend_node` and `blend_control` stay `void*`.** The engine graph objects behind them are the nodes fn_7100149bec (0xb0 bytes), fn_710014a7ac (0x70), fn_710014abcc (0x40) and a game-side 0x48 class (vtable GOT 0x7101ccf710), and the controls fn_710014a32c (0x68) and fn_710014aaec (0x28), all in unreflected units 141 to 145. No shared base was evidenced among them in this work, so nothing is named.

**Gates:** `verify.py --regen gen_classes` PASS (O 96405 -> 96405, +0; O 96405, m 567, M 342, W 1); `struct_check.py --base origin/main` PASS; `decl_check.py --strict --base origin/main` PASS (no new conflicts or copies); `equiv_test.py --prune --write` took out 0 of 895 rows; `documented_unknowns.py --check`: 10 rows agree.

**Lay out CPullableGrapplePointComponent's used state (#996, 2026-12-06).**

Lays out `CPullableGrapplePointComponent::pad_0x88`, the first placeholder in reach for 84 functions after #995.

| Offset | Type | Name | Name source | Evidence |
|---|---|---|---|---|
| 0x88 | `s32` | `used` | inferred, from the blackboard property | `refl_Construct` (0x710082d050) and the constructor fn_710082ca34 zero it. fn_710082cacc (vtable family 0, slot 45, 0x168) stores its argument here after calling the base slot; `CGrapplePointComponent_LoadFromBlackboard` (fn_7100822888) calls that slot with the flag it reads under the unit's "Used" property (registered with "Position" in fn_71008232c0). fn_710082caf4 overrides fn_7100822a30, which saves whether its value is nonzero to the blackboard under "Used"; the override stores the value here after calling the base. fn_710082cdb0 compares it with the side of the owner a position is on (1 when the position's x is greater than the owner's, -1 otherwise) before switching an effect of the owner's FX component on. |

The member is a signed word, not a bool: fn_710082cdb0 compares it with 1 and -1, so the name says only what the blackboard calls it.

**Census** (`refl_families --census`, on top of #995): reflection-declared 7,277 -> 7,301 (+24), reflection-open 3,259 -> 3,235. The rest of the 84 now stop at other placeholders further along (`CCharClassAIComponent::pad_0x58`, `CBaseTriggerComponent::pad_0x80` and others).

**Stayed a placeholder:** no `pad_` member is left in this class. Bytes 0x8c to 0x90 are now the class's tail padding; the constructor's zeroing of +0x88 is a word store, and no reader of +0x8c was looked for.

**Local views left:** none reach +0x88; the three functions that use it (fn_710082cacc, fn_710082caf4, fn_710082cdb0) are not hand-written yet.

**Gates:** `verify.py --regen gen_classes` PASS (O 96405 -> 96405, +0; O 96405, m 567, M 342, W 1); `equiv_test.py --prune --write` took out 0 of 895 rows; `documented_unknowns.py --check`: 10 rows agree. No hand-written type added.

**Lay out CGrapplePointComponent's attached handle and grapple point definition (#995, 2026-12-06).**

Lays out the two words of `CGrapplePointComponent` that #990 left as pads (`pad_0x3d`, covering the word at +0x40, and `pad_0x80`). The class was the first placeholder in reach of 132 `src/reflection/` functions (82 of them through `CPullableGrapplePointComponent`). Both members have readers, so neither needs a documented unknown.

Members added (`data/class_members.csv`; `include/reflected/CGrapplePointComponent.h` regenerated by `gen_classes`):

- `0x40 WeakHandle* attached` (inferred). `refl_Construct` (0x7100823250) and the constructor fn_7100822238 zero it. fn_71008226d0 runs when a grapple beam attaches (`src/game/CGrapplePointComponent/CGrapplePointComponent_b52.cpp`). It points the member at its argument's weak handle (the argument's slot 0x28, which creates the handle on first use; `GetWeakHandle` and `AssignRef`) and then calls the script's `OnGrappleBeamAttached`. fn_710082280c, the detach, calls `OnGrappleBeamDetached`, drops the handle's count (releasing it through its slot 0x10 at zero) and clears the member. The destructor fn_7100822278 drops its count. `CDoorGrapplePointComponent`'s fn_71008296b0 reads the handle's target (+0x10) and that object's actor (+0x30) to place the grapple. `WeakHandle*` was already in `data/class_member_types.csv` (`CGameObject::weak_handle`).
- `0x80 CCharClassGrapplePointComponent* grapple_point_def` (inferred). `refl_Construct` and fn_7100822238 zero it. fn_7100822388 sets the component up from its definition: it first calls `CActorComponent`'s fn_710024f8ac, then stores the definition (`CActorComponent::definition`, +0x10) here when the definition's class (its slot 0) is `CCharClassGrapplePointComponent`'s or derives from it (fn_710009d50c against `CCharClassGrapplePointComponent::refl_GetClass`, fn_71008163f4), and null otherwise. fn_7100822654 reads the definition's reflected `bAutoEnableGlow` (+0x58) to decide whether to switch on the glow effect (fn_710114fe8c on the owner's +0x280). There is a new `data/class_member_types.csv` row for the pointer type (a forward declaration).

The bytes from +0x3d to +0x3f are alignment padding after `CComponent::draw_debug`, which the generator leaves implicit.

Census (`refl_families.py --census`): `reflection-declared` went from 7,241 to 7,277 functions (+36) and `reflection-open` from 3,295 to 3,259, measured on top of #994. `CGrapplePointComponent` is off the list of first placeholders. 84 functions now stop at the derived class's own pad, `CPullableGrapplePointComponent::pad_0x88`, which is the next target for that family.

Local views left as they are:
- `src/game/CGrapplePointComponent/CGrapplePointComponent_b52.cpp` (fn_71008226d0) and `src/game/CGrapplePointComponent/CGrapplePointComponent_Dtor_b49a3.cpp` (fn_7100822278). Both reach the owner through +0x30 as an actor with a script at +0x1e0, or build on `UnkBaseComponent`. `CComponent::entity` is a `CEntity*`, and `CEntity` has no definition in a header yet, so moving these views onto the reflected class would need a cast in place of a member.
- `src/game/CDoorGrapplePointComponent/CDoorGrapplePointComponent_b44.cpp` (fn_71008296b0), for the same reason: it reads the owner as an actor.

The other readers and writers (fn_7100822238, fn_7100822388, fn_7100822654, fn_710082280c) are defined only in lifted or cloned, generated sources.

Checks: verify (`gen_classes`) PASS: O 96405 -> 96405, 0 regressions. `equiv_test.py --prune --write` took out 0 of 895 rows. `documented_unknowns.py --check`: 10 rows agree. `struct_check.py --base origin/main` PASS.

Stacked on #994.

**Lay out CCharClassTweakActionBaseTrack: bMaintainFrame and maintain_frame_mode (#994, 2026-12-06).**

Lays out `CCharClassTweakActionBaseTrack`'s `pad_0x20` (the base of the 34 tweak-action track classes), the first placeholder in reach of 271 `src/reflection/` functions.

Members added (`data/class_members.csv`; `include/reflected/CCharClassTweakActionBaseTrack.h` regenerated by `gen_classes`):

- `0x20 bool bMaintainFrame` (name source: the reflected property). The class reflects `bMaintainFrame` as a property with a getter and a setter rather than a field at an offset; their invokers, fn_7100d2c7f0 and fn_7100d2c83c (registered by `refl_AddFields`), read and write this byte. The constructor every derived track calls, fn_7100d2c4e0, clears it. fn_7100d2c654, which fills an action insert request from the track, uses `fToFrame` when it is clear and a preset frame when it is set. The sibling tracks `CCharClassMeleeFailActionTrack`, `CCharClassMeleeSuccessActionTrack` and `CCharClassToStateTrack` reflect a field of the same name at the same offset.
- `0x24 u32 maintain_frame_mode` (inferred). The reflected property `bMaintainFrameUsePercentage` is stored here: its getter's invoker fn_7100d2c880 returns whether the word is 2, and its setter's invoker fn_7100d2c8d4 stores the new value times two, 0 or 2. fn_7100d2c654 picks the preset frame behind GOT slot 0x7101cd1048 when it is 2 and the one behind 0x7101cd1748 otherwise. The constructor zeroes it. No enum is reflected for it, so it stays a `u32`.

Census (`refl_families.py --census`): `reflection-declared` 6,970 -> 7,241 functions (+271), `reflection-open` 3,566 -> 3,295: the 271 functions this pad was first for moved, and `CCharClassTweakActionBaseTrack` leaves the list of first placeholders. Stacked on #993 (it appends to `data/class_members.csv`).

Local views: `src/game/CCharClassTweakActionBaseTrack/CCharClassTweakActionBaseTrack_Set.cpp` (fn_7100d2c8d4) now stores through the typed member (`CCharClassTweakActionBaseTrack*`, `maintain_frame_mode`) and still matches; its argument and result views stay placeholders. No other hand-written source reaches either member (`CCharClassFireActionBaseTrack_Ctor_ovb0076.cpp` calls the constructor and touches only its own members); the remaining readers are lifted or cloned, generated sources.

Checks: verify (`gen_classes`): PASS, O 96405 -> 96405, 0 regressions; `equiv_test.py --prune --write`: 0 of 895 rows taken out; `documented_unknowns.py --check`: 10 rows agree.

**Name the blackboard property id CGameBBPropID (#993, 2026-12-06).**

Names the blackboard property id `CGameBBPropID`, after the reflected type it is. It was `UnkQualifiedId`, a 16-byte pair in `include/game/UnkGameBlackboard.h`: a `CStrId` id ("prefix:group:own") and the property object it names. Name source: string.

Stacked on #992.

The evidence, now in the header comment:
- The string "CGameBBPropID" at 0x71015dcedb names the type that refl_InitClass (fn_7100ae96e8) describes.
- That type's reflected copy (fn_7100aecef8) copies a `CStrId`, taking a reference, then the pointer after it.
- Its destroy (fn_7100aecf68) releases the `CStrId`.
- CCharClassPersistenceComponent's sBoolProperty, sIntProperty and sFloatProperty are reflected with it.

The type is declared `class` with a public section, as the generated sources forward-declare it (`class CGameBBPropID;`). The forward declaration in `include/game/CInventoryComponent.h` follows.

The rename is text only: 183 files across `src/`, `include/` and `drafts/`. No function changes name, so `data/names.csv` is untouched.

`UnkIdSource` (the property object, with its group id at vf_0x20 and its own id at vf_0x28) keeps its placeholder:
- No string, RTTI or reflection entry names it.
- Naming it needs one of these: a type name for the property objects' vtables (those the heat-room initialiser fn_7100a28310 installs through the GOT slots 0x7101cfe688 and 0x7101d00e70), a reflected field typed with it, or a name in mercury-engine-data-structures.

Census (`refl_families.py --census`), against #992:
- before: reflection-declared 6,942, reflection-open 3,594.
- after: reflection-declared 6,970 (+28), reflection-open 3,566 (-28).
- The other functions that reach the type still stop at `UnkIdSource`, the pointer's type.

Checks:
- `verify.py --regen gen_statics`: O 96405 -> 96405 (+0); 0 regressions; policy 0 problems.
- `drafts.py build-check`: 2,065 of 2,104 build before and after, with the same 39 failures.
- `rename.py --check`: 0 problems.
- `decl_check.py --strict --base origin/main`: PASS, none new.
- `struct_check.py --base origin/main`: PASS.
- `documented_unknowns.py --check`: 10 rows agree.
- `equiv_test.py --prune`: 0 of 895 rows taken out.

**Lay out CCameraFX: direction, origin and has_origin (#992, 2026-12-06).**

Lays out `CCameraFX` past its reflected `sID`, replacing `pad_0x18`, the first placeholder for 84 functions. The new members are rows in `data/class_members.csv`, and `include/reflected/CCameraFX.h` is regenerated from them. All three names are inferred. Stacked on the documented-unknown PR for `CCharClassBaseTriggerComponent`.

| Offset | Type | Name | Evidence |
|---|---|---|---|
| +0x18 | `base::math::CVector3D` | `direction` | The constructors fn_71010f0e04 and fn_71010f0fa8 zero it. fn_7100e038b0, which plays a camera FX preset by name, copies its vector argument in. The Lua binding `PlayDirectionalCameraFXPreset` passes the script's vector there, and `PlayCameraFXPreset` a zero vector. CCameraFX_MotionShake's step (fn_71010f1e24) moves the camera sideways, up and forward by its x, y and z. |
| +0x24 | `base::math::CVector3D` | `origin` | Zeroed by the constructors. fn_7100e038b0 copies its optional fourth argument in. The shake falloff (fn_71010f3f20) measures the distance in x and y from it to the camera position. |
| +0x30 | `bool` | `has_origin` | Cleared by the constructors. fn_7100e038b0 sets it when the fourth argument is given and clears it otherwise. The falloff applies the attenuation range only while it is set. |

`CCameraFX` now has no placeholder: +0x31..0x34 is alignment, and `CCameraFX_Shake` starts at +0x34.

Local views of the same members still in place:
- `src/game/CCameraFX/CCameraFX_Ctor.cpp` (`UnkCameraFXBase`, three words and a flag);
- `src/game/CCameraFX_Shake/CCameraFX_Shake_Falloff_ovb0108.cpp` (`UnkCameraShake_ovb0108`);
- `src/game/CCameraFX_MotionShake/fn_71010f1e24.cpp` (`UnkMotionShake_l0f1e24`: `side`, `up`, `forward`).

Census (`refl_families.py --census`), against #991:
- reflection-declared: 6,870 -> 6,942 (+72).
- reflection-open: 3,666 -> 3,594 (-72).
- `CCameraFX: pad_0x18` was the first placeholder for 84 functions. No CCameraFX class appears in the census's list of first placeholders any more. 72 of the 84 functions became declared; the other 12 stay open behind some other placeholder, which this PR does not identify.

Checks:
- `verify.py --regen gen_classes`: O 96405 -> 96405 (+0); 0 regressions; policy 0 problems.
- A full `check.py`: 0 relocations mismatched; unchecked relocations at the ceiling (hand-written 12268, generated 27372); no REGRESSION or DUPLICATE line.
- `equiv_test.py --prune`: 0 of 895 rows taken out. `documented_unknowns.py --check`: 10 rows, each agreeing.

**Record CCharClassBaseTriggerComponent::field_0x58 as a documented unknown (#991, 2026-12-06).**

Records `CCharClassBaseTriggerComponent::field_0x58` as a documented unknown, the tier #968 introduced with `CActorComponentDef::field_0x21`. It adds:
- the row in `data/documented_unknowns.csv`;
- the member row in `data/class_members.csv`, whose note starts "Documented unknown" and becomes the comment directly above the member in `include/reflected/CCharClassBaseTriggerComponent.h`.

Stacked on #990.

The member is the class's only member past `CCharClassActivatableComponent` (+0x58 of 0x60 bytes), a byte the constructors set to true:
- refl_Construct, fn_7100a49234;
- the derived definitions' constructors, fn_7100a4b100 and fn_710087f474.

Nothing that reads it turned up. The search:
- **mercury-engine-data-structures:** no field for the class or for its subclasses that add none.
- **The runtime components built from the definition:** every non-reflection function of these units was decompiled and read. It looked for a read of +0x58 on the definition, reached any of three ways:
  - through `CActorComponent::definition` (+0x10);
  - through CBaseTriggerComponent's cast copy at +0xa0 (stored by fn_7100a46e00);
  - through a derived class's own cast, such as CFanComponent's +0xb00 or CDamageTriggerComponent's +0xbf8.
- **The units searched:**
  - CBaseTriggerComponent (0x7100a461c0-0x7100a4983c)
  - CBaseDamageTriggerComponent
  - CDamageTriggerComponent
  - CColliderTriggerComponent
  - CFanComponent
  - CSoundTrigger
  - CProtoEmmyChaseMusicTriggerComponent
  - CSoundProofTriggerComponent
  - CFreezeRoomComponent and CHeatRoomComponent (both derive from CBaseDamageTriggerComponent)
- **The +0x58 hits,** none of them on the definition:
  - a vtable slot of the shape at component +0x88;
  - CColliderTriggerComponent's own collider pointer;
  - the constructors' writes.
- **The hand-written sources of these units** only write it.

**The whole-binary search,** by the method the `CActorComponentDef,field_0x21` row rests on (#968). A capstone pass over all 102,993 functions of main (the script stays outside the repository) found:
- **(a) loads and stores at +0x58 through a definition pointer.** The pointer is a register loaded from +0x10, +0xa0 or a derived class's own cast slot, followed through movs and, across calls, in callee-saved registers. The cast slots: CFanComponent +0xb00, CDamageTriggerComponent +0xbf8, CSteamJetComponent +0xc78, CLiquidPoolBaseComponent +0xc48, CLavaPoolComponent +0xca8, CWaterPoolComponent +0xcb8.
  - The one byte access is CCharClassAudioComponent's own +0x58 and +0x59, in fn_7100719364 after a cast to that class.
  - The rest are 32- and 64-bit loads and stores of other classes.
- **(b) co-access candidates:** one base register used for a byte at +0x58 and at +0x18, +0x1c, +0x20, +0x28 or +0x30. That gave 103 functions, each read by hand:
  - other classes' reflected copies and constructors;
  - navmesh, behaviour-tree, AI, GUI and nn::atk units;
  - runtime objects that write the byte themselves (fn_71005735b8, fn_7100573d54, fn_7100d59994, fn_7100d5a304);
  - an input record (fn_7100ebff90).
- **(e) every cast to the class or its eleven descendants:** the 41 callers of their refl_GetClass, all read. The SteamJet (fn_710089e340), LiquidPool (fn_7100900610), LavaPool (fn_71008fbdcc) and WaterPool (fn_7100908cbc) initialisers read their own members only. SteamJet's fDefaultDamage at +0x5c lies in this class's tail padding.
- **CCutsceneTriggerComponent's unit** casts to none of these classes and has no hit.
- **(c) and (d):**
  - the class's virtual slots (vtable 0x7101a8edc0) and the derived ones (0x7101a8f020, 0x7101a7b560) do not use +0x58;
  - the callers of the derived constructors (fn_7100a4b084, fn_710087f408) only store;
  - the reflected copy and move functions are empty.
- **The gaps the first search left:** the static initialisers fn_7100a4b640, fn_7100a24610 and fn_7100a28310, CDamageTriggerConfig's fields (fn_7100a4a5c4) and the destructor fn_7100a24a50 were read and do not touch it.

The row and the member's note now say a whole-binary search found no reader.

Census (`refl_families.py --census`), against #990:
- reflection-declared: 6,819 -> 6,870 (+51).
- reflection-open: 3,717 -> 3,666 (-51).
- `CCharClassBaseTriggerComponent: pad_0x58` was the first placeholder for 71 functions. The other 20 now stop at a placeholder further on.

Checks:
- `verify.py --regen gen_classes`: O 96405 -> 96405 (+0); 0 regressions; policy 0 problems.
- `documented_unknowns.py --check`: 10 rows, each agreeing. Its tests pass (51).
- `equiv_test.py --prune`: 0 of 895 rows taken out.

**Lay out the property blackboard id table (PropertyBlackboardIds) and declare it in three components (#990, 2026-12-06).**

Replaces the placeholder `base::reflection::UnkReflRegistryMap` with `base::reflection::PropertyBlackboardIds` and lays it out completely, in a header of its own. It also declares the table as a member of the three components that hold one. Stacked on #989.

The name is inferred. Before choosing it I searched mercury-engine-data-structures and the binary's strings for a sourced name and found none. The strings do name the value type: `CGameBBPropID`.

**What the type is.** A component's table of blackboard ids for the properties its unit registers. These are the polymorphic property objects of `game/UnkTUProperty.h`, which add themselves to a registry through `refl_Register`. Each entry binds:
- a key: the property's own name (its vtable slot 0x28);
- a value: the property's id in the game blackboard, `owner:group:name`, which fn_71004f1748 builds from the property and the owner's name.

Readers look a property's name up among the keys and use the value at the same index.

**`include/base/reflection/PropertyBlackboardIds.h`**, 0x38 bytes:
- `initialized`, `name`, `values`, `keys`, `count`, `capacity` and `step`, as before.
- New: `flags` (+0x2c) and `allocator` (+0x30). The evidence:
  - The constructors fn_71007b1528 and fn_7100822ffc write the step 10 and the flags 0xe in one store, then the default allocator.
  - The grow step (fn_71004f1558) allocates and frees both arrays through the allocator's slots 0x40 and 0x48, passing `flags`.
  - CActivatableComponent's destructor (fn_71007b00cc) frees both arrays through `allocator`.
- `Value` is `UnkQualifiedId` (`game/UnkGameBlackboard.h`). That type is the id plus the property, 16 bytes, laid out as `CGameBBPropID`'s reflected copy and destroy functions (0x7100aecef8, 0x7100aecf68) use it. Renaming `UnkQualifiedId` to `CGameBBPropID` is a follow-up; this PR does not do it.

**Renamed and updated:**
- The template `refl_RegistryMapInit` becomes `refl_InitPropertyBlackboardIds` (`base/reflection/UnkReflStatics.h`). `tools/gen_statics.py` emits the new names, and `src/reflection_statics/` is regenerated.
- Through `tools/rename.py`:
  - fn_7100878570 becomes `CActivatableComponent_LoadEnabledFromBlackboard`.
  - fn_7100878680 becomes `CActivatableComponent_StoreEnabledToBlackboard`.
- Every use of the placeholder is replaced: 13 hand-written sources, `include/game/UnkTU782.h` and two drafts.
- The type is now 8 bytes longer, so three local views drop or shorten the pad after the table: `CAccessPointComponent_Ctor_la6c9f4`, `CMapAcquisitionComponent_Ctor_la84d78` and `CWeightActivatedPlatformSmartObjectComponent_InitStates_la09348`, plus the two drafts. Their offsets were already 0x38 apart, which agrees with the new size.

**Members** (`data/class_members.csv`; all names inferred):
- `CActivatableComponent`:
  - `blackboard_ids` (+0x40).
  - `loaded` (+0x78, set by the load).
  - `activation` (+0x7c, f32): 1.0 when fully activated. The store and load write it. CHeatRoomComponent reads it (0x7100a26e50 compares it with 1.0 and hands it to the room's parts as their strength; fn_7100a270f4 tests it).
  - The class header now has no placeholder.
- `CGrapplePointComponent`: `blackboard_ids` at **+0x48**, not +0x40. refl_Construct (0x7100823250) zeroes a word at +0x40, constructs the table at +0x48 and zeroes a word at +0x80. Those two words have a constructor write and no reader found, so they stay `pad_0x40` and `pad_0x80`.
- `CLogicActionTriggerComponent`: `blackboard_ids` (+0x68), constructed by fn_710090fee8 after the reflected `vLogicActions`. The class still gets no header, because `vLogicActions` (a `CRntVector<std::unique_ptr<CTriggerLogicAction>>`) has no spelling in `data/class_member_types.csv` yet.

Local views still in place: `CCharClassActivatableComponent_b48.cpp` (`UnkActivatable_b48`, the two renamed functions) and `CCharClassActivatableComponent.cpp` (the constructor view).

Census (`refl_families.py --census`): unchanged against #989's tip. reflection-declared stays at 6,819 and reflection-open at 3,717.
- CActivatableComponent leaves the list of first placeholders, where it was first for 76 functions, because its header now has none. Those 76 functions still stop at reflection-open one step further on: the table's value type is still the placeholder `UnkQualifiedId`, whose source pointer is a `UnkIdSource` with `vf_` slots.
- CGrapplePointComponent's 132 functions still stop at `pad_0x3d`. That pad now covers +0x3d..0x48, which includes the unread word at +0x40.
- The next step for these families is to name `UnkQualifiedId` (the strings give `CGameBBPropID`) and `UnkIdSource`.

Checks:
- `verify.py --regen gen_statics,gen_classes`: O 96405 -> 96405 (+0); O 96405, m 567, M 342, W 1; 0 regressions; policy 0 problems.
- A full `check.py`: 0 relocations mismatched; unchecked relocations at the ceiling (hand-written 12268, generated 27372); no REGRESSION or DUPLICATE line.
- `rename.py --check`: 0 problems. `decl_check.py --strict --base origin/main`: PASS. `struct_check.py --base origin/main`: PASS. `test_gen_statics`: 20 tests pass.
- `equiv_test.py --prune`: 0 of 895 rows taken out. `documented_unknowns.py --check`: 9 rows, each agreeing.

**Give TLayers and TActionInsertFlagset headers; spell the members that hold them (#989, 2026-12-06).**

Gives two more reflected flag sets a header of their own, following #983's `TEventPropsFlags`, so the class members that hold them can be spelled. This PR is stacked on #988 and has `main` (with #983) merged in.

- `include/base/global/timeline/TLayers.h`: `base::global::timeline::TLayers`, a u32 with a bit per value of the reflected enum `base::global::timeline::ELayer`. InitStatics_TimelineLayerEnums (fn_710006ab40) registers both.
- `include/game/TActionInsertFlagset.h`: `TActionInsertFlagset`, with no namespace, as the engine names it. It is a u32 with a bit per value of the reflected enum `EActionInsertFlags`. InitActionEnumStatics (0x7100b8e430) registers both.
- `tools/gen_types.py`: both added to `FLAGSET_HEADERS`. `src/reflection_types/flagset_types_00.cpp` now includes the two headers instead of defining the types.
  - `tools/tests/test_gen_types.py`: the header test now also accepts a namespaced flag set and checks its namespace.
- `data/class_member_types.csv`: a row for each type, pointing at its header.

With the types spelled, `gen_classes` writes 35 new class headers:

- `CCharClassGrabComponent` (`oAnimationLayers`, +0x90).
- `CCharClassTweakActionBaseTrack` (`oAditionalActionInsertFlags`, +0x30).
- The 33 classes derived from `CCharClassTweakActionBaseTrack` (the Tweak*, Fire* and AllowChaseTransition tracks).

Every member keeps its reflected name and type.

Not done: `CCharClassTimelineComponent`'s `eLayerInFrustumToLaunchInRandomDelayPolicy` is now spellable, but the class still gets no header. Its `eNextPolicy` (+0x58) is a `CTimelineComponent::ENextPolicy`, a nested enum of a class with no header yet.

A second commit regenerates the 35 classes' `src/reflection/` sources (`verify.py --regen gen_reflection`), which writes them in the declared-class form. That changes 35 files (389 insertions, 644 deletions). It changes no status and no `data/functions` row.

Census (`refl_families.py --census`), against this branch's base (#988 with `main` merged):

| Sub-family | Before | After |
|---|---|---|
| reflection-declared | 6,819 | 6,819 |
| reflection-open | 3,434 | 3,717 (+283) |
| reflection-undeclared | 11,887 | 11,604 (-283) |

The 283 functions leave reflection-undeclared but stop at reflection-open. Their first placeholder is `CCharClassTweakActionBaseTrack::pad_0x20` (+0x20..0x30, before `oAditionalActionInsertFlags`), which is now first for 271 functions. That gap is the next blocker for this family.

`check.py --update`:
- Through `verify.py --regen gen_types,gen_classes`; gen_types brings gen_functions_csv, gen_types again and gen_clones. O 96405 -> 96405 (+0); O 96405, m 567, M 342, W 1; 0 regressions.
- Through `verify.py --regen gen_reflection`. O 96405 -> 96405 (+0); 0 regressions; policy 0 problems.

A full `check.py` afterwards: 0 relocations mismatched (0 in generated files). The unchecked-relocation counts equal the ceiling (hand-written 12268, generated 27372). No REGRESSION or DUPLICATE line.

`equiv_test.py --prune`: 0 of 895 rows taken out. `documented_unknowns.py --check`: 9 rows, each agreeing.

No hand-written source uses a local view or an offset for these classes' flag-set members. `src/game_s1/fn_710006ab40.cpp` and two generated reflection sources forward-declare `struct TLayers`, which agrees with the new header.

**Name CCameraFX_Shake's elapsed time and stopped flag (#988, 2026-12-06).**

Names `CCameraFX_Shake`'s two placeholder members, the base state of every camera shake. Both names are inferred. This PR is stacked on #987.

- `+0x50 f32 elapsed` (was `field_0x50`): the time the shake has run.
  - fn_71010f3e94, the base reset, zeroes it.
  - fn_71010f3eb0, the base step, adds the frame's time to it, capped at the step fn_7100080e30 returns.
  - The random shake (fn_71010f27c0, fn_71010f2918) divides it by `fTime` to read `sFunction`'s curve.
- `+0x54 bool stopped` (was `field_0x54`): set once the shake has run its time.
  - The base reset clears it.
  - The base step sets it once `elapsed` passes a non-negative `fTime`.
  - fn_71010f2918 adds no offset while it is set.

Updated the hand-written users of the class: `src/game/CCameraFX_RandShake/CCameraFX_RandShake_Offset_ovb0131.cpp` and `src/game/CCameraFX_RandShake/fn_71010f2918.cpp`. Only names change, so no code changes. fn_71010f2918's `proved` verdict is keyed on the object's bytes and stays current.

Census (`refl_families.py --census`): unchanged. reflection-declared stays at 6,819 and reflection-open at 3,434, the same as this branch's base, #987.

- The 72 functions that had `field_0x50` as their first placeholder now stop one step earlier, at the base `CCameraFX::pad_0x18`. That is now the first placeholder for 84 functions.
- What is known of `CCameraFX` past `sID`:
  - `refl_Construct` (fn_71010f0fa8) zeroes three words at +0x18, +0x20 and +0x28 and a flag at +0x30.
  - The shake falloff (fn_71010f3f20) reads a centre (x, y) at +0x24 and the flag at +0x30 as "falloff enabled".
  - No writer of these turned up in the class's unit. Laying it out is left for a follow-up.

`check.py --update` (through `verify.py --regen gen_classes`): O 96405 -> 96405 (+0); O 96405, m 567, M 342, W 1; 0 regressions. `equiv_test.py --prune`: 0 of 895 rows taken out. `documented_unknowns.py --check`: 9 rows, each agreeing.

Hand-written sources that still use a local view of the shake's +0x50/+0x54, to move onto the class:

- `src/game/CCameraFX_Shake/CCameraFX_Shake_Ctor.cpp` (`field_0x50` as `u32`, `field_0x54`)
- `src/game/CCameraFX_MotionShake/fn_71010f1e24.cpp` (`time`, `paused`)
- `src/game/CCameraFX_OscillationShake/fn_7100767ba0.cpp` (`time`, `stopped`)
- `src/game/CCameraFX_Shake/CCameraFX_Shake_Falloff_ovb0108.cpp` (its own view of the shake)

**Lay out behaviortree::CDecorator's child (#987, 2026-12-06).**

Lays out `behaviortree::CDecorator`'s one member. The class is the base of CInverter, CRepeat, CRepeatIfFailed, CRepeatIfSuccess and CSuppressDecorator. This PR is stacked on #984.

- `+0x30 behaviortree::CBehavior* child`: the node the decorator wraps, which it owns. The name is inferred. Evidence:
  - fn_71003a4c38, the constructor, zeroes it and sets the base's `status` to 2.
  - fn_71003a4c74, the destructor, deletes it through its slot 0x10 and clears it.
  - fn_71003a4cc0 sets it, after pointing the child's `parent` (+0x20) at the decorator's weak handle. `CBehavior::parent`'s row already cites this.
  - fn_71003a4e6c and fn_71003a4e80 store the tree and the entity, then forward them to the child's slots 0x48 and 0x50, as CComposite does for its children.
  - fn_71003a4de8 calls the child's slot 0x98 for the copy.
- The 4 bytes at 0x2c are the alignment gap before the pointer. The generator leaves them to the compiler, so no pad remains.
- New member type `behaviortree::CBehavior*` in `data/class_member_types.csv`, declared ahead of the class.

Census (`refl_families.py --census`): reflection-declared 6,773 -> 6,819, reflection-open 3,480 -> 3,434 (before: this branch's base, #984).

`check.py --update` (through `verify.py --regen gen_classes`): O 96405 -> 96405 (+0); O 96405, m 567, M 342, W 1; 0 regressions. `equiv_test.py --prune`: 0 of 895 rows taken out. `documented_unknowns.py --check`: 9 rows, each agreeing.

No hand-written source uses a local view or an offset for the class; only `src/reflection/behaviortree_CDecorator.cpp` (generated) includes its header.

### Skipped from this batch

`CCameraCtrl` (`pad_0x11`, 68 functions) was skipped. Its constructor (fn_71010ed044) lays out about 35 members over 0x11..0x1d8, including six CRntVectors of element types not yet known. Only three of those members are reflected. Removing `pad_0x11` alone would leave `pad_0xd8` as the first placeholder for the same functions, so the whole class has to be laid out at once. That is well over the hour this batch allows per item.

**Lay out CTriggerLogicAction's entity (#984, 2026-12-06).**

Lays out `CTriggerLogicAction`'s one member, the base of every `C*LogicAction` (`data/class_members.csv`, regenerated with `gen_classes`):

- `+0x8 CEntity* entity`: the entity of the trigger that runs the action. The name is inferred and matches `CComponent::entity`. Evidence:
  - `refl_Construct` (fn_7100a56d98) and the base constructor (fn_7100a55aa4) zero it.
  - Virtual slot 3 (fn_7100a55ac0, the same slot in every logic action's table) stores its argument there.
  - fn_710090f828 (CLogicActionTriggerComponent) calls that slot on each of its actions, passing the component's `entity` (+0x30).
  - CLuaCallsLogicAction's step reads the entity's script and passes the entity to Lua.

The type is the existing `CEntity*` spelling, so no new member type was needed.

Census (`refl_families.py --census`): reflection-declared 6,706 -> 6,773, reflection-open 3,547 -> 3,480.

`check.py --update` (through `verify.py --regen gen_classes`): O 96405 -> 96405 (+0); O 96405, m 567, M 342, W 1; 0 regressions. `equiv_test.py --prune`: 0 of 895 rows taken out. `documented_unknowns.py --check`: 9 rows, each agreeing.

Hand-written sources that still use a local view of the action at +0x8, to move onto the class:

- `src/game/CLuaCallsLogicAction/CLuaCallsLogicAction_Step_b53.cpp` (`UnkLuaCallsAction_b53::entity`)
- `src/game/CCameraToRailLogicAction/CCameraToRailLogicAction_Step_b53.cpp` (`entity`, `void*`)
- `src/game/CForceMovementLogicAction/CForceMovementLogicAction_Apply_ovb0115.cpp` (`actor`)

No hand-written source includes `reflected/CTriggerLogicAction.h` yet.

### Found on the way, not done here

- **Item 1, the 0x38-byte member at +0x40 of `CActivatableComponent` and `CGrapplePointComponent`.** The type is already in the tree, unnamed, as `base::reflection::UnkReflRegistryMap` (`include/base/reflection/UnkReflStatics.h`).
  - The 0x38-byte type is laid out as follows:
    - `+0x0`: a bool, set once the table is filled.
    - `+0x8`: the owner's name.
    - `+0x10..0x38`: a keyed table. It holds 16-byte values and CStrId keys, with step 10, flags 0xe and an allocator.
  - The header's struct is incomplete. It stops at `step` and lacks the flags and allocator at +0x2c/+0x30.
  - It is built by fn_71008783a8 (`refl_RegistryMapInit`): one blackboard property name per registered reflected property, keyed by the property's name.
  - The same type sits at +0x68 of CLogicActionTriggerComponent (fn_710090f53c).
  - No name for it has a source, so it was not renamed or laid out.
- **Item 2, `CCharClassBaseTriggerComponent` +0x58.** It is a bool that the constructor (fn_7100a49234) sets to true.
  - It is not reflected.
  - No reader turned up in the unit (0x7100a461c0..0x7100a4983c), where the component keeps its char class at +0xa0 (fn_7100a46e00).
  - With no name, it stays a pad.

**Correct three stale header comments the reflection read noted (#986, 2026-12-06).**

Three stale header comments the 2026-12-06 read of `reflection-declared` noted (its close call J6), comments only:

- `include/base/global/CRntFile.h`: the opening comment still said only the members hand-written functions touch are spelled out and that names and layout are placeholders. Every member is declared and typed since the layout work on the type; the names are inferred from the code, which is what the comment now says.
- `include/base/global/CRntString.h`: "Member names are placeholders inferred from the code" becomes "Member names are inferred from the code".
- `include/game/ComponentFunction.h`: the comment named the vector `CCharClassComponent::entries`; the member is `functions`.

No code changes; nothing that matches changes.

**Record the 2026-12-06 sampled read of reflection-declared: pass, 20 of 20 (#985, 2026-12-06).**

Records the 2026-12-06 sampled read of the reflection-declared sub-family as one row of `data/family_reads.csv`.
No other file changes.

**Verdict: pass, 20 of 20 on the strict reading** (seed 2026120601, population 6,706, generator commit
0f47c30aa299). The independent reader followed `tools/refl_families.py`'s reach, as the two previous readers did:
the class and its whole base chain, the types a declaration names (template arguments included), members held by
value transitively, and the inline code the text names or implies.

- The previous read's failure is fixed: `CEvent::props` is now a `TEventPropsFlags`, defined once in
  `include/base/global/timeline/TEventPropsFlags.h` (#983). Its close call is fixed too: IAllocator's owner thread
  is an `nn::os::ThreadType*`, with `base::AnyThread()` for the all-bits value (#982).
- The 20: 5 refl_Destroy, 3 refl_GetClass, 3 `CClass::CClass<T::refl_Description>`, 3 refl_AddFields (one
  registers three fields), 2 refl_Equals, 1 refl_Hash, 1 refl_TypeOf, 1 refl_AddAttributes, 1 refl_CopyAssign and
  1 refl_MoveAssign. The classes are timeline tracks and events, a query filter, a behaviour-tree action,
  `GUI::IDisplayObjectTrack`, and three character-class components. The components are the first ones sampled:
  `CCharClassComponent` -> `CActorComponentDef` -> `CBaseObject`, with `CRntVector<ComponentFunction>` ->
  `ComponentMessage` -> `CRntFile`. All of them read clean.
- 13 of the 20 reach documented unknowns, each with its comment: IAllocator's five slots, CVariable's and
  CFunction's rows, and `CActorComponentDef::field_0x21`. None of them fails a function.

**Close calls, not counted.** Counting all of them gives 7 of 20.
- `StringPoolStorage`'s aligned byte storage. The comment explains it. Reached by 13.
- `CPointerType`'s SlotFn accessors. Reached by 2.
- Stale comments in reached headers. `include/base/global/CRntFile.h:7-8` and `CRntString.h:7-8` still call their
  member names placeholders, though every member is named and typed. `include/game/ComponentFunction.h:3` calls
  the type an element of `CCharClassComponent::entries`, but the member is `functions`. They are reached by 3
  (through CRntFile and ComponentFunction) and by 13 (through CRntString). Fixing these comments is cheap
  follow-up work.
- The SlotFn construct slot, `InlineValue`'s u64 storage, `CFunction::invoker_data` and `TypedValueRef::value`.
  These were judged erasures, as in every earlier read.

**Worth a look before the next read (outside this sample).** The animtree headers merged in #981 keep
`void* owner`, `void* blend_node` and `void* blend_control`, with comments saying their pointee types are not
known. That is an unknown kept as void* rather than a documented unknown. The placeholders listed in earlier reads
(`fn_710009ec00`, `UnkRefl_fn_` and the address-form macros in CClass.h, `UnkReflList`/`UnkStrIdTable` in
ReflectedAttributes.h, and others) are still there and still outside what any sampled function reaches.

**Type CEvent::props as TEventPropsFlags, declared once in a header (#983, 2026-12-06).**

`base::global::timeline::CEvent::props` is now typed `TEventPropsFlags`, the engine's reflected flag set, instead of `u32`. The third 2026-12-05 sampled read of `reflection-declared` (#980) failed 18 of 20 on this one member, through `CCharClassStopDarknessEvent` and `CCharClassSetActionEvent`.

**The type.** `TEventPropsFlags` is reflected under that name, with no namespace, by RegisterEEventPropsAndTEventPropsFlagsTypes (fn_710006a210). It is a flag set over a u32: its two converters pair it with the reflected u32 type, and its value is 32 bits compared whole. It holds one bit per value of the reflected enum `EEventProps`. fn_7100069a34 registers that enum's value names:

- `Layer_0` to `Layer_7`: values 0 to 7, the low byte.
- `Discardable`: value 8, bit 0x100.
- `DiscardableOnSync`: value 9, bit 0x200.

The new header documents these names. It declares no constants, because no code in the tree tests the bits by name yet.

**One declaration.** Before this change, the type was defined only inside the generated `src/reflection_types/flagset_types_00.cpp`, so no header could name it. Now:

- `include/base/global/timeline/TEventPropsFlags.h` defines it, with the same definition the generator wrote: `u32 bits = 0` and a whole-value `operator==`.
- `tools/gen_types.py` has a `FLAGSET_HEADERS` map (flag set name -> header). It follows the pattern of the existing `CLASS_ELEMENT_HEADERS`. `flagset_definition` writes that header's `#include` instead of defining the type. A new test, in `tools/tests/test_gen_types.py`, checks that each mapped header defines the type as the generator would.
- `src/reflection_types/flagset_types_00.cpp` is regenerated through `verify.py --regen gen_classes,gen_types`, and now includes the header.
- `data/class_member_types.csv` has a new `TEventPropsFlags` row (4 bytes, align 4, the header). `data/class_members.csv` types `props` with it. `include/reflected/base/global/timeline/CEvent.h` is regenerated.

`gen_classes.py`, `gen_reflection.py` and `refl_families.py` are unchanged.

**The same pattern elsewhere.** No other row in `data/class_members.csv` keeps a flag set or enum as its underlying integer. Three reflected fields have a flag set type that the generator cannot spell yet:

- `CCharClassGrabComponent::oAnimationLayers` (`base::global::timeline::TLayers`)
- `CCharClassTimelineComponent::eLayerInFrustumToLaunchInRandomDelayPolicy` (`TLayers`)
- `CCharClassTweakActionBaseTrack::oAditionalActionInsertFlags` (`TActionInsertFlagset`)

Those three classes have no generated header for that reason. Giving `TLayers` and `TActionInsertFlagset` the same treatment (a header, a `FLAGSET_HEADERS` entry and a `class_member_types.csv` row each) would bring three new classes into `include/reflected/`. That is left for a pull request of its own.

**Type the allocator owner thread as nn::os::ThreadType* (#982, 2026-12-06).**

Gives the allocator interface's owner-thread value its real type, `nn::os::ThreadType*`, in place of `void*` (and `u64` in the sub-allocator's helper). Type change only; no function's status changes.

- `base::IAllocator::SetOwnerThread` and `GetOwnerThread` (`include/base/global/CRntVector.h`) take and return `nn::os::ThreadType*`, with a forward declaration `namespace nn::os { struct ThreadType; }` beside them. `base::BlockPool`'s overrides follow.
- The "any thread" value (all bits set) has one spelling, `base::AnyThread()`, an inline function declared once beside the interface. The comments there use it. It replaces the `(u64)-1` that `fn_71000839c0` and `fn_7100083a10` wrote, and the sub-allocator's `-1` initial value.
- `base::UnkSubAllocator` and `base::UnkDefaultAllocator` (`include/base/UnkDefaultAllocator.h`): slots 0x30 and 0x38 (the interface's set and get) are typed `nn::os::ThreadType*`; the sub-allocator's member at +0x28, which starts as "any thread", is `nn::os::ThreadType*` (name unchanged: a rename goes through `rename.py`); `fn_710008314c` takes `nn::os::ThreadType*` instead of `u64`.
- `fn_71000839c0` passes `nn::os::GetCurrentThread()` or `base::AnyThread()` with no cast.

Evidence: `nn::os::GetCurrentThread()` returns `nn::os::ThreadType*`, and `fn_71000813a4` compares the stored value with it (already stated in the interface's comment).

Sites left alone: none in `src/`, `include/` or `drafts/`. The lifted sources under `src/lifted/` are generated and untouched. The other `nn::os::GetCurrentThread()` calls in `src/` and `drafts/` discard the result and do not hold this value. `data/class_members*.csv`, `include/reflected/` and the generators are untouched.

check.py summary: "97315 functions in src/: O 96405, m 567, M 342, W 1" (unchanged from main); no REGRESSION, DUPLICATE or RELOC line. `equiv_test.py --prune` took out 0 of 895 rows; `documented_unknowns.py --check` passes; no `data/functions` rows changed.

**Declare animtree::CAnimTreeNode's and animtree::CAnimTreeControl's members (#981, 2026-12-06).**

Declares every member behind `animtree::CAnimTreeNode`'s `pad_0x28[0x40]` (0x28..0x68) and `animtree::CAnimTreeControl`'s `pad_0x28[0x28]` (0x28..0x50), the two classes derived from `animtree::CAnimTreeElement` (#978). Neither class reflects a field (`refl_AddFields` is empty in both), so every name is inferred and says so. The evidence is by address; the full text is in each row of `data/class_members.csv`.

### `animtree::CAnimTreeNode`

| Offset | Type | Name | Evidence |
|---|---|---|---|
| 0x28 | `void*` | `blend_node` | refl_Construct (fn_71002dfc34) zeroes it. Slot 8 of the derived node tables (fn_71002e0740, fn_71002e21d0, fn_71002e4620, fn_71002e8310, run by the set-up slot 7) allocates an engine animation object, registers it with fn_71002dba54 in the tree's graph and stores the result here. The update, slot 17 (fn_71002dfbec), calls the pointee's slot 0x30 with the context's first float. The tree's constructor connects two linked nodes' objects through slot 0x40, and CLayerNode's update (fn_71002e465c) sets the pointee's +0x38. The pointee's type is not known yet. |
| 0x30 | `animtree::CAnimTreeNode*` | `parent` | Zeroed by refl_Construct. fn_71002dfa18 (adding a child) stores the node in the child's +0x30, then appends the child at 0x38. fn_71002df91c and fn_71002df844 multiply the weight by the parent's global weight, or by 1.0 when it is null. |
| 0x38 | `base::global::CRntVector<animtree::CAnimTreeNode*>` | `children` | refl_Construct builds it with growth step 10, grow on access, flags 0x40 and the default allocator. The destructor fn_71002df74c clears it and frees the array. fn_71002dfa18 appends to it with PushBack's growth. fn_71002df7f4, fn_71002df844, fn_71002df91c, fn_71002dfb0c and fn_71002dfb6c walk it. fn_71002dfaf0 sets a child's weight by index. |
| 0x60 | `f32` | `weight` | Zeroed by refl_Construct. fn_71002dfaf0 stores a child's weight here. The two recompute functions multiply it by the parent's global weight. The tree's constructor sets the root's to 1.0. |
| 0x64 | `f32` | `global_weight` | Zeroed by refl_Construct and by slot 10 (fn_71002df9f4). The recompute functions store the product here when it changes, and toggle `active` with slots 0x58/0x60. CAnimatedNode's update (fn_71002d2aa0) reads it. |

These are the leads from `data/names.csv`'s note on CAnimTreeNode_RecomputeGlobalWeightOptionallyRecursive, now checked against the code. One correction: the children are a whole `CRntVector`, not just a data pointer and count.

### `animtree::CAnimTreeControl`

| Offset | Type | Name | Evidence |
|---|---|---|---|
| 0x28 | `void*` | `blend_control` | Zeroed by refl_Construct (fn_71002d6344) and the constructor fn_71002d5f6c. Slot 8 of derived control tables (fn_71002e2804, fn_71002e3b80) allocates an engine object, registers it with fn_71002dbb50 and stores the result here. Slot 18 (fn_71002d6310) returns it. The update (fn_71002d61c0) writes the blend weight to the pointee's +0x8, and fn_71002d603c, fn_71002d60dc, fn_71002d60c4, fn_71002d6004 and fn_71002d6050 read or write that weight. A positive weight means "on". |
| 0x30 | `f32` | `blend_in_time` | CBoneControl's slot 10 (fn_71002e289c) copies `CBoneControlDef`'s reflected `fBlendInTime` (+0x20) into it. fn_71002d6074 sets it and the next member together. fn_71002d60e8 (switching on) blends in over it, or sets the weight to 1.0 at once. |
| 0x34 | `f32` | `blend_out_time` | The same function copies `fBlendOutTime` (+0x24) into it. fn_71002d6150 (switching off) blends out over it, or zeroes the weight at once. |
| 0x38 | `u32` | `blend_direction` | fn_71002d60e8 stores 0 and fn_71002d6150 stores 1. The update reverses the weight (one minus) when it is nonzero. No constructor sets it: it is unset in the original until the first blend, and the comment says so. |
| 0x3c | `f32` | `blend_elapsed` | Zeroed by both constructors and restarted by each blend. The update advances it by the frame time, up to the duration. |
| 0x40 | `f32` | `blend_duration` | Set to the blend-in or blend-out time when a blend starts. The update divides by it, using 1.0 when it is within 0.001 of zero. |
| 0x44 | `bool` | `blending` | Set when a blend of nonzero length starts. Cleared when it ends, by fn_71002d60c4 (setting the weight directly), and by an immediate switch-off. |
| 0x48 | `f32` | `time_left` | Set to -1.0 by the constructors, slot 10 (fn_71002d5fdc) and slot 15 (fn_71002d6004, switch on). While the control is on, the update switches it off (slot 0x80) at 0, and otherwise counts a positive value down to 0. No writer of a positive value was found in this unit. |
| 0x4c | `bool` | `stopping` | Set by fn_71002d6150 when a blend out starts. Cleared by the constructors and fn_71002d60e8. fn_71002d6004 and fn_71002d6074 treat the control as on only while the weight is positive and this flag is clear. |

New member types are two rows in `data/class_member_types.csv`, with no generator change: `animtree::CAnimTreeNode*` (forward-declared) and `base::global::CRntVector<animtree::CAnimTreeNode*>` (includes `base/global/CRntVector.h`).

**Sources not moved to the typed members.** The hand-written views in `src/game/animtree/CAnimTreeNode/` and `src/game/animtree/CAnimTreeControl/`, and the ones in `CLayerNode_Update.cpp` and `fn_71002dfb0c.cpp`, call virtual slots 0x50 to 0x90. The generated classes do not declare those slots yet, and `CAnimTreeNode_RecomputeGlobalWeightOptionallyRecursive` and `fn_71002dfaf0` keep their symbols' parameter types through declarations shared with other units. Moving them needs `data/class_methods.csv` virtual rows for the animtree slots first, which is a follow-up of its own.

**Reusable:** both pointees at +0x28 come from the same pattern. A derived class's slot 8 allocates an engine object and registers it through fn_71002dba54 (nodes) or fn_71002dbb50 (controls) in the 0x118-byte graph object at the tree's +0x70. Typing that engine graph (0x710014xxxx, `src/game_s1/fn_710014a86c.cpp`) would type both members.

**Sampled read of reflection-declared (third, 2026-12-05): fail, 18 of 20 (#980, 2026-12-06).**

One row in `data/family_reads.csv`: a sampled read of the reflection-declared sub-family at generator commit
0f47c30aa299, by an independent subagent that wrote none of the code. Sample:
`tools/refl_families.py --version 2.1.0 --sample reflection-declared --seed 2026120503`, 20 of the 6,649 functions
(up from 5,310 at the previous read).

**Verdict: fail, 18 of 20 on the strict reading.** 20 of 20 if a flags word kept as a `u32` is not counted (how
the three earlier readers who saw it judged it); 8 of 20 if the close calls below are counted too.

What the previous read failed on is fixed, all four pieces: `CTypedValue::type` is a `const CType*`,
`CFunction::invoker` a typed `FunctionInvoker`, `TypeConverter`'s `from`/`to` are `u64` name keys (header renamed
`base/reflection/TypeConverter.h`), and `BlockPool` is a final class deriving from `IAllocator` with its slots
declared as overrides, no hand-held vtable pointer.

What fails, both on one shared piece: `base::global::timeline::CEvent::props`
(`include/reflected/base/global/timeline/CEvent.h:29`, generated from `data/class_members.csv`) is a `u32` whose own
comment says it is a `TEventPropsFlags`. The engine reflects that type, and this tree defines it, but only locally
in `src/reflection_types/flagset_types_00.cpp`, so no header can name it. It fails
`CCharClassStopDarknessEvent::refl_TypeOf` and `CCharClassSetActionEvent::refl_Destroy` through their base class.
This is a close call: a flagset is represented as a `u32`, and earlier reads noted it without counting it. But the
header names a type the engine has, which is the case the strict rule describes.

What would fix it: declare `TEventPropsFlags` in a header under `include/` (moving the struct out of
`flagset_types_00.cpp`, or a flagset template over `EEventProps`) and give `CEvent::props` that type in
`data/class_members.csv`, then regenerate.

The 18 passes: 5 `refl_Equals`, 3 `refl_Hash`, 3 `refl_TypeOf`, 3 empty `refl_AddFields`, 2 `refl_GetClass`,
1 `refl_AddAttributes` and 1 `refl_Destroy`, of timeline tracks, one query filter and one behaviour-tree action.
12 of the 20 reach documented unknowns (IAllocator's five slots and BlockPool's overrides of them; 10 of the 12 also
reach `CVariable::field_0xa9` and `CFunction::field_0xb1`/`vf_0x20`). Each has its comment, and none fails a
function.

Close calls not counted:
- `IAllocator::SetOwnerThread(void*)` and `GetOwnerThread()` use `void*` for a thread that the comment says is
  compared with `nn::os::GetCurrentThread()`, with -1 meaning any thread. The header names no type for it. 12
  functions reach it.
- `StringPoolStorage` keeps the pool as aligned bytes, and its comment explains why. 12 functions reach it.
- `CPointerType`'s `SlotFn` accessors. 1 function reaches them.
- Erasures, as earlier reads judged them: `CType`'s `SlotFn` construct slot, `InlineValue`'s `u64` storage,
  `CFunction::invoker_data` and `TypedValueRef::value`.

Placeholders seen outside every sampled function's reach:
- In `CClass.h`: `fn_710009ec00`, `UnkRefl_fn_`, the address-form getter macros and
  `ReflectedObjectDestructorFirst::vf_0x10`.
- `TypeConverter.h`'s `g_unk_7101d5bdc8` and `fn_71000a16c4`.
- In `ReflectedAttributes.h`: `UnkTunable`, `UnkReflList`, `UnkReflStringList`, `UnkStrIdTable` and the
  offset-cast string helpers.
- `ReflectedFields.h` includes `game/UnkTU36.h` and `UnkTU89.h`.
- `BlockFreeList.h`'s `g_block_pool_vtable`, which nothing uses now.
- `CRntVector.h`'s `fn_7100083b60` to `fn_7100083c30`.
- `CRntString.h` still has a comment saying its member names are placeholders, which is no longer true.

**Declare CCharClassGrapplePointComponent's bAutoEnableGlow (#977, 2026-12-05).**

Declares the member behind `CCharClassGrapplePointComponent`'s `pad_0x58`: `bool bAutoEnableGlow` at 0x58, so the class has no pad left. The bytes 0x59..0x60 are only padding before `sGrappleDragWide`, a CStrId at 0x60 that needs 8-byte alignment, so the generator leaves them out.

- **Name:** the reflected property's name, so the name has a source.
- **Evidence (by address):**
  - refl_Construct (fn_7100816cb8) sets the byte to true, the property's default.
  - fn_7100816d34 reads the same byte. It is the `_m_bAutoEnableGlow_GetterFunction` invoker that refl_AddFields registers for the property.
- **Files:** one row in `data/class_members.csv`, and the regenerated `include/reflected/CCharClassGrapplePointComponent.h`.

**Keep gen_classes' member type spellings in a data file (#979, 2026-12-05).**

`tools/gen_classes.py` kept the spellings of member types in a table in its code. Every layout pull request that needed a new type (`CActor*`, `behaviortree::CBehaviorTree*`, `base::global::CRntVector<ComponentFunction>`, ...) edited that table, which counts as a change to the generator. That made every recorded sampled read of the reflection family stale (`tools/progress.py`: `GENERATORS`, `family_states`) although the generator's logic had not changed.

- New `data/class_member_types.csv` (`spelling,size,align,declaration,note`, 10 rows, in the order the table had them; sizes and alignments in hex like `data/class_members.csv`). It holds the ten hand-added spellings; the `note` column carries the comments that sat above each entry. `declaration` is empty, a header under `include/` (ends in `.h`) or a forward declaration.
- `gen_classes.py` reads it (`spellings_from_rows`) and checks each row: all columns present, non-empty spelling, size and alignment lowercase hex, size positive, alignment a power of two, no duplicate spelling, no spelling that is a built-in one. An error names the file and line. The built-in part (the `MEMBER_TYPES` types and the integer spellings) stays in code. `SPELLINGS` has the same entries as before.
- The usage text of `gen_classes.py` describes the file (`docs/commands.md` regenerated) and `docs/reference.md` says a new member type is a row there.
- Tests in `tools/tests/test_gen_classes.py`: good rows, each validation failure, and that the file's entries are loaded.
- `data/class_member_types.csv` is added to `DECOMP_PATHS` in `.github/workflows/check-local.yml` (beside `class_members`), as `tools/tests/test_decomp_paths.py` requires: it is an input of the check.
- #978's `animtree::CAnimTreeElementDef*` spelling, merged from `origin/main`, is now a row of the file (10 rows), so no hand-added entry is left in code; #978's test needed no change.

Generated output is identical: `gen_classes.py --check` is clean, nothing under `include/reflected/` changed, and the "Generated by" line of the headers is untouched (it does not list its inputs exhaustively either, so it was left alone).

What it means for the sampled reads: the reflection family's generators (`tools/gen_reflection.py`, `tools/gen_classes.py`, `tools/refl_families.py`) are unchanged in rule by a new type, but a new row in `data/class_member_types.csv` touches none of them, so it does not make a read stale. This is how `data/class_members.csv` is already treated: its rows change the output as well, and are data, not generator changes. Editing the loader or the validation in `gen_classes.py` still counts as a generator change, as it should. `tools/progress.py` is not changed.

Checks run: `unittest tools.tests.test_gen_classes tools.tests.test_progress_names` (49 tests), `gen_classes.py --check`, `gen_commands.py --check`, `policy_check.py`, `decl_check.py --strict --base origin/main`.

**Declare animtree::CAnimTreeElement's definition, owner and active flag (#978, 2026-12-05).**

Declares the three members behind `animtree::CAnimTreeElement`'s `pad_0x10` (0x10..0x28). Each name is inferred, so it is its own tier. The evidence is by address.

| Offset | Type | Name | Evidence |
|---|---|---|---|
| 0x10 | `animtree::CAnimTreeElementDef*` | `def` | The constructor fn_71002dba08 and refl_Construct fn_71002dbc04 zero it. Slot 7 (fn_71002dbb88) stores its first argument here, stores its second at 0x18, then calls slot 0x40. fn_71002dba48 returns the address of the pointee's +0x8, which is where `animtree::CAnimTreeElementDef` keeps its reflected `sName`; its callers read it as a CStrId (fn_71002d57ac, CAnimationComponent's action-started handler). CAnimatedNode's set-up (fn_71002d24cc) reads its CAnimatedNodeDef members through this pointer. |
| 0x18 | `void*` | `owner` | Zeroed by the same two functions. Slot 7 stores its second argument here, beside the definition. fn_71002dbb7c returns the pointee's +0x68; fn_71002d24cc gives that to its bone filter as the skeleton and reads its +0x220. The pointee's type is not known yet. |
| 0x20 | `bool` | `active` | Cleared by the same two functions and by slot 10 (fn_71002dba40). CAnimTreeNode_RecomputeGlobalWeightOptionallyRecursive (fn_71002df91c) sets it and calls slot 0x58 when the node's global weight becomes positive; when the weight falls to zero, it clears it and calls slot 0x60. |

The generator can now spell `animtree::CAnimTreeElementDef*`. Like `behaviortree::CBehaviorTree*`, it is forward-declared in its namespace ahead of the class. The change is one entry in `tools/gen_classes.py`'s SPELLINGS, plus a test in `tools/tests/test_gen_classes.py`. The test checks the member line and that the forward declaration comes before the class's namespace.

Regenerated headers: `CAnimTreeElement.h` now has its members and offset static_asserts. `CAnimTreeNode.h` and `CAnimTreeControl.h` now begin their own pads with `alignas(8)`, because the base's declared bytes end at 0x21.

**Declare CSceneComponent's render layer and visibility flag (#975, 2026-12-05).**

`CSceneComponent` (0x48 bytes, on `CComponent`) gets its two members. Before, the generator covered 0x3d..0x48 with `pad_0x3d[0xb]`. The pad was not just the alignment gap after `CComponent::draw_debug` (0x3c); it held real bytes. The generator rule is unchanged: 0x3d..0x40 is the alignment gap before the first member, and the generator already leaves it out.

Rows in `data/class_members.csv`, then `tools/verify.py --regen gen_classes`:

| Offset | Member | Type | Tier | Evidence |
|---|---|---|---|---|
| 0x40 | `layer` | u32 | inferred | The constructor fn_71009f1910 zeroes it. CFXComponent's fn_710114fa60 passes it as the layer argument to fn_7100219ae0, which puts a scene node on a render layer (game/UnkRenderManager.h), once for each of the component's two scene nodes. |
| 0x44 | `visible` | bool | inferred | The constructor sets it. fn_71009f194c (slot 8 of the component tables) sets it after CComponent's fn_71010c4228. fn_71009f19b0 stores a new value and, while the owner is visible, passes it to slot 0x168. fn_71009f1988 returns it together with the owner's visibility, CActor's +0x1b3, which CActor's reflected `SetVisible` invoker (fn_710023e9e4) sets. fn_71009f19e4 passes the owner's visibility to slot 0x168 while it is set. |

There are no documented-unknown rows and no placeholder left in the class.

Ten generated headers change: `CSceneComponent.h` itself and nine derived classes. The derived classes' leading pads are now `alignas(4)`, because the base's declared bytes end at 0x45.

### Census (`refl_families.py --census`)

| | reflection-open | reflection-declared |
|---|---|---|
| Before (origin/main with #973) | 3,800 | 6,453 |
| After | 3,790 | 6,463 |

10 functions move: CSceneComponent's own. The other 89 that `CSceneComponent: pad_0x3d` was first for are now gated by their own classes' pads: CFXComponent, CModelUpdaterComponent, CAreaFXComponent and the other derived classes. Each of those needs its own layout.

### Gates

- check: 97315 functions in src/: O 96405, m 567, M 342, W 1. There is no REGRESSION, DUPLICATE or RELOC.
- verify --regen gen_classes: PASS.
- The other gates all pass: equiv prune (0 of 895), decl_check --strict --base origin/main, struct_check --base origin/main, fakematch --unset --strict, rename --check, gen_commands --check, gen_classes --check, documented_unknowns --check and policy_check.
- No drafts or tools changed.

**Declare CCharClassMovementComponent's fPhysicsVelocityFriction (#976, 2026-12-05).**

Declares the one member behind `CCharClassMovementComponent`'s `pad_0x59`: `f32 fPhysicsVelocityFriction` at 0x5c. The bytes 0x59..0x5c are only the float's alignment, so the generator now leaves them out.

- **Name:** the reflected property's own name, so it is a name with a source, not an inferred one.
- **Evidence by address:**
  - refl_Construct (fn_710097b304) zeroes the word at 0x5c, which is the property's default (0.0f).
  - fn_710097b370 reads the same word. It is the `_m_fPhysicsVelocityFriction_GetterFunction` invoker that refl_AddFields registers for the property.
- **Changed files:** one row in `data/class_members.csv`, and the regenerated `include/reflected/CCharClassMovementComponent.h`, which gains an offset static_assert for the member.

**Tie overrides of documented-unknown slots to the base's row; declare the pool's five (#974, 2026-12-05).**

A derived class's override of a documented-unknown virtual slot is now covered by the base class's row in `data/documented_unknowns.csv`. With that in place, `base::BlockPool` declares again the five overrides that #972 could only list in a comment by address.

**The rule** (`tools/dread/documented_unknowns.py`, module docstring; `spans()` and the new `override_problems()`). A declaration in a class D of a function named like a listed slot (`vf_0x..` / `vf_<n>`) of a row `C,vf_...` is tied to that row when all of the following hold:
- it is declared directly in D's own block (not in a nested type, not as a use), and followed by a parameter list;
- it is marked `override` (after optional `const`, `volatile`, ref-qualifier or `noexcept`), and is not `static`, `friend`, `typedef` or `using`;
- D derives from C:
  - D's block names exactly one base;
  - that base resolves to C from where it stands, or to exactly one class of the tree (by its full name), every definition of which derives from C by the same rule, step by step (at most eight steps);
  - every class on the way has exactly one base, so the override cannot belong to a second base's slot of the same name;
  - a base the pattern cannot read (a template argument list, a call, a macro) refuses;
  - a direct base also refuses when the text gives C's short name to another type;
- exactly one listed class qualifies for that name.

The tree is read from the repository's own declarations (`Hierarchy`, built once, on first need).

The comment is required. `tools/documented_unknowns.py --check` fails a tied override unless the comment directly above it says "Documented unknown" and names the row as `Class::member`, for example `// Documented unknown (base::IAllocator::vf_0x60): slot 12, empty here (0x7100075758).` That way a reader of the derived class is told what the slot is.

These stay placeholders:
- a same-named function without `override`;
- a data member, or a static function;
- an override in a class that does not derive from C;
- an override in a class with two bases;
- a qualified use `D::vf_..`;
- a use through a variable of D's type.

The tree guard (one type per listed class's short name) and the pinned `uses` are unchanged.

**Tests** (`tools/tests/test_documented_unknowns.py`, class `Overrides`). The existing tests are unchanged and pass. The new cases:
- accepted: an override in a direct derived class, `final` and `public` included;
- accepted: an override through a two-step base chain read from a temporary tree;
- not accepted:
  - an override in an unrelated class, in a class with no base, or in a class whose base of the same name is in another namespace;
  - a class named like C in another namespace;
  - a declaration without `override`, a non-virtual function, a data member, a static function, or a nested type's member;
  - two bases, a template base, or a base the tree defines twice with one definition not deriving;
- not tied: a use through a variable of the derived type;
- the check fails when the comment is missing, does not name the row, lacks the mark, or is separated by a blank line;
- an untied same-named function is left to the placeholder figures.

**Source.** `include/base/BlockPool.h` declares `vf_0x60`, `vf_0x68`, `vf_0x70`, `vf_0xb0` and `vf_0xb8` as overrides, in table order. Each has its comment and its implementation's address (0x7100075758, 0x710007575c, 0x7100075760, 0x71000757e0, 0x71000757e8). The comment that called them undeclared is gone.

**Rule text.**
- `docs/reference.md`, the documented-unknown decision row: one sentence, labelled as the coordinator's reading of the owner's 2026-12-05 decision, not the owner's words.
- `CLAUDE.md` ("Names") and `CONTRIBUTING.md` (step 6): one sentence each, where they state the rule's scope.

**Not changed: the offset asserts.** The tool still ties no name inside a header's `static_assert(offsetof(C, m) == ...)`. That is why #968 made `gen_classes.py` leave out the offset assert of a documented-unknown member. The change for that would be one more tie in `spans()`: `offsetof(C, m)` (and `&C::m` already counts), where `C` resolves to the listed class. It is not made here. It does not fall out of this change, and `gen_classes.py` is left alone.

**Give the property bag its own header and typed members (#973, 2026-12-05).**

The property bag that `ComponentFunction::params` points to now has its own header, `include/game/PropertyBag.h`, and typed members. Before, it was `unk_prop_bag::UnkPropBag` in `src/game_s7/UnkPropBagS7.h`. That placeholder was the first one in reach for 618 reflection functions. With it gone, 562 of them move from `reflection-open` to `reflection-declared`. The other 56 now stop at a later placeholder, for example the billboard component's own pads.

The name is inferred. mercury-engine-data-structures calls the field `params` and gives it no type name, and the header says so. There is no namespace.

### Layout (0x88 bytes; destroyed by fn_710050e8e4)

| Offset | Member | Type | Evidence |
|---|---|---|---|
| 0x0 | `records` | `CRntVector<PropertyRecord>` | The writers (fn_710033187c f32, fn_710050f4ac bool, fn_710050e4dc string, fn_7100aa3b9c u32, fn_7101076a90 vector) append one record per value. The readers search it by key. |
| 0x28 | `stream` | `base::global::CRntFile` | The writers write each value into it. The readers seek to the record's position and read back. This replaces `UnkLock`. |
| 0x60 | `names` | `CRntVector<base::global::CStrId>` | The destructor frees it as a vector of CStrId and matches byte for byte. |

`PropertyRecord` (0x18 bytes):
- `position`: the value's offset in the stream.
- `key`: the 64-bit key of the name's CStrId.
- `kind`: the kind letter. The readers compare it with 'f', 'i', 'b' and 's'.

The member names are inferred from use.

### Views merged

- **The writer's parallel view** (`UnkRecordWriter`/`UnkRecordEntry` in the writer header) is gone. `src/game_s7/PropertyBagWriterS7.h` writes through `records`, `stream` and `names`.
- **The draft's redefinition** in `drafts/game/UnkTU2704/fn_710112bce8.cpp` (`UnkPropBag`/`UnkPropEntry`) now uses `PropertyBag`/`PropertyRecord`.
- **The record views in src** (`FindRecord_*` and friends in about ten units) now use `PropertyRecord` and `kind`/`position`.

One old view is kept, with a one-line comment. `WriteValue` (in `src/game_s7/PropertyBagWriterS7.h`) treats `names` as `base::UnkStrIdVec`, because the original grows it through the out-of-line Reserve (fn_710000542c). That covers fn_710033187c, fn_710050f4ac, fn_7100aa3b9c, fn_7101076a90 and fn_710050e4dc.

### Renames

There is no alias. Every user was renamed mechanically:
- `unk_prop_bag::UnkPropBag` → `PropertyBag`, and the namespace is gone.
- `src/game_s7/UnkPropBagS7.h` → `PropertyBagS7.h`, and `UnkPropBagWriterS7.h` → `PropertyBagWriterS7.h`.
- The helpers: `Key` → `BagKey`, `UnkName` → `UnkBagName`, `UseName` → `UseBagName`, `UnkPair` → `UnkBagPair`. The old names collided with other headers once the namespace went.

`baseline.py compare` over every changed source and every includer of the touched headers: 957 files. 4 changed, and only their qualified names: the four writers lose their `unk_prop_bag::` prefix, with 0 differing instructions. fn_710050e4dc (99.2%) and fn_7100c9b784 (86.8%) are as before, and their `proved` verdicts still hold.

### Not done

- Five drafts still read `records.data` through their own local record structs (`UnkBagValue_*`/`UnkPropValue_*`): fn_71011715d0, fn_710116ed2c, fn_71003308b0, fn_7100b90740 and fn_7100b8f764. Their member uses are renamed.
- The note for 0x7100dfb758 in `data/names.csv` still says "UnkPropBag" in prose. It was not edited by hand.

### Gates

- check: 97315 functions in src/: O 96405, m 567, M 342, W 1. There is no REGRESSION, DUPLICATE or RELOC.
- The other gates all pass: equiv prune (0 of 895), decl_check, struct_check, fakematch --unset --strict, rename --check, gen_commands --check, gen_classes --check, documented_unknowns --check and policy_check.
- drafts build-check: 2065 of 2104, up from 2064.
- Census (`refl_families.py --census`):

  | | reflection-open | reflection-declared |
  |---|---|---|
  | Before | 4,362 | 5,891 |
  | After | 3,800 | 6,453 |

**Declare the allocator interface's slots 12 to 24 and the block pool's slot 25 (#972, 2026-12-05).**

The allocator interface (`base::IAllocator`, `include/base/global/CRntVector.h`) now declares all 25 of its slots in table order, and `base::BlockPool` declares its own slot 25. The header comments describe only declared members. Nothing a strict reader might take for "described in a comment but not declared" is left.

- 8 interface slots get inferred names. Each has a real signature and a one-line comment giving the slot offset and what each of the three implementations does.
- 5 interface slots keep neutral `vf_0x..` names as documented unknowns. Each has a row in `data/documented_unknowns.csv` and a "Documented unknown" comment directly above it.
- The block pool overrides the named slots, the same way it already overrides slots 2 to 11, and declares its own slot 25 as `GetParent`.
  - It does not redeclare the five documented unknowns. A `vf_0x..` override in `BlockPool` is a placeholder of its own: in a first try it turned 4,102 reflection functions from declared to open in the census.
  - The pool's empty / return-0 implementations of those five are listed by address in the interface's comments.
- Four local views of the default allocator in `src/engine/` existed only to reach slot 0x90 or 0xa0 through `reinterpret_cast`: `UnkSizedAllocator`, `UnkGfxPoolAllocator`, `UnkGfxObjectPoolAllocator` and `UnkGfxTextureAllocator`. They are removed, and their callers now call `GetDefaultAllocator()->GetFreeSize()` / `->GetUsedSize()`.
- No `fn_<addr>` definition is renamed.

Bytes: `tools/baseline.py` saved every hand-written source before the change and compared all 7835 after it, with 0 changed. `check.py` result is below.

### The slots

The three implementations, each named by its vtable:
- the block pool (0x7101a1a4c8)
- the sub-allocator (0x7101a1ab48), whose slot functions a second table at 0x7101a1bbb8 also uses for everything but its destructors, Initialize, Finalize, Allocate and Free
- the default allocator (0x7101a1ac38)

The tier is an inferred name unless it says documented unknown.

| Slot | Offset | Name | Tier | Evidence |
|---|---|---|---|---|
| 12 | 0x60 | `vf_0x60` | documented unknown | Empty in the pool (0x7100075758) and the sub-allocator (0x71000814c0). The default allocator (0x7100083634) calls it on its four subs under its mutex. No caller on an allocator. |
| 13 | 0x68 | `vf_0x68` | documented unknown | Same shape: pool 0x710007575c, sub 0x71000814bc, default 0x71000836a0. No caller. |
| 14 | 0x70 | `vf_0x70` | documented unknown | Empty in the pool (0x7100075760) and the sub (0x71000814fc). The default (0x7100082f5c) forwards it to its first sub. No caller. |
| 15 | 0x78 | `u32 GetUsedBlockCount()` | inferred | The pool returns `used_blocks` (0x7100075764). The sub (0x710008158c) and the default (0x7100083368) return 0. |
| 16 | 0x80 | `void ResetUsedBlockCount()` | inferred | The pool clears `used_blocks` (0x710007576c). Empty in the sub (0x7100081594) and the default (0x7100083370). |
| 17 | 0x88 | `u32 GetAllocationCount()` | inferred | The pool returns `used_blocks` (0x7100075774). The default sums its four (0x7100083374). The sub returns 0. Caller: fn_710029958c, on `GetDefaultAllocator()`. |
| 18 | 0x90 | `u64 GetFreeSize()` | inferred | The pool returns total minus used bytes (0x710007577c). The default sums its four (0x71000834b8). The sub returns 0. Callers on `GetDefaultAllocator()`: fn_7100153f40, fn_710015c140, fn_710015c520, fn_710015f100, fn_7100161520, fn_710029668c, fn_7100297cd8, fn_710029958c and fn_710029a3c0. |
| 19 | 0x98 | `u64 GetPeakUsedSize()` | inferred (the weakest name) | The pool returns its used size again (0x71000757bc tail-calls slot 20). The default sums its four separately from slot 20 (0x710008344c). The sub returns 0. "Peak" is inferred from a second used-size slot sitting beside slot 20. |
| 20 | 0xa0 | `u64 GetUsedSize()` | inferred | The pool returns `blocks.elem * used_blocks` (0x71000757c8). The default sums its four (0x71000833e0). The sub returns 0. Caller: fn_7100000d40, which reports the default allocator's value in KiB as "DEVICE_SIZE". |
| 21 | 0xa8 | `u64 GetTotalSize()` | inferred | The pool returns `blocks.size` (0x71000757d8). The sub returns its range size (0x71000814c4). The default sums its four (0x7100083524). |
| 22 | 0xb0 | `vf_0xb0` | documented unknown | Returns 0 in all three (0x71000757e0, 0x71000814ac, 0x7100083624). No caller. |
| 23 | 0xb8 | `vf_0xb8` | documented unknown | Returns 0 in all three (0x71000757e8, 0x71000814b4, 0x710008362c). No caller. |
| 24 | 0xc0 | `u64 GetMaxAllocationSize()` | inferred | The pool returns `blocks.elem` (0x71000757f0). The sub binary-searches for the largest block its heap still hands out (0x7100081504). The default forwards to its first sub (0x7100083590). |
| pool 25 | 0xc8 | `IAllocator* GetParent()` | inferred | The pool returns `parent` (0x71000757f8). No direct branch reaches it, and no call through a table at 0xc8 is on a block pool. The only 0xc8 calls on allocators are the default allocator's Allocate (0x71000831a8) calling the sub-allocator's own slot 25 (0x7100081500, empty), which is a different class's slot. |

### How the callers were searched

This was a one-off script, not committed. It used `asmdiff.Original` and capstone over every function of main, and tracked where each register's value came from: a call's result, a field load, a global (through adrp/ldr and the GOT), a vtable load, or a table-entry load. For every `blr`/`br` through `[vtable, #off]` with an offset from 0x58 to 0xd8, it counted all such calls. It flagged a call as being on an allocator when the object was:
- the result of `GetDefaultAllocator` (fn_7100083990);
- the default allocator's global (0x7101d58ed0, or its object at 0x7101d58ed8); or
- an object that the same function also calls at Allocate, Free or GetAllocationSize (0x40, 0x48 or 0x50). This criterion is wide on purpose.

The script also listed every direct branch to the implementations, and every data relocation to them outside their tables.

Hits per offset (all calls / flagged):

| Offset | All | Flagged |
|---|---|---|
| 0x60 | 172 | 9 |
| 0x68 | 116 | 4 |
| 0x70 | 119 | 2 |
| 0x78 | 137 | 2 |
| 0x80 | 141 | 5 |
| 0x88 | 110 | 3 |
| 0x90 | 238 | 49 |
| 0x98 | 277 | 8 |
| 0xa0 | 274 | 7 |
| 0xa8 | 74 | 3 |
| 0xb0 | 66 | 0 |
| 0xb8 | 21 | 0 |
| 0xc0 | 16 | 0 |
| 0xc8 | 10 | 0 |

The only flags on a `GetDefaultAllocator` result were at 0x88, 0x90 and 0xa0 (the callers in the table above). No flag was on the global.

The other flags came from the co-call criterion. Each was read, and each turned out to be another class:
- fn_71008e5e24 calls 0x38 with a byte argument, which is not the allocator interface;
- fn_710021b8e0 and fn_710021b944: a mutex-guarded state object;
- fn_71002df844: a tree of scalable nodes;
- fn_7100811f28, fn_7101153d78, fn_710115439c and fn_7101154738: objects made by fn_71011a9c2c;
- fn_71011cd158, fn_7101224e5c, fn_71002084f8 and fn_7100d35a98: other classes.

fn_71002004f4 calls the slots on a block that fn_71000839a0 allocated, not on the allocator itself.

All 21 calls at 0xb8 and all 16 at 0xc0 were also listed. The ones read (fn_7100b5cec0, fn_710037a680, and the default allocator's own forward at 0x7100083590) are not on an allocator.

Direct branches reach only the sub-allocator's slots 0, 2 to 5, 8, 9, 11 and 25, from the default allocator and the sound code. None reaches slots 12 to 24 of any implementation.

### Documented-unknown rows (data/documented_unknowns.csv)

`base::IAllocator::vf_0x60`, `vf_0x68`, `vf_0x70`, `vf_0xb0`, `vf_0xb8`. Each row records the implementations by address and the search above.

### The two other allocators

`base::UnkDefaultAllocator` and `base::UnkSubAllocator` (`include/base/UnkDefaultAllocator.h`) still do not derive from `IAllocator`. Deriving them is not a small change:
- Their placeholder slots `vf_0x0` to `vf_0xd8` would become overrides. That means renaming every call in `src/base/UnkDefaultAllocator.cpp`, `UnkSubAllocator.cpp` and `UnkDefaultAllocatorGlobal.cpp`.
- Three of their signatures disagree with the interface's, and each must be reconciled against matched functions:
  - `vf_0x30(u64)` against `SetOwnerThread(void*)`;
  - `vf_0x58(void*)` against `Contains(const void*)`;
  - the default allocator's argument-less `vf_0x20` against `SetAllocationDisabled(bool)`.
- Their destructor slots are declared as plain `vf_0x0` / `vf_0x8`, and the sub-allocator's constructor and destructor are bound by asm labels. Both need the same treatment `BlockPool` got in #969.
- The sub-allocator's own slots 25 to 27 need names: 0xc8, which the default allocator's Allocate calls; 0xd0, the chunk size; and 0xd8, called before a free.
- `GetDefaultAllocator`'s `reinterpret_cast` would go.

That is a class batch of its own, with a baseline over the header's includers.

**Give CRntFile's padded bytes their members; name HeapBuffer (#971, 2026-12-05).**

`base::global::CRntFile` (`include/base/global/CRntFile.h`) had two padded runs, `pad_0x28[8]` and `pad_0x32[6]`. After #970 they were the first placeholders in reach, through `ComponentMessage::stream`, for the 618 character class components' reflection functions (after the property bag). They are now four members and an alignment gap. The heap buffer type at +0x28, `base::UnkBuffer`, is named `base::HeapBuffer`, and its virtual slots are declared.

### CRntFile's members (all names inferred)

| Offset | Member | Type | Evidence |
|---|---|---|---|
| 0x28 | `buffer` | `base::HeapBuffer*` | See the list below. |
| 0x32 | `in_place` | `bool` | fn_710007c1ac sets it when the mode string has neither "w" nor "a", and then points `data`/`size` at the buffer's contents instead of copying them. It clears it after a copy. fn_710007c080 sets it; the copy constructor fn_710007beac copies it. |
| 0x33 | `binary` | `bool` | fn_710007c1ac sets it when the mode has "b" and passes it to the registry's open (the third argument of its slot +0x28). fn_710007c080 sets it; fn_710007beac copies it. |
| 0x34 | `borrowed` | `bool` | Only fn_710007c080 (a file over a buffer the caller keeps) sets it. The destructor fn_710007c0e4 (and fn_710007c144) and the copy assignment fn_710007e258 release nothing while it is set. fn_710007c1ac refuses to open such a file. The constructors clear it. |
| 0x35..0x38 | (none) | alignment | Nothing in the unit reads or writes these bytes. The constructor fn_710007be8c stores one byte at +0x30 and one word over +0x31..+0x34; the copy constructor stores single bytes. The struct's 8-byte alignment rounds 0x35 up to 0x38. |

Evidence for `buffer` (+0x28):
- fn_710007c1ac (unit 56, matched) opens a path through the 0x70-byte file registry. The registry's slot +0x28 stores the opened buffer here.
- fn_710007c080 stores the caller's buffer here: the save device's read result in fn_7100fc6c14, a resource's data in fn_71001a65b8.
- The file calls three of the buffer's slots: +0x28 (its contents), +0x30 (their size) and +0x8 (its deleting destructor).
- The destructor fn_710007c0e4 (and fn_710007c144) and the copy assignment fn_710007e258 delete it when it is set, instead of freeing `data` through the allocator. The constructors fn_710007be8c and fn_710007beac clear it.
- The objects are `HeapBuffer`s: the device's read (fn_710002ed98) builds the same 0x28-byte object with fn_71000810cc. Its vtable (GOT 0x7101cbc2b8) is the only table of its slot family (`tools/vtables.py --family 2708`), and its slots 5 and 6 (fn_7100081294, fn_710008129c) return +0x10 (the block) and +0x18 (its size).

No member needed a documented-unknown row.

### HeapBuffer (was `UnkBuffer`; name inferred)

`include/base/UnkBuffer.h` and `src/base/UnkBuffer.cpp` are renamed with `git mv` to `include/base/HeapBuffer.h` and `src/base/HeapBuffer.cpp`. The data members are unchanged. Its virtual slots are now declared, each from its one implementation:

| Slot | Method | Implementation | What it does |
|---|---|---|---|
| 0, 1 | `~HeapBuffer` | fn_7100081150, fn_7100081198 | frees the block through the allocator |
| 2 | `IsAllocated` | fn_7100081278 | whether a block is held |
| 3 | `Free` | fn_71000811e0 | frees and empties |
| 4 | `vf_0x20` | fn_7100081288 | stores 3 through its argument; role unknown, so the placeholder stays |
| 5 | `Contents` | fn_7100081294 | the contents |
| 6 | `Size` | fn_710008129c | their size |
| 7 | `MutableContents` | fn_71000812a4 | the contents, to write |
| 8 | `Resize` | fn_7100081214 | reallocates, keeping what fits |

`CRntFile.h` only forward-declares it. A pointer member does not bring its pointee into the census's reach, so `vf_0x20` does not gate the functions above.

### Sources switched from views to the members (all still match)

- `src/game/UnkTU56/UnkTU56_File_ovb0231.cpp`, fn_710007beac: the offset cast and the `pad_0x32[n]` stores become `buffer`, `in_place`, `binary`, `borrowed`.
- `src/base/global/CRntFile_CopyAssign_b49.cpp`, fn_710007e258: the `UnkRntFileView_b49a1` / `UnkBlockOwner_b49a1` view is gone; it uses `borrowed`, `buffer` and `delete buffer`.
- `src/game/UnkTU56/UnkTU56_Open_l07c1ac.cpp`, fn_710007c1ac: the `UnkFile_l07c1ac` / `UnkOpenedFile_l07c1ac` views are gone; it uses the reader's `file` with `borrowed`, `in_place`, `binary`, `buffer->Contents()`, `buffer->Size()` and `delete buffer`. The registry's own view (`UnkFileOpener_l07c1ac`) stays.
- `src/base/file/nx/CDeviceNX/CDeviceNX_Paths_ovb0066.cpp` (fn_710002ed98) and `CDeviceNX_Copy_ovb0066.cpp` (fn_710002ecdc): the buffer views `UnkFileBuffer_ovb0066` and `UnkSaveBuffer_ovb0066` become `HeapBuffer` (`MutableContents`, `Contents`, `Size`, `delete`).
- `src/base/HeapBuffer.cpp`, fn_71000810cc: the type rename only.

### Left as they are

- `fn_710007c080`'s declaration in `include/game/UnkTU56.h` still says `(CRntFile*, void* data, u32 flags, u64 size)`. Its second argument is the buffer and its fourth is the allocator. Changing it touches its callers' views (`UnkSaveBuffer_7100fc6c14`, the save unit's local), so it is listed, not done.
- The registry's view `UnkFileOpener_l07c1ac` and the registry's own placeholder layout (`UnkRegistry_0x70`).

### Census (`tools/refl_families.py --census`)

The totals do not change: 4,362 reflection-open, 5,891 reflection-declared, before and after (before: origin/main at 60d998631; after: this branch merged with #970). The first placeholder in reach for the 618 functions is still the property bag (`ComponentFunction: UnkPropBag`; `UnkCommand_b0163` before #970). It is the next pull request.

What changes is what lies behind the bag. `--why` on CCharClassAudioComponent::refl_Hash, CCharClassComponent::refl_Destroy and CCharClassBillboardComponent::refl_CopyAssign listed CRntFile's `pad_0x28` and `pad_0x32` at step 4 before. After, the lists hold only `UnkPropBag` / `unk_prop_bag` at step 2 (and, for the billboard component, its own five pads at step 1). Once the bag is typed, CRntFile no longer gates them.

### Checks

- `tools/baseline.py compare` against origin/main: 7,835 files, 2 changed. These are `src/base/UnkBuffer.cpp` (renamed; `src/base/HeapBuffer.cpp` matches 1/1) and `CRntFile_CopyAssign_b49.cpp` (its `-Wundefined-internal` warning for the removed view is gone). Every source switched matches by direct trymatch.
- `check.py --update`: 97315 functions in src/: O 96405, m 567, M 342, W 1; no REGRESSION, DUPLICATE or RELOC line.
- `equiv_test.py --prune --write`: 0 of 895 rows taken out.
- `decl_check.py --strict --base origin/main`: PASS, none new.
- `struct_check.py --base origin/main`: PASS.
- `fakematch.py --unset --strict`: 5 reads, all marked as the original's own.
- `rename.py --check`: 0 problems.
- `gen_commands.py --check`: current.
- `gen_classes.py --check`: current.
- `documented_unknowns.py --check`: 4 rows agree.
- `policy_check.py`: 0 problems.
- Drafts and tools are untouched.

**Name the component message (ComponentMessage) and its set flag (#970, 2026-12-05).**

The 0x80-byte message that `ComponentFunction` holds at +0x18 (#962) had a placeholder name, `UnkCommand_b0163`, and one placeholder member, `field_0x78`. It was the first placeholder in reach for 618 generated reflection functions (every character class component's). The type is now `ComponentMessage` (`include/game/ComponentMessage.h`, moved with `git mv`) and the member is `set`.

### The name: `ComponentMessage` (inferred)

No RTTI, reflection entry or string names the class. The name is inferred from what the code does and from the Lua binding that sends one, `lua_bind::SendMsgToEntity` (its name is a string in the binary):

- **fn_7100233a38** (CActor's unit, a draft) takes an entity and one of these. With an empty component name it hands it to every component; otherwise it finds the named component, calls the component's reflected function of the message's name when there is one, and otherwise hands it to the component's virtual at +0xc8.
- **The +0xc8 slot of the component vtable family** (`tools/vtables.py --family 0 --slot 25`, 74 implementations) is the components' property handlers: CComponent's fn_71010c4250, CLifeComponent's fn_71011608b4, CMovementComponent's fn_71010d3508, CCameraComponent's fn_71010e4ab8 and others. Each compares the message's +0x8 name with property keys and reads or writes the value through the stream at +0x38.
- **lua_bind::SendMsgToEntity** builds one (fn_71010c7284), writes the script's arguments into its stream and sends it with fn_7100233a38. **fn_7101193f88** and **fn_7100d7ac18** send a character class component's functions' messages on creation and reset.

### The member: `set` at +0x78 (inferred)

`field_0x78` had "no reader known". It has many: every property handler of that slot tests the byte at +0x78 to choose between setting the named property from the stream (set) and writing its current value to the stream (clear). The matched handlers already read it through their own view (`unk_prop::UnkProp::set`, `src/game_s7/UnkPropS7.h`), for example fn_71010c4250 (CComponent), fn_71011608b4 (CLifeComponent) and fn_71010d3508 (CMovementComponent). The constructor fn_71010c7284 stores its fourth argument there; SendMsgToEntity passes the script's fourth argument (a bool), and the component function's reader fn_71011ad60c passes one, so a character class's functions set properties. No documented-unknown row is needed.

| Offset | Member | Type | Name tier | Evidence |
|---|---|---|---|---|
| 0x78 | `set` | `bool` | inferred | tested by the slot-0xc8 property handlers (fn_71010c4250, fn_71011608b4, fn_71010d3508); stored by fn_71010c7284 from its fourth argument |

The other members (`component`, `function`, `args`, `stream`, `source`) are unchanged; their comments now say that `function` also names a property and that the handlers read or write the stream.

### Sources switched (all still match)

- `include/game/ComponentFunction.h`: includes the new header; `message` is a `ComponentMessage`.
- `include/game/UnkTU2685.h`: fn_71010c7328 takes a `ComponentMessage*`.
- `src/game/CCharClassComponent/CCharClassComponent_Read_ovb0127.cpp`: fn_71011ad358 takes a `ComponentMessage*`.
- `src/game/UnkTU2666/UnkTU2666_lua_ovb0163.cpp`: SendMsgToEntity uses `ComponentMessage`; its flag local and fn_71010c7284's parameter are named `set`.
- `drafts/game/UnkTU341/fn_7100233a38.cpp`: the forward declaration and the parameter type.

No alias is left. Generated sources do not name the type.

### Placeholders left

- **The other views of the same object.** `unk_prop::UnkProp` (`src/game_s7/UnkPropS7.h`, the property handlers' view, with unions that steer the matches), `UnkValueSet_b0225` (unit 2685's own view, unions around the ids) and `UnkScriptCall_l233a38` (the draft's view) are not switched here. Switching the property handlers to `ComponentMessage` would retire `UnkProp`, but its unions exist for the matches and need their own work.
- **`ComponentFunction::params`** (`unk_prop_bag::UnkPropBag*`): now the first placeholder in reach for these functions (below).

### Census (`tools/refl_families.py --census`)

The sub-family sizes are unchanged (reflection-declared 5,891; reflection-open 4,362; reflection-functions 79; reflection-undeclared 11,888; reflection-other 3,870): these functions have a second placeholder in reach.

First placeholder in reach, top ten:

| Before | Functions | After | Functions |
|---|---|---|---|
| `ComponentFunction: UnkCommand_b0163` | 618 | `ComponentFunction: UnkPropBag` | 618 |
| `CWeaponMovement: pad_0x230` | 218 | `CWeaponMovement: pad_0x230` | 218 |
| `CAnimTreeElement: pad_0x10` | 133 | `CAnimTreeElement: pad_0x10` | 133 |
| `CGrapplePointComponent: pad_0x3d` | 132 | `CGrapplePointComponent: pad_0x3d` | 132 |
| `CParams: pad_0x48, pad_0x8` | 128 | `CParams: pad_0x48, pad_0x8` | 128 |
| `CCharClassMovementComponent: pad_0x59` | 106 | `CCharClassMovementComponent: pad_0x59` | 106 |
| `CSceneComponent: pad_0x3d` | 99 | `CSceneComponent: pad_0x3d` | 99 |
| `CCharClassAIComponent: pad_0x58` | 94 | `CCharClassAIComponent: pad_0x58` | 94 |
| `CCharClassGrapplePointComponent: pad_0x58` | 83 | `CCharClassGrapplePointComponent: pad_0x58` | 83 |
| `CCameraFX_Shake: field_0x50` | 72 | `CCameraFX_Shake: field_0x50` | 72 |

`--why` on three of the 618 (CCharClassAudioComponent::refl_Hash, CCharClassComponent::refl_Destroy, CCharClassBillboardComponent::refl_CopyAssign) now lists, after the class's own padding where it has any: `UnkPropBag` and `unk_prop_bag` at step 2 (through `ComponentFunction`), then `pad_0x28` and `pad_0x32` at step 4 (through `CRntFile`), and the documented unknown `CActorComponentDef::field_0x21`.

### Checks

- **trymatch.py** (direct runs, `--obj-dir build/command/obj`), all match:
  - the four hand-written files (`UnkTU2666_lua_ovb0163.cpp` 23 functions, `CCharClassComponent_Read_ovb0127.cpp` 2, `UnkTU2742_CharEntry_ovb0216.cpp` 1, `UnkTU2685_ValueSet_ovb0225.cpp` 2);
  - the reflection sources of CCharClassComponent, CCharClassAIComponent, CCharClassActivatableComponent, CCharClassBillboardComponent, CCharClassAudioComponent, CCharClassAnimationComponent, CCharClassCollisionComponent, CCharClassDropComponent, CCharClassEmmyAIComponent, CCharClassDoorLifeComponent, CCharClassBossAIComponent and CCharClassAimComponent.
- **check.py --update:** "97315 functions in src/: O 96405, m 567, M 342, W 1". No REGRESSION, DUPLICATE or RELOC line; 0 mismatched relocations; hand-written unchecked relocations 12,268, at the ceiling. No `data/functions` change.
- **equiv_test.py --prune --write:** 0 of 895 rows taken out.
- **drafts.py build-check:** 2064 of 2104 build; the draft touched here (fn_7100233a38) builds; the 40 that do not are unrelated to this change.
- **Other gates, all pass:** `decl_check --strict --base origin/main`, `struct_check --base origin/main`, `fakematch --unset --strict`, `rename --check`, `gen_commands --check`, `gen_classes --check`, `documented_unknowns --check`, `policy_check --base origin/main`.

### Reusable

- **Slot 0xc8 of the component family is the property handler, and it takes a `ComponentMessage`.** The 74 implementations' views (`UnkProp`, `UnkComponentProp`) are this type.
- **fn_7100233a38** dispatches a message to a component: a reflected function of that name first, the property handler otherwise.

**Make base::BlockPool a polymorphic allocator derived from IAllocator (#969, 2026-12-05).**

`base::BlockPool` (`include/base/BlockPool.h`) is now a real polymorphic class: `struct BlockPool final : IAllocator  // vtable g_unk_7101a1a4c8`. The compiler writes its vtable pointer. The hand-set `char* vtable` member is gone, and so are `Init()` and every hand store of `g_block_pool_vtable + 0x10` on a `BlockPool`. No bytes change: the check line is main's, there are 0 mismatched relocations, and the unchecked relocations stay at the ceiling.

### The class shape, and the evidence for it (read from the binary)
- **The pool's table, 0x7101a1a4c8 (address point +0x10).** It has 26 slots:
  - Slots 0 to 10 are `IAllocator`'s.
  - Slot 11 (0x7100075730) tests whether a pointer is in the buffer. The pool's Free (0x71000756d4) calls it.
  - Slots 12 to 24 count blocks or bytes, or do nothing.
  - Slot 25 (0x71000757f8) returns `parent`.
- **The interface has 25 slots, not 11.** The default allocator's table (0x7101a1ac38) has exactly 25. It forwards slots 11 to 14, 17 to 21 and 24 to its sub-allocators at the same offsets. The sub-allocator's table (0x7101a1ab48) has 28.
  - So slots 0 to 24 belong to the shared interface.
  - Slot 25 is each class's own: the pool returns `parent` there, and the sub-allocator's slot 25 does nothing.
- **`IAllocator` gains slot 11**, `bool Contains(const void* ptr)` (an inferred name). It means the same in all three implementations:
  - the sub-allocator tests its range;
  - the pool tests its buffer;
  - the default allocator asks each of its four sub-allocators.
- **Slots 12 to 24 are not declared.** The header comment says so, and why:
  - nothing in `src/` calls them;
  - several of them do nothing or return 0 in all three implementations, so no honest name exists;
  - a neutral `vf_0x..` here would be a placeholder in reach of every `CStrId`, which is the read this change is meant to fix.

  The same goes for the pool's own slot 25.
- **`IAllocator`'s destructor is now inline and empty.** The pool's destructor (0x71000755bc) and the sub-allocator's (0x7100081328, a bare return) call no base destructor. An out-of-line `~IAllocator` would have added a call.
- **`BlockPool` is `final`.** No other table derives from it, and `final` keeps `p->~BlockPool()` a direct call rather than a call through the table. Without it, the rumble manager's and UnkTU2739's effect-list destructors (0x71000736c0, 0x71011a96d4) lost their match.
- **The constructor** is `parent(nullptr)`, then `BlockFreeList_Construct`, then `used_blocks = 0` and `ignore_frees = false`. Every hand-built pool in the tree stored these five things in this order:
  - the string pool and the resource registry;
  - CActionSet;
  - the pooled maps and lists.
- **The destructor** is `Release()`. The compiler's vptr store takes the place of the hand store.

### The sources
- Constructors written as functions, which built the pool field by field, now say `new (&x.pool) base::BlockPool();`:
  - `StringPoolStorage`, `UnkResRegistry`, `CActionSet_Load`, `UnkPooledChainedMap`;
  - `CBTObserverComponent`, `UnkModelManager`, UnkTU122, UnkTU2669, UnkTU341, UnkTU83;
  - `UnkPoolList::Init` and `refl_ParentPoolListCtor`.
- `UnkActorDefMap`'s real constructor loses its body: the member is constructed for it.
- UnkTU2729's map release calls `nodes.~BlockPool()` instead of spelling out the vptr store and `Release`.
- `StringPoolSet_Reserve` makes the pool its node allocator with `&set->nodes`, with no cast.
- **Two functions default-constructed a pooled list and then called its constructor by address.** With a constructor on the pool, that default construction would have built the pool twice. `UnkPoolList` now declares its out-of-line constructor and copy constructor. Each caller names the address of its own instantiation in a `template <>` declaration (`tools/dread/asm_labels.py` reads it), and constructs the list directly:
  - fn_7100deb914 uses the constructor at 0x7100de5f98;
  - fn_71011d90f4 uses the copy constructor at 0x7100b59c4c.

  Both match, with the relocations resolved.
- Two drafts follow the new API.

### Not done, and why
- **Local copies of the pool's layout** that keep their own `char* vtable` are left to their units' batches. They are not `base::BlockPool`, so this pull request leaves their bytes alone:
  - `UnkTeamPool` (CTunableTeamManager);
  - `UnkRefPool_l1b2cf0` (UnkTU2744);
  - `UnkCountedPool_b260` (UnkTU1036);
  - `UnkMissionLogPool_ovb0079`;
  - `UnkNodeOwner`, `UnkStrIdSplit`, `UnkTunableRegistry`'s token list;
  - and about 20 more that store `g_block_pool_vtable + 0x10` into a member of their own.

  Each can become `base::BlockPool` the way this pull request does it. `g_block_pool_vtable` stays declared for them.
- `UnkDefaultAllocator` and `UnkSubAllocator` (`include/base/UnkDefaultAllocator.h`) still declare their own tables slot by slot instead of deriving from `IAllocator`.
- The pooled lists' own `char* vtable` members (`UnkPoolListBase`, `UnkParentPoolList`) are other classes' tables and are unchanged.
- The `reinterpret_cast<IAllocator*>(integer)` forms in `UnkPoolList::Init` and its siblings are kept: their comments say the original forms the address afresh.

### Reusable
- A pooled object's constructor-as-function becomes `new (&member) T();` when T's real constructor stores what the hand code did, in the same order.
- A polymorphic class that its owners destroy through a pointer should be `final` if no table derives from it.
- A class template's out-of-line constructor can be bound per instantiation with `namespace base { template <> X<args>::X(params);  // fn_ADDR }`. For a parameter of the class's own type, spell the template arguments as the demangler does (`8u, 16u`), so that `asm_labels` matches it.

### Checks
- `check.py --version 2.1.0 --update`: 97315 functions in src/: O 96405, m 567, M 342, W 1 (main's). 0 mismatched relocations. Unchecked relocations are at the ceiling: hand-written 12268, generated 27372. No status file changed.
- `equiv_test.py --prune --write`: 0 rows taken out.
- These pass: `decl_check --strict --base origin/main`, `struct_check --base origin/main`, `fakematch --unset --strict`, `rename --check`, `gen_commands --check`, `documented_unknowns --check`, `policy_check --base origin/main`, and the asm-label unit tests.
- `refl_families.py --census` gives the same figures before and after: reflection-declared 5,832, reflection-open 4,421. The census's mechanical rule never counted the `vtable` member as a placeholder. What this change fixes is the sampled read's failure on that member.
- `baseline.py` over every hand-written source: 4 of 7835 changed after the first step. All 4 were fixed as described above and match again.

**Describe CActorComponentDef's members at 0x8 to 0x28 (#968, 2026-12-05).**

`CActorComponentDef`'s bytes 0x8 to 0x2f were one `u8 pad_0x8[0x28]`, the first placeholder in reach for 688 generated reflection functions (every character class component's, through `CCharClassComponent : CActorComponentDef`). They are now seven members in `data/class_members.csv`, regenerated into `include/reflected/CActorComponentDef.h`:

| Offset | Member | Type | Name tier | Evidence |
|---|---|---|---|---|
| 0x8 | `name` | `base::global::CStrId` | inferred | The constructor (fn_71002536b0) copies the empty id in and the destructor (fn_710025373c) releases it. `CActorComponentDef_CreateByTypeId` (fn_7100253988) stores the name `CActorDef_ReadComponents` reads for the component, and `CActorDef_ReadComponents` finds an already loaded definition by it. fn_7100df60c0 and fn_7100df63a4 name the camera and script definitions "CAMERA" and "SCRIPT". mercury-engine-data-structures (bmsad) keys an actor's components by this name. |
| 0x10 | `type` | `base::global::CStrId` | mercury-engine-data-structures | Same constructor and destructor. `CActorComponentDef_CreateByTypeId` stores the type id it creates the definition by (fn_7100253834 finds the registered class by it); fn_7100df60c0 and fn_7100df63a4 store the component class's own `sName`. MEDS calls each component's class name `type`. |
| 0x18 | `priority` | `s32` | inferred | The constructor zeroes it (with +0x1c, one 64-bit store). `CActorComponentDef_ReadFromFile` (fn_7100253af0) reads it and keeps it unless it is -1. fn_7100256810 (the sort `CActorDef_ReadComponents` runs) orders an actor definition's components by it, largest first; fn_710024fb58 (CActorComponent's, returns its definition's) is the key of fn_7100248e50, the sort fn_71002323e0 runs on an actor's components. MEDS: `unk_1`. |
| 0x1c | `updates_per_second` | `s32` | inferred | Zeroed by the constructor. `CActorComponentDef_ReadFromFile` reads it and keeps it unless it is -2. fn_7100253ad4 turns it into the component's update period: one over it when it is at least one, the value itself otherwise (zero: every frame); fn_710024f8ac and fn_710024f918 store that in `CActorComponent::update_period`. MEDS: `unk_2`. |
| 0x20 | `bStartEnabled` | `bool` | reflection | The constructor sets it. fn_7100254640 and fn_710025468c, the `_m_bStartEnabled_GetterFunction` and `_SetterFunction` invokers of the reflected property `bStartEnabled`, read and write this byte (their clones take 0x20 as the template argument). fn_710024fb4c, CActorComponent's slot 0x120 (by default the component's `bWantsEnabled`), reads it. |
| 0x21 | `field_0x21` | `bool` | documented unknown | See below. |
| 0x28 | `owner` | `CActorDef*` | inferred | The constructor zeroes it. fn_7100253824 (slot 4) stores its argument here and returns whether it is set. `CActorDef_InitFromContext` (fn_7100254fdc, CActorDef's slot 4) calls slot 4 of each of its component definitions with itself; CCharClassComponent's slot 4 (fn_71011ace94) calls fn_7100253824 and then tests the argument against `CCharClass::refl_GetClass`. |

0x22 to 0x27 are alignment before the pointer (the constructor writes nothing there) and 0x30 is the class's size: neither is a member. `CActorDef` has no header yet, so `owner` is a forward declaration (`tools/gen_classes.py`'s spelling table gains `CActorDef*`).

### The documented unknown at 0x21

`field_0x21` is set to true by the constructor (fn_71002536b0, with `bStartEnabled`) and by its inlined copy in `refl_Construct` (fn_7100254584). Nothing reads it, as far as this search could find. The search, over every function of main:

- **Through a component's definition pointer.** No byte load or store at +0x21 through a pointer loaded from +0x10 (`CActorComponent::definition`), callee-saved registers followed across calls. The one hit, fn_7101066a70, is another class: its +0x10 object has members at +0x24, +0x50 and +0x58.
- **On a value used as a definition elsewhere.** Every function where one value of a base register takes a byte access at +0x21 and also a 32-bit access at +0x18 or +0x1c, a byte access at +0x20 or a 64-bit access at +0x28: 23 functions. The library ones (nn::time, Lua, nn::atk) aside, each was read: none is a component definition. Their objects have members where a definition has its padding (+0x22 to +0x27) or its name, or byte members at +0x18.
- **Callers.** Every caller of the constructor, destructor, reader and period function (fn_71002536b0, fn_710025373c, fn_7100253af0, fn_7100253ad4): 13 functions; none touches +0x21.
- **The class itself.** None of its eight virtual slots touches +0x21. Its four reflected properties' invokers read +0x20 (`bStartEnabled`) or return constants (`bDisabledInEditor`, `bPrePhysicsUpdateInEditor`, `bPostPhysicsUpdateInEditor`; all three default to true). The byte may be the release build's leftover storage of one of those; nothing ties it to one.

It has a row in `data/documented_unknowns.csv`; `documented_unknowns.py --check` passes.

### Generator change: documented unknowns in generated headers

`documented_unknowns.py --check` wants the "Documented unknown" comment directly above the member. A generated header put a member's note after it, so `tools/gen_classes.py` now writes a note that starts "Documented unknown" as a comment line above the member. It also leaves out that member's `offsetof` static_assert: `refl_families.py` read the name in the assert, outside the class's block, as a placeholder for 46 functions whose `refl_AddFields` use `offsetof`. The neighbours' asserts and the size assert still fix its place. `tools/tests/test_gen_classes.py` covers both.

### Hand-written sources

- **fn_7100df60c0 and fn_7100df63a4** (`src/game/UnkTU2553/fn_7100df60c0.cpp`): they create the camera and script definitions. They now use `CActorComponentDef` and its `name` and `type` instead of the local view `UnkComponentDef_7100df60c0`. Both still match.
- **Left on their views:**
  - The constructor and its `refl_Construct` copy (`src/game/CActorComponentDef/CActorComponentDef_Ctor.cpp`, `_ReflCtor_b59.cpp`) store the vtable by hand.
  - `CActorComponentDef_ReadFromFile` calls a slot the class does not declare (`class_methods.csv` has none for it yet).
  - `CActorComponentDef_CreateByTypeId` and `CActorDef_ReadComponents` (`UnkComponentDef_b0129`) keep their ids as `base::UnkStrIdMember`, whose assignment differs from `CStrId`'s.
  - fn_7100253ad4 and fn_710024fb58 are lifted code.

### What now gates these functions

`CActorComponentDef` has no placeholder left. The 688 functions now stop at the next placeholder down their own chains. For most that is `ComponentFunction`'s message type, `UnkCommand_b0163`, reached through `CCharClassComponent::functions`. The rest stop at their own class's padding: `CCharClassMovementComponent: pad_0x59`, `CCharClassAIComponent: pad_0x58`, `CCharClassGrapplePointComponent: pad_0x58` and others. 59 functions (3,680 bytes) had nothing else in reach and are now reflection-declared.

### Census (`tools/refl_families.py --census`)

| Sub-family | Before | After |
|---|---|---|
| reflection-declared | 5,832 functions (736,904 bytes) | 5,891 (740,584) |
| reflection-open | 4,421 (467,644) | 4,362 (463,964) |
| reflection-functions | 79 (187,412) | 79 (187,412) |
| reflection-undeclared | 11,888 (1,979,464) | 11,888 (1,979,464) |
| reflection-other | 3,870 (1,192,472) | 3,870 (1,192,472) |

First placeholder in reach, top ten, before:

| Placeholder | Functions |
|---|---|
| `CActorComponentDef: pad_0x8` | 688 |
| `CWeaponMovement: pad_0x230` | 218 |
| `CAnimTreeElement: pad_0x10` | 133 |
| `CGrapplePointComponent: pad_0x3d` | 132 |
| `CParams: pad_0x48, pad_0x8` | 128 |
| `CCharClassMovementComponent: pad_0x59` | 106 |
| `CSceneComponent: pad_0x3d` | 99 |
| `CCharClassAIComponent: pad_0x58` | 94 |
| `CCharClassGrapplePointComponent: pad_0x58` | 83 |
| `CCameraFX_Shake: field_0x50` | 72 |

After:

| Placeholder | Functions |
|---|---|
| `ComponentFunction: UnkCommand_b0163` | 618 |
| `CWeaponMovement: pad_0x230` | 218 |
| `CAnimTreeElement: pad_0x10` | 133 |
| `CGrapplePointComponent: pad_0x3d` | 132 |
| `CParams: pad_0x48, pad_0x8` | 128 |
| `CCharClassMovementComponent: pad_0x59` | 106 |
| `CSceneComponent: pad_0x3d` | 99 |
| `CCharClassAIComponent: pad_0x58` | 94 |
| `CCharClassGrapplePointComponent: pad_0x58` | 83 |
| `CCameraFX_Shake: field_0x50` | 72 |

`ComponentFunction` was below the top ten before (72 or fewer), because `CActorComponentDef` came first on those chains. The census counts documented unknowns apart, not as placeholders: 4,513 functions have one in reach, from `CActorComponentDef::field_0x21` and the three `base::reflection` rows already in the file.

### Checks

- `tools/verify.py --version 2.1.0 --regen gen_classes`: PASS. It regenerates 1 header.
- `tools/check.py --version 2.1.0 --update`: 97315 functions in src/: O 96405, m 567, M 342, W 1, the same as main. No REGRESSION, DUPLICATE or hand-written RELOC line; no status changed.
- `tools/equiv_test.py --version 2.1.0 --prune --write`: 0 of 895 rows pruned.
- trymatch MATCH:
  - `src/game/UnkTU2553/fn_7100df60c0.cpp`
  - the generated reflection sources of `CActorComponentDef`, `CCharClassComponent`, `CCentralUnitComponentDef` and its Cave, Magma and Proto subclasses, and `CCharClassAIComponent`, `CCharClassMovementComponent`, `CCharClassUsableComponent`, `CCharClassFXComponent`, `CCharClassScriptComponent`, `CCharClassGrapplePointComponent` and `CCharClassBillboardComponent`
- `decl_check.py --strict --base origin/main`, `struct_check.py --base origin/main`, `fakematch.py --unset --strict`, `rename.py --check`, `gen_commands.py --check`, `gen_classes.py --check`, `documented_unknowns.py --check`, `policy_check.py --base origin/main`: all pass.
- `python -m unittest tools.tests.test_gen_classes`: 26 tests, OK.

### Reusable

- **An actor's component order.** Both an actor definition's component list and an actor's component dictionary are sorted by the definition's `priority`, largest first.
- **A scan for one member.** A whole-binary scan for a member's readers can follow the pointer that leads to it (here `CActorComponent::definition`) and the other members a function uses on the same value. Doing both kept the candidates to a few dozen functions, each read by hand.

**Clean up the leftovers of #966: broken drafts, identity casts, old-style invokers (#967, 2026-12-05).**

Cleanup of the mechanical leftovers of #966 (typed `CTypedValue::type`, `CFunction::invoker`, `TypeConverter::from`/`to`). No function changes status; every function that matched still matches.

**A. Drafts that no longer compiled: 16 fixed.** `tools/drafts.py build-check` listed 56 drafts that do not build; 16 of them were broken by #966 or the commits right around it and now build again, leaving 40 (2064 of 2104 build). The 40 left fail for older, unrelated reasons (missing headers, a renamed type, a missing member of the game-manager id table, a redeclared global); none reads `CTypedValue::type`, `CFunction` or `TypeConverter`. The nine named in the brief (`fn_7100759440`, `fn_7100a232d4`, `fn_7100aeb1e4`, `fn_7100aeba74`, `fn_7101052a30`, `fn_71009bffdc`, `fn_71008d1e1c`, `fn_7100e78d08`, `fn_71000f2444`) read the size through `CType::m_size` and keep the typed pointer instead of a `char*`. Seven more had the same break: `fn_71000a1d34`, `fn_71000a27e0`, `fn_71000a23f0`, `fn_7100fbd670`, `fn_7100fbe580` (typed member), `fn_710008ef70` (calls `CFunction::ParamAttrs` instead of reading the vtable by hand) and `fn_7100103ef0` (converters declared with the `(dst, src)` signature). Each was re-run through `trymatch.py`: closeness and differing-instruction count equal the grade in `drafts/INDEX.csv` for all of them. No draft became a byte match and none was promoted. `fn_7100103ef0` was already a 100% match held for another reason (a second signature of a declared symbol); it compiles again and stays held.

**B. Identity casts removed: 27 sites in 20 files** (`include/base/reflection/UnkReflCast.h` plus sources under `src/base/reflection` and `src/game`), each a `reinterpret_cast<const CType*>` of a `CTypedValue::type` (or of the `UnkReflValue` alias). The operand type was checked at each site by compiling. Every edited file was run through `trymatch.py`: all matching functions still match; two files hold only `NON_MATCHING(major)` functions (`UnkReflAttrs.cpp`, `UnkReflCallArgs.cpp`), where an identity cast cannot change the code. Left on purpose: sites whose operand is `UnkReflTypedPtr::type` (still `char*`: `UnkReflResolve.cpp` x2, `CTypedRefWriter.cpp`, `UnkTU92_ReadValue_l0ee9fc.cpp`, tried and put back), a view struct's own member (`SAlpha_Material_ovb0098.cpp`, `fn_71000cd580.cpp`, `UnkTU85_Field_ovb0221.cpp` line 127) and casts of a `fn_710009dcd8` result. Generated sources carry none of these casts.

**C. Old-style invokers: 23 of about 146 hand-written definitions converted** to the `FunctionInvoker` parameters (`void* data, void* object, FunctionArguments* args`), the same way #966 did the 11 it touched; each file was run through `trymatch.py` and still matches. The generated registrations already declare these invokers with the new signature, so each conversion makes the definition agree with its declaration. Left: about 123 hand-written definitions of the same shape (list: Grep `UnkReflValue\* const\* args` in `src/`), the four templates in `include/base/reflection/UnkReflValue.h` (`refl_SetFieldStrId`, `refl_SetFieldValue`, `refl_SetFieldMinNotify`, `refl_SetFieldApply`), and the explicit instantiations of those templates in `src/clones/` (about 470, generated). Converting the templates needs `tools/gen_clones.py`'s output regenerated, so they were not touched.

**Type the reflection core members: CTypedValue::type, CFunction::invoker, TypeConverter's keys (#966, 2026-12-05).**

The second sampled read of the `reflection-declared` sub-family failed because four shared reflection members described their type in a comment but did not state it in code. This pull request gives three of them their real types. No function changes status: the whole-tree check reports 97315 functions in src/: O 96405, m 567, M 342, W 1, the same counts as main, with no REGRESSION, DUPLICATE or RELOC lines.

### `CTypedValue::type` is `const CType*` (was `const char*`)

- **Evidence.** Each reader takes the member as a type descriptor:
  - fn_71000a18d4 and fn_71000a2014 copy and construct the value. Both read the type's size at its `m_size` offset to decide whether the value sits inline or in an allocated block.
  - fn_71000a1c60 destroys the value through the type.
  - The setters store the descriptor they are given.
- **Matched sources.** The matched sources that used to cast to and from `const char*` now read `type->m_size` and assign the descriptor directly. They still match byte for byte. The files are:
  - fn_71000a18d4.
  - UnkReflValueMake.
  - The field walk.
  - UnkFieldPointee.
  - CActor.
  - CGameObject's SetField.
  - The typed lua library.
  - AddMinimapArea.
  - UnkTU85's Convert.
  - Two UnkTU94 functions.
- **Drafts.** Nine drafts that read the size through an offset cast now read `type->m_size`.
- **The `kind` member.** Its comment now says what the binary shows. It holds the allocation flags that fn_71000a18d4 and fn_71000a2014 pass as the default allocator's third argument.
- **Boundary.** `UnkReflTypedPtr::type` stays `char*`. Where it meets the typed member, the cast is written once at that point.

### `CFunction::invoker` is a `FunctionInvoker`

- **The alias.** `using FunctionInvoker = CTypedValue (*)(void* data, void* object, FunctionArguments* args);`
  - The first argument is the function's `invoker_data`. CFunction's Invoke (fn_710009ad50) passes the data, the object and the converted arguments, and returns the invoker's result.
  - `FunctionArguments` is the values pointer followed by the count. The old `UnkReflValue* const*` reading of `args[0]` is the same load.
- **Registrations.** The field-registration macro in ReflectedFields.h and the generator (`tools/refl_attrs.py`) now write `fn->invoker = &fn_X;` against a typed declaration. The `reinterpret_cast<void*>` is gone, and `gen_reflection.py`'s patterns follow.
- **Regeneration.** `src/reflection/` was regenerated through `tools/verify.py --regen gen_reflection`. The result was PASS, with O unchanged.
- **Hand-written sites.** Seven hand-written registration sites declare their invokers with the typed signature.
- **Hand-written invokers.** The eleven hand-written invoker definitions they register now take `(void* data, void* object, FunctionArguments* args)`. All of them still match.

### `TypeConverter::from` and `to` are `u64` (were `void*`), and the header is renamed `TypeConverter.h` (was `UnkReflConverter.h`)

- **Evidence.** Both members hold the 64-bit key of a type name's string-pool entry:
  - The static initialisers read the key from the type's name entry (the descriptor field at +0x30).
  - SetUpTypeRegistry (0x71000a497c) compares `from` with each type's key. It also hashes the key's two 32-bit halves into its bucket index.
  - CType's conversion table is keyed by `to`.
- **Related fields.** The descriptor fields the keys are read from are `u64` now too (`UnkEnumInfo`, `UnkReflTypeInfo`, `UnkTypeInfo`), as are the static initialisers' locals.
- **Includes.** Every include was updated.
- **Match.** SetUpTypeRegistry's unit matches 20 of 20 with the key typed `u64`.

### Not done

- **`base::BlockPool::vtable` (left as is).** The member is still `char*`, and the class did not become polymorphic. Making it real is larger than the hour allowed:
  1. **More slots than IAllocator declares.** The table at 0x7101a1a4c8 has 26 slots. The first eleven are IAllocator's: the destructor pair, Initialize, Finalize, the disable and owner-thread pairs, Allocate, Free and GetAllocationSize. Free (0x71000756d4) calls slot 11, the contains test. Slots 11 to 25 are fifteen more allocator slots that IAllocator does not declare. The other allocators' tables have 25 (0x7101a1ac38) and 28 (0x7101a1ab48) slots, so that wider interface is not yet settled.
  2. **IAllocator's destructor.** It is declared out of line. A derived BlockPool's inlined destructor would then call it, and the original does not. Declaring it inline changes a shared header.
  3. **Sites that store the pointer by hand.** Nine sources store the vtable pointer themselves, mixed in with unrelated stores. Examples are the destructors in the UnkTU2729 map and UnkTU2744's ref list, and the constructors in StringPoolStorage and UnkResRegistry. Each would have to become a constructor or destructor without changing the store order.
  4. **Embedding classes.** A polymorphic member gives every class that embeds one (ChainedHashSet and the pooled lists) a non-trivial default constructor, so any static instance would gain an initialiser.
- **CPointerType's SlotFn members (optional).** Not attempted.

### Reusable

- **Converting an invoker.** A hand-written invoker now has the FunctionInvoker shape:
  - It takes `void* object` and uses it through `static_cast<char*>(object)`.
  - It reads its arguments through `args->values`.
- **The census.** `refl_families.py --census` counts after this change and the merge of main:
  - reflection-declared went from 5,310 functions (694,420 bytes) to 5,832 (736,904).
  - reflection-open went from 4,943 to 4,421.

**Independent read of reflection-declared, 2026-12-05 (second): fail (#964, 2026-12-05).**

Adds one row to `data/family_reads.csv`: a second independent read of `reflection-declared` on 2026-12-05.
**The read fails, 3 of 20.** The sub-family still does not count, and the headline does not change. No source,
header or tool is changed.

### The sample

`tools/refl_families.py --version 2.1.0 --sample reflection-declared --seed 2026120502`: 20 of the 5,310
functions of the sub-family, `random.Random(2026120502).sample` over them sorted by address. The generator
commit is 56176909bf24, the latest commit touching `tools/gen_reflection.py`, `tools/gen_classes.py` or
`tools/refl_families.py`. The reader wrote none of the code.

The reader followed `tools/refl_families.py`'s own reach: the function's text, the class and its whole base
chain, the types a declaration names (template arguments included), members held by value transitively, and the
inline code the text names or implies, with what that code names. A pointer member does not bring its pointee.

### Verdict

| Reading | Passed |
|---|---|
| Strict (the tool's reach) | 3 of 20 |
| The first 2026-12-05 reader's narrower reach (no template argument held only through a pointer) | 3 of 20 |
| A member's type counted only where the function's code touches the member | 20 of 20 |
| The four pieces below not counted | 20 of 20 |

The 3 passes are 2 `refl_Equals` and 1 `refl_Hash` of timeline events and tracks that have only bool members or
none. The 17 failures are 5 `refl_GetClass`, 4 descriptor constructors (`CClass::CClass<T::refl_Description>`),
4 `refl_AddFields` (2 empty, 2 registering plain fields), 2 `refl_AddAttributes` and 2 `refl_TypeOf`.

What the first read of the day failed on is fixed. `UntypedSmallDictionary` is replaced by typed
`CRntSmallDictionary` members, and the string pool is now laid out in `base/global/StringPool.h`.

16 of the 20 reach a documented unknown: `CVariable::field_0xa9`, `CFunction::field_0xb1` and
`CFunction::vf_0x20`, each with its comment directly above it. None of the 20 fails on one.

### Failure causes, by shared piece

Each piece is a member whose type its own header states but does not give. That is the ground the first read
failed `UntypedSmallDictionary` on.

| Shared piece | What is wrong | How the functions reach it | Sampled functions it fails |
|---|---|---|---|
| `base::BlockPool::vtable`, `include/base/BlockPool.h` | A `char*` set by hand to the pool's vtable symbol plus 0x10, in a pool the header describes as an allocator with virtual functions (the hash set holds it as an `IAllocator*`) | Every `CStrId`: its inline constructors and destructor name `g_string_pool`, a `StringPool` holds its set by value, and the set holds the block pool by value | 17 |
| `base::reflection::TypeConverter::from` and `to`, `include/base/reflection/UnkReflConverter.h` | `void*` for what the comment calls the 64-bit key of a type's name; the header still has an `Unk` file name | `CType::m_conversions` | 17 |
| `base::reflection::CTypedValue::type`, `include/base/reflection/CTypedValue.h` | A `const char*` for the value's `CType`, read at a byte offset. The header says its member names are still placeholders | `Attributes`, which `CVariable` and `CFunction` hold by value and which `refl_AddAttributes` calls into | 16 |
| `base::reflection::CFunction::invoker`, `include/base/reflection/ReflectedAttributes.h` | `void*` for a function pointer whose call the header itself writes out; the registration macro stores it through a cast | `CClass::m_functions`, in sources that include the header | 16 |

Every failure has `BlockPool` and `TypeConverter` in reach. 16 also have the other two. The one exception is a
`querysystem` filter's `refl_TypeOf` whose source does not include the attributes header.

### Shared pieces that would have to change for a pass

All four, since 16 of the 17 failures reach all of them:

- `BlockPool` as a class with virtual functions (or derived from the allocator interface), with no hand-held
  vtable pointer: 17 functions.
- `TypeConverter`'s two keys typed as the name keys they are: 17.
- `CTypedValue`'s type member typed as a `CType` pointer, with its other members named: 16.
- `CFunction::invoker` typed as the invoker's function pointer: 16.

### Noted, not counted

These are outside the reach of the sampled text, or the reader judged them not placeholders:

- In `CPointerType`: the `SlotFn` accessor slots, which a stricter reader could count. They are reached by
  `refl_AddAttributes`, and the earlier reads' precedent treats `SlotFn` as erasure.
- In `CClass.h`: the address-form getter macros and the `UnkRefl_fn_` tag.
- In `ReflectedAttributes.h`: the helpers that cast to byte offsets and the `Unk` list and table types.
- The `game/UnkTU36.h` and `game/UnkTU89.h` includes in `ReflectedFields.h`.
- Two `g_unk_` vtable declarations in `BlockFreeList.h`.
- The operator `fn_` declarations in `CRntVector.h`.
- `CRntString.h`'s stale "placeholders" comment.
- One source's `unk_statics_0` padding.
- `CEvent::props`, a `u32` for its flag set.

**Type behaviortree::CBehavior's tree and entity members (#963, 2026-12-05).**

Types and names the two members of `behaviortree::CBehavior` that were still placeholders, `field_0x10` and `field_0x18`, from a search of the whole binary. Both names are inferred and recorded as such in `data/class_members.csv`.

- **+0x10: `behaviortree::CBehaviorTree* tree`**, the tree the node belongs to.
  - The constructor (fn_7100394a88) zeroes it.
  - The tree's copy (fn_71003aaea4) allocates a 0xa0-byte `behaviortree::CBehaviorTree` (the reflected size) and constructs it with fn_71003aa33c. It clones the template's root into the new tree, then calls the template root's slot 0x98 with the new tree and the clone.
  - CComposite's slot 0x98 (fn_710039646c) stores that tree in each clone's +0x10, recursing through the children.
  - CComposite's slot 0x48 (fn_71003966cc) stores its argument here and passes it on to every child.
- **+0x18: `CEntity* entity`**, the entity the behaviour acts for.
  - The constructor zeroes it.
  - `CBehaviorTreeAIComponent` (fn_7100369508) copies its tree. When the component's `CComponent::entity` (+0x30) is set, it hands that entity to the tree (fn_71003aaf00). `CComponent::entity` is set only when the owner's class is CEntity's.
  - fn_71003aaf00 keeps the entity at the tree's +0x10 and calls the root's slot 0x50.
  - CComposite's slot 0x50 (fn_710039672c) stores the entity here and passes it on to the children.
  - Corroboration: the AI component and `CBehavior_LoadValue` read the same entity offsets (+0x240 and +0x220).

Other changes:
- `tools/gen_classes.py` gains the spelling `behaviortree::CBehaviorTree*`. The generated header forward-declares the tree class and does not include its header.
- `include/reflected/behaviortree/CBehavior.h` is regenerated.
- `src/game/behaviortree/CComposite/CComposite_SetContext_b48.cpp` now uses the real types and member names for its two setters and drops its local context placeholder. Both functions still match.
- The slot names stay `vf_0x48` and `vf_0x50`. A method name should come through the rename path.

Proof:
- trymatch: all match. That covers the CComposite unit, the two CBehavior parent-pointer users (fn_7100396290 and fn_71003a4cc0), and twelve behaviortree reflection sources (CBehavior, CBaseAction, CComposite, CDecorator, CInverter, CSelector, CSequence, CBaseCondition, CAttackAction, CIdleAction, CChaseTargetAction, CEmmyChaseAction).
- check.py: no REGRESSION, DUPLICATE or mismatched relocation. Unchecked relocations stay at the ceiling, and no status changed.
- equiv_test prune: 0 rows taken out.

Left for later:
- `CBehaviorTree`'s own members, its entity at +0x10 and its root at +0x88.
- gen_classes' `void*` spelling, whose comment still names CBehavior. Nothing uses it now, but it is left in place to avoid conflicting with #962, which edits the same table.

**Type CCharClassComponent's functions: ComponentFunction and its message (#962, 2026-12-05).**

`CCharClassComponent`'s table at 0x30 held `UnkCharClassEntry_ovb0127`, a `u8 data[0x98]` with a placeholder name. It was the first placeholder in reach for 1,083 generated reflection functions (every character class component's). The element is now `ComponentFunction` (`include/game/ComponentFunction.h`), and the table member is renamed `functions`, both set in `data/class_members.csv` and `tools/gen_classes.py`'s spelling table and regenerated into `include/reflected/CCharClassComponent.h`.

### What an element is

Evidence:

- **fn_71011ad60c** (the reader, not decompiled yet) reads a string into +0x0, two bytes into +0x10 and +0x11, allocates a 0x88-byte property bag into +0x8 and fills it from the file (fn_71011adbb8), sets the u32 at +0x14 to zero, and builds the 0x80-byte object at +0x18: the component's own name (CActorComponentDef's +0x8, the name an actor definition gives its component: `CActorDef_ReadComponents`), this function's name, one typed value per parameter, a copy of the bag's stream, a pointer back to the element itself, and a flag set to one.
- **fn_71011ad580** (the destructor) frees the bag, destroys the object at +0x18 (fn_71010c7328) and releases the name.
- **fn_7101193f88** (creates an entity from a character class) walks the class's components and, for each element whose byte at +0x11 is clear, rewinds the object's stream to the u32 at +0x14 and hands the object to the entity (fn_7100233a38).
- **fn_7100d7ac18** (in CEntity's unit: clears the entity's state, copies its character class's values again and counts the resets) does the same for each element whose byte at +0x10 is clear.
- **lua_bind::SendMsgToEntity** builds the same 0x80-byte object from a script's arguments (component name, function name, a flag) and sends it the same way.
- **mercury-engine-data-structures** reads the same record from character class files: each component's `functions`, with a name, two flags and named parameters.

| Offset | Member | Type | Name tier | Evidence |
|---|---|---|---|---|
| 0x0 | `name` | `base::global::CStrId` | mercury-engine-data-structures | the reader; the message's function name |
| 0x8 | `params` | `unk_prop_bag::UnkPropBag*` | mercury-engine-data-structures | the reader allocates and fills it, the destructor frees it |
| 0x10 | `not_on_reset` | `bool` | inferred | fn_7100d7ac18 sends only when it is clear |
| 0x11 | `not_on_create` | `bool` | inferred | fn_7101193f88 sends only when it is clear |
| 0x14 | `stream_start` | `u32` | inferred | both senders rewind the message's stream to it; the reader zeroes it |
| 0x18 | `message` | `UnkCommand_b0163` | inferred | built by the reader, sent by the two senders, destroyed by the destructor |

The class name `ComponentFunction` is inferred (no RTTI, reflection or string names it). The table member's name `functions` is mercury-engine-data-structures'.

### The message

The 0x80-byte object had three local views: `UnkCommand_b0163` in the Lua unit, `UnkValueSet_b0225` in its own unit (2685) and `UnkCharClassRecord_ovb0127` in CCharClassComponent's unit. It now has one layout in `include/game/UnkCommand_b0163.h`:

- `component`, `function`: `CStrId`;
- `args`: `CRntVector<base::reflection::CTypedValue>`;
- `stream`: `CRntFile`;
- `source`: `ComponentFunction*` (null from a script);
- `field_0x78`: `bool`, no reader known.

The class keeps its placeholder name; the member names are inferred.

### Hand-written sources switched (all still match)

- **fn_71011ad580** (`src/game/UnkTU2742/UnkTU2742_CharEntry_ovb0216.cpp`) takes a `ComponentFunction*` and drops its local view.
- **fn_71011ad358 and fn_71011acf1c** (`src/game/CCharClassComponent/CCharClassComponent_Read_ovb0127.cpp`): fn_71011ad358, the empty message, uses `UnkCommand_b0163` instead of `UnkCharClassRecord_ovb0127`. fn_71011acf1c reads into `ComponentFunction`s.
- **lua_bind::SendMsgToEntity** (`src/game/UnkTU2666/UnkTU2666_lua_ovb0163.cpp`) includes the shared layout instead of defining its own.

### Left as they are

- **Unit 2685's view.** `UnkValueSet_b0225` (`src/game/UnkTU2685/UnkTU2685_ValueSet_ovb0225.cpp`) keeps its own view. It wraps the two ids in unions to match, so it is not switched here.
- **The destructor's view.** CCharClassComponent's destructor (`src/game/CCharClassComponent/fn_71011ace00.cpp`) keeps its `UnkEntry_0x98` view. That view's destructor stands for fn_71011ad580.

### Placeholders left

- `unk_prop_bag::UnkPropBag` (`src/game_s7/UnkPropBagS7.h`): the bag's type, which nothing names.
- `UnkCommand_b0163`: the message's class name.
- `UnkCommand_b0163::field_0x78`: no reader is known.

### Census (`tools/refl_families.py --census`)

The sub-family sizes are unchanged:

| Sub-family | Functions | Bytes |
|---|---|---|
| reflection-declared | 2,175 | 37,400 |
| reflection-open | 8,078 | 1,167,148 |
| reflection-functions | 79 | 187,412 |
| reflection-undeclared | 11,888 | 1,979,464 |
| reflection-other | 3,870 | 1,192,472 |

First placeholder in reach, before:

| Placeholder | Functions |
|---|---|
| `CVariable: field_0xa9` | 3,192 |
| `CBehavior: field_0x10` | 1,282 |
| `CCharClassComponent: UnkCharClassEntry_ovb0127` | 1,083 |
| `CWeaponMovement: pad_0x230` | 216 |

After:

| Placeholder | Functions |
|---|---|
| `CVariable: field_0xa9` | 3,240 |
| `CBehavior: field_0x10` | 1,282 |
| `CActorComponentDef: pad_0x8` | 661 |
| `CWeaponMovement: pad_0x230` | 216 |
| `CCharClassMovementComponent: pad_0x59` | 99 |
| `CCharClassAIComponent: pad_0x58` | 84 |

The `UnkCharClassEntry_ovb0127` row is gone. Those functions now stop first at their base, `CActorComponentDef`'s `pad_0x8`, or at their own class's padding. `ComponentFunction`'s remaining placeholders (the bag and the message) come later in their reach.

### Checks

- **trymatch.py:** fifteen direct runs, all match:
  - the three hand-written files above (26 functions);
  - the reflection sources of CCharClassComponent, CCharClassAIComponent, CCharClassUsableComponent, CCharClassMovementComponent, CCharClassGrapplePointComponent, CCharClassActivatableComponent, CCharClassFrozenComponent, CCharClassBillboardComponent, CCharClassPerceptionComponent, CCharClassPickableComponent, CCharClassScriptComponent and CCharClassFXComponent.
- **check.py --update:** "97315 functions in src/: O 96405, m 567, M 342, W 1".
  - No REGRESSION, DUPLICATE or RELOC line; 0 mismatched relocations.
  - Unchecked hand-written relocations are 12,268, at the ceiling.
  - No status change.
- **equiv_test.py --prune --write:** 0 of 895 rows taken out.
- **gen_classes.py:** 1 header written; `--check` clean.
- **Other gates, all pass:**
  - `decl_check --strict --base origin/main`
  - `struct_check --base origin/main`
  - `fakematch --unset --strict`
  - `rename --check`
  - `gen_commands --check`
  - `policy_check --base origin/main`
  - `unittest tools.tests.test_gen_classes`

### Reusable

- **CActorComponentDef's +0x8 and +0x10.** These are the component's name and type (`UnkComponentDef_b0129`, `CActorDef_ReadComponents`). Naming them would clear the new first placeholder, `CActorComponentDef: pad_0x8`, for about 660 functions.
- **Where a character class's component functions run.** fn_7101193f88 runs them on creation and fn_7100d7ac18 on reset.

**Documented-unknown tier for members the binary gives no meaning for (#960, 2026-12-05).**

**The decision.** The coordinator put this option to the owner: "Add a 'documented unknown' tier. A member keeps a neutral name with a comment recording the exhaustive search, counts as clean for the read, and is reported as its own figure, the way inferred names are." The owner answered (2026-12-05): "yes to the documented unknown tier". Everything below on how it works is the coordinator's design as implemented here, not the owner's words. Applying the tier to the strict and loose name figures as well as to the read is the coordinator's reading of "the way inferred names are"; `docs/reference.md` says so.

**Why.** Some real members have no evidence of meaning anywhere in the binary, so no honest name exists; under the placeholder rule everything that reaches them would fail the sampled read of a generated family forever.

### Mechanics

- `data/documented_unknowns.csv`: one row per data member or virtual slot: `class` (qualified), `member` (its neutral placeholder name as the source keeps it: `field_0x..`, `unk_0x..`, `vf_0x..` or `vf_<n>`), `header`, `date`, `evidence` (one sentence in words: who writes, who reads, what search was done), `uses` (the files where a use through a variable was checked by a person; see the pinned uses below).
- The source keeps the neutral name with a comment directly above it that starts "Documented unknown (data/documented_unknowns.csv): ..." and says what is known.
- `tools/dread/documented_unknowns.py` is the one shared helper. `spans()` ties a listed name to its class only where the text plainly shows that class, and refuses everywhere else: a missed tie costs nothing, a false one corrupts the figure. A name is tied only in these four places:
  - A direct declaration in the class's own block, when the block's full name (from its enclosing namespaces) is the listed one. Members of nested or local types do not count, and neither do uses.
  - A qualification that resolves to the listed class from where it stands: its enclosing namespaces, or a `using namespace` or `using` declaration of the text.
  - A bare name, or one after `this->`, in the body of the class's own function defined out of its block. The function must be at namespace scope and have a definition's shape. Names inside a local type do not count, nor a name the function declares itself.
  - After `->` or `.` on a plain variable (not itself the right-hand side of `->`, `.` or `::`), when the variable's nearest declaration in scope (in a region of the same function that holds the use; parameters count as the body's) has the class's type, the function spells the name in no declarator the pattern cannot read, and the file is one the row's `uses` column lists.
  - A text that aliases the short name, uses it as a template parameter, or defines another type of it ties nothing to that class. An anonymous namespace is a level of the qualified name.
- `tools/refl_families.py` and `tools/progress.py --quality` run the rule on the whole file a declaration, block or definition comes from, so its namespaces and using-declarations count. A piece found at several places keeps only what holds at all of them; `refl_families.py` works this out for every file up front, before any function is classified.
  - In `refl_families.py`, a tied name no longer blocks a function and is never the census's "first placeholder". `--why` lists the documented unknowns in reach. The census ends with a line counting the functions that reach one, by sub-family. `--sample` marks those functions, and `--json` records them.
  - In `progress.py`, names loose and strict are tested per definition, with the file's path (for the pinned uses). The loose functions that touch a documented unknown are a figure of their own. A function whose definition the tool does not find counts toward nothing in that figure, rather than the whole file's.

### Guards

`tools/documented_unknowns.py --check` is a new step of the policy job, next to the name-map checks. It fails in four cases:

- **A malformed row:** a column is missing, the evidence is empty or not a sentence, the date is malformed, a row is listed twice, a `uses` entry is not a source path, or the member is not a neutral member or slot form. Never a function's own name in the function list, an `Unk...` type, a class name, a `g_unk_` global or a `pad_` array.
- **A header that no longer agrees:** it is gone; its class block is not inside the listed namespaces; the block does not declare a member of that name directly; or the comment directly above the member does not say "Documented unknown".
- **A tree that holds a second type of the name:** any source under `src/`, `include/`, `drafts/` or `lib/` (its submodules when checked out) defines another type with a listed class's short name, defines the class outside its listed header, aliases the name, uses it as a template parameter, or declares it ahead in another namespace. Forward declarations in the right namespace, and `friend` declarations (any spacing), are fine. Today there is none.
- **A use through a variable that no person has checked (the pinned uses):** no pattern parses C++, so the variable rule is not trusted on its own. `--check` fails, naming the file and line, wherever the rule would tie a use in a file the row's `uses` column does not list, and on a listed file that no longer has such a use (stale). A new use anywhere, true or false, stops CI until someone has looked at the variable's type and added the file. Today the only listed files are the two writers of `CVariable::field_0xa9`: `src/game/CDaivoAIComponent/CDaivoAIComponent_Fields_l4ded68.cpp` and `src/game/UnkTU85/UnkTU85_Field_ovb0221.cpp`.

CLAUDE.md ("Names") says a row is a data member or a virtual slot of a class, never a function's own name in the function list, a type or a `pad_` array. It also says a row needs a whole-binary search for readers and writers, recorded in the pull request that adds it, that the row is deleted when a source for a name turns up, and (one sentence) that a use through a variable counts only in a file the row's `uses` lists.

### The first independent review's findings, and what changed

The review confirmed that, on today's tree, the tier exempts exactly the three listed members. It then found latent holes that would grant a false exemption to code written later. Each of its inputs is now a unit test that asserts no tie.

1. **The variable rule had no scope** (a `CVariable* p` in one function tied `p->field_0xa9` in another; an inner `Foo* v` shadowing a `CVariable* v` parameter). **Fixed** (and tightened again in the second round): a use ties only to the nearest declaration in scope in the same function.
2. **Access chains** (`a->b->path->field_0xa9`). **Fixed:** only a plain variable that is not itself after `->`, `.` or `::` ties.
3. **The class was matched by short name only** (`namespace game { struct CVariable ... }`, `Foo::CFunction*`, `using CFunction = Foo;`, `template <class CFunction>`). **Fixed:**
   - The table is keyed by qualified class.
   - Blocks need the listed full name, and qualifications must resolve to the listed class.
   - A text that aliases the name, uses it as a template parameter or defines another type of it ties nothing to that class.
   - `--check` has the tree-wide guard above.
4. **Nested and local types.** **Fixed:** only the class block's direct declarations count, and an out-of-line body skips local types.
5. **Not a definition** (a `case CFunction::Kind(1): {` label, a ternary with a braced initializer). **Fixed:** an out-of-line definition must be at namespace scope, its body must be the brace that follows the parameter list and qualifiers, and its head must be a return type and template head only.
6. **The source check was loose** (namespace words anywhere in the header; a nested struct's member or a use counted as the declaration). **Fixed:** the block must be inside the listed namespaces and the member declared directly in it. New tests cover a class outside its namespace, a nested member, a use, and the CLI's failing path (exit code 1 and the problem count).
7. **Wording.** CLAUDE.md now lists `vf_<n>` with the other forms and uses the reviewer's "a data member or a virtual slot of a class; never a function's own name in the function list, a type or a `pad_` array". `docs/reference.md` says the tier's reach into the name figures is the coordinator's reading.
8. **`documented_of` fell back to the whole file.** It now counts nothing when it does not find the function's definition.

### The second review round, and what changed

The re-check confirmed every earlier input is refused and the tree and census were right, but the variable rule could still tie falsely on shapes a pattern cannot parse. So the tool is now safe by construction rather than by parsing:

- **A. Pinned uses (the structural fix).** A use through a variable is tied only in a file the row's new `uses` column lists, and `--check` fails on any other file where the rule would tie, and on a stale listed file (the fourth guard above). Uses tied by the other three rules (the class's own block, qualification, the class's own out-of-line function) are not pinned.
- **B. Scope and unreadable declarators.** The use ties only to the nearest earlier declaration whose region holds the use (a parameter list or a condition belongs to the region it heads; a declaration inside parentheses that head no braced region has no scope the text shows and refuses). The rule refuses outright when the function spells the variable's name anywhere the pattern cannot read and it is not plainly read: after `,` or `*` in a declarator list, in a structured binding's `[ ]`, after a `>` or `decltype(...)` type, as a lambda's parameter. The reviewer's six inputs, each of which tied `p->field_0xa9` falsely, are `NoTie` tests, with five more variants where the outer `CVariable*` declaration is in scope.
- **C. Anonymous namespaces** are a level of the qualified name (`base::reflection::(anonymous)::CVariable`), so the reviewer's input ties nothing (test).
- **D. Order dependence in `refl_families.py`.** The ties of every piece of every source and header under `include/` and `src/` that spells a listed member are worked out once, before any function is classified, and intersected across all the files that hold the same piece. A test builds two headers sharing a block and checks the same answer whichever is parsed first, and that the block alone ties.
- **E. Positive ties through the real tool paths.** A test asserts that `refl_families.Headers` ties the three declarations in the real `include/base/reflection/ReflectedAttributes.h`, and another that `progress.documented_of` ties `CVariable::field_0xa9` in the two acknowledged real files (and does not without the file's path, or under another path). A regression that drops a legitimate tie now fails a test.
- **F. Small fixes.** The `friend` check tolerates any whitespace (`friend  class CVariable;`, `friend\n struct CVariable;`); the tree guard also scans `lib/` (a submodule that is not checked out is an empty directory, so it is skipped by itself).

### Rule text

- CLAUDE.md: the metric bullet, where the generated-family read is defined, and "Names", each with "(owner, 2026-12-05)", plus the pinned-uses sentence.
- `docs/reference.md`, "Decisions made": one row with the owner's words and date, why, and how to apply. It is marked as the coordinator's design, including the reading above, and now names the `uses` column and its guard.
- CONTRIBUTING.md, item 6.
- `docs/commands.md` regenerated in the first round: the new tool is in "Checks and progress" (its usage lines did not change since).

### The three rows (evidence in words)

- **`base::reflection::CVariable::field_0xa9`:** a whole-binary scan of every load and store finds it written together with `inherited` by one 16-bit store in three places: the constructor (fn_71000e6e4c), the finalization's merge (fn_71000e7f74) and the class finalization (fn_7100096884). The copy (fn_71000e6fd8) and the move (fn_7100097d18) copy it. It is set to true in one place only, CDaivoAIComponent's `refl_AddFields` (fn_71004ded68), on an inherited field that function re-describes. Nothing reads it.
- **`base::reflection::CFunction::field_0xb1`:** the class finalization (fn_7100096884) and the parent-attribute merge (fn_710009b594) clear it with the 16-bit store that sets `inherited`. The move constructor (fn_710009a6e0) copies it on its own. Nothing sets it to true, and its only reader is the slot-4 virtual.
- **`base::reflection::CFunction::vf_0x20`** (slot 4, fn_710009b678): returns `field_0xb1`. No direct or indirect caller was found anywhere; its only references are the two vtable entries.

Only the comment lines of these three members change in `include/base/reflection/ReflectedAttributes.h`. Nothing under `src/` changes, and no generator ran.

### Census (`tools/refl_families.py --census`)

| Sub-family | `main` before #956 | Merged after #956 (rounds 1 and 2) | Merged after #959 and #961 (round 3) |
|---|---|---|---|
| `reflection-declared` | 2,060 (32,172 bytes) | 5,183 (687,200 bytes) | **5,310 (694,420 bytes)** |
| `reflection-open` | 8,193 (1,172,376) | 5,070 (517,348) | **4,943 (510,128)** |
| `reflection-functions` | 79 | 79 | 79 |
| `reflection-undeclared` | 11,888 | 11,888 | 11,888 |
| `reflection-other` | 3,870 | 3,870 | 3,870 |

- **Moved by the table** (the real table against an empty one, on the round-3 tree): 3,135 functions are `reflection-declared` with the table and `reflection-open` without it (2,175 to 5,310); none moves the other way. With the table empty, every one of the 3,135 has exactly `field_0xa9`, `field_0xb1` and `vf_0x20` in its full reach and nothing else. The figure was 3,123 before #959 and #961; those two pull requests removed `CActorComponent`'s pad and `CBehavior`'s `UnkRefCounted`, which leaves 12 more functions whose only remaining placeholders are these three members.
- The census line reads: "Documented unknowns in reach: 3,325 functions, 3,135 reflection-declared (657,020 bytes) and 190 reflection-open (162,084 bytes)".
- **Top first-placeholder rows now:**

| Where | Functions |
|---|---|
| CBehavior: field_0x10 | 1,282 |
| CCharClassComponent: UnkCharClassEntry_ovb0127 | 1,085 |
| CWeaponMovement: pad_0x230 | 218 |
| CAnimTreeElement: pad_0x10 | 133 |
| CGrapplePointComponent: pad_0x3d | 132 |

### `--quality`

Hand-written names loose: 78 functions; names strict: 56 (first round). Of those, touching a documented unknown: 0. The hand-written functions that touch these three members (the constructor, the CDaivoAIComponent registration) still fail on their own `fn_<addr>` names and placeholder callees.

### Family reads

A change to `tools/refl_families.py` makes any recorded read of the reflection family stale by the project's rule. No read has passed, so nothing counted is lost: the one sub-family read of the day, `reflection-declared` on 2026-12-05, was a fail. The functions this tier brings into `reflection-declared` need a fresh read before they count.

### Tests and gates

- `tools/tests/test_documented_unknowns.py`: 40 tests.
  - What ties: a block in its namespaces, qualifications through namespaces and usings, the out-of-line body, a declared variable, the nearest declaration in scope.
  - Every input of both reviews as a "no tie" test, plus shadowing through `auto`, an undeclared global, a body that declares the name, and anonymous namespaces.
  - Pinned uses: ties only in a listed file; `--check`'s unlisted-file and stale failures; the column's form; the two real files through `progress.documented_of`.
  - Row forms, every source check, the tree guard's six kinds plus `friend` spacing and `lib/`, and the CLI's passing and failing paths.
- `tools/tests/test_refl_families.py` (24): a documented member does not block, the same name on another class does, a block in another namespace ties nothing, a piece shared by two files is judged the same whichever comes first, the real header's three members tie, and the census line.
- `tools/tests/test_progress_names.py` (20): names loose and strict, `loose_reason`, a file-level using-declaration tying a definition's use only in an acknowledged file, `documented_of` counting nothing when the definition is not found, and the figure in the report and both lines.
- `python -m unittest discover tools/tests`: 2,494 tests, OK.
- `tools/policy_check.py --base origin/main`: 0 problems.
- `tools/gen_commands.py --check`: current.
- `tools/rename.py --check`: 0 problems.
- `tools/documented_unknowns.py --check`: 3 rows, each agreeing with the source; no other type of the names in the tree; both listed files have their use and no other file has one.
- `check.py` was not run: there is no `src/` change, and another worker owns the build.

**Type CBehavior's +0x20 as the parent node's weak handle (#961, 2026-12-05).**

`behaviortree::CBehavior`'s member at 0x20 was typed `base::UnkRefCounted*`. It was the first placeholder in reach for 1,282 generated reflection functions, covering every behaviour-tree node class. It is now `WeakHandle* parent` (`include/game_s2/WeakHandle.h`), set in `data/class_members.csv` and regenerated into `include/reflected/behaviortree/CBehavior.h`.

### What it points at

| Evidence | What it shows |
|---|---|
| fn_7100394a88 (the constructor) | zeroes it |
| fn_7100394ac8 (the destructor) | drops its count and releases it at zero |
| fn_7100396290 (CComposite, add a child) | takes the composite's own weak handle (`GetWeakHandle`, created on first use), assigns it to the child's +0x20 (`AssignRef`), then appends the child to the composite's children at +0x30 |
| fn_71003a4cc0 (CDecorator, set the child) | does the same for the decorator's single child, kept at +0x30 |

So the member is a weak reference from a node to the composite or decorator that holds it. The name `parent` is inferred: no RTTI, reflection or string names it. `WeakHandle` is itself an inferred name already in the tree.

Both functions now use `behaviortree::CBehavior` instead of their local views, and both still match. `tools/gen_classes.py` loses the spelling for `base::UnkRefCounted*`, which nothing else used.

### The two `UnkRefCounted` structs

`include/base/UnkDestructors.h` (`base::UnkRefCounted`) and `include/game/UnkCallbackBase.h` (`::UnkRefCounted`) describe the same class. So do `UnkRefObject`, the base of `WeakHandle` in `include/game_s2/WeakHandle.h`, and the local `UnkRefCounted` in `src/game_s7/UnkHandleS7.h`. Each has:

- a vtable;
- a count at +8;
- release through vtable slot 2 when the count reaches zero.

Every concrete use found is a weak handle. For example, `UnkCallbackSet_7101a20950` is `CGameLink<CActor>` (its vtable), and its `owner` is filled through fn_710023b580, the weak-handle getter.

No source names the class, so it keeps its placeholder name. This change does not merge the declarations into one header:

- **Size.** About 140 files name one of the four.
- **Codegen risk.** The declarations differ in ways that change code generation. One is a virtual destructor called through `delete`, the others a `Delete()` or `vf_0x10` slot. One count is a union read through a reload, the others a plain `s32`.

Merging them is a hub migration (`tools/hub_migrate.py`, verified with `tools/baseline.py`), left as a follow-up.

### Placeholders left

`CBehavior`'s `field_0x10` and `field_0x18` stay `void*`:

- **+0x18** is most likely a `CEntity*`. Its readers reach +0x220 and +0x240, past `CActor`'s reflected 0x1b8 bytes, and `CEntity` is the only reflected class derived from `CActor`. No function shows the class itself, so it is not typed.
- **+0x10** is set through a vtable slot that composites pass on to their children. Nothing shows its type.

### Census (`tools/refl_families.py --census`)

The sub-family sizes are unchanged:

| Sub-family | Functions | Bytes |
|---|---|---|
| reflection-declared | 2,060 | 32,172 |
| reflection-open | 8,193 | 1,172,376 |
| reflection-functions | 79 | 187,412 |
| reflection-undeclared | 11,888 | 1,979,464 |
| reflection-other | 3,870 | 1,192,472 |

In the first-placeholder table, the 1,282 functions move from `CBehavior: UnkRefCounted` to `CBehavior: field_0x10`. They need `field_0x10` and `field_0x18` named before they leave the open sub-family.

### Checks

- **trymatch.py:** twelve direct runs, all match. They cover the reflection sources of CBehavior, CBaseAction, CComposite, CDecorator, CEmmyChaseAction, CInverter, CSelector and CSequence, CComposite's destructor unit, and the two rewritten functions.
- **check.py --update:** "97315 functions in src/: O 96405, m 567, M 342, W 1". No REGRESSION, DUPLICATE or RELOC line, and no status change.
- **equiv_test.py --prune --write:** 0 of 895 rows removed.
- **verify.py --regen gen_classes:** PASS, with 0 headers written or removed.
- **Other gates, all pass:**
  - `decl_check --strict --base origin/main`
  - `struct_check --base origin/main`
  - `fakematch --unset --strict`
  - `rename --check`
  - `gen_commands --check`
  - `policy_check --base origin/main`
  - `unittest tools.tests.test_gen_classes`

### Note

This branch and the CActorComponent pull request (#959) both edit the spelling table in `tools/gen_classes.py`. #959 adds lines after `CEntity*`, and this branch removes the `base::UnkRefCounted*` lines just below them. The edits are close, so a merge may need the two hunks put side by side.

**Describe CActorComponent's members at 0x10 to 0x2c (#959, 2026-12-05).**

`CActorComponent`'s bytes 0x10 to 0x2c were one `u8 pad_0x10[0x20]`, the first placeholder in reach for about 1,520 generated reflection functions (every component's). They are now six members in `data/class_members.csv`, regenerated into `include/reflected/CActorComponent.h`:

| Offset | Member | Type | Name tier | Evidence |
|---|---|---|---|---|
| 0x10 | `definition` | `CActorComponentDef*` | inferred | The constructor (fn_710024f694) zeroes it; fn_710024f8ac sets it once from its argument; fn_7100253ad4 (CActorComponentDef's unit) turns the s32 at +0x1c that `CActorComponentDef_ReadFromFile` stores into the update period; two vtable slots read the definition's +0x20 and +0x18; `fn_7100a4add0` and `CLavaPoolComponent_InitFromCharClass` cast it to their `CCharClass...Component`, classes derived from `CActorComponentDef` |
| 0x18 | `owner` | `CActor*` | inferred | Zeroed by the constructor; CComponent's fn_71010c41c0 stores its argument here and also at +0x30 when its class is CEntity's; the bEnabled getter's test (fn_710024fbc8) reads the owner's +0x1a8/+0x1b0/+0x1b4, inside CActor's reflected 0x1b8 bytes |
| 0x20 | `bWantsEnabled` | `bool` | reflection | CComponent's reflected property `bWantsEnabled`: its getter (fn_71010c580c) reads this byte; fn_710024f8ac and fn_710024f918 set it from vtable slot 0x120 (by default the definition's +0x20) |
| 0x21 | `bUseDefaultValues` | `bool` | reflection | CComponent's reflected property `bUseDefaultValues`: its getter and setter (fn_71010c58b4, fn_71010c5900) read and write this byte; the character-class components copy their class's values in only when it is set |
| 0x24 | `update_elapsed` | `f32` | inferred | CActor's component updates (fn_7100232c90, fn_7100232d4c): with a nonzero period, the steps due are (this + dt) / period; restarted at the definition's period with the next one |
| 0x28 | `update_period` | `f32` | inferred | Same updates: zero means every frame, positive every period; fn_710024fb64 sets it to at least the frame timer's step; fn_710024fba8 returns it when positive |

The constructor writes nothing at 0x2c and nothing in the unit reads it: it is the compiler's tail padding. `CActor` has no header yet, so both pointers are forward declarations (`tools/gen_classes.py`'s spelling table gains `CActor*` and `CActorComponentDef*`).

### Generator change: aligned leading pads instead of base tail pads

With the members described, the generator still kept `u8 pad_0x2c[0x4]` in `CActorComponent`, because some derived classes (`CBTObserverComponent`, `CMagnetSurfaceComponent`, both with no members) declare their own bytes as a padding array at 0x30, which would otherwise move into the base's tail at 0x2c. `gen_classes.py` now declares such a leading padding array `alignas` the base's size (`lead_alignment`), so the base needs no padding member. A derived class with a member the generator cannot spell is not declared at all, so it no longer holds the base's padding either. Side effects, all regenerated: `CSonarTargetComponent`, `CActivatableByProjectileComponent`, `CCharClassModelUpdaterComponent` and `behaviortree::CEmmyStateAction` lose a tail pad, and six derived headers gain `alignas` on their leading pad. No hand-written class derives from any of them. `tools/tests/test_gen_classes.py` covers the new cases.

### Hand-written sources

fn_710024f8ac (`src/base/UnkUnit342/UnkUnit342_Attach_b66a1.cpp`, CActorComponent's unit) uses the class instead of its local view, and still matches. fn_710024f918 (`src/game/CActorComponent/CActorComponent_KeyedMap_ovb0062.cpp`) is left on its view: its active test reads the owner's +0x1a8/+0x1b0/+0x1b4, and `CActor` has no layout to name them yet. No source used the old pad, so nothing else broke. Other units' views of a component's start (for example `UnkBaseComponent` in `include/game/UnkComponent.h`, `UnkDamageTriggerComponent_dtc`, which still calls +0x21 `enabled`) are left for a sweep.

### Census (`tools/refl_families.py --census`)

| Sub-family | Before | After |
|---|---|---|
| reflection-declared | 2,060 functions (32,172 bytes) | 2,175 (37,400) |
| reflection-open | 8,193 (1,172,376) | 8,078 (1,167,148) |
| reflection-functions | 79 | 79 |
| reflection-undeclared | 11,888 | 11,888 |
| reflection-other | 3,870 | 3,870 |

The first-placeholder table loses `CActorComponent: pad_0x10` (1,520 functions). Those functions now meet the next placeholder further down their own chains: `CWeaponMovement: pad_0x230` (216), `CGrapplePointComponent: pad_0x3d` (131), `CSceneComponent: pad_0x3d` (98), `CCharClassComponent: UnkCharClassEntry_ovb0127` (1,083, from 1,076), and others. 115 functions now have no placeholder in reach.

### Checks

- Fourteen direct `trymatch.py` runs (the hand-written source above, four hand-written sources that include component headers, and the reflection sources of every regenerated header): all match.
- `check.py --update`: 97315 functions in src/: O 96405, m 567, M 342, W 1. No REGRESSION, DUPLICATE or RELOC line, and no status change. `equiv_test.py --prune --write`: 0 rows removed.
- `verify.py --regen gen_classes`: PASS. `decl_check --strict --base origin/main`, `struct_check --base origin/main`, `fakematch --unset --strict`, `rename --check`, `gen_commands --check`, `policy_check --base origin/main` and `unittest tools.tests.test_gen_classes` all pass.

### Reusable

- The reflected property getters and setters registered for a class (the `_b..._GetterFunction` invokers in `src/reflection/`, and their clones in `src/clones/` with the offset as a template argument) name storage that the reflection itself records only as a property. That is a reflection-tier source for member names.
- A base class's tail padding no longer has to be a member when its derived classes start with padding arrays.

**FOR THE OWNER: one string-id class (removes UnkStrId) (#956, 2026-12-05).**

On 2026-12-01 the owner decided that `UnkStrId` stays a placeholder: a second string-id class beside `base::global::CStrId`, kept because no single class reproduced every match. This pull request removes it. It shows that one class, `CStrId`, with two move forms reproduces every match in the tree:

- `CStrId::operator=(CStrId&&)` is exactly as on main (release, then take, with no emptying store). SAlpha's `fn_71001a6f54` matches only this way, and it still does.
- `CStrId::ReleaseAndTake`, already on main for the record and iterator moves, is the second form: release, leave the id empty, then take. The emptying store is overwritten at once, but with it a moved-from temporary's destructor folds away completely. Every former `UnkStrId` site now takes its temporary with it. A new rvalue overload lets a site write `id.ReleaseAndTake(CStrId(text, true))`.

What changed:

- `include/base/global/CStrId.h`: the `UnkStrId` class is gone, with no alias; `ReleaseAndTake` gains its rvalue overload and a comment on the two forms.
- `CFunction::name` (and `GetName()`, added by #954) is a `CStrId`. The reflected-field registration macro and `tools/refl_attrs.py` emit `fn->name.ReleaseAndTake(...)`, and `tools/gen_reflection.py` parses it; their tests are updated.
- `tools/gen_tables.py` emits `ReleaseAndTake` for its id fields, and `src/tables/boss_rush_7100db8dec.cpp` is regenerated with it.
- 91 hand-written sites that held an `UnkStrId` now call `ReleaseAndTake`. They include the record readers, the query-system filters (18 files), the character-class readers, the cutscene and AI tables, and UnkTU2615's dialog slot (which drops its local slot struct). Two drafts get the same change. Duplicate `using base::global::CStrId;` lines left by the rename are removed.
- `CCharClassBillboardComponent_ReadFromFile` builds each id in a small block before its slot takes it. The original computes the slot's address after the id is built, as an overloaded `=` does; a member call names the slot first. The block reproduces that order. There are no barriers, attributes, `volatile` or casts anywhere in the change.

**Byte-match drafts 0x71005c3160 and 0x71005f5c3c (held at the relocation ceiling) (#957, 2026-12-05).**

Two drafts now byte-match under trymatch. Both stay in `drafts/`, graded `match` (100.0, from `recipes2`), because promoting either one raises an unchecked-relocation count above its ceiling. No ceiling was raised. No source under `src/` changes, and neither does `data/functions` or `data/equivalence.csv`.

### Matched, held at the relocation ceiling
- `0x71005c3160` (CHydrogigaAIComponent's unit, zipline rail): the lookup-order recipe from #953. The kind global is read into a plain local before the key, and the `alignas(8)` kind is set from that local after it. Score went from 7 to 0.
  - Held because of 4 unresolved relocations, all to its own function-local static `s_rail` and that static's guard variable (an adrp/lo12 pair for each).
  - When it is promoted, its two placeholder structs need file-local names. `UnkHydrogigaAI_b0166` and `UnkHydrogigaPart_b0166` clash with the different definitions in `UnkTU883_Hydrogiga_ovb0166.cpp`, and `struct_check` fails on them.
- `0x71005f5c3c` (CKraidShockerSplashAttack spawn): two fixes took it from 5 to 0.
  - The speed formula computes its dividend first (`numerator / (...)`).
  - The definition name's text is read into a local before the definition type id is read.
  - Held because of 1 unresolved relocation: the call to the generated `refl_FindTyped` specialization for `0x71005f5f1c`. That function is matched, but check.py cannot tie its template name to an address. Naming it may be a better fix than raising the ceiling.

### Tried, not matched (sources restored)

| Function | Recipe tried | Class |
|---|---|---|
| `0x7100acb14c`, `0x7100b2bb00`, `0x7100b486dc`, `0x7100dd1250`, `0x7100dd8f54` (one state-machine template) | not really void; split state-change helper; explicit found flag | the value left in x0 is scratch (the lifted callers discard it); the original keeps the "entered" flag in its own register (control flow) |
| `0x71005bf13c` (draft) | lookup order | worse (9 to 12): across two lookups the original loads both GOT addresses once, ahead of the first key |
| `0x71004d29dc` (draft) | lookup order, key first | 36 to 35; the rest is the order and pairing of a request block's stores |
| `0x710038f50c` | sum of squares | FP scheduling of the horizontal-only selects |
| `0x7100703fec` | sum of squares | 22 to 19; y/z register naming and select order remain |
| `0x71004e22d8` | sum of squares, plus the index-first address | 18 to 10, permute 10 to 10; the goal's z load and a vtable slot load are scheduled differently |
| `0x71010d1a90`, `0x710045b078` | sum of squares | scheduling of independent loads |
| `0x7100216b00` | store order in the range helper | worse |
| `0x71006314b4` | component-wise stores | worse |
| `0x7100079fb0` | one result local | register choice for the identity constants |
| `0x71009881b0` | index-first slot address | madd operand order |

### Skipped (by class)
- Lookup callers already in recipe form, or off the lookup's own code: `CSubAreaManager_Reset`, `0x71002b3828` (loop induction), `0x71006927ec`.
- Recipe 2 rows where x0 is scratch or the function already returns a value: `0x7100000d40`, `0x7100c9cb50`, `0x7100015b6c`.
- Drafts that are stack-slot or static-guard GlobalMerge cases (`0x710107f0a0`, `0x7101085540`, `0x710107e3f0`, `0x710108b820`, `0x710108bb10`, `0x710108bdd0`, `0x710108c4d0`, `0x710108da80`), a CStrId destructor inside a shared inline helper (`0x710077b638`), and drafts more than 50 instructions away.
- Sum-of-squares minors whose remaining differences fall in skip classes: FP or store scheduling, argument copies, commutative operands, registers only, or far off (16 functions).

Counts: (a) and (b) minors, majors and functional: 31 triaged, 0 matched. (c) drafts: 20 triaged, 2 matched (held).

### Check
`check.py --update` after merging main: 97315 functions in src/: O 96405, m 567, M 342, W 1; 567848 relocations checked, 0 mismatched; unchecked at the ceiling (hand-written 12268, generated 27372). No REGRESSION, DUPLICATE or RELOC line. `decl_check --strict`, `struct_check`, `fakematch --unset --strict` and `rename --check` pass.

### Reusable findings
1. **A sum of squares can still differ with the split-z recipe applied** when the remaining differences are load scheduling or register naming. The recipe paid only where those were the sole differences.
2. **An FP quotient whose dividend the original computes first** matched when the dividend was written as its own local before the division.
3. **A pointer argument computed from a field just before a call** (the name's text) can be read into a local ahead of an unrelated global read to fix their order.
4. **A byte match that adds a function-local static, or a call to a generated `refl_FindTyped` specialization, needs the relocation ceiling settled first.** Check this before promoting a draft that has either.

**Give CRntVector::GrowAt the inline hint; drop flatten from its 10 inlining callers (#955, 2026-12-05).**

`CRntVector::GrowAt` is now declared with the `inline` keyword, and `__attribute__((flatten))` is gone from the 10 functions in 7 files that inline it. This answers follow-up item (v) of docs/reviews/2026-12-01/followups.md: should GrowAt's inlining be reproduced some other way than `flatten`?

**Finding.** Clang 9 gives a function its inline hint only when `inline` is written on it; a definition in the class body without the keyword gets none. With the hint, the inlining threshold for that callee is 325 instead of the plain 250. GrowAt's inline cost separates the original's two kinds of use exactly:
- **At or under 325, inlined in the original.** A constant index (`GrowAt(0)`, cost 320) and the byte and bool arrays inline unaided under the hint.
- **350 and up, a call in the original.** Examples: CSelector's call (cost 350) and the out-of-line copies themselves (480 to 630). At least 14 matched callers use `extern template` for such calls: CSelector, CSequence, CParallel, CSceneManager, CGUIManager, CMenuEntryDataSet, CLegendMenu, CMainMenu, CDebugMenu, CKraidSpinningNails, CEnemyMovement, CBillboardCollision Move/Remove, CCharClassArachnus, UnkUnit241, CNavMesh.

The element type does not decide it: CSelector and UnkUnit280 both have 8-byte trivial elements, and the original treats them differently. A global setting does not fit either: `-inline-threshold=650` matches an out-of-line copy without `flatten` but breaks 3 of 3 controls tried. GrowAt's body itself was already right: the clone `fn_710039657c`, a plain explicit instantiation, matches.

**Cleaned (7 files, 10 functions):**
- `UnkUnit280_FrontForward_A1_b76` (2)
- `UnkTU280_Scene_ovb0254` (2)
- `UnkTU2565_Records_ovb0238`
- `CTunableMusicManager_SetActive_lfdcf2c`
- `UnkTU83_reflection_ovb0173` (2)
- `CCutsceneComponent_Actors_ovb0077`
- `CCutsceneComponent_UpdateActorFlags_l7a7c40`

**Left alone, and what each would need:**
- **32 files, about 40 functions: GrowAt's out-of-line copies.** The function at the address *is* GrowAt for one element type. The source writes it as a one-line wrapper so the symbol carries the address, and `flatten` pulls the body into that wrapper. The original inlined nothing there.
  - To drop the attribute, the address-mapping tool (`symbol_address` in `tools/asmdiff.py`) would need to accept an explicit instantiation of a real element type, for example from a data table.
  - Or each copy would need its own element type. Several copies share `UnkOwnedList` today, so one instantiation could not name them all.
  - Either way it is a tool change plus a sweep.
- **`fn_71007253b8`.** It is one of these copies (cost 630). Its comment said GrowAt was inlined into a caller; it now says what it is. Its code is unchanged.
- **About 75 other `flatten` files: not about GrowAt.** They cover copy constructors, destructor chains and reflection helpers. At least one, `CEmmyAIComponent_DefCopy`, is the same kind of out-of-line copy (copy constructor, cost 405). The same cost-window test could check those families and the `always_inline` helpers in `include/base/` for this cause.

**Sample and controls** (direct trymatch, one file per call):
- **The 7 cleaned files:** all their functions match without `flatten`. The only miss is `UnkTU280`'s `fn_71001fca5c`, already NON_MATCHING(minor) and unchanged.
- **The tested out-of-line copies:** without `flatten`, GrowAt stays a call (cost 480 and 630 > 325), as expected. With `flatten` kept they all still match: 6 sampled files, plus UnkTU83_VectorIds 20/20 and SLogicPathNode_Paths 18/18.
- **Controls without `flatten`:** CSelector, CSequence and CMenuEntryDataSet call GrowAt out of line; UnkTU2562 fn_7100e2308c and fn_7100e22a74 inline it on their own. All 6 control files match. Also unchanged: CParallel, UnkUnit241, CBillboardCollision Move/Remove, CCharClassArachnus, CEnemyMovement, CDebugMenu, CLegendMenu, CMainMenu, and clones_01 (1001/1001).

**Check:** `97315 functions in src/: O 96405, m 567, M 342, W 1`. Results:
- No REGRESSION, DUPLICATE or RELOC line.
- 0 mismatched relocations.
- Unchecked relocations at the ceiling: hand-written 12268, generated 27372.
- Status files unchanged from main.

**Gates:** decl_check `--strict --base origin/main`, struct_check `--base origin/main`, `fakematch --unset --strict` and `rename --check` all pass.

**CFunction as a polymorphic class, invoker_data, typed reflection converters (#954, 2026-12-05).**

CFunction (`include/base/reflection/ReflectedAttributes.h`) becomes a real polymorphic class with named virtual functions. Its invoker data gets a name and a type, and the generator now emits that name. The roughly 500 reflection converter functions now have a typed signature. No bytes change: the check line is identical before and after.

### A. CFunction as a polymorphic class
- The hand-written `UnkReflFunctionVtbl` struct and the inline `Attrs()`/`ParamAttrs()` helpers that called through it are gone.
- CFunction now declares its 14 slots as virtual functions, in the order of its virtual table (`// vtable g_unk_7101a1b460`).
- The destructor is mapped to fn_710009aae8 through its asm-label comment.
- The slot names below are inferred from what each slot does.

| Slot | Name | Evidence |
|---|---|---|
| 0, 1 | `~CFunction` | destructor and deleting destructor |
| 2 | `Invoke(void* object, FunctionArguments* args)` | inferred; `FunctionArguments` (values, count) is also inferred |
| 3 | `IsInherited` | inferred |
| 4 | `vf_0x20` | its meaning is not shown, so the placeholder stays |
| 5 | `GetReturnType` | inferred |
| 6, 7 | `ReturnsReference`, `ReturnsMutableReference` | matching names already in `data/names.csv` |
| 8 to 11 | `Attrs` and `ParamAttrs`, const and non-const | inferred; the registrations call the non-const overloads (slots 9 and 11) |
| 12 | `ParamAttrCount` | inferred |
| 13 | `GetName` | inferred |

The two flag bytes:
- **`inherited`** (0xb0, inferred). The class's finalization (fn_7100096884) sets the 16-bit word at 0xb0 to 1 on every function it takes from the parent class:
  - on a copy of the parent's function, when the class has none by that name;
  - through fn_710009b594 when it has one, which merges the parent's attributes into the class's own.

  No registration sets it.
- **`field_0xb1`** stays a placeholder. It is cleared by the same store, slot 4 returns it, and nothing sets it.

CVariable's byte at 0xa8 is set the same way by that finalization, for each field taken from the parent. It is renamed to `inherited` (inferred). `field_0xa9` stays a placeholder.

`UnkStrId name` is unchanged, as the owner decided.

### B. `CFunction::field_0x40` becomes `void* invoker_data` (inferred)
- Invoke passes this field as the invoker's first argument: `invoker(invoker_data, object, args)`.
- Every registration sets it to null.
- Every invoker in `base/reflection/UnkReflValue.h` ignores that first parameter.

Changes:
- **Generator:** `tools/refl_attrs.py` (both places it emits the assignment) and the patterns in `tools/gen_reflection.py`, with their tests.
- **Shared macro:** `DREAD_REFLECTED_FUNCTION_DESCRIPTION`.
- **Hand-written registrations:** six files.

`verify.py --regen gen_reflection` passes, and `src/reflection` regenerates unchanged because it goes through the macro. No RELOC line appears.

### C. Local views of CFunction: not done
These need changes beyond what this pull request may make:
- **The destructor view in `reflection_FunctionAttrs_ovb0102.cpp`** stores the vtable pointer by hand. Defining the real `~CFunction` there would need the members' destructors (CRntVector, Attributes) to produce the same sequence. Not attempted.
- **The move-constructor views** (`CClass/fn_7100096c80.cpp` and five more, listed below) need a move constructor on CFunction. That in turn needs one on `UnkStrId`, which has none and is kept as it is.
  - `fn_7100097550.cpp`
  - `CClass_ReserveFunctions_l097f80.cpp`
  - `UnkReflFunctionArrayInsert_b62a1.cpp`
  - `UnkReflFunctionIterMove_A1_b75.cpp`
  - `UnkTU83/fn_71000dded4.cpp`

The local views stay as they are.

### D. Converters typed as `void(void* dst, const void* src)`
- Every function passed at a converter position of the registration helpers was rewritten mechanically: 495 functions, one declaration each, across 162 files.
  - `include/game/UnkTUInit.h`: `InitEnumConverters`, `InitConverter`, `InitConverterTo`, `InitConverterFrom`.
  - `src/game_5821e4/UnkStaticInit.h`: `InitEnum`, `InitFlagSet`, `InitConversion`.
  - `src/game_s7/UnkStaticInitS7.h`: `InitConversion`.
- The helpers now take `base::reflection::TypeConverter::Function` and store it directly.
- `FromUntypedDecl` is deleted. The alias `using UnkConversion = TypeConverter;` is deleted, and its uses in 115 files now name `TypeConverter`.
- 21 converters already have typed definitions under real names, for example `AssignStrIdFromRntString` and `AssignRntStringVectorFromCString`. Their call sites cast to `TypeConverter::Function` instead of `void (*)()`.
- No definition disagreed: all 495 had exactly one `void fn_X()` declaration.

### Measurements
**Census (`refl_families.py --census`), before and after:**

| Sub-family | Functions |
|---|---|
| reflection-declared | 2,060 |
| reflection-open | 8,193 |
| reflection-functions | 79 |
| reflection-undeclared | 11,888 |
| reflection-other | 3,870 |

The counts do not change.

**First placeholder in reach:**
- CFunction was `UnkReflFunctionVtbl` (2,943 functions) and is now `UnkStrId`, the type of `name` (2,943).
- CVariable was `field_0xa8` (239) and is now `field_0xa9` (239).

**UnkStrId probe** (a temporary local change, reverted, not committed): `name` and `GetName()` were retyped to `CStrId`.
- 0 functions leave `reflection-open`.
- All 2,943 functions behind CFunction fall to the next placeholder, CVariable's `field_0xa9` (3,178 functions in all).

### Check line
- **Before:** 97314 functions in src/: O 96399, m 572, M 342, W 1. Relocations: 0 mismatched; unchecked hand-written 12256 and generated 27372, both at the ceiling.
- **After:** identical before the merge of origin/main. After it: O 96405, m 567, M 342, W 1. Relocations: 0 mismatched; unchecked hand-written 12268 and generated 27372, both at main's ceiling. `--update` writes no status rows of its own, so this is main's state.
- No status changes.

**Gates:**
- passed: `rename.py --check`, `rename_global.py --check`, `decl_check.py --strict --base origin/main`, `struct_check.py --base origin/main`, `fakematch.py --unset --strict`, `gen_commands.py --check`, `policy_check.py --base origin/main`
- tests: test_gen_reflection, test_refl_attrs and test_refl_families (119 tests) pass

**Match five minor functions: kind-before-key lookups and the shot pick (#953, 2026-12-05).**

Five `NON_MATCHING(minor)` functions now match byte for byte (status m -> O). Their comments are gone, and their `data/functions` rows and `data/equivalence.csv` entries are updated.

### Matches
- `0x71002e55e8` (CLookAtEntityControl look-at target): the kind global is read into a local before the id, and the addressed kind is set from that local after it.
- `0x710115fe20` (CLifeComponent): same lookup recipe; earlier tables had skipped it.
- `0x7101066438` (UnkTU2661): same lookup recipe; earlier tables had skipped it.
- `0x710112c4d8` (CSpawnPointComponent weak target): same lookup recipe; earlier tables had tried it without this order.
- `0x7100ed6448` (CTunableShotManager shot pick), two fixes:
  - It returns the picked shot. Its lifted callers use the return value, and the original leaves it in the return register.
  - The squared distance adds the x and y terms first, then adds the z term in a second statement, with the start point read into locals first.

### Tried, not matched (sources restored)

| Function | Class |
|---|---|
| `0x710012436c` | vertex address order of the shared edge computation |
| `0x7100d617d8` | FP scheduling, commutative operands |
| `0x7100835a74` | vtable load hoisted; argument store order |
| `0x7100e71858` | registers in a copy loop |
| `0x7100b455b8` | GOT and select scheduling in a sound helper |
| `0x710000cf10` | load order of loop-invariant keys |
| `0x71010401e0` | PushBack helper registers (a by-value parameter was tried) |
| `0x7100497b38` | loop latch; increment forms tried |
| `0x7100fbaeb0` | one inline destructor needs opposite compare orders in two contexts (3 -> 2) |
| `0x71006049a4` | matches only with a double-negation steering form, not kept |
| `0x71001bab30` | and-reduction order of an unrolled loop |
| `0x7100e3cee0` | FP registers and load order; reordering the stores did not help |
| `0x710122cc20` | address-register scheduling of six pair stores |

### Skipped, by class (25)
- FP scheduling: 9 (one permute reached 14 -> 7, only with messy forms)
- Register choice or argument copies: 4
- Independent store order: 3 (one permute reached 11 -> 6, only by moving a global store)
- Loop induction or latch: 3
- Address or constant scheduling: 2
- Registers inside a shared inline helper that matches in another caller: 2 (CRntDictionary::Insert, Enqueue)
- Destructor vptr store scheduling: 1
- Permute reached only 14 -> 12: 1

### Bands
- 10-14 differing instructions: all 32 untried functions triaged; 1 matched, 7 tried, 24 skipped. None left untried.
- 15-19: 6 of 24 triaged; 1 matched, 4 tried, 1 skipped. 18 left untried.
- Earlier-table retries under the new finding: 3 matched, 2 tried.

### Reusable findings
1. **Lookup through `fn_7100deba8c` / `fn_7100debbc8` with `&key, &kind`.** It matches when written in this order:
   - read the manager;
   - read the kind global into a plain local;
   - read the key or id;
   - declare the addressed `alignas(8) u32 kind` from that local.

   The original loads the kind before the key and stores it after. Older files that held the kind global's address in a pointer local, or read it at the declaration, were the near-misses.
2. **A minor whose original leaves a value in `x0` at its return may be a non-void function.** Check its callers (the lifted callers show it).
3. **For a sum of squares where the original finishes x and y before loading z,** write the z term as a separate `+=` after the x/y sum, with the subtrahend point read into locals first.

### Check
`check.py --update` (before the merge of main): 97314 functions in src/: O 96404, m 567, M 342, W 1; 567812 relocations checked, 0 mismatched; unchecked at the ceiling (hand-written 12256, generated 27372). No REGRESSION, DUPLICATE or RELOC line. After merging main, all five still match under trymatch. decl_check --strict, struct_check, fakematch --unset --strict and rename --check all pass.

**Land 0x7100f8e1ac on a raised ceiling (inline pool helpers' guards and statics) (#952, 2026-12-05).**

Lands 0x7100f8e1ac (`src/game/UnkTU2604/fn_7100f8e1ac.cpp`, the sound map's insert, 1,244 bytes) as a byte match, `U` to `O`. The recipe sweep (#949) matched its bytes with the index-first bucket address and held it in `drafts/`, because `check.py` reported 12 unchecked relocations above a ceiling of 0.

**The ceiling.** One row is added to `data/reloc_ceiling.csv`: `0x7100f8e1ac,unresolved,12`. The coordinator read all 12 targets from `check.py`'s own result for the object before raising (the worker raised nothing):

| Count | Target | What it is |
|---|---|---|
| 6 | guard variable for `base::global::EnsureStringPool()::s_holder` | guard of an inline helper's static |
| 2 | `base::global::EnsureStringPool()::s_holder` | static of an inline helper |
| 3 | guard variable for `base::global::EnsureFilePathPool()::s_holder` | guard of an inline helper's static |
| 1 | `base::global::EnsureFilePathPool()::s_holder` | static of an inline helper |

All 12 are GOT references. Every one is a guard variable or a static of an inline helper defined in a header, which is the class the owner approved on 2026-12-04 for a coordinator-run raise (the same helper as #937). None is the function's own local static, a vtable or anything else. No other ceiling row changes.

**How it was done.** `drafts.py promote --write` moved the draft to `src/` (its row leaves `drafts/INDEX.csv`); `check.py --version 2.1.0 --update` without a raise listed the 12; `check.py --version 2.1.0 --update --raise-reloc-ceiling 0x7100f8e1ac` then exited 0.

**Check summary.** `97315 functions in src/: O 96400, m 572, M 342, W 1`; 0 mismatched relocations; no `REGRESSION`, `DUPLICATE`, `RELOC`, `REFS` or `UNCHECKED` line; unchecked hand-written 12,268 at a ceiling of 12,268 (12,256 before, plus these 12).

**Reusable.** A byte-matching function that constructs string ids and file-path ids inline carries these guard and holder references until `check.py` can verify inline-helper statics at shared addresses (`docs/reviews/2026-12-01/followups.md`, item (p)).

**Give CVariable, TypeConverter and CFunction typed layouts (#951, 2026-12-05).**

A layout batch on the reflection core: the three record types the typed reflection dictionaries hold get real
members, with no byte change (check line identical before and after, 0 relocation mismatches, ceiling unchanged).

### Layouts

**CVariable** (`include/base/reflection/ReflectedAttributes.h`, 0xb0; engine name from its reflection description)

| Offset | Member | Evidence |
|---|---|---|
| 0x00 | `global::CStrId name` | AddReflectedField stores it (inferred name) |
| 0x08 | `u32 offset` | 0xffffffff for a property; the field walk and value read/write use it (inferred) |
| 0x10 | `const CType* type` | inferred |
| 0x18, 0x28 | `InlineValue getter, setter` | new 16-byte `InlineValue {u64 storage; const CType* type;}` (inferred name): the accessor's index among the class's functions (fn_71000e8118 / fn_71000e8180), then a `const CFunction*` once fn_71000e7e54 resolves it |
| 0x38 | `Attributes attrs` | default type is the field's type (fn_71000e6e4c) |
| 0x70 | `Attributes element_attrs` | the keys registered there are element-level ones (inferred) |
| 0xa8, 0xa9 | `bool field_0xa8, field_0xa9` | placeholders: cleared by the constructor, copied by the copy; no reflection function reads either |

`Attributes` gains the constructor the field constructor uses (`values(0x3e)`, default type, target).
The field constructor, the class resolve pass, the field walk (`UnkTU85_Field_ovb0221.cpp`, `CClass_Resolve.cpp`,
`UnkFunctionRefs_Resolve_b52.cpp`, `CClass_Finalize_A1_b71.cpp`) now take `CVariable*` and use these members; the
local views `UnkTypedWord85`, `UnkAttrContainer85`, `UnkFieldNew85` and `UnkReflClassEntry` are gone.
`attrs_0x70` becomes `element_attrs` in the generator (`tools/refl_attrs.py`) and `src/reflection/` is regenerated.

**TypeConverter** (was `UnkConverter`; `include/base/reflection/UnkReflConverter.h`, 0x20; name inferred: no
RTTI, string or MEDS name exists)

| Member | Evidence |
|---|---|
| `void* from, to` | the source and target types' name keys (CType_AddConversion, the conversion lookups) |
| `Function convert`, `using Function = void (*)(void* dst, const void* src)` | called as convert(dst, src) by fn_710009d7a8, CType_AssignOrConvertValue, fn_710009da40; `CType.cpp` now calls it with no cast |
| `TypeConverter* next` | the registry list (fn_71000a16c4) |

The class rename touches every user (about 60 files). The game_s1 initialisers that assign `.convert` directly
now declare their converters with the true `(void* dst, const void* src)` signature. About 480 other converter
functions, in about 170 files, are still declared `void fn_X()` (the placeholder form) and pass through the
registration helpers (`game/UnkTUInit.h`, `game_5821e4/UnkStaticInit.h`, `game_s7/UnkStaticInitS7.h`). Those
helpers store them through `base::reflection::FromUntypedDecl`, which only restates the type and goes once those
declarations are typed. `UnkConversion` stays as an alias of TypeConverter in about 110 static initialisers for
the same follow-up.

**CFunction** (0xb8; engine name): `u8 unk_0x50[0x62]` becomes `Attributes attrs` (0x50; slots 8 and 9 return it)
and `CRntVector<Attributes> param_attrs` (0x88; slots 10 to 12). The two bytes slots 3 and 4 return are now
`bool field_0xb0, field_0xb1` (placeholders: fn_710009b594 sets them 1 and 0; no registration sets them). The
trailing padding `unk_0xb4[4]` is dropped. The definition moves below `Attributes`, which it now holds by value.

### Remaining placeholders in reach

- CFunction: `UnkReflFunctionVtbl vtbl` (the census's first placeholder through CFunction: 2,943 functions); the
  owner-kept `UnkStrId name`; `field_0x40` (written by the generator, so a rename needs a generator change);
  `field_0xb0/0xb1`.
- CVariable: `field_0xa8/0xa9` (239 functions).
- TypeConverter: none in the type; the `void()` converter declarations and the `UnkConversion` alias in the users.
- `reflection_FunctionAttrs_ovb0102.cpp` and `CClass/fn_7100096c80.cpp` still keep their own views of CFunction.

### Census (`refl_families.py --census`)

| Sub-family | Before | After |
|---|---|---|
| reflection-declared | 1,528 | 1,528 |
| reflection-open | 8,725 | 8,725 |
| reflection-functions | 79 | 79 |
| reflection-undeclared | 11,888 | 11,888 |
| reflection-other | 3,870 | 3,870 |

The first placeholder through CType (`UnkConverter`, 5,128 functions before) is gone. Those functions are still
open: CType now reaches CFunction's `UnkReflFunctionVtbl` (2,943) and its kept `UnkStrId name`, so CFunction holds
the reflection-open count.

### Check

Before: `97313 functions in src/: O 96391, m 579, M 342, W 1`, 0 relocation mismatches, unchecked hand-written
12256 / generated 27372 (ceiling the same).
After (this branch alone): the same line, the same relocation counts. After merging origin/main (six minors
matched there): `O 96397, m 573, M 342, W 1`, 0 mismatched, unchecked counts unchanged. fn_710009d7a8 (minor, 16.4%) keeps its verdict.

Gates: `check.py --update`, `rename.py --check`, `rename_global.py --check`, `decl_check.py --strict --base
origin/main`, `struct_check.py --base origin/main`, `fakematch.py --unset --strict`, `gen_commands.py --check`,
and the unit tests of `refl_attrs` and `gen_reflection` (100) all pass. `refresh.py --check` reports only the
merging session's docs as behind (journal, handoff, status card, unit table).

**Name the chained hash set, its block pool and the pool's free list (#950, 2026-12-05).**

A layout batch for the engine's pooled hash set and its block allocator, which every `CStrId` user reaches
through the string pool (`StringPoolSet`). No code changes: every edit is a name, and `check.py` counts are
the same before and after.

### The layout, in words

- **`base::global::ChainedHashSet<Node>`** (was `UnkBucketSet`, 0x50; `include/base/global/ChainedHashSet.h`):
  an intrusive chained hash set. A bucket array of node chains (a key's bucket is the key modulo the
  array's capacity), the first non-empty bucket and its first node (where a walk starts), the node
  allocator and its flags, the node count, and a version every insertion and removal bumps. Members were
  already named; unchanged.
- **`base::global::PooledChainedHashSet<Node>`** (was `UnkPooledBucketSet`, 0x90): the set followed by the
  `BlockPool` its nodes come from; once set up, the node allocator points at the pool. One layout for
  every instantiation (string pool, file cache set, resource registry, UnkTU83/88/2729, CBTObserverComponent
  and others); the template only changes the node type.
- **`base::BlockPool`** (was `UnkBlockPool`, 0x40; `include/base/BlockPool.h`): an allocator of fixed-size
  blocks from one buffer taken from `parent`. `field_0x38` is now **`used_blocks`** (the allocate slot
  counts a block out on success, the free slot counts it back, slots 15 and 17 return it, slot 16 clears
  it, slot 20 returns `elem * used_blocks`). `field_0x3c` is now **`ignore_frees`** (when set, the free slot
  only uncounts a block and leaves the free list alone; every owner sets it before freeing its nodes one by
  one on destruction, since the whole buffer goes right after).
- **`BlockFreeList`** (was `UnkBlockFreeList`, 0x28; `include/base/BlockFreeList.h`): `field_0x10` is now
  **`first_free`**, the index of the first free block (equal to `count` when none is free); each free
  block's first word holds the index of the next free one.

### Names and their evidence

All names are **inferred** from use (marked so in the comments at the declarations and in
`data/names.csv` / `data/global_names.csv`):

| Old | New | Evidence class |
|---|---|---|
| `UnkBucketSet`, `UnkPooledBucketSet` | `ChainedHashSet`, `PooledChainedHashSet` | inferred (insert, find, erase, walk) |
| `UnkBlockPool` (`field_0x38`, `field_0x3c`) | `BlockPool` (`used_blocks`, `ignore_frees`) | inferred (the pool's vtable slots) |
| `UnkBlockFreeList` (`field_0x10`) | `BlockFreeList` (`first_free`) | inferred (init, pop, push) |
| `fn_710008377c`, `fn_71000837f4`, `fn_710008378c` | `BlockFreeList_Construct`, `_Reset`, `_Init` | inferred |
| `fn_7100083804`, `fn_7100083834`, `fn_7100083854` | `BlockFreeList_Pop`, `_Push`, `_IndexOf` | inferred |
| `fn_71000800dc` | `StringPoolSet_Destroy` | inferred (the set's destructor; defined only in `src/lifted`, which keeps the address) |
| `g_unk_7101a1a4c8` | `g_block_pool_vtable` | inferred (precedent: `g_inline_string_*_allocator_vtable`) |

No engine name was found. Reflection names `base::global::CRntPooledDictionary<K, V>`, but its one
collection description (CBreakableTileManager's tile-group map) gives it 0x88 bytes, its count at +0xc and
an ordered list walked from +0x40, where this set is 0x90 bytes with its count at +0x44: not this type. The
pool's vtable has no RTTI and no string names it.

Headers moved with `git mv`: `UnkBucketSet.h` -> `ChainedHashSet.h`, `UnkBlockPool.h` -> `BlockPool.h`,
`UnkBlockFreeList.h` -> `BlockFreeList.h`; all includes and the ~90 users in `src/`, `include/` and
`drafts/` follow. `CActionSet`'s constructor unit kept a private copy of the pool's layout
(`UnkActionBlockPool_b0104`); it now uses `base::BlockPool` (the three functions still match).

### Still placeholders, and why

- The generated clones (`src/clones/`) still name the vtable `g_unk_7101a1a4c8` in their traits: generated
  code, so it follows when `gen_clones.py` next runs with the global map (not run here: another worker owns
  the generators tonight). `src/lifted/` keeps address names by design.
- Other copies of the same layouts in other units are left to their own batches: `UnkVoicePool_b56`
  (opaque, `game/operator_new.h`), `UnkMemoryBlock_7100075730` (the pool's owns slot, in CRumbleManager's
  unit), `base::UnkChainMap` (UnkCloneHelpers.h, the set's fields under other names), and several
  `BlockFreeList` members of owner structs that spell the pool out field by field.
- The pool's own vtable slot functions (`fn_7100075684` allocate, `fn_71000756d4` free, `fn_7100075730`
  owns, ...) are lifted or in another unit and keep their address names.
- `UnkStrId` stays a placeholder (owner's decision).

### Measurements

- `check.py --version 2.1.0 --update`, before (branch base): `97313 functions in src/: O 96391, m 579,
  M 342, W 1`, 0 mismatched relocations, hand-written unchecked 12256 (ceiling 12256). After (with main
  merged, which brings #947's six matched minors): `97313 functions in src/: O 96397, m 573, M 342, W 1`,
  0 mismatched, hand-written unchecked 12256. No REGRESSION, DUPLICATE or RELOC line; status rows
  unchanged by this branch.
- `refl_families.py --census`: `reflection-declared` 1,528 -> 1,975 functions (16,244 -> 21,012 bytes);
  `reflection-open` 8,725 -> 8,278. The first-placeholder line `StringPoolSet: UnkPooledBucketSet`
  (450 functions) is gone; nothing in reach of a `CStrId` user is now listed among the first placeholders.
- Gates: `rename.py --check`, `rename_global.py --check`, `decl_check.py --strict --base origin/main`,
  `struct_check.py --base origin/main`, `fakematch.py --unset --strict` (0 files not compiled),
  `gen_commands.py --check`: all pass.

**Recipe sweep: two matches from the index-first bucket and loop-increment recipes (#949, 2026-12-05).**

A sweep of the recipes from #946 and #947 over the unmatched functions: the `NON_MATCHING(minor)` functions not already recorded by the earlier near-miss tables, drafts with similarity 95 or more or 12 or fewer differing instructions, and functional or major functions whose text shows recipe 1 or 2. About 50 hits were read; 28 were tried with an edit. Two functions now match and land; a third matches but is held.

### Per recipe

| Recipe | Hits | Tried | Matched |
|---|---|---|---|
| 1. Index-first bucket address | 22 | 18 | 2 (fn_7100feeb84 lands; fn_7100f8e1ac held) |
| 2. Byte storage by element offset | 1 | 1 | 0 |
| 3. `u8` to `bool`, real virtual call | 0 | 0 | 0 |
| 4. Assign one built vector | 1 | 1 | 0 |
| 5. Post-increment in the subscript | 2 | 2 | 1, inverted (fn_7100d4a418) |
| 6. `char*` arithmetic | 1 | 1 | 0 |
| 7. Read once, branch/sum order | 4 | 4 | part of fn_7100feeb84 |

### Matched

- **0x7100d4a418** (`NON_MATCHING(minor)`, was 19 differing instructions): the inner loop that drops each item's reference was written `while (j < n) DropRef(items[j++]);`, which puts the index increment before the call. The original increments after the call, so a plain counted `for` loop matches. This is recipe 5 inverted. The function loses its `NON_MATCHING` comment, and its `tested` row in `data/equivalence.csv` is pruned.
- **0x7100feeb84** (draft, 83 differing instructions): both the slot lookup and the insert write the bucket index first (`hash % capacity + data`). That brought it to 72. The rest was the record's address: it is now taken (`&Insert(...)->value`) inside the scope of the temporary empty value, before that value's destructor runs, instead of keeping the node and taking the member after the scope. The draft's local forward declarations are replaced by `include/game/UnkIdMap_b0213.h`, which gains the declaration of `fn_7100feee0c` with its definition's signature (its definition in `UnkTU2640_Paths_ovb0213.cpp` still matches 18 of 18). Promoted with `drafts.py promote --write`.

### Held

- **0x7100f8e1ac** (draft, 8 differing instructions): the index-first bucket address makes its bytes match. But check reports 12 unresolved relocations above a ceiling of 0. They are the GOT references to the guard variables and holders of the inline statics in `EnsureStringPool()` and `EnsureFilePathPool()`. The ceiling was not raised, so the function stays in `drafts/`, with this note in `drafts/INDEX.csv` (difference `match`, 0 differing instructions).

### Tried and not matched

- **Recipe 1 did not apply where the count load was already in place.** In most hits the bucket arithmetic already matched, and the difference lay elsewhere:
  - fn_71000d6c94: registers.
  - fn_7100f02740: control flow, 251 to 239.
  - fn_710119cb44: 45, unchanged.
  - fn_7101005fcc: the move constructor's store order, 3.
  - fn_7100088360: 4, unchanged.
  - fn_7100f86fec: 5; its barrier is needed, without it the count is 82.
  - fn_7100f00af4: 79, unchanged.
  - fn_7100e1cbdc (functional): a count-down loop, 2.
  - Drafts: fn_7100e13abc (3), fn_7100f8e688 (58), fn_71010fee24 (97 to 92), fn_7100eea7b0, fn_7100882cdc, fn_71011a7fcc, fn_710100375c, fn_7100f89818, fn_7100e0c0d4 and fn_7100103210, none of which changed meaningfully.
- **Recipe 2:** fn_71002b2f68 stays at 10; its source and destination pointer registers are swapped.
- **Recipe 4:** fn_71001b7eb4 stays at 42 with the up and right axes assigned as built vectors.
- **Recipe 6:** fn_7100430830 went from 12 to 42 with `char*` arithmetic; the integer form is the original's.
- **Recipe 7:**
  - fn_71001c113c: 2 to 6, worse.
  - fn_7100076acc: 14 to 60, worse.
  - fn_71011b9a1c: 1, unchanged; the CStrId destructor's compare operand order.
  - fn_7100004ef0 (functional): 21 with the increment moved out of the subscript.
- **Skipped after reading:**
  - The bucket is reached through a helper call: fn_7100e91018, fn_710119a610.
  - The code is already index-first: the CSoundSystemATK functions, the UnkTU99 drafts.
  - Very far off: fn_71001c9718 (1214 differing), and drafts under 15% similarity.

### New recipes

- **The inverse of recipe 5.** A loop whose call takes `items[j]` and whose increment the original schedules after the call is a plain `for (j = 0; j < n; j++)` loop, not `items[j++]`.
- **Take a member's address inside the scope.** When an insert's result is used after a temporary dies, take the member's address (`&Insert(...)->value`) inside the temporary's scope, not the node pointer to dereference later.

### Check

`check.py --version 2.1.0 --update`, run after merging main: exit 0, with no REGRESSION, DUPLICATE or hand-written RELOC line. The summary line:

`97314 functions in src/: O 96399, m 572, M 342, W 1`

The one `W`, fn_71008d30e4, comes from main and is not touched here.

Other gates:
- `decl_check.py --strict --base origin/main`: PASS.
- `struct_check.py --base origin/main`: PASS.
- `fakematch.py --unset --strict`: exit 0, 0 files not compiled.
- `rename.py --check`: 0 problems.

**Give the string pool its layout: StringPool with typed members (#948, 2026-12-05).**

The string pool behind `CStrId` gets one layout under one name. `StringPoolStorage` used to hold `u8 bytes[0xe8]`, described only by placeholder views in `include/base/global/UnkStringPoolBody.h`. It now holds aligned storage of a `StringPool` and reaches it through `Pool()`. Storage rather than a member is deliberate: the original's constructor builds the pool member by member, borrowing the empty entry's string, and its destructor tears the set down with one out-of-line call. Members with their own constructors and destructors would emit code the original does not have. A comment on the field says this.

### Layout (`include/base/global/StringPool.h`, 0xe8 bytes; offsets static_asserted)

- `StringPool`
  - `published_in` (+0): the global the pool publishes itself in, last thing in the constructor, and clears in the destructor.
  - `unused_flag` (+8): a byte set to false and never read.
  - `empty` (+0x10): the empty string's `StringPoolEntry`.
  - `set` (+0x58): a `StringPoolSet`.
- `StringPoolSet` is `UnkPooledBucketSet<StringPoolNode>`: the chained hash set and its node block pool.
- `StringPoolNode` (0x58 bytes): `key` (the CRC-64), `entry` (a `StringPoolEntry`) and `next`.
- `StringPoolEntry` moves from `CStrId.h` to this header, unchanged.
  - The duplicate view `UnkStringEntry` is folded into it, with `buffer` becoming `string` and `tail.field_0x44` becoming `reads`.
  - Every user in `src/` and `drafts/` now names `StringPoolEntry` and its members directly.
  - Two `CPowerBombBlockLifeComponent`/`CBigFistAttack` files are touched in comments only. That file keeps a local alias of the same name for its own type.

### Names and evidence

No string, RTTI or reflection names this pool. Every name is **inferred** from the code, and the header comment says so: `StringPool`, `StringPoolNode`, `StringPoolSet`, `published_in`, `unused_flag`, `empty`, `set`, `key`, `entry`, `next`. `StringPoolEntry` and its members were already inferred names.

One function is renamed through `tools/rename.py`, also **inferred**: `0x7100080578` `fn_7100080578` → `StringPoolSet_Reserve`. It frees the set's node memory, gives the node pool room for the given node count, makes the pool the node allocator and sizes the bucket array.

### Headers

- `include/base/global/StringPoolInternals.h` (new) holds the helpers the pool's own functions use: the bucket reference and iterator, the string-buffer helpers and the string heap.
  - They were in `StringPool.h` before.
  - `CStrId.h` no longer reaches them.
  - Their users include the new header.
- `include/base/UnkBlockPool.h` (new): `base::UnkBlockPool` moves out of `UnkCloneHelpers.h`, unchanged.
  - This breaks the include cycle `UnkBucketSet.h` → `UnkCloneHelpers.h` → `CStrId.h`.
- `include/base/global/UnkStringPoolBody.h` is deleted.

### Matches

Three functions in the pool's unit went from minor to matching once they could use the typed layout. Their `data/equivalence.csv` rows were pruned with `equiv_test.py --prune --write`.

- `fn_710007fe68`, the pool constructor. The empty entry's node is now built with `StringPoolEntry`'s implicit copy constructor from `pool->empty`, which reproduces the original's two memberwise copies around the string copy.
- `StringPool_Release`.
- `StringPoolSet_Reserve`. Its bucket copy is now a pointer-stepping loop that reloads the count after each copy, as the original does.
  - Its one empty barrier stays. Removing it loses the match, because the original forms the node pool's address again after the allocation.
  - A comment above the barrier says this.

No union, offset cast or inlining attribute was added to hold bytes.

### Still placeholders, and why

- `UnkPooledBucketSet`/`UnkBucketSet` (`include/base/global/UnkBucketSet.h`), `base::UnkBlockPool` (`field_0x38`, `field_0x3c`) and `UnkBlockFreeList`.
  - This is the shared hash-set template used by the file cache, the resource registry and others.
  - Reflection's `CRntPooledDictionary` may be this form, but nothing ties the name to the layout yet.
  - `field_0x3c` is set true before teardown, and its role is not established.
- `fn_71000800dc`, the set's teardown. Its only definition is generated (`src/lifted/`), so it is not renamed here.
- `g_unk_7101a1a4c8` (the block pool's vtable) and the free-list helpers `fn_710008377c`, `fn_71000837f4` and `fn_710008378c`.
- The offset-cast helpers in `StringPoolInternals.h`, which `CStrId.h` does not reach.
- `UnkStrId`, unchanged, per the owner's decision.

### Census (`tools/refl_families.py --census`)

| Sub-family | Before | After |
|---|---|---|
| reflection-declared | 1,978 (21,044 bytes) | 1,528 (16,244 bytes) |
| reflection-open | 8,275 (1,183,504 bytes) | 8,725 (1,188,304 bytes) |

The typed pool brings a placeholder into reach of `CStrId` users. The census counted the old `u8` blob as clean, but it now walks `CStrId` → `StringPoolStorage` → `StringPool` → `StringPoolSet` and stops at `UnkPooledBucketSet`. That placeholder is the first one for 450 functions (4,800 bytes), which move from declared to open. Naming the shared bucket-set template, block pool and free list would bring them back. That is a separate piece of work with more users than the string pool.

### Check

- Before: `97313 functions in src/: O 96380, m 590, M 342, W 1` (committed statuses).
- After: `97313 functions in src/: O 96383, m 587, M 342, W 1`.
- No REGRESSION and no DUPLICATE.
- Unchecked relocations are unchanged: hand-written 12256 and generated 27372, at the ceiling.
- `rename.py --check`, `rename_global.py --check`, `decl_check.py --strict --base origin/main`, `struct_check.py --base origin/main`, `fakematch.py --unset --strict` and `gen_commands.py --check` all pass.

**Match six minors: bucket addresses index first, a stack top in its byte storage (#947, 2026-12-05).**

The next pass over `NON_MATCHING(minor)` functions after #946: the minors that differed by 5 to 9 instructions and that none of the earlier tables (#934, #935, #938, #939, #946) had tried or skipped. All 55 of them were triaged; six functions now match (status m to O), one of them a function #946 had skipped, to which the new finding below clearly applied. Their rows in `data/equivalence.csv` are pruned. No header changes, no new barrier, `volatile`, offset cast, union, inlining attribute or `goto`.

### Matches

| Address | File | What did it |
|---|---|---|
| 0x71011bd7b8 | src/game/UnkTU2744/fn_71011bd7b8.cpp | The bucket address is written index first, `hash % capacity + buckets`, instead of `&buckets[hash % capacity]`: the original loads the bucket count, divides, and only then loads the bucket array. |
| 0x7100a6faf0 | src/game/CAccessPointComponent/fn_7100a6faf0.cpp | The same, in the map's `Find`. |
| 0x7100f8e8f8 | src/game/UnkTU2604/fn_7100f8e8f8.cpp | The same, in the map's `Insert`. |
| 0x710109dd6c | src/game/UnkTU2669/fn_710109dd6c.cpp | The same, in the file's `Bucket` helper. |
| 0x7100b8c61c | src/game/CActionSet.cpp | The same, in `FindNode` (#946 skipped it as scheduling inside the file's hash helper). |
| 0x71000f07fc | src/game/UnkTU94/fn_71000f07fc.cpp | The context stack's `Top()` indexes its byte storage by the element offset (`&storage[(count - 1) * sizeof(Entry)]`) instead of casting the storage to an entry array and indexing that; the unused `entries()` helper is gone. |

### Tried and not matched (15 in the band, and one retried)

- Load scheduling in a hash lookup inside a loop, the index-first form having no effect: fn_7100100e74, fn_71001010e8 (a by-reference key made it worse). fn_7100087ddc (tried in #935) also stays at 3: its difference is the GOT load.
- fn_7100015b6c: naming `values[0]` in the empty case fixes the returned select (5 to 3); the first word of the copied record is still loaded before the destination address.
- fn_710023b424: the copy slot's function-pointer reload and the slot address; a copy constructor gives the same code.
- fn_71007b583c: an FP store against a divide, and register choice; computing the ratio from the clamped local changes nothing.
- fn_7100e906bc (a GOT load before field loads) and fn_7100ee4f84 (a mask and the order of two csels for call arguments): the natural forms made them worse.
- fn_710012ed30: the order of `v - eps` and `v + eps`; four source forms, no change or worse.
- fn_71003e8e28: which register carries the return value on a tail path; two return forms, no change.
- fn_710043a4ac: six zeroing stores come out in reverse order; value-initialised members and a vector constructor give the same code (fn_710060c720 is its twin, skipped).
- fn_7100700594: FP register choice of the two phis in a dot product; sum and product orders change registers only.
- fn_71009518d8: the y component of a vector result is computed before x; a negated-direction form made it worse.
- fn_7100b2eaac: argument scheduling of a virtual call; the file's `SendEvent` made it worse.
- fn_71003f2710: the load order of an indexed entry; index first made it worse; one permute run, 9 to 8.
- fn_7100b94bec: GOT load scheduling and a select's operands; the select written the other way changes nothing.

All touched files of these were restored, so their `proved` or `tested` rows stay current.

### Skipped by triage (35)

- Loop-latch or induction updates: 10.
- Register choice only (constants, callee-saved registers, struct copies, FP): 10.
- Scheduling of independent loads, address computations or argument set-up: 8.
- Argument copies into callee-saved registers: 3.
- Order of independent stores or constant materialisation: 3 (one the twin of fn_710043a4ac).
- Operand order of a 2D array row's address: 1.

In all, 55 triaged in the 5-to-9 band: 5 matched, 15 tried, 35 skipped; outside it, fn_7100b8c61c matched and fn_7100087ddc was retried under the new finding. The stop rule (50 triaged) was reached at the end of the band, so the 34 untried minors of the 10-to-14 band are left for the next pass.

### Reusable findings

- **Bucket address index first.** A chained map's bucket written `hash % capacity + data` (the integer first, as the file `UnkTU99_SoundIds_ovb0185.cpp` already did) loads the count, divides and then loads the array, as the original does; `&data[hash % capacity]` loads the array first (C++17 sequences the array before the index). It matched every such lookup that had a null test of the bucket or ran once; the two inside a loop over keys (fn_7100100e74, fn_71001010e8) did not move.
- **Index a byte storage by the element offset.** An array of entries stored as bytes (to sit at an unaligned offset) is read as `reinterpret_cast<Entry*>(&storage[i * sizeof(Entry)])`, not through a cast of the whole storage; the original multiplies before adding the base.

### Checks

`check.py --version 2.1.0 --update` after `equiv_test.py --prune --write`: 97313 functions in src/, O 96394, m 576, M 342, W 1; 0 mismatched relocations; unchecked relocations at the ceiling (hand-written 12256, generated 27372); no REGRESSION, DUPLICATE or RELOC line. Its one warning, 8 minors with no equivalence row, concerns functions this branch did not touch.

These pass on this branch: decl_check `--strict --base origin/main`, struct_check `--base origin/main`, fakematch `--unset --strict`, rename `--check`.

**Match eight near-miss minors (5 to 9 differing instructions) (#946, 2026-12-05).**

A near-miss pass over `NON_MATCHING(minor)` functions: first the three left in `src/game/UnkEnvironmentFade.cpp` after #939, then the minors that differed by 5 to 9 instructions (the band above the one #934, #935, #938 and #939 covered). Eight functions now match (status m to O); their rows in `data/equivalence.csv` are pruned. No header changes, no new barrier, `volatile`, offset cast, union or `goto`.

### Matches

| Address | File | What did it |
|---|---|---|
| 0x7100f98370 | src/game/UnkEnvironmentFade.cpp | The channel is started by hand with the done flag cleared before the duration is set, as #939 did for fn_7100f97f64, instead of through `Start`. |
| 0x7100f98410 | src/game/UnkEnvironmentFade.cpp | The same: done flag first, then the duration and the progress. |
| 0x71009f194c | src/game/CSceneComponent/CSceneComponent_b35.cpp | The owner's flag at +0x1b3 is a `bool` and slot 45 takes a `bool`: with `u8` the compiler loaded the slot before the argument. The slot is now called as a real virtual (`vf_45`) instead of through a cast table entry. The old note said an empty barrier was needed; it is not. |
| 0x710074566c | src/game_lo/fn_71007455dc.cpp | The offset is assigned as one vector built from the three differences (`UnkVec3Result(pos[0] - p.x, ...)`) instead of three member stores from six float locals; that fixes the order the parent's position and `pos` are loaded in. |
| 0x7100f06034 | src/game/CPickable/fn_7100f06034.cpp | The part is read into a named local before the three output stores, and z is computed with them, after x and y. (The permuter found the second half; the text was then rewritten as a developer would write it.) |
| 0x7101238c14 | src/game/UnkTU2772/UnkTU2772_voice_ovb0149.cpp | The ring's write index is post-incremented in the subscript (`&n->entries[n->write++]`) instead of being copied to two locals. |
| 0x710104dc8c | src/game/CFXPool/CDefinition/fn_710104dc8c.cpp | The used mask is read once into a local, and the free-slot branch comes first (`used != 0xffffffff`); the loop tests the local. Same behaviour: the loop stops at the first store to the mask. (Permuter clue, rewritten.) |
| 0x7100160260 | src/game/UnkTU182/fn_7100160260.cpp | Three small changes: the file's offset helper adds to a `char*` instead of to an integer (base first), the texture size is summed in the order its fields are read, and the level count is clamped after the data pointer is computed (it then gets the original's register). |

### Tried and not matched (12)

- fn_7100f990e0 (UnkEnvironmentFade, 5): the done-first order makes no difference here; what differs is which argument is saved first into a callee-saved register and one address computed early. Permuter 5 to 5. Left as it was.
- Scheduling around a call or a constant, no source form found: fn_71007bb208 (a constant against an address), fn_7101080d50 (GOT load against an FP constant), fn_7101137bf8 (argument set-up), fn_71012133d8 (a clamp's constant), fn_7100e10aac (two colour locals: declaring them in the other order fixes the schedule but swaps their stack slots; permuter 7 to 4).
- fn_7100835c1c: the optimizer puts the cheap `kind != 2` test before the flag load; an early return does not change it.
- fn_71001604e0: the switch's case blocks are laid out in another order; reordering the cases in the source does not move them.
- fn_71003a4774: register order of a select between two string addresses; the condition and the select written the other way round change nothing.
- fn_710016d59c: the vtable-before-value store order comes out of the permuter's text, but the argument copies into callee-saved registers and one independent store stay (permuter 9 to 4).
- fn_71004e2000: FP load order around a vector returned in memory; the vector-local recipe that matched fn_710074566c has no effect here.
- fn_71012004ac: FP multiply order (permuter 8 to 4 with a named local for the count; no readable form closer).

All touched files of these were restored, so their `proved` or `tested` rows stay current.

### Skipped by triage (27)

- Loop-latch or induction updates: 9.
- Order of independent stores: 6.
- Commutative operand order or register choice only: 6.
- Code inside an inline helper (UnkParallelFindSlotByValue, a file's `SetFov`, a file's `SetLevel`): 3.
- Scheduling of independent loads or argument set-up: 2.
- Twin of a function tried and not matched (fn_710081cc58, as fn_71007bb208): 1.

In all, 47 functions triaged: 8 matched, 12 tried, 27 skipped. The stop rule (ten skips in a row) was not reached.

### Reusable findings

- **A `bool` read as `u8` can reorder a call.** When a byte argument is loaded after the callee pointer, check whether the field and the parameter are `bool`; the load moved to the original's place once both were.
- **Assign a built vector.** Three member stores from float locals let the compiler interleave the loads; assigning one value built from the three expressions gives the original's load order (fn_710074566c). It did not help fn_71004e2000, where the vector comes back in memory.
- **Post-increment in the subscript.** `&array[count++]` reads, increments and addresses in the original's order where two locals did not.
- **Integer versus pointer offset helpers.** `reinterpret_cast<u64>(base) + offset` puts the offset first in the add; `static_cast<char*>(base) + offset` puts the base first.
- The permuter's closer texts (`*.closer.cpp`, new since 2026-12-05) were the clue for three of the eight; each was rewritten by hand before keeping it.

### Checks

`check.py --update` (after `equiv_test.py --prune --write` and a merge of main) exits 0 with no REGRESSION, DUPLICATE, RELOC, UNCHECKED, REFS or EQUIV line; it still prints main's 8 EQUIV-UNJUDGED warnings. Summary: "97313 functions in src/: O 96388, m 582, M 342, W 1".

These pass on this branch: decl_check `--strict --base origin/main`, struct_check `--base origin/main`, fakematch `--unset --strict`, rename `--check`.

**Type the reflection descriptors' dictionaries as CRntSmallDictionary; record the 2026-12-05 read (#945, 2026-12-05).**

### The read of 2026-12-05 and its row

An independent read of `reflection-declared` (seed 2026120501, 20 of 4,368 functions) failed: 5 of 20 passed. All 15
failures were on one shared type, `base::reflection::UntypedSmallDictionary` (`void* data`, `void* keys`), a member of
`CType` (`m_conversions`) and of `CClass` (`m_fields`, `m_functions`). The read's row is appended to
`data/family_reads.csv` as the reader proposed it (verdict fail, generator commit 799d8eac10a0).

### A: the three descriptor dictionaries are `base::global::CRntSmallDictionary`

`UntypedSmallDictionary` is gone. The three are the same engine class, `base::global::CRntSmallDictionary<K, V>`
(the name reflection gives it; the attribute containers already use it as `CRntSmallDictionary<CStrId, CTypedValue>`),
with different parameters:

- `CClass::m_fields`: `CRntSmallDictionary<u64, CVariable>`. Keys are the field name's hash (the lookup by name compares
  the `CName` hash), values the 0xb0-byte field descriptors (CVariable's own reflected description gives size 0xb0;
  the class walks in unit 72 and CBaseObject step by 0xb0).
- `CClass::m_functions`: `CRntSmallDictionary<CStrId, CFunction>`. Keys are the names (AddReflectedFunction compares
  and retains them as string ids), values the 0xb8-byte `CFunction`s (its existing static_assert).
- `CType::m_conversions`: `CRntSmallDictionary<u64, UnkConverter*>`. CType_AddConversion stores each converter the
  static initialisers register under the target's key (data/names.csv), and the conversion lookups compare the target
  type's name hash and call the converter's function.

Evidence that the layout and inline code are the same: both had the same seven members in the same order; the
constructors differed only in passing the growth step 10 as an argument, which `CRntSmallDictionary` sets by its
default member initializer. The full check after the change (below) shows no status change; the cache reports only
two objects whose bytes changed (the two hand-written sources whose symbol or iteration type changed), both still
matching.

Supporting changes:
- `CRntSmallDictionary` gains `size()` (the count widened to 64 bits, which the generated property registrations use
  as `m_functions.size() - 1`).
- `CVariable` gains its last two bytes, `field_0xa8` and `field_0xa9` (bools the field constructor clears with one
  16-bit store; CDaivoAIComponent's field registration sets the second), so `sizeof(CVariable)` is the 0xb0 its
  description gives, with a static_assert. CDaivoAIComponent's local subclass for that flag is dropped.
- `refl_FindField` reads the typed dictionary (moved after `CVariable`'s definition; it keeps its 64-bit index, which
  `CRntSmallDictionary::Find`'s 32-bit one does not reproduce: tried, one function lost its match, reverted).
- Hand-written users (`CType.cpp`, `CType_Helpers_ovb0053.cpp`, `fn_710009d50c.cpp`, `CClass_Resolve.cpp`,
  `CClass_Finalize_A1_b71.cpp`, `fn_7100096c80.cpp`, `UnkFunctionRefs_Resolve_b52.cpp`, `fn_7100097550.cpp`,
  `CBaseObject_Ctor.cpp`, `fn_7100023854.cpp`, `UnkTU85_Field_ovb0221.cpp`, `fn_71000f07fc.cpp`) read `values`/`keys`
  through the typed members; local placeholder element views in unit 72 are replaced by `CVariable`/`CFunction`.
  Seven drafts are updated to keep building.

No generator changed; no generated file changed.

### What still stands for something else

- `UnkConverter` (`include/base/reflection/UnkReflConverter.h`): the conversion's type name is a placeholder (its
  members `from`, `to`, `convert`, `next` are named; `convert` is `void (*)()`, so `CType.cpp` casts it once at the
  call). Renaming it touches 67 files; not done here.
- `CVariable` (`include/base/reflection/ReflectedAttributes.h`): `unk_0x0[0x38]` (the name, offset, type and the two
  typed getter/setter index words, laid out under placeholders in unit 85), `attrs_0x70`, `field_0xa8`, `field_0xa9`.
- `CFunction` (same header): `UnkReflFunctionVtbl` (`unk_0x0`, `vf_0x48`, `vf_0x58`), `field_0x40`, `unk_0x50`,
  `unk_0xb4`, and `UnkStrId name` (a placeholder kept by the owner's decision).
- Hand-written users still view the element types through local placeholder structs in places (`UnkReflClassEntry`,
  `UnkClassEntry`, `UnkReflFunctionData`, `UnkConversionLookup`), with a `reinterpret_cast` at the call.

### B: `StringPoolStorage::bytes` is not changed

The pool body it stands for is laid out only under placeholders (`UnkStringPoolBody`, `UnkStringPoolState`,
`UnkStringEntry` duplicating `StringPoolEntry`, `UnkPoolNode`, `UnkBucketSet`, `UnkPoolNodes` with `field_0x38`,
`field_0x3c`, `UnkBlockFreeList`, `fn_7100080578`, `fn_71000800dc`), and `UnkStringPoolBody.h` includes `CStrId.h`.
Typing the storage as the pool body would put all of those in reach of every `CStrId`. That is a class-sized job of
its own (name the set, its node pool and the block free list from the matched pool functions), left for a follow-up.

### C

The stale "Members keep offset-based names" note in `CStrId.h` is removed. `StrIdInline.h` not being included by any
header is intended: its own comment says only the code that calls one of its always-inline constructors includes it
(the steering is opt-in per source and counted by `fakematch.py`); left as it is.

### Census (`tools/refl_families.py --census`)

| | before | after |
|---|---|---|
| reflection-declared | 4,368 | 1,978 |
| reflection-open | 5,885 | 8,275 |

The family shrinks because the rule follows a member's statement: the typed dictionaries now name their element
types, and those carry placeholders. 5,128 functions have `CType: UnkConverter` as their first placeholder (everything
that reaches `CType`, which reaches `CClass` through `ClassSetupFn`). A probe with the converter given a clean name
(not committed) brings back only 85 (2,063): the next placeholder for 2,943 functions is `CFunction`'s
`UnkReflFunctionVtbl`, and behind it `CFunction::name`'s `UnkStrId`, which stays by the owner's decision. So the
functions a strict reader failed on `void*` are now open by the rule, for the right reason: their element types are
still placeholders. Getting them back means a clean `CFunction` (and `CVariable`, `UnkConverter`).

### Check

Before: `97313 functions in src/: O 96380, m 590, M 342, W 1`; relocations 0 mismatched; unchecked hand-written
12256, generated 27372. After (merged with main): the same line, `97313 functions in src/: O 96380, m 590, M 342, W 1`, 0 mismatched
relocations, unchecked hand-written 12256 and generated 27372; no `REGRESSION`, `DUPLICATE` or new `RELOC`; no status
row changed.

Gates: `rename.py --check`, `rename_global.py --check`, `decl_check.py --strict --base origin/main`,
`struct_check.py --base origin/main`, `gen_commands.py --check` and `fakematch.py --unset --strict` (5 reads, all marked as the original's) pass. No tool or generator touched.

**Name the default allocator's free functions and CRntString's globals (library headers of reflection-declared) (#943, 2026-12-05).**

The sampled read of `reflection-declared` on 2026-11-30 failed 9 of 20 functions through two library headers,
`include/base/global/CStrId.h` and `include/base/global/CRntVector.h`. A survey on this branch (cut from
`main` at bb3deb0e3) found every item that reader named already gone, through #755, #756, #758, #759, #761
and #768:

- CStrId.h: `g_string_pool` has no `asm` label (data/global_names.csv); `CStrId::Empty` returns
  `g_empty_str_id`; `StringPoolEntry` is heap_copy / ref_count / string / copy_text / reads; `StringPool` is
  published_in / unused_flag / empty.
- CRntVector.h: `field_0x14` is `grow_on_access`; IAllocator's slots are named (Initialize, Finalize,
  SetAllocationDisabled, IsAllocationDisabled, SetOwnerThread, GetOwnerThread, Allocate, Free, GetAllocationSize).
- Also from that reader's notes: CType's `m_attributes` / `m_nextRegistered` are typed (`Attributes*`,
  `CType*`), and `UnkReflNames.h` is no longer used anywhere.

This PR names what was still left in these headers and in `CRntString.h`, which they reach through
`StringPoolEntry::string`. Every name is **inferred**: the game has no RTTI, and no string, reflection entry
or mercury-engine-data-structures entry names these functions or globals. The renames changed no code.

Functions, through `tools/rename.py` (data/names.csv):
- `InitDefaultAllocator` (0x7100083870), inferred. It creates the default allocator once over the memory
  range it is given and starts it under the name "Default". The start-up code passes it the first 0x4e700000
  bytes of the heap. 4 uses.
- `AllocateObject` (0x71000839a0), inferred. It allocates `size` bytes, 8-byte aligned, from the default
  allocator with the given flags. It is the single-object allocation: singletons created on first use are
  built in it. Next to it, 0x7100083a50 frees a block that is not null. 940 uses in 719 hand-written files and
  drafts.
- `AllocateArray` (0x7100083ba0), inferred. It allocates the same way but sits next to operator new[]. Its
  callers store an element count in front of the block and free it with operator delete[]. 38 uses.
- `AllocateFrom` (0x7100083bc0), inferred. It allocates from the allocator it is passed, or from the default
  allocator when that is null. 6 uses, including `port/runtime/src/heap.cpp`.

Globals, through `tools/rename_global.py` (data/global_names.csv):
- `g_rnt_string_empty_text` (0x7101647847), inferred. It is the empty text a CRntString copy points at, and
  it is never freed. 8 uses.
- `g_inline_string_256_allocator_vtable` (0x7101a194b8), inferred. It is the virtual table stored in the
  allocator object that follows a string with 0x100 bytes of inline storage. 94 uses.
- `g_inline_string_64_allocator_vtable` (0x7101a1b678), inferred. It is the same table for 0x40 bytes of
  inline storage. 18 uses.

The comments in the headers now say these names are inferred and describe each function.

### What stays a placeholder, and why
- `CStrId.h`: `UnkStrId`, by the owner's decision. Through `CFunction::name` it blocks 612 reflection-open
  functions.
- `CRntVector.h`: `fn_7100083b60`, `fn_7100083b80`, `fn_7100083c00`, `fn_7100083c30`. These are operator new,
  new[], delete and delete[]: their names come from the symbol, and their status is `L`. They are spelled by
  address on purpose, because on the port the C++ operator names belong to the runtime. `rename.py` does not
  rename `L` rows. CRntVector and the functions in `reflection-declared` do not use them, but a reader who reads
  the whole header will still see them.
- Comments in these headers still mention the class names `base::UnkDefaultAllocator` and
  `base::UnkSubAllocator` and the header `UnkStringPoolBody.h`. Renaming classes is not part of this PR.
- Generated sources keep the old spellings, as `rename.py` does for every rename: `src/clones`, `src/lifted`,
  and the CTunable blocks that `tools/refl_attrs.py` emits into `src/reflection`. None of those functions is in
  `reflection-declared`.
- Placeholders the 11-30 reader noted but did not count are left as they are:
  - In `CClass.h`, `ReflectedObjectDestructorFirst::vf_0x10`: no evidence for what the slot does.
  - In `CClass.h`, `fn_710009ec00`, which adds a type to its unit's registration list: 483 hand-written and 199
    generated files.
  - In `CClass.h`, `fn_71000978e4`, a gen_clones clone of the keyed find over `CClass::m_functions`.
  - In `CClass.h`, the `DREAD_REFL_TAG` / `fn_##ADDR` macros, which belong to the generators' design.
  - `CEvent::props`, a `u32` that `gen_classes` emits.

### Census (`tools/refl_families.py --census`)
- `reflection-declared`: 4,368 functions (438,900 bytes) before and after. `reflection-open`: 5,885 before
  and after.
- The figures did not move, as expected. The tool follows the names a function uses, and no function in
  `reflection-declared` uses any of the names given here. The first placeholders in reach did not change
  either. Leading them: `CActorComponent::pad_0x10` (1,520), `CBehavior: UnkRefCounted` (1,282),
  `CCharClassComponent: UnkCharClassEntry_ovb0127` (1,076) and `name: UnkStrId` (612).
- By the tool's rule, nothing in `CStrId.h`, `CRntVector.h` or `CRntString.h` blocks a function except
  `UnkStrId`.

### Checks
- `check.py --version 2.1.0 --update`, before and after each group of renames:
  `97312 functions in src/: O 96377, m 592, M 342, W 1`, with 0 mismatched relocations and 39650 unchecked,
  the same as the baseline. No REGRESSION, DUPLICATE or RELOC lines.
- After merging `origin/main` (61fe4a5fa): `97313 functions in src/: O 96380, m 590, M 342, W 1`, with 0
  mismatched relocations and 39628 unchecked. The changes in these figures come from main. No REGRESSION,
  DUPLICATE or RELOC lines. The other gates below were run again: all pass.
- `data/functions/` changed only in the renamed rows.
- `rename.py --check`: 0 problems. `rename_global.py --check`: 0 problems.
- `decl_check.py --strict --base origin/main`: PASS. `struct_check.py --base origin/main`: PASS.
- `fakematch.py --unset --strict`: 0 new; the 5 reads it lists are all marked as the original's own.
- `gen_commands.py --check`: current.
- No tool or test was changed.

**check.py resolves CFilePathStrId's destructor through its verified out-of-line copy (#942, 2026-12-05).**

A second row in `data/special_copies.csv` (the table #940 added), so `check.py` verifies the references to `base::global::CFilePathStrId::~CFilePathStrId`. No code changed: `tools/dread/special_copies.py` and `check.py` are as #940 left them, and the row is data. To give the row a real name, one function is renamed through `tools/rename.py`.

| Symbol | Address | Function | References now verified | Where |
|---|---|---|---|---|
| `base::global::CFilePathStrId::~CFilePathStrId()` (D2, `_ZN4base6global14CFilePathStrIdD2Ev`) | 0x7100000c7c | `CFilePathStrId_Destroy` (renamed from `fn_7100000c7c`) | 35, in 19 matched functions | all hand-written (14 objects); none generated |

### The evidence that 0x7100000c7c is the destructor

- **Our sources.** The matched function at 0x7100000c7c (`src/game/UnkTU0/UnkTU0_AtExit_ovb0151.cpp`, status O, next to `CStrId_Destroy`) has the same text as the inline `~CFilePathStrId()` in `include/base/global/CFilePathStrId.h`, statement for statement. If the file-path pool exists, it decrements and releases a non-empty entry, reloads the pool, then points at the pool's empty entry. The tree's static initialisers already hand it to `__cxa_atexit` for their static file-path ids.
- **The compiler's copy.** Every object that names the destructor defines its own weak D2 copy. In all 14 objects, check.py's own `verified_copies` accepts the copy: it byte-matches 0x7100000c7c, its relocations are all checked, and none is wrong or unchecked. I ran this first on three objects with the scratch probe (`diff_entries` with and without the row), then on the whole tree.
- **Complete and base destructor.** Only D2 is referenced or defined in the objects. `CFilePathStrId` has no virtual bases, and Clang's constructor aliases put D2 in place of D1 for the inline destructor, as with `CStrId`. D1 is not recorded.
- **The original.** Exactly one word of main holds 0x7100000c7c: the GOT slot at 0x7101cba188 (a RELATIVE relocation, next to `CStrId`'s slot at 0x7101cba178). No branch or adrp + add reaches it directly. 176 GOT loads in 125 functions read that slot. For 162 of them, a plain register trace follows the value into `__cxa_atexit`'s first argument. The other 14 are spilled or cross a branch the trace does not follow. Every reference in our matched objects goes through that one slot.
- **Other functions with the same code.** Four other functions of main have the same code (branch and page fields masked): 0x710000cb54, 0x7100af1b94, 0x7100ffad4c and 0x71010503d0. They are at other addresses. A reference whose original slot held one of them would fail as a `got` mismatch, and none did.

### Renamed

- `fn_7100000c7c` becomes `CFilePathStrId_Destroy` (`inferred`), through `tools/rename.py`, which changed 15 uses in 14 files. The name follows `CStrId_Destroy`. The function is `~CFilePathStrId` written as a free function over a `void*`, and it is what the file-path ids' static initialisers register for destruction. `rename.py --check`: 0 problems. `check.py --update` shows no REGRESSION, and `data/functions/` changes only in this row.

### Ceilings

`check.py --version 2.1.0 --update`, without `--raise-reloc-ceiling`:
- Hand-written unchecked: 12,278 before, 12,243 after (-35).
- Generated unchecked: 27,372 before and after.
- 19 rows of `data/reloc_ceiling.csv` fell; none rose, and none was added or removed.
- 0 mismatched relocations. The O count holds at 96,377.

### Not added

All of these are out of `special_copies`' reach: the objects reference the D1 (complete-object) destructor and never define a copy of it. The destructor is declared out of line in a header, not defined inline. Condition 2 of the table (the object defines a copy that byte-matches) cannot hold for any of them, so a row would change nothing. The original's slot for each was read from the matched functions' references in sampled objects:

| Candidate | Unresolved refs | Original slot -> target | Target status | What would unblock it |
|---|---|---|---|---|
| `base::reflection::CClass::~CClass` (D1) | 2,354 | 0x7101cba240 -> 0x7100096604 | O, `fn_7100096604` | Declared `~CClass() override;` in `include/base/reflection/CClass.h`. Not a weak copy. The route is a declaration label (asm_labels) naming 0x7100096604, plus a name for that function, in a header change |
| `base::reflection::CPointerType::~CPointerType` (D1) | 1,160 | 0x7101cba4f8 -> 0x710009c128 | O, `fn_710009c128` (4 bytes) | As above (`include/base/reflection/CPointerType.h`). The target is a 4-byte function, so it needs checking that it really is the destructor |
| `unk_prop::UnkIdTable::~UnkIdTable` (D1) | 153 | 0x7101cbcca0 -> 0x71000407f0 | U, `fn_71000407f0` (listed at 95,944 bytes, a bound to fix first) | The target is not matched. The same slot also serves the next two rows |
| `base::reflection::AttributeKey::~AttributeKey` (D1 and D2) | 89 | 0x7101cba320 -> 0x7100005358 | O, `fn_7100005358` | Declared out of line (`include/base/reflection/ReflectedAttributes.h`). 0x7100005358 is one of the eleven functions with `CStrId_Destroy`'s code. A label plus a name would do it |
| `base::reflection::UnkReflRegistry::~UnkReflRegistry` (D1) | 88 | 0x7101cde670 -> 0x71002eba40 | O, `fn_71002eba40` | Declared out of line (`include/base/reflection/UnkReflStatics.h`). A label plus a name |
| `base::reflection::UnkStrIdTable<0x7100031894>::~UnkStrIdTable` (D1) | 86 | 0x7101cbcca0 -> 0x71000407f0 | U | Same slot and target as `UnkIdTable`: the three destructors were folded into one function. Needs that function matched (and its bound fixed) |
| `base::reflection::UnkReflSingleton::~UnkReflSingleton` (D1) | 81 | 0x7101cbcca0 -> 0x71000407f0 | U | As the row above |
| `base::reflection::CType::~CType` (D1) | 39 | 0x7101cba388 and 0x7101cbcec0 -> 0x710009cc04 | O, `fn_710009cc04` | Declared `virtual ~CType();`. Two slots hold the same address (34 and 5 references). A label plus a name |

The counts are from `check.py`'s cached diffs before this change. Three of the destructors (`UnkIdTable`, `UnkStrIdTable<...>` and `UnkReflSingleton`) share one slot and one target. A label route for them would have to accept that, and the table's `read()` would rightly refuse three classes at one address.

### Gates (local)

- `check.py --version 2.1.0 --update`: 97,312 functions (O 96,377, m 592, M 342, W 1). 0 mismatched relocations. No REGRESSION, DUPLICATE, RELOC, REFS or UNCHECKED line. Main's 8 EQUIV-UNJUDGED warnings and its 24 informational STATIC-UNVERIFIED lines are unchanged; #940's last run printed the same 24.
- `tools/tests` (unittest discover): 2,448 tests OK, including `test_special_copies`'s check that the tracked rows agree with `data/functions/`. No code changed, so no new test.
- `rename.py --check`: 0 problems.
- `gen_commands.py --check`: current.
- `decl_check.py --strict --base origin/main`: PASS.
- `struct_check.py --base origin/main`: PASS.
- `policy_check.py --base origin/main`: 18 files, 0 problems. No verifier file changed (`tools/dread/special_copies.py` is untouched), so no `Verifier-Change` trailer is needed. `data/special_copies.csv` is a check input but not on the verifier list.

**Land two collision contact handlers and fn_710112a558 on raised ceilings (#941, 2026-12-05).**

This lands three byte matches that were held on their unchecked-relocation ceilings.

| Address | File | Status | What did it |
|---|---|---|---|
| 0x7100d55920 | src/game/UnkCollisionContacts.cpp | m to O | The circle is built first, then moved in place by a new file-local helper `MoveBy`. Before, a helper returned the moved copy. Built in place, the offset is computed after the radius is read, as in the original. `UnkPlacedCircle::Placed` now uses `MoveBy` too, and its other users' code is unchanged. Found in #939 and held there on relocations. |
| 0x7100d55b80 | src/game/UnkCollisionContacts.cpp | m to O | The same: the circle is built, then moved with `MoveBy`. |
| 0x710112a558 | src/game/UnkTU2704/fn_710112a558.cpp (moved from drafts/) | U to O, 1,456 bytes | The natural form from #934. Its declaration was reconciled in #936. Since #940, its GOT reference to the string-id destructor is verified. Moved with `tools/drafts.py promote`; trymatch confirms the byte match. |

The two rows of data/equivalence.csv for 0x7100d55920 and 0x7100d55b80 are pruned, since both functions now match.

### Relocation ceilings raised

The coordinator raised these three rows of data/reloc_ceiling.csv under the owner's standing approval of 2026-12-04, which covers guard and inline-helper statics.

| Function | Ceiling | Targets |
|---|---|---|
| 0x7100d55920 | unresolved, 4 | guard (3 references) and static (1) of the inline `NoContact()` |
| 0x7100d55b80 | unresolved, 4 | guard (3) and static (1) of the inline `NoContact()` |
| 0x710112a558 | unresolved, 5 | guard (3) and static (2) of the inline `Kind_COLLISION()` |

Each reference encodes the address data/inline_statics.csv records for its symbol:
- `NoContact()`: guard 0x71726a4780, static 0x71726a4778.
- `Kind_COLLISION()`: guard 0x71726a47c0, static 0x71726a47b8.

check.py leaves them unverified only as a shared address: the same addresses are also referenced under other symbol names elsewhere in the tree.

Before #940, 0x710112a558 had a sixth unchecked reference, the destructor's GOT slot. It now verifies, so no ceiling covers it.

### What stays

- **0x7100d54d78 stays a proved minor.** The same `MoveBy` edit matches it too. But it also references the vtable of `UnkLocalQuery` through the GOT, and that vtable has no verifiable name: data/vtable_addresses.csv records a vtable only when three source files agree, and only this file reaches it. Its matched siblings fn_7100d54a08 and fn_7100d54bc0 hold the same reference under older ceilings. This is a follow-up for the tools.
- **0x710049a664 stays held** on its own local statics.

### Observation

`NoContact()` is the same inline text in four files:
- src/game/UnkCollisionContacts.cpp
- src/game/logic/collision/CPolygonCollectionShape.cpp
- src/game_s7/fn_7100d541c0.cpp
- src/game/UnkTU2509/UnkTU2509_BoxVsPolygons_ld52bd0.cpp, where it is `static inline`

It is a candidate for one header.

### Checks

`check.py --version 2.1.0` reports no REGRESSION, DUPLICATE, RELOC, STATIC, REFS, UNCHECKED or EQUIV line beyond main's 8 EQUIV-UNJUDGED warnings. Its summary is "97313 functions in src/: O 96380, m 590, M 342, W 1".

These all pass:
- decl_check `--strict`
- struct_check
- fakematch `--unset --strict`
- rename `--check`
- policy_check

**check.py resolves CStrId's destructor through its verified out-of-line copy (#940, 2026-12-05).**

`check.py` can now check a reference to `base::global::CStrId::~CStrId`. This is the destructor that every function-local `static CStrId` hands to `__cxa_atexit` through the GOT.

Until now that reference counted as `unresolved`. The destructor is defined inline in `include/base/global/CStrId.h`, so its symbol has no address in the tree. Two byte matches are held in `drafts/` partly because of it: 0x710049a664 and 0x710112a558. Unchecked counts fall across the tree: 63 hand-written ceilings go down (132 references) and the generated total goes down by 717. No ceiling was raised, and `--raise-reloc-ceiling` was not used.

### The evidence that 0x710000051c is the destructor

- **Our sources.** The matched function at 0x710000051c is `CStrId_Destroy` (`src/game/UnkTU0/UnkTU0_AtExit_ovb0151.cpp`, status O). Its body is `CStrId::Reset()`. `Reset()` and the inline `~CStrId()` have the same text, statement for statement: if a pool exists, decrement and release a non-empty entry, reload the pool, then point at the pool's empty entry.
- **The compiler's copy.** Compiled with the project compiler, a source that has a function-local `static CStrId` (both held drafts) emits a weak `_ZN4base6global6CStrIdD2Ev` in a COMDAT group. It is 104 bytes, the size of 0x710000051c. It matches 0x710000051c byte for byte, with its own two relocations (the pool's GOT slot and the call to `StringPool_Release`) checked against the original's targets.
- **Complete and base destructor.** Only D2, the base-object destructor, is ever referenced or defined; D1 does not appear in the objects. `CStrId` has no virtual bases, so its complete-object destructor (D1) and base-object destructor (D2) are the same code. For an inline (linkonce_odr) destructor, Clang 9 under the driver's default `-mconstructor-aliases` replaces D1 with D2 wherever it is used, so D2 is the one symbol in play. D1 is not recorded.
- **The original.** A scan of main's relocations finds exactly one word that holds 0x710000051c: the GOT slot at 0x7101cba178 (a RELATIVE relocation). No branch or adrp + add reaches it directly. 3,889 GOT loads in 3,573 functions read that slot. For 3,860 of the loads, a plain register trace follows the loaded value into `__cxa_atexit`'s first argument. The other 29 are spilled or cross a branch the trace does not follow. In a linked module one symbol has one GOT slot, so the static string ids' registrations all pass the one linked copy of the destructor.
- **Other functions with the same code.** Eleven other functions of main have the same code as 0x710000051c (branch and page fields masked): 0x7100005358, 0x710000b91c, 0x7100196f78, 0x7100aecf68, 0x7100b82ab0, 0x7100b83894, 0x7100e68dd0, 0x7100e6e5e8, 0x7100eacf24, 0x7100f90b44 and 0x7100fc91a8. Several are `refl_Destroy` of single-id classes. They are other functions at other addresses, so a reference that should name one of them and names `~CStrId` instead fails (below).

### Why a table and not a name

The preferred route was to have the tree itself give the destructor its address: a declaration label (`~CStrId();  // fn_710000051c`, `tools/dread/asm_labels.py`) or a name in `data/names.csv`. It does not work here. `check.py` uses those same mechanisms to map *definitions*, and every unit that registers a static id emits its own weak copy of the destructor. On today's tree, 69 objects name the destructor, among them the generated `clones_0x` and `statics_0x` objects. Each object that holds a copy would then define 0x710000051c: a `DUPLICATE` per object, and the address's status taken from whichever copy was diffed last. A rename of `CStrId_Destroy` to the destructor's name would also turn its source into something that is no longer a definition of that name.

### What is now compared with what

`data/special_copies.csv` (new, one row) records `_ZN4base6global6CStrIdD2Ev,0x710000051c,CStrId_Destroy`. `tools/dread/special_copies.py` reads it and `check.verified_copies` applies it, per object. A reference to the recorded name resolves to 0x710000051c only when all of these hold:

1. `data/functions/` gives `CStrId_Destroy` to 0x710000051c and to no other address, with status `O`.
2. The object itself defines `_ZN4base6global6CStrIdD2Ev`, and that copy, diffed against the original at 0x710000051c, matches byte for byte (relocated fields masked).
3. Every relocation of that copy is checked against the original's targets: none unchecked, none wrong.

The name then resolves as a function the object defines does. Each reference is compared with what the original encodes: a GOT reference with the slot's RELATIVE target, a call with its branch target.

**Why a wrong target cannot pass:**
- A source that registers a different function (another class's destructor) names another symbol. That symbol is not recorded, so its references stay unresolved.
- A source that names `~CStrId` where the original's slot or branch reaches another function, even one of the eleven with the same code, gets a `RELOC ... got` (or `call26`) mismatch. The function is demoted.
- If the header's destructor stopped being the function at 0x710000051c, condition 2 would fail and the references would go back to unresolved.
- If the row named an unmatched function, or a name `data/functions/` does not give that address alone, condition 1 would fail and the references would stay unresolved.
- `read()` rejects any symbol other than a C1/C2/D1/D2, a malformed address and a repeated row.
- `read()` also rejects a second symbol at a recorded address unless the two are one member's complete and base variants (C1/C2 or D1/D2 of the same class, same parameters). Without that, a hand-written row could map another class's destructor with the same code to this address, and a source naming that destructor would pass where the slot holds this address.
- `read()` also requires the header to be exactly `symbol,address,name`. A wrong header, or a short or long row, raises a `ValueError` that names the file's line.
- `rows()`, which `check.py` uses, rejects a row whose name is not the one `data/functions/` gives its address. The message says which name to write. So a `tools/rename.py` rename of the recorded function stops the run with the fix spelled out, instead of silently making the row ineligible and failing the ceiling with hundreds of unresolved references.
- The `O` status in condition 1 is the one `data/functions/` records as of the last `--update`, not this run's result.
- The copy is never counted as a definition of the address: it gives no status and no `DUPLICATE`.

The diff cache depends on the module and on every row together with its function's current status.

### What stays unchecked

- A reference in an object that does not define the copy itself. For an inline destructor this does not happen today.
- The complete-object name D1, which is not recorded.
- Every other inline special member (see "Found, not fixed").
- The guard and static references the held drafts still carry.

### Measurement (nothing landed; the drafts stay in `drafts/`)

The two held drafts were compiled with `trymatch.py --obj-dir build/dtorgot/obj` and run through `check.py`'s own `diff_entries`, without the row and then with it:
- **0x710112a558:** 6 unresolved before, 5 after; GOT checked 11 before, 12 after. The 5 left are `Kind_COLLISION()`'s guard (3) and static (2).
- **0x710049a664:** 16 unresolved before, 14 after; GOT checked 8 before, 10 after. The 14 left are its own `s_counter`/`s_diss` statics and their guards (9) and `MeleeCameraId_l49a664()`'s guard (5).

Neither draft could land on this change alone: both still carry inline-helper or local statics above a ceiling of 0.

**Ceilings** (`check.py --version 2.1.0 --update`, lowering only):
- 64 rows of `data/reloc_ceiling.csv` lowered: 63 hand-written functions (132 references) and the generated total (28,089 to 27,372).
- None raised, added or removed.
- Unchecked overall: hand-written 12,278 and generated 27,372.

### Found, not fixed

Other inline special members still have unresolved references. These are the counts of unresolved references in matching functions, from `check.py`'s cached diffs before this change:
- `base::reflection::CClass::~CClass`: 2,354, through the GOT.
- `base::reflection::CPointerType::~CPointerType`: 1,160.
- `unk_prop::UnkIdTable::~UnkIdTable`: 153.
- `base::reflection::AttributeKey::~AttributeKey`: 89.
- `base::reflection::UnkReflRegistry::~UnkReflRegistry`: 88.
- `base::reflection::UnkStrIdTable<0x7100031894>::~UnkStrIdTable`: 86.
- `base::reflection::UnkReflSingleton::~UnkReflSingleton`: 81.
- `base::reflection::CType::~CType`: 39.
- `base::global::CFilePathStrId::~CFilePathStrId`: 35. Its out-of-line copy is probably `fn_7100000c7c`, beside `CStrId_Destroy`.
- `lift_static::StrId::~StrId`: 6.
- A few calls to local record destructors.

Each needs its own evidence before it gets a row. Many of these are destructors of objects that are never inlined (singletons, class descriptors), where the copy may not be in every object.

### Gates (local, on the merge with current `origin/main`)

- `check.py --version 2.1.0 --update` (after the review follow-ups and a merge with main after #938 and #939; full rediff, no cache reuse) reports 97,312 functions (O 96,377, m 592, M 342, W 1). There is no REGRESSION, RELOC, UNCHECKED, DUPLICATE, REFS or STATIC line, only main's 8 EQUIV-UNJUDGED warnings. It changed no tracked file: the ceiling rows are as the first commit lowered them.
- `tools/tests` (unittest discover): 2,448 tests OK. The new `tools/tests/test_special_copies.py` (23 tests) covers:
  - the reference verifies when the slot holds the function;
  - another address in the slot fails as a `got` mismatch;
  - an unknown destructor stays unchecked;
  - status not O, a name at another or a second address, no copy in the object, a copy that differs, and a copy with an unresolved or wrong relocation each stay unchecked;
  - the copy is never a definition;
  - the table's parsing and rejections, `eligible`, and the cache digest;
  - added after review: a call reference whose original branch target differs fails as `call26`; a slot holding an import, or nothing, fails as `got`; an object that defines both the recorded function's source and the weak copy maps only the function, and the reference still verifies;
  - also added after review: a second symbol at an address is accepted only for one member's pair; a wrong header and short or long rows name their line; a renamed function's row fails with the name to write; the tracked row agrees with `data/functions/`.
- `rename.py --check`: 0 problems.
- `decl_check.py --strict --base origin/main`: PASS.
- `struct_check.py --base origin/main`: PASS. Both scanned the whole tree; this change touches no C++.
- `gen_commands.py --check`: current.
- `policy_check.py --base origin/main`: 0 problems. The first commit carries a `Verifier-Change` trailer.
- `data/special_copies.csv` is in `DECOMP_PATHS`; `test_decomp_paths` OK.

**Minor last mile, worker B: three matches, three held on relocations (#939, 2026-12-05).**

This is worker B of the minor last-mile pass, following the method of PR #935 and the recipes of PR #934. The list holds the hand-written `src/` functions that are `m` on main and differ by 1 to 4 instructions, without generated sources, the pilot's 24 addresses or the held drafts. That gives N = 104. Worker B took the upper 52, from 0x710074b1ec to 0x71012306e0.

### Matches (3 land, status m to O; equivalence rows pruned)

| Address | File | What did it |
|---|---|---|
| 0x7100979a60 | src/game/CCharacterMovement/fn_7100979a60.cpp | The z value is read into a named local before the result is built, then x, y and z are stored in that order. The original's register choice shows the z load comes before the xy copy. |
| 0x7100f97f64 | src/game/UnkEnvironmentFade.cpp | The channel is started by hand, with the done flag cleared before the duration is set. Its siblings in the file already do this and the comment there says why. Before, it went through `Start`, whose order moves the render manager's GOT load. `NearlyZero` moved up the file so this function can use it. |
| 0x7101198978 | src/game/UnkTU2730/fn_7101198978.cpp | In the file-local `MoveBack`, the moved-to slot's address is taken into a local before the id is read. C++17 evaluates an assignment's right side first, so the one-line form loads the id before the slot address. |

### Held on relocations (matched, not landed)

The same edit matched three functions in src/game/UnkCollisionContacts.cpp: fn_7100d54d78, fn_7100d55920 and fn_7100d55b80. The circle is built first and moved in place by a small `MoveBy` helper, instead of a helper that returns the moved copy, so the offset is computed after the radius is read.

check.py then reported each one as UNCHECKED: unresolved 5, 4 and 4 against a ceiling of 0. All the targets are the guard variable of `NoContact()::s_none`, that static, and, for fn_7100d54d78, the vtable of `UnkLocalQuery`. These are an inline function's local static and its guard, so they need a ceiling raise with a reason. That raise is not this worker's to make, so the file is restored unchanged.

To land them, the coordinator would raise the ceiling for these three functions: the guard and inline-helper statics are covered by the standing narrow approval. They would also need a name for `UnkLocalQuery`'s vtable that resolves to an address, or a raise covering it for fn_7100d54d78.

### Counts

- Skipped by triage: 25. Reasons:
  - 7: order of independent stores, or of argument and register copies.
  - 5: loop-latch order.
  - 3: the allocator's choice of a fresh register.
  - 3: scheduling of independent argument computations before a call.
  - 2: callee-saved register swaps with nothing to move.
  - 1: the shared End template.
  - 1: commutative float adds, plus a fresh float register.
  - 3: siblings of a tried function that resisted.
- Tried: 27.
  - Matched in natural form: 6. Of these, 3 land and 3 are held on relocations, as above.
  - Closer but not kept: 2, fn_7100d5b720 and fn_7100fbaeb0.
  - No change within 3 attempts: 19.
- The stop rule (15 tried in a row with no match) was never reached.

### What resisted

- The operand order of commutative float adds on register values. Clang commutes them at the machine level, so the source order makes no difference.
- The allocator's choice of a fresh float register for a product.
- Swaps of callee-saved registers.
- The scheduling of independent loads and stores before calls and in constructors.
- Order in loop latches.
- A shared inline template.

Two functions came closer without matching:

- **fn_7100d5b720.** Reading the bounds before the delta fixes the load order, but it flips the operand order of three adds.
- **fn_7100fbaeb0.** Writing the destructor test the other way round fixes three compares and flips two others.

### Header changes

None. Every change is local to its file.

### New recipes

- **Right side first.** When the original computes a store's destination address before it reads the stored value, take the slot's address into a local first. C++17 evaluates an assignment's right side before its left.
- **Move in place.** When a built value's fields are stored before an offset that is computed from its inputs, build the value and move it with an in-place helper. A helper that returns a modified copy does not give that order.
- **Follow the siblings.** A sibling's documented field order is worth trying first. It is what matched fn_7100f97f64. The file's other minors, fn_7100f98370, fn_7100f98410 and fn_7100f990e0, were not on this list and may yield to it.

### Checks

`check.py --update` shows no REGRESSION, DUPLICATE, RELOC, STATIC, REFS or UNCHECKED line. It does still print main's 8 EQUIV-UNJUDGED warnings. Its summary is "97311 functions in src/: O 96374, m 594, M 342, W 1".

These all pass:
- decl_check `--strict`
- struct_check
- fakematch `--unset --strict`
- rename `--check`
- policy_check

**Last-mile pass on minor functions, lower half: 2 of 52 match (#938, 2026-12-05).**

Worker A's half of the last-mile pass over `NON_MATCHING(minor)` functions (the method of #935): 52 functions tried by triage, 2 now byte-match in a readable form and lose their minor mark; everything else was restored to its committed text exactly.

### The list

From the #932 sweep's candidates (`build/permsweep/cands.json`): hand-written `src/` functions still status `m` on main, 1 to 4 differing instructions (re-measured with trymatch: all current), generated sources, the 24 functions of #935 and the four held drafts excluded. N = 104, sorted by address. Worker A takes entries 1 to 52 (0x7100017ce8 to 0x71006bb2c4); worker B takes 53 to 104 (0x710074b1ec to 0x71012306e0).

### Matches

| Address | File | What did it |
|---|---|---|
| 0x71002d58e4 | `src/game_s2/fn_71002d58e4.cpp` | The children's slot 0x70 is called as a real virtual (a file-local class whose slot 0x70 takes the time step) instead of through a cast vtable entry. A virtual call loads its arguments before the function pointer, which is the original's order (the float, then the slot). |
| 0x7100378d84 | `src/game/behaviortree/CSetFXAction/fn_7100378d84.cpp` | The flag at +0x38 and the slot 0x40 parameter are `bool` (the file-local types only; no header). With `u8` the argument load is scheduled after the slot load. |

### Counts

- Skipped by triage, no attempt: 29.
  - Order of independent stores, or a constant against a store, with no paired-store hint (b): 5.
  - Inside a shared inline or compiler-generated code (c): 8 (the `UnkAssetKeyedMap` destructor, the header's range `Include`, `FindId`, the `CStrId` assignment, `UnkItem`'s move constructor for three functions, a `delete[]` loop).
  - Argument copies into callee-saved registers (resisted in #935): 5.
  - Induction updates in a loop latch (resisted in #935): 4.
  - Register choice only, no load or store to move: 3.
  - A load scheduled against unrelated work, with no source lever: 3.
  - The same kind as a sibling that resisted: 1.
- Tried: 23 (1 to 4 attempts each). Matched: 2. Brought closer but not kept: 1 (0x71001b387c, call argument loads, 4 to 3 only with locals in an order no developer writes).

### What resisted

- Order of scheduling with no load to move: a GOT load of the empty id before the key load (0x7100087ddc), a count increment against a head store (0x71003aad48), a compare against a store (0x7100331c08), a z product after an xy pair store (0x71006314b4).
- Register-only differences in small float functions (0x7100076920, 0x7100079fb0, 0x710019fcf0, 0x71005c4494): construction, chained assignment, locals and a reversed select change nothing.
- Commutative operand order (0x7100216ca4 float adds, 0x710035e5f8 integer adds): source order does nothing, as #935 found.
- Struct copy store order (0x710046a510, 0x710050f26c, 0x7100558838): the two stores of a 12-byte copy or a returned extent follow neither member order nor locals.
- Null-test order (0x710015e2d0, 0x7100382730): the `||` and `&&` order is canonicalised back.

Two natural rewrites were found that keep the same difference (so not kept, since a minor stays in its committed text): `fn_71002169e0`'s range widening reads as a plain three-way `if` with the same two differing instructions, and `fn_71003aad48`'s union around the count is not needed.

### Header changes

None. Both matches change only types inside their own files.

### New recipe

- **A call through a cast vtable entry where the original loads an argument before the function pointer is a real virtual call.** Clang loads a virtual's function pointer after evaluating the arguments; a call through `reinterpret_cast<Fn>(vtable[n])(...)` evaluates the callee first. Declaring a file-local class with the slot as a virtual moved the argument load into place (0x71002d58e4).
- **A byte passed straight to a callee and loaded after the slot may be a `bool`** (0x7100378d84): the same as #935's parameter-type recipe, here on a field and a virtual's parameter.

### Checks

After merging main: `check.py --update`, then `equiv_test.py --prune --write` (2 rows out), then `check.py` again: no REGRESSION, DUPLICATE, RELOC, STATIC failure, REFS or UNCHECKED line; only the 8 EQUIV-UNJUDGED warnings and 24 STATIC-UNVERIFIED notes that are on main. Exactly the 2 functions changed status (m to O). Summary: 97311 functions in src/: O 96373, m 595, M 342, W 1; relocations 0 mismatched. decl_check `--strict`, struct_check, fakematch `--unset --strict`, rename `--check` and policy_check pass.

**Land 0x7100b23090 from drafts with its relocation ceiling raised to 4 (#937, 2026-12-05).**

0x7100b23090 (GUI::CGlobalMapComposition's unit; 756 bytes: the teleporter actor of a transport, or the empty id) moves from drafts/ to src/ unchanged: `U` to `O`. It byte-matches in the natural form found in #934: the transport id's read count is incremented before the emptiness test (`++id.data->reads;` then `id.data == &g_string_pool->empty`, as `StrIdBase::Text` does). It was held only on unchecked relocations.

### Relocation ceilings raised

- **0x7100b23090, unresolved 4**: 3 references to the guard and 1 to the static (`s_holder`) of the inline `base::global::EnsureStringPool()` (`include/base/global/CStrId.h`), reached through the GOT. Each encodes the address data/inline_statics.csv records for its symbol (guard 0x7101d471f8, static 0x7101d47110); check leaves them unverified only because each address is shared with the lifted code's copy of the same helper. Raised by the coordinator under the owner's standing approval of 2026-12-04 (guard and inline-helper statics only).

### Still held

0x710112a558 and 0x710049a664 stay in drafts/: besides inline-helper statics, each has a GOT reference to a destructor (`base::global::CStrId::~CStrId`), which is outside that class.

**Land 0x7100e911c8 and 0x710035d5c4 from drafts; settle 0x710112a558's signature (#936, 2026-12-05).**

Of the four drafts #934 matched but held, two land in src/ as byte matches after their declaration conflicts were settled on the original's evidence (0x7100e911c8, 0x710035d5c4). A third (0x710112a558) has its declaration settled here, but check.py then shows it is also held on unchecked relocations, so it stays a draft with the reconciled text. The fourth (0x7100b23090) stays a draft on relocations, unchanged. No relocation ceiling was raised.

### Per function

**0x7100e911c8** (unit 2566, the minimap manager): lands, `O`. The draft declared `fn_7100e796c4` with its own box type against `include/game/UnkTU2565.h`'s `UnkBox_e9bf60`, and carried its own copies of `UnkMinimapRect`, the owner layout and `UnkTypedValue`. The callee takes two pointers either way (the same registers), so the header's declaration stands: the function now includes the unit headers (`UnkMinimapRect.h`, `UnkMmOwner_b0199.h`, `UnkTU2565.h`) and passes its rects the way `fn_7100e9d6f8` does. `fn_7100e94e10`, declared only in `CMinimapManager.cpp` and now called from two files, moves to `include/game/UnkTU2566.h`.

The aliasing copy constructor: the shared `UnkMinimapRect` copied itself word by word through `u32` casts (copy constructor and assignment). A plain member-by-member copy constructor and assignment give the same code (each float moved as a word); only the implicit copy, which moves the 16 bytes at once, does not. The header now has the member-wise form, with no casts and no `a_u32` typedef. Its five other users (`CMinimapManager.cpp`, `fn_7100e94e10.cpp`, `fn_7100e984a4.cpp`, `fn_7100e9d6f8.cpp`, `UnkTU2566_Minimap_ovb0199.cpp`) give trymatch output identical to before.

**0x710035d5c4** (unit 441, a boss's life bar): lands, `O`. The caller (`fn_71003ae15c`) declared it locally with `UnkRenderItemPair_b64a2*`, a 0x10-byte pair, while the function reads +0x10 and +0x14 (the bar's origin). The object is 0x18 bytes: the boss AI reserves 0x18 at +0x148f0, and the other owners of the pair leave the 8 bytes after it out of their own members. So the draft's type is right: `UnkFadeQuads_ovb0259` (the two quads and a `CVector2D origin`) moves from `UnkTU441_Fade_ovb0259.cpp` into `include/game/UnkFadeQuads_ovb0259.h` (its two floats become `origin.x`/`origin.y` there), `fn_710035d5c4` and `fn_710035d7bc` are declared in `include/game/UnkTU441.h`, and the boss AI's life bar member becomes that type (the release call, which takes the pair, gets its view through `LifeBarPair()`). The pair type stays as the release functions' view of the first 0x10 bytes; merging the two (and the item and quad-node types) is a follow-up. `UnkTU441_Fade_ovb0259.cpp` and `CBossAIComponent_Update_l3ae15c.cpp` give identical trymatch output.

**0x710112a558** (unit 2704, `CSpawnPointComponent`): declaration settled, still held. The caller `fn_7100a141e8` (CAutsharpSpawnPointComponent) declared it without the float. `tools/abi_facts.py` gives both functions one integer and one float argument: the caller reads s0 only by passing it through untouched. So the draft's signature is right: `fn_7100a141e8` now takes `(self, f32 time)` and passes `time` on, its component derives from `CSpawnPointComponent` (whose 0x3b8 bytes end exactly where its own members begin; the owner is read through `Owner<UnkActor>()`), and `fn_710112a558(CSpawnPointComponent*, f32)` is declared once in `include/game/CSpawnPointComponent.h`. `fn_7100a141e8` still matches. Two symbols the draft also declared locally move to headers so no symbol gains a copy: `fn_710112a3bc` to `include/game/UnkTU2704.h` (from `fn_71006eb7cc.cpp`) and `g_unk_7172a0ba4c` to `include/game/UnkTU2729.h` beside its neighbour (from `CDaivoSpitAttack_Spit_l4dc204.cpp`); both still match. The draft's local copies of `UnkMatrix44_7100078c9c` and `UnkCollisionShape` give way to their headers.

With it in src/, check.py reports 6 unresolved relocations over its ceiling of 0: 5 references to the guard and static of the inline `Kind_COLLISION()` (at the addresses data/inline_statics.csv records) and 1 GOT reference to `CStrId`'s destructor, which is not an inline helper's guard or static. trymatch does not report these, which is why #934 saw only the declaration. The draft (reconciled text, `match` row) stays in drafts/ for the coordinator's decision on the ceiling.

### Still held

- **0x7100b23090** (GUI::CGlobalMapComposition), unchanged: 4 unresolved relocations, all the guard and holder of the inline `base::global::EnsureStringPool()`.
- **0x710112a558**, as above.

**Match 8 minor functions from the diff alone (last-mile recipes pilot) (#935, 2026-12-05).**

A measured pilot: do the recipes that turned 13 permuter clues into natural matches (#934) still work on `NON_MATCHING(minor)` functions when there is no permuter match to read, only the trymatch diff? 24 functions tried, 8 now byte-match in a readable form and lose their minor mark; the other 16 were restored to their committed text exactly.

### How the 24 were chosen

From the #932 sweep's candidate list, hand-written `src/` functions still status `m` on main with 1 to 4 differing instructions (128 such), generated sources and the four held drafts' files excluded: all 12 with 1 differing instruction, the 4 smallest with 2, and all 8 the permuter had brought closer (3 or 4 differing at the start). 21 units. Order: by starting count. Time-box 20 minutes and at most 6 graded attempts each.

### Per function

| Address | Start | Permuter closer | Attempts | Outcome | Recipe that worked, or what resisted |
|---|---|---|---|---|---|
| 0x71008deae8 | 1 | no | 6 | no change | operand order of an AND of two compare results; follows neither source nor declaration order |
| 0x7101230a00 | 1 | no | 6 | no change | operand order of an add of two bit extracts; a bitfield layout reads better but leaves the same difference |
| 0x7101178564 | 1 | no | 3 | no change | operand order of an OR of a value carried from an earlier block with a fresh load |
| 0x71011785a8 | 1 | no | 0 | no change | the same difference as its sibling above |
| 0x71002b27d4 | 1 | no | 2 | **matched** | plainest form: update through the pointer (`*value = factor * *value; *value = offset + *value; return *value;`) instead of cached locals |
| 0x7100558e14 | 1 | no | 4 | **matched** | the point copied from the position first, then the offsets added in place (`point.x += ...`) |
| 0x710019da10 | 1 | no | 6 | no change | operand order of a float add at the end of a divide chain |
| 0x710059b7ec | 1 | no | 1 | **matched** | a comparison written the other way round (`node == tail`) in `RemoveAt`, an inline in `include/game/CGooplotAIComponentLayout.h` that only this function calls |
| 0x710007c514 `CRntFile_Reserve` | 1 | no | 3 | no change | the natural rewrite (allocate when empty, then test the end) fixes the add order, but the product `count * size` is then hoisted; the committed text keeps its barrier |
| 0x71011b9a1c | 1 | no | 3 | no change | compare operand order inside the shared inline `CStrId` destructor; the local union around the id is not needed but changes nothing |
| 0x7100073f48 | 1 | no | 2 | **matched** | the two parameters are `bool` (the original tests bit 0); the declaration in `include/base/input/CRumbleManager/CTunableRumbleManager.h` is corrected, the callers pass constants and compile the same |
| 0x710009b050 | 1 | no | 0 | no change | the same kind as 0x71011b9a1c (shared destructor), not tried |
| 0x71010cdc48 | 2 | no | 1 | **matched** | new recipe: the original avoids x8 for a scratch register, so x8 is live: the virtual returns a structure in memory and this passes it back |
| 0x710006cd9c | 2 | no | 4 | closer, not kept | order of zeroing stores; matched only with the flag stored between the third and fourth word pairs, an order no constructor has |
| 0x710002d3e0 | 2 | no | 2 | no change | order of two independent stores; source order has no effect |
| 0x7101213640 | 2 | no | 6 | no change | order of the two induction updates in a counted loop's latch |
| 0x7100745bdc | 3 | yes | 3 | no change | order of independent zeroing stores |
| 0x7100502628 | 3 | yes | 1 | **matched** | plainest form: a select of two values (`f32 rate = flag ? a : b`) instead of a select of two addresses |
| 0x71005028e4 | 3 | yes | 1 | **matched** | the same |
| 0x7100b06c00 | 3 | yes | 1 | closer, not kept | the loop condition written the other way round fixes the entry but swaps the loop's compare (3 to 1) |
| 0x7100f984ac | 4 | yes | 3 | closer, not kept | the flag cleared before the duration, as its siblings' comment documents (4 to 2); two argument copies into callee-saved registers resist |
| 0x7101110e18 | 4 | yes | 2 | no change | scheduling of an independent float add against a select; the committed text keeps its barrier |
| 0x7100714808 | 4 | yes | 2 | no change | scheduling of float multiplies in an unrolled weighted average; the natural vector order is much further off |
| 0x710015fd50 | 4 | yes | 3 | **matched** | the stores in the order the pair store shows (format, then the word after it), and the 4 KiB round-up written in integer arithmetic (`addr + (-addr & 0xfff)`) rather than as a pointer plus a 32-bit pad |

### Yield

- 8 of 24 matched (33%).
- By starting count: 1 differing: 4 of 12; 2: 1 of 4; 3: 2 of 4; 4: 1 of 4.
- By the permuter: brought closer: 3 of 8; not brought closer: 5 of 16.
- About 2 to 9 minutes a function; the matches took 1 to 4 attempts each, and no function that resisted after 3 attempts matched later.

### What transferred and what resisted (the finding)

Transferred, without a permuter text to read:
- **Plainest form.** Cached locals and hand-picked selects are the usual cause: updating through the pointer, adding in place to a copied point, a select of values instead of addresses (4 matches).
- **Comparison the other way round** in an inline used by one function (1).
- **A type fix the diff points at**: a parameter tested with bit 0 is a `bool`; a register the original avoids is an argument or return register in use (2).
- **Store order shown by a pair store** together with integer address arithmetic (1).

Resisted, and the diff alone gave no lever:
- **The operand order of a commutative integer or float op** whose operands both come from registers (an AND, OR or add of compare results, bit extracts or values from earlier blocks): 6 functions. #934's lesson holds: source order alone does nothing, and with no load to reorder there is nothing else to change.
- **The order of independent stores** (zeroing a structure, posting a request): 3 functions. One matched only in an order no developer writes.
- **Shared inline code** (the `CStrId` destructor's compare): 2; changing it would touch every user.
- **Scheduling that the committed text holds with a barrier**: 2; the natural text loses the barrier's effect.
- **Loop latch and register-copy order**: 2.

### Recommendation

A full pass over the remaining minors with 1 to 4 differing instructions (about 100 left) is worth running, at about one match in three, if it triages first: read the diff, and spend attempts only where a load, a select, a comparison, a parameter type or a store pair can move. Skip at once a difference that is only the operand order of a commutative op on register values, only the order of independent stores, or inside a shared inline. Stop rule: 3 graded attempts per function (no match in this pilot needed more than 4, and nothing matched after its third failed attempt), and stop the pass if 15 functions in a row give nothing. Functions the permuter brought closer were somewhat better (3 of 8) but not enough to order by.

### Shared changes

- `include/game/CGooplotAIComponentLayout.h`: `RemoveAt`'s tail test written `node == tail` (its only caller is 0x710059b7ec).
- `include/base/input/CRumbleManager/CTunableRumbleManager.h`: 0x7100073f48's parameters are `bool stopAll, bool unloadAll`.

### Checks

`check.py --update`, then `equiv_test.py --prune --write` (8 rows out), then `check.py` again: no REGRESSION, DUPLICATE, RELOC, STATIC failure, REFS or UNCHECKED line; only the 8 EQUIV-UNJUDGED warnings that are on main. Exactly the 8 functions changed status (m to O); the callers of both changed headers are unchanged. decl_check `--strict`, struct_check, fakematch `--unset --strict`, rename `--check` and policy_check pass.

**Match the permuter sweep's 13 clue functions in natural source form (#934, 2026-12-05).**

The compute-only permuter sweep (#932) matched 13 functions, but only with text no developer would write (throwaway temporaries, duplicated reads, negated operands, a retype, a rewritten loop condition), so none was kept. Each permuted text was read as a clue to what the original source does differently, and the natural construct behind it was written by hand. All 13 now byte-match in a readable form: 7 src/ functions lose their `NON_MATCHING(minor)` mark, 2 drafts move to src/, and 4 drafts match but stay in drafts/ (3 held on declarations, 1 on relocations).

### Per function

| Address | Where | Clue (what the permuter changed) | Natural construct that matched |
|---|---|---|---|
| 0x710007cee4 `CRntFile_ReadCString` | src | the byte read hoisted into a temporary before `++count` | the loop reads the byte into a `char c` first, then counts, then tests `c` |
| 0x7100100088 | src | `payload[2] != 0` computed into a temporary first | the lambda names the flag: `bool enable = payload[2] != 0;` then compares the voice's flag with it |
| 0x71001d0638 | src | one store of the blend state moved (flagged by the tool as "a helper change") | the helper is file-local (`DrawItem`, static inline, one user); the state's fields are simply set in another order. No shared code changed |
| 0x7100216568 | src | the range's max read before its min, the max delta read first, operands swapped | read the range (max, then min), then both deltas (max, then min), then add: plain locals in that order |
| 0x710007f050 `CRntString_ConcatCStringFirst` | src | `b->length` read after `b->data`, the total computed after the result is constructed | read `b`'s data and length into locals, construct the result, then add the lengths (the same reason as the comment on `fn_710007eee0`: the result's initial stores come between) |
| 0x710012b7f0 | src | the border test regrouped (y0 before y1), the first distance computed before the normal is initialised | the test written `py == y0 \|\| py == y1 \|\| ...` and `best` declared before the normal's three stores |
| 0x7100077c70 | src | negations and temporaries in two rows of a matrix-point product | the plainest form: `v.x * m0 + v.y * m1 + v.z * m2 + m3` per row (translation added last, no cached locals) |
| 0x71007af5cc | draft, now src | a negated `dir.y` temporary; the target-offset add reordered | `UnkVec3f dir = self->dir;` copied once before `pos = p - dir * d`, and the offset added as `pos.x = offset_x + pos.x`. The draft's union-around-a-member counter (`NameIs`) also turned out unneeded: `++id.data->reads; return id.data->Key() == s.key;` matches (the game is built without type-based alias analysis, so the reload happens anyway) |
| 0x71009da234 | draft, now src | `Get()` and `stopped` read into temporaries before the test, the end compare written `data + count != it` | the loop body reads `void* rumble = it->Get(); bool stopped = it->stopped;` first (the flag is read whatever the handle gives), and the loop condition compares `data + count != it` |
| 0x7100b23090 | draft (held on relocations) | the read count incremented before the pool's empty entry is loaded | `++id.data->reads;` first, then `id.data == &g_string_pool->empty` (the counted read comes before the emptiness test, as in `StrIdBase::Text`). Held: check.py reports `UNCHECKED 0x7100b23090 unresolved 4 > ceiling 0` (the guard and holder statics of the inline `base::global::EnsureStringPool`, reached through the GOT); the ceiling was not raised, so the draft stays, graded `match` |
| 0x7100e911c8 | draft (held) | the centre's x read before the margin, y after | `f32 x = cam[0]; f32 margin = ...; f32 y = cam[1];` then the rect from them. Held: it still needs its aliasing copy constructor for the rect and declares `fn_7100e796c4` against `include/game/UnkTU2565.h` |
| 0x710035d5c4 | draft (held) | the origin's two floats read before the offset is computed, the node read after | a `CVector2D` origin member copied, `at.x += (1 - t) * -0.4f`, then the node, then a `CVector3D` built from `at` (the `memcpy` and float arrays are gone). Held: its parameter type differs from the caller's `UnkRenderItemPair_b64a2*` (the pair's layout needs reconciling) |
| 0x710112a558 | draft (held) | `x`/`y` declared in reverse, the sums reordered | a sum taken before halving: `sum_x = x + class_x; cx = sum_x * 0.5f`, with `y` declared before `x`. Held: the caller (`fn_7100a141e8`) declares it with another signature (`UnkAutsharpSpawn_la141e8*`, no float); the global it reads is now declared `u32` like its other user |

The four held drafts have `match` rows in drafts/INDEX.csv; promoting each needs a declaration reconciliation of its own (or, for 0x7100b23090, a reviewed ceiling raise for an inline helper's statics), not more matching.

### Shared changes

None. Every edit is inside the function's own file; no header or shared helper changed. `fn_71001d0638`'s "helper change" was a file-local inline helper. `fn_71009da234` drops its own copies of the rumble entry and id types for the existing `include/game/UnkRumbleEntry_ovb0083.h` (struct_check); `fn_71007af5cc` drops its own string-entry view for `StringPoolEntry::reads`.

`check.py --update` (run, then `equiv_test.py --prune --write`, then run again): no REGRESSION, DUPLICATE, RELOC, STATIC failure, REFS or UNCHECKED line; the 8 EQUIV-UNJUDGED warnings are the ones on main. decl_check, struct_check, fakematch `--unset --strict`, rename `--check` and policy_check pass.

### Reusable: permuter clue to source construct

- **Temporary holding a load before an unrelated statement** → the original reads that value into a named local at that point (a loop's element, a flag, a struct's field). Write the local where the permuter put the temporary and give it a name.
- **Reordered reads of a struct's fields** (y before x, max before min, data before length) → locals declared in that read order; the order of the reads, not of the arithmetic, is what the compiler keeps.
- **Swapped operands of a commutative float op** (`a + b` vs `b + a`) do nothing on their own; the operand order follows which value was loaded first. Look for the load order instead (`p[0]`, then margin, then `p[1]`).
- **A negated operand pair or a temporary in an arithmetic row** → often the plainest textbook form (`x * m0 + y * m1 + z * m2 + t`) or a vector member copied into a local before use (`UnkVec3f dir = self->dir;`).
- **A value computed before an initialisation it does not depend on** → declare that value first (`best` before the normal's stores).
- **A short-circuit operand hoisted out of `&&`** → the original read both operands unconditionally into named locals.
- **Re-reads through a pointer after a store** need no union or cast: the game is built without type-based alias analysis, so `++p->count; p->...` reloads by itself.
- All of these appeared in functions whose permuted match started at 1 to 23 differing instructions; a match that needs a temporary is usually one local away from natural source.

### Progress

Nine more functions matching in src/ (7 from `NON_MATCHING(minor)`, 2 from drafts); the 7 verdict rows in data/equivalence.csv are pruned. Four more drafts are graded `match`.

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
