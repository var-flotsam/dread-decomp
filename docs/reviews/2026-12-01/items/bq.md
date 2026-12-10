# (bq)

Detail of one item of the follow-ups to the independent review of 2026-12-01; the index is `../followups.md`.

An item of 2026-12-02 or later.

(bq) **Done, the Duet credit of 2026-12-06 and 2026-12-07 (briefs K to O, #1043), pull request by pull
request (each as its description states it):** **K** (vector and matrix names): #1055 (`UnkVec3f` folded
into `base::math::CVector3D`) was closed without merging, item (br); #1056 named `UnkMatrix44` and
`UnkCopyMatrix` `base::math::Matrix44` and `CopyMatrix` (inferred, no source names it; bytes compared with
the system Clang 18 over 307 sources, `check` the proof of record). **L** (enum bases): #1051 gave 204
hand-written declarations of 179 reflected enums the descriptors' `s32` with no byte change and left eight
enums (24 declarations) for the regenerate. **M** (type names defined in more than one file): #1046, #1048
and #1052 moved 35, 34 and 28 same-text definitions to one header each; #1054 included the SDK header in
`malloc_init_ovb0042.cpp` and listed the layout disagreements, item (bt). `struct_check.py` now reads 136
names in more than one file, 20 with the same text everywhere and 116 with different texts (61 with a
function body in one file); it read 234, 117, 117 before the batches. **N** (handle and link names): #1047
named `base::UnkRefHandle` `base::CountedRef` (inferred); #1049 named the type-erased array and its parts
`ErasedValueVector`, `OwnedErasedValueVector`, `ErasedValue` and `ErasedValueOps` (inferred; kept a plain
struct, not `CRntVector<ErasedValue>`, because `CRntVector`'s default member initialisers would change the
constructors that build it field by field); #1050 named `UnkGameLinkBase` `CBaseGameLink` (reflection's name)
and removed both steering unions, item (bs). **O** (`refl_families.py`): #1053, item (bu). **Local
follow-ups:** #1057 regenerated `src/clones/` (it spells `base::CountedRef` and `base::math::Matrix44`, so
the two aliases `UnkRefHandle` and `UnkMatrix44` are gone) and declared the eight enums with their registered
values (their 24 hand-written declarations went to `s32`; six `data/class_member_types.csv` rows removed; no
byte change, `verify.py` PASS with `O 96405 -> 96405`); #1058 named the second three-float vector
`base::math::Vector3`, item (br), and the sub-family table did not move. Naming `UnkVec3f` freed no
reflection function, so the open survey's estimate for that cluster (about 489, `CMovementComponent` and
`CollisionHit`; item (bm)) depends on the other names in it, the coordinator's account.
