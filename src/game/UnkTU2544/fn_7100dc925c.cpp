// UnkTU2544 (boss rush survival configuration): computes the remaining survival bonus value.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU2544.h"
#include "types.h"

struct UnkSurvivalConfig_c925c {
    u8 pad_0x0[0xbb];
    u8 enabled;
    f32 base;
    u8 pad_0xc0[0xa50 - 0xc0];
    s32 count;
    f32 field_0xa54;
    f32 field_0xa58;
    f32 field_0xa5c;
};

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
f32 fn_7100dc925c(UnkSurvivalConfig_c925c* self) {
    const f32 zero = 0.0f;
    if (!self->enabled)
        return zero;
    f32 value = self->base;
    s32 count = self->count;
    if (count > 0) {
        if (self->field_0xa54 < g_unk_7101aa94a4 || self->field_0xa58 < g_unk_7101aa94a8 + g_unk_7101aa949c) {
            value -= (f32)count;
            if (value < 0.0f)
                return zero;
        } else if (self->field_0xa5c < g_unk_7101aa94a0) {
            value -= (1.0f - self->field_0xa5c / g_unk_7101aa94a0) * (f32)count;
            value = !(value < 0.0f) ? value : zero;
        }
    }
    return value;
}
