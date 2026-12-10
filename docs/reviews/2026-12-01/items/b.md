# (b)

Detail of one item of the follow-ups to the independent review of 2026-12-01; the index is `../followups.md`.

An item of 2026-12-02 or later.

(b) **Open:** 59 proved drafts were left in `drafts/` after #860 and #862; 17 were promoted on 2026-12-03
(#890 six, #891 seven, #892 three, #893 one), so 42 remain (derived: 59 minus 17, not re-proved). The survey
of #890 found that they do not cluster by class: no class frees four or more. What is left: 0x7100e71858
(the callee's record type is move-only), the effect-player pair 0x7101053850 and 0x7101053968 (its colour
argument and the layout of the effect player), CWeaponMovement's 0x7100ac82c0 (its three views disagree), the
pair of `UnkRegistry_b0248`, and the rest at one draft per class or with many declaration problems. Since #863 `drafts.py promote` holds a draft that is a copy of its whole unit (0x7100fc39b0).
**Since (#898, #905):** #898's proofs gave the same 42 and none landed; #905 landed 10 of them (among
them 0x7100ac82c0 and the registry pair 0x7100087ddc and 0x7100088360) with 31 functional drafts
by reconciling declarations. **Still held, by group (#905):** sent back after promotion (0x710106ef8c, an
offset cast and a multiply-then-divide index; 0x710028e71c, the polygon array types of unit 108;
0x7100241440, its own `UnkRcRef`); 0x710031833c, a match that needs a steering form (a second, asm-labelled
definition of a global); 0x7100e2eef8 (typing its callee as defined changes its code); 0x7100c91878 and
0x7100c91f48 (their element's destructor is a free function); 0x7100eae988 (`UnkBufferString` lives under
`src/game_aca57c/`); 0x7100e948b4 (minimap type clashes); 0x7100117aa8 and 0x71001186d8 (the polygon
types to unify); the cutscene objects 0x7101068c80, 0x710106cf74, 0x710106bcfc, 0x7101066438 (one layout
for the class); the KeyedArray templates 0x7100e711dc, 0x7100e71858, 0x7100e71b88; parameter counts that
differ from the tree's (0x71001932dc, 0x7100474d40, 0x7100380a04, and 0x71004cee70's `initializer_list`);
callers declared with other placeholder types, needing a per-class layout (0x7100226104, 0x710024f71c,
0x7100405854, 0x7100661e24, 0x7100d5a990, 0x7101105990, 0x71011e1404, 0x71001934e0, 0x710060ce44,
0x71011b9a1c; 0x7100494c9c, `bool` against `u32`); whole-unit copies with offset casts (0x71006fda48,
0x7100702ec4, 0x710077b638); 0x71011e1e50 (`unk_gui::UnkColor` lives in `src/game_s7/UnkGuiS7.h`).
The effect-player pair and 0x7100e71858 are as above.
