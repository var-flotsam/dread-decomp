// Unit 34 of tools/tu_map.py (keyed float curves): samples a curve of f32 times and f32 values
// without interpolation: the value of the last key not after the time, or the first key's value
// before it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkLinearCurve.h"
#include "types.h"

struct UnkPlainKeys {
    f32 values[1];

    f32 Value(s32 i) const { return values[i]; }
};

static inline f32 SampleStep(const UnkLinearCurve* curve, f32 time) {
    const f32* times = curve->Times();
    const u32 count = curve->count;
    const UnkPlainKeys* keys = curve->Keys();

    s64 index;
    const s32 last = count - 1;
    if (times[static_cast<u32>(last)] <= time) {
        index = last;
    } else if (times[0] >= time) {
        index = 0;
    } else {
        // The first key after `time`.
        s32 next = count;
        s32 first = 0;
        while (first < next) {
            const s32 middle = (next + first) / 2;
            if (times[static_cast<u32>(middle)] > time)
                next = middle;
            else
                first = middle + 1;
        }
        index = next - 1;
    }
    return keys->values[index];
}

static inline f32 SampleCurve(const UnkLinearCurve* curve, f32 time) {
    return SampleStep(curve, time);
}

f32 fn_710002895c(void* self, const f32* input, UnkLinearCurve* curve) {
    return SampleCurve(curve, *input);
}
