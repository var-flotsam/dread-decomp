// CDropterDiveAttack's unit: when the attack is active, sweeps a circle of radius 20 at the owner's position
// 60 units along the owner's forward axis through the collision tree and returns whether it hits.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "game/UnkActor.h"
#include "game/UnkBallHit_l5cf2e8.h"
#include "game/UnkDropterDive_ovb0132.h"
#include "game/UnkGameManager.h"
#include "game/UnkLavaDropsShape_A2_b71.h"
#include "game/UnkNearestHitQuery.h"
#include "game/logic/collision/UnkBvhTreeSweep.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Matrix44;

__attribute__((visibility("hidden"))) extern const u8 g_unk_7101649ca4[];

bool fn_71004ea588(UnkDropterDive_ovb0132* self) {
    if (self->state == 0 || !fn_7100d7c990(self->owner))
        return false;

    UnkGameManagerSub_0x608* sub = g_unk_7101d47310->field_0x608;
    UnkTree* tree = sub ? static_cast<UnkTree*>(sub->field_0x820) : nullptr;

    UnkActor* owner = self->owner;
    f32 x = owner->field_0x44;
    f32 y = owner->field_0x54;
    f32 z = owner->field_0x64;
    CVector3D pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;
    const Matrix44& m = fn_710002614c(reinterpret_cast<const Matrix44*>(owner->field_0x38));
    f32 fwd_x = m.m[2];
    f32 fwd_y = m.m[6];
    f32 fwd_z = m.m[10];

    UnkLavaDropsShape_A2_b71 shape(g_unk_7101649ca4, 20.0f);

    Matrix44 xf = {{1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f}};
    xf.m[3] = pos.x;
    xf.m[7] = pos.y;
    xf.m[11] = pos.z;

    UnkNearestHitQuery<UnkBallHit_l5cf2e8> query(pos);

    CVector2D start;
    CVector2D end;
    fn_710007b430(&start, &pos);
    {
        CVector3D target;
        target.x = fwd_x * 60.0f + pos.x;
        target.y = fwd_y * 60.0f + pos.y;
        target.z = fwd_z * 60.0f + pos.z;
        fn_710007b430(&end, &target);
    }
    CVector2D delta;
    delta.x = end.x - start.x;
    delta.y = end.y - start.y;
    return SweepShapeAgainstCollisionTree(tree, 0x80409, reinterpret_cast<UnkShape*>(&shape),
                                          reinterpret_cast<const UnkMtx44*>(&xf), reinterpret_cast<const Vec2*>(&delta),
                                          &query, false);
}
