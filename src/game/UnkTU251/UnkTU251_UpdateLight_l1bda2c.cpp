// Unit 251 (as src/game/UnkSphereOwner.cpp): the sphere owner's update of its source, a light: steps its time
// and re-reads its sphere, then moves its strength back and forth or at random.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <stdlib.h>

#include "game/UnkSphere.h"
#include "game/UnkTU0.h"
#include "game/UnkTU227.h"
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkFrameTimer_l1bda2c {
    u8 pad_0x0[0x30];
    f32 delta;  // 0x30
};

struct UnkLightSource_l1bda2c {
    u8 pad_0x0[0xe0];
    f32 time;         // 0xe0
    f32 strength_a;   // 0xe4
    f32 strength_b;   // 0xe8
    f32 field_0xec;   // 0xec
    u8 pad_0xf0[0xc9];
    u8 uses_a;  // 0x1b9

    f32 GetStrength() const { return uses_a ? strength_a : strength_b; }
    void SetStrength(f32 value) {
        if (uses_a)
            strength_a = value;
        else
            strength_b = value;
    }
    void SetField0xec(f32 value) { field_0xec = value; }
};
static_assert(__builtin_offsetof(UnkLightSource_l1bda2c, uses_a) == 0x1b9, "layout");

struct UnkLightOwner_l1bda2c {
    u8 pad_0x0[0x20];
    UnkSphere sphere;  // 0x20
    u8 pad_0x70[0x8];
    UnkLightSource_l1bda2c* source;  // 0x78
    u8 pad_0x80[0x8];
    f32 time;       // 0x88
    f32 time_step;  // 0x8c
    u8 pad_0x90[0x18];
    s32 mode;               // 0xa8: 1 goes back and forth, 2 is random
    f32 speed;              // 0xac
    f32 start;              // 0xb0
    f32 end;                // 0xb4
    f32 pause;              // 0xb8
    f32 wait;               // 0xbc
    const f32* field_0xc0;  // 0xc0
};
static_assert(__builtin_offsetof(UnkLightOwner_l1bda2c, field_0xc0) == 0xc0, "layout");

static inline f32 Random01() {
    return (f32)((rand() & 0x7fff) * (1.0 / 32767.0));
}

static inline f32 RandomRange(f32 low, f32 high) {
    return Random01() * (high - low) + low;
}

void fn_71001bda2c(UnkLightOwner_l1bda2c* self) {
    if (self->source && self->time_step > 0.0f) {
        fn_710019f4c4(reinterpret_cast<UnkAnimatedLight*>(self->source), self->time_step + self->time);
        self->time = self->source->time;
        base::math::Vector3 center(0.0f, 0.0f, 0.0f);
        f32 radius = -1.0f;
        fn_710019fc40(reinterpret_cast<UnkSphereSource*>(self->source), &center, &radius);
        fn_7100216978(&self->sphere, &center);
        fn_710021693c(&self->sphere, radius);
    }

    if (self->source && self->mode != 0) {
        f32 strength = self->source->GetStrength();
        f32 delta = reinterpret_cast<const UnkFrameTimer_l1bda2c*>(g_unk_7101d47328)->delta;
        if (self->wait <= 0.0f) {
            switch (self->mode) {
            case 1: {
                f32 next = strength + delta * self->speed;
                f32 start = self->start;
                f32 end = self->end;
                if (start < end) {
                    if (next > end || next < start) {
                        self->speed = -self->speed;
                        if (next < start)
                            self->wait = self->pause;
                    }
                    if (next <= start)
                        strength = start;
                    else if (next >= end)
                        strength = end;
                    else
                        strength = next;
                } else {
                    if (next > start || next < end) {
                        self->speed = -self->speed;
                        if (next > start)
                            self->wait = self->pause;
                    }
                    if (next <= end)
                        strength = end;
                    else if (next >= start)
                        strength = start;
                    else
                        strength = next;
                }
                break;
            }
            case 2: {
                f32 random = RandomRange(0.0f, 1.0f);
                strength = self->source->strength_a * 0.75f + random * 0.25f;
                break;
            }
            }
            self->source->SetStrength(strength);
        } else {
            self->wait -= delta;
        }
    }

    if (self->field_0xc0)
        self->source->SetField0xec(*self->field_0xc0);
}
