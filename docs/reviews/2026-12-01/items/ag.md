# (ag)

Detail of one item of the follow-ups to the independent review of 2026-12-01; the index is `../followups.md`.

An item of 2026-12-02 or later.

(ag) **Open, from #961 (a hub migration):** the ref-counted object behind weak handles has four
declarations: `base::UnkRefCounted` (`include/base/UnkDestructors.h`), `::UnkRefCounted`
(`include/game/UnkCallbackBase.h`), `UnkRefObject` (`include/game_s2/UnkRefObject.h`, the base of
`WeakHandle`) and the local `UnkRefCounted` in `src/game_s7/UnkHandleS7.h`. Each has a vtable, a count at +8
and release through slot 2 at zero, so they are one class; about 140 files name one of them. They differ in
ways that change code (a virtual destructor through `delete` against a `Delete()` or `vf_0x10` slot; a
count read through a union against a plain `s32`), so merging them is `tools/hub_migrate.py` verified with
`tools/baseline.py`. Many more file-local views of the same shape (`UnkRefCounted_<addr>`,
`UnkRefObject_<addr>`) exist under `src/`. No source names the class.
