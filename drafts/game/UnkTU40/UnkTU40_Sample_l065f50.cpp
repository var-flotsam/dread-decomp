// Unit 40: samples a table of floats at a normalised position, optionally lerping between entries.
// Names and layouts are placeholders.
#include "types.h"

struct UnkFloatTable {
    f32* values;
    u32 count;
};

static inline f32 Lerp(f32 a, f32 b, f32 f) {
    return (1.0f - f) * a + f * b;
}

f32 fn_7100065f50(UnkFloatTable* table, f32 t, bool interpolate) {
    f32 result = 0.0f;
    u32 count = table->count;
    if (count == 0 || t < 0.0f || t > 1.0f) {
        return result;
    }
    f32 clamped = !(t >= 1.0f) ? t : 1.0f;
    clamped = t > 0.0f ? clamped : 0.0f;
    u32 last = count - 1;
    f32 pos = clamped * (f32)last;
    u32 index = (s32)(pos > 0.0f ? __builtin_floorf(pos) : __builtin_ceilf(pos));
    if (!interpolate) {
        return table->values[index];
    }
    result = table->values[index];
    if (index < last) {
        result = Lerp(result, table->values[index + 1], pos - (f32)index);
    }
    return result;
}
