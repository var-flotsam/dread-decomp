// Unit 227: moves a light to a time on its curves: past the end the time holds there or starts over; every
// curve the light has is sampled and gives the light its value.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector4D.h"
#include "game/UnkTU227.h"
#include "types.h"

struct UnkVec3_710016de34;
struct UnkCurves4_l152e4c;
void fn_710016dae4(UnkVec3_710016de34* curve, f32 time);  // Samples three components.
void fn_7100152e4c(UnkCurves4_l152e4c* self, f32 t);     // Samples four.

static inline void Sample(UnkLightCurve3* curve, f32 time) {
    fn_710016dae4(reinterpret_cast<UnkVec3_710016de34*>(curve), time);
}

static inline void SampleColor(UnkLightCurve4* curve, f32 time) {
    fn_7100152e4c(reinterpret_cast<UnkCurves4_l152e4c*>(curve), time);
}

// A channel's keys as the matched fn_710016dae4 reads its own: a table that starts with them.
struct UnkLightKeyTable_l19f4c4 {
    UnkLightKey keys[1];
};

static inline const UnkLightKeyTable_l19f4c4* Table_l19f4c4(const UnkLightChannel& channel) {
    return reinterpret_cast<const UnkLightKeyTable_l19f4c4*>(channel.keys);
}

// The value of `channel` at `time`.
inline void SampleChannel_l19f4c4(const UnkLightChannel& channel, f32 time, f32& out) {
    if (channel.count == 0 || !Table_l19f4c4(channel)) {
        out = channel.default_value;
        return;
    }
    if (Table_l19f4c4(channel)->keys[0].time >= time) {
        out = Table_l19f4c4(channel)->keys[0].value;
        return;
    }
    u32 first = 0;
    u32 last = channel.count - 1;
    const UnkLightKey* next = &Table_l19f4c4(channel)->keys[last];
    if (next->time <= time) {
        reinterpret_cast<u32&>(out) = reinterpret_cast<const u32&>(Table_l19f4c4(channel)->keys[last].value);
        return;
    }
    const UnkLightKey* previous = Table_l19f4c4(channel)->keys;
    while (first != last) {
        const u32 middle = (last + first) / 2;
        const UnkLightKey* key = &Table_l19f4c4(channel)->keys[middle];
        if (key->time > time) {
            next = key;
            last = middle;
        } else {
            previous = key;
            first = middle + 1;
        }
    }
    const f32 elapsed = time - previous->time;
    const f32 t = elapsed / (next->time - previous->time);
    const f32 s = t - 1.0f;
    out = previous->value + t * (t * ((previous->value - next->value) * (t + t - 3.0f))) +
          elapsed * s * (s * previous->out_tangent + t * next->in_tangent);
}

static inline void Sample(UnkLightCurve1* curve, f32 time) {
    SampleChannel_l19f4c4(curve->channel, time, curve->value);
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
        SampleColor(self->color0_curve, self->time);
        fn_710007b518(&self->color0, &self->color0_curve->value);
    }
    if (self->color1_curve) {
        SampleColor(self->color1_curve, self->time);
        fn_710007b518(&self->color1, &self->color1_curve->value);
    }
    if (self->color2_curve) {
        SampleColor(self->color2_curve, self->time);
        fn_710007b518(&self->color2, &self->color2_curve->value);
    }
    if (self->color3_curve) {
        SampleColor(self->color3_curve, self->time);
        fn_710007b518(&self->color3, &self->color3_curve->value);
    }
    if (self->direction_curve) {
        Sample(self->direction_curve, self->time);
        self->direction = self->direction_curve->value;
    }
}
