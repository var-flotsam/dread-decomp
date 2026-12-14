// UnkTU211: writes one entry of an output table with a pair blended between three keyed pairs by the
// progress of a timed object. Names and layouts are placeholders.
#include "game/UnkTU208.h"
#include "types.h"

struct UnkTimed_ovb0167;

struct UnkPair {
    f32 first;
    f32 second;

    UnkPair() {}
    UnkPair(f32 a, f32 b) : first(a), second(b) {}
    UnkPair(const UnkPair& other) : first(other.first), second(other.second) {}
    UnkPair& operator=(const UnkPair& other) {
        first = other.first;
        second = other.second;
        return *this;
    }
};

struct UnkBlendTarget {
    u8 pad_0x0[8];
    UnkTimed_ovb0167* timed_0x8;
    u8 pad_0x10[8];
    UnkPair* table_0x18;
};

struct UnkBlendKeys {
    u8 pad_0x0[8];
    UnkBlendTarget* target_0x8;
    f32 end_0x10;
    f32 hold_0x14;
    UnkPair start_0x18;
    UnkPair middle_0x20;
    UnkPair last_0x28;
};

static inline UnkPair Blend(const UnkPair& from, const UnkPair& to, f32 t) {
    if (t >= 1.0f)
        return to;
    if (t < 0.0f)
        return from;
    f32 fromFirst = from.first;
    f32 fromSecond = from.second;
    f32 rest = 1.0f - t;
    f32 first = rest * fromFirst;
    f32 second = rest * fromSecond;
    first += t * to.first;
    second += t * to.second;
    return UnkPair(first, second);
}

void fn_7100194050(UnkBlendKeys* self, u32 index) {
    f32 time = fn_710016cdd0(self->target_0x8->timed_0x8, index);
    UnkPair value;
    if (time <= 0.0f) {
        value = self->start_0x18;
    } else if (time < self->end_0x10) {
        value = Blend(self->start_0x18, self->middle_0x20, time / self->end_0x10);
    } else if (time < self->hold_0x14) {
        value = self->middle_0x20;
    } else {
        value = self->last_0x28;
        if (time < 1.0f)
            value = Blend(value, self->middle_0x20, (1.0f - time) / (1.0f - self->hold_0x14));
    }
    self->target_0x8->table_0x18[index] = value;
}
