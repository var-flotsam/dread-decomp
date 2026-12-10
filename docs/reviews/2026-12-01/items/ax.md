# (ax)

Detail of one item of the follow-ups to the independent review of 2026-12-01; the index is `../followups.md`.

An item of 2026-12-02 or later.

(ax) **Mostly done, #1026** (slot names inferred: the destructors, `GetSection`, `GetName`, `GetValueType`,
`GetHash`; 0x10, 0x18 and 0x38 stay `vf_<slot>`, 0x18 being true in one table). **Left:** the three
suffixed local types below, still in their sources (search, 2026-12-06). **Was open, from #1016 and
#1021:** `GameBBPropDef` keeps its slots as `vf_0x0` to `vf_0x40` although its
comment gives the roles of five (the section id, the name, the value's type, the word, a hash); the role of
the `u32` word at slot 0x38 is unknown, and three suffixed local types remain (`UnkIdSource_b190`,
`UnkIdSource_b239`, `UnkIdSource_b256`).
