# (z)

Detail of one item of the follow-ups to the independent review of 2026-12-01; the index is `../followups.md`.

An item of 2026-12-02 or later.

(z) **Open, from #940 and #942 (inline special members):** `data/special_copies.csv` has two rows (the
`CStrId` and `CFilePathStrId` destructors). The other candidates cannot take a row as they are: the objects
reference the D1 of a destructor declared out of line and define no weak copy, so a row would change
nothing. A declaration label plus a name would do for `CClass` (2,354 references, target 0x7100096604),
`AttributeKey` (89, 0x7100005358), `UnkReflRegistry` (88, 0x71002eba40) and `CType` (39, 0x710009cc04);
`CPointerType` (1,160) first needs its 4-byte target 0x710009c128 confirmed as the destructor; `UnkIdTable`,
`UnkStrIdTable<...>` and `UnkReflSingleton` (153, 86, 81) share one slot and one unmatched target,
0x71000407f0, listed at 95,944 bytes (a bound to fix first), and the table rightly refuses three classes at
one address. Also unresolved: `lift_static::StrId::~StrId` (6) and a few local record destructors.
