// Unit 211: advances the time at 0x84 by `dt`. With the flag at 0x259 or `force` it runs whole periods through
// the two lists, then the rest; otherwise it hands them the time so far. When no entry of either list is
// active any more it clears the flag and sets the time to one period.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU211.h"
#include "types.h"

struct UnkEmitter_b0253;
void fn_710016e15c(UnkEmitter_b0253* self, f32 dt);
void fn_710016e2b4(UnkEmitter_b0253* self, f32 dt);
struct UnkEmitter_l170044;
void fn_7100170044(UnkEmitter_l170044* self, f32 dt);
struct UnkEmitter_b0235;
void fn_7100170184(UnkEmitter_b0235* self, f32 dt);

// An entry of the first list.
struct UnkEmitterA_l192f6c {
    u8 pad_0x0[0x94];
    bool field_0x94;
};

// An entry of the second list.
struct UnkEmitterB_l192f6c {
    u8 pad_0x0[0x390];
    u32 field_0x390;
};

struct UnkEffect_l192f6c {
    u8 pad_0x0[0x20];
    u32 b_count;  // 0x20
    u8 pad_0x24[0x8];
    u32 a_count;  // 0x2c
    u8 pad_0x30[0x8];
    UnkEmitterB_l192f6c** b;  // 0x38
    u8 pad_0x40[0x38];
    UnkEmitterA_l192f6c** a;  // 0x78
    f32 period;  // 0x80
    f32 time;    // 0x84
    u8 pad_0x88[0x1d0];
    bool field_0x258;
    bool field_0x259;
    bool field_0x25a;

    // The same test as fn_71001932dc, inlined here.
    bool AnyActive() const {
        bool active = false;
        if (field_0x258) {
            for (u32 i = 0; i < a_count && !active; ++i)
                active = a[i]->field_0x94;
        }
        for (u32 i = 0; i < b_count && !active; ++i)
            active = b[i]->field_0x390 != 0;
        return active;
    }
};
static_assert(__builtin_offsetof(UnkEffect_l192f6c, field_0x258) == 0x258, "UnkEffect_l192f6c layout");

void fn_7100192f6c(char* model, f32 dt, bool force) {
    UnkEffect_l192f6c* self = reinterpret_cast<UnkEffect_l192f6c*>(model);
    f32 period = self->period;
    f32 time = self->time + dt;
    self->time = time;
    if (!self->field_0x259 && !force) {
        if (self->field_0x258) {
            for (u32 i = 0; i < self->a_count; ++i)
                fn_710016e15c(reinterpret_cast<UnkEmitter_b0253*>(self->a[i]), self->time);
        }
        for (u32 i = 0; i < self->b_count; ++i)
            fn_7100170184(reinterpret_cast<UnkEmitter_b0235*>(self->b[i]), self->time);
        self->time = 0.0f;
    } else {
        if (self->field_0x258) {
            while (time > period) {
                time -= period;
                for (u32 i = 0; i < self->a_count; ++i)
                    fn_710016e2b4(reinterpret_cast<UnkEmitter_b0253*>(self->a[i]), period);
            }
        }
        while (self->time > period) {
            self->time -= period;
            for (u32 i = 0; i < self->b_count; ++i)
                fn_7100170044(reinterpret_cast<UnkEmitter_l170044*>(self->b[i]), period);
        }
        if (!self->field_0x25a) {
            if (self->field_0x258) {
                for (u32 i = 0; i < self->a_count; ++i)
                    fn_710016e2b4(reinterpret_cast<UnkEmitter_b0253*>(self->a[i]), self->time);
            }
            for (u32 i = 0; i < self->b_count; ++i)
                fn_7100170044(reinterpret_cast<UnkEmitter_l170044*>(self->b[i]), self->time);
            self->time = 0.0f;
        }
    }
    if (!self->AnyActive()) {
        self->field_0x259 = false;
        self->time = self->period;
    }
}
