// Unit 227: moves a light to a time on its curves: past the end the time holds there or starts over; every
// curve the light has is sampled and gives the light its value.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkKeyedCurve.h"
#include "base/math/CVector4D.h"
#include "game/UnkTU227.h"
#include "types.h"

struct UnkVec3_710016de34;
void fn_710016dae4(UnkVec3_710016de34* curve, f32 time);  // Samples three components.
void fn_7100152e4c(UnkLightCurve4* curve, f32 time);      // Samples four.

static inline void Sample(UnkLightCurve3* curve, f32 time) {
    fn_710016dae4(reinterpret_cast<UnkVec3_710016de34*>(curve), time);
}

// Samples the curve at `time`.
static inline void Sample(UnkLightCurve1* curve, f32 time) {
    if (curve->channel.count == 0 || !curve->channel.keys) {
        curve->value = curve->channel.default_value;
        return;
    }
    const UnkLightKey* keys = curve->channel.keys;
    if (keys[0].time >= time) {
        curve->value = keys[0].value;
        return;
    }
    const u32 last = curve->channel.count - 1;
    if (keys[last].time <= time) {
        curve->value = keys[last].value;
        return;
    }

    // The keys on both sides of `time`.
    u32 begin = 0;
    u32 end = last;
    const UnkLightKey* next = &keys[last];
    const UnkLightKey* previous = keys;
    if (begin != end) {
        do {
            u32 middle = (begin + end) / 2;
            const UnkLightKey* key = &keys[middle];
            if (key->time > time) {
                next = key;
                end = middle;
            } else {
                previous = key;
                begin = middle + 1;
            }
        } while (begin != end);
    }

    const UnkLightKey from = *previous;
    const UnkLightKey to = *next;
    const f32 elapsed = time - from.time;
    const f32 t = elapsed / (to.time - from.time);
    curve->value = UnkHermite(from.value, to.value, from.out_tangent, to.in_tangent, elapsed, t);
}

void fn_710019f4c4(UnkAnimatedLight* self, f32 time) {
    self->time = time;
    if (self->length < time) {
        if (self->end_mode == UnkLightEnd_Hold) {
            self->time = self->length;
        } else if (self->end_mode == UnkLightEnd_Loop) {
            while (self->time > self->length)
                self->time -= self->length;
        }
    }

    if (self->near_curve) {
        Sample(self->near_curve, self->time);
        self->near_distance = self->near_curve->value;
    }
    if (self->far_curve) {
        Sample(self->far_curve, self->time);
        self->far_distance = self->far_curve->value;
    }
    if (self->position_curve) {
        Sample(self->position_curve, self->time);
        self->position = self->position_curve->value;
    }
    if (self->color0_curve) {
        fn_7100152e4c(self->color0_curve, self->time);
        fn_710007b518(&self->color0, &self->color0_curve->value);
    }
    if (self->color1_curve) {
        fn_7100152e4c(self->color1_curve, self->time);
        fn_710007b518(&self->color1, &self->color1_curve->value);
    }
    if (self->color2_curve) {
        fn_7100152e4c(self->color2_curve, self->time);
        fn_710007b518(&self->color2, &self->color2_curve->value);
    }
    if (self->color3_curve) {
        fn_7100152e4c(self->color3_curve, self->time);
        fn_710007b518(&self->color3, &self->color3_curve->value);
    }
    if (self->direction_curve) {
        Sample(self->direction_curve, self->time);
        self->direction = self->direction_curve->value;
    }
}
