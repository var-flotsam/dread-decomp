# Held on a declaration

Detail of one item of the follow-ups to the independent review of 2026-12-01; the index is `../followups.md`.

From the open items of the 2026-11-28 to 12-01 session.

**Held on a declaration:** 0x7100dccd90 (is `g_unk_71727bd298` a property name or an id? #843),
0x7100494c9c (matches as `u32`, but its caller tests a `bool`; as `bool` it does not match; #843) and
`fn_7100e711dc` (byte-matches, but its callee's `UnkIdWords4` is move-only and local to a `.cpp`; needs one
shared copyable record type, #848). `name_check.py` reports one `INLINE-STATIC` case, `StaticZero_b152()`,
defined in two files with different statics (#841; not failing `--strict` yet).
