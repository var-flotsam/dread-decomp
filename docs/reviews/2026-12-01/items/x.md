# (x)

Detail of one item of the follow-ups to the independent review of 2026-12-01; the index is `../followups.md`.

An item of 2026-12-02 or later.

(x) **Open, from #936 and #941 (one text where there are several):** the inline `NoContact()` is the same
text in four files (`src/game/UnkCollisionContacts.cpp`,
`src/game/logic/collision/CPolygonCollectionShape.cpp`, `src/game_s7/fn_7100d541c0.cpp`, and
`src/game/UnkTU2509/UnkTU2509_BoxVsPolygons_ld52bd0.cpp`, where it is `static inline`); one header helper
would be cleaner. From #936: `UnkRenderItemPair_b64a2` stays the release functions' view of the first 0x10
bytes of `UnkFadeQuads_ovb0259`; merging the two (and the item and quad-node types) is a follow-up.
