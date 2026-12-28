// CPoisonFlyDiveAttack's unit: probes the collision tree along the dive direction (100 units from the
// owner's position) and, on a hit, gives the hit.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/math/CVector.h"
#include "game/UnkAssignedSlot.h"
#include "game/UnkGameManager.h"
#include "game/UnkHitObject_l632aac.h"
#include "game/UnkHitRef_l632aac.h"
#include "game/UnkHitVec_l632aac.h"
#include "game/UnkHit_l632aac.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

// The segment query's callback object: the closest hit so far and the segment's origin.
struct UnkSegmentQuery_l632aac {
    void** vtable;
    UnkHit_l632aac hit;
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;
    u64 field_0x68;

    explicit UnkSegmentQuery_l632aac(const CVector3D& o) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin.x = o.x;
        origin.y = o.y;
        origin.z = o.z;
        field_0x68 = 0;
    }
    ~UnkSegmentQuery_l632aac() { vtable = g_unk_7101a20ed8 + 2; }
};

// The segment fn_7100d5c518 tests: its two ends and the vector between them.
struct UnkSegment_l632aac {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkSegment_l632aac(const CVector2D& s, const CVector2D& e) {
        start.x = s.x;
        start.y = s.y;
        end.x = e.x;
        end.y = e.y;
        delta.x = e.x - s.x;
        delta.y = e.y - s.y;
    }
};

struct UnkTree;
struct UnkBox;

// The owner's transform: a 3x4 matrix whose last column is the position.
struct UnkDiveTransform_l632aac {
    u8 pad_0x0[0x38];
    f32 m[3][4];
};

struct UnkPoisonFlyDiveAttack_l632aac {
    u8 pad_0x0[8];
    UnkDiveTransform_l632aac* transform;
    u8 pad_0x10[0x38];
    CVector2D dir;
};

bool fn_7100632aac(UnkPoisonFlyDiveAttack_l632aac* self, UnkHit_l632aac* out_hit) {
    UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
    const UnkDiveTransform_l632aac* xf = self->transform;
    f32 x = xf->m[0][3];
    f32 y = xf->m[1][3];
    UnkSegment_l632aac segment(CVector2D{x, y}, CVector2D{x + self->dir.x * 100.0f, y + self->dir.y * 100.0f});
    UnkSegmentQuery_l632aac query(CVector3D{x, y, xf->m[2][3]});
    if (!fn_7100d5c518(tree, 0x80409, reinterpret_cast<const UnkBox*>(&segment), &query, 2))
        return false;
    *out_hit = query.hit;
    return true;
}
