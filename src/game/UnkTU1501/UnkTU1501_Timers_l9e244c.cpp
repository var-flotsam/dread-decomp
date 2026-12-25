// Unit 1501 (tools/tu_map.py names it after CSamusMovement): counts the movement's timers by the frame time, tracks
// how long she has been on the grapple and falling, sets the owner's angle again when that is due, then runs the
// updates that follow.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/reflection/UnkClassGetters.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkMove_71009e801c;
void fn_71009e801c(UnkMove_71009e801c* self, f32 dt);
void fn_71010d1850(char* p0, f32 f0);

struct UnkOwner_l9e244c {
    void** vtable;
    u8 pad_0x8[0x30];
    Transform xform;  // 0x38
    u8 pad_0x94[0x220 - 0x94];
    UnkAnimationComponent* animation;  // 0x220

    void vf_0xd8(const base::math::Vector3& angle, bool flag) {
        reinterpret_cast<void (*)(UnkOwner_l9e244c*, const base::math::Vector3*, bool)>(vtable[0xd8 / 8])(
            this, &angle, flag);
    }
};
static_assert(__builtin_offsetof(UnkOwner_l9e244c, animation) == 0x220, "owner layout");

// What is still to be done once she has fallen for a while; both are cleared together on the ground.
struct UnkFallFlags_l9e244c {
    bool field_0x0;
    bool reset_angle;  // 0x1
};

struct UnkMovement_l9e244c {
    u8 pad_0x0[0x30];
    UnkOwner_l9e244c* owner;  // 0x30
    u8 pad_0x38[0x7c - 0x38];
    f32 field_0x7c;
    u8 pad_0x80[0xf9 - 0x80];
    bool in_air;  // 0xf9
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
    UnkFallFlags_l9e244c pending;  // 0x2324
    u8 pad_0x2326[2];
    f32 fall_time;     // 0x2328
    f32 descend_time;  // 0x232c
    f32 field_0x2330;
    f32 field_0x2334;
    f32 field_0x2338;
    u8 pad_0x233c[4];
    f32 still_time;  // 0x2340
    u8 pad_0x2344[0x51a8 - 0x2344];
    f32 field_0x51a8;
    f32 field_0x51ac;

    bool HasDescendedLong() const { return descend_time > 0.06f; }
};
static_assert(__builtin_offsetof(UnkMovement_l9e244c, field_0x51ac) == 0x51ac, "movement layout");

// Counts a timer down to zero.
static inline void CountDown(f32& timer, f32 dt) {
    if (timer > 0.0f) {
        timer -= dt;
        if (timer <= 0.0f)
            timer = 0.0f;
    }
}

// Counts a timer down; one that went below zero stops at zero.
static inline void CountDownClamped(f32& timer, f32 dt) {
    if (timer > 0.0f) {
        timer -= dt;
        if (timer < 0.0f)
            timer = 0.0f;
    }
}

// Counts how long `active` has held in a row.
static inline void CountWhile(f32* timer, bool active, f32 dt) {
    if (active)
        *timer += dt;
    else
        *timer = 0.0f;
}

static inline bool Near(f32 value, f32 target, f32 tolerance) {
    return value - tolerance <= target && value + tolerance >= target;
}

static inline bool InTrack(UnkOwner_l9e244c* owner, const base::reflection::CClass* (*getter)()) {
    UnkAnimationComponent* animation = owner->animation;
    return animation && fn_710117b348(animation, getter());
}

void fn_71009e244c(UnkMovement_l9e244c* self, f32 dt) {
    CountDown(self->field_0x51a8, dt);
    CountDown(self->field_0x51ac, dt);
    CountWhile(&self->still_time, self->field_0x7c <= 0.0f, dt);
    CountDownClamped(self->field_0xfc, dt);
    CountDownClamped(self->field_0x2314, dt);
    CountDownClamped(self->field_0x2318, dt);
    if (InTrack(self->owner, fn_7100d001f8))
        self->grapple_time += dt;
    else
        self->grapple_time = 0.0f;

    if (self->in_air) {
        const f32 speed = self->vertical_speed;
        CountWhile(&self->fall_time, !Near(speed, 0.0f, 0.001f) && speed < 0.0f, dt);
        if (speed < 0.0f)
            self->descend_time += dt;
        else
            self->descend_time = 0.0f;
    } else {
        self->fall_time = 0.0f;
        self->descend_time = 0.0f;
        self->pending = UnkFallFlags_l9e244c();
    }
    if (self->pending.field_0x0 && self->HasDescendedLong())
        self->pending.field_0x0 = false;

    if (self->pending.reset_angle && (self->HasDescendedLong() || InTrack(self->owner, fn_7100d029c8))) {
        self->pending.reset_angle = false;
        UnkOwner_l9e244c* owner = self->owner;
        owner->vf_0xd8(owner->xform.GetAngle(), true);
    }

    if (self->field_0x2304 > 0.0f)
        self->field_0x2304 = fmaxf(self->field_0x2304 - dt, 0.0f);
    if (self->field_0x2334 > 0.0f) {
        self->field_0x2334 -= dt;
        if (self->field_0x2334 <= 0.0f)
            self->field_0x2330 = 0.0f;
    }
    CountDown(self->field_0x2338, dt);

    fn_71009e801c(reinterpret_cast<UnkMove_71009e801c*>(self), dt);
    fn_71010d1850(reinterpret_cast<char*>(self), dt);
}
