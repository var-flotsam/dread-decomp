// UnkTU211: writes each listed entry of an output table with a value blended between three keyed values
// by the progress of a timed object.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU208.h"
#include "types.h"

struct UnkTimed_ovb0167;

struct UnkBlendValue_l193ae8 {
    f32 value;

    UnkBlendValue_l193ae8() {}
    UnkBlendValue_l193ae8(f32 v) : value(v) {}
    UnkBlendValue_l193ae8(const UnkBlendValue_l193ae8& other) : value(other.value) {}
    UnkBlendValue_l193ae8& operator=(const UnkBlendValue_l193ae8& other) {
        value = other.value;
        return *this;
    }
};

struct UnkBlendValueTarget_l193ae8 {
    u8 pad_0x0[8];
    UnkTimed_ovb0167* timed_0x8;
    u8 pad_0x10[8];
    UnkBlendValue_l193ae8* table_0x18;
};

struct UnkBlendValueKeys_l193ae8 {
    u8 pad_0x0[8];
    UnkBlendValueTarget_l193ae8* target_0x8;
    f32 end_0x10;
    f32 hold_0x14;
    UnkBlendValue_l193ae8 start_0x18;
    UnkBlendValue_l193ae8 middle_0x1c;
    UnkBlendValue_l193ae8 last_0x20;
};

static inline f32 Blend(f32 from, f32 to, f32 t) {
    if (t >= 1.0f)
        return to;
    if (t < 0.0f)
        return from;
    return (1.0f - t) * from + t * to;
}

void fn_7100193ae8(UnkBlendValueKeys_l193ae8* self, const u32* indices, u32 count) {
    UnkTimed_ovb0167* timed = self->target_0x8->timed_0x8;
    for (; count != 0; --count, ++indices) {
        u32 index = *indices;
        f32 time = fn_710016cdd0(timed, index);
        UnkBlendValue_l193ae8 value;
        if (time <= 0.0f) {
            value = self->start_0x18;
        } else if (time < self->end_0x10) {
            f32 t = time / self->end_0x10;
            value = Blend(self->start_0x18.value, self->middle_0x1c.value, t);
        } else if (time < self->hold_0x14) {
            value = self->middle_0x1c;
        } else {
            value = self->last_0x20;
            if (time < 1.0f) {
                f32 t = (1.0f - time) / (1.0f - self->hold_0x14);
                value = Blend(value.value, self->middle_0x1c.value, t);
            }
        }
        self->target_0x8->table_0x18[index] = value;
    }
}
