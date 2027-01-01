// CMorphBallMovement's unit (hint only): picks the ball's horizontal drive strength from the move input and
// the facing, tells fn_710093fab8 when braking changes and adds the drive to the force at +0x208.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU1428.h"
#include "game/UnkVec3fOps.h"
#include "types.h"

struct UnkMorphBall_l93f98c;

struct UnkDriveBall_l9453a0 {
    u8 pad_0x0[0x1a4];
    f32 facing;  // 0x1a4
    f32 field_0x1a8;
    u8 pad_0x1ac[0x208 - 0x1ac];
    base::math::Vector3 force;  // 0x208
    u8 pad_0x214[0x2288 - 0x214];
    s32 mode;  // 0x2288
    u8 pad_0x228c[0x2310 - 0x228c];
    f32 input;  // 0x2310
    u8 pad_0x2314[0x2480 - 0x2314];
    u32 field_0x2480;
    u8 pad_0x2484[0x254c - 0x2484];
    bool braking;  // 0x254c
};
static_assert(__builtin_offsetof(UnkDriveBall_l9453a0, braking) == 0x254c, "layout");

inline void Stop(UnkDriveBall_l9453a0* self) {
    if (self->mode != 2)
        fn_710093efdc(reinterpret_cast<UnkBallMode_l93efdc*>(self), 2, 0, 1);
}

void fn_71009453a0(UnkDriveBall_l9453a0* self) {
    const u32 kind = self->field_0x2480 | 1;
    bool braking = false;
    f32 strength = 0.0f;
    if (self->field_0x1a8 > 0.7f) {
        if (kind == 0xf)
            strength = 15000.0f;
        else
            Stop(self);
    } else if ((self->input > 0.0f && self->facing > 0.0f) || (self->input < 0.0f && self->facing < 0.0f)) {
        if (kind == 0xf)
            strength = 25000.0f;
        else
            Stop(self);
    } else if ((self->input > 0.0f && self->facing < 0.0f) || (self->input < 0.0f && self->facing > 0.0f)) {
        braking = true;
        strength = 15000.0f;
    } else {
        strength = kind == 0xf ? 15000.0f : 5000.0f;
    }

    if (self->braking != braking)
        fn_710093fab8(reinterpret_cast<UnkMorphBall_l93f98c*>(self), 0.0f, false);
    self->braking = braking;

    const base::math::Vector3 dir(0.0f, -1.0f, 0.0f);
    const base::math::Vector3 drive(strength * dir.x, strength * dir.y, strength * dir.z);
    self->force = drive + self->force;
}
