// CGooplotJumpAttack unit: sweeps a 32-unit circle from the attack's position towards its
// owner's and, when the collision tracker reports a hit, copies the hit out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/math/CVector.h"
#include "base/math/UnkTranslationMatrix44.h"
#include "game/UnkGameManager.h"
#include "game/UnkNearestHitQuery.h"
#include "game/UnkSegmentHit_ld5b268.h"
#include "game/logic/collision/UnkBvhTree.h"
#include "game/logic/collision/UnkBvhTreeSweep.h"
#include "game/logic/collision/UnkCircleShape_7100d61664.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkJumpAttack_l594d5c;
struct UnkJumpHit_l594d5c;

struct UnkJumpOwner_l59562c {
    u8 pad_0x0[0x38];
    f32 transform[12];

    CVector3D GetPosition() const {
        CVector3D p;
        p.x = transform[3];
        p.y = transform[7];
        p.z = transform[11];
        return p;
    }
};

struct UnkGooplotJumpAttack_l59562c {
    u8 pad_0x0[0x8];
    UnkJumpOwner_l59562c* owner;
    u8 pad_0x10[0x60];
    CVector3D position;
};
static_assert(__builtin_offsetof(UnkGooplotJumpAttack_l59562c, position) == 0x70, "layout");

bool fn_710059562c(UnkJumpAttack_l594d5c* attack, UnkJumpHit_l594d5c* hit) {
    UnkGooplotJumpAttack_l59562c* self = reinterpret_cast<UnkGooplotJumpAttack_l59562c*>(attack);
    UnkGameManagerSub_0x608* sub = g_unk_7101d47310->field_0x608;
    UnkTree* tree = sub ? static_cast<UnkTree*>(sub->field_0x820) : nullptr;
    if (tree) {
        bool clear = true;
        {
            UnkTranslationMatrix44 xf(self->position);
            UnkCircleShape_7100d61664 shape;
            shape.SetRadius(32.0f);
            CVector2D from;
            fn_710007b430(&from, &self->position);
            CVector2D to;
            {
                CVector3D target = self->owner->GetPosition();
                fn_710007b430(&to, &target);
            }
            CVector2D delta;
            delta.x = to.x - from.x;
            delta.y = to.y - from.y;

            UnkNearestHitQuery<UnkHit_ld5b268> query(CVector3D{self->position.x, self->position.y, self->position.z});
            if (SweepShapeAgainstCollisionTree(tree, 0x80409, reinterpret_cast<UnkShape*>(&shape),
                                               reinterpret_cast<const UnkMtx44*>(&xf),
                                               reinterpret_cast<const Vec2*>(&delta), &query, false)) {
                *reinterpret_cast<UnkHit_ld5b268*>(hit) = query.hit;
                clear = false;
            }
        }
        if (!clear)
            return true;
    }
    return false;
}
