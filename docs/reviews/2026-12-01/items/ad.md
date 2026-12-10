# (ad)

Detail of one item of the follow-ups to the independent review of 2026-12-01; the index is `../followups.md`.

An item of 2026-12-02 or later.

(ad) **Held byte matches in `drafts/`, from #957** (the table is in the untracked
`build/recipes2/reloc_held.md`): 0x71005c3160 (CHydrogigaAIComponent's unit) has 4 unchecked relocations,
all to its own local static `s_rail` and that static's guard: the same class as 0x710049a664, outside the
standing approvals, so it waits for the owner. When promoted, its two placeholder structs need file-local
names (`struct_check` fails on a clash with `UnkTU883_Hydrogiga_ovb0166.cpp`). 0x71005f5c3c
(CKraidShockerSplashAttack) has 1: the call to the generated `refl_FindTyped` specialization for
0x71005f5f1c, which is `O`; the fix is for `check.py` to resolve that generated template name to its
address, not a ceiling. **Still open on 2026-12-05 after #964:** `check.py` cannot tie the generated
specialization `refl_FindTyped<UnkRefl_fn_71005f5f1c>` (the name the draft calls,
`drafts/game/CKraidShockerSplashAttack/fn_71005f5c3c.cpp`) to 0x71005f5f1c; both drafts are still graded
`match` and held in `drafts/INDEX.csv`. A tool change (in `check.py`'s target resolver or `asmdiff.py`'s
symbol mapping), then the promotion.
