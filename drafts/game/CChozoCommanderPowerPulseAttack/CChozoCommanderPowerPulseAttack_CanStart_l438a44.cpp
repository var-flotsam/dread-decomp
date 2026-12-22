// CChozoCommanderPowerPulseAttack unit: whether the attack can start. The commander list must be
// empty and the target ahead of the owner, or the owner's movement must allow it. Names and layouts
// are placeholders.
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
    bool ahead = toTarget.x * m.m[2] + toTarget.y * m.m[6] + toTarget.z * m.m[10] >= 0.0f;
    bool turns = false;
    if (!ahead) {
        void* movement = self->owner->field_0x218;
        if (!movement)
            return false;
        turns = fn_71010cab0c(movement);
    }
    return ahead | turns;
}
