// UnkTU259 unit: stores a 4-float colour, each clamped to 0..1, into slot idx (0x14 bytes each,
// from +0x317aab8, after the slot's scale);
// returns false for idx > 1.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkTU259Slot_l1d2e0c {
    f32 scale;
    f32 r, g, b, a;
};

struct UnkTU259Color_l1d2e0c {
    u8 pad_0x0[0x317aab8];
    UnkTU259Slot_l1d2e0c slots[2];
};

static inline f32 Clamp01(f32 value) {
    return value <= 0.0f ? 0.0f : (value >= 1.0f ? 1.0f : value);
}

bool fn_71001d2e0c(UnkTU259Color_l1d2e0c* self, u32 idx, const f32* color) {
    if (idx <= 1) {
        self->slots[idx].r = Clamp01(color[0]);
        self->slots[idx].g = Clamp01(color[1]);
        self->slots[idx].b = Clamp01(color[2]);
        self->slots[idx].a = Clamp01(color[3]);
        return true;
    }
    return false;
}
