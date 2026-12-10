# (j)

Detail of one item of the follow-ups to the independent review of 2026-12-01; the index is `../followups.md`.

An item of 2026-12-02 or later.

(j) **Open, from #902:** 0x7100103ef0 (unit 99's static initialiser) matches but is held: it registers
the sub-allocator's destructor with the exit handler through a free function declared under that
destructor's label, which `include/base/UnkDefaultAllocator.h` declares only as `~UnkSubAllocator`, so
`decl_check --strict` fails. It waits for an out-of-line destroy function of the `CStrId_Destroy` kind or
a `decl_check` rule for destructors. Also from #902: a shared header for the file-local inline-string
type many files spell out; the two views of unit 112's data block (0x7100140400 and
`src/base/UnkTunableRegistry.cpp`) to reconcile into one layout.
