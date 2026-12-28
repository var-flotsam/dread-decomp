// Unit 208: samples the three Hermite curves of a vector at a time and keeps the result in front of them.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "types.h"

struct UnkCurveKey_l16dae4 {
    f32 time;
    f32 in_tangent;
    f32 out_tangent;
    f32 value;
};

struct UnkCurveKeys_l16dae4 {
    UnkCurveKey_l16dae4 keys[1];
};

struct UnkCurve_l16dae4 {
    u32 count;
    u8 pad_0x4[8];
    f32 default_value;
    const UnkCurveKeys_l16dae4* table;  // 0x10

    inline void Sample(f32 time, f32& out) const;
};

struct UnkCurve3_l16dae4 {
    base::math::Vector3 value;
    u8 pad_0xc[4];
    UnkCurve_l16dae4 x;  // 0x10
    UnkCurve_l16dae4 y;  // 0x28
    UnkCurve_l16dae4 z;  // 0x40
};

// CLEANUP(steering): integer copy: the last key's value is copied as a word, which keeps its store apart
// from the interpolated one.
inline void UnkCurve_l16dae4::Sample(f32 time, f32& out) const {
    if (count == 0 || !table) {
        out = default_value;
        return;
    }
    if (table->keys[0].time >= time) {
        out = table->keys[0].value;
        return;
    }
    u32 first = 0;
    u32 last = count - 1;
    const UnkCurveKey_l16dae4* next = &table->keys[last];
    if (next->time <= time) {
        reinterpret_cast<u32&>(out) = reinterpret_cast<const u32&>(table->keys[last].value);
        return;
    }
    const UnkCurveKey_l16dae4* previous = table->keys;
    while (first != last) {
        const u32 middle = (last + first) / 2;
        const UnkCurveKey_l16dae4* key = &table->keys[middle];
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

struct UnkVec3_710016de34;

// The vector is the first member of the curve set that owns it.
// CLEANUP(steering): integer copy: UnkCurve_l16dae4::Sample copies the last key's value as a word
void fn_710016dae4(UnkVec3_710016de34* out, f32 time) {
    UnkCurve3_l16dae4* curve = reinterpret_cast<UnkCurve3_l16dae4*>(out);
    curve->x.Sample(time, curve->value.x);
    curve->y.Sample(time, curve->value.y);
    curve->z.Sample(time, curve->value.z);
}
