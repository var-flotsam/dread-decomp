// UnkTU211: writes one entry of an output table with a pair blended between three keyed pairs by the
// progress of a timed object.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU208.h"
#include "types.h"

struct UnkTimed_ovb0167;

struct UnkBlendPair_l194050 {
    f32 first;
    f32 second;

    UnkBlendPair_l194050() {}
    UnkBlendPair_l194050(f32 a, f32 b) : first(a), second(b) {}
    UnkBlendPair_l194050(const UnkBlendPair_l194050& other) : first(other.first), second(other.second) {}
    UnkBlendPair_l194050& operator=(const UnkBlendPair_l194050& other) {
        first = other.first;
        second = other.second;
        return *this;
    }
};

struct UnkBlendPairTarget_l194050 {
    u8 pad_0x0[8];
    UnkTimed_ovb0167* timed_0x8;
    u8 pad_0x10[8];
    UnkBlendPair_l194050* table_0x18;
};

struct UnkBlendPairKeys_l194050 {
    u8 pad_0x0[8];
    UnkBlendPairTarget_l194050* target_0x8;
    f32 end_0x10;
    f32 hold_0x14;
    UnkBlendPair_l194050 start_0x18;
    UnkBlendPair_l194050 middle_0x20;
    UnkBlendPair_l194050 last_0x28;
};

static inline UnkBlendPair_l194050 Blend(const UnkBlendPair_l194050& from, const UnkBlendPair_l194050& to,
                                         f32 t) {
    if (t >= 1.0f)
        return to;
    if (t < 0.0f)
        return from;
    f32 rest = 1.0f - t;
    f32 first = rest * from.first;
    f32 second = rest * from.second;
    first += t * to.first;
    second += t * to.second;
    return UnkBlendPair_l194050(first, second);
}

void fn_7100194050(UnkBlendPairKeys_l194050* self, u32 index) {
    f32 time = fn_710016cdd0(self->target_0x8->timed_0x8, index);
    UnkBlendPair_l194050 value;
    if (time <= 0.0f) {
        value = self->start_0x18;
    } else if (time < self->end_0x10) {
        value = Blend(self->start_0x18, self->middle_0x20, time / self->end_0x10);
    } else if (time < self->hold_0x14) {
        value = self->middle_0x20;
    } else {
        value = self->last_0x28;
        if (time < 1.0f) {
            f32 t = (1.0f - time) / (1.0f - self->hold_0x14);
            if (t >= 1.0f) {
                value = self->middle_0x20;
            } else if (!(t < 0.0f)) {
                f32 first = value.first;
                f32 second = value.second;
                f32 rest = 1.0f - t;
                first *= rest;
                second *= rest;
                first += t * self->middle_0x20.first;
                second += t * self->middle_0x20.second;
                value = UnkBlendPair_l194050(first, second);
            }
        }
    }
    self->target_0x8->table_0x18[index] = value;
}
