// CModelUpdaterComponent's unit: advances a timed wobble. Three offsets swing back and forth between
// random limits and move the base position along axes around a direction, scaled by a curve over the
// run (1 without a curve).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkTU53.h"
#include "game/UnkVec3fOps.h"
#include "types.h"

extern "C" int rand();

struct UnkWobble_l172f40 {
    u8 pad_0x0[0x18];
    base::global::CStrId curve;  // 0x18
    base::math::Vector3 direction;  // 0x20
    base::math::Vector3 base;  // 0x2c
    f32 duration;  // 0x38
    f32 time;  // 0x3c
    f32 range[3];  // 0x40
    f32 speed[3];  // 0x4c
    f32 limit[3];  // 0x58
    f32 sign[3];  // 0x64
    f32 offset[3];  // 0x70
    base::math::Vector3 result;  // 0x7c
};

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
static inline f32 CurveStrength(UnkWobble_l172f40* self) {
    if (self->curve.data == &g_string_pool->empty)
        return 1.0f;
    f32 t = self->time / self->duration;
    return fn_7100076020(Clamp01(t), self->curve.Text());
}

// Moves `to` by `v`.
static inline void Add(base::math::Vector3& to, const base::math::Vector3& v) {
    to.x += v.x;
    to.y += v.y;
    to.z += v.z;
}

void fn_7101172f40(UnkWobble_l172f40* self, f32 dt) {
    if (!(self->duration > 0.0f))
        return;
    if (!(self->time < self->duration)) {
        self->duration = 0.0f;
        self->time = 0.0f;
        self->result = base::math::Vector3(0.0f, 0.0f, 0.0f);
        return;
    }
    self->time += dt;
    f32 strength = CurveStrength(self);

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

    base::math::Vector3 side = Cross(self->direction, base::math::Vector3(0.0f, 1.0f, 0.0f));
    base::math::Vector3 normal = Cross(side, self->direction);
    self->result = self->base;
    Add(self->result, side * self->offset[0] * strength);
    Add(self->result, normal * self->offset[1] * strength);
    Add(self->result, self->direction * self->offset[2] * strength);
}
