// build-flags: debug-info
// Unit 2508: fills a movement prediction from its state: the step over `time` (velocity and acceleration),
// two rates per second, the predicted offset with its length and direction, and the offset extended by a
// margin along that direction.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <float.h>
#include <math.h>

#include "base/math/CVectorOps.h"
#include "types.h"

using base::math::CVector3D;

struct UnkMoveState_ld4cd3c {
    f32 time;  // 0x0
    u8 pad_0x4[0x24];
    CVector3D velocity;      // 0x28
    CVector3D acceleration;  // 0x34
    CVector3D field_0x40;
    CVector3D field_0x4c;
    u8 pad_0x58[4];
    f32 margin;  // 0x5c
};
static_assert(__builtin_offsetof(UnkMoveState_ld4cd3c, margin) == 0x5c, "UnkMoveState_ld4cd3c layout");

struct UnkMovePrediction_ld4cd3c {
    CVector3D step;             // 0x0
    CVector3D field_0xc;        // field_0x40 per second
    CVector3D rate;             // 0x18: field_0x4c per second
    f32 speed;                  // 0x24: the length of `rate`
    CVector3D offset;           // 0x28
    f32 distance;               // 0x34: the length of `offset`
    CVector3D direction;        // 0x38
    CVector3D extension;        // 0x44
    CVector3D extended;         // 0x50
    f32 extended_distance;      // 0x5c
    f32 margin_ratio;           // 0x60
};
static_assert(__builtin_offsetof(UnkMovePrediction_ld4cd3c, margin_ratio) == 0x60, "UnkMovePrediction_ld4cd3c layout");

// v scaled by s.
static inline CVector3D Scaled_ld4cd3c(const CVector3D& v, f32 s) {
    const CVector3D scaled{v.x * s, v.y * s, v.z * s};
    return scaled;
}

// The same, scaling its own copy.
static inline CVector3D ScaledCopy_ld4cd3c(CVector3D v, f32 s) {
    v.x *= s;
    v.y *= s;
    v.z *= s;
    return v;
}

// v over the time it took.
inline CVector3D PerSecond_ld4cd3c(const CVector3D& v, const f32& time) {
    const f32 inverse = 1.0f / time;
    const CVector3D rate{inverse * v.x, inverse * v.y, inverse * v.z};
    return rate;
}

void fn_7100d4cd3c(UnkMovePrediction_ld4cd3c* out, const void*, const UnkMoveState_ld4cd3c* state) {
    out->step = Scaled_ld4cd3c(state->velocity, state->time) +
                ScaledCopy_ld4cd3c(state->acceleration * 0.5f, state->time * state->time);
    out->field_0xc = PerSecond_ld4cd3c(state->field_0x40, state->time);
    out->rate = PerSecond_ld4cd3c(state->field_0x4c, state->time);
    out->speed = Length(out->rate);
    out->offset = out->step + state->field_0x4c;
    out->distance = Length(out->offset);
    if (out->distance > FLT_EPSILON)
        out->direction = out->offset * (1.0f / out->distance);
    else
        out->direction = CVector3D{0.0f, 0.0f, 0.0f};
    out->extension = out->direction * state->margin;
    out->extended = out->extension + out->offset;
    out->extended_distance = out->distance + state->margin;
    out->margin_ratio = state->margin / out->extended_distance;
}
