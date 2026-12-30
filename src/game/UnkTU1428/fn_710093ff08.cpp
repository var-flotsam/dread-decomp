// CMorphBallMovement's unit (hint only): drops the ball's collision shape from `pos` straight down by up to
// `distance` through the game manager's collision tree and gives where it stops (`pos` when nothing is in
// the way), whether it hit, and the hit.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/math/CVector.h"
#include "game/CAbilityShinespark.h"
#include "game/CCharacterMovement.h"
#include "game/UnkCollisionHitAssign.h"
#include "game/UnkGameManager.h"
#include "game/UnkMatrix44_7100078c9c.h"
#include "game/UnkTU365.h"
#include "game/UnkTU54.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "game/logic/collision/UnkBvhTree.h"
#include "game/logic/collision/UnkBvhTreeSweep.h"
#include "types.h"

using base::math::CVector2D;

struct UnkDropHit_l93ff08;

// The hit query the sweep fills.
struct UnkDropQuery_l93ff08 {
    void** vtable;
    UnkCollisionHit_7101a20ed8 hit;
    bool field_0x50;

    UnkDropQuery_l93ff08() {
        vtable = g_unk_7101a23590 + 2;
        field_0x50 = false;
    }
    ~UnkDropQuery_l93ff08() { vtable = g_unk_7101a20ed8 + 2; }
};

struct UnkDropCollider_l93ff08 {
    u8 pad_0x0[0x158];
    UnkShape* shape;  // 0x158
};

struct UnkDropBall_l93ff08 {
    u8 pad_0x0[0x3b8];
    UnkDropCollider_l93ff08* collider;  // 0x3b8
    UnkDropCollider_l93ff08* override_collider;  // 0x3c0
    u32 mask;  // 0x3c8
};

base::math::Vector3 fn_710093ff08(UnkDropBall_l93ff08* self, const base::math::Vector3* pos, f32 distance, bool* out_hit,
                       UnkDropHit_l93ff08* out_info) {
    auto* out = reinterpret_cast<UnkCollisionHit_7101a20ed8*>(out_info);
    base::math::Vector3 result = *pos;
    UnkGameManagerSub_0x608* collision = g_unk_7101d47310->field_0x608;
    if (!collision)
        return result;
    UnkTree* tree = static_cast<UnkTree*>(collision->field_0x820);

    base::math::Vector3 start = *pos;
    CVector2D sweep = {0.0f, -distance};
    UnkDropCollider_l93ff08* collider = self->override_collider ? self->override_collider : self->collider;
    UnkShape* shape = collider ? collider->shape : nullptr;

    UnkDropQuery_l93ff08 query;
    u32 mask = self->mask;
    UnkMatrix44_7100078c9c xf = BuildTranslationMatrixFromVec3(start);
    bool hit = false;
    if (SweepShapeAgainstCollisionTree(tree, mask, shape, reinterpret_cast<const UnkMtx44*>(&xf), reinterpret_cast<const Vec2*>(&sweep),
                      &query, false)) {
        result = start + base::math::Vector3(sweep.x, sweep.y, 0.0f) * query.hit.fraction;
        hit = true;
        if (out)
            AssignCollisionHit(out, &query.hit);
    }
    if (out_hit)
        *out_hit = hit;
    return result;
}
