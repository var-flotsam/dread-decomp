// CAbilityGhostAura's unit: picks a side (0 none, 1 or 2) from the owner's movement vector and the ability's
// direction, and writes the matching sign of the direction as a vector.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include "base/math/IsNear.h"
#include "base/math/Vector3.h"
#include "game/UnkTU437.h"
#include "types.h"

struct UnkAimAngles_l30c1c0 {
    u8 pad_0x0[0xa8];
    f32 upper;  // 0xa8
    u8 pad_0xac[0xb8 - 0xac];
    f32 lower;  // 0xb8
};

struct UnkGhostAuraMovement_l30c1c0 {
    u8 pad_0x0[0x9ec];
    base::math::Vector3 speed;  // 0x9ec
};

struct UnkGhostAuraActor_l30c1c0 {
    u8 pad_0x0[0x1d8];
    UnkGhostAuraMovement_l30c1c0* movement;  // 0x1d8
};

struct UnkGhostAuraLink_l30c1c0 {
    u8 pad_0x0[0x30];
    UnkGhostAuraActor_l30c1c0* actor;  // 0x30
};

struct UnkGhostAura_l30c1c0 {
    u8 pad_0x0[0xc0];
    UnkGhostAuraLink_l30c1c0* link;  // 0xc0
    u8 pad_0xc8[0x3f0 - 0xc8];
    f32 dir_x;  // 0x3f0
};
static_assert(__builtin_offsetof(UnkGhostAura_l30c1c0, dir_x) == 0x3f0, "layout");

void fn_710030c1c0(UnkGhostAura_l30c1c0* self, s32* side, base::math::Vector3* out) {
    *side = 0;
    if (!self->link || !self->link->actor || !self->link->actor->movement)
        return;

    const base::math::Vector3 speed = self->link->actor->movement->speed;
    f32 angle = 0.0f;
    if (!IsNear(speed.z, 0.0f))
        angle = atan2f(speed.y, fabsf(speed.x));

    const auto& angles = reinterpret_cast<const UnkAimAngles_l30c1c0&>(g_tunable_aim);
    const bool too_steep = IsNear(speed.x, 0.0f) | !(angle <= angles.upper);
    if ((angle >= angles.lower) & !too_steep) {
        s32 kind = 1;
        if (!(speed.x > 0.0f && self->dir_x > 0.0f))
            kind = self->dir_x < 0.0f && speed.x < 0.0f ? 1 : 2;
        *side = kind;
    }

    switch (*side) {
    case 2:
        *out = base::math::Vector3((self->dir_x < 0.0f) - (self->dir_x > 0.0f), 0.0f, 0.0f);
        break;
    case 1:
        *out = base::math::Vector3((self->dir_x > 0.0f) - (self->dir_x < 0.0f), 0.0f, 0.0f);
        break;
    case 0:
        *out = base::math::Vector3(0.0f, 0.0f, 0.0f);
        break;
    }
}
