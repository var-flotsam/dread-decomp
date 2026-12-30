// UnkTU211: writes one entry of an output table with a pair blended between three keyed pairs by the
// progress of a timed object.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkFloatPair_7100194050.h"
#include "game/UnkObject_7100194050.h"
#include "game/UnkTU208.h"
#include "types.h"

struct UnkBlendPairKeys_l194050;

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

void fn_7100194050(UnkBlendPairKeys_l194050* self_, u32 index) {
    auto* self = reinterpret_cast<UnkObject_7100194050*>(self_);
    f32 time = fn_710016cdd0(self->field_0x8->field_0x8, index);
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
