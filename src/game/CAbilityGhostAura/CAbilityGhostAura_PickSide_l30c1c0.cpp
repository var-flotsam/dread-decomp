// CAbilityGhostAura's unit: picks a kind, 0 to 2, from the direction the owner's input holds and the sign of the
// float at +0x3f0, and writes that sign as a vector along x: negated for 2, zero for 0. Names and layouts are placeholders.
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

struct UnkGhostAuraInput_l30c1c0 {
    u8 pad_0x0[0x9ec];
    base::math::Vector3 direction;  // 0x9ec
};

struct UnkGhostAuraActor_l30c1c0 {
    u8 pad_0x0[0x1d8];
    UnkGhostAuraInput_l30c1c0* input;  // 0x1d8
};

struct UnkGhostAuraLink_l30c1c0 {
    u8 pad_0x0[0x30];
    UnkGhostAuraActor_l30c1c0* actor;  // 0x30
};

struct UnkGhostAura_l30c1c0 {
    u8 pad_0x0[0xc0];
    UnkGhostAuraLink_l30c1c0* link;  // 0xc0
    u8 pad_0xc8[0x3f0 - 0xc8];
    f32 field_0x3f0;
};
static_assert(__builtin_offsetof(UnkGhostAura_l30c1c0, field_0x3f0) == 0x3f0, "layout");

void fn_710030c1c0(UnkGhostAura_l30c1c0* self, s32* kind, base::math::Vector3* out) {
    *kind = 0;
    if (!self->link || !self->link->actor || !self->link->actor->input)
        return;

    const base::math::Vector3 direction = self->link->actor->input->direction;
    f32 angle = 0.0f;
    if (!IsNear(direction.z, 0.0f))
        angle = atan2f(direction.y, fabsf(direction.x));

    const auto& angles = reinterpret_cast<const UnkAimAngles_l30c1c0&>(g_tunable_aim);
    const bool out_of_range = IsNear(direction.x, 0.0f) | !(angle <= angles.upper);
    if ((angle >= angles.lower) & !out_of_range) {
        s32 picked = 1;
        if (!(direction.x > 0.0f && self->field_0x3f0 > 0.0f))
            picked = self->field_0x3f0 < 0.0f && direction.x < 0.0f ? 1 : 2;
        *kind = picked;
    }

    switch (*kind) {
    case 2:
        *out = base::math::Vector3((self->field_0x3f0 < 0.0f) - (self->field_0x3f0 > 0.0f), 0.0f, 0.0f);
        break;
    case 1:
        *out = base::math::Vector3((self->field_0x3f0 > 0.0f) - (self->field_0x3f0 < 0.0f), 0.0f, 0.0f);
        break;
    case 0:
        *out = base::math::Vector3(0.0f, 0.0f, 0.0f);
        break;
    }
}
