// CAbilityGhostAura's unit (unit 430): picks which side (0 none, 1 or 2) the aura leans to from the angle of
// the owner's source vector, and writes the matching sign of the ability's direction as a vector.
// Names and layouts are placeholders.
#include <math.h>
#include "game/UnkTU437.h"
#include "types.h"

struct UnkAimAngles_l30c1c0 {
    u8 pad_0x0[0xa8];
    f32 upper;  // 0xa8
    u8 pad_0xac[0xb8 - 0xac];
    f32 lower;  // 0xb8
};

struct UnkGhostAuraSource_l30c1c0 {
    u8 pad_0x0[0x9ec];
    f32 x;  // 0x9ec
    f32 y;
    f32 z;
};

struct UnkGhostAuraActor_l30c1c0 {
    u8 pad_0x0[0x1d8];
    UnkGhostAuraSource_l30c1c0* source;  // 0x1d8
};

struct UnkGhostAuraLink_l30c1c0 {
    u8 pad_0x0[0x30];
    UnkGhostAuraActor_l30c1c0* actor;  // 0x30
};

struct UnkGhostAura_l30c1c0 {
    u8 pad_0x0[0xc0];
    UnkGhostAuraLink_l30c1c0* link;  // 0xc0
    u8 pad_0xc8[0x328];
    f32 dir_x;  // 0x3f0
};
static_assert(__builtin_offsetof(UnkGhostAura_l30c1c0, dir_x) == 0x3f0, "layout");

void fn_710030c1c0(UnkGhostAura_l30c1c0* self, s32* side, f32* out) {
    *side = 0;
    if (!self->link || !self->link->actor || !self->link->actor->source)
        return;
    UnkGhostAuraSource_l30c1c0* source = self->link->actor->source;

    f32 x = source->x;
    f32 angle = 0.0f;
    if (!(source->z + 0.001f >= 0.0f) || !(source->z - 0.001f <= 0.0f))
        angle = atan2f(source->y, fabsf(x));

    const UnkAimAngles_l30c1c0* angles = reinterpret_cast<const UnkAimAngles_l30c1c0*>(&g_unk_71726b1438);
    bool x_near = !(x - 0.001f > 0.0f) & !(x + 0.001f < 0.0f);
    if (!(angle >= angles->lower && !x_near && angle > angles->upper)) {
        s32 kind = 1;
        if (!(x > 0.0f && self->dir_x > 0.0f) && !(self->dir_x < 0.0f && x < 0.0f))
            kind = 2;
        *side = kind;
    }

    switch (*side) {
    case 0:
        out[0] = 0.0f;
        out[1] = 0.0f;
        out[2] = 0.0f;
        break;
    case 1:
        out[0] = (self->dir_x > 0.0f) - (self->dir_x < 0.0f);
        out[1] = 0.0f;
        out[2] = 0.0f;
        break;
    case 2:
        out[0] = (self->dir_x < 0.0f) - (self->dir_x > 0.0f);
        out[1] = 0.0f;
        out[2] = 0.0f;
        break;
    }
}
