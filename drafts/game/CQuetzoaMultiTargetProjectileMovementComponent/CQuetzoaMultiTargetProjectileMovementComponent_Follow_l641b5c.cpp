// CQuetzoaMultiTargetProjectileMovementComponent unit (tools/tu_map.py unit 964): one step of a projectile along its
// path of points on the plane z = 0: steers the velocity back onto the segment at its own speed, then moves.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "game/UnkTU83.h"
#include "game/UnkVec3fOps.h"
#include "types.h"

using base::math::Vector3;

struct UnkQuetzoaPathParams_l641b5c {
    u8 pad_0x0[0x148];
    f32 gain;   // 0x148
    f32 range;  // 0x14c
};

struct UnkQuetzoaPathMovement_l641b5c {
    u8 pad_0x0[0x5d0];
    UnkQuetzoaPathParams_l641b5c* params;  // 0x5d0
    u8 pad_0x5d8[0x18];
    u8 points[0x8];   // 0x5f0, the path's points
    u32 point_count;  // 0x5f8
};

static inline Vector3 OnPlane_l641b5c(const Vector3& v) {
    return Vector3(v.x, v.y, 0.0f);
}

static inline Vector3 Scale_l641b5c(f32 s, const Vector3& v) {
    return Vector3(s * v.x, s * v.y, s * v.z);
}

static inline bool Between_l641b5c(f32 value, f32 high, f32 low) {
    return high >= value && low <= value;
}

// Whether two coordinates are the same to 0.001.
inline bool Near_l641b5c(const f32& a, const f32& b) {
    return Between_l641b5c(b, a + 0.001f, a - 0.001f);
}

// Each turns from `from` towards `to` by `weight` (all the way from 1 up).
static inline Vector3 Blend_l641b5c(const Vector3& from, const Vector3& to, f32 weight) {
    if (weight >= 1.0f)
        return to;
    return from * (1.0f - weight) + to * weight;
}

static inline Vector3 BlendScaled_l641b5c(const Vector3& from, const Vector3& to, f32 weight) {
    if (weight >= 1.0f)
        return to;
    return Scale_l641b5c(1.0f - weight, from) + Scale_l641b5c(weight, to);
}

void fn_7100641b5c(UnkQuetzoaPathMovement_l641b5c* self, f32 dt, Vector3* pos, Vector3* vel, u32* index) {
    void* points = self->points;
    if (*index < self->point_count) {
        Vector3 next = OnPlane_l641b5c(*pos + *vel * dt);
        f32 speed = Length(*vel);
        Vector3 heading = *vel;
        const Vector3 first = *reinterpret_cast<const Vector3*>(fn_71000cc374(points, *index - 1));
        const Vector3 second = *reinterpret_cast<const Vector3*>(fn_71000cc374(points, *index));
        if (Near_l641b5c(first.x, second.x) && Near_l641b5c(first.y, second.y)) {
            ++*index;
            return;
        }

        Vector3 from = OnPlane_l641b5c(first);
        Vector3 to = OnPlane_l641b5c(second);
        Vector3 segment = to - from;
        f32 length_sq = LengthSq(segment);
        f32 length = sqrtf(length_sq);
        f32 t = Dot(next - from, segment) / length_sq;
        if (t >= 1.0f)
            ++*index;

        Vector3 dir;
        if (t >= 0.0f && *index < self->point_count) {
            Vector3 to_path = from + segment * t - next;
            const Vector3 steer = Normalized(to_path);
            const f32 distance = Length(to_path);
            const Vector3 moved = steer * dt * (distance / self->params->range);
            Vector3 corrected = next + Scale_l641b5c(self->params->gain, moved);
            Vector3 away = Normalized(corrected - *pos);
            Vector3 ahead = OnPlane_l641b5c(*reinterpret_cast<const Vector3*>(fn_71000cc374(points, *index))) -
                            OnPlane_l641b5c(corrected);
            dir = Blend_l641b5c(away, Normalized(ahead), self->params->gain * dt);
        } else {
            Vector3 along = segment * (1.0f / (length + 0.0001f));
            dir = BlendScaled_l641b5c(heading * (1.0f / (speed + 0.0001f)), along, dt * 10.0f);
        }
        f32 new_speed = Length(*vel);
        *vel = Normalized(dir) * new_speed;
    }
    *pos = *pos + *vel * dt;
}
