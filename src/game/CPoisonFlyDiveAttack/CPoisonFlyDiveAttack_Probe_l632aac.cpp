// CPoisonFlyDiveAttack's unit: probes the collision tree along the dive direction (100 units from the
// owner's position) and, on a hit, gives the hit.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/math/CVector.h"
#include "game/UnkAssignedSlot.h"
#include "game/UnkGameManager.h"
#include "game/UnkHitObject_l632aac.h"
#include "game/UnkHitRef_l632aac.h"
#include "game/UnkHitSegment2D.h"
#include "game/UnkHitVec_l632aac.h"
#include "game/UnkHit_l632aac.h"
#include "game/UnkNearestHitQuery.h"
#include "game/UnkTU2510.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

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
    UnkHitSegment2D segment(CVector2D{x, y}, CVector2D{x + self->dir.x * 100.0f, y + self->dir.y * 100.0f});
    UnkNearestHitQuery<UnkHit_l632aac> query(CVector3D{x, y, xf->m[2][3]});
    if (!fn_7100d5c518(tree, 0x80409, reinterpret_cast<const UnkBox*>(&segment), &query, 2))
        return false;
    *out_hit = query.hit;
    return true;
}
