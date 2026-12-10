# (an)

Detail of one item of the follow-ups to the independent review of 2026-12-01; the index is `../followups.md`.

An item of 2026-12-02 or later.

(an) **Open, from #966 and #967 (old-style invokers):** hand-written invokers still take
`UnkReflValue* const* args`: 151 lines in 94 files under `src/` (none in `src/clones/`; a search on
2026-12-06 that counts declarations and uses too, against #967's estimate of about 123 definitions). The four
templates in `include/base/reflection/UnkReflValue.h` (`refl_SetFieldStrId`, `refl_SetFieldValue`,
`refl_SetFieldMinNotify`, `refl_SetFieldApply`) need `tools/gen_clones.py`'s output regenerated with them
(about 470 instantiations); `src/game_s1/fn_71001109c4.cpp`'s macro defines five. Converting one: the object
through `static_cast<char*>(object)`, the arguments through `args->values`.
