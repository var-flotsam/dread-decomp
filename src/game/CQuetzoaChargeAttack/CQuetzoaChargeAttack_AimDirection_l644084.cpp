// CQuetzoaChargeAttack: computes a direction towards the target actor's position, mirrored by the sign of an input,
// if its elevation is within limits.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "game/UnkActor.h"
#include "types.h"

struct UnkChargeAttack_l644084 {
    u8 pad_0x0[0x8];
    UnkActor* actor;  // 0x8
};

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
