// CCameraFX_OscillationShake unit (tools/tu_map.py unit 1170): the per-frame update. While the shake runs, three
// offsets swing back and forth between random limits and move the camera's position along its side, up and view
// directions, scaled by the curve over the run (1 without a curve); then the base update runs.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "game/CCameraFX_Shake.h"
#include "game/UnkTU53.h"
#include "game/UnkVec3fOps.h"
#include "types.h"

extern "C" int rand();

using base::math::Vector3;

struct UnkOscillationShake_l767ba0 {
    u8 pad_0x0[0x34];
    f32 duration;  // 0x34
    u8 pad_0x38[0x18];
    f32 time;      // 0x50
    bool stopped;  // 0x54
    u8 pad_0x55[0x3];
    base::global::CStrId curve;  // 0x58
    u8 pad_0x60[0x18];
    f32 period;     // 0x78
    f32 range[3];   // 0x7c
    f32 speed[3];   // 0x88
    f32 limit[3];   // 0x94
    f32 sign[3];    // 0xa0
    f32 offset[3];  // 0xac
};
static_assert(__builtin_offsetof(UnkOscillationShake_l767ba0, offset) == 0xac, "UnkOscillationShake_l767ba0 layout");

static inline f32 RandUnit() {
    return (f32)((rand() & 0x7fff) * (1.0 / 32767.0));
}

static inline f32 RandRange(f32 lo, f32 hi) {
    f32 r = RandUnit();
    return lo + (hi - lo) * r;
}

static inline f32 Clamp01(f32 t) {
    return !(t <= 0.0f) ? (!(t >= 1.0f) ? t : 1.0f) : 0.0f;
}

// The curve's value at the share of the run that has passed, 1 without a curve.
static inline f32 CurveStrength(UnkOscillationShake_l767ba0* self) {
    if (self->curve.data == &g_string_pool->empty)
        return 1.0f;
    f32 t = self->time / self->period;
    return fn_7100076020(Clamp01(t), self->curve.Text());
}

// Moves `to` by `v`.
static inline void Add(Vector3& to, const Vector3& v) {
    to.x += v.x;
    to.y += v.y;
    to.z += v.z;
}

void fn_7100767ba0(UnkOscillationShake_l767ba0* self, f32 dt, void* camera, Vector3* pos, Vector3* direction,
                   void* arg4, void* arg5) {
    if (!self->stopped && (self->duration <= 0.0f || self->time <= self->duration)) {
        f32 strength = fn_71010f3f20(reinterpret_cast<UnkCameraShake_ovb0108*>(self),
                                     reinterpret_cast<const UnkShakePos_ovb0108*>(pos), CurveStrength(self));

        for (int i = 0; i < 3; i++) {
            self->offset[i] = self->offset[i] + self->speed[i] * dt * self->sign[i];
            f32 sign = self->sign[i];
            if ((sign < 0.0f && self->offset[i] <= -self->limit[i]) ||
                (sign > 0.0f && self->offset[i] >= self->limit[i])) {
                self->sign[i] = -sign;
                f32 half = self->range[i] * 0.5f;
                self->limit[i] = RandRange(self->range[i] - half, self->range[i] + half);
            }
        }

        Vector3 side = Cross(*direction, Vector3(0.0f, 1.0f, 0.0f));
        Vector3 up = Cross(side, *direction);
        Add(*pos, side * self->offset[0] * strength);
        Add(*pos, up * self->offset[1] * strength);
        Add(*pos, *direction * self->offset[2] * strength);
    }
    fn_71010f3eb0(reinterpret_cast<UnkMotionShake_l0f1e24*>(self), dt, camera,
                  reinterpret_cast<base::math::CVector3D*>(pos), reinterpret_cast<base::math::CVector3D*>(direction),
                  arg4, arg5);
}
