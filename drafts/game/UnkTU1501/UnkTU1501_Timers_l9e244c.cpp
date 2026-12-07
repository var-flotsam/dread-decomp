// Unit 1501 (CSamusMovement): counts the movement's timers down (or up) by the frame time, tracks the
// grapple and falling times, re-applies the owner's angle when a pending reset is due, then runs the
// per-frame updates that follow. Names and layouts are placeholders.
// NOTE: the parameter is this file's own struct; the caller (UnkTU1501_Update_l9e13b4.cpp) declares it
// as UnkSamusMovement_l9e13b4*. Taking that and reinterpret_cast-ing loses the shared +0x2324 base (x21)
// and drops to ~6%; the declaration needs the movement's real type.
#include "game/UnkAnimationComponent.h"
#include "game/UnkXformNode.h"
#include "reflected/CCharClassHangTrack.h"
#include "base/reflection/UnkClassGetters.h"
#include "types.h"

struct UnkMove_71009e801c;
void fn_71009e801c(UnkMove_71009e801c* self, f32 dt);
void fn_71010d1850(char* p0, f32 f0);

struct UnkOwner_l9e244c;
struct UnkOwnerVtable_l9e244c {
    void* slots[0xd8 / 8];
    void (*vf_0xd8)(UnkOwner_l9e244c* self, const base::math::Vector3* angle, bool flag);
};

struct UnkOwner_l9e244c {
    UnkOwnerVtable_l9e244c* vtable;
    u8 pad_0x8[0x30];
    Transform xform;  // 0x38
    u8 pad_0x94[0x220 - 0x94];
    UnkAnimationComponent* animation;
};
static_assert(__builtin_offsetof(UnkOwner_l9e244c, animation) == 0x220, "UnkOwner_l9e244c layout");

// The air state of the movement, at +0x2324.
struct UnkAirState_l9e244c {
    bool field_0x0;
    bool reset_angle;  // 0x1
    u8 pad_0x2[2];
    f32 fall_time;     // 0x4
    f32 descend_time;  // 0x8
    f32 field_0xc;
    f32 field_0x10;
    f32 field_0x14;
    u8 pad_0x18[4];
    f32 ground_time;  // 0x1c
    u8 pad_0x20[0x2e84 - 0x20];
    f32 field_0x2e84;
    f32 field_0x2e88;
};
static_assert(__builtin_offsetof(UnkAirState_l9e244c, ground_time) == 0x1c, "UnkAirState_l9e244c layout");
static_assert(__builtin_offsetof(UnkAirState_l9e244c, field_0x2e88) == 0x2e88, "UnkAirState_l9e244c layout");

struct UnkMovement_l9e244c {
    u8 pad_0x0[0x30];
    UnkOwner_l9e244c* owner;  // 0x30
    u8 pad_0x38[0x7c - 0x38];
    f32 field_0x7c;
    u8 pad_0x80[0xf9 - 0x80];
    bool falling;  // 0xf9
    u8 pad_0xfa[2];
    f32 field_0xfc;
    u8 pad_0x100[0x1dc - 0x100];
    f32 vertical_speed;  // 0x1dc
    u8 pad_0x1e0[0x2304 - 0x1e0];
    f32 field_0x2304;
    u8 pad_0x2308[4];
    f32 grapple_time;  // 0x230c
    u8 pad_0x2310[4];
    f32 field_0x2314;
    f32 field_0x2318;
    u8 pad_0x231c[8];
    UnkAirState_l9e244c air;  // 0x2324
};
static_assert(__builtin_offsetof(UnkMovement_l9e244c, air) == 0x2324, "UnkMovement_l9e244c layout");

// Counts a timer down to zero.
static inline void CountDown(f32& t, f32 dt) {
    if (t > 0.0f) {
        t -= dt;
        if (t <= 0.0f)
            t = 0.0f;
    }
}

// Counts a timer down; one that went below zero stops at zero.
static inline void CountDownClamped(f32& t, f32 dt) {
    if (t > 0.0f) {
        t -= dt;
        if (t < 0.0f)
            t = 0.0f;
    }
}

static inline bool InTrack(UnkOwner_l9e244c* owner, const base::reflection::CClass* (*get_class)()) {
    UnkAnimationComponent* anim = owner->animation;
    return anim && fn_710117b348(anim, get_class());
}

void fn_71009e244c(UnkMovement_l9e244c* self, f32 dt) {
    UnkAirState_l9e244c& air = self->air;

    CountDown(air.field_0x2e84, dt);
    CountDown(air.field_0x2e88, dt);

    if (!(self->field_0x7c <= 0.0f))
        air.ground_time = 0.0f;
    else
        air.ground_time += dt;

    CountDownClamped(self->field_0xfc, dt);
    CountDownClamped(self->field_0x2314, dt);
    CountDownClamped(self->field_0x2318, dt);

    if (InTrack(self->owner, fn_7100d001f8))
        self->grapple_time += dt;
    else
        self->grapple_time = 0.0f;

    bool fell_long = false;
    if (self->falling) {
        f32 speed = self->vertical_speed;
        bool moving = (speed - 0.001f > 0.0f) | (speed + 0.001f < 0.0f);
        air.fall_time = speed < 0.0f && moving ? air.fall_time + dt : 0.0f;
        if (speed < 0.0f) {
            air.descend_time += dt;
            fell_long = air.descend_time > 0.06f;
        } else {
            air.descend_time = 0.0f;
        }
    } else {
        air.fall_time = air.descend_time = 0.0f;
        air.field_0x0 = air.reset_angle = false;
    }
    if (air.field_0x0 && fell_long)
        air.field_0x0 = false;

    if (air.reset_angle && (fell_long || InTrack(self->owner, CCharClassHangTrack::refl_GetClass))) {
        air.reset_angle = false;
        UnkOwner_l9e244c* owner = self->owner;
        base::math::Vector3 angle = owner->xform.GetAngle();
        owner->vtable->vf_0xd8(owner, &angle, true);
    }

    if (self->field_0x2304 > 0.0f) {
        f32 t = self->field_0x2304 - dt;
        self->field_0x2304 = t > 0.0f ? t : 0.0f;
    }
    if (air.field_0x10 > 0.0f) {
        air.field_0x10 -= dt;
        if (air.field_0x10 <= 0.0f)
            air.field_0xc = 0.0f;
    }
    CountDown(air.field_0x14, dt);

    fn_71009e801c(reinterpret_cast<UnkMove_71009e801c*>(self), dt);
    fn_71010d1850(reinterpret_cast<char*>(self), dt);
}
