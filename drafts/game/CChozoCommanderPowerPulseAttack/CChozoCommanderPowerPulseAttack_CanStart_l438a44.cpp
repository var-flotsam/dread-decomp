// CChozoCommanderPowerPulseAttack unit: whether the attack can start. The commander list must be
// empty and the target ahead of the owner, or the owner's movement must allow it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "game/CChozoCommanderGroundAttack.h"
#include "game/CEnemyMovement.h"
#include "game/UnkActor.h"
#include "types.h"

struct UnkCommanderEntry_ovb0073;

struct UnkCommanderList_ovb0073 {
    UnkCommanderEntry_ovb0073** data;
    u32 count;
};

UnkCommanderList_ovb0073* fn_7100459f94();

struct UnkPowerPulse_l438a44 {
    u8 pad_0x0[0x8];
    UnkActor* owner;  // 0x8
};

static inline base::math::CVector3D Pos_l438a44(const UnkActor* actor) {
    return {actor->field_0x44, actor->field_0x54, actor->field_0x64};
}

bool fn_7100438a44(UnkPowerPulse_l438a44* self) {
    if (!fn_710042bb38(reinterpret_cast<UnkHypersparkAttack3_ovb0023*>(self)) || fn_7100459f94()->count != 0)
        return false;
    UnkActor* target = fn_7100d7c990(self->owner);
    if (!target)
        return false;
    UnkActor* owner = self->owner;
    base::math::CVector3D toTarget = Pos_l438a44(target) - Pos_l438a44(owner);
    const base::math::Matrix44& m = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(owner->field_0x38));
    f32 forwardX = m.m[2];
    f32 forwardY = m.m[6];
    f32 forwardZ = m.m[10];
    bool ahead = toTarget.x * forwardX + toTarget.y * forwardY + toTarget.z * forwardZ >= 0.0f;
    if (!ahead && !self->owner->field_0x218)
        return false;
    return (!ahead && fn_71010cab0c(self->owner->field_0x218)) || ahead;
}
