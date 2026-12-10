# (br)

Detail of one item of the follow-ups to the independent review of 2026-12-01; the index is `../followups.md`.

An item of 2026-12-02 or later.

(br) **Finding: two three-float vector types, not one (#1055's closing comment, #1058).** (1)
`base::math::CVector3D` is trivially copied: eight compiler-generated copy, move and assignment operators
of reflected structures that hold one (`CCooldownXBossLavaDropsMovementDef`,
`KeyElementValue<TBigkranXSpitLaunchPattern>`, `CSamusMagnetGloveMovementState::CParams`,
`minimap::CAnimatedValue::SAnimConfig`) match with a trivially copied member and fail with a user-provided
word-by-word copy, and no source rewrite changes the compiler's operators. (2) The type #1055 renamed away
needs its word-by-word copy: a trivial copy with an empty destructor breaks functions written against it
(two of three in `src/game/UnkXformAngles.cpp`) and changes 273 files. (3) `src/game/UnkCollisionContacts.cpp`
(six functions) fits neither single definition; only both types side by side reproduce it. On #1055's head
merged with `main`, `check` showed 47 functions losing their match and 10 equivalence verdicts going stale.
So `main` had the design right; the second type is `base::math::Vector3` in `include/base/math/Vector3.h`
(inferred, so no `C` prefix; the header comment records the three pieces of evidence, and `CVector.h` points
to it). Other names that start with the old one (`UnkVec3fR`, `UnkVec3f_<suffix>`, `UnkVec3fCopy_ovb0032`,
`UnkVec3fOps.h`, `UnkVec3fVector`) are untouched. About 50 files define their own placeholder matrix or 2D or
4D vector types (the coordinator's count) that could be folded into the named ones.
