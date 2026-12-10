# (am)

Detail of one item of the follow-ups to the independent review of 2026-12-01; the index is `../followups.md`.

An item of 2026-12-02 or later.

(am) **Open, from #969, #972 and #982 (a class batch):** `base::UnkDefaultAllocator` and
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
