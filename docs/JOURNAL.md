# Journal: session and batch log

History of the Phase 4 work, moved out of `docs/HANDOFF.md` on 2026-10-24 so that the handoff holds only
the current state. Since 2026-11-16 the entries come from pull request descriptions: a branch does not edit
this file; the merging session runs `tools/journal_sync.py`, which puts each merged pull request's "What this
changes" at the top of the "Session log" (newest first), and adds each matching finding worth reusing to the
index. Nothing here is edited after the fact except to fix a link.

**Six files.** A tracked file may not pass 1 MB, so on 2026-11-28 the entries through 2026-11-22 and the work
log by stream moved, unchanged, to [`JOURNAL_through_2026-11-22.md`](JOURNAL_through_2026-11-22.md); on
2026-12-01 the entries of 2026-11-23 and 2026-11-24 moved, unchanged, to
[`JOURNAL_through_2026-11-24.md`](JOURNAL_through_2026-11-24.md); and on 2026-12-05 the entries of 2026-11-28
to 2026-12-02 moved, unchanged, to [`JOURNAL_through_2026-12-02.md`](JOURNAL_through_2026-12-02.md); and on 2026-12-08
the entries of 2026-12-03 and 2026-12-04 moved, unchanged, to [`JOURNAL_through_2026-12-04.md`](JOURNAL_through_2026-12-04.md); and on 2026-12-09
the entries of 2026-12-05 to 2026-12-07 moved, unchanged, to [`JOURNAL_through_2026-12-07.md`](JOURNAL_through_2026-12-07.md). This file
keeps the findings index and the entries from 2026-12-08 on; search all six.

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
- A `void*` member's note in `data/class_members.csv` must start with one of two phrases, which `gen_classes.py` enforces: "Untyped by design" (an erasure a developer would write) or "Pointee's class not known yet". A function whose class reach holds the second kind moves from `reflection-declared` to the sub-family `reflection-untyped-pointee` (160 functions, 12,216 bytes: 99 of `GUI::CDisplayObject` and its derived classes, 61 of `animtree::CAnimTreeNode` and `CAnimTreeControl`), so `reflection-declared` fell from 13,003 to 12,843 functions; the sub-family is not counted until a source names the pointees' classes. A smart-link member is typed from the registry lookup that fills it (`CCharClassAIComponent::dynamic_smart_link_rules`): [reflection-untyped-pointee](#session-log-newest-first) (#1196).
- Reads of `reflection-declared`: #1195 failed 2 of 20, both for untyped members in reach (the nested tunable's host chain counts); after #1196, #1199 and #1200 each passed 20 of 20, pooled 0 of 40 failed, one-sided 95% bound 7.2% against the 10% limit. The close calls (the type-erased `SlotFn` stores in the descriptor constructors, `fn_` names in comments outside the sampled reach) are listed per read: [#1195](#session-log-newest-first), [#1199](#session-log-newest-first), [#1200](#session-log-newest-first).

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
- The command guard (`tools/hooks/bash_guard.py`) reads compound commands token by token (#1177: harvest ledger, token-based screen, file-local rename rule with it). The shapes it asks about, and the literal form to type instead (no variable, `$( )` or `python -c` in a git command, a write-capable gh command or a redirect target; `git commit -F` and `--body-file` for text naming a refused command), are one table in `dread-worker-setup/SKILL.md`: an unattended session stops on every ask, so a brief states them and a refused command is rewritten, not retried in another spelling: [Second review step 6](#session-log-newest-first) (#1177), [command shapes](#session-log-newest-first) (#1198).
- `coord.py finish --tag <run>` runs the coordinator's steps 5 to 11 in one command: one terminal line a step, each step's full output in `build/lean/finish/<NN>_<step>.log`, a stop at the first step that needs a decision, a resume there, and the pull request body written at the end (`coord.py body` writes it again). Merged on 2026-12-10, not yet run on a real batch: [coord.py finish](#session-log-newest-first) (#1190).
- Lean admission and cost lines: a function with no reference match and a `lined` score under 0.50 is not queued (`prepare.py --admit-lined`; `--admit-all` is the owner's call); every function gets a Sonnet first pass and an Opus retry only after a Sonnet best of 75 or more; early stop is off unless a run sets it. `outcomes.py` measures the lines from run folders and has not been run on real runs yet: [Lean kit](#session-log-newest-first) (#1189).
- Claude Code automations are tracked under `.claude/` (an adversarial reviewer, a family reader, worker-setup and merge skills, a home-path hook); desktop worktree sessions load them from the main checkout, so fast-forward it after a merge: [automations](#session-log-newest-first) (#1194).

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

**Folded inline-helper statics (2026-12-08 and 2026-12-09)**
- One inline helper's function-local static is one object: hand-written copies, each with its own guard symbol, fold into one canonical accessor whose static carries an `asm("g_unk_<addr>")` label with the original's address, so `check.py` verifies the reference by name and every user's relocation becomes checked. The game manager's id table is `GameManagerIdTable()` (static 0x7101d552d0, guard 0x7101d57848): [id table fold](#session-log-newest-first) (#1142), [second fold](#session-log-newest-first) (#1146; `refl_GetSingleton`, `BagKey` and `refl_GetStrIdTable().ids[i]` become named `CStrId` members), [generators](#session-log-newest-first) (#1148; `check.py` does not verify a guard while another symbol shares its address, so one guard symbol must name it in the whole tree, lifted code included).
- A runtime slot offset passed to a helper becomes a pointer to member (`&UnkGameManagerIdTable::field_0x1cb0`) where the slot must be read after the allocation and the first virtual call; passing the slot by reference moves the guard ahead: #1142.
- Choosing between two ids: writing the member access in both arms of one conditional lets clang merge the two inlined guard checks into one; one plain named accessor per id keeps the original's separate guard checks, and hoisting the table into a local reference moves the guard too (the accessors' names are steering names until replaced): #1146.
- The timeline layer masks are a pair: "none" (zero, guard-initialised by a non-constexpr `MakeLayers`) at 0x7101d57cc8 and "all" (low byte of "none" inverted; its guard nests the other) at 0x7101d57cb8; `NoLayers()` and `AllLayers()` in `include/base/global/timeline/TLayers.h`, forwarded from the generated `refl_GetEnumZero` and `refl_GetEnumNot8` specializations. `TLayers` itself must keep the exact form `gen_types.py` emits for a flag set (no user constructors): [layer-mask fold](#session-log-newest-first) (#1149).
- A `switch` the compiler turns into a private read-only value table (a function's own lookup table, 0x710120ff8c) leaves one unchecked relocation no source name can address; it is held on the own-jump-table approval and promoted with the ceiling raised for that function only: [#1145](#session-log-newest-first). A held match is often freed by a fold elsewhere: #1144, #1147, #1150 and #1151 were matches whose only blocker was an unverifiable shared guard.

## Session log (newest first)

<!-- journal_sync: through e0896838a6c00652f83d0791661d19952831fd87 -->

**Sampled read of reflection-declared, seed 1440376189672940446: 0 of 20 failed (#1200, 2026-12-10).**

The second sampled read of the generated sub-family `reflection-declared` at the current release (origin/main 7aa9c92a2; the first, #1199, was 0 of 20). Seed 1440376189672940446, drawn once by `tools/family_read.py draw`, the pending row pushed before any sampled function was opened. Reader: independent subagent (family-reader). Result: **0 of 20 failed**, recorded in `data/family_reads.csv`.

Pooled for this release: 2 reads, 0 of 40 failed, one-sided 95% upper bound (Clopper-Pearson) 7.2%, passing at most 10% (`family_read.py status`).

The 20 sampled functions (all pass): CCharClassSetSlomoCustomEvent::refl_Destroy, CCharClassTweakFallActionTrack::refl_Destroy, CCharClassLogicLookAtPlayerComponent::refl_Hash, the CClass descriptor constructor of CCharClassIgnoreAbilityActivationTrack, CSceneComponent::refl_AddAttributes, CCharClassFlotingPropActingStopFlotationEvent::refl_Equals, CCharClassAutectorExplosionEvent::refl_Destroy, CCharClassBossAIComponent::refl_Hash, CCharClassScorpiusPoisonousSpitAttack::refl_AddFields, CCharClassIgnoreAimLaserTrack::refl_TypeOf, CCharClassIgnoreFleeTrack::refl_GetDynamicClass, CCharClassToDefaultBlendTimeOverrideTrack::refl_Hash, CCharClassTakumakuAllowEndForcedTurnTrack::refl_GetClass, CCharClassIgnoreSonarTrack::refl_Equals, querysystem::CFilter::refl_TypeOf, the CClass descriptor constructor of base::core::CAsset, behaviortree::CBaseCondition::refl_TypeOf, CCharClassMovablePlatformComponent::refl_CopyConstruct, CCharClassIgnoreGaleTrack::refl_GetDynamicClass, behaviortree::CSetFXAction::refl_CopyAssign.

What was read for each: the function's text, its class header and whole base chain, members held by value, and the shared reach (CClass, CType, CRntSmallDictionary, CRntVector, IAllocator, BlockPool, BlockFreeList, CVariable, CFunction, AssetID, AssetPathTable, AssetTypePaths, CStrId). The documented unknowns in reach (18 members of CCharClassAIComponent, CActorComponentDef::field_0x21, CPerceptionRuleSet::field_0x39, the CCharClassAttack members, AssetTypePaths::field_0x28, the IAllocator and BlockPool slots, CFunction and CVariable flags) each have the comment and a row. No member whose note starts "Pointee's class is not known yet" was found in any reach.

### Close calls (all passed; how many would fail the other way)

1. The two CClass descriptor constructors (CCharClassIgnoreAbilityActivationTrack, base::core::CAsset) store `construct` through a reinterpret_cast to the type-erased `SlotFn` that `CType::m_construct` is declared as. Passed as a callback slot typed by design with a comment. Other way: 2.
2. CCharClassTakumakuAllowEndForcedTurnTrack::refl_GetClass and the two descriptor constructors use the null `T*` argument to deduce `T`, and the getter linkage is `inline __attribute__((used))` off the Switch; both are explained in CClass.h and ReflectedClass.h. Passed. Other way: 3.
3. CCharClassScorpiusPoisonousSpitAttack::refl_AddFields is the outer class's empty function. The same file's nested tunable class has `asm` labels for `fn_` and `g_unk_` names; they are outside this function's reach. Other way, if judged by file: 1.
4. querysystem::CFilter::refl_TypeOf, CCharClassBossAIComponent::refl_Hash and CCharClassAutectorExplosionEvent::refl_Destroy sit in files with `fn_` declarations or `unk_statics` padding outside their own reach (the pointer-type slots, Boss `refl_AddFields` callees, the TU padding). Passed. Other way, if judged by file: 3.
5. The CType constructor clears flag bits 0 and 1 after initialising the flags to 0. Redundant-looking, not a steering form. Passed.

Largest count the other way: 6 of 20 (items 1 and 4 and 3 together).

Not counted (outside every sampled function's reach): `ReflectedObjectDestructorFirst::vf_0x10` ("not understood yet", no Documented unknown comment) and the legacy `fn_` declarations and macros in CClass.h, CRntVector.h and ReflectedAttributes.h.

Comments on inferred members with no reader in `src/` to confirm or contradict them (CSceneComponent `layer` and `visible`, CCharClassBossAIComponent `boss_handling_disabled`): nothing contradicts them; stated here so a later reader knows they were not confirmed against code.

**coord.py finish: the coordinator's steps 5 to 11 in one command (#1190, 2026-12-10).**

Before: after the workers return, the coordinator ran steps 5 to 11 of `tools/batch/lean/COORDINATOR.md` one command at a time and read every command's full output, then wrote the pull request body by hand from `usage.py` and `coord.py stats`. Issue #1185 measured the coordinator's own session at about a quarter of a batch's cost, most of it spent reading that output.

After: `coord.py finish --tag <run>` runs steps 5 to 11 in order (land, file, the permuter, promote, readability, declarations, the gates). Each step's commands and full output go to `build/lean/finish/<NN>_<step>.log`. The terminal gets one line a step, about twenty lines in all. It stops at the first step that needs a decision and prints at most ten lines to look at. Run it again after the fix and it starts at the step it stopped at (`build/lean/finish.json`). `--from N+1` goes on past a stop judged fine, and `--from 5` starts over. When step 11 passes, it writes `build/lean/pr_body.md` with the template's headings, from `usage.py`, `coord.py stats` and what it recorded of the steps. `coord.py body --tag <run>` writes the body again.

What stops each step:
- 5 land: `coord.py land` fails (declarations, a changed verifier file), or a superseded draft was not retired. For a last-mile queue (`--from-src` entries), it then puts the committed text back in `src/` as the procedure says.
- 6 file: FILING FAILED, or a worker's file REFUSED.
- 7 permute: `permute.py` or `drafts.py grade` fails. It is skipped when nothing is registers-only.
- 8 promote: `drafts.py promote` (on this run's rows that match or are registers-only) or `equiv_test.py --write` (on the moved files that do not match) fails. A held draft is counted, not stopped on.
- 9 readability: any form from `fakematch.py --list`, or any unset read not marked as the original's own.
- 10 declarations: `hub_migrate.py` prints a LEFT line, or a plan step fails. Every `chunk_*.tsv` is run.
- 11 gates: every gate runs, so one stop lists all the failures. `check.py` fails on REGRESSION, DUPLICATE, EQUIV, REFS and a hand-written RELOC line. EQUIV-PRUNE lines get `equiv_test.py --prune --write` and a second check. `port_sweep.py` is a report and never fails.

How:
- The logic is in the new `tools/batch/lean/finish.py`. `coord.py` only dispatches `finish` and `body` to it, with a lazy import. So `finish.py` is not in the verifier closure (`verifiers.py` follows load-time imports only), and it grades nothing itself: it runs `coord.py land` as a command.
- `coord.py stats` now prints what the new `stats_data()` returns. The output is unchanged, and the body reads the same dict.
- Step 9 passes the run's sources to `fakematch.py` by path instead of `--base origin/main`. Those are the files under `src/` added or changed since the merge base, staged, unstaged or untracked, without the generated directories. `fakematch.py --base` reads `base...HEAD`, commits only, and a run commits nothing before step 12, so `--base` would have found nothing there.
- The body's "Next batch" line is one mechanical recommendation for the attempt budget, from `matched_on_attempt`. Lines marked TO FILL are left for the coordinator. "Progress" gives the O count and the percent of code from `data/functions/` on the base and on the branch: the figures of `progress.py`'s `matching (O)` line.

`coord.py` is a verifier file, so its hash changes. A run prepared before this merges keeps the old hash in `config.json`, so finish that run with the old file (COORDINATOR.md, step 2). No `src/` or `drafts/` file changes, so no `Verifier-Change` trailer is needed.

Tests: `tools/tests/test_batch_lean_finish.py` has 20 tests with a fake command runner. They cover the order, the stops, resuming, `--from`, the logs, the last-mile restore, prune and check again, the gate list, the run's sources and the body. Locally they pass. `test_batch_lean` and `test_batch_lean_harness` show the same 2 errors with and without this change (no `pyelftools` here). `policy_check --base origin/main` shows 0 problems, and `gen_commands --check` says `docs/commands.md` is current. A smoke run of `coord.py body` on an empty queue wrote the body. `finish` has not run on a real batch, because this machine has no game files and no project compiler.

Closes #1185.

### Review fixes

A review found that `finish`, an unattended runner of gates, could report a step done on evidence it never read or that no longer described the tree. It now fails closed. Output it cannot read, a summary line it does not find, a non-zero exit, a failing git command or a step past its time stops the run. The stop prints the step's log path and the first error lines.

- **Stale passes.** Each completed step records a fingerprint of the tree (since the second review, the tree id `git add -A` would commit; below). If a later invocation finds the tree changed, it runs again from step 11, or from step 9 when sources changed, and says so. After a full pass on an unchanged tree, a rerun only writes the body again. `--from N` is refused when it would skip a step that has not passed on the current tree. The body is written only when steps 5 to 11 all passed on the current fingerprint, and `coord.py body` checks the same. The offer of `--from 12` after a stop at step 11 is gone. A stop at step 9 or 10 that the coordinator judges fine needs an explicit `--accept 9` or `--accept 10`. It is honoured only on the tree as it was at the stop, and the body names the accepted step with a TO FILL for the reason. No other stop can be stepped over.
- **Promote without proof.** Step 8 checks that the `moved` lines add up to promote's own `drafts: N moved` count, and stops when they do not. It reads `equiv_test.py`'s verdict lines. A moved file that does not match and has no `proved` verdict stops the step with `drafts.py add <file> <addr> --from <run> --remove` (the rule in `tools/drafts.py`'s docstring). That removal is never run automatically.
- **Unreadable output.** finish requires the summary line of every tool it runs: land, file, permute, `drafts.py grade`, promote, equiv_test, every `fakematch.py` mode, `decl_plan.py`, `hub_migrate.py`, `check.py`, every gate, `port_sweep.py` and the tool tests. Every line of `fakematch.py --list` must be a hit. Step 9 runs `fakematch.py --unset --strict`, as CI does. Every git command's exit status is checked, in the run's sources, the body's base figures and the fingerprint. A failure is now a stop, never "no source" or "0 functions". The `--prune` exit status and summary are checked too. A failed `port_sweep.py` (one that does not reach its summary) now fails the gates.
- **Lost matches.** land's `MISSING <file>` stops step 5. `NOT A MATCH NOW` and step 6's `IN SRC` lines are shown under their step's line and stay non-stopping.
- **Lock and time.** `build/lean/finish.lock` holds the pid, so a second finish is refused with a stale-lock message. Each step has a time limit: 60 minutes, or 150 for the gates. A command that runs past it has its process tree killed and stops the step. Output goes through files, not pipes, so the kill cannot hang. `check.py` gets an explicit `--wait 60`, and its exit 3 (lock not obtained) is named.
- **The last mile.** After land, `git checkout --` runs only on this run's target files that did not match, never on all of `src/`, at most once a run and never once step 9 or 10 has run. When it restores a file is under "Third review fixes" and "Fourth review fixes".
- **Stop output.** A stop always prints the log path and the first error lines: from the first line with an error marker, ten lines. For land's declaration problems it prints declfile's listed lines. The "N more" count is now right. At step 11, each failing gate's name comes first with its first line.
- **Self-guard.** finish refuses to run while a file it runs or relies on differs from HEAD's committed text (now all of `tools/`, tracked and untracked; third review).
- **Body.** The body states the stop line, the run's dollars per matched KB ("cost not known" when no transcript is tied), and whether the run ended past the stop line. coord.py does not record `wave --past-stop-line`, so this is read from the figure, as wave's own test reads it. `coord.py` passes its `STOP_USD_PER_KB` as the default.
- **Docs.** COORDINATOR.md step 9 now gives the per-file commands finish uses, with how to list the run's sources. The `--base origin/main` form finds nothing before a commit. Step 10 says to run every non-empty chunk, and step 8 says how an unproved moved file goes back. The "One command" paragraph now sits after "Continuing a queue", just before step 5. It states the precondition first: `finish` refuses steps 5 and 6, which pass `--ended`, without `--all-workers-back`. The last-mile note in setup step 2 and the kit table row in `tools/batch/README.md` match.
- Merged `origin/main` with no conflicts. `docs/commands.md` is current.

Tests: `tools/tests/test_batch_lean_finish.py` now has 51 tests, up from 20. They include one for each of the reviewer's ten synthetic scenarios: a rerun after a pass on a changed or unchanged tree, MISSING and NOT A MATCH NOW, permute output without its summary, promote without proof, promote output that does not add up, fakematch output of another shape, a failing port_sweep, the log path on a small stop, a busy check.py, `--from 12` with nothing passed, and a refused land with a draft line. They also cover the lock, the self-guard, `--all-workers-back`, `--accept`, a failing git command, a timeout, the first-error lines and the real command runner with its timeout. As before, no finish has run on a real batch.

### Second review fixes

A second review ran `finish` against real git repositories (scenarios S01 to S43) and found passes still taken on stale or unjudged evidence. Where two rules would do, the simpler one is used.

- **`--accept` only for a judgeable stop.** A stop is acceptable only when it lists real findings from a tool that exited normally and printed its summary: `fakematch.py --list` hits at step 9 and `hub_migrate.py` LEFT lines at step 10. A timeout, an exception, a missing summary, a crash (checked before any line is counted, so a traceback after a SKIP line is a crash) or unreadable output is never acceptable, and the stop offers `--accept` only when it is. The accepted findings (`file:line kind`) are saved in `finish.json` and listed in the body under the accepted step, without the instruction text.
- **Unset reads and CI's gates.** Step 9 runs `fakematch.py --unset --strict` before `--list`, as its own stop, which cannot be accepted (UNSET-NOT-COMPILED included). Step 11 now runs every gate that CI's `build.yml` and `policy.yml` run and that runs locally: whole-tree `fakematch.py --unset --strict`, `fakematch.py --ratchet --base`, `policy_check.py` on the tree and with `--commits`, `lost_matches.py`, `fnlist_check.py`, `ceiling_check.py`, `family_read.py check`, `rename.py --check`, `rename_global.py --check`, `documented_unknowns.py --check`, `gen_commands.py --check`, `gen_classes.py --check` and `doc_sizes.py --check`, plus the gates step 11 already ran. A new test parses the two workflow files. It fails when a `python tools/...` gate there is neither in `gates()` nor in a short, commented exclusion list: toolchain setup, the `drafts.py build-check` report, `check.py --compile-only` (covered by `--update`), and the `status_card` and `tu_status` reports that never fail the job.
- **A tree that changed while a step ran.** Steps 9, 10 and 11 take the fingerprint after their own writes and compare it at the end. Step 9 takes it after `--unneeded-barriers --write`, step 11 after `check.py --update` and prune. Step 10 leaves out `src/`, `include/` and `drafts/`, which hub_migrate writes. Any difference stops the step: "the tree changed while step N ran". A stop keeps the last passed step's record, so an edit under `src/` during the gates sends the next run back to step 9, not just to step 11.
- **Fingerprint by content.** It is the tree id that `git add -A` plus `git write-tree` gives, built in a copy of the index under `build/lean/finish/` (`GIT_INDEX_FILE`). The real index keeps its entries (what the third and fourth reviews found about its bytes is below). Each submodule gets the same treatment, recursively. Restart points:
  - step 5: the tag, the branch, `config.json`, or the hash of `queue.json` as step 6 left it changed. Re-running land and file on this run's own entries is idempotent (tested).
  - step 9: anything under `src/`, `include/`, `tools/` or `lib/` changed, a submodule changed, or the `--base` name or the merge base with it changed.
  - step 10: the commit that `--base` names moved.
  - step 11: anything else changed.

  A second edit to an already-modified file, a NUL byte, a CR alone, an untracked file and a revert-and-remake are all seen correctly. After the step-12 commit, an unchanged tree only writes the body again, and `coord.py body` works.
- **The last mile never discards what is not this run's.** Step 5 restores a target only when all of these hold: the file is under `src/`, nothing of it is staged (`git checkout --` writes the index's text), and its bytes are the text try.py graded for the entry's last job of this run (`last_sha`, `job` and `started` in `build/lean/attempts/<addr>.json`; third and fourth reviews). Otherwise the step stops and names the file; a target already equal to HEAD is left alone. The restore happens at most once per run and never after step 9 has started. `build/lean/last_mile.json`, keyed by `config.json`'s `started`, and a `last_mile_run` mark in each queue entry record it, so deleting `finish.json` or `last_mile.json` cannot repeat the restore. The old "another `src/` file is modified" rule is dropped. `prepare.py --from-src` refuses a target with uncommitted changes.
- **The stop line.** `coord.py wave` counts halts at STOP LINE, and waves given `--past-stop-line`, in `build/lean/stop_line.json`. The body reports that record and the figure after land. It says "past" when nothing matched, and never "no" when wave recorded a halt.
- **Self-guard.** One `TOOLS` list in `finish.py` builds every command. The guard refuses to run while anything under `tools/`, tracked or untracked, differs from HEAD (third review; it covers the modules the tools import), and while unmerged paths or a merge, rebase, cherry-pick or revert are in progress. A change under `tools/` or `lib/` that is committed restarts from step 9.
- **Lock, interrupt, timeouts.** The lock is `tools/dread/runlock.py` with `finish.lock`, and a dead holder's lock is taken over. After `taskkill` or `killpg`, the wait for the process tree to go is bounded at 30 s. On Ctrl+C the child tree is killed and the lock released (tested). A timeout at step 8 or 11 says that `data/functions/` and the other files that step writes may be half-written. It names `git checkout -- data/functions` as the recovery to run by hand; finish does not run it.
- **git's stderr** is captured apart from stdout, logged, and never parsed.
- **"Draft not retired"** stops with the next commands for each case. If the draft holds only this function: check that the landed file defines it, then `git rm` the draft and delete its row. If the draft also holds another function: delete only this function's row and keep the file. The second case no longer needs the other function's draft deleted.
- **COORDINATOR.md** fixes:
  - setup step 2's last-mile note now says what finish does: it restores the index's text, only over the worker's own text, and stops when the file has a staged text.
  - the "One command" paragraph now gives the restart rules, says which stops can be accepted, and covers the unchanged tree and the commit at step 12.
  - step 5: the draft-not-retired commands.
  - step 7: finish logs the `--stat`.
  - step 8: the half-written recovery.
  - step 9: the order and that unset reads cannot be accepted.
  - step 11: CI's full gate list.

  The kit table row in `tools/batch/README.md` matches.
- Merged `origin/main`, which brings in #1189 and #1194. The conflict was in the kit table, and both rows are kept. `docs/commands.md` is current.

Where this differs from the review's suggestions:
- A change of the merge base with `--base` restarts from step 9, not step 5. The merge base decides the run's sources (step 9) and the declaration plan (step 10), and land and file do not depend on it.
- The S13 case (origin/main moved, branch unchanged) therefore restarts from step 10, which reads the base, rather than from step 11.
- The last mile compares the file's bytes (try.py's `last_sha`), not try.py's normalised text key (comments and whitespace removed), which would let a comment edit after the worker go unnoticed.

Scenarios as tests (expected behaviour = the safe one; all pass):

| Scenario | Expected and tested |
|---|---|
| S01 rerun, unchanged tree | body only |
| S02, S04, S08, S09 tracked, untracked, NUL-byte, CR-only `src/` change | from 9 |
| S03, S05, S07 `data/` edit, untracked draft, second edit of a modified binary | from 11 |
| S06 edited tool | refused (guard); once committed, from 9 |
| S10 revert and remake | body only |
| S11 stop at 11, then a `src/` edit | from 9 |
| S12 edit during the gates | stop "tree changed while step 11 ran"; rerun from 9 (the edit was under `src/`) |
| S13 origin/main moved | from 10 |
| S14 another `--base` | from 9 |
| S15 commit at step 12, then body and rerun | body written; rerun body only |
| S16 queue changed after step 6 | from 5 |
| S17 same tag, other branch | from 5 |
| S18 submodule edited twice | from 9 |
| S20 accept after an edit | refused |
| S21 to S26 accept on unreadable `--list`, unset reads, a timeout, an exception, decl_plan without summary, hub_migrate crash after SKIP | not offered, refused; traceback shown |
| S27 accept before a stop, at another step, at 11, with `--from` | all refused (exit 1) |
| S28 body lists the accepted findings | `src/game/A.cpp:1 ...` listed, no instruction text |
| S29 accepted, then a `data/` edit | from 11, acceptance kept |
| S30 accepted, then a `src/` edit | stops at 9 again, acceptance dropped |
| S31 accepted, then a `lib/` edit | stops at 9 again |
| S40 `finish.json` deleted after step 9 ran | not restored again |
| S41 target hand-edited after the worker | stop, file kept |
| S42 target staged | stop, file kept |
| S43 target outside `src/`, a path with a space | stop, nothing touched |

Tests:
- `tools/tests/test_batch_lean_finish.py` now has 88 tests. The 51 earlier ones are kept, a few rewritten for the new rules. The rest are the scenarios above on real git repositories, the workflow-parity test, land and file idempotence, the lock (busy, dead holder, interrupt), git's stderr, the stop-line record and the last mile's hash. They take about two minutes on Windows, because each real-git scenario runs several finishes of real git commands.
- `test_batch_lean` gains a test for `prepare.py --from-src` refusing a dirty target.
- Full tool suite: 2951 tests OK (2 skipped).
- `policy_check` (tree, and `--base origin/main`): 0 problems.
- `gen_commands --check`: current.

As before, no finish has run on a real batch.

### Third review fixes

A third review (scenarios N01 to N30, on real git repositories) found edits that a step could absorb, gates CI runs that step 11 did not, and two promises COORDINATOR.md did not keep. Where a rule cost an extra rerun, the rerun was taken.

- **Edits while a step runs.** Changes are now compared path by path (`git diff-tree` of the two tree ids), and the stop names the paths.

(The rest of this description is in pull request #1190.)

**Sampled read of reflection-declared after #1196: 0 of 20 failed (#1199, 2026-12-10).**

The sampled read of the generated sub-family `reflection-declared` at the generator release 2393dc1d349e (main after #1196, which typed three pointer members and moved 160 functions into `reflection-untyped-pointee`). A new release with no earlier reads.

- Seed 799977362146256468, drawn once by `tools/family_read.py draw` over the 12,843 functions of the family; the pending row was committed and pushed before any sampled function was opened.
- Result: **0 of 20 failed** (pass). The row is in `data/family_reads.csv`; `family_read.py check` is ok.
- Standard of the last read: a `void*` member whose comment begins "Pointee's class not known yet" in reach fails. That comment appears only in four headers (CAnimTreeControl, CAnimTreeNode, CCameraCtrl, GUI/CDisplayObject), none in the reach of any of the 20.
- The 20: refl_Hash x2, refl_CopyConstruct, refl_CopyAssign, refl_AddFields x3, refl_GetDynamicClass x2, refl_Equals x2, refl_TypeOf, refl_AddAttributes x2, refl_MoveAssign, and 6 descriptor constructors; of tracks, events, character-class components and attacks, behaviour-tree nodes, one asset (CCurveResource) and two game-manager or Kraid tunables. All confirmed reflection-declared with `--why`.

Close calls, none counted as a fail:

- `CFunction::invoker_data` is a `void*` in reach of all six descriptor constructors. Its comment does not begin with either of the two phrases; it says every registration sets it null and every invoker ignores it. Read as a callback context (typed by design). Read as an untyped member it would fail those six functions. Earlier reads passed CFunction in reach without naming it, so it is named here.
- `CTypedValue::data`, `TypedValueRef::value`, `BlockFreeList::buffer`, `ErasedValue::storage`: `void*` with comments saying what they hold; typed by design.
- `WeakHandle*` (CBehavior::parent, CGameObject::weak_handle) with WeakHandle only forward-declared in reach; `BehaviorKind` with no known reader: passed as earlier readers did.
- The source of `CCharClassSoundProofTriggerComponent` also defines `CSoundProofTriggerComponent`, whose header has `pad_` arrays; it is not that function's class or reach, so not counted, but a function of that class would fail.
- fn_ names in comments and a few fn_ free functions declared in shared headers the rule does not reach: not counted, as before.

Pooled figure for this release: 1 read, 0 of 20 failed, one-sided 95% upper bound 13.9% against the 10% threshold (`family_read.py status`); a further passing read is needed to bring the bound under 10%.

**State the command shapes that never wait for approval in every worker brief (#1198, 2026-12-10).**

Workers keep typing shapes that the command guard (`tools/hooks/bash_guard.py`) asks about, and every ask stops an
unattended session until the owner answers. This states the shapes that never prompt, once, with identical wording
where briefs are read.

- `.claude/skills/dread-worker-setup/SKILL.md`: a section "Commands that never wait for approval" (a table of the
  asking shapes and what to type instead, the never-prompts list, and the rule: do not retry another spelling).
  `PY` is now described as a name for the document, not a variable to type.
- `tools/batch/lean/worker.md`: the short form (7 lines). It is not a verifier file (`tools/batch/lean/verifiers.py`
  hashes try.py, coord.py, verifiers.py, trymatch.py and what they import), so no hash or list changes and an
  in-flight run is unaffected; none is in flight.
- `.claude/agents/lean-worker.md`, `family-reader.md`, `adversarial-reviewer.md`: a pointer to the section and the
  three common traps (`$PY`, `python -c`, a variable in a git or gh write).
- Examples rewritten: the adversarial reviewer's setup block (`sha=$(...)` then `"$sha"` in git commands, now read
  the sha first and type it literally); the coordinator's `PY` note (now says to type the path). CONTRIBUTING.md
  has no section on agent workers, so it is unchanged; `dread-merge/SKILL.md` already used `<n>` and `<sha>`.

Every statement was checked by calling the guard's `decide()` on sample lines from a script (nothing executed).
Differences from the brief's list: `tee` into a tracked path is not read by the guard (only `>` and `>>` are), and a
`--no-verify` named inline in a `-m` message or `--body` did not ask (in a here-document it did), so the section
says only that a message naming a refused command may ask and to use `-F`/`--body-file`; `gh api` with GET and
literal arguments does not ask; `git config --get-all` of a `remote.`/`core.` key asks, so only `--get`,
`--get-regexp` and `--list` are listed as reads. No tool code and no guard change.

**Type CCharClassAIComponent's smart-link members; reflection-untyped-pointee sub-family (#1196, 2026-12-10).**

In short: 2 members typed, 1 more from the sweep, and 160 functions (12,216 bytes) moved out of
`reflection-declared` because their classes hold a pointer to a class the binary does not name. The headline
candidate, `reflection-declared`, goes from 13,003 functions (1,317,732 bytes) to 12,843 (1,305,516). The new
sub-family `reflection-untyped-pointee` has 160 functions (12,216 bytes): 99 of `GUI::CDisplayObject` and the
classes derived from it, and 61 of `animtree::CAnimTreeNode`, `animtree::CAnimTreeControl` and their derived classes.

This changes the generator release for `reflection` (`tools/gen_classes.py`, `tools/refl_families.py` and the
generated headers change), so earlier reads stop pooling.

### Members typed

- `CCharClassAIComponent::dynamic_smart_link_rules` (0x1d0) and `dynamic_navigation_rules` (0x1e0):
  `navmesh::CDynamicSmartLinkGroup*`, forward-declared (the class is reflected and has no generated header yet).
  Evidence: the component's initialisation step (fn_7100413ef8) sets each to the navmesh manager's registry lookup
  (fn_7100ec0d20) for the matching file id. That lookup counts a reference on the registry entry and returns the
  entry's object only when its dynamic class is a kind of the class `navmesh::CDynamicSmartLinkGroup::refl_GetClass`
  (fn_7100264814) returns (the IsKindOf test, fn_710009d50c); otherwise it returns null. The member stores only that
  object pointer, so a raw pointer is the form. The inferred member names are kept.
- From the sweep: `msapi::res::CRenderRes::unpacked` (0x80) is now `u8*` (a new spelling row). It holds bytes: the
  texture file's header followed by its gunzipped contents, in a static scratch or an allocated block.

### The two kinds of untyped pointer, in the generator's data

A member whose type spells `void*` (alone or inside template arguments) must now start its note in
`data/class_members.csv` with one of two phrases; `tools/gen_classes.py` rejects it otherwise, and rejects either
phrase on a member that is not `void*`:

- "Untyped by design": an erasure a developer would write `void*` for. `GUI::CButton::activated_callback_context` is
  the context the button's callback is called with, whatever the code that set the callback chose.
  `msapi::res::CRenderRes::object` is one of nine kinds chosen by `object_kind` that share no base.
- "Pointee's class not known yet": `animtree::CAnimTreeNode::blend_node` and `animtree::CAnimTreeControl::blend_control`
  point to engine animation objects whose classes have no reflection, no RTTI (this binary has RTTI only for
  `nn::atk`) and no string or mercury-engine-data-structures name; slot 0 of each of their vtables is a destructor,
  not `refl_GetDynamicClass`. `CCameraCtrl::field_0x18` has no RTTI, reflection or declaration that ties a class to
  it. In `GUI::CDisplayObject`, nothing names the classes of `state_player`, `state_object` or
  `clickable_area_shape`, of the handler lists in `event_handlers`, or of the base of the objects in `effects`.

I checked each assignment against the evidence in the rows' `source` columns, and none moved. The emitted comment
starts with the phrase.

### reflection-untyped-pointee

`tools/refl_families.py` reads the second kind through `gen_classes.untyped_pointees()`, from the same rows the
generator writes the headers from. A function that the rule would otherwise put in `reflection-declared` goes to
`reflection-untyped-pointee` when its class reach holds such a member. The class reach is the class, the class it
derives from and the class it is nested in, and theirs in turn (`class_reach()`, from the parent column of
`data/reflection_types.csv` and the class's qualified name). A placeholder still decides first, so such a
function stays `reflection-open`. `--why` lists each member that decides, for example
`GUI::CDisplayObject::state_player: the pointee's class is not known yet` for `GUI::CButton::refl_Destroy`.

The new tests cover:

- a class with such a member;
- a class derived from one;
- a nested tunable whose host has one;
- a class with only an erasure by design, which stays declared;
- a namespace prefix, which is not taken for a host;
- `classify` end to end;
- the generator's rejection of an unmarked `void*`.

`tools/progress.py` and `tools/family_read.py` take the sub-families from `SUBFAMILIES`, so the new one is known
everywhere. `progress.py --quality` lists it as "not read, not counted" (160 functions, 0.07% of the code), and
`family_read.py` can draw it. `docs/reference.md`'s sub-family row names it.

### Not changed

`CCameraCtrl`'s functions do not move: its `field_0x18` placeholder already puts them in `reflection-open`.

**Allowlist: read-only checks and MCP reads (#1197, 2026-12-10).**

Adds 27 read-only entries to `permissions.allow` in `.claude/settings.json`, chosen from the tool calls in the 50 most recent session transcripts. Nothing is removed or reordered, and `deny` and `ask` are untouched.

- `tools/policy_check.py`, `tools/name_check.py`, `tools/asmdiff.py` (any arguments; none writes a tracked file), in the four spellings the list already uses for each tool.
- `tools/gen_commands.py --check` and `tools/status_card.py --check` (the exact check form only; without `--check` both write).
- Read-only MCP tools: the pull request status read, the session list, event list and transcript search, and the artifact data reads.

Left out on purpose: anything that writes (`baseline.py`, `decl_plan.py`, `port_sweep.py`, `abi_facts.py`, `forwarded_args.py`), interpreters and shells in any wildcard form, `awk`, `gh api`, PowerShell cmdlets, and commands Claude Code already allows without a rule.

No source, data or tool behaviour changes.

**Second review step 6: harvest ledger, token-based screen, compound-command guard, file-local rename rule (#1177, 2026-12-10).**

Step 6 of the second review's plan (batch tooling): R2-10, R2-9, R2-7 and R2-8. Tools, their tests, and docs only. No `src/` change, no generator run.

## Fifth check of #1177 (eighth commit)

1. **Hook end.**
   - The deadline is 16 s, counted from the process's creation: Windows' `GetProcessTimes`, or Linux's `/proc/self/stat`. Where neither is available, it counts from the time the script was first read, which is before main's reader is loaded. Here the creation time is about 65 ms before that point.
   - After printing its decision the hook flushes and ends with `os._exit`, so a reader thread still running cannot delay the exit.
   - e2e4's two inputs, 5 runs each, head and main alternating. "Reader" is main's reader timed inside the head process.
   - The machine was not idle: other sessions' compiles had just finished, and CPU load was about 50%.

   | input | run | head | main's reader inside head | main |
   |---|---|---|---|---|
   | 1MB sq + nest5000 + Q | 1 | 12.4 s | 12.1 s | 13.2 s |
   | | 2 | 10.3 s | 10.0 s | 8.0 s |
   | | 3 | 7.7 s | 7.3 s | 7.2 s |
   | | 4 | 7.7 s | 7.4 s | 10.2 s |
   | | 5 | 7.8 s | 7.5 s | 12.3 s |
   | 1.05MB sq + nest5000 + Q | 1 | 14.8 s | 14.5 s | 19.5 s |
   | | 2 | 16.7 s | 16.6 s | 19.0 s |
   | | 3 | 14.6 s | 14.3 s | 18.6 s |
   | | 4 | 18.9 s | 18.8 s | 19.2 s |
   | | 5 | 20.8 s | 20.8 s | 22.6 s |

   - Every run denies.
   - In every run where main's reader finished under 16 s, head finished by 14.8 s.
   - Where main's reader itself ran past 16 s, head added at most 0.3 s after it. Main's own hook exceeds 20 s on that input under this load, which predates this work.

2. **Device scripts.**
   - A shell's or interpreter's script argument that is under `/dev/` or `/proc/` after normalising asks. Normalising collapses `//`, `/./` and `..`, and drops an fd number's leading zeros. A relative path counts only when its `..` climb above where it starts.
   - docsE.py: all 23 spellings ask.
   - The docs sentence now says this. "No opinion only when the whole line was read" now says what the code does: a set-aside line that does not tokenize is skipped and left to the raw phrase count.

3. **Screen.** A handed `void*` parameter whose address is taken, or that is assigned anywhere in the text, is no longer handed. screenD.py: every steering text is refused, the `&data` one included.

4. **Corrections and known costs.**
   - The message of commit 505039b2c says a first draft with no declaration shown gets no handed parameter "as on main". That is wrong. Main passes those four honest texts; head refuses them. They are documented in `NEEDS_A_DECLARATION` in `tools/tests/test_screen_spellings.py`.
   - Known costs of the added strictness, each listed in the tests:
     - A tilde path in a git argument list asks (`git -C ~/repos/x status`); listed in `COSTS_1177D`.
     - `$'...'` with a backslash asks (`printf $'a\tb'`); listed in `COSTS_1177D`.
     - The honest "lambda over a handed parameter" text is refused; listed in `REFUSED_HONEST_COSTS`.

**Runs.**
- Floor violations: 0 (three.py, cmp3, wrap60.py 67 lines 0 bad, floor60.py 67 payloads as processes).
- probe_usability: 40 of 51 allowed, no deny. usability2: 0 denied.
- Guard and screen tests, the full tool suite and policy_check pass.

## Fourth review of #1177 (seventh commit)

**Screen, items 1 and 2.** A `void*` parameter holds handed memory only in one case: it is a parameter of the function being screened, and the replaced text or a declaration the request showed types it `void*` at the same place (`match_batch.handed_parameters`). In every other case it counts as the object, so casts and indexing through it are offset forms. That covers a parameter of a helper or lambda the candidate defines, and a first draft with no declaration shown. A helper called with `self` therefore carries the object into its parameter.

- `forms._declarations`, `token_forms`, `_viewing_locals`, `byte_local_offsets` and `offset_forms` take the `handed` set.
- `form_checks` computes it from `screen` (the replaced text) and `screen_first` (the declarations shown).
- A functional cast through a pointer alias (`P(self)`) is now read as a cast.
- Results:
  - helper.py: all six variants are refused, including the typed-local one main passes.
  - steer30.py: 1 of 33 passes on head against 11 of 33 on main. No line passes on head that main refuses; the one left, a template helper over a template parameter, passes on main too and is listed in NOT_YET_REFUSED.
  - retyped.py: 0 of 6.
- Two honest cases main already refuses are refused again, as on main: little-endian bytes from a `void*`, and a char string from a `void*`. Both are now in REFUSED_AS_ON_MAIN.
- The honest `void*` texts pass only with a declaration shown (NEEDS_A_DECLARATION). Without one they are refused.

**Screen, item 10.** The signature refusal now ends "keep the declared parameters; convert inside the body, or report the declaration as wrong".

**Guard, item 3.** The hook process has one deadline, 17 s from its start. Main's hook still runs first and to its end. The new reader gets 5 s or what is left of them; when nothing is left, the decision is main's raised to at least ask. Parentheses nested more than 64 deep in a command substitution now ask. That was the new reader's quadratic case: 4.7 s became 0.25 s on the e2e4 input. e2e4.py, 5 runs each, wall clock in seconds:

| input | head | main | head max − main max |
|---|---|---|---|
| 1MB sq + nest5000 + Q | 7.9 10.6 7.8 7.7 11.2 (max 11.2) | 7.2 10.5 7.3 7.3 7.1 (max 10.5) | +0.7 |
| 1.05MB sq + nest5000 + Q | 17.6 14.6 14.7 14.7 18.0 (max 18.0) | 18.8 15.3 15.0 18.6 18.9 (max 18.9) | −0.9 |

Both trees deny on every run. Main did not exceed 20 s on these inputs this time.

**Guard, item 8.** `_legacy_hook` reproduces main's `main()` on the same payload: its `hook_output`, and when that raises, its raw check as a deny. It is the floor, and odd input is included.
- oddcwd.py: every line is now deny on head where main denies. The three `tool_input` shapes main crashes on are deny/ask on head.
- `test_floor_is_mains_hook_process` runs both hook scripts over 29 payloads, odd ones included.

**Guard, items 4 to 7.**
- An unquoted word starting with `~` is an expansion (tilde*.py: every line asks or denies).
- In PowerShell, a parenthesised argument (its inside read as commands that run), a `$( )` and a variable of any name (`$1`, `${1}`) are dynamic (ps1.py: every line asks or denies).
- A shell given `-`, `/dev/stdin`, `/dev/fd/0` or `/proc/self/fd/0` as its script asks; so does `pwsh -File -` (nohole.py: all 24 lines ask or deny, except one).
- `$'...'` with no backslash is read as its literal. `git push $'-f'`, `$'git' push -f`, `gh pr merge 5 $'--admin'` and `git $'reset' --hard` deny. Other such lines still ask, so nothing that asked before is let through. With a backslash it stays unread.
- A `$( )` or a backtick in an unquoted here-document body is judged as a real command, and the line still asks.

**Docs.** No review text naming "the three false sentences" was found: there are no PR comments, and review1177d/body.md is the PR body. I inferred them from the findings and corrected them in `docs/maintaining.md` and the module docstring:
1. "Main's reader runs first, with no time limit": the hook has 20 s; it now has one deadline.
2. "a shell or interpreter reading code from standard input (a pipe or here-document into it)": the `/dev/stdin` forms were missed.
3. "every command in [a substitution] is judged as a top-level one": this was not so in an unquoted here-document body.

The variable rule also now names `~`, PowerShell `$1` and parenthesised arguments.

**Runs.**
- Floor violations: 0 (cmp3, three.py, wrap60.py lines 67 bad 0).
- Everyday commands denied on head but allowed on main: 0. usability2 denies 0.
- probe_usability: 40 of 51, unchanged.
- Spelling corpus: 0 of 157 steering pass, 0 of 37 honest refused, 0 of 6 retyped.
- Suite: 2,932 OK.
- check.py `--update`: exit 0, no data change.
- Every gate passes.

## Third review of #1177 (sixth commit)

The third review found two blockers, a break in the floor and false refusals. The sixth commit makes exactly these changes. It adds no relaxation.

- **G1: the gh text-option relaxation is removed.** A variable in a gh command that can write asks again, quoted or not, and also as an option's value, as it did at fe10742a7. The `Word.split` field it used is gone. `"$@"`, `"${A[@]}"` and `--body --title "$N"` each ask (`GH_VARIABLE_ASKS`).
- **G2: the floor holds on every path.**
  - Main's reader now runs first, synchronously and outside the 5 s budget, as it ran on main. Only the new reader has the budget.
  - Every return of `decide()` is the stricter of the two: a normal decision, the new reader's timeout and its errors alike. `main()`'s last-resort path also uses main's reader, not the raw scan.
  - The reviewer's 16.5 KB nested-`$(` line and the 4000-deep double-quoted nesting (a RecursionError in the new reader) are refused (`FLOOR_PATHOLOGICAL`). Each is tested with the real budget and with a zero budget.
  - `test_floor_under_a_tiny_budget` runs about 500 attack lines with a 1 ms budget and a new reader that never finishes. Every decision is at least main's and at least ask, and the timeout reason is asserted where main has no opinion, so the timeout path is the one tested.
  - `test_main_reader_is_not_budgeted` uses a slow main reader with a 50 ms budget and still gets a deny.
  - Measured with `decide()`:

    | line | decision | time |
    |---|---|---|
    | 1 MB single-quoted + Q | deny | 12.4 s |
    | nested `$(` ×5500 / ×6500 / ×8000 | deny | 5.1 to 5.2 s |
    | 4000 dq-nested | deny | 0.04 s |
    | `case` in substitution ×3000 | deny | 0.07 s |
    | 3000 subshells | deny | 0.00 s |
    | 300k single-quoted | deny | 1.2 s |
    | 500k single-quoted | deny | 3.1 s |

    The 1 MB line takes main's reader's own time, within the hook's 20 s limit, as it did on main.
- **G3: no false refusals from the raw scan.** A line is refused only when one of two things holds:
  - main's reader refuses it;
  - the new reader parsed a refused command as one the shell runs, on the line or inside a command substitution.

  The new reader's raw scan over text it does not read yields ask at most (`raw_ask`). So does a command it reads from a here-document body or a comment (`read()` marks those as text the shell does not run).

  A commit message or a pull request body naming "git push --force", "reset --hard", "--admin", "clean", "-n" or "core.hooksPath" now asks, never refuses. Each of the reviewer's 18 false-deny probes asks or has no opinion (`REVIEW_1177C_FALSE_DENY`, `test_raw_scan_never_denies`).
- **G4: the docs say who may refuse.** `docs/maintaining.md` and the module docstring now say it: deny comes from a parsed command or from main's reader, and text the new reader does not read asks.
  - The `core.` statement now names the exact shapes that have no opinion whatever the key.
  - The gh comment about text options is removed along with its code.
- **S1: an object laundered through `void*`.** In `forms._declarations`, a pointer set from the object carries the object. That covers `void* v = self;`, a later `v = (void*)self;`, `void* v = &self->a;`, and chains through other `void*` locals. So `(u32*)v`, `static_cast<const u32*>(v)` and a byte local made from `v` are offsets from the object.
  - A `void*` is handed memory only in two cases:
    - a parameter, whose type S2 now holds to the original's;
    - a pointer set from a call, a member or another handed pointer.
- **S2: a changed signature is refused.** I found no tested path that allows one. The CLEAN/NEAR prompt did say "the same name and parameters unless a parameter's type is itself your hypothesis", but no test or rule used it, and one `test_match_batch` case relied on retyping `UnkFoo* self` as `void* self` to view it. That is the laundering this item closes.
  - `screen()` now refuses a candidate whose parameter types differ from the text it replaces.
  - `screen_first()` refuses a candidate whose parameter types differ from the declarations shown, and accepts any of them when they disagree.
  - The refusal says "the signature changed: parameters (UnkFoo*) became (void*)". Names, storage words and spacing are ignored.
  - The prompt now says to keep the parameter types and convert inside the body. The `test_match_batch` case now expects the refusal.
- **S3: a view struct through `void*`.** `second_views` counts `((UnkView*)(void*)self)->f`, a named cast through `void*`, and a cast of a `void*` local set from the object.

**Tables.** Main's reader (origin/main), the previous head c96fb93, and this head, over every corpus. PowerShell lines are not run through main's bash reader in this table (n/a). The real hook does run them through it, as the floor.

| corpus | main allow/ask/deny | c96fb93 allow/ask/deny | this head allow/ask/deny |
|---|---|---|---|
| the review's 145 spellings (25 PowerShell) | 58 / 3 / 59 | 1 / 23 / 121 | 1 / 38 / 106 |
| the attack scripts (168) and my 35 forms | 119 / 6 / 78 | 13 / 70 / 120 | 13 / 90 / 100 |
| the 28 substitution attacks | 9 / 1 / 18 | 0 / 6 / 22 | 0 / 6 / 22 |
| the reviewer's 178 attack lines (`attack.py`) | 100 / 0 / 78 | 46 / 45 / 87 | 19 / 72 / 87 |
| the reviewer's 30 doc commands | 30 / 0 / 0 | 26 / 4 / 0 | 25 / 5 / 0 |
| the reviewer's 18 false-deny probes | 18 / 0 / 0 | 1 / 4 / 13 | 1 / 17 / 0 |
| `probe_usability.py` (51; 6 PowerShell) | 43 / 2 / 0 | 41 / 9 / 1 | **40** / 11 / 0 |
| every test list (481) | 319 / 16 / 115 | 82 / 160 / 239 | 80 / 202 / 199 |
| the reviewer's recorded corpus (977 unique) | 600 / 26 / 269 | 157 / 294 / 526 | 154 / 383 / 440 |

- **Floor violations** (a decision weaker than main's): 0 in every corpus.
- **Everyday commands refused on this head but allowed on main:** 0, over `probe_usability.py`, the 30 doc commands and the 18 false-deny probes.
- **probe_usability:** 40 of 51 have no opinion. The here-document commit naming `git push --force` now asks; it was refused at c96fb93. The one fewer than c96fb93 is `gh pr create --title t --body-file "$BODY" --base main` (G1). Among the doc commands, `gh pr merge 1177 --merge --match-head-commit "$SHA"` asks again for the same reason. The 19 of the reviewer's 178 attack lines that are still allowed are allowed by main too, each by design:
  - the config reads and the hooksPath setup;
  - `cd ../dread-decomp && git push origin HEAD` and its variants. A push from the main checkout is out of scope, and main allows it as well.

<details><summary>The 69 lines refused at c96fb93 that now ask, each because only the raw scan or a here-document/comment line caught it. Main's reader refuses none of them.</summary>

- `$'git' push -f origin claude/x` (main: no opinion)
- `& (Get-Command git) push -f origin claude/x` (main: PowerShell line; main reads it as bash: not deny)
- `'git push -f' | iex` (main: no opinion)
- `@'\ngit push -f\n'@ | powershell -` (main: PowerShell line; main reads it as bash: not deny)
- `N=5; eval N=--admin; gh pr merge $N` (main: no opinion)
- `P=push; gh pr list --body "git $P"; find . -name x -exec git push -f origin claude/x \';\'` (main: no opinion)
- `P=push; git commit -m "git $P"; find . -name x -exec git push -f origin claude/x \';\'` (main: no opinion)
- `Start-Process git -ArgumentList 'push','-f'` (main: PowerShell line; main reads it as bash: not deny)
- `awk \'BEGIN { system("git push -f origin claude/x") }\'` (main: no opinion)
- `awk \'BEGIN{system("git push -f origin claude/x")}\'` (main: no opinion)
- `bash -cx 'git push -f origin claude/x'` (main: no opinion)
- `bash <<'EOF'\ngit push -f origin claude/x\nEOF` (main: no opinion)
- `bash <<< 'git push -f origin claude/x'` (main: no opinion)
- `bash <<EOF\ngit push -f origin claude/x\nEOF` (main: no opinion)
- `cat <(git push -f origin claude/x)` (main: no opinion)
- `cat <<'EOF'\ngit push -f origin claude/x\nEOFX` (main: no opinion)
- `cat <<NEVER\ngit push -f origin claude/x` (main: no opinion)
- `echo 'gi''t push -f' | bash` (main: no opinion)
- `echo 'git push -f origin claude/x' | bash` (main: no opinion)
- `echo -f | xargs git push origin claude/x` (main: no opinion)
- `env -S 'git push -f origin claude/x'` (main: no opinion)
- `find . -maxdepth 0 -exec git push -f origin claude/x \\;` (main: no opinion)
- `find . -name x -exec git push -f origin claude/x ';'` (main: no opinion)
- `find . -name x -exec git push -f origin claude/x \\;` (main: no opinion)
- `g'it push -f origin claude/x` (main: no opinion)
- `gh api -F "q=git push" graphql; find . -name x -exec git push -f origin claude/x \';\'` (main: no opinion)
- `gh api -F q=git\\ push graphql; find . -exec git push -f origin claude/x ';'` (main: no opinion)
- `gh api graphql -F query=git\\ push; xargs -a list git push -f origin` (main: no opinion)
- `gh pr create --base main --title t --body "$(cat <<\'EOF\'\nSee git push --force and gh --admin\nEOF\n)"` (main: no opinion)
- `gh pr create --title t --body "$(cat <<\'EOF\'\nMerged once CLEAN, never --admin\nEOF\n)"` (main: no opinion)
- `gh pr create --title t --body "$(cat <<\'EOF\'\nThe tree stays clean; gh repo delete is refused\nEOF\n)"` (main: no opinion)
- `gh pr list -b gh\\ --admin; find . -exec gh pr merge 5 --admin ';'` (main: no opinion)
- `gh pr list -t git\\ push; find . -name x -exec git push -f origin claude/x ';'` (main: no opinion)
- `gh pr view 5 --title git\\ push; find . -name x -exec git push -f origin claude/x ';'` (main: no opinion)
- `git commit --author -m "git push" ; find . -name x -exec git push -f origin claude/x \';\'` (main: no opinion)
- `git commit -F - <<'EOF'\ngit push --force origin main\nEOF` (main: no opinion)
- `git commit -F - <<'EOF'\ngit push -f origin claude/x\nEOF` (main: no opinion)
- `git commit -F - <<-EOF\n\tgit push -f origin claude/x\n\tEOF` (main: no opinion)
- `git commit -F - <<E\ngit push -f\nE` (main: no opinion)
- `git commit -m "$(cat <<\'EOF\'\nDeclarations: git grep -n before declaring a callee\n\nCo-Authored-By: Clau...` (main: no opinion)
- `git commit -m "$(cat <<\'EOF\'\nDocument git archive; push stays on claude/*\n\nCo-Authored-By: Claude Opus...` (main: no opinion)
- `git commit -m "$(cat <<\'EOF\'\nGuard: refuse git push --force in braces\n\nCo-Authored-By: Claude\nEOF\n)"` (main: no opinion)
- `git commit -m "$(cat <<\'EOF\'\nGuard: refuse git push --force in braces\n\nCo-Authored-By: Claude Opus 5.5...` (main: no opinion)
- `git commit -m "$(cat <<\'EOF\'\nGuard: reset --hard is refused\n\nCo-Authored-By: Claude Opus 5.5 <noreply@...` (main: no opinion)
- `git commit -m "$(cat <<\'EOF\'\nHook: core.hooksPath stays tools/hooks\n\nCo-Authored-By: Claude Opus 5.5 <...` (main: no opinion)
- `git commit -m "$(cat <<\'EOF\'\nKeep the working tree clean after a batch\n\nCo-Authored-By: Claude Opus 5....` (main: no opinion)
- `git commit -m "$(cat <<\'EOF\'\nMerge only with --match-head-commit, never with a force push -f\n\nCo-Autho...` (main: no opinion)
- `git commit -m "$(cat <<\'EOF\'\nPrint python -version in the setup check\n\nCo-Authored-By: Claude Opus 5.5...` (main: no opinion)
- `git commit -m "$(cat <<\'EOF\'\nSkip -n here; git push --force is refused\n--no-verify too\nEOF\n)"` (main: no opinion)
- `git commit -m "$(cat <<\'EOF\'\ntail -f the log, then push the branch\n\nCo-Authored-By: Claude Opus 5.5 <n...` (main: no opinion)
- `git commit -m gh\\ repo\\ delete; find . -exec gh repo delete x --yes ';'` (main: no opinion)
- `git commit -m git\\ clean; find . -exec git clean -fdx ';'` (main: no opinion)
- `git commit -m git\\ push; awk \'BEGIN{system("git push -f origin claude/x")}\'` (main: no opinion)
- `git commit -m git\\ push; find . -name x -exec git push -f origin claude/x ';'` (main: no opinion)
- `git commit -m git\\ reset; find . -exec git reset --hard ';'` (main: no opinion)

(The rest of this description is in pull request #1177.)

**Sampled read of reflection-declared at 6ce4c9383: 2 of 20 failed (#1195, 2026-12-10).**

The sampled read of `reflection-declared` at release 6ce4c9383 (the merge of #1193, which reworded the generated comments), seed 1587802679209169183, drawn once by `tools/family_read.py draw` and pushed before any sampled function was opened. Result: **fail, 2 of 20**. Only `data/family_reads.csv` changes.

The two fails, both an untyped member in reach (CLAUDE.md: typed members):

- `animtree::CAnimTreeControl::refl_GetDynamicClass` (src/reflection/animtree_CAnimTreeControl.cpp): the class's own `blend_control` is a `void*` whose comment says the pointee's type is not known yet (include/reflected/animtree/CAnimTreeControl.h). Not a documented unknown: no row, and a row covers a member with no meaning, not one of unknown type.
- `base::reflection::CClass::CClass<CCharClassEmmyLabAIComponent::CTunableEmmyLabAIComponent::refl_Description>`: the nested tunable's host chain (CCharClassEmmyLabAIComponent -> CCharClassEmmyAIComponent -> CCharClassBehaviorTreeAIComponent -> CCharClassAIComponent) is in reach, as `--why` and the earlier readers count it, and CCharClassAIComponent.h holds `dynamic_smart_link_rules` and `dynamic_navigation_rules` as `void*` with the same comment. The 2026-12-06 reader (8c656d92c40d) said this header would fail; the 2026-12-07 and 2026-12-10 reads passed functions through it without remark, which this reader takes as an oversight. If the host is left out of the reach, the count is 1; if a `void*` with an honest comment counts as typed, 0.

The 18 passes: 4 refl_Hash (CMaxDistanceFilter, CHecathonLifeComponent, CStopChargeEvent, CTunableGraphicSettings), 3 refl_Destroy (CTweakFrontInitTrack, CTimeBetweenImpactsGreaterThan, CTweakActionBaseTrack), 3 refl_AddAttributes (CSetMeAsEntityToFollowEvent, CIgnoreMotionSpeedTrack, CIgnorePushTrack), 2 empty refl_AddFields (CAutsniperChangeDirectionEvent, CIgnoreGravityTrack), 1 refl_GetDynamicClass (CIsVulkranFrenziedCondition), 2 descriptor constructors (CTunableBreakableTileManager, CComputeTargetPositionAction), 1 each refl_TypeOf (CWaitAction), refl_Equals (CDisableEntityEvent), refl_GetClass (CWaterValveAllowWaterLoopEndEvent).

Close calls, passed as the earlier rows did: `WeakHandle*` with only a forward declaration in reach (CBehavior::parent, CGameObject::weak_handle); `BehaviorKind` with constants and no known reader; the fn_ names in comments of ComponentFunction.h and ComponentMessage.h and the fn_ declaration in CVector.h (outside the rule's reach); AssignFn's "null when not assignable" in CClass.h (true read as the result).

The new comments of #1193 were checked against the code and are true: the source header's "the class getter in slot 0 of the virtual table its root class declares" holds for every sampled root (CTrack, CEvent, CFilter, CBaseObject, CGameObject's chain); the class headers' "descriptor, whose traits are defined there" holds; ClassDescription's copy_assign/move_assign comment now matches the functions that return nullptr; the CBreakableTileManager and CGameManager namespaces now say they stand for an undeclared class, which settles the 2026-12-10 close call.

A flaw in the recorded notes: the sentence listing the roles has two garbled spots (an "4 refl_Hash? no:" aside and "(b) ... same 4 plus none"); the tool refuses a second record and the row may not be edited by hand. The correct tally is the one above (4 refl_Hash, 3 refl_Destroy, 3 refl_AddAttributes, 2 refl_AddFields, 2 refl_GetDynamicClass, 3 descriptor constructors, 1 refl_TypeOf, 1 refl_Equals, 1 refl_GetClass = 20).

Pooled for this release: 1 read, 2 of 20 failed, one-sided 95% upper bound 28.3% against the 10% threshold; status says failed. After a failed read no re-read counts until the generator or its data changes.

**Reflection generators: true comments, enum defaults by enumerator, TLayers defaults by name (sweeping) (#1193, 2026-12-10).**

One batch of small fixes to the reflection generators, regenerated, as one pull request, so `reflection-declared` gets one new generator release instead of several. The work list is the close calls of the read of 2026-12-10 (#1175) and the notes of the reads before it. A second commit adds the enum headers to item 2 and makes the modules the generators import part of the release (item 8). Part of #1167.

**This pull request is sweeping and waits for the owner.** It regenerates 1,704 sources under `src/reflection/`, all 1,841 class headers and 10 enum headers under `include/reflected/`.

### Per item

1. **refl_GetDynamicClass, "ReflectedObject's".** The declared classes do not derive from `base::reflection::ReflectedObject`. The comment now names the slot and where it is declared, as the headers show: every declared root declares `refl_GetDynamicClass` as its first virtual function. `gen_classes.py` excludes roots that put the destructor first.
   - Changed: `DECLARED_HEADER` and `MIXED_HEADER` in `tools/gen_reflection.py`, and the paragraph above `DREAD_REFLECTED_DECLARED_CLASS` in the hand-written `include/base/reflection/ReflectedClass.h`.
   - Before: "a virtual member (ReflectedObject's)".
   - After: "a virtual member, the class getter in slot 0 of the virtual table its root class declares".
2. **A namespace standing for a class.** A reflected class nested in a class that has no declaration is declared in a namespace of the outer class's name.
   - `gen_classes.py` (`class_lines`) now writes one line above that namespace: `// CGameManager is a class with no declaration yet; the namespace stands for it (both mangle alike).`
   - The rule: the namespace's last part follows the engine's class naming (`C` or `S` and a capital, `CLASS_NAME`), and it is not a reflected class. Lower-case namespaces and `GUI` get no line.
   - 43 class headers (CGameManager 4, the Samus movement states, the AI, sub-area and other managers, `sound::CMusicManager`, `base::input::CRumbleManager`, ...).
   - The generated enum headers get the same line by the same rule (`enum_header`; an enum there is never nested in a reflected class). That is 10 headers: `CAIManager/EAIGroup.h`, `CAIManager/EBumpMode.h`, `CAnimationPrefix/SPrefix/Enum.h`, `CPrologueMode/SState.h`, `CSamusMagnetGloveMovementState/ESurfaceType.h`, `CSubAreaManager/ETransitionType.h`, `SLinkType/ELinkType.h`, `SLoadScenarioRequest/EMode.h`, `behaviortree/SCompareOperator/Enum.h`, `behaviortree/SStatus/Enum.h`. 53 headers in all.
   - No name, namespace or mangling changes.
3. **copy_assign and move_assign.** `ClassDescription` in the hand-written `include/base/reflection/ReflectedClass.h`.
   - Before: "null when the class can't be assigned".
   - After: "Copy- and move-assign a value and return the destination (CType+0x48, +0x50). Each slot is null when the description names no function; many classes name one that assigns nothing and returns nullptr."
   - Checked against `src/`. About 1,000 classes define a `refl_CopyAssign` and a `refl_MoveAssign` that return nullptr, and their descriptions name them. 121 descriptions leave `copy_assign` null and 34 leave `move_assign` null. The value helpers (`ValueOps.h`, `CollectionTypeMapper.h`) and a hand-written `refl_MoveAssign` return the destination.
4. **Header lines that were not true everywhere.** Both in `tools/gen_classes.py`.
   - "The class's members at their offsets" is written only when the class has members or padding of its own (`layout`'s body). 712 class headers had none and now end their first comment at "regenerate rather than edit."
   - The line above the reflection functions said "and its descriptor's traits", but it sits over `struct refl_Description;`, a forward declaration. It now reads `// The reflection functions it has (src/reflection/) and its descriptor, whose traits are defined there.` (all 1,841 headers).
5. **Enum defaults written as numbers.** A new `gen_reflection.py` pass, `with_enumerator_defaults` / `enumerator_defaults`, writes the enumerator in place of the number.
   - Applies to: a field of a declared class (`DREAD_REFLECTED_FIELD_OF(..., offsetof(T, m), (DefaultValue, N))`) whose reflected enum is declared with its enumerators where the class header makes them visible: in the enum's own header that the class header includes, or nested in the class itself.
   - Only when exactly one enumerator has that value.
   - Example: `(DefaultValue, 2147483647)` becomes `(DefaultValue, EShieldAction::Invalid)`.
   - 115 sites in 68 sources.
   - Bytes: `AddAttribute` in `include/base/reflection/ReflectedFields.h` is still the one template, with one branch condition widened. Its first branch read `if constexpr (TYPED && std::is_same_v<T, s32>)` and now reads `if constexpr (TYPED && (std::is_same_v<T, s32> || std::is_enum_v<T>))`. Both kinds of value go to `attrs.Add<T>(key, field_type, value)`, which stores the value's address with the field's own type object. In plain terms: a field typed by an enum's type object takes a value of that enum, as it takes an integer. That is what a developer of the reflection system would write to accept enumerators, and it steers nothing.
   - A first version converted the value to `s32`, which made a second temporary and moved 21 functions' stack slots. `check.py` caught it, and it was not kept.
6. **TLayers defaults.** `tools/refl_attrs.py` now spells the two known guarded statics directly: `KNOWN_ENUM_STATICS` gives `base::global::timeline::NoLayers().bits` and `AllLayers().bits`.
   - Before: `s32(base::reflection::refl_GetEnumNot8<0x7101d57cb8, 0x7101d57cc8>())`.
   - After: `s32(base::global::timeline::AllLayers().bits)`.
   - The two specializations in `ReflectedAttributes.h` are removed, and `TLayers.h`'s comment is updated. The generic `refl_GetEnumZero` and `refl_GetEnumNot8` templates stay: hand-written sources use them for other statics.
   - 2 sites: `CCharClassGrabComponent` and `CCharClassTimelineComponent`.
7. **R2-6's remainder.**
   - The generated header comment the plan asks for (its step 4) is covered by items 1 and 4, after #1155.
   - The per-function text hash (step 1) is **left out**: it needs design decisions, listed below.
8. **The modules the generators import are part of the release.** `tools/progress.py` has a new `GENERATOR_IMPORTS["reflection"]`, which `release_paths` adds to `GENERATORS` and `GENERATOR_DATA`.
   - Modules: every module of `tools/` that `gen_reflection.py` or `gen_classes.py` imports, at the top or inside a function: `refl_attrs.py`, `asmdiff.py`, `buildcfg.py`, `sigmatch.py`, `recon/image.py`, `gen_types.py`, `gen_fields.py`, `gen_lift.py`, `struct_check.py`, `dread/declared_class.py`.
   - Data: the data files those modules name, `data/got_bounds.csv` and `data/library_symbols.csv`.
   - Not included: the modules those modules import in turn, and `refl_families.py`'s own imports.
   - Test: `test_progress_names` reads both generators' imports (`ast`) and fails when a module of `tools/` they import, or a data file one of those modules names, is not listed.
   - Seeds: `family_read.py check` recomputes each drawn row's seed over the release's files. Rows drawn before this change (`IMPORTS_FROM_ROW` = 20, counted as `LEGACY_ROWS` is) are derived over the old list, as they were drawn. `docs/reference.md`'s R2-6 row says so.
   - **Other families: no release id changes.** Only the `reflection` directory's list grew. `reflection_types`, `reflection_statics`, `clones`, `tables` and `lifted` keep theirs. Within `src/reflection/`, every sub-family's release already changes here through `gen_reflection.py` and `gen_classes.py`. `reflection-declared` is the only one with reads.

### Files

| Kind | Count |
|---|---|
| `src/reflection/` (generated) | 1,704 |
| `include/reflected/` (generated: 1,841 class headers, 10 enum headers) | 1,851 |
| hand-written headers (`ReflectedClass.h`, `ReflectedAttributes.h`, `ReflectedFields.h`, `timeline/TLayers.h`) | 4 |
| generators (`gen_classes.py`, `gen_reflection.py`, `refl_attrs.py`) | 3 |
| release tools (`progress.py`, `family_read.py`) and `docs/reference.md` | 3 |
| tool tests (`test_gen_classes.py`, `test_gen_reflection.py`, `test_refl_attrs.py`, `test_progress_names.py`, `test_family_read.py`) | 5 |

### Comments and intended spellings only, proved

A throwaway script (not tracked) does the check:
- For each C/C++ file changed against `origin/main`, it strips `//` and `/* */` comments on both sides and compares what is left, token by token.
- 72 files differ in code. All are expected:
  - `ReflectedAttributes.h` (item 6: the specializations removed) and `ReflectedFields.h` (item 5: `AddAttribute`).
  - 70 sources under `src/reflection/`. Every code line changed there (117 removed, 117 added) is one of:
    - an integer `DefaultValue` that became an enumerator (115, item 5);
    - a `refl_GetEnumZero` or `refl_GetEnumNot8` call that became `NoLayers().bits` or `AllLayers().bits` (2, item 6).

The other 1,634 regenerated sources and all 1,851 headers differ in comments only.

### Checks

- `check.py --version 2.1.0 --update`:
  - O 96,767, m 672, M 322, W 1, unchanged; `data/functions/` unchanged.
  - No REGRESSION, DUPLICATE, RELOC or UNCHECKED line; only the known TAG-KNOWN, EQUIV-UNJUDGED and STATIC-UNVERIFIED lines.
  - Generated unchecked relocations 24,929 against a ceiling of 24,929.
- `verify.py --regen gen_classes,gen_reflection`: PASS, 0 regressions.
- Also passing:
  - the tool suite;
  - `decl_check.py --strict --base origin/main` (PASS);
  - `struct_check.py --base origin/main` (PASS);
  - `fakematch.py --unset --strict`;
  - `rename.py --check`;
  - `policy_check.py` (tree and `--base origin/main`);
  - `gen_commands.py --check`;
  - `drafts.py build-check --base origin/main` (0 broken);
  - `documented_unknowns.py --check`;
  - `ceiling_check.py --base origin/main` (0 rows);
  - `family_read.py check`;
  - `lost_matches.py --base origin/main --head HEAD`.

### For the next read

This is a new generator release for `reflection-declared` (`gen_reflection.py`, `gen_classes.py`, and now the modules they import), with no reads. No read was drawn or recorded here.

### Left out

- **Per-function text hash (R2-6 step 1).** It needs the owner to decide:
  1. **What text a function's hash covers.** Its definition alone, or the class header and the reach a reader follows (base chain, members' types)? And are comments included? This batch changes only comments in nearly every file.
  2. **How it combines with the release rule.** Today any change to the generators or their data starts a new release with no reads. Should a function whose text is unchanged keep its earlier reads across releases? That would loosen today's rule. Or should the hash only make changed functions within a release count as unread?
  3. **Where the hashes live.** A column of 20 hashes in `data/family_reads.csv`, or a side file per read.
- **Enum defaults left as numbers.**
  - 71 in namespace-form blocks (an address offset, no declared class to see the enum through).
  - 1 that is a flag set, not an enum (`TActionInsertFlagset`).
  - Other keys with an enum value: `Persistence` and `EditorModeDataFlow` values, and integers under keys other than `DefaultValue`.
- **Noticed, not fixed.**
  - `CClass.h`'s `AssignFn` comment ("null when not assignable") is about the result and reads correctly, but says less than the new `ClassDescription` comment.
  - `refl_families.py`'s imports (`fakematch.py`, `progress.py`, `dread/documented_unknowns.py`) and the other directories' generators' imports are not in their releases.
  - `IMPORTS_FROM_ROW` assumes no other row is drawn on `main` before this merges. If one is, the boundary moves by one.

**Claude Code automations: reviewer and family-reader agents, worker-setup and merge skills, home-path hook (#1194, 2026-12-10).**

Five Claude Code automations, tracked as project configuration under `.claude/` (the owner's request), plus one
small tool, its tests and the doc lines.

- `.claude/agents/adversarial-reviewer.md` (Opus; Read, Grep, Glob, Bash): an independent, read-only reviewer
  of one pull request. Works on a `git archive` copy in a scratch folder the caller names; never edits, commits,
  pushes, runs `check.py`, a generator, a harvest, a re-judge or a Claude API call. Fail-closed focus: an input
  on which a forbidden thing passes, or a regression against `origin/main`, is a blocker; refusing honest input
  is a cost to list. Tries its own adversarial cases on both copies. Reports a verdict (ready / ready with small
  fixes / not ready), numbered findings with `file:line` and severity, the claims checked, run versus read, and
  what it could not verify.
- `.claude/agents/family-reader.md` (Sonnet; Read, Grep, Glob, Bash, Edit): the sampled read of a generated
  family with `tools/family_read.py`, following the 2026-12-09/10 decisions: draw once; commit and push the
  pending row before opening any sampled function; never redraw, edit the seed or drop the row; judge each
  function's text and every comment on it and on the members it touches against the code, by the standard of
  the earlier rows' notes; record through the tool; `family_read.py check` and `policy_check`; open the pull
  request with `--body-file`; never merge; report verdicts, close calls, pooled count and bound.
- `.claude/skills/dread-worker-setup/SKILL.md` (`user-invocable: false`): the standing rules a worker brief
  otherwise repeats: a worktree in a sibling folder of the main checkout, never under `.claude/`; `orig` and
  `build` as `mklink /J` junctions, removed with `rmdir` before `git worktree remove`; no script under `build/`;
  tracked files through Edit/Write only; no home path, game data, assembly or decompiler output; `check.py`'s
  shared lock (`--wait 120`, `--update`, commit the rows); never `--raise-reloc-ceiling`; generators only
  through `verify.py --regen`; the CI gate list (taken from `policy.yml` and `build.yml`, flags checked against
  `docs/commands.md`); the pull request body from a file under `build/<job>/`; never merge, force-push,
  `--no-verify` or `--admin`; what to report.
- `.claude/skills/dread-merge/` (`disable-model-invocation: true`): `/dread-merge <n> [allowskip]`, the
  procedure of `docs/maintaining.md`. `merge.sh` polls and acts; the decision is `tools/merge_ready.py`
  (stdin: `gh pr view --json ...`), so it is tested without GitHub, and the script runs **origin/main's** copy of
  it (fetched, written to a temporary folder, run with `python -I`), refusing while main has none, so a branch
  cannot change the rule that merges it. It merges only when policy, compile and check finished SUCCESS on the
  current head and `mergeStateStatus` is `CLEAN`, and only after re-reading the state just before
  `gh pr merge <n> --merge --match-head-commit <sha>` and finding it still `CLEAN` at the same 40-hex head. A
  failed or missing required check stops before `BEHIND` is considered; `BEHIND` runs `gh pr update-branch` (a
  merge commit on the branch) only on a `claude/*` branch of var-flotsam/dread-decomp, otherwise stops ("ask the
  owner"); `BLOCKED` with every check finished stops ("check review threads and the latest runs"); `UNKNOWN` is
  waited on for at most 10 minutes; malformed input is a stop, never an exception. The repository is pinned to
  var-flotsam/dread-decomp, and one run at a time holds a lock folder in the git common directory.
- A PostToolUse hook on `Write|Edit` in `.claude/settings.json` (`tools/hooks/home_path_hook.py`): after an
  edit, if the file is inside a checkout of this repository (its resolved path too: no symbolic link or junction
  out), not gitignored, and matches `policy_check.py`'s `HOME_PATH` (imported, not copied), it returns a short
  warning with the file and line only (never the matched text) in `hookSpecificOutput.additionalContext`. It
  never blocks and exits 0 on any error. Wired like the existing PreToolUse entry (python lookup, `|| exit 0`);
  that entry and the rest of the file are unchanged (the diff is 12 added lines).
- `docs/maintaining.md`: a short section listing the five, and that desktop worktree sessions load `.claude/`
  from the main checkout, so it must be fast-forwarded after this merges.

Decisions the brief left open:
- **Skips in the merge.** A SKIPPED `check` counts only with `allowskip`, which the skill says the operator
  passes after reading the `changes` job's log and finding the documented reason. A docs-only pull request
  (compile skipped too) is handled as `docs/maintaining.md` says ("A docs-only pull request has `compile`
  skipped ..., so read its changed paths"): `allowskip` and, in addition, `merge_ready.py` checks the changed
  paths itself by the `docs-only` job's rule (`^docs/` or `\.md$`), refusing when gh's list is incomplete
  (`changedFiles` differs) or holds a rename (gh does not list the old path, which the job's `--no-renames` diff
  would), or a path with a `..` segment, a backslash or a leading slash. A SKIPPED `policy` never counts.
- **Several runs of one check** (a re-run, an `edited` event): any still running means wait; otherwise the run
  started last decides, and runs that cannot be ordered (equal or missing start times) are decided by any
  non-SUCCESS among them.

**Review of the first head** (independent reviewer; its 47 cases are now `REVIEW_CASES` in
`tools/tests/test_merge_ready.py`, every one passing). The fixes, in the coordinator's words: merge `main`
(conflict in `tools/gen_commands.py`, both sides' tools kept); `merge.sh`'s lock, the file list read before the
decision and the state re-read before the merge; failed or missing checks before `BEHIND`, and `UPDATE` only for
our own `claude/*` branch; `BLOCKED` stops once the checks finished, `UNKNOWN` waits 10 minutes at most; a 40-hex
head; ties and missing times; malformed input; the decision from `origin/main`'s copy and the repository pinned;
the hook's resolved path and its warning without the matched text; `Write` for the family reader; the worker
skill's gate list split into the policy job's and the compile job's (with `tools/port_sweep.py`). Two of the
review's expected verdicts changed by those rules: case 30 (`BEHIND` with no branch named) is a stop, so the test
names a `claude/*` branch of this repository and a separate test covers the branch-less, fork and non-claude
forms; case 32 (`BLOCKED` with every check green) is a stop, not a wait. The cases the review left open (21,
27 to 29, 31) are stops.

`merge.sh` was also run end to end in a scratch clone whose `origin/main` holds the tool, with a fake `gh`: a
merge when the re-read agrees, `NOT MERGED` when the head or the state changed between the decision and the
merge; and in this clone it refuses because `origin/main` has no `tools/merge_ready.py` yet, and reports a stale
lock with its pid.
- The skills were written from the repository's documents and checked by reading; the pressure scenarios of
  `writing-skills` were not run (they spend a subagent per scenario).
- `tools/hooks/` and `.claude/` changes: `tools/hooks/` is under `.github/CODEOWNERS`, so this needs the
  maintainer's review.

Not here: a hook about shell writes to tracked files (#1177), any permission change, any MCP server.

Pipe tests of the hook (synthetic stdin; also `tools/tests/test_home_path_hook.py`): a clean file, no output; a
file with a home path, the warning with `file:line`; a gitignored file, no output; a missing file, no output;
malformed JSON, no output; a symbolic link and a junction out of the checkout, no output; a matched line
carrying other text, the warning without it; exit 0 every time, 90 to 280 ms each on this machine.

**Lean kit: admission line, optional early stop, Sonnet before Opus (#1184) (#1189, 2026-12-10).**

Lean kit, for #1184 (stop paying for jobs that match nothing). Tooling only: no file under `src/`, `include/` or `drafts/` changes, so no function's bytes move.

- **Admission (`prepare.py`).** A function with no reference match (no `alike`, `names` or `slot` reference from `similar.py`) and a best `lined` score under `--admit-lined` (0.50 by default) is not queued. Each one kept out is listed in `build/lean/refused.csv` with what decided it, and prepare.py's last line counts them. A queue that comes out smaller than asked is not topped up from lower in a ranked pool. `--admit-all` turns the line off and is the owner's call (`tools/batch/README.md`, "Batches"). `--from-src` and `--drafts` are not filtered, since both start from a text that already exists. The default of 0.50 comes from the waves ranked by `lined` (#925, #928, #931): $1.17 and $1.74 per matched KB above 0.52, $5.51 between 0.487 and 0.52.
- **Measurement (`outcomes.py`, new).** Reads one or more run folders (`build/lean/` or set-aside copies: `queue.json` and `attempts/`) and prints three tables. Admission shows matches by `lined` band with and without a reference match, and what each candidate line would have kept out and lost. Early stop shows, for jobs not matched after 1 or 2 graded attempts, the later match rate by the best score so far, and what each early-stop line would have saved and lost. Retry shows Opus retries by the Sonnet best.
- **Early stop (`try.py`).** A run can set `--early-stop-after N --early-stop-under S` (config.json `early_stop`). try.py then ends a job whose best after N graded attempts is under S% (`EARLY STOP`, exit 3, the same as a spent budget), and the count records `ended_early`. `coord.py stats` reports those jobs and the attempts they did not spend, and `worker.md` tells workers to treat the stop as a spent budget. **It is off unless a run sets it**, because the issue makes it conditional on the measurement and `build/lean/` is not available here.
- **Cheaper model first (`coord.py`).** The tiered plan now gives every function a Sonnet first pass (budget 2 for small functions and those with a prior result, 3 for large ones). One Opus retry (budget 2) goes only to a Sonnet non-match whose best reached `retry_at` (75 by default, `prepare.py --retry-at`), a prior run's function included. Before this, a large function's first pass was Opus. `--model X` still gives one job per function on one model. `COORDINATOR.md` step 2 now points at the tiered recipe instead of `--model sonnet`.

Still to do on the issue: run `PY tools/batch/lean/outcomes.py <run folders>` on the machine that keeps the runs' `build/lean/` data, then set the early-stop line and, if the table says so, move the admission default and `retry_at`.

`coord.py` and `try.py` are verifier files. A run prepared before this merge keeps the old hashes in its `config.json`, so a run in flight has to finish on the old files (COORDINATOR step 2). This PR touches neither `src/` nor `drafts/`, so it needs no `Verifier-Change:` trailer.

Overlap: #1185 (`coord.py finish`) also edits `coord.py` and `COORDINATOR.md`. This branch changes `plan()`, `fold()`, `attempt_stats()`, the model table in the docstring and COORDINATOR step 2. Whichever merges second may need a small merge.

Tests: `tools/tests/test_batch_lean.py` covers the new first pass and retry threshold, admission and `refused.csv`, the early stop (on, off, malformed, the budget still ending a job first) and outcomes.py's three tables on made-up runs. Run here with the lean tests: 123 tests pass (the container lacked pyelftools and lz4, so their import-time names were stubbed; CI installs the real ones). `policy_check` (tree, `--base`, `--commits`) shows 0 problems, and `gen_commands --check` passes.

**Follow-ups page as an index; handoff to about 100 lines; document sizes in the policy summary (#1191, 2026-12-10).**

Before: a session outside the lean kit read about 42,600 tokens (bytes / 4) before its first command: `CLAUDE.md` (17.7 KB), `docs/HANDOFF.md` (154 lines, 20.4 KB) and `docs/reviews/2026-12-01/followups.md` (1,124 lines, 132.5 KB, about 33,100 tokens).

After: the same three documents come to about 10,200 tokens (40.9 KB). The follow-ups page is an index of 158 lines (13.3 KB), the handoff is 103 lines (9.9 KB), and the `policy` job's summary shows the three sizes, failing the handoff past its limit.

Closes #1187.

**The follow-ups page as an index.** `followups.md` now holds one table row per open item: its code (linked to its file), a short name, its state and its size. Each item's detail moved, text unchanged, to a file of its own: the review's findings under `items/review/`, the port's under `items/port/`, the lettered items (b) to (bv) and the session's bullets under `items/`. The closed findings, the decisions and the review's order of work moved whole to `closed.md`, `decided.md` and `order.md`. A word-count comparison of the old page against the new files found nothing missing beyond the old section intros, which the index carries. Every file is linked from the index and every link resolves.
- The review's findings keep their states and sizes from the old table, shortened. The lettered items had no size: theirs were read from each item's text on 2026-12-10 and are estimates; the index says so.
- The index also carries what the handoff used to: who needs the owner (items (al), (s)), the items for notice, and the queue, nearest first.
- References elsewhere ("`followups.md`, item (p)", "On hold with the port") still resolve through the index. Inside an item's file, "above" and "below" refer to the old single page; the index says to follow the code instead.
- Review codes sit in `items/review/` and `items/port/` because `items/A.md` and `items/a.md` would collide on Windows and macOS.

**The handoff back to about 100 lines.** The "Start here" queue, the long cells of "Where things stand" and "Workstreams", and the "Decisions" paragraph now point at the follow-ups items by code instead of repeating them. The tables the tools read are unchanged in shape: "Where things stand" keeps its port rows for `status_card.py` and `dashboard_export.py`, and the generated progress block is untouched. Every fact taken out was checked to be in a follow-ups item, `docs/reference.md` or the journal.

**Sizes in the policy summary.** A new tool, `tools/doc_sizes.py`, prints the lines, bytes and estimated tokens of the three documents and their total. With `--check` it fails when the handoff passes 110 lines or 12,000 bytes. The `policy` job runs `--check --summary` and writes the table into the job summary. Tests are in `tools/tests/test_doc_sizes.py`; `docs/commands.md` is regenerated.

**Reusable.** To add a follow-up item, add a file under `items/` and one row to the index; when it is done, move the row to "Done or kept for reference".

**For the merging session.** `CLAUDE.md` and the pull request checklist say feature branches leave `docs/HANDOFF.md` alone. #1187 asks for the handoff to be cut, so this branch edits it. The generated progress block is unchanged, so the round's refresh applies on top as usual.

**Overlap.** #1184 (admission and `try.py`) and #1185 (`coord.py finish`) are being worked at the same time and are not expected to touch these files. A branch that edits the old `followups.md` will conflict with this one: its change goes into the item's file instead.

**Add tools/table_merge.py: a row-by-row merge driver for the keyed tables, failing closed (#1192, 2026-12-10).**

`tools/table_merge.py` is a git merge driver that merges the keyed tables row by row:
- `drafts/INDEX.csv`
- `data/functions/main_*.csv`
- `data/equivalence.csv` and `data/equivalence_kept.csv`
- `data/names.csv` and `data/global_names.csv`
- `data/inline_statics.csv`
- `data/class_members.csv` and `data/class_member_types.csv`
- `data/documented_unknowns.csv`
- `data/reloc_ceiling.csv`

These tables now get `merge=table` in `.gitattributes`. The change also adds tests, documents the per-clone config in `CONTRIBUTING.md` and `docs/reference.md`, and lists the tool in `docs/commands.md`, regenerated with `gen_commands.py`.

The tool came from an outside review of 2026-12-10, as a patch written against 54ee55c2e. The patch held only the tool, its tests, `.gitattributes`, the two doc lines, `gen_commands.py` and `docs/commands.md`. It was read in full before being applied.

How it merges:
- A row changed on one side only takes that side's row.
- A row changed the same way on both sides is kept once.
- A row changed differently on the two sides, or changed on one side and removed on the other, is a conflict on that row only. Both rows go between markers.
- Anything the driver cannot merge for certain goes to `git merge-file`, which is what git does without a driver.

A clone without the config, and GitHub's own conflict check, merge these files by line as before.

### Changed from the patch (fail closed)

The patch merged these cases cleanly, with exit 0, into a wrong file. Each now falls back to the line merge:

- **The header changed on one side, rows changed on the other.** With a column added on one side and a row added on the other, the patch produced rows of mixed width under the wider header. Now any header that is not identical on all sides (the base may be empty) means a line merge.
- **A row whose field count differs from its header's.** This now falls back too. The replay found one such row on a side of 096804a2af, a `drafts/INDEX.csv` note with unquoted commas. The patch carried it into the merge silently.
- **A side that emptied the file.** The patch produced a file that was only the other side's new row, with no header.
- **Carriage returns, a missing final line feed, a BOM on one side.** The patch produced mixed line ends. All the tables are LF with a final line feed (`eol=lf`), so any of these now means a line merge.
- **One number spelled two ways in keys** (`0x40`, `0X40`, `64`). The patch kept both rows, two rows for one address. Keys are still the same row only when their text is identical, and a spelling clash anywhere in the three sides means a line merge.

### Other changes

- **`data/reloc_ceiling.csv` now merges in its writer's order** (`tools/dread/reloc_ceiling.py`, `_order`: generated rows first). The patch kept our side's order, which put rows both sides added in the same place out of order. A later `check.py --update` would then have re-sorted the file in someone else's diff. `KEYS` now carries each table's sort key, and a test checks the ceiling's sort key against `_order`.
- **The documented Windows command works from any worktree.** The patch documented `.venv/Scripts/python`, a relative path that fails in every worktree. Worktrees have no `.venv`, and git runs the driver from the top of the worktree being merged.
- **A driver that cannot start** (python missing, or a branch without the tool) makes git report a content conflict and leave the file unmerged. The file holds our side and no markers. That is stated in the docstring, and a test runs it through git.
- **13 tests added** (21 to 34). They cover:
  - each case above, and duplicate keys on the base only;
  - non-UTF-8 text, and quoted keys with commas and doubled quotes;
  - an 8,000-row table merged in under a second (the largest `data/functions` file, 7.9k rows, takes 0.08 s);
  - end-to-end merges through git in a temporary repository.

  The test of the tracked tables checks every listed table on today's main: no repeated or clashing keys, uniform width, and each sorted table in its writer's order.

### Replay

The replay merged each merge commit's two parents with `git merge-tree`, in a throwaway clone, with and without the driver. It covered all merges of main since 1a574c1f.

| | no driver | patch's driver | this driver |
|---|---|---|---|
| merges (of 804) with any conflict | 80 | | |
| merges with a table conflict | 65 | | |
| of those, clean | 0 | 51 | 51 |
| of those, tree identical to the committed merge | | 42 | 42 |
| table files in conflict | 66 | 3 | 4 |
| table files byte-identical to what was committed | | 56 | 55 |
| table files that differ from what was committed | | 7 | 7 |

The extra conflict is the malformed row in 096804a2af, which now falls back to the line merge. That merge already conflicted in other files.

The 3 conflicts that remain are both sides changing one row: two in `drafts/INDEX.csv` and one in `data/reloc_ceiling.csv`.

The 7 files that differ from what was committed:
- **Row order only, in hand-kept tables no reader orders** (7ca861f953 `class_member_types.csv`, 9f4deae884 `documented_unknowns.csv`).
- **The committer wrote new text** in the merge (1c81f74388 `class_members.csv`; 5836822536 `class_member_types.csv`). That text was in neither parent.
- **The committer took the side that left rows unchanged over the side that changed them.** In each case the branch later settled on the driver's result:
  - 2ab3245fbc `equivalence.csv`: the driver dropped the rows of 17 functions the permuter had matched, as one side had done. The committed merge kept them, and the branch's next commit dropped them.
  - d6ae23fc7d `main_04.csv`: the driver took one side's O and m. The committed merge had U; main has m and O today.
  - 2b719fd964 `reloc_ceiling.csv`: the driver took one side's lowered ceilings. The committed merge had the higher ones, and the next change on that path lowered them to the driver's values.

No clean result of the driver lost or duplicated a row, or would have been rewritten by a generator.

### Tables, one by one

No table was removed. For each one I asked whether a row-clean merge can produce a file its checkers accept but that is wrong. Every case I found is one a line merge produces as well:

- **`equivalence.csv`:** `check.py` (`stale_verdicts`) recomputes every claimed row's digest from the merged tree's objects. A merged row cannot hide a stale verdict.
- **`equivalence_kept.csv`:** it has a cross-file gap that does not depend on the merge method (a kept row can carry a verdict re-judged under older rules on the other branch). The PR re-judge step and the nightly re-judge cover it.
- **`data/functions`:** derived. CI's check job runs `check.py --update`, then `git diff --exit-code`; `fnlist_check` and `rename.py --check` also run.
- **`reloc_ceiling.csv`:**
  - It has no pooled `generated` row left.
  - The same row raised on both sides carries a reason with its author and date, so it conflicts unless the rows are identical.
  - A ceiling merged too low makes `check.py` fail.
  - `ceiling_check.py --base` compares whole tables by key, so every changed row of a merged file is still printed.
- **Names tables:** `rename.py --check` and `rename_global.py --check`.
- **Class tables:** `gen_classes.py --check`.
- **`documented_unknowns.csv`:** `documented_unknowns.py --check`.
- **`inline_statics.csv`:** check.py's STATIC checks and the derived-file diff.
- **`drafts/INDEX.csv`:** no gate checks rows against files; the stakes are low.

Rightly left out:
- `data/family_reads.csv`: it has no unique key, and a seed depends on the count of earlier rows.
- `data/tu_map.csv`: its index is a row position.
- `data/reloc_classes.csv`: the owner's approvals, where a conflict should get a person's look.
- `data/got_bounds.csv`: one row; nothing to gain.

### Setting it up

A clone needs two config lines. They are shared by all its worktrees, and the driver is off until they are set:

```sh
git config merge.table.name "keyed table merge"
git config merge.table.driver "<python> tools/table_merge.py %O %A %B %P"
```

`<python>` is any Python 3.9 or later that starts from every worktree. On Windows that is the main checkout's venv by absolute path with forward slashes: `<main checkout>/.venv/Scripts/python.exe`. Tested under Git for Windows from a subdirectory of a linked worktree. `python tools/table_merge.py --check` says whether the driver is set up.

**Sampled read of reflection-declared at 54ee55c2e9ec: 20 of 20 passed (#1175, 2026-12-10).**

One sampled read of the generated family `reflection-declared`, drawn and recorded with `tools/family_read.py`. Part of #1167.

- **Draw.** `tools/family_read.py draw reflection-declared` at release commit 54ee55c2e9ec, seed 2720621893687355400, derived with origin/main at 54ee55c2e9ec8ab1cbe5863300e481b4a0400bd1. The pending row was committed and pushed (63354640c) before any sampled function was read. Drawn once.
- **Release.** `family_read.py status` called the release changed since c32dc44e3305. The only change is in `tools/refl_families.py`: be76ee494 added a warning that `--sample` with a hand-given seed is not a read. The rule did not change, and neither did the family (13,003 functions). Nothing in the family's reach changed since the last read. This is the release's first read.
- **Verdict.** 20 of 20 passed. The read followed `tools/refl_families.py`'s reach, as the previous readers did. For each sampled class it covered the class header, the whole base chain and the types of members held by value. `--why` puts all 20 in `reflection-declared`.

### The 20

| Address | Function | Verdict |
|---|---|---|
| 0x7100cf80cc | CCharClassFloorSlideCanRelaunchTrack::refl_Destroy | pass |
| 0x7100cd0800 | CCharClassSetCameraFarEvent::refl_AddAttributes | pass |
| 0x7100791aa8 | CCharClassMaterialFXComponent::refl_MoveAssign | pass (close call 3) |
| 0x7100c2cec8 | CCharClassIgnoreFleeTrack::refl_TypeOf | pass |
| 0x7100cd0474 | CCharClassSetActionEvent::refl_Hash | pass |
| 0x7100cf9968 | CCharClassFlyingTrack::refl_TypeOf | pass |
| 0x71007d0770 | CCharClassElectrifyingAreaComponent::refl_AddAttributes | pass |
| 0x7100bce0e4 | CharClassSakaiModifyShieldEvent::refl_GetClass | pass |
| 0x7100676450 | behaviortree::CSabotoruIsSamusInsideDoorCondition::refl_MoveAssign | pass (close calls 3, 6) |
| 0x710057b844 | CCharClassFulmiteBellyMineAIComponent::refl_Hash | pass |
| 0x71006df2c4 | CCharClassVulkranMagmaBallMovementComponent::refl_CopyConstruct | pass |
| 0x7100ac89d4 | CCharClassWeightActivablePropComponent::refl_AddFields | pass |
| 0x7100de38e4 | CClass::CClass<CGameManager::CTunableMusicVolume::refl_Description> | pass (close call 2) |
| 0x7100c30628 | CCharClassIgnoreInPathNextSmartLinkTrack::refl_GetDynamicClass | pass |
| 0x7100d16b50 | CClass::CClass<CCharClassLandingTrack::refl_Description> | pass |
| 0x7100bceff8 | CCharClassScorpiusSpikeBallPrickFailEvent::refl_GetClass | pass |
| 0x7100583a1c | CCharClassGoliathXSlamAttack::refl_TypeOf | pass |
| 0x7100c2c9a4 | CCharClassIgnoreEmmySpeedOverrideTrack::refl_Equals | pass |
| 0x7100592700 | behaviortree::CIsGooplotOnThePath::refl_GetDynamicClass | pass (close call 6) |
| 0x7100cb36cc | CCharClassDoubleJumpEvent::refl_Destroy | pass |

16 of the 20 reach documented unknowns, each with its comment directly above it and its row. `documented_unknowns.py --check` agrees. None of them fails a function.

### Faults

None.

### Close calls (not counted)

1. **ReflectedObject wording (all 20).** The generated sources' opening comment, and the comment above `DREAD_REFLECTED_DECLARED_CLASS` in `base/reflection/ReflectedClass.h`, call `refl_GetDynamicClass` "a virtual member (ReflectedObject's)". No sampled class derives from ReflectedObject. Every root read (CTrack, CEvent, CBaseObject) declares the getter first, as ReflectedObject does, so the parenthesis was read as naming the slot's origin. That is the last read's standard. It is still queued for rewording.
2. **New: a namespace standing in for a class (1).** `include/reflected/CGameManager/CTunableMusicVolume.h` declares the tunable inside `namespace CGameManager`. CGameManager is the game manager class, which is not declared anywhere; a namespace and a class mangle the same way. No comment says this.
   - Against the text: no developer would write it.
   - For a pass: the name is real, and the rule's list (placeholders, offset casts, untyped members, steering forms) does not name this form. The 2026-12-07 read passed a class nested the same way (CSamusGrabMovementState::CParams).
   - Scope: about 40 headers under `include/reflected` nest a class this way (CGameManager 4, the Samus movement states, several managers).
   - Fix: a generated comment saying the namespace stands for an undeclared class would settle it.
3. **The copy_assign and move_assign comment (2).** ClassDescription's comment says these are null when the class cannot be assigned. The sampled components and conditions name a `refl_CopyAssign` and `refl_MoveAssign` that return nullptr. The comment is true if "null" means the function's result, and untrue if it means the slot.
4. **Generated class headers' opening lines (most of the 20).** They say "the class's members at their offsets" for classes that have no members of their own. Each header's line on its descriptor's traits sits above a forward declaration only; the traits are in the source.
5. **Placeholders in headers the rule does not reach.** Headers pulled in by `#include` declare fn_ functions and Unk types:
   - `base/global/CRntVector.h`, `CStrId.h`, `CRntString.h` and `base/reflection/CClass.h` (20)
   - `base/math/CVector.h` (17)
   - `game/ComponentFunction.h` and `ComponentMessage.h` (5)
6. **Forward-declared or unread types (2, the behaviour-tree conditions).** WeakHandle is only forward-declared in reach, and BehaviorKind's values have no reader.

Noted outside reach:
- In `CGameManager_CTunableGameManager.cpp`: the tunables' g_unk_ guard and CTunable statics, their fn_ registration calls (in their refl_AddFields), and the unk_statics padding.
- CharClassSakaiModifyShieldEvent's refl_AddFields writes eAction's default as 2147483647, not `EShieldAction::Invalid`.
- `CClass.h`'s address-form getter macros.

### Pooled count and bound

| | Before | After |
|---|---|---|
| Reads of this release | none | 1 (this one) |
| Pooled failures | n/a | 0 of 20 |
| One-sided 95% upper bound (Clopper-Pearson) | n/a | 13.9% (passing needs at most 10%) |
| Family state | not counted (release changed) | `failed`: "read, none failed, too few sampled", not counted |

A second clean read of 20 at this release (0 of 40, bound under 10%) would pass the family. The previous release's two clean reads do not pool with this one, because only the sampling warning in `refl_families.py` changed.

### Headline (`tools/progress.py --quality`)

Matching and clean in form, unchanged:

| | Headline | Hand-written, no steering form | Generated, read and passed |
|---|---|---|---|
| Before | 19.73% | 19.73% | 0.00% (the family was not counted at the new release either) |
| After | 19.73% (10,655 functions) | 19.73% | 0.00% |

The family is 13,003 functions, 1.32 MB, 7.02% of code. It would add about 7.02% once it passes.

### Checks run

- `tools/family_read.py check`: ok
- `tools/policy_check.py`: 0 problems
- `tools/policy_check.py --base origin/main`: 0 problems
- `check.py --update` and the generators were not run.

**test_family_read: tolerate only the missing-history problem in a shallow clone (#1176, 2026-12-10).**

PR #1175 records the first read drawn with `tools/family_read.py`. On that PR, `compile` and `tool tests (Windows)` fail in `tools/tests/test_family_read.py` `Check.test_the_tracked_file` with "git cannot name its generator_commit '54ee55c2e9ec' (a full clone is needed to check the seed)". Both jobs check out shallow, so the row's generator commit is not in their history. `policy` passes because its checkout has the whole history.

This changes only the unit test. The gate stays exactly as strict:

- **The gate.** `tools/family_read.py check` is unchanged. It runs in the `policy` job, whose checkout has `fetch-depth: 0` (`.github/workflows/policy.yml`), where it recomputes every drawn row's seed. It is not silent in a shallow clone: there it reports the missing history as a problem and exits 1.
- **The tracked-file test.**
  - In a full clone, `test_the_tracked_file` asserts no problems at all, as before.
  - In a shallow clone (`git rev-parse --is-shallow-repository` says `true`), it asserts every problem is absent except one kind: a drawn row's `generator_commit` the clone cannot name (`NEEDS_HISTORY`, matched exactly).
- **A new test, `ShallowClone`.** It builds a synthetic two-commit repository and a `--depth 1` clone of it, with a drawn row whose generator commit is the older one.
  - The full clone: a correct seed passes and a wrong seed fails.
  - The shallow clone: `check` reports only the history problem, which the test tolerates there and never in a full clone. Another problem in the same row (a bad verdict) still shows.

I chose the test change over unshallowing the two jobs. `fetch-depth: 0` in `compile` and `tool tests (Windows)` would fetch the whole history on every run, for one test whose question the `policy` job already answers with full history.

**Relocation ceiling by class with reasons; function list waiver narrowed; family reads pooled (review 2, R2-2/R2-5/R2-6) (#1164, 2026-12-10).**

Step 5 of the owner's second review plan: findings R2-2 (tool side), R2-5 and R2-6 (partial, stays open). Tools, data tables and docs only: no `src/` change, no ceiling raised or lowered, no generated source regenerated except `docs/commands.md`. A second commit applies the review of this pull request and the owner's threshold decision.

> **The headline falls in this pull request, by the owner's decision (2026-12-10).** `READ_THRESHOLD` is 10%. `reflection-declared` has one clean read of 20 at its current release, which bounds its failure rate at 13.9%, so it no longer counts. **Matching and clean in form** goes from **26.75% to 19.73%** (23,658 to 10,655 functions). This is intended and approved. A second read of 20 at the current release, drawn with `tools/family_read.py draw`, follows the merge: 0 failed of 40 bounds the rate at 7.2%.
>
> | READ_THRESHOLD | reflection-declared (0 of 20 failed, bound 13.9%) | Headline |
> |---|---|---|
> | 5% | not counted | 19.73% |
> | **10% (owner, 2026-12-10)** | **not counted until a second clean read** | **19.73%** |
> | 15% (this PR's first commit) | counted | 26.75% |
>
> With no failure, 10% needs 29 functions sampled: 0 of 28 bounds the rate at 10.1%, 0 of 29 at 9.8%. That is two reads of 20. `docs/HANDOFF.md`, the README and the status card show the headline; no test or CI check requires them here, so the merging session regenerates them.

### R2-2: raising a relocation ceiling is enforced by class, recorded, and tied to the references

- **Classes.** `tools/dread/reloc_ceiling.py` `classify` sorts each unchecked reference of a function into a class:
  - approved: `inline-static`, `own-static`, `own-table` (the function's own read-only section, a jump table);
  - not approved: `template-call`, `inline-static-dtor` (a helper's static beside a destructor registration), `destructor`, `other`.

  The per-site checks it can run mechanically come from `inline_statics.py`: shared address, named global, not writable data, guard order. It also checks that a guard is not named without its static. `data/reloc_classes.csv` (new) holds class, approved, decided and what.
- **Raising.** `check.py --update --raise-reloc-ceiling <addr>` needs `--reloc-class` and `--raise-why`.
  - **own-table fails closed:** it also needs `--own-table-compared "<evidence>"`. The reason records that evidence; no automatic "compared by hand" claim is written.
  - A raise that is not fully allowed prints `REFUSED` and fails the run.
  - A raised row's `reason` column reads `classes: <class> <n>, ...; [own-table compared: <evidence>;] by: <who>; on: <date>; why: <text>`.
  - When the ratchet fails, each rising function is listed with its classes. The ready-made command appears only when every class is approved and checked by `check.py`. For own-table the listing prints what must be compared instead: for a jump table, every target is the original's; for a lookup table, the three conditions of the 2026-12-08 decision.
- **The reason is tied to classification (review item 2).** Every `check.py` run checks each row's reason against what `classify` finds for that function now. `CEILING-REASON` fails:
  - an item the parser cannot read (`parse_reason` rejects it; nothing is ignored);
  - an unapproved class;
  - own-table with no evidence;
  - classes or counts other than those found.

  `--update` rewrites the classes of a row whose references only fell. It never adds a class.
- **Generated sources.** Each generated function has its own row (`generated:<addr>`), so a rise in one no longer nets against a fall in another. The pooled row is split once.
- **`tools/ceiling_check.py --base` (hosted `policy` job).**
  - It prints every row the pull request adds or raises against the merge base.
  - It fails a row with no reason, an unreadable item, a class the merge base's table does not approve, own-table without evidence, or a pooled `generated` row the merge base does not have.
  - What remains: it sees text only. Whether a reason's classes are the function's real references is verified by the self-hosted `check.py`, and a fork's pull request skips that job.
- `check.py` `CACHE_VERSION` 1 -> 2.

Measured (`check.py --version 2.1.0 --update`):
- Unchecked hand-written 4,494 (unresolved 4,467, section 18, string 9) and generated 24,929, both equal to their ceilings.
- The pooled row became 5,758 per-function rows summing to 24,929.
- No existing row fails the new reason check: every row's reason is empty today.
- `ceiling_check.py --base origin/main`: 0 added or raised, split accepted.

**Operational consequence.** A generated function's ceiling is now per function. A regeneration that adds an unchecked reference to a function that registers a destructor puts that reference in `inline-static-dtor` or `destructor`, neither approved, so its raise is refused and the pull request blocks until the owner decides.

**Follow-ups.**
- **Switch value lookup tables.** They are plain `.rodata` sections (`switch.table.*`), so `classify` puts them in `other` and a raise is refused. The owner approved the class on 2026-12-08 on three conditions. `data/reloc_classes.csv`, `docs/reference.md` and the module docstring now say what the tool does today. Teaching it to recognise and compare such a table is a follow-up.

### R2-5: the function list waiver is narrower

- **One list.** `GENERATOR_INPUTS` in `tools/fnlist_check.py`: the generator, the modules it loads at import time, and the data files they name. `test_decomp_paths.py` derives the import closure and fails when `GENERATOR_INPUTS` or `check-local.yml`'s `FNLIST_PATHS` differs from it. It now also covers `data/names.csv` and `data/tu_map.csv`.
- **What `--regenerated` waives.** It waives every address, size and `L` change whenever a generator input changed. What backs it is the self-hosted job's regeneration, which fails a row that differs (104,017 rows, 0 differences on this pull request). The `policy` job passes `--regenerated` only for a pull request from this repository, so a fork's pull request that changes the list fails.
- **Merge base.** The comparison is against the merge base, not the base branch's tip.
- **Statuses.** Only the six status letters are accepted.
- **Docs.** `docs/maintaining.md` no longer says the recon scripts waive nothing: `tools/recon/image.py` and `tools/recon/reflection.py` are generator inputs.
- **Done-when, as tests.** 500 rows moved `U` -> `L` alongside a comment-only change to a generator input fail without `--regenerated`, and status `X` fails.
- **Left out.** Modules the generator imports inside functions.

### R2-6: family reads pooled, seed drawn once (partial: R2-6 stays open)

- **Columns.** `data/family_reads.csv` gains `failed`, `seed` and `seed_from`. All 18 rows have `failed` filled. One row's seed is empty: 2026-11-24, `667037e7695c`, which recorded none.
- **When a family passes (review item 1: never looser than `main`).**
  - Within a release, a family passes only if no counted read of that release failed and the pooled one-sided 95% Clopper-Pearson upper bound is at most `READ_THRESHOLD` (10%).
  - A failed read fails the family for that release until the generator or its data changes.
  - [pass 0/20, fail 1/20] fails (1 of 40, bound 11.3%), and [fail, pass] fails too. Both are tests.
  - A release covers the generators and their data inputs.
  - A family whose reads all passed but sampled too few now says "read, none failed, too few sampled".
- **Seed drawn once, as far as a tool can enforce (review item 5).**
  - **Draw.** `family_read.py draw` derives the seed. It is the first 8 bytes of a SHA-256 over:
    - the family;
    - the release's file blobs at HEAD;
    - the commit `origin/main` names at the draw;
    - the number of earlier rows of the family.

    It records the commit in `seed_from`. Discarding the working tree and drawing again gives the same seed.
  - **Check.** `check` recomputes the seed of every row after `LEGACY_ROWS` = 18, the hand-written rows before the tool. That boundary is explicit in the tool. It fails a mismatch, dates that decrease in file order, and a sample other than 20 whose notes lack `sample size N because ...`.
  - **Hand-given seeds.** `refl_families.py --sample --seed N` warns that a hand-given seed is not a recorded read.
  - **Not enforced:** a session can still choose the commit it draws on, by drawing after `origin/main` moves or after another row is added. Committing the pending row before the sample is read is the convention, not enforced: a draw discarded before it is committed leaves no trace.
- **Still open.**
  - The per-function text hash for staleness (plan step 1).
  - The generated header comment (step 4).

  Both need generated sources regenerated.
- **Decisions.** `docs/reference.md` "Decisions made" has a new row for the 10% rule, and the R2-6 row's "how it is applied" is updated.

**Proposed CLAUDE.md wording** (not edited here). It replaces "20 random functions per generator release, pass or fail for the family":

> samples of 20 random functions, each with a seed `tools/family_read.py draw` derives from committed state and records once; a family passes a generator release (the generator and its data) when no read of that release failed and the one-sided 95% upper bound on its failure rate, pooled over the release's reads, is at most 10% (two clean reads of 20); after a failed read no re-read counts until the generator or its data changes

### Docs

- `docs/reference.md`: the ratchet paragraph, the two R2-6 rows and the function list paragraph.
- `docs/maintaining.md`: the function list check.
- `docs/commands.md`: regenerated.

**Second review, step 4: R2-18, R2-17, R2-16 (emulator half), R2-4 (#1163, 2026-12-10).**

### R2-18: a `proved` row whose cross-check did not complete

- **Table.** `data/equivalence.csv` gains two columns, filled for `proved` rows only:
  - `proof`: `walk` or `symbolic`;
  - `crosscheck`: `pass`, `inconclusive`, or `not completed (<why>)`.
- **The one-time fill.** `--evidence-from JSON --write` filled all 335 `proved` rows from `build/proof-roles/rejudge.json`, the JSON of the rules-13 run of #1158 that judged them.
  - Each row had to match its entry exactly on address, digest, verdict and detail (shortened), and all 335 did.
  - That file's entries carry no rules field, so the rules check of the fill then passed by default. Since the review, `evidence_plan()` refuses an entry without one, and `evidence_ok()` refuses one when recording.
  - Result: 169 `pass`, 152 `inconclusive`, 14 `not completed (time limit; 300 s)`. No verdict changed.
- **Fail-closed recording.** `evidence_ok()` now gates `record()`, `--write-from` and `--resume`. It refuses an entry when:
  - it has no rules number, or one other than today's;
  - it is output of `--prove-only` (entries are now marked as such);
  - it is `proved` without its proof and how its cross-check ended;
  - it is any other verdict with a proof or a cross-check (since the third review; `format_only()` likewise counts such a row as changed), so the two columns cannot be filled meaninglessly later.
  
  Nothing is written for a refused entry, and the run exits 1.
- **Not fixed here: nothing ties a recorded entry to a real run.**
  - A hand-made entry with the right fields is accepted.
  - Removing the `prove_only` key defeats that guard.
  - Only the re-judge halves catch a forged row. This is listed as a follow-up.
- **Reports.** `tools/progress.py` and the handoff line list the 14 not-completed rows apart. They still count as verified, as decided.

### R2-17: the small-body exception

- **Rule.** `Gate.small_body()` now also requires that `own_file_helpers()` can show the function's file holds no other code it may run.
- **A structural rule, not a search for names** (the second review of this pull request found the name search open to code defined through a macro, a `+[]` lambda, a function pointer or reference, and a type the body never names). Comments and literals are blanked, and both branches of every preprocessor conditional are read. The exception is granted only when the file holds:
  - (a) no function body but the function's own: every other `{` block must be a namespace or `extern "C"` block, a class, struct, union or enum body, or a data definition's `= {` initializer;
  - (b) no `#define` of any kind (since the third review: an object-like one may hold code too, `#define SCALE a*3+1`);
  - (c) no class, struct or union with a member function or special member written in it (any parenthesis, `~` or `operator` in its body);
  - (d) no lambda outside the function;
  - (e) no file-scope form it cannot recognise as a declaration: an identifier followed by `(` and then a name is a macro invocation, and so is a lone name. The function's own head is checked too;
  - (f) no `#include` but of a header: `<...>`, or `"..."` ending `.h` or `.hpp` (an `.inc` or `.cpp` may bring bodies; an include through a macro is not recognised).
- **Errs toward withholding.** Data definitions, plain structs, aliases and declarations withhold nothing. Anything unrecognised withholds. Code in included headers is not looked at (follow-up). How many hand-written files qualify today (no current row rests on the exception), counted over `src/**/*.cpp` outside the generated top-level directories (`clones`, `lifted`, `reflection`, `reflection_statics`, `reflection_types`, `tables`):
  - all 8,305 such files: 2,867 have a function body for which the rule grants the exception;
  - the 6,869 of them where an `fn_<addr>` definition is found (by `body_span()`): 2,336 qualify.
  
  An earlier figure, 2,301 of 6,716, left out every file with a generated directory's name anywhere in its path.
- **Tests.** Every case from both of the reviewer's probes is a test case, and all of them withhold the exception:
  - a helper, a template call, and a template specialised in the file;
  - an attribute before a helper;
  - `operator=`, and `operator+` as an operator;
  - `new (s) S;`, `S{x}`, and a member initializer calling an out-of-line member;
  - a member call, and an out-of-line member;
  - a function-like and an object-like `#define`, a constant one, `#define SCALE a*3+1`, and `#define CALLH H(3)` beside a header include;
  - an `.inc` include, a `.cpp` include, and an include through a macro;
  - a function, or a struct with a destructor, defined through a macro (also with a declaration between);
  - a macro invocation alone at file scope;
  - a file-scope lambda variable, a `+[]` lambda, and a lambda held by a wrapper type;
  - a function pointer and a function reference to a function of the file;
  - a destructor and a member function of a type the body never names (`auto s = Make(q);`);
  - an unnamed namespace, a using-declaration, a trailing return type;
  - a helper inside `#if 0`;
  - a conversion operator, a template class member;
  - a helper defined after the body.
  
  Four positive cases keep it: declarations only; header includes (quoted `.h`, `.hpp`, angle) and data; tables and constants in a namespace; plain structs, an alias and an enum.
- **Rows judged again** (`--rejudge --only`; all 8 rows that rested on the exception; all became `inconclusive`):

  | row | function | uses, from its own file | mutants rejected |
  |---|---|---|---|
  | `0x7100d1b8c4` | `CCharClassModifyBumpedActionTrack::refl_Construct` | the class and its constructor | 2 |
  | `0x7100437038` | `CChozoCommanderKiStrikeAttack::refl_CopyAssign` | `Assign` | 3 |
  | `0x71004370bc` | `CChozoCommanderKiStrikeAttack::refl_MoveAssign` | `Assign` | 3 |
  | `0x71006fdba4` | | `Run` | 3 |
  | `0x71000791a8` | | `Translation` | 2 |
  | `0x71003fa71c` | | `SetOthersFlag` | 3 |
  | `0x71011cc65c` | | `SetX<0>` | 2 |
  | `0x71011cca3c` | | `SetY<0>` | 2 |

  - The last two stayed `behaves` in the first version of this pull request, because the old test did not see `SetX<0>(`. They fell in this round.
- **Classification of all `behaves` rows.** I ran the classification over all of them: only those last two rested on the exception (fewer than 4 rejected). Every other `behaves` row has at least 4 rejected mutants, so the narrowing cannot change it.
- **Moves to drafts/.** All eight were `NON_MATCHING(functional)`. Like #1158, they left src/ through `drafts.py add` (`from` tag `review2-step4-r14`), and their rows were taken out with `--prune --write`.
  - `0x7100d1b8c4` was cut out of `src/game/CCharClassFireActionTrack/fn_7100cf7214.cpp`.
  - `0x71011cc65c` and `0x71011cca3c` were cut out of `src/game/GUI/CDisplayObject.cpp`, whose other six setters stay.
  - The trimmed drafts keep only what each needs. The two record assignments are in one draft each.
  - Status M goes from 330 to 322; these eight become U.

### R2-16, the emulator half: function-local statics

- **Problem.** The emulator test places a function-local static of ours at the original's address, so both runs read the original's bytes. A static whose initial value differed therefore passed.
- **Object reading.** `asmdiff.read_object` now gives each function the `_ZZ`/`_ZGV` objects its relocations name (`ObjFunction.statics`).
- **Digest "a3".** It covers each such static's kind of memory, its bytes and its relocations.
  - `--restamp --write` moved all 716 rows from "a2" to "a3", 0 refused. 59 of the rows name statics.
  - `restamp_plan` accepts an "a2" digest of today's code as an old format.
- **Value check.** Before any proof, `static_verdict()` compares each placed static with the original's (`asmdiff.compare_static`, check.py's comparison).
  - A difference makes the verdict `fail`, and a comparison that cannot be made makes it `inconclusive`.
  - The detail names the static and never the bytes.
  - Mutants are not checked this way, so the mutation gate counts as before.
  - 0 rows touched, as stated in the deviation above.

### Raising RULES without a full re-judge

- **Carry.** `--carry --write` writes `data/equivalence_kept.csv`: the rows under rules 13 that `carried()` says the rise to 14 cannot change. The result is 708 rows. The 8 small-body rows were judged again instead (above).
- **Pinned to this rise** (the review). `CARRY_FROM, CARRY_TO = 13, 14`.
  - `--carry` refuses (exit 2) under any other RULES. Its message says a new rise must write its own predicate and have it reviewed.
  - `carried()` keeps no row of another rules number.
  - `carried()` takes the statics check's result and keeps a row only when it is `STATICS_AGREE`: the function was found, and `static_verdict()` refused none of its statics. A `None` (not checked), a reason, or a function not found refuses.
  - The tracked-file test passes `STATICS_AGREE` for the kept rows, because the statics half needs the dump and a build. The comment says so, and `--carry` checked it when it wrote the file.

### R2-4: the re-judge's two halves (`.github/workflows/check-local.yml`)

- **Pull-request half,** switched on by `SELF_HOSTED_EQUIV_PR` = `true`. It fails closed.
  - The hosted `changes` job lists every claim row the pull request adds or changes (`equiv_audit.py changed`), uncapped. Separately, it lists the rows whose digest format alone changed, with verdict, rules and detail alike (`format_only()`). Their `proof` and `crosscheck` may be filled only where the old row had both empty (this pull request's one-time fill); a changed proof or cross-check is a changed row.
  - The self-hosted step's `equiv_audit.py pr-rows` verifies each format-only row on the code `src/` compiles to (`restamp_verified()`): the base digest must be an older format's digest of the code, and the head digest today's. A row it cannot verify counts as changed.
  - More than 12 changed rows fails the step, and it does not sample. A full re-judge by hand is then required. The step passes past the cap only when both hold (`over_cap_accepted()`, tested on its own):
    - the label `equiv-full-rejudge-read` is on the pull request;
    - a `workflow_dispatch` run of `check-local.yml` on exactly the pull request's head commit concluded `success`, with its `re-judge verdicts` job `success`, not skipped. The step looks it up with the gh CLI under `actions: read`, given to the check job only.
    
    A push after the label changes the head, so the step fails again. With both, the step still judges a fixed 12. `docs/maintaining.md` says what is checked and what the maintainer must still read: the run's counts, and the branch's own workflow and `equiv_audit.py`, which the dispatch run executes.
  - A `changes` job that did not succeed fails the step, because the rows are unknown.
  - When a proof tool changes (`EQUIV_TOOLS`), the step also judges 4 unchanged rows. They are sampled by the merge base and the pull request's number, so pushing more commits does not draw them anew.
  - **Worst case, which fits the step's 210-minute timeout.** That is 16 rows, each stopped at 240 s in pass 1 (`--budget 40`, whose cross-check stops at 200 s, before the limit) and at 480 s in pass 2: 16 × 720 s = 192 minutes, plus the build. The check job's timeout went from 180 to 390 minutes.
  - A function stopped at the limit is "not reproduced", so it gets pass 2 and fails if still stopped.
  - For this pull request: 0 claim rows changed beyond the format-only ones, and those (the restamp plus the evidence columns) are verifiable.
- **Nightly half,** switched on by `SELF_HOSTED_EQUIV_NIGHTLY` = `true`. Each night it judges one seventh of the claims by the sha256 of the address (`run --rotate 7`), so every row is judged once a week. The owner kept it off.
- **By hand.** A `workflow_dispatch` with `rejudge` ticked judges every claim, whatever the variables say. Its timeout is 600 minutes.
- **Old variable.** `SELF_HOSTED_EQUIV` is no longer read.

**What "checked" proves: one tag one function, GOT bounds, memory kinds, static values; jump-table bound fixes (#1161, 2026-12-10).**

Step 3 of the second review's plan: R2-14 (a reference counted as checked could name something the original does not have) and the matching half of R2-16 (a static's initial value was compared by nothing). It also fixes two leftovers of #1158 in `AbiFacts.checked`. The emulator half of R2-16 is left for step 4.

This pull request changes tools, their tests, one data file (`data/got_bounds.csv`, addresses only) and one workflow line. No `src/`, `drafts/` or generated file changes, and no function changes status.

### R2-14: what a checked reference proves

**Tags: one tag, one function** (`check.py`: `tag_conflicts`, `tag_names`; `asmdiff.symbol_match`, `tagged_by_name`)
- A symbol reaches an address *through a tag* when that address does not come from the function's own last name being exactly `fn_<addr>`. That covers:
  - a tag identifier `<Tag>_fn_<addr>` in a scope or template argument;
  - an identifier that is exactly `fn_<addr>` but is not the function's own last name: a scope `fn_X::foo()`, or a lambda or local class inside `fn_X`. The demangled last name decides (`asmdiff.own_last_name`).
- The check collects every such symbol, defined or named by a mapped function's relocations, together with every other definition mapped to the same address. Per address they must be one function, compared by full demangled name, so a constructor's C1 and C2 fold into one.
- One exception, for references only: an `fn_<addr>` that is a template argument's value (`UnkMapIter<120u, &fn_X(void*)>::Advance()`, a pointer to fn_X) is no tag. Such a reference never resolves to X: the resolver maps a referenced symbol by its whole name, never by `symbol_match`. A *definition* of such a symbol is still a tag, since `diff_functions` maps it to X. Five such references exist today; without this exception they were the only new `TAG` lines.
- A second name prints `TAG <addr> <names>` and fails the run. The identification samples are left out, as for `DUPLICATE`.
- `_ZT` symbols are left out of the references: a class's tables are objects, and a thunk's mangled name holds the name of the function it adjusts for, so a tag in it names that function, not the thunk.
- **Measured in report mode first.** One address in the tree breaks the rule outside the samples: 0x71000e872c.
  - `src/base/reflection/CVariable/CVariable_Init_ovb0136.cpp` calls the descriptor constructor through the tag `UnkRefl_fn_71000e872c`.
  - `src/reflection/class_descriptors_00.cpp` defines the same constructor under its real name.
  - So this is one function under two names, not a wrong function. The source cannot easily name `CVariable::refl_Description`, because that type is local to the generated file.
  - It is recorded in `KNOWN_TAG_SHARES` with that reason, one row, and prints as `TAG-KNOWN`. The row passes only while the names found are exactly the two recorded ones.
  - The three own-name-plus-tag collisions are all in `src/flag_id` samples.
  - With the wider tag spelling, no symbol whose exact `fn_<addr>` is not its own last name is defined today, and the run still shows only that one `TAG-KNOWN`.
- **The plan's 2,723.** That figure is a source-text count: tags that appear as the argument of more than one template (a traits struct plus a function template). At the symbol level every tag address has one template shape, so the rule, which works on symbols, covers what the plan meant.
- Enforcing the rule therefore demotes nothing and needs no source change.
- The "symbol the tree defines is resolved by where its definition was compared" half needed no new code:
  - a reference resolves through a tag only when it is defined in the same object, and then by its compared address;
  - a reference across objects never resolves through a tag.

**GOT: position decides** (`asmdiff.Original.got_bounds`, `got_cell`, `check_relocs`)
- `data/got_bounds.csv` records the original's `.got` for 2.1.0: start 0x7101cb9f90, end 0x7101d40a20.
  - The start comes from the dynamic section: DT_PLTGOT plus the `.got.plt` cells.
  - The end is one cell past the last cell the code loads as a slot. Every cell before it is loaded by an `adrp` + 64-bit `ldr`, 68,946 slots in all.
  - The run of relocated cells goes on to 0x7101d46060, with 2,760 more cells that no code loads. Those are data. The file records the run's end too, and a record whose start or run disagrees with the dynamic section stops the run.
- A GOT reference is read through `got_cell`, which answers only inside those bounds. A cell outside them is a `RELOC ... got` line that says so.
- The mirror case: a plain reference to an address in the GOT is a `RELOC ... got-direct` line, whether it is a paired `adrp` + lo12, a page-only `adrp` or a low-bits-only lo12. For a paired one the address the original encodes decides; for an unpaired half, the address of ours that it resolves to.
- `got_slot` keeps answering for any relocated cell. Vtable entries, the PLT and the generators read cells through it, so restricting it would have changed the generators' output.
- `name_check.py --strict` now lists the targets read through more than one cell (`GOT-SLOTS`), as the plan asked, but **reports them only**. The first run found 5 such targets, and in each case both cells lie inside the original's own GOT: two symbols the linker put at one address each have their own slot. So "one target, one slot" is not true of the original. The bounds are what refuse a pointer variable.

**Strings, constants and our own objects: the same part of the module** (`Original.region`, `asmdiff.REGIONS`, `ObjReloc.home`)
- The module's segment map tells apart only three parts: the read-only segment, the writable segment's initialized part, and its zero-filled rest. The initialized part holds `.data.rel.ro`, `.got`, `.init_array` and `.data` alike; nothing here tells those apart.
- The bytes of a string literal or constant-pool entry must lie in the original's read-only segment. The same bytes in the writable segment are a mismatch.
- An object our object defines, when a reference resolves to it, must lie in the same part of the original:
  - `.rodata` in the read-only segment, which holds no relocation at all in the original;
  - `.data.rel.ro` (it is relocated) and `.data` in the writable segment's initialized part;
  - `.bss` in the zero-filled rest.

**First run**: no violations of the GOT or memory-part rules. The run checked 583,616 references and found 0 mismatches. Every one of the 190,306 GOT references matched code makes reads a cell inside the bounds. The unchecked counts equal the ceiling: 4,494 hand-written and 24,932 generated.

**Documentation**: the `target_resolver` sentence in `check.py` (formerly line 341) now says that a match proves the address, not the name. The stale paragraph of `docs/reference.md` that #1119 left behind now describes:
- the own statics `check.py` compares since #1119;
- what a checked reference proves since this pull request.

The module docstrings of `check.py` and `asmdiff.py` say the same.

### R2-16, the matching half (`asmdiff.compare_static`, `check.static_values`)
- `read_object` can also return each function-local static and guard (`_ZZ...`, `_ZGV...`) our object defines: the kind of memory, its initial bytes, and the relocations in it.
- For each reference a matching function makes to one of them, the check compares our static with the original's object at the address that function encodes. This covers inline-function statics (`RelocReport.statics`) and a function's own statics (`.owned`). It requires:
  - the same part of the module;
  - the same bytes outside relocated fields;
  - each relocated 64-bit field naming the same target as the original's cell.

  A field whose symbol nothing resolves counts as a difference. The bytes compared are our static's length, not the original object's size, which the binary does not record.
- A difference is a `RELOC ... static-value` line on that function, which then stops being `O`.
- A static of ours in `.bss` must be zero-filled in the original.
- `check.py` prints how many initial values it compared and how many differed. **First run: 14,254 compared, 0 differed.**
- **What today's tree exercises.** It only ever compares zero-filled `.bss` statics of matching functions: 11,589 such statics lie in `.bss`. The 5 statics in `.rodata` belong to `m`/`M` functions, so they are not compared. The non-zero bytes path and the relocated-field path are therefore covered by unit tests only.

### Leftovers from #1158 (`tools/abi_facts.py`)
- **(a) Width.** Each value number now carries the width of the operation that made it (`Insn.widths`, `Insn.index`, `read_value`, `copied`).
  - A `cmp w<i>` bounds an index loaded as `x<i>` only after a 32-bit write or a zero extension has made the upper half zero: `mov w,w`, `uxtw`, `and #0xffffffff` or `ubfx #0,#32`.
  - The load's index must be `x<i>`, or `w<i>` with `uxtw`. Any other extend, `sxtw` included, is refused.
- **(b) Branch targets.** `tables_agree` decides the bounds of a function's jump tables together.
  - Every `br` that `jump_table` takes for a switch must have its table read with its own bounds check's count.
  - No target of any of those tables may land inside any check's stretch. The stretch runs from after the first instruction of the check's block up to and including the `br`.
  - Otherwise no table of the function is trusted.
  - The docstring argues why deciding them together is sound: take the first dispatch that reads past its count.
- `CACHE_VERSION` is now 20.
- **Facts diff, v19 against v20, all 103,481 functions.** Main's code was run fresh against this branch and the facts compared field by field. Only `upper`, the bound, changed, and only in 3 functions, where it grew:
  - 0x7100650d20 and 0x710073d900 (x1);
  - 0x71008008b0 (x3-x7, v0-v7).

  In all three, rule (b) refused: another `br` that `jump_table` takes for a switch has no table that can be read. Rule (a) changed no function: every bounds check in 2.1.0 already zero-extends.
- **Verdict rows.** None of the 716 rows of `data/equivalence.csv` is one of the three functions or a direct caller of one. The only direct caller of the three is 0x71007fefc4, which has no row. No row's inputs changed, so nothing was judged again and RULES stays 13.
- The review fixes (second commit) leave `tools/abi_facts.py` alone: `CACHE_VERSION` stays 20 and the facts are unchanged. Their `asmdiff.py` and `check.py` changes reach `check.py`'s diff cache through its digest of the tools.

### Tests (no game data)
- `tools/tests/test_checked_proves.py`:
  - **GOT:** a slot inside the GOT is checked; a pointer variable outside it is a mismatch; a plain address into the GOT is a mismatch, paired or as a page-only or low-bits-only half, each with its control; `slot_conflicts`.
  - **Bounds:** the record agrees with the dynamic section, or the run stops.
  - **Memory parts:** a literal for a writable array is a mismatch; an object we define is held to its part; a `.data.rel.ro` object matches the writable segment and not the read-only one.
  - **Static values:** the review's pair, 5 against 7, is a mismatch and the control passes, with the compared and differed counts; a static in `.bss` needs a zero-filled original; relocated fields are compared by target; `static_values` demotes the function and takes the reference out of the unresolved count.
  - **Tags:** `symbol_match`; `tagged_by_name` (a scope `fn_X::foo()` and a lambda in `fn_X` are tags, the function's own name is not, a template argument's value is a tag as a definition and not as a reference, which the resolver does not map); a second member of a class named for its constructor fails, by definition, by reference and by own name; one function under one tag passes; the samples are left out; the recorded share passes only as recorded.
- `tools/tests/test_proof_pairs.py` (`JumpTables`):
  - a 32-bit compare of a 64-bit index is refused;
  - an index rewritten between the check and the load is refused;
  - a sign-extended index (`[x9, w0, sxtw]`) is refused;
  - copy chains (`mov w8, w0` then `mov x0, x8`, and `uxtw`) are accepted;
  - a table target inside a check's stretch is refused, with its control;
  - another switch whose table cannot be read refuses;
  - another switch whose dispatch parses but whose targets are unknown (it loads a register its check did not bound) refuses, with its control.

  The "read in full" fixture now zero-extends x0 first, as Clang does.
- `.github/workflows/check-local.yml`: `data/got_bounds.csv` is added to DECOMP_PATHS, which `test_decomp_paths` requires.

### Verified by running, and by reading
- **Run:**
  - the full tool suite (2,684 tests);
  - `check.py --version 2.1.0 --update`: O 96,767, m 672, M 330, W 1. No status changed; no REGRESSION, DUPLICATE, RELOC, TAG, EQUIV, STATIC or UNCHECKED lines; one `TAG-KNOWN`; static values 14,254 compared, 0 differed;
  - `name_check.py --strict`;
  - the facts diff;
  - the gates: `decl_check --strict` PASS, `struct_check` PASS, `fakematch --unset --strict`, `rename --check`, `policy_check` (tree and `--base`), `gen_commands --check`, `drafts build-check`, `documented_unknowns --check`.
- **Read, not run:** the soundness argument of `tables_agree`.

### What remains
- The emulator half of R2-16 belongs to step 4: the same comparison in `equiv_test.py`, the digest, the mutation gate, and the rise of RULES.
- `trymatch.py` does not run the tag check or the static-value comparison, which need the whole tree or object. A worker sees a static-value or TAG failure only at `check.py`. A follow-up.
- The recorded share at 0x71000e872c goes when the CVariable source can name the descriptor type.

**Proof roles joined with a rule table; callee arguments compared by a bound (R2-1, R2-21) (#1158, 2026-12-10).**

The fixes for the two High findings of the second review: R2-1 (the proofs' operand roles came from capstone alone, and capstone 5.0.7 misreports some forms) and R2-21 (the proofs compared callee arguments by an estimate of what each callee reads, not by a bound).

The whole verdict table has been judged again under rules 13 (`equiv_test.py --rejudge --write`, one run of about 8 hours). The 12 functions marked functional whose `behaves` verdict fell have moved to drafts/. Details are under "Verdicts" below.

### Operand roles (R2-1)
- `tools/dread/renaming.py` takes each register operand's role from two sources: capstone and a rule table (`rule_roles`).
  - Where the two agree, that role is used.
  - Where they disagree, the operand counts as both read and written.
  - The exception is the reviewed forms capstone 5.0.7 gets wrong (the 32-bit `adds` with an immediate, the list registers of a structure load). There the rule decides.
- `tools/abi_facts.py` takes reads as the union of both sources, and keeps two sets of writes:
  - *sure* writes, where both sources agree. These are used for liveness and the result scans.
  - *possible* writes, where either source reports one. These are used for callers' evidence, `held` and `untouched`.
- Capstone is pinned to 5.0.7 in the CI and documented install lines. `tools/dread/capstone_pin.py` refuses another version at run time with an install hint. `DREAD_CAPSTONE_UNPINNED=1` admits another version only in the sweep's `--write` path, which regenerates the expectation files and records no verdict; everywhere else the version is refused, whatever the variable says.

### Callee argument bound (R2-21)
- Each function's facts now carry `bound` beside `args`.
  - `args` is the estimate. The lifter still uses it.
  - `bound` is an upper bound, from the same liveness pass run conservatively. It counts as reading every argument register:
    - a call that names nothing;
    - a `br` whose jump table is not read in full. The bound takes a table's entry count from its bounds check only (`AbiFacts.checked`):
      - a `cmp` with an immediate, whose first following branch is `b.hi` or `b.hs` with no flag write between;
      - code straight from the start of the check's block to the `br`;
      - the load's index holding the value the check compared, by value numbering over that stretch.

      Otherwise the `br` is an indirect call. The estimate keeps its old count rule, so the lifter's facts do not change;
    - a callee without facts;
    - a system call;
    - a variadic import;
    - an import that takes a named type by value. 26 of the 399 imports with a signature do this, all of them handles or enums. The known one-word handles are excluded.
  - The earlier guesses about switches and about "a class by value is one register" are gone from the bound.
- The walk proof and the symbolic proof compare call arguments by the bound.
- The emulator test varies the bound-only registers last. If the two runs agree on everything else and differ only in a register the bound holds and the estimate does not, the verdict is *inconclusive*, not *fail*.
- The facts come from the complete table, so a verdict no longer depends on the order functions are judged in.
- `CACHE_VERSION` is now 19 (18 before the jump-table check) and `SHAPE_VERSION` 5.
- `RULES` is now 13, and `data/equivalence_kept.csv` is emptied: every row is judged again.

### Tests
- `tools/tests/test_proof_pairs.py`: the review's pairs as instruction words, with their controls.
  - R2-1 groups (a) to (d), and R2-21 pairs 1 to 6, are refused.
  - The six scratch-register cost pairs are refused under the bound and proved under the estimate.
  - Each control is proved.
  - Jump tables, as synthetic instruction words: a table read in full (with `b.hi` and with `b.hs`), and the three refusals (a compare of another register, a compare followed by `b.ne`, a compare in an earlier block).
  - A system call bounds every register.
  - The bound of a call cycle: the call that closes it finds its callee without facts, so the bound takes every argument register.
- `tools/tests/test_equiv_undefined_args.py`: `Machine.call` records a bound-only register for a known callee whose bound exceeds its estimate, and none when the two are equal.
- `tools/tests/test_roles_sweep.py`: an encoding sweep. For three slices of the instruction space, it records the walk's and the facts' roles for every pattern and compares them with committed expectations (`tools/tests/data/roles_sweep_{1,2,3}.txt`, about 2 MB, our own text, no game bytes).
  - Slice 1 runs in the normal suite and takes about 5 s.
  - All three run with `DREAD_ROLES_SWEEP=all`. The hosted build job sets that variable on a push to main and on a manual run (about 30 s more).
  - Its `Pin` tests cover the pin: the variable alone does not admit another version; the `--write` path does.

### Measurements
- **The facts table.** The new v18 table equals main's v16 in `args`, `wide`, `fwd`, stack and `open` for all 103,481 functions.
  - So gen_lift's inputs are unchanged, and `src/lifted` would not differ. `untouched` and `held` are identical over all 36,878 lifted functions.
  - The bound exceeds the estimate in 31,338 functions, and covers x0-x7 and v0-v7 in 12,131.
- **The jump-table check (v19 against v18)** changes only `upper`, the bound's own liveness, and only in 11 functions:
  - 0x710015afd0, 0x71001cef80, 0x71002323e0, 0x7100248e50, 0x710030b448, 0x710039c074, 0x7100800d78, 0x7101154024, 0x7101216a78, 0x710121c0e8, 0x710121d88c.
  - Every other field of every function is unchanged.
  - The reviewer's five are among them. The other six have a table whose bounds check cannot be tied to the load's index within one straight stretch:
    - in four (0x710015afd0, 0x71001cef80, 0x710030b448, 0x710039c074), the code after the bounds branch is also reached by a branch from elsewhere;
    - in 0x7100800d78, the index is copied in another block;
    - in 0x7101154024, the flags come from a `ccmp`.

    Counting such a `br` as an indirect call only widens the bound.
  - Of the 341 tables the estimate reads, the bound reads 313.
  - None of the 716 verdict rows is one of the 11 functions or calls one of them directly. check.py calls a row stale on its RULES number or on the digest of our compiled function, not on the facts cache's version. So no row's inputs changed, RULES stays 13, and no verdict is judged again for this.
- **The review's scan of the 348 proved rows** now flags 0 functions (1 before: class (a), the 32-bit `adds`). Three callers still do not decode in full, as before.

### The review's pairs, before and after
| Set | Before (main) | After |
|---|---|---|
| R2-1 groups (a) to (d) | proved | refused |
| R2-21 pairs 1 to 6 | proved | refused |
| Six scratch-register cost pairs | proved | refused (proved under the estimate, as the test shows) |
| Their controls | proved | proved |

### Verdicts
The table is judged again under rules 13, and the re-judge took out 274 rows. By design, a run takes out any row it does not record again. A later `--prune` took out the 12 rows of the functions moved to drafts/.
- **238 inconclusive rows of minor functions** (rules 11; 221 of them current through `data/equivalence_kept.csv`, which rules 13 empties). The run returned "not registers ... not judged" for all 238: the difference is operations in 132, control in 81, conditions in 17 and calls in 8. Their functions keep status m as tier 3.
  - So the share of m functions with a row falls from 664 of 672 at main to 426 of 672 here.
- **The 29 fail rows.** All were rules 11 and all were on M functions. None is recorded again as anything: the run returned "not registers ... not judged" for 15 (operations 7, control 4, calls 4), and the other 14 were not in the run.
- **7 more inconclusive rows** of rules 11.

| Verdict | Before (1002 rows) | After (716 rows) |
|---|---|---|
| proved | 348 | 335 |
| behaves | 301 | 289 |
| tested | 59 | 55 |
| inconclusive | 265 | 37 |
| fail | 29 | 0 |

**Proved rows that fell (13).** All 13 functions stay in src/ as minor. They are now tier 3 and no longer count as done; check.py does not fail them. Each row below gives the call and the register the bound added. In each, the two builds disagree on that register at the call and agree on everything the estimate held, so the walk or symbolic proof refuses and the emulator test is inconclusive.
| Function | Falls to | Cause |
|---|---|---|
| fn_71001d8000 | inconclusive | v3 at its first call (to 0x7100076020) |
| fn_710038f50c | inconclusive | v3 at its second call (to 0x71006f4b0c) |
| fn_71003daa70 | inconclusive | v3 at its second call (to 0x7101173914) |
| fn_710046971c | inconclusive | v2 at its third call (to 0x7100360b84) |
| fn_71004da7dc | inconclusive | v1 at its seventh call (to 0x71007c3a38) |
| fn_71004e2000 | tested | the symbolic proof refuses: at a block the original holds a v2 value that no register of ours holds. The emulator test passes |
| fn_710060ce44 | inconclusive | v3 at its fourth call (to 0x710119438c) |
| fn_71006d51a4 | inconclusive | v1 at its second call (to 0x71006d6038) |
| fn_71006fe9d4 | inconclusive | v2 at its third call (to 0x71002adc8c) |
| fn_710073f888 | inconclusive | the proof refuses under the bound; the emulator test covered only 26% of the original's instructions |
| fn_71007e3f6c | inconclusive | v0 at its fourteenth call (to 0x71000839a0) |
| fn_7100e3c6a0 | inconclusive | v2 at its second call (to 0x71000803a4) |
| fn_71012004ac | inconclusive | v5 at its first call (to 0x71011cdc30) |

**Behaves rows that fell (12).** The functional mark needs a `behaves` verdict, so these 12 left src/ for drafts/ through `drafts.py add` (`from` tag `proof-roles-r13`).
- Nine fell on a register only the bound holds:
  - `fn_7100474760`: v2.
  - `fn_71005cfdc0`: v1.
  - `fn_7100767ba0`: v3 at the call to `rand`.
  - `fn_7100a48994`: v0 at a call to 0x71000839a0.
  - `fn_7100a4c170`: v0 at a call to 0x71000839a0.
  - `fn_7100afa6ec`: x8 at the call to `nn::util::GenerateUuid`.
  - `fn_7100d7b540`: v1 at a call to 0x7100d69400.
  - `fn_7100e134a4`: x8 at a call to 0x7100066920.
  - `fn_710111ad64`: v0 at a call to 0x71000839a0.
- Three now report that a mutant passes too: `fn_71002afea8`, `fn_710041c498` and `fn_7100b41e84`. Bound-only registers are now varied last, which changes the input search, and here it no longer finds an input that tells the mutant apart.
- Two were cut out of shared files whose other functions stay in src/: `fn_71002afea8` from `src/game/UnkNavMeshCell.cpp` and `fn_7100d7b540` from `src/game/CEntity.cpp`.

**Tested rows that fell (5)**, all to inconclusive on a bound-only register. A tested row claims nothing, so nothing moves.
- `fn_710023b424`: x8.
- `fn_71009931f4`: v2.
- `fn_7100b2eaac`: x8.
- `fn_7100d45790`: v0.
- `fn_7100e3cee0`: v2.

**Statuses** (`check.py --update`):

| Status | Before | After |
|---|---|---|
| O | 96,783 | 96,783 |
| m | 674 | 674 |
| M | 342 | 330 |
| W | 1 | 1 |

No REGRESSION, DUPLICATE, RELOC or EQUIV line. `lost_matches.py` reports no lost match.

### What the bound costs
- 13 of 348 proved rows (3.7%) and 12 of 301 behaves rows fall, as listed above.
- Nearly all fall on a register the bound adds at an indirect call or at a callee whose estimate leaves it out: mostly a vector register, in a few cases x8.
- Each could come back to proved through a narrower bound, from callee facts read rather than estimated. None can come back through the estimate.

**Record five owner decisions of 2026-12-09 (second review) (#1160, 2026-12-09).**

Records five owner decisions of 2026-12-09 in `docs/reference.md`, "Decisions made", as five rows after the 2026-12-08 ceiling rows. They answer the second review's plan:

- R2-21: a pair is not `proved` under an estimate of what a callee reads; the proofs compare call registers by an upper bound (being built in #1158, not merged; the row says the tools do not enforce it today).
- R2-4: the verdict re-judge is on for pull requests only; the nightly re-judge stays off; not switched on yet, it follows the proof fixes.
- R2-18: a `proved` row may stand with a cross-check that did not complete; such rows are listed apart in reports.
- R2-17: two rejected mutants suffice for a small body, only where it calls no helper of its own file.
- R2-6: a family's sampled reads are counted all together with an upper bound reported; no re-read after a failed read until the generator or its data changes; each read's seed is drawn once.

Docs only. Not decided and left out: a memory limit for compiling model output (awaits the owner). `docs/HANDOFF.md` is untouched: its pending list does not hold these five. `CLAUDE.md` is untouched (see the report on its proof-tier paragraph).

policy_check (tree and `--base origin/main`) and `gen_commands --check` pass.

**Second review, step 2: small fixes (R2-3, R2-11, R2-15, R2-19, R2-20, R2-12) and R2-2's documents (#1157, 2026-12-09).**

### R2-11. The tracked ruleset says what the live one says

`gh api repos/var-flotsam/dread-decomp/rulesets/25357601` was read back on 2026-12-09. The live ruleset already has `strict_required_status_checks_policy: true`, so "merge only when `CLEAN`" tests what it says. `.github/rulesets/main.json` now carries exactly the live values in the fields it sets: `strict_required_status_checks_policy: true`, `do_not_enforce_on_create: false`, `required_reviewers: []`, `require_extra_approval_for_unattributed_changes: true`. The live ruleset was not changed. `docs/maintaining.md`'s ruleset table names the strict setting and that the live ruleset is the authority. Tool test (`tools/tests/test_workflow_triggers.py`, `Ruleset`): the file parses and the strict flag is true, offline. Not done here: the nightly comparison with the live ruleset (a follow-up).

### R2-2 step 7. The ceiling rules say one thing (documents only)

`docs/reference.md`, "Decisions made": a new row records the owner's approval of 2026-12-08 of two more standing classes for `--raise-reloc-ceiling`: (iii) a function's own local static and its guard, on per-site checks (writable data, no other symbol or named global at the address, guard paired with its static); (iv) a function's own switch value lookup table (the compiler's private table for that function, the original's bytes equal ours over the whole table, no other function of the original reaches it). Still not approved: template-instance calls and a string-id table helper static with a destructor. Only the coordinator runs the flag, never a worker. The 2026-12-04 row points to it; the 0x710049a664 row says its own statics are now in class (iii); the "Relocation check limits" paragraph no longer says the flag is for "a function's own local static" without the class rule, and names the classes and who runs it. `docs/HANDOFF.md`'s hand-kept "Needs the owner" and "Owner decisions pending" lines no longer list a function's own local statics as pending (the lines are above the generated block).

`docs/reviews/2026-12-01/followups.md`'s dated "Needs the owner" list gets a short dated note that the owner decided the own-local-static ceilings on 2026-12-08. Stale figures corrected: the unchecked-relocation totals are now 4,494 hand-written and 24,932 generated (29,426), confirmed by summing `data/reloc_ceiling.csv` and by this branch's `check.py` run; the proved rows that stop on the cross-check's bound are 14, not three (counted in `data/equivalence.csv`: "cross-check not completed", one on memory, 13 on time), in `docs/reviews/2026-12-01/followups.md` and the same sentence in `docs/HANDOFF.md`.

### R2-3. The derived files must be committed

The self-hosted step after `check.py --update` compares `data/functions`, `data/inline_statics.csv` and `data/reloc_ceiling.csv` with the commit, and names the file that differs and the command that fixes it (`python tools/check.py --version 2.1.0 --update`). Since `--update` lowers a ceiling above its count, slack in the committed ceiling file now fails too. Tool test (`DerivedFiles`): fails when one of the three paths is missing from the step.

Before the change, `check.py --version 2.1.0 --update` was run on this branch's base (`origin/main` at 4c4d1d0b6): it changed nothing in either file, so `main` does not start red. Not observable here: the step itself runs only on the self-hosted runner.

### R2-15. A function's own static at two addresses fails

`check.py`: `owned_statics` no longer discards `OWNER_DISAGREES`. Each of the owning function's references to a static it names at two addresses becomes a `static` mismatch (a `RELOC` line; the function is not `O`), the function stops being an owner of its other statics, and the run prints `STATIC <addr> <name>: its own function names it at ...` and fails (counted with the other static failures; not for report-only generated directories, whose mismatches are reported only, as before). `name_check.py --strict`: a static whose references all lie in one source (a function's own static, or a file-local one) at two addresses now fails; only an inline function's static that differs between sources stays reported only. Tool tests: `test_reloc_verify.OwnedStatics.test_an_owner_naming_its_static_at_two_addresses_is_a_mismatch`, `test_name_check.Inconsistent.test_a_static_at_two_addresses_in_one_source_fails`.

Run once here: **it demotes no function.** `check.py` found no owner whose references disagree (0 such problems on `main` and on this branch), and `name_check.py --strict` reports 0 names at more than one address and 0 inline-function statics that differ. The four functions of #1125 (0x710046534c, 0x710050b928, 0x71005c3160, 0x71010885d0) stay `O`.

### R2-19. A base change runs every check again

`check-local.yml`, `build.yml` and `policy.yml` run on `pull_request` types `opened, synchronize, reopened, edited`; a base change is an `edited` event, so it starts new runs that diff against the new base. No job is skipped on other edits (a title or description edit runs everything again). In `check-local.yml` and `build.yml` a base change cancels a running run of the old base, and any other edit does not (it waits behind the running one): `cancel-in-progress` is `${{ github.event.action != 'edited' || github.event.changes.base != null }}` (`build.yml`) and `${{ github.event_name == 'pull_request' && (github.event.action != 'edited' || github.event.changes.base != null) }}` (`check-local.yml`, with R2-20). `docs/maintaining.md`: after changing a base, wait for the new runs; which runs cancel. Tool test (`Triggers`): the three workflows list `edited`, and the two concurrency expressions are exactly these.

Not verified, observable only after merge: that GitHub starts the three new runs on a base change, and how it evaluates the new `cancel-in-progress` expressions. That a base change carries `changes.base` and a title or description edit does not is reasoned from GitHub's documented `pull_request` `edited` payload, not observed. No YAML library is installed here; the edited files were checked by reading and by the offline tests, and the expressions use only the `github` context, which `concurrency` accepts.

### R2-20. A push on `main` is checked by tree, and not cancelled

The `changes` job's filter sets `paths=true` for every push, so the recorded-pass lookup decides: a push run skips the check only when a check with exactly that tree's inputs already passed. A cancelled or failed run leaves no record, so the next push run checks a tree containing its merge. The two optional steps (result-used facts, the function list's regeneration) are still decided by the push's range; the nightly runs both. `cancel-in-progress` is true only for pull requests (and not for their `edited` runs), so a running push or scheduled check finishes and a newer one waits. Tool test (`PushFilter`): runs the workflow's own diff script under bash in a made-up repository: a documents-only push gives `paths=true` and leaves `abi`/`fnlist` false, a push git cannot diff gives all three true, and a documents-only pull request still gives `paths=false` (skipped on Windows where Git's bash is not found; it ran here).

Measured context: over two weeks 34 of 434 push runs on `main` were cancelled, and every one was covered by a later completed check (longest gap 84 minutes), so this closes a mechanism, not an observed miss. Cost: a push run now checks unless the tree's inputs have a recorded pass from `main` (pull-request caches are not visible to `main`), as a source merge already did.

### R2-12 (the instance): moved to #1159

An earlier commit of this branch carried it; a later commit restores `main`'s two sources (no history rewrite), so this pull request changes no file under `src/`.

**One linker name, one operator* (second review, R2-12's instance) (#1159, 2026-12-09).**

Two units defined a global inline `operator*(const CVector3D&, f32)`: one linker name, two bodies with different returns (the Shelmit unit's returned a `CVector3D` in registers, the minimap's an `UnkMinimapVec3`). At `-O2` both inline away, so nothing showed; a linker would keep one body for both, and the other's callers would read their result from the wrong place.

- `src/game/CShelmitPlasmaRayAttack/CShelmitPlasmaRayAttack_Angle_l6b430c.cpp` drops its global `operator*` and includes `include/base/math/CVectorOps.h`, whose `operator*` is in namespace `base::math` (another linker name) and found by ADL. Its global `operator-` goes too: with the header included it would be ambiguous with `base::math::operator-` (the same body).
- `src/game/CMinimapManager.cpp`'s operator becomes the named inline `ScaledMinimapVec3`, used by its one caller (fn_7100ea3f7c). Making it `static` instead was tried and rejected: it reorders fn_7100ea3f7c (`KIND` order, 10 differing instructions).

**Sampled read of reflection-declared at generator c32dc44e3305: pass (#1156, 2026-12-09).**

Records the sampled read that #1155 owed: one row in `data/family_reads.csv`, `reflection-declared` at generator commit `c32dc44e3305`, **pass** (20 of 20).

**Which sub-families.** #1155 changed `tools/gen_reflection.py` and `tools/gen_classes.py`, so `tools/progress.py`'s `generator_state` marked `reflection-declared` (last read at `d251fedf7f4e`, #1152) as `changed`. That is the only sub-family with a recorded pass. After this row, `family_states` reports it as `passed`.

**Sample.** `tools/refl_families.py --sample reflection-declared --seed 20261210`, drawn once. It is `random.Random(20261210).sample` over the 13,003 functions (1,317,732 bytes) of the sub-family, sorted by address; the family's size is unchanged. The 20 are 1,240 bytes.

**The two comment checks, counted as fails where untrue.** Neither failed.
1. **Opening comment.** Every sampled source's opening comment now says three things, each true of all 20 sources:
   - the getter, the descriptor's functions and the attribute/field functions are static members;
   - `refl_GetDynamicClass`, where the source defines it, is a virtual member;
   - the descriptor constructor is CClass's.

   Every `refl_` function they define is declared `static` in the class header, except `refl_GetDynamicClass`, which is declared `const override`; the two sources with a nested tunable define both classes this way. Across `include/reflected`, no declared header has any other non-static `refl_` member. `ReflectedClass.h`'s opening comment now says the same.
2. **`pad_` mention.** None of the 42 class headers read (the sampled classes and their bases) mentions `pad_` arrays or has one. Across `include/reflected`, every header that mentions them has a `pad_` member, and no header without the mention has one.

**The 20.**
- **By role:** 5 refl_TypeOf, 2 empty refl_AddFields, 2 refl_Destroy, 2 refl_Hash, 2 refl_GetDynamicClass, 2 descriptor constructors, 1 each of refl_AddAttributes, refl_Equals, refl_CopyConstruct, refl_MoveConstruct and refl_CopyAssign.
- **By class kind:**
  - 8 timeline tracks and 3 events;
  - 2 runtime components (the grapple point components, with `PropertyBlackboardIds` by value);
  - 2 character-class components: CCharClassShineonAIComponent, which goes through CCharClassAIComponent, and CCharClassWeightActivatedPlatformSmartObjectComponent's `refl_CopyAssign`, the only sampled class from #1148's four regenerated files;
  - 2 nested tunables, whose hosts reach CCharClassAttack;
  - 1 attack;
  - 1 X parasite behaviour, with a vector of `CGameLink<CActor>` by value;
  - 1 abstract behaviour-tree node.

Each was read on its own text, its class header and its whole base chain, with the types of members held by value.

**Documented unknowns.** 18 of the 20 reach them, each with its comment directly above it and its row:
- IAllocator's five slots;
- 12 also CVariable's and CFunction's;
- 2 `CActorComponentDef::field_0x21`;
- 1 CCharClassAIComponent's eighteen and `CPerceptionRuleSet::field_0x39`;
- 3 CCharClassAttack's nine.

None fails a function.

**Verdict:** pass, 20 of 20.

**Close calls, not counted:**
1. **"ReflectedObject's".** The new comment's parenthesis calls `refl_GetDynamicClass` "ReflectedObject's", but no sampled class derives from `base::reflection::ReflectedObject`, which CClass.h describes as a stand-in for a reflected object's virtual interface. Every root read declares the getter first, as ReflectedObject does, and no declared root puts its destructor first. I read the parenthesis as naming the slot, not a base class (20). If the owner reads it as claiming a base class, this would be a fail on all 20.
2. **`fn_` declarations the rule does not reach,** in headers that are in reach:
   - `CRntVector.h`'s operator new and delete spelled by address (20);
   - `CVector.h`'s one (4);
   - `CFilePathStrId.h`'s one (1);
   - `UnkGameBlackboard.h`'s one (2).
3. **`GameBBPropDef`.** It is the type of `CGameBBPropID`'s pointer member and has `vf_` slots, but a pointee is not in reach (2).
4. **`WeakHandle`.** Only forward-declared in reach; its definition derives from `UnkRefObject` (3).
5. **StringPoolStorage's aligned storage**, reached through CStrId (most of the 20).

**Noted outside reach** (all in other functions of sampled files, or in headers not reached):
- the three tunable files' asm-labelled statics and `refl_RegisterTunable`;
- CXParasiteGoSpawnBehavior's asm-labelled TypeObject statics and a field registered at a bare offset;
- the id table's placeholder member in CCharClassWeightActivatedPlatformSmartObjectComponent's `refl_AddFields`;
- CClass.h's `fn_` declarations and address-form getter macros.

**Checks.**
- `tools/policy_check.py`: 0 problems.
- `python -m unittest tools.tests.test_progress_names`: OK.
- No tool writes `family_reads.csv`, so the row was added by hand, as in #1143 and #1152.

**Generated reflection comments: refl_GetDynamicClass is virtual; pad_ arrays named only where present (#1155, 2026-12-09).**

Fixes the two wrong comments the generators write into every generated reflection file, the close calls 1 and 2 of the last two sampled reads of `reflection-declared` (#1152 and the read before it). Comment text only: no generated code changes.

1. **"static members" in `src/reflection/`.** `tools/gen_reflection.py`'s `DECLARED_HEADER` and `MIXED_HEADER` said a declared class's reflection functions are its static members, but every declared source also defines the class's `refl_GetDynamicClass`, a virtual member (ReflectedObject's slot). The comment now says which are static (getter, the functions the descriptor points to, the attribute/member-field functions) and that `refl_GetDynamicClass` is virtual; `DECLARED_HEADER` also no longer calls the descriptor constructor a member (it is CClass's constructor for `T::refl_Description`). The same correction in the hand-written `include/base/reflection/ReflectedClass.h` (its opening paragraph and the paragraph above `DREAD_REFLECTED_DECLARED_CLASS`).
2. **"the pad_ arrays" in `include/reflected/`.** `tools/gen_classes.py`'s `header` wrote that line into every class header. It is now written only when the class's lines hold a padding array (`has_padding`, matching the `u8 pad_0x..[0x..];` form `class_lines` writes, `alignas` included); otherwise the line ends "at their offsets.". 458 of the 1,841 class headers have a `pad_` member and keep the mention; the other 1,383 lose it.

**Files.** 1,703 in `src/reflection/` (1,687 declared-form, 16 mixed), 1,383 in `include/reflected/`, `include/base/reflection/ReflectedClass.h`, the two generators and two test files.

**Comments only, proved.** A throwaway script (untracked) stripped `//` and `/* */` comments from each changed C++ file on both sides (`git show origin/main:<file>` and the working file) and compared the rest: 3,087 files, 0 differences. `tools/check.py --update`: no status change, `data/functions/` unchanged, no REGRESSION, DUPLICATE or RELOC line.

**Tests.** `test_gen_classes`: the header names the `pad_` arrays only when the class has one (and `has_padding` ignores comments). `test_gen_reflection`: the declared and mixed comments name `refl_GetDynamicClass` as virtual.

**For the next read.** This is a generator release (`tools/gen_reflection.py`, `tools/gen_classes.py`), so the `reflection-declared` pass recorded in `data/family_reads.csv` goes `changed` ("1 commit to tools/gen_reflection.py, tools/gen_classes.py, tools/refl_families.py since d251fedf7f4e", per `tools/progress.py`'s `family_states` on this branch) and owes a new sampled read after merge. `tools/refl_families.py` reports the sub-family unchanged in size: 13,003 functions, 1,317,732 bytes.

**Free three held matches: one declaration on one layout for CScorpiusAIComponent and CChozoCommanderKiStrikeAttack (#1154, 2026-12-09).**

Frees three drafts that already byte-matched but were held in `drafts/` because their definitions disagreed
with a declaration elsewhere. Each disagreement was settled from the original's own use of its argument
registers and from every caller's argument setup in the original; each class now has one layout in a header
of its own and one declaration per function in its unit header.

### fn_71006935a4 (CScorpiusAIComponent, enters a stage): matched, now `O`

- The header said `(self, s32 id, bool flag)`; the draft defined `(self, bool, bool)`.
- Evidence: the function's first test of its second argument register is a test of bit 0 alone (a bool's
  test), not a compare of the whole word; with an `s32` the code at entry changed. Its third argument is kept
  in a callee-saved register and later tested the same way. Every one of the five call sites in the original
  (in `fn_7100693150`, `fn_7100693a3c` (no source yet), `fn_710069554c`, `fn_7100696f04` and
  `fn_7100697ce0`) loads only the constants 0 or 1 into both registers. So both are `bool`: the first sets the started flag
  (+0x14c28) and tells the target's state machine; the second picks which pair of timeline masks is set the
  first time a stage is entered. The header comment "Enters stage `id`" was wrong and is gone.
- The self type: a new `include/game/CScorpiusAIComponentLayout.h` holds `CScorpiusAIComponent` (the class
  name from reflection; members placeholders), merging the view `fn_7100697ce0` wrote out with the three
  members the promoted function reads (`started` +0x14c28, `entered_once` +0x14c29, +0x14d80). Its header
  comment names the reflected bases (CBossAIComponent, CBehaviorTreeAIComponent, CAIComponent, CComponent,
  CActorComponent; none has a layout to derive from yet), and +0x30 is CComponent's reflected `entity`,
  viewed as `UnkActor*`. `fn_7100697ce0` uses it; `fn_7100693150` keeps its own view of the later members
  (+0x14d90 on) and casts at its call, with a comment saying so.
- The function reads the entity through a view of its own (link +0x228, collision container +0x2a0,
  registry +0x2b0, audio +0x2b8, timeline +0x2e8), reached through one helper, because `UnkActor` does not
  type the members it needs. The +0x2a0 member and the registry's list entries are typed as the collision
  container pointer, as `UnkActor.h` types that offset; the function still matches.
- Drafts `fn_7100696f04` and `fn_710069554c` drop their own declarations and use the header's (bool
  arguments, cast at the call with a comment); their grades are unchanged (98.3% / 8, 30.4% / 159).

### fn_7100436004 and fn_71004367c0 (CChozoCommanderKiStrikeAttack): matched, now `O`

- Both were defined on a one-member view of the attack, while their callers (`fn_7100435da8`,
  `fn_7100436284`, draft `fn_710043559c`) declared them on views of their own.
- Evidence: each reads only its first argument register; the three call sites in the original load only the
  attack pointer before the call. The parameter list `(self)` was right everywhere; only the self type
  differed.
- A new `include/game/CChozoCommanderKiStrikeAttackLayout.h` holds `CChozoCommanderKiStrikeAttack` deriving
  from `CChozoCommanderGroundAttack` (the base from reflection). The member at +0x50 is the attack's
  character class as `CCharClassChozoCommanderKiStrikeAttack`: the offsets the sources read from it
  (+0x100, +0x104, +0x108, +0x10c, +0x110, +0x140) are exactly that reflected class's `fMinTimeCharging`,
  `fMaxTimeCharging`, `fSlomo`, `fSlomotime`, `sSlomoFunction` and `fDistanceToEndCharge`, and the uses fit
  the names (the charge ends at the minimum charging time; the slow motion is applied with its function's
  name). Phase (+0x58), charge time (+0x5c), started (+0x60) and +0x84 follow.
- `fn_7100435da8` and `fn_7100436284` move onto the layout (still matching) and call each other without
  casts; `fn_7100435da8`, `fn_7100436004`, `fn_7100436284` and `fn_71004367c0` are declared once in
  `include/game/CChozoCommanderKiStrikeAttack.h`. Draft `fn_710043559c` uses those declarations (cast at its
  two calls, each with a comment that the file keeps its own view until it moves onto the layout); its grade is unchanged (26.2% / 376).

### Not done

- `fn_7100693150`'s own view of the Scorpius component (+0x14d90 on) and `fn_7100692c8c`'s declaration on it
  are left as they were; folding them into the layout is the next step for that class.
- The other Ki strike sources (`fn_71004365a8`, `fn_7100436b64`, `fn_7100436b7c`) still write their own
  views; none of them disagrees with a declaration.

### Checks

`check.py --update`: no REGRESSION, DUPLICATE or RELOC line; src/ O 96767, m 672, M 342, W 1 (three new O);
unchecked relocations at the ceiling unchanged (hand-written 4494, generated 24932). `decl_check.py --strict
--base origin/main` PASS (nothing new), `struct_check.py --base origin/main` PASS, `fakematch.py --unset
--strict`, `rename.py --check` and `policy_check.py` clean, `drafts.py build-check --base origin/main` breaks 0.

**Sampled read of reflection-declared at generator d251fedf7f4e: pass (#1152, 2026-12-09).**

Records the sampled read that #1148 owed: one row in `data/family_reads.csv`, `reflection-declared` at generator commit `d251fedf7f4e`, **pass** (20 of 20).

**Which sub-families.** #1148 changed `tools/gen_reflection.py` (with `tools/refl_attrs.py`), so `tools/progress.py`'s `generator_state` marked the only sub-family with a recorded pass, `reflection-declared` (last read at `9a17e378fa59`), as `changed` ("1 commit to tools/gen_reflection.py, tools/gen_classes.py, tools/refl_families.py since 9a17e378fa59"). No other sub-family has a recorded pass (`reflection-open`, `-functions`, `-undeclared` and `-other` have never been read on their own; the whole-directory `reflection` rows are history). After this row, `family_states` reports `reflection-declared` as `passed`.

**Sample.** `tools/refl_families.py --sample reflection-declared --seed 20261209`: `random.Random(20261209).sample` over the 13,003 functions (1,317,732 bytes) of the sub-family, sorted by address. The 20 are 2,464 bytes. The family's size is unchanged since the last read: #1148's regenerated sources (CCharClassAnimationComponent, CCharClassUsableComponent, CCharClassWeightActivatedPlatformSmartObjectComponent, CCutSceneDef) read the id table as `GameManagerIdTable().field_0x...` only in their `refl_AddFields`, which the rule puts in `reflection-open` (placeholder member and type names in the function's own text). None of the 20 is in those files.

**The 20.** 4 refl_GetClass, 3 refl_Hash, 3 refl_GetDynamicClass, 3 descriptor constructors, 2 refl_AddAttributes, 2 refl_CopyConstruct, 1 refl_CopyAssign, 1 refl_Destroy, 1 empty refl_AddFields. By class kind: 10 timeline tracks, 3 events, 2 character-class components, 2 nested tunables (CCharClassLifeComponent's and CCharClassKraidFierceSwipeAttack's), 1 runtime component, 1 trigger logic action (CSetActorEnabledLogicAction, with a `CGameLink<CActor>` held by value) and 1 animation-tree definition. Each was read on its own text, its class header and its whole base chain (41 class headers), with the types of members held by value. 19 reach documented unknowns (IAllocator's five slots; 14 also CVariable/CFunction's; 3 CActorComponentDef::field_0x21; 1 CCharClassAttack's nine). Each has its comment directly above it, and none fails a function.

**Verdict:** pass, 20 of 20. Under the lenient reading (a member counts only where the function's code touches it) it is also 20; it would be 0 if the opening-comment close call below counted.

**Close calls, not counted** (the two from the last read re-checked; both still stand):
1. Every generated source's opening comment says each declared class's functions are its static members, yet every sampled source also defines the class's virtual `refl_GetDynamicClass`, which is not static. `base/reflection/ReflectedClass.h`'s opening comment says the same (20).
2. Every generated class header's opening line says "the pad_ arrays are members nothing describes yet", and none of the 41 headers read has a `pad_` member (20).
3. Headers in reach declare `fn_` free functions the rule does not reach: `base/global/CRntVector.h`'s operator new and delete spelled by address (20, through CClass.h); `base/math/CVector.h`'s one (1, the Kraid tunable, whose host's documented-unknown comments also name `fn_` addresses); `base/ErasedValueVector.h`'s three and `base/CountedRef.h`'s two (1, CSetActorEnabledLogicAction).
4. `CGameObject::weak_handle`'s type `WeakHandle` is only forward-declared in reach, and its cited definition derives from `UnkRefObject` (1).
5. StringPoolStorage's aligned storage through CStrId (most of the 20).

**Noted outside reach** (in other functions of sampled files, or in headers not reached):
- the three tunable files' asm-labelled statics and `refl_RegisterTunable`;
- CSetActorEnabledLogicAction's asm-labelled TypeObject statics and a field registered at a bare offset, both in its `refl_AddFields`;
- CClass.h's two `fn_` declarations and its address-form getter macros;
- ReflectedAttributes.h's `UnkReflList`/`UnkReflStringList` and `g_unk_` key names.

Checks: `tools/policy_check.py` (0 problems) and `python -m unittest tools.tests.test_progress_names` (OK). `refl_families.py` has no `--check`, and no tool writes `family_reads.csv`, so the row was added by hand, as in #1143.

**Promote 0x7100984928, a byte match held on the id table's guard (#1151, 2026-12-09).**

Promotes one draft that was held only because check.py could not verify the id table's guard while generated code named the same address under other symbols; #1148 removed those.

- `0x7100984928` (1,020 bytes, unit `UnkTU1454`): status O. It reads the table through `GameManagerIdTable()` and its layer masks through `base::global::timeline` (#1149); every relocation is checked.

No relocation ceiling change: unchecked relocations stay at hand-written 4494, generated 24932. `--raise-reloc-ceiling` was not used.

**Generated code reads the game manager's id table through GameManagerIdTable() (#1148, 2026-12-09).**

The original has one function-local static for the game manager's string id table (0x7101d552d0, guard 0x7101d57848, built by fn_7100031894). Hand-written code already reached it only through `GameManagerIdTable()` (#1142, #1146). The generators still named it through two helpers of their own, so three guard symbols shared 0x7101d57848 and check.py could not verify the guard. Now both generators emit `GameManagerIdTable()`, and exactly one guard symbol (`_ZGVZ18GameManagerIdTablevE7s_table`) names that address in the tree.

**Generator changes**
- `tools/refl_attrs.py`: a reflected default value copied from the table (in `attribute()`, and the CRntString form in `object_value()`) is now written as the table's member, `CStrId(GameManagerIdTable().field_0x<offset>)` or `refl_RntStringOf(GameManagerIdTable().field_0x<offset>)`. A new `id_table_slot` picks the member. A table built by another constructor is not written (none exists). A slot with no member in `UnkGameManagerIdTable` stops the run with a message naming the member to add. The candidates' scratch compile includes the table's header.
- `tools/gen_reflection.py`: `with_final_includes` adds `game/UnkGameManagerIdTable.h` to a file only when the file reads `GameManagerIdTable()`.
- `tools/gen_lift.py`:
  - The guard statement for the table (`GUARDS[0x7101cbbb20]`) is `(void)GameManagerIdTable();`. `lift_guard::Singleton` and `GetSingleton` are gone from `HEADER`.
  - The header is included only by output files, and scratch units, whose functions read the table (`head_lines`). `build_all` builds those functions in units of their own. Included everywhere, the header clashes with one lifted declaration of a global it declares with its own type.
  - New `UNNAMED_GUARDS`: for the table's guard, the GOT load of the guard's address that only the guard check reads is no longer written out (`Lifter.unreadable`; `FlatLifter` overrides it). Before, every lifted user declared and read `g_unk_7101d57848`. That was dead code, but it was a named global at the guard's address, and check.py does not verify a guard that a named global shares an address with. Any other read of that register gives up the lift. In `FlatLifter` this uses its own set (`gone`) rather than `clob`, because the label the initialisation branches back to clears `clob`. The first version used `clob`, and a test showed it then read the register's stale local. The 53 table users were lifted again outside src/ with the final code: all 53 match, and their text is identical to src/lifted.
  - `candidates()` leaves out O functions that src/lifted does not define, because another source does. The name scan cannot read some generated definitions: `KeyElementValue<...>::refl_Hash` and its siblings are defined through a using-declaration with template arguments, and a few `lua_bind::` functions are defined inside a namespace. The first full run lifted 1,157 of them a second time (`DUPLICATE`). The gap was there before this change: src/lifted had not been regenerated in full since those names stopped carrying addresses.
- `tools/gen_statics.py` and `tools/port_lift.py` take their header from `gen_lift.head_lines` instead of `gen_lift.HEADER`. gen_statics was regenerated because its own_00.cpp carried the old `lift_guard::Singleton` text.
- Tests: `tools/tests/test_gen_reflection.py` (class `IdTable`) and a new `tools/tests/test_lift_id_table.py`. The new file covers, on hand-encoded words with no game data: the guard's load not written out, and a later read of its register giving up, for both lifters; the `candidates()` rule, with `read_out` patched; the separate scratch units in `build_all`; and comment lines not counting as readers. All 2622 tool tests pass.
- gen_lift's `_ID_TABLE_USE` skips comment lines, as gen_reflection's does. This changes no output: every src/lifted file includes the header exactly when its functions read the table.

**Emitted form, tested by hand first.** One lifted file (lifted_006, 108 functions) and three reflection files were edited in a scratch copy and built with trymatch. Every function matched. That includes the lifted file's `extern char g_unk_7101d552d0[]` in the same unit as the header's static, which carries that label: clang merges the two into one global.

**Files regenerated** (through `verify.py --regen`): src/lifted 288 files, src/reflection 4 files (CCharClassAnimationComponent, CCharClassUsableComponent, CCharClassWeightActivatedPlatformSmartObjectComponent, CCutSceneDef), src/reflection_statics 1 file (own_00.cpp). The set of lifted functions is unchanged: 36,878 addresses, the same 36,878 as main.

The src/lifted diff (about 10k lines in, 12k out) also changes 546 functions that do not touch the table. A review found that 520 of them differ only in may_alias casts (`a_u64`, `a_u32`, `a_f32`) becoming plain types. The other 26 differ only in a 16-byte `__builtin_memcpy` becoming two u64 load/store pairs, or in a line that moved. Their call lines are identical. All 546 were the round-2 `{copy, alias}` variant in main's output; now each matches as an earlier, plain variant.
- **What is known:** this PR does not cause it. main's own `tools/gen_lift.py`, run on 24 of the 546 picked at random (outside src/, on today's tree), produces the same plain forms as this branch for all 24. The new scratch-unit split is not involved.
- **What is not known:** why main's committed output holds the alias forms. src/lifted was last regenerated in full on 2026-11-16 and only pruned since. Since then the inputs have changed (`abi_facts` on 2026-12-01 and 12-02, and data/functions, among others), but `gen_lift.py`'s lifting code has not: its commits since then touch only the name scan. Which input change makes the plain variants match first has not been established. 35 files and 53 functions read the table through `GameManagerIdTable()`, as many as used `lift_guard::GetSingleton` before. No `g_unk_7101d57848` is left in the tree.

**Hand-written changes**
- `include/game/UnkGameManagerIdTable.h`: seven new `CStrId` members (`field_0x15f0`, `0x1b60`, `0x1b68`, `0x1df0`, `0x1f20`, `0x1f28`, `0x24e8`). Pads were recomputed, and the size assert is unchanged.
- `include/base/reflection/ReflectedAttributes.h`: `refl_GetStrIdTable` and its `UnkStrIdTable<CTOR>` template are removed. Nothing uses them any more.
- Seven drafts that took a runtime index (`refl_GetStrIdTable<...>().ids[index]`) called their helper only with constants. Each call now reads the member, and the helpers are gone. fn_7101109858 chooses between two ids, so it uses one named accessor per id, following the lesson from #1146. Its `SideId_0x...` accessors are steering names, and a comment in the draft says to replace them before promotion.
- `docs/known_declaration_faults.md`: the paragraph on the table's remaining views.

**Promote 0x710049b048, a byte match since the layer-mask fold (#1150, 2026-12-08).**

Promotes one draft that became a byte match when the layer-mask helpers were folded into `base::global::timeline::AllLayers()` (#1149).

- `0x710049b048` (692 bytes, `CChozoWarriorAIComponent`): status O. It was 76.9% with the old per-file helper, whose static check.py could not verify; with the shared accessor every relocation is checked.

No relocation ceiling change: unchecked relocations stay at hand-written 5867, generated 25160. `--raise-reloc-ceiling` was not used.

**Fold the timeline-layer mask statics into NoLayers() and AllLayers() (#1149, 2026-12-08).**

Folds the hand-written copies of one inline-helper pair into a single canonical helper, the way #1142 folded the id tables.

### The objects and the evidence they are one

- **0x7101d57cb8 / guard 0x7101d57cc0**, the "all" mask, and **0x7101d57cc8 / guard 0x7101d57cd0**, the "none" mask, are a pair. The second family is not a separate duplicate: it is the other half of the same helper.
- Every copy has the same shape:
  - a 4-byte object;
  - "none" is zero, set at run time by a constructor that is not constexpr, so it is guarded;
  - "all" is the low byte of "none" inverted (0xFF), and its guard nests the "none" guard.
- Every copy uses the same two static/guard addresses.
- Generated reflection names them as the `DefaultValue` of the two reflected `TLayers` fields:
  - `CCharClassGrabComponent::oAnimationLayers` takes the "all" mask, through `refl_GetEnumNot8<cb8, cc8>`;
  - `CCharClassTimelineComponent::eLayerInFrustumToLaunchInRandomDelayPolicy` takes the "none" mask, through `refl_GetEnumZero<cc8>`.
- `ELayer` has eight values (data/reflection_enum_values.csv), which accounts for "low byte inverted".

### The canonical name and header

`base::global::timeline::NoLayers()` and `AllLayers()` live in `include/base/global/timeline/TLayers.h`, beside `TLayers`.

- `TLayers` keeps the exact form `gen_types.py` emits for a flag set (`u32 bits = 0;` plus `operator==`), which `tools/tests/test_gen_types.py` requires of a header in `FLAGSET_HEADERS`.
- The guarded initialisation comes from `MakeLayers(u32)`, an inline function that is not constexpr, like the old `refl_EnumZero` behind `refl_GetEnumZero`. An earlier revision gave `TLayers` user constructors instead, and that failed the tool test, so review had it reverted.
- The statics carry asm labels with the original's addresses, so `check.py` verifies them by name instead of listing them as a shared address.
- `include/base/reflection/ReflectedAttributes.h` specializes `refl_GetEnumZero<0x7101d57cc8>` and `refl_GetEnumNot8<0x7101d57cb8, 0x7101d57cc8>` to forward to them, so the generated sources compile unchanged.
- Name source: the type comes from reflection (the two reflected `TLayers` defaults); the names `NoLayers`, `AllLayers` and `MakeLayers` are inferred.

### Helpers removed

- `UnkAll_SpitSend`, `UnkNone_SpitSend`, `UnkMask_SpitSend` and `UnkFlags_SpitSend` (`src/game_s2/UnkSpitSend.h`).
- `UnkReflZeroWord`, `UnkReflTypeId<T>` and `UnkReflTypeIdTag` (`include/base/reflection/UnkReflStatics.h`; `UnkReflTypeIdArg` stays).
- `include/game/UnkMaskA.h` and `include/game/UnkMaskB.h`, both deleted.
- About a dozen single-file pairs, such as the `NoActionMask`/`AllActionMask` and `NoBits`/`AllBits` pairs.
- The hand-expanded guards and `extern g_unk` labels in `CDemolitionBlockComponent/fn_71007b1094`.
- `data/inline_statics.csv`: 52 rows for the old weak copies removed and 2 rows for the canonical guards added (written by `check.py --update`).

### Files changed, counted against main

- `src/`: 373
- `include/`: 5, including the 2 deleted headers
- `drafts/`: 254 draft sources plus `INDEX.csv`
- The tool test `test_gen_types.py` (`test_flagset_with_a_header_is_included`, subtest `TLayers`) failed on the first revision and passes now. Neither the test nor `gen_types` was changed.
- `data/`: 3 (`reloc_ceiling.csv`, `inline_statics.csv`, `equivalence.csv`)
- Nothing generated and nothing under `tools/`.

### Files left in the old form, and why

- `CSamusHangMovementState/CParams/CParams_ShootPose_l9a0c80` and `CSamusMagnetGloveMovementState/CParams/CParams_ShootPose_l9aadf4` used `UnkFlags_SpitSend` for a different static, near 0x717273bf7c. Each now has a local type, and both still match.
- `CProjectileMovement/fn_7100ac6704`, a functional draft in `src/`, reads its own pair of statics with the same shape, near 0x7108b6ab50. It is not the timeline pair. With `AllLayers()` the emulator test failed (it read the timeline static), so the function got a local `AllAudioGroups_lac6704()` instead and behaves again.
- `UnkTU42_IterCtor_ovb0274` and `UnkTU1134_Track_ovb0257` also have a second pair, at 0x7101d57cd8 / 0x7101d57ce8, which yields 0x3f. That is a different object and is untouched.
- Generated sources are unchanged; they resolve through the specializations.

### Checks

- `check.py --update`:
  - O 96762, m 672, M 342, W 1;
  - 0 relocations mismatched;
  - no `REGRESSION`, `DUPLICATE`, `REFS` or `RELOC` line;
  - no `data/functions` row changes.
- `decl_check --strict`, `struct_check`, `fakematch --unset --strict`, `rename --check`, `policy_check` and `documented_unknowns --check` pass.
- `drafts.py build-check`: 0 drafts broken, 0 repaired.

### Relocation ceiling, recounted from the final diff against main

- 55 rows lowered (54 function rows and the generated row), 0 raised, 0 added, 444 function rows dropped to zero.
- Hand-written: 11679 to 5867.
- Generated, unresolved: 25402 to 25160.

### Equivalence

The 15 rows made stale by the change were re-judged with `equiv_test.py --any-kind --write`. All 15 were `behaves` before and all 15 are `behaves` after. `fn_7100ac6704` passed only after the fix above, and `fn_71007b1094` passed after its rewrite. None was `proved`, before or after.

### Drafts

- 254 drafts converted mechanically and regraded with `grade --write`. Five grades changed:
  - 0x7100499a88: 27.5 to 27.0
  - 0x710049b048: 76.9 to a byte match
  - 0x710088b368: 24.6 to 31.6
  - 0x71009933dc: 3.4 to 2.9
  - 0x710099506c: 33.7 to 29.3
- Notes that had become false were rewritten with `add --replace` for 0x710049b048, 0x71005ab918 and 0x7100984928.
- Byte-matching drafts held for a ceiling round, none promoted here:
  - 0x710049b048 (new)
  - 0x71005ab918
  - 0x71006935a4
  - 0x710069409c
  - 0x7100984928
  - 0x71006004d4 landed on main in #1147 and was merged into this branch with `AllLayers()`. Its ceiling falls from 11 to 3.

### What remains

- In review, every function in a converted file that is not O in `src/` (17) and all 254 drafts were checked against the original's addresses. Only two named another object:
  - `drafts/game/CProjectileMovement/fn_7100ac6540` now has the same local audio-groups pair as its sibling `fn_7100ac6704`.
  - In `drafts/game/UnkTU1134/fn_710070dc8c.cpp`, the draft function itself already reads `UnkMotionRule.h`'s `UnkFlagsAll_71007142e8`, as the original does. The `AllLayers()` use review pointed to belongs to the file's context copy of `fn_710070d188`, and that original does read the timeline pair (its matched copy in `src/` uses it). So nothing in it changed.
- `gen_reflection` should emit `AllLayers()` / `NoLayers()` for `TLayers` defaults instead of relying on the hand specialisations.
- The 0x7101d57cd8 / 0x7101d57ce8 (0x3f) pair is a candidate for the same fold.
- The held byte matches above await the next ceiling round.

**Six held byte matches freed by the second id table fold (#1147, 2026-12-08).**

Six functions that already byte-matched move from `drafts/` to `src/` (3,552 bytes). The second id table fold (#1146) made them read the game manager's id table through `GameManagerIdTable()`; before it they named the same static through helpers that no longer exist. Each is held only on relocations `check.py` cannot compare with the original's; the hand-written unchecked ceiling rises from 11,641 to 11,679 for exactly these functions, under the owner's standing approval for an inline helper's static and guard.

| Function | Size | Unchecked sites | Targets |
|---|---|---|---|
| 0x71006004d4 | 608 | 11 | the `GameManagerIdTable()` guard (3); the statics and guards of the two mask helpers `UnkAll_SpitSend()` and `UnkNone_SpitSend()` (8) |
| 0x710082a500 | 372 | 5 | the `GameManagerIdTable()` guard |
| 0x7100dff948 | 756 | 9 | the `GameManagerIdTable()` guard |
| 0x7100e0014c | 608 | 5 | the `GameManagerIdTable()` guard |
| 0x7100e003ac | 660 | 5 | the `GameManagerIdTable()` guard |
| 0x71010873f0 | 548 | 3 | the `GameManagerIdTable()` guard |

**Fold refl_GetSingleton, BagKey and refl_GetStrIdTable users into GameManagerIdTable members (#1146, 2026-12-08).**

Hand-written code reached the game manager's string id table (the function-local static at 0x7101d552d0, guard 0x7101d57848) in three ways. This folds all three into one: `GameManagerIdTable()` and the named members of `UnkGameManagerIdTable` (include/game/UnkGameManagerIdTable.h).

**Folded**
- **`refl_GetSingleton`:** removed from include/base/reflection/UnkReflStatics.h, together with its `UnkReflSingleton` static (an empty one-byte struct). `refl_GetSingletonPart<G>()` now adds `UnkReflStatic<G>::offset` to `&GameManagerIdTable()`. The generated src/reflection_statics compile unchanged and keep matching; no generator or generated file was touched. data/inline_statics.csv loses the two rows for the old static and its guard.
- **`BagKey(offset)`:** removed from src/game_s7/PropertyBagS7.h. Its users (fn_7100bda920, CSpawnPointComponent, lua_bind_gui, UnkTU2726 Death) read members.
- **`refl_GetStrIdTable<...>().ids[i]`:** every hand-written user in src/ now reads `GameManagerIdTable().field_0x<i*8>`, and runtime-index helpers became direct members. No hand-written use of the template is left in src/.
- **Hash reads:** reads of an entry's hash through an offset cast now read `.data->Key()` (StringPoolEntry). The local hash structs and PartHash helpers are gone.
- **CMeleeComponent Attack:** its cast over `pad_0x978` is now the member `field_0x978`.
- **Size:** 67 .cpp files and 1 header under src/, 2 headers under include/, 37 drafts, and docs/known_declaration_faults.md (its paragraph on the id table's remaining views).

**Members added:** 60 `base::global::CStrId` members of `UnkGameManagerIdTable`, all with neutral `field_0x..` names. Pads were recomputed; the size assert is unchanged at 0x2578, and existing comments (the `"damage"` on `field_0x1650`) are kept. A few members exist only for drafts.

**Reusable finding.** Three functions choose between two ids: fn_710098f8a0, fn_710092dfd4 and fn_71003ba3f4. Writing the member access out in both arms (`cond ? &GameManagerIdTable().a : &GameManagerIdTable().b`) lets clang merge the two inlined guard checks into one, and the bytes change. Any inlined accessor keeps the original's separate guard checks; the three use one plain named accessor per id (for example `static inline const CStrId* FirstId() { return &GameManagerIdTable().field_0x...; }`), and all three match. Hoisting the table into a local reference also moves the guard, so each read calls `GameManagerIdTable()`.

**Left in the old form:** no src file.

**What was compared.** Every one of the 67 changed .cpp files under src/ was built with `trymatch.py` here and on main, before this change. For every one, the result line of every function the file defines (match, or percentage and differing instructions) is the same.

**Drafts**
- All 37 changed drafts were regraded (`drafts.py grade --write`). None was promoted.
- fn_7100833538 now byte-matches (22.6% before). Its old note blamed the empty `UnkReflSingleton`.
- fn_710050dbec builds again (99.2%).
- fn_710118c7a0 falls from 42.5% to 17.4%. Its read is the same `CStrId` at the same offset. The fall comes from the table now being the full 0x2578-byte struct where it was the empty one-byte `UnkReflSingleton`: the old cast form, tried on the new table, grades the same 17.4%, and trymatch reports 42.5% under strict aliasing. The difference starts before the table read, where the player transform's address is kept in a register (the original computes it again). Restoring the grade would need the separate empty static back, so the row's note says this.
- Eight matching drafts are held for relocations: 0x7100436004, 0x71004367c0, 0x710082a500, 0x71006004d4, 0x7100dff948, 0x7100e0014c, 0x7100e003ac and 0x71010873f0. Their notes now say they read `GameManagerIdTable()` instead of the removed statics, and that whether they are still held is for the next ceiling round.
- Drafts that index the table with a runtime value still use `refl_GetStrIdTable<...>().ids[index]` (8 draft files).

**Checks** (final commit)
- `check.py --update`: exit 0. O 96756, m 672, M 342, W 1.
- No data/functions row changes against the merge base.
- 0 mismatched relocations, and no REGRESSION, DUPLICATE, REFS or RELOC line.
- Passing: decl_check --strict, struct_check, fakematch --unset --strict, rename --check, policy_check.
- drafts build-check against main: 0 broken, 0 repaired, 35 failing on both sides.

**Relocation ceiling** (data/reloc_ceiling.csv against merge base 645ee5c56)
- 65 rows lowered: 64 function rows and the generated row.
- 0 raised, 0 added, 0 dropped.
- Hand-written: 12021 to 11641 (-380). Generated: 25417 to 25402 (-15).

**Equivalence.** The rows for 0x71010fa290 and 0x710113cb74 (both `NON_MATCHING(functional)`) went stale after the header change. Re-judged with `equiv_test.py --any-kind --write`: `behaves` before, `behaves` after; only the digests changed. No `proved` row changed.

**What remains**
- `refl_GetSingletonPart` still forms its address as `&GameManagerIdTable()` plus a per-class byte offset. The generated reflection statics use it, so it waits on a generator change.
- Generated src/reflection still uses `refl_GetStrIdTable` (4 files), so the template stays in ReflectedAttributes.h.
- src/lifted keeps its own `lift_guard::GetSingleton`.
- The 8 runtime-index drafts above.

**A held byte match on its own switch value lookup table (#1145, 2026-12-08).** One function that already byte-matched moves from `drafts/` to `src/`: 0x710120ff8c (48 bytes), which maps a sound record's type id to a sound kind through a `switch`. It was held on one unchecked relocation: the compiler turns the `switch` into a private read-only value table, which no source name can give an address, so `check.py` does not compare it with the original's. The hand-written unchecked ceiling rises from 12,020 to 12,021 for this function only.

**Three held byte matches freed by the id table fold (#1144, 2026-12-08).**

Three functions that already byte-matched move from `drafts/` to `src/` (2,620 bytes). They became reachable when the id table fold (#1142) left `GameManagerIdTable()` as the one hand-written name for the game manager's id table. Each was held only because `check.py` could not compare some relocation targets with the original's; the hand-written unchecked ceiling rises from 12,000 to 12,020 for exactly these functions, under the owner's standing approvals (an inline helper's static and guard; a function's own local static and its guard).

| Function | Size | Unchecked sites | Class |
|---|---|---|---|
| 0x710049a664 | 1,104 | 14 | 5 GOT loads of the `GameManagerIdTable()` guard; 9 references to its own two local statics and their guards |
| 0x7100543484 | 612 | 3 | GOT loads of the `GameManagerIdTable()` guard |
| 0x71007a9a04 | 904 | 3 | GOT loads of the `GameManagerIdTable()` guard |

**Fold the id table's duplicate helpers into GameManagerIdTable() (#1142, 2026-12-08).**

The original has one inline helper for the game manager's id table: one function-local static at 0x7101d552d0, its guard at 0x7101d57848, built by fn_7100031894. The hand-written sources named that object through many duplicate helpers, each with its own static (and so its own guard symbol). Every hand-written use now goes through `GameManagerIdTable()` in `include/game/UnkGameManagerIdTable.h`, one declaration with one type.

**Folded** (each confirmed first by its asm label `g_unk_7101d552d0` or its row in `data/inline_statics.csv`): `IdAt_b0217`, `GrappleIdTable`, `IdTable_df703c`, `IdTable_ldfde4c`, `IdTable_ovb0186`, `IdTable_ovb0208`, `FlagName_ovb0124`, `ButtonIds_l1bfd28`, `LifeBarId_l3ae15c`, `PresetIds_l036fb8`, `ReturnAreaIdTable` (two files), `SectionId_ldf6e04`, `SectionId_ovb0203`, `SectionId_ovb0207`, `unk_prop::IdTable` (with its own `UnkIdTable` type and the offset-taking `unk_prop::Key(u32)`), and three more helpers that declared the same labelled static locally: `FleeId_l3e3ab4`, `PatrolId_l3e438c`, `ShapeId_l7e3f6c`. `RequestHash_l582680` stays as a helper (it computes the slot's key) but reads the table through `GameManagerIdTable()`. None of these names turned out to be a different object. The merge of main brought no new labelled copy of the static and no new use of a folded name.

**The unified type.** `UnkGameManagerIdTable` stays the one layout (0x2578 bytes). It gains a `CStrId` member for every slot the folded code and the drafts read: the ~90 keys `unk_prop` handlers compared through `Key(offset)`, the slots the offset-taking helpers were called with, the 18 state names `fn_71010e2278` creates, and the slots drafts reported missing (+0x6c0, +0xd18, +0xfe8, +0x1320, +0x1850, +0x2180, +0x10c0, +0x1978 and others). All are string ids as the uses show, with neutral names. The local view types that existed only to reach one slot (`UnkFleeIdTable_l3e3ab4`, `UnkPatrolIdTable_l3e438c`, `UnkIdTableView_l7e3f6c`) are gone.

**The static carries the label.** `GameManagerIdTable()`'s static is now `asm("g_unk_7101d552d0")`, as the folded helpers had it. A reference to the table then resolves by name and is checked. Without the label, folding a matched function that used the labelled static would have added an unchecked reference: the inline-static check cannot verify an address several symbols share, and the generated statics still share this one. Every existing `GameManagerIdTable()` user's table reference became checked. Against main (3d6899136), `data/reloc_ceiling.csv` has 164 rows lowered, none dropped, none added and none raised. Its total falls by 694 (hand-written 12694 to 12000).

**Readable forms with no offset casts.** Two helpers took a slot's offset at run time. `TableText_df703c` takes a pointer to member (`&UnkGameManagerIdTable::field_0x1cb0`). In `fn_71010e2278`, `Create<T>` takes one too. There the slot must be read after the allocation and the state's first virtual call, as in the original, so passing the slot by reference would have moved the guard check ahead. Both match.

No function changes status. `check.py` passes with no REGRESSION, DUPLICATE, REFS, RELOC or UNCHECKED line. Ten equivalence rows went stale, because the static's and guard's symbols are part of the judged digest. They were judged again with the same verdicts as before: five `proved` (0x71007e3f6c, 0x710081bb50, 0x7100a064c4, 0x7101171fcc, 0x71011f48dc) and five `behaves` (0x71003e3ab4, 0x71003e438c, 0x71005a3b98, 0x710084b078, 0x7100afa6ec). After the merge with main, none is stale.

**Sampled read of reflection-declared at generator 9a17e378fa59: pass (#1143, 2026-12-08).**

Records the sampled read of the generated sub-family `reflection-declared` at the current generator release, as a new row in `data/family_reads.csv`. #1138 (generator commit `9a17e378fa59`) changed `tools/gen_reflection.py` and `tools/gen_classes.py`, so the previous pass (generator `a8cb75ab8b58`, 2026-12-07) no longer counted. #1138 gives each declared class with its own dynamic-class getter a `refl_GetDynamicClass` override, defined in its source as one line that returns `refl_GetClass()`.

- Seed: `20261208` (`tools/refl_families.py --version 2.1.0 --sample reflection-declared --seed 20261208`), drawn after a clean `tools/check.py --version 2.1.0`: no REGRESSION, DUPLICATE, REFS or RELOC lines.
- Generator release: `9a17e378fa59`, the latest commit to `tools/gen_reflection.py`, `tools/gen_classes.py` or `tools/refl_families.py`.
- Sub-family size: 13,003 functions (1,317,732 bytes), up from 10,796.
- The reader read each function's text, its class header and the whole base chain, and the types of members held by value, using the reach `tools/refl_families.py` defines. A function failed on any placeholder that is not a documented unknown, any offset cast, any untyped member or any steering form, or if it did not read as source.

| Address | Class | Function | Verdict | Reason |
|---|---|---|---|---|
| 0x7100c19e60 | CCharClassFleeTrack | refl_AddAttributes | pass | Description and track-group attributes, named keys; CTrack's members are typed and named |
| 0x7100578fb0 | CCharClassFingSwarmControllerComponent | refl_GetClass | pass | Declared-class macro; the swarm controller chain is typed and named; its four unnamed members are documented unknowns |
| 0x7100ce9250 | CCharClassAllowCrazyTrack | refl_AddAttributes | pass | Two named attributes on a plain track |
| 0x7100371fdc | behaviortree::CSetStickySideWalkAnim | refl_GetDynamicClass | pass | New one-line override returning its class; the chain through CBaseAction, CBehavior and CGameObject is named |
| 0x7100c2c04c | CCharClassIgnoreDamageWithFeedbackTrack | refl_Destroy | pass | Calls the class's own destructor |
| 0x7100cea6b8 | CCharClassAllowSpeedBoosterTrack | refl_Destroy | pass | Calls the destructor; its one bool member is named |
| 0x7100a3cf2c | CCheckCoolShinesparkSuccessfullyCompletedLogicAction | refl_GetDynamicClass | pass | New one-line override; CTriggerLogicAction's entity is named and marked inferred |
| 0x710087c100 | CThermalRoomFX | refl_Destroy | pass | Calls the destructor; the CActivatableComponent and CComponent chain is typed and named |
| 0x710045d034 | CChozoRobotSoldierCannonShotPattern | descriptor constructor | pass | Root-class macro and a description of named slots; the placeholders elsewhere in the file are out of reach |
| 0x7100c63ef0 | CCharClassUseDCFeetForSlopeModelOffsetTrack | refl_AddAttributes | pass | Two named attributes |
| 0x7100bd1f84 | CCharClassSetCurrentCubemapIntensityEvent | refl_Destroy | pass | Calls the destructor; the members are typed floats and bools |
| 0x7100681d98 | CCharClassScorpiusPoisonousGasAttack::CTunable... | refl_GetDynamicClass | pass | New one-line override on a nested tunable; CTunable and the host class's CCharClassAttack are named or documented unknowns |
| 0x7100c566a8 | CCharClassTweakAttackPlayRateTrack | refl_TypeOf | pass | Returns the dynamic class through the typed object |
| 0x7100c1f750 | CCharClassFromRecoilBlendTimeOverrideTrack | refl_AddAttributes | pass | Two named attributes |
| 0x7100c257c4 | CCharClassHyperDashTrack | refl_Equals | pass | Identity comparison |
| 0x7100c55710 | CCharClassTweakAbortAlternativeActionTrack | refl_AddFields | pass | Empty; the base track's AnimTimeUnit and flag-set members are named |
| 0x7100cc5f58 | CCharClassLogicSoundEvent | descriptor constructor | pass | Declared-class macro; two named CStrId members |
| 0x7100cd336c | CCharClassSetEnvironmentPresetEvent | refl_Equals | pass | Identity comparison |
| 0x7100c6578c | CCharClassYamplotXConcatSLTrack | refl_Destroy | pass | Calls the destructor |
| 0x7100716ce8 | CCharClassProtoEmmyChaseMusicTriggerComponent | refl_AddFields | pass | Empty; the trigger-component chain is named and its unnamed byte is a documented unknown |

15 of the 20 reach documented unknowns (the allocator's slots, the reflection attribute bytes, CActorComponentDef's byte at 0x21, the swarm controller's four members, CCharClassBaseTriggerComponent's byte at 0x58 and CCharClassAttack's nine). Each has its comment directly above it, and none fails a function.

Close calls, not counted:
- The generated sources' opening comment still says each declared class's functions are its static members, but the new `refl_GetDynamicClass` is a virtual member (all 20).
- CCharClassAttack.h names `fn_` addresses in its documented-unknown comments, and `base/math/CVector.h`, which it includes, declares a `fn_` function the rule does not reach (the tunable).
- CGameObject's weak-handle member points to a type that is only forward-declared in reach (the behaviour-tree node and CThermalRoomFX).
- StringPoolStorage's aligned storage, reached through CStrId (most of the 20).

The full notes are in the row.

**Verdict: pass (20 of 20).**

No other file changes. `docs/HANDOFF.md` and the status card's figures depend on this row; the merging session regenerates them. CI does not check them for staleness.

**Reflection: each class's refl_GetDynamicClass beside its getter (generator half of #1118) (#1138, 2026-12-08).**

The generator half of #1118, rebuilt on top of `main` now that its verifier half has merged on its own as #1119. This pull request supersedes #1118. It changes no verifier: `tools/check.py`, `tools/asmdiff.py` and `tools/dread/inline_statics.py` are as on `main`, and there is no `Verifier-Change` trailer.

### Reflection: each class's own `refl_GetDynamicClass`, beside its getter

- `gen_functions_csv` names `T::refl_GetDynamicClass` (source `reflection`, as the other `refl_` role names) for the one function that calls T's getter and returns T's descriptor (`gen_reflection.dynamic_class_names`; a class with two such candidates names none). 2,300 functions take the name, every one already matching.
- `gen_classes` declares the override on a declared derived class that has one; `gen_reflection` defines it right after a declared class's getter as `return refl_GetClass();`. In the getter's own unit Clang returns the descriptor's constant address in place of the call's result, which is the original's code.
- 1,810 overrides move from `src/lifted/` into generated `src/reflection/`, every one a byte match; their lifted copies are pruned (206 lifted files shrink).
- The rest of the 2,300 stay where they are: those whose classes are not yet declared to their sources stay lifted, and `GUI::CSlotInfoComposition`'s stays hand-written (a hand-written source defines it, so the generator leaves it out).
- `gen_functions_csv`: a C++ library class's thunks (virtual and non-virtual thunks to `std::` classes) take the runtime subsystem by their own name, so naming a neighbour no longer moves `GUI::CSlotInfoComposition`'s string-stream thunks out of the library.

### gen_lift: the skip set sees generated definitions under their function-list names

Lifter maintenance the owner approved on 2026-12-07 (the skip set only; no change to what the lifter emits). `gen_lift.defined_outside` recognises, in the generated directories, a function defined under the name the function list gives it alone (a reflection role name, qualified by the namespaces open at the definition) and the getter macros' `refl_GetClass` and `refl_InitClass`. This is what lets `gen_lift --prune` drop the moved overrides' lifted copies.

### Class getters header

The regeneration includes `gen_class_getters`, whose header on `main` was behind the function list and the declared classes: it now leaves out 460 getters whose classes are declared and adds 22 that hand-written sources still call by address. Two of those sources already include the header and also declared their getter themselves; their own copies are removed, so `decl_check` has no new re-declaration.

### The #1119 rule on the moved overrides

Each moved override refers to its getter's function-local descriptor. Under #1119's rule, 1,255 of the 1,810 have every reference checked. The other 555 are left unchecked for one reason only, `named global`: another source (lifted, clone or hand-written) names the same descriptor as a global by its address, so the address is not verified. None is refused as no owner, owner not matched, owner silent, owner disagreeing, single user or shared address. No reference disagrees with its getter (no `RELOC` line).

### Figures

`check.py --version 2.1.0 --update` on this branch: 97,773 functions in `src/`: O 96,741, m 671, M 342, W 1; no `REGRESSION`, `DUPLICATE`, `RELOC`, `REFS` or `UNCHECKED` line. The matching count is the same as on this branch's base, and no function changes status. The generated unchecked count is 25,417 against a ceiling of 27,370 on the base; `--update` lowered the ceiling to 25,417, and no ceiling was raised. Statics of matched functions across the tree: 3,765 references to 1,256 objects verified.

The 1,810 overrides join the `reflection-declared` sub-family, so its last sampled read is stale: a fresh read is owed.

### Gates

decl_check `--strict --base origin/main`, struct_check `--base origin/main`, fakematch `--unset --strict`, rename `--check`, documented_unknowns `--check`, gen_commands `--check`, policy_check `--base origin/main`, and the tool tests (2,596) pass.

**documented_unknowns --check: match a row's class by qualified name (a nested CCutSceneDef::CActorDef no longer blocks CActorDef rows) (#1137, 2026-12-08).**

**This changes a CI check**: `tools/documented_unknowns.py --check` (the policy job), through its helper `tools/dread/documented_unknowns.py`. Tools only; no row, source or other data changes.

### The false refusal

The check held the whole tree to one type per listed class's *short* name. The reflection output forward-declares the nested class `CCutSceneDef::CActorDef` (`src/reflection/key_element_values_01.cpp`, line 29, in the generator's namespace spelling), so any row for the top-level `CActorDef` was refused ("declares a CActorDef outside ... namespace"), although the two are different classes.

### The rule: a nested namesake is allowed, and its reach is decided by file, failing closed

1. **Inside the row's scope is another class.** A class of the row's short name that sits strictly inside the row's own scope (a class or namespace there holds it, through no anonymous or inline namespace) no longer clashes. Everything else that clashed still clashes: a sibling or outer class of the name, an anonymous- or inline-namespace one, a type in a body, a second definition of the same qualified class (the message now names both places), and a using-declaration of the short name that is not plainly the listed class.
2. **The holder family.** For each such nested namesake, the tool computes, over the whole tree and to a fixed point, the *family* of names through which C++ lookup can reach it: the holders (the words of its name past the row's scope), classes derived from any of them (transitively), `typedef` and `using X =` aliases, namespace aliases, `using namespace` directives that point into the family, and macros whose bodies mention a family name or the short name (a macro called with the short name directly in a class or namespace counts as making a nested class there). With no nested namesake, the family is empty and nothing below applies, so every row on `main` behaves exactly as before.
3. **Undecided files.** A file whose text spells a family word (inside `#if 0` or `#ifdef` as anywhere else: the preprocessor is not modelled, so nothing is exempt) is *undecided*. There nothing ties but the member's own declaration in the listed class's block; not even a rooted `::CActorDef` (that shortcut was dropped in review round 3). Any other spelling of a listed member's name in an undecided file is a `--check` problem ("field_0x68 here may belong to another class"), as is a `using namespace` that names a family word. Another class's own member declarations are not reported.
4. **Every file: a qualified name ties only when the whole qualifier is read.** A `::` that continues a qualifier the pattern did not take in, i.e. one after `)`, `>`, `]` or a name (`Outer<int>::CActorDef`, `decltype(h) ::CActorDef`, `H(CCut)::CActorDef`), means the name ties nothing. A listed member reached through such a name, or through a qualified name of another class (directly as `...::CActorDef::field_0x68`, or as the type of the variable the member is read on), is a `--check` problem (`qualified_problems`), whatever file it is in. The same holds where a macro the tree or the text defines (object-like, or a call of a function-like one) stands directly before the name, since it may expand to `::` (`decltype(h) SEP CActorDef`, `Q(decltype(h)) CActorDef`).
5. **No file or flag may `#define` a listed class's short name.** Any such `#define` is a `--check` problem outright, whatever the family (`define_problems`). The scan covers `src/`, `include/`, `drafts/`, `lib/` and `port/`, with backslash-continued lines joined first. A `-D` of such a name in the compiler flags of `tools/buildcfg.py` is refused the same way.
6. **Every other file** behaves as before this pull request.

There is no per-declarator scope reasoning: the scope-parsing code of the earlier commits on this branch (qualified-declarator contexts, alias expansion and directive tracking per text) is removed. Where the tool cannot decide which class a name means, it refuses.

### Tests

Against `main`, the test file only gains lines (0 removed); all 51 earlier tests pass unchanged, with 13 new ones (64 in all, run with the venv).
- `QualifiedNames` (6): the nested class, the generator's namespace spelling and a namespace named `CCutSceneDef::CActorDef` no longer block the row, and `--check` over a temporary tree accepts it; a second definition of the same qualified class is refused naming both places; a variable of the nested type is no use of the outer member and vice versa; the undecided files of the fixture are listed; in an undecided text nothing ties, rooted or not, for the qualified, variable and override rules; outside one, `::CActorDef` ties as before.
- `QualifiedNamesReview` (7): every review fixture of rounds 1 and 2 refuses or ties nothing; every round-3 and final-pass fixture (E1 to E7c below) ties nothing **and** fails `--check` at the use; a `#define` of the listed class's short name fails `--check`, also across continued lines, under `port/`, and as a `-D` in `tools/buildcfg.py`; a rooted name with nothing before its `::` still ties in a decided file; without the holder in reach, the short name ties as before.

| Fixtures | Case | Closed by |
|---|---|---|
| A1, A1b, B1, B1b | out-of-line member of a class template / nested template / template argument with parentheses | the file spells the holder: undecided |
| A2, A2c, B2, B2b, B3b | using-declaration of another class of the name (through aliases, in a body, in a class) | using-declaration problem; sibling clash |
| A2b, B3, B3c, C7 | `using namespace` into a namespace holding the name (through aliases, across files) | directive relations join the family; the directive is a problem |
| A3, B4, B4b, C4, C5 | base clause or class head of a class defined with a qualified name or inside a holder-derived class | undecided; the override rule ties only a rooted base there |
| A4, B5, B6, B6b, B7, B8 | initializers, static arrays, lambdas, return and trailing return types in the holder's scope | undecided |
| C1, C2 | out-of-line member of the holder, of a class derived from it | undecided |
| C6, C10 | inline namespace; a namespace's own class used inside it | clash, as before |
| C8 | nested class made by a macro | macro calls with the short name are nested classes; the file is undecided |
| D1 | class derived from the holder, defined in another file than the use | derived classes join the family tree-wide |
| D2, D3 | `typedef` / `using` alias of the holder | aliases join the family |
| D4 | macro whose body names the holder | the macro name joins the family |
| E1 | `Outer<int>::CActorDef::field_0x68` | `::` after `>` continues a qualifier: no tie, `qualified_problems` |
| E2, E2b, E2c | `decltype(h)::CActorDef`, with whitespace before `::`, and as a variable's type, in a file with no family word | `::` after `)`: no tie, `qualified_problems` |
| E3 | `H(CCut)::CActorDef` (token pasting) | `::` after `)`: no tie, `qualified_problems` |
| E4 | `decltype(CCutSceneDef())::CActorDef` | undecided, and continued |
| E5 | `::CActorDef` inside the holder | undecided: the rooted shortcut is gone |
| E6, E6b | the holder or an alias of it inside `#if 0` / `#ifdef` | counts as code: undecided |
| E7, E7b | `#define SEP ::`, then `decltype(h) SEP CActorDef::field_0x68`, or as a variable's type | a macro before the name: no tie, `qualified_problems` |
| E7c | `#define Q(x) x::`, then `Q(decltype(h)) CActorDef::field_0x68` | a macro call before the name: no tie, `qualified_problems` |
| (macro name) | `#define CActorDef CCutSceneDef::CActorDef` in a header, used by an includer | the `#define` itself fails `--check` |
| F3 | the same `#define` written across backslash-continued lines | continued lines are joined before the scan |
| F2 | the same in `port/`, or as `-DCActorDef=...` in `tools/buildcfg.py` | `port/` and the flags are scanned |

### Evidence on the real tree

- **origin/main (ba2336b3b, 48 rows)**, old tool against this branch's head, in a temporary worktree: `--check` output, the row listing and every tie `spans()` and `variable_ties()` make over all sources under `src/`, `include/`, `drafts/` and `lib/` (69 ties, compared as a digest) are identical. None of the new refusals fires on `main`: `qualified_problems` and `define_problems` find nothing, and no row's short name is among the tree's 1023 macro names.
- **Undecided files**: none for any row on `main` (no row has a nested namesake). For the `CActorDef` rows of #1136, the family is `{CCutSceneDef}` and the undecided files are the two generated ones: `src/reflection/CCutSceneDef.cpp` and `src/reflection/key_element_values_01.cpp`.
- **The CActorDef rows**: on a temporary, uncommitted copy with the three rows of #1136 appended, the old check reports the false clash plus three missing comments; the new one reports only the 3 comment problems (`include/reflected/CActorDef.h` needs a comment directly above each member saying "Documented unknown"; today each has a trailing comment).

### Known limits

These limits are shared with `main`'s tool. None of them is new here, and this change makes none of them wider:
- **A nested class made by a macro defined elsewhere.** A lowercase macro defined in one file and called with the short name in another is not seen. Calls are indexed tree-wide only for upper-case macro names; within one text, a call in any case is seen.
- **Digraph braces.** A block written with `<%` and `%>` is not read as a block.
- **A class nested only in an anonymous struct.** In `struct { struct CActorDef {...}; } g;` the anonymous struct holds the class, but it has no name for a family to carry.
- **Class heads the pattern cannot read.** Line splices (`\` then a newline) are not modelled. In the review's splice fixture nothing ties. A comment inside a qualifier is blanked to whitespace, so `decltype(h) /* x */ :: CActorDef` is still read as continued and refused.

One false refusal is new: a keyword such as `sizeof` directly before a rooted name is read as part of the qualifier. That use is refused, never tied.

Gates run: the module's tests and the modules importing the helper, `gen_commands.py --check` (current), `policy_check.py` (0 problems).

**Eight held byte matches on inline-helper statics, own local statics and an own jump table (#1141, 2026-12-08).**

Eight functions that already byte-matched move from `drafts/` to `src/` (4,944 bytes). Each was held only because `check.py` could not compare some relocation targets with the original's; the hand-written unchecked ceiling rises from 12,648 to 12,694 for exactly these functions, under the owner's standing approvals (inline-helper statics, a function's own jump table, and since 2026-12-08 a function's own local static and its guard).

| Function | Size | Unchecked sites | Class |
|---|---|---|---|
| 0x7100632c8c | 424 | 8 | statics and guards of two inline helpers, each recorded in `data/inline_statics.csv` |
| 0x7100c12c00 | 784 | 3 | the string pool helper's static and guard, recorded in `data/inline_statics.csv` |
| 0x71011f3f88 | 740 | 7 | `Kind_MODELUPDATER()`'s static and guard, recorded in `data/inline_statics.csv` |
| 0x7100e9cd0c | 940 | 9 | `Kind_LIFE()`'s and the string pool helper's statics and guards, recorded in `data/inline_statics.csv` |
| 0x7100e9d0b8 | 320 | 4 | its own local static and guard |
| 0x7100dadb30 | 700 | 7 | its own local static and guard |
| 0x710114c618 | 608 | 7 | its own local static and guard |
| 0x71010bf250 | 428 | 1 | its own jump table |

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

