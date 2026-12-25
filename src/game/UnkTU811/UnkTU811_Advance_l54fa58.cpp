// Unit 811 (CEmmyAIComponent hint): advances a timed phase of the AI by dt and ends it once its
// tuned durations have passed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "game/UnkTU811.h"

struct UnkTimings_l54fa58 {
    u8 pad_0x0[0x1b4];
    f32 field_0x1b4;
    f32 field_0x1b8;
    f32 field_0x1bc;
    f32 field_0x1c0;
    f32 field_0x1c4;
    f32 field_0x1c8;
};

struct UnkContext_l54fa58 {
    void** vtable;
    UnkTimings_l54fa58* Timings() {
        return reinterpret_cast<UnkTimings_l54fa58* (*)(UnkContext_l54fa58*)>(vtable[0xd8 / 8])(this);
    }
};

// A value that can be overridden: reads the override while one is set.
struct UnkOverridable_l54fa58 {
    f32 base;
    u8 pad_0x4[0x8];
    bool overridden;
    f32 value;
    f32 Get() const { return overridden ? value : base; }
    void Set(f32 v) {
        overridden = true;
        value = v;
    }
};

struct UnkPhase_l54fa58 {
    UnkContext_l54fa58* context;  // 0x0
    u8 pad_0x8[0x18];
    s32 state;    // 0x20
    u8 pad_0x24[0x4];
    s32 mode;     // 0x28
    f32 rate;     // 0x2c
    f32 elapsed;  // 0x30

    bool IsActiveState() const { return state == 4 || state == 1; }
};

struct UnkEmmyAI_l54fa58 {
    void** vtable;
    u8 pad_0x8[0x14ab8 - 0x8];
    UnkOverridable_l54fa58 speed;  // 0x14ab8
    u8 pad_0x14ad0[0x29ee0 - 0x14ad0];
    UnkPhase_l54fa58 phase;  // 0x29ee0

    void vf_0x848() { reinterpret_cast<void (*)(UnkEmmyAI_l54fa58*)>(vtable[0x848 / 8])(this); }
};
static_assert(__builtin_offsetof(UnkEmmyAI_l54fa58, speed) == 0x14ab8, "UnkEmmyAI_l54fa58 layout");
static_assert(__builtin_offsetof(UnkEmmyAI_l54fa58, phase) == 0x29ee0, "UnkEmmyAI_l54fa58 layout");

void fn_710054fa58(UnkEmmyAI_l54fa58* self, f32 dt) {
    UnkPhase_l54fa58& phase = self->phase;
    if (phase.mode == 0)
        return;

    phase.elapsed += dt;
    switch (phase.mode) {
    case 1:
        if (phase.elapsed > phase.context->Timings()->field_0x1bc + phase.context->Timings()->field_0x1c4 +
                                phase.context->Timings()->field_0x1c0 + phase.context->Timings()->field_0x1b4 +
                                phase.context->Timings()->field_0x1b8 &&
            phase.IsActiveState()) {
            phase.mode = 0;
            self->speed.overridden = false;
            fn_7100540dd0(reinterpret_cast<char*>(self));
        } else if (phase.elapsed > phase.context->Timings()->field_0x1bc + phase.context->Timings()->field_0x1c0 +
                                       phase.context->Timings()->field_0x1b4 &&
                   phase.IsActiveState()) {
            fn_7100540dd0(reinterpret_cast<char*>(self));
        } else if (phase.elapsed > phase.context->Timings()->field_0x1bc + phase.context->Timings()->field_0x1b4 &&
                   phase.IsActiveState()) {
            if (phase.rate > 0.0f)
                self->speed.Set(self->speed.Get() + phase.rate * dt);
            fn_7100540dd0(reinterpret_cast<char*>(self));
        }
        break;
    case 2:
        if (phase.elapsed > phase.context->Timings()->field_0x1c8 + phase.context->Timings()->field_0x1b4 +
                                phase.context->Timings()->field_0x1b8) {
            phase.mode = 0;
            self->speed.overridden = false;
            fn_7100540dd0(reinterpret_cast<char*>(self));
        }
        break;
    }

    if (phase.mode == 0)
        self->vf_0x848();
}
