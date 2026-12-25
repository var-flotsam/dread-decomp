// CYamplotXStepAttack's unit: whether the attack can step (the owner's movement is of kind 1, the actor and
// its target are not both at the origin, they are within 250 across and the actor is above the target by
// less than 200).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/UnkZeroVector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CEnemyMovement.h"
#include "game/UnkActor.h"
#include "game/UnkAttack.h"
#include "types.h"

using base::math::CVector3D;
using base::reflection::ReflectedObject;

// Whether `a` lies within 0.001 of `b` on every axis.
inline bool IsNear_l6ed714(const CVector3D& a, const CVector3D& b) {
    return a.x - 0.001f <= b.x && a.x + 0.001f >= b.x && a.y - 0.001f <= b.y && a.y + 0.001f >= b.y &&
           a.z - 0.001f <= b.z && a.z + 0.001f >= b.z;
}

bool fn_71006ed714(UnkAttackBase* self, UnkActor* actor) {
    // The owner's +0x1f0 is its movement component.
    ReflectedObject* mv = static_cast<ReflectedObject*>(self->field_0x8->field_0x1f0);
    ReflectedObject* movement = mv && fn_710009d50c(mv->refl_GetDynamicClass(), fn_71010c74e0()) ? mv : nullptr;
    if (fn_71010cc3a4(movement) != 1)
        return false;
    CVector3D pos{actor->field_0x44, actor->field_0x54, actor->field_0x64};
    UnkActor* target = fn_7100d7c990(actor);
    CVector3D target_pos{target->field_0x44, target->field_0x54, target->field_0x64};
    if (IsNear_l6ed714(pos, g_unk_710164779c) && IsNear_l6ed714(target_pos, g_unk_710164779c))
        return false;
    if (!(fabsf(target_pos.x - pos.x) <= 250.0f))
        return false;
    if (!(pos.y > target_pos.y))
        return false;
    return pos.y - target_pos.y < 200.0f;
}
