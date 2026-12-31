// CQuetzoaChargeAttack's unit (tools/tu_map.py): aims the charge. After the base step (fn_71003608ac) it
// keeps the owner's position, and sends the owner's navigation (+0x298) a kind-5 parameter block
// (game_s2/UnkParams.h) facing the owner's forward axis, or the direction to the target when that lies
// between 70 degrees below and 20 degrees above the facing side (fn_7100644084).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/Matrix44.h"
#include "game/UnkActor.h"
#include "game/UnkAttack.h"
#include "game/UnkXformNode.h"
#include "game/behaviortree/UnkOptVec3_l5a5b98.h"
#include "game_s2/UnkParams.h"
#include "types.h"

struct UnkQuetzoaChargeVec_l643f30 {
    f32 x, y, z;
};

static inline UnkQuetzoaChargeVec_l643f30 Position(const UnkActor* actor) {
    UnkQuetzoaChargeVec_l643f30 pos = {actor->field_0x44, actor->field_0x54, actor->field_0x64};
    return pos;
}

struct UnkQuetzoaChargeAttack_l643f30 {
    u8 pad_0x0[0x8];
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x20];
    UnkQuetzoaChargeVec_l643f30 origin;  // 0x30
};

struct UnkChargeAttack_l644084 {
    u8 pad_0x0[0x8];
    UnkActor* actor;  // 0x8
};

// The owner's forward axis: the third column of its transform.
static inline base::math::Vector3 Forward(const UnkActor* actor) {
    const base::math::Matrix44& m = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(actor->field_0x38));
    return base::math::Vector3(m.m[2], m.m[6], m.m[10]);
}

// The direction towards the target actor's position, mirrored by the sign of an input, if its elevation is
// within limits.
bool fn_7100644084(UnkChargeAttack_l644084* self, const f32* from, const f32* side, f32* out) {
    UnkActor* target = fn_7100d7c990(self->actor);
    if (!target) {
        return false;
    }
    f32 tx = target->field_0x44;
    s32 sign = (*side > 0.0f) - (*side < 0.0f);
    f32 sgn = (f32)sign;
    f32 ty = target->field_0x54;
    f32 dx = tx - from[0];
    f32 dy = ty - from[1];
    f32 angle = atan2f(dy, dx * sgn);
    if (angle >= -1.2217305f && angle <= 0.34906584f) {
        f32 x = cosf(angle) * sgn;
        f32 y = sinf(angle);
        out[0] = x;
        out[1] = y;
        out[2] = 0.0f;
        return true;
    }
    return false;
}

void fn_7100643f30(UnkQuetzoaChargeAttack_l643f30* self) {
    fn_71003608ac(reinterpret_cast<UnkAttackBase*>(self));
    UnkActor* owner = self->owner;
    void* nav = owner->field_0x298;
    if (!nav)
        return;
    self->origin = Position(owner);
    base::math::Vector3 dir = Forward(owner);
    fn_7100644084(reinterpret_cast<UnkChargeAttack_l644084*>(self), &self->origin.x, &dir.x, &dir.x);
    UnkParams params;
    params.field_0x1c = 0;
    __builtin_memset(params.field_0x8, 0, 13);
    params.field_0x30 = 0;
    __builtin_memset(params.field_0x20, 0, 16);
    params.vtable = g_unk_7101a25b10 + 2;
    params.field_0x39 = 0;
    params.field_0x3b = 0;
    params.field_0x3d = 0;
    params.field_0x34 = 5;
    params.field_0x18 = 0;
    params.field_0x1c = 1;
    // The facing a parameter block carries (its +0x8), and whether it is set.
    UnkOptVec3_l5a5b98* facing = reinterpret_cast<UnkOptVec3_l5a5b98*>(params.field_0x8);
    facing->value = dir;
    facing->has = true;
    fn_71006f4b0c(nav, &params, 1);
}
