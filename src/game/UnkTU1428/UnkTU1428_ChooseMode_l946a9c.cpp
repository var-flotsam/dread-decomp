// CMorphBallMovement's unit: the ball's per-step choice of its next mode from its velocity and the
// state of its contact.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/UnkTU1428.h"
#include "types.h"

struct UnkMorphBall_75b0;

struct UnkBody_l946a9c {
    u8 pad_0x0[0x10];
    void* field_0x10;
};

struct UnkStepBall_l946a9c {
    u8 pad_0x0[0x128];
    UnkBody_l946a9c* body;  // 0x128
    u8 pad_0x130[0x154 - 0x130];
    base::math::CVector3D forward;  // 0x154
    u8 pad_0x160[0x2288 - 0x160];
    s32 mode;  // 0x2288
    u8 pad_0x228c[0x246c - 0x228c];
    f32 field_0x246c;
    u8 pad_0x2470[0x2478 - 0x2470];
    f32 field_0x2478;
    u8 pad_0x247c[0x2480 - 0x247c];
    u32 field_0x2480;
    s32 field_0x2484;
    u8 pad_0x2488[0x2520 - 0x2488];
    f32 field_0x2520;
    u8 pad_0x2524[0x252c - 0x2524];
    bool field_0x252c;
    u8 pad_0x252d[0x2540 - 0x252d];
    bool field_0x2540;
    bool field_0x2541;
    u8 pad_0x2542[0x2544 - 0x2542];
    f32 field_0x2544;
    f32 field_0x2548;
};
static_assert(__builtin_offsetof(UnkStepBall_l946a9c, mode) == 0x2288, "layout");
static_assert(__builtin_offsetof(UnkStepBall_l946a9c, field_0x2520) == 0x2520, "layout");
static_assert(__builtin_offsetof(UnkStepBall_l946a9c, field_0x2548) == 0x2548, "layout");

void fn_71009472cc(UnkStepBall_l946a9c* self);
void fn_71009475b0(UnkMorphBall_75b0* self);
void fn_7100947780(UnkStepBall_l946a9c* self);

static inline bool IsAirMode(s32 mode) {
    switch (mode) {
    case 2:
    case 4:
    case 5:
        return true;
    default:
        return false;
    }
}

static inline bool IsRising(const UnkStepBall_l946a9c* self) {
    return IsAirMode(self->mode) && self->field_0x2544 > 0.0f;
}

static inline bool IsNear(const base::math::CVector3D& a, const base::math::CVector3D& b, f32 tolerance) {
    return a.x + tolerance >= b.x && a.x - tolerance <= b.x && a.y + tolerance >= b.y && a.y - tolerance <= b.y &&
           a.z - tolerance <= b.z && a.z + tolerance >= b.z;
}

static inline void SetMode(UnkStepBall_l946a9c* self, s32 mode) {
    if (self->mode != mode)
        fn_710093efdc(reinterpret_cast<UnkBallMode_l93efdc*>(self), mode, 0, 1);
}

void fn_7100946a9c(UnkStepBall_l946a9c* self) {
    if (self->field_0x2541) {
        if ((IsRising(self) && !self->field_0x2540 && self->field_0x246c < -1.1920929e-7f) ||
            (!(IsRising(self) && !self->field_0x2540) && self->field_0x2478 < -1.1920929e-7f &&
             self->field_0x2484 == 0xe)) {
            self->field_0x2540 = true;
            fn_71009472cc(self);
            if (!IsRising(self))
                fn_71009475b0(reinterpret_cast<UnkMorphBall_75b0*>(self));
            return;
        }
    }

    u32 state = self->field_0x2480;
    if ((state & ~1u) != 0xe)
        return;
    if (!(self->field_0x2520 <= 0.0f)) {
        if (!self->field_0x252c)
            return;
        if (self->body && self->body->field_0x10 && IsNear(self->forward, self->forward, 0.1f))
            return;
    }

    self->field_0x2544 = self->field_0x2548;
    if (self->field_0x2478 >= 0.7f) {
        SetMode(self, 2);
    } else {
        if (self->field_0x2478 >= -0.01f) {
            if (self->mode == 4)
                return;
            fn_71009475b0(reinterpret_cast<UnkMorphBall_75b0*>(self));
            fn_7100947780(self);
            SetMode(self, 4);
            return;
        }
        s32 mode = self->mode;
        if (!(self->field_0x2478 <= -0.01f) && mode == 4)
            return;
        self->field_0x2540 = true;
        if (state != 0xe)
            return;
        fn_71009475b0(reinterpret_cast<UnkMorphBall_75b0*>(self));
        fn_71009472cc(self);
    }
}
