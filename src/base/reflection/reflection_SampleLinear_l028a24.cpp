// Unit 34 of tools/tu_map.py (keyed float curves): samples a curve of f32 times and f32 values with
// linear interpolation; before the first and after the last time the end value holds.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkKeyedCurve.h"
#include "types.h"

struct UnkPlainKeys {
    f32 values[1];

    f32 Value(s32 i) const { return values[i]; }
};

// A curve with a 32-bit count: the key times, then, aligned to 4 bytes, one value per key.
struct UnkLinearCurve {
    u32 field_0x0;
    u32 count;
    u8 data[4];

    const f32* Times() const { return reinterpret_cast<const f32*>(data); }
    const UnkPlainKeys* Keys() const {
        const u32 size = count * sizeof(f32) + 3;
        return reinterpret_cast<const UnkPlainKeys*>(
            (size + reinterpret_cast<u64>(Times())) & ~u64(3));
    }
};

template <class Curve>
static inline f32 SampleLinear(const Curve* curve, f32 time) {
    const auto* times = curve->Times();
    const u32 count = curve->count;
    const auto* keys = curve->Keys();

    const s32 last = count - 1;
    if (times[static_cast<u32>(last)] <= time)
        return keys->Value(last);
    if (times[0] >= time)
        return keys->Value(0);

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
    const f32 t = (time - start) / (end - start);
    return UnkLerp(keys->Value(previous), keys->Value(next), t);
}

static inline f32 SampleCurve(const UnkLinearCurve* curve, f32 time) {
    return SampleLinear(curve, time);
}

f32 fn_7100028a24(void* self, const f32* input, UnkLinearCurve* curve) {
    return SampleCurve(curve, *input);
}
