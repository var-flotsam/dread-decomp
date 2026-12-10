# (af)

Detail of one item of the follow-ups to the independent review of 2026-12-01; the index is `../followups.md`.

An item of 2026-12-02 or later.

(af) **Open from the string-pool and reflection layouts (#948, #950, #951, #954):** rerun `gen_clones.py`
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
