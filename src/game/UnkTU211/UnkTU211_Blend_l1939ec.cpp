// UnkTU211: writes one entry of an output table with a value blended between three keyed values by the
// progress of a timed object.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU208.h"
#include "types.h"

struct UnkTimed_ovb0167;

struct UnkBlendValue_l1939ec {
    f32 value;

    UnkBlendValue_l1939ec() {}
    UnkBlendValue_l1939ec(f32 a) : value(a) {}
    UnkBlendValue_l1939ec(const UnkBlendValue_l1939ec& other) : value(other.value) {}
    UnkBlendValue_l1939ec& operator=(const UnkBlendValue_l1939ec& other) {
        value = other.value;
        return *this;
    }
};

struct UnkBlendTarget_l1939ec {
    u8 pad_0x0[8];
    UnkTimed_ovb0167* timed_0x8;
    u8 pad_0x10[8];
    UnkBlendValue_l1939ec* table_0x18;
};

struct UnkBlendKeys_l1939ec {
    u8 pad_0x0[8];
    UnkBlendTarget_l1939ec* target_0x8;
    f32 end_0x10;
    f32 hold_0x14;
    UnkBlendValue_l1939ec start_0x18;
    UnkBlendValue_l1939ec middle_0x1c;
    UnkBlendValue_l1939ec last_0x20;
};

static inline f32 Blend(f32 from, f32 to, f32 t) {
    if (t >= 1.0f)
        return to;
    if (t < 0.0f)
        return from;
    return (1.0f - t) * from + t * to;
}

void fn_71001939ec(UnkBlendKeys_l1939ec* self, u32 index) {
    f32 time = fn_710016cdd0(self->target_0x8->timed_0x8, index);
    UnkBlendValue_l1939ec value;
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
