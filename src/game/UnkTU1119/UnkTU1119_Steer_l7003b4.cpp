// Unit 1119: picks the point to steer at (the alternate point when the current one is close enough), sets the
// horizontal direction toward it and a vertical part from the height difference, then normalizes the direction.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "game/UnkTU1119.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

// The override's value when it is set, otherwise the default.
template <class T>
static inline const T& Pick(const UnkOpt_l6ff9c4<T>& opt, const T& fallback) {
    return opt.has ? opt.value : fallback;
}

// The height difference `dy` as the mode takes it: as it is, reversed, always up or always down.
static inline f32 Vertical(u32 mode, f32 dy) {
    switch (mode) {
    case 2:
        return -dy;
    case 3:
        return fabsf(dy);
    case 4:
        return -fabsf(dy);
    default:
        return dy;
    }
}

void fn_71007003b4(UnkTU1119_l6ff9c4* self, CVector2D* pos) {
    const UnkOverrides_l6ff9c4& overrides = self->overrides;

    if (overrides.near_distance.has) {
        f32 near_distance = overrides.near_distance.value;
        if (near_distance > 0.0f) {
            f32 dx = self->field_0xd4.x - pos->x;
            f32 dy = self->field_0xd4.y - pos->y;
            if (near_distance > fabsf(sqrtf(dx * dx + dy * dy)))
                self->steer_point = UnkSteerPoint_l7003b4(self->field_0xdc);
            else
                self->steer_point = self->field_0xd4;
        }
    }

    CVector3D& dir = self->field_0x44;
    dir.x = 0.0f;
    dir.y = 0.0f;
    dir.z = 0.0f;
    const UnkSteerDefaults_l7003b4* defaults = self->steer_defaults;
    dir.x = self->steer_point.x > pos->x ? 1.0f : -1.0f;
    if (!defaults)
        return;
    u32 mode = Pick(overrides.steer_mode, defaults->mode);
    if (mode == 0)
        return;

    f32 v = Vertical(mode, self->height - pos->y);
    f32 range = Pick(overrides.steer_range, defaults->range);
    f32 strength = Pick(overrides.steer_strength, defaults->strength);
    f32 clamped = v <= -range ? -range : (v >= range ? range : v);
    dir.y = strength * (clamped / range);

    f32 length = sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
    f32 inverse = 1.0f / (length + 0.0001f);
    dir.x *= inverse;
    dir.y *= inverse;
    dir.z *= inverse;
}
