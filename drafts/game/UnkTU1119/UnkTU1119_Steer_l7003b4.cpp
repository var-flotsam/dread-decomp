// Unit 1119: picks the point to steer at (the alternate point when close enough), sets the horizontal
// direction toward it and a vertical part from the height difference, then normalizes the direction.
// Names and layouts are placeholders.
#include <math.h>

#include "base/math/CVector.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkTU1119_l6ff9c4;
void fn_71007003b4(UnkTU1119_l6ff9c4* self, CVector2D* pos);

template <class T>
struct UnkOpt_l7003b4 {
    T value;
    bool has;
};

// The override's value when it is set, otherwise the default.
template <class T>
inline const T& Pick(const UnkOpt_l7003b4<T>& opt, const T& fallback) {
    return opt.has ? opt.value : fallback;
}

// Default steering values, used where the override is not set.
struct UnkSteerDefaults_l7003b4 {
    u8 pad_0x0[0x58];
    u32 mode;      // 0x58
    f32 range;     // 0x5c
    f32 strength;  // 0x60
};

// The steering overrides (each with whether it is set) and the alternate point's radius.
struct UnkSteerParams_l7003b4 {
    UnkOpt_l7003b4<u32> mode;      // 0x0
    UnkOpt_l7003b4<f32> range;     // 0x8
    UnkOpt_l7003b4<f32> strength;  // 0x10
    u8 pad_0x18[0x100 - 0x18];
    f32 alt_radius;  // 0x100
    bool use_alt;    // 0x104
};
static_assert(__builtin_offsetof(UnkSteerParams_l7003b4, alt_radius) == 0x100, "layout");

struct UnkSteerer_l7003b4 {
    u8 pad_0x0[0x44];
    CVector3D dir;  // 0x44
    u8 pad_0x50[0x68 - 0x50];
    UnkSteerDefaults_l7003b4* defaults;  // 0x68
    u8 pad_0x70[0xc4 - 0x70];
    f32 height;  // 0xc4
    u8 pad_0xc8[0xd4 - 0xc8];
    CVector2D point;      // 0xd4
    CVector2D alt_point;  // 0xdc
    u8 pad_0xe4[0x12d0c - 0xe4];
    UnkSteerParams_l7003b4 params;  // 0x12d0c
    u8 pad_0x12e14[0x12e30 - 0x12e14];
    CVector2D target;  // 0x12e30
};
static_assert(__builtin_offsetof(UnkSteerer_l7003b4, params) == 0x12d0c, "layout");
static_assert(__builtin_offsetof(UnkSteerer_l7003b4, target) == 0x12e30, "layout");

void fn_71007003b4(UnkTU1119_l6ff9c4* self_, CVector2D* pos) {
    UnkSteerer_l7003b4* self = reinterpret_cast<UnkSteerer_l7003b4*>(self_);
    UnkSteerParams_l7003b4* params = &self->params;
    CVector2D* target = &self->target;

    if (params->use_alt) {
        f32 radius = params->alt_radius;
        if (radius > 0.0f) {
            f32 dx = self->point.x - pos->x;
            f32 dy = self->point.y - pos->y;
            f32 dist = sqrtf(dx * dx + dy * dy);
            if (radius > fabsf(dist)) {
                *target = self->alt_point;
            } else {
                target->x = self->point.x;
                target->y = self->point.y;
            }
        }
    }

    self->dir.x = 0.0f;
    self->dir.y = 0.0f;
    self->dir.z = 0.0f;
    UnkSteerDefaults_l7003b4* defaults = self->defaults;
    self->dir.x = target->x > pos->x ? 1.0f : -1.0f;
    if (defaults == nullptr)
        return;

    u32 mode = Pick(params->mode, defaults->mode);
    if (mode == 0)
        return;

    f32 dy = self->height - pos->y;
    f32 v = mode == 4 ? -fabsf(dy) : mode == 3 ? fabsf(dy) : mode == 2 ? -dy : dy;

    f32 range = Pick(params->range, defaults->range);
    f32 strength = Pick(params->strength, defaults->strength);
    f32 clamped = v >= range ? range : v;
    if (!(v > -range))
        clamped = -range;
    self->dir.y = strength * (clamped / range);

    f32 x = self->dir.x;
    f32 y = self->dir.y;
    f32 z = self->dir.z;
    f32 len = sqrtf(x * x + y * y + z * z);
    f32 inv = 1.0f / (len + 0.0001f);
    self->dir.x *= inv;
    self->dir.y *= inv;
    self->dir.z *= inv;
}
