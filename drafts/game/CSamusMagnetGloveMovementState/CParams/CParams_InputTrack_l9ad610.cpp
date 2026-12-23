// In the CSamusMagnetGloveMovementState::CParams unit: follows the owner's input direction and drops a pending turn
// once the input points low enough. Names and layouts are placeholders.
#include <math.h>

#include "base/math/CVectorOps.h"
#include "game/CSamusMagnetGloveMovementState/CParams.h"
#include "game/UnkTU437.h"
#include "types.h"

struct UnkMagnetInput_l9ad610 {
    u8 pad_0x0[0x9ec];
    base::math::CVector3D dir;  // 0x9ec: x, y, and the strength in z
};

struct UnkMagnetOwner_l9ad610 {
    u8 pad_0x0[0x1d8];
    UnkMagnetInput_l9ad610* input;  // 0x1d8
};

struct UnkMagnetState_l9ad610 {
    u8 pad_0x0[0x30];
    UnkMagnetOwner_l9ad610* owner;  // 0x30
    u8 pad_0x38[0x15c];
    f32 field_0x194;
};
static_assert(__builtin_offsetof(UnkMagnetState_l9ad610, field_0x194) == 0x194, "layout");

struct UnkMagnetTrack_l9ad610 {
    bool active;
    base::math::CVector2D dir;   // 0x4
    base::math::CVector2D last;  // 0xc
    f32 strength;                // 0x14
};

struct UnkMagnetTunables_l9ad610 {
    u8 pad_0x0[0x48];
    f32 max_angle;     // 0x48
    f32 min_strength;  // 0x4c
};

struct UnkAimLimits_l9ad610 {
    u8 pad_0x0[0xa4];
    f32 low_angle;  // 0xa4
};

inline base::math::CVector2D UnkUnit_l9ad610(const base::math::CVector2D& v) {
    f32 length = base::math::Length(v);
    if (length != 0.0f) {
        f32 inverse = 1.0f / length;
        return base::math::CVector2D{inverse * v.x, inverse * v.y};
    }
    return v;
}

void fn_71009ad610(UnkMagnetState_l9ad610* self, UnkMagnetTrack_l9ad610* track) {
    const UnkMagnetTunables_l9ad610& tunables = reinterpret_cast<const UnkMagnetTunables_l9ad610&>(g_tunable_samus_magnet_glove_movement_state);
    const base::math::CVector3D input = self->owner->input->dir;
    const base::math::CVector2D current{input.x, input.y};
    track->strength = input.z;
    if (tunables.min_strength > track->strength)
        track->active = false;
    if (track->active) {
        const base::math::CVector2D a = UnkUnit_l9ad610(current);
        const base::math::CVector2D b = UnkUnit_l9ad610(track->dir);
        f32 cosine = fmaxf(fminf(base::math::Dot(a, b), 1.0f), -1.0f);
        if (tunables.max_angle < acosf(cosine)) {
            track->last = current;
            track->active = false;
        }
    } else {
        track->last = current;
    }
    if (self->field_0x194 > 0.0f) {
        const UnkAimLimits_l9ad610& limits = reinterpret_cast<const UnkAimLimits_l9ad610&>(g_tunable_aim);
        if (atan2f(current.y, fabsf(current.x)) < limits.low_angle)
            self->field_0x194 = 0.0f;
    }
}
