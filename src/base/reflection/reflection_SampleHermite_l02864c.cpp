// Unit 34 of tools/tu_map.py (keyed float curves): samples a curve of f32 times and keys with an
// incoming and an outgoing tangent as a cubic Hermite spline; before the first and after the last
// time the end value holds.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkHermiteKey {
    f32 value;
    f32 in_tangent;
    f32 out_tangent;
};

// A curve: `count` key times, then, aligned to 4 bytes, the keys.
struct UnkHermiteCurve {
    u32 field_0x0;
    u32 count;

    const f32* Times() const { return reinterpret_cast<const f32*>(this + 1); }
    const UnkHermiteKey* Keys() const {
        const u32 size = count * sizeof(f32) + 3;
        return reinterpret_cast<const UnkHermiteKey*>(
            (size + reinterpret_cast<u64>(Times())) & ~u64(3));
    }
};

// The cubic Hermite spline through two values with their tangents; `t` is the elapsed share of the
// segment.
static inline f32 Hermite(f32 from, f32 to, f32 from_tangent, f32 to_tangent, f32 elapsed, f32 t) {
    const f32 s = t - 1.0f;
    return from + t * (t * ((from - to) * (t + t - 3.0f))) +
           elapsed * s * (s * from_tangent + t * to_tangent);
}

static inline f32 SampleHermite(const UnkHermiteCurve* curve, f32 time) {
    const f32* times = curve->Times();
    const u32 count = curve->count;
    const UnkHermiteKey* keys = curve->Keys();

    if (times[count - 1] <= time)
        return keys[static_cast<s32>(count - 1)].value;
    if (times[0] >= time)
        return keys[0].value;

    // The first key after `time`.
    s32 first = 0;
    s32 next = count;
    while (first < next) {
        const s32 middle = (next + first) / 2;
        if (times[static_cast<u32>(middle)] > time)
            next = middle;
        else
            first = middle + 1;
    }

    const s32 previous = next - 1;
    const f32 start = times[static_cast<u32>(previous)];
    const f32 end = times[static_cast<u32>(next)];
    const f32 elapsed = time - start;
    const f32 t = elapsed / (end - start);
    return Hermite(keys[previous].value, keys[next].value, keys[previous].out_tangent,
                   keys[next].in_tangent, elapsed, t);
}

f32 fn_710002864c(void* self, const f32* input, UnkHermiteCurve* curve) {
    return SampleHermite(curve, *input);
}
