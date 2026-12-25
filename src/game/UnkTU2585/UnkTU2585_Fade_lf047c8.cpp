// UnkTU2585: computes a fade-in scale from the remaining time and stores it, then continues to the update.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

void fn_7100f04e7c(char* p0, f32 f0);

struct UnkFadeRange {
    u8 pad_0x00[0x10];
    f32 field_0x10;
    f32 field_0x14;
};

struct UnkFade_lf047c8 {
    u8 pad_0x00[8];
    UnkFadeRange* field_0x8;
    u8 pad_0x10[0xc];
    f32 field_0x1c;
    f32 field_0x20;
    u8 field_0x24;
};

inline f32 clampedLerp(f32 t, f32 from, f32 to) {
    t = t <= 0.0f ? 0.0f : t >= 1.0f ? 1.0f : t;
    return from + (to - from) * t;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100f047c8(UnkFade_lf047c8* self, f32 dt) {
    if (!self->field_0x24) {
        UnkFadeRange* range = self->field_0x8;
        f32 scale = clampedLerp((range->field_0x14 - self->field_0x20) / 0.2f, 0.25f, 1.0f);
        self->field_0x1c = range->field_0x10 * scale;
    }
    fn_7100f04e7c(reinterpret_cast<char*>(self), dt);
}
