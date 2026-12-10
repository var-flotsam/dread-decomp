# (bi)

Detail of one item of the follow-ups to the independent review of 2026-12-01; the index is `../followups.md`.

An item of 2026-12-02 or later.

(bi) **Open, leftovers of #1023 to #1028 (each checked in the tree on 2026-12-06):** `DamageRequest`
(`include/game/DamageRequest.h`) keeps 43 typed `field_0x..` members and a 4-byte pad nothing touches;
naming them means reading its some 80 hand-written consumers and their local layouts together; `WeaponHit`
keeps `field_0xc` and `field_0x10`. `CollisionHit` keeps six typed placeholders; `CCameraCtrl` twelve
(`field_0x18` to `field_0xc4`, each with what is known in #1024) and `CameraView` three; `CMovementComponent`
twelve (#1025). The local views #1025 says its layout supersedes were not removed: thirteen movement views
in `src/game/CMovementComponent/` (among them `include/game/UnkMovementComponent.h`), three 0x48-byte hit
views that are `CollisionHit`, and the base part of subclass views such as `CSteeringMovement`'s and
`CProjectileMovement`'s. `include/game/UnkXformNode.h` keeps its file name, and `UnkXformNode`, `UnkVec3f`
and `UnkMatrix44` keep theirs (#1028); five notes in `data/names.csv` still say `UnkXform` (only
`tools/rename.py` edits that file). `base::UnkDeferredInvokeTraits`, the out-of-line `Add` and `Remove`
(`fn_71004f3cf0`, `fn_71004f3ea4`) and the local `UnkDeferredCallback_l76f344` remain (#1027).
