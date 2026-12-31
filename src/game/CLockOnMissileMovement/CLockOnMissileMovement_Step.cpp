// CLockOnMissileMovement unit (hint CCharClassLockOnMissileMovement): one movement step when a
// target is set (+0x30), with the time step clamped by bounds given as (1/30, 1/60), so a step above
// 1/30 s becomes 1/60 s and anything else 1/30 s, passed on with the state at +0x4b8, +0x65c and
// +0x660 (fn_7100ab7774).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "types.h"

struct UnkLockOnMissileMovement_ab7734 {
    u8 pad_0x0[0x30];
    void* target;  // 0x30
    u8 pad_0x38[0x480];
    base::math::Vector3 field_0x4b8;
    u8 pad_0x4c4[0x198];
    u32 field_0x65c;
    f32 field_0x660;
};

struct UnkLockOnMissileMover;
void fn_7100ab7774(UnkLockOnMissileMover* self, base::math::Vector3* pos, f32 dt, base::math::Vector3* vel, u32* index,
                   f32* phase);

static inline f32 ClampStep(f32 value, f32 low, f32 high) {
    if (value <= low)
        return low;
    return value >= high ? high : value;
}

void fn_7100ab7734(UnkLockOnMissileMovement_ab7734* self, void* arg, f32 dt) {
    if (self->target)
        fn_7100ab7774(reinterpret_cast<UnkLockOnMissileMover*>(self), static_cast<base::math::Vector3*>(arg),
                      ClampStep(dt, 1.0f / 30.0f, 1.0f / 60.0f), &self->field_0x4b8, &self->field_0x65c,
                      &self->field_0x660);
}
