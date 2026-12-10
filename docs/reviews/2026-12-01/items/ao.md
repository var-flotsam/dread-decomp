# (ao)

Detail of one item of the follow-ups to the independent review of 2026-12-01; the index is `../followups.md`.

An item of 2026-12-02 or later.

(ao) **Open, small leftovers of #966 to #973:** `base::HeapBuffer::vf_0x20` (slot 4, stores 3 through its
argument; `include/base/HeapBuffer.h`); `fn_710007c080`'s declaration in `include/game/UnkTU56.h` still reads
`(CRntFile*, void* data, u32 flags, u64 size)` where the second argument is the buffer and the fourth the
allocator (its callers' views change with it); the registry view `UnkFileOpener_l07c1ac` and
`UnkRegistry_0x70`; `CTypedValue::kind`'s name against what it holds (the allocation flags passed to the
default allocator); `UnkReflTypedPtr::type` still `char*`, cast once where it meets the typed member. The
property bag's leftovers are under (ah).
