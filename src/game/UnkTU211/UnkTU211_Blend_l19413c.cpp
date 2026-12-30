// UnkTU211: writes each listed entry of an output table with a pair blended between three keyed pairs by
// the progress of a timed object.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkFloatPair_7100194050.h"
#include "game/UnkObject_7100194050.h"
#include "game/UnkTU208.h"
#include "types.h"

struct UnkBlendPairKeys_l19413c;

static inline UnkFloatPair_7100194050 Blend(const UnkFloatPair_7100194050& from, const UnkFloatPair_7100194050& to,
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
    return UnkFloatPair_7100194050(first, second);
}

void fn_710019413c(UnkBlendPairKeys_l19413c* self_, const u32* indices, u32 count) {
    auto* self = reinterpret_cast<UnkObject_7100194050*>(self_);
    UnkTimed_ovb0167* timed = self->field_0x8->field_0x8;
    for (; count != 0; --count, ++indices) {
        u32 index = *indices;
        f32 time = fn_710016cdd0(timed, index);
        UnkFloatPair_7100194050 value;
        if (time <= 0.0f) {
            value = self->field_0x18;
        } else if (time < self->field_0x10) {
            value = Blend(self->field_0x18, self->field_0x20, time / self->field_0x10);
        } else if (time < self->field_0x14) {
            value = self->field_0x20;
        } else {
            value = self->field_0x28;
            if (time < 1.0f) {
                f32 t = (1.0f - time) / (1.0f - self->field_0x14);
                if (t >= 1.0f) {
                    value = self->field_0x20;
                } else if (!(t < 0.0f)) {
                    f32 first = value.first;
                    f32 second = value.second;
                    f32 rest = 1.0f - t;
                    first *= rest;
                    second *= rest;
                    first += t * self->field_0x20.first;
                    second += t * self->field_0x20.second;
                    value = UnkFloatPair_7100194050(first, second);
                }
            }
        }
        self->field_0x8->field_0x18[index] = value;
    }
}
