// base::global::CLut's unit: samples a table of floats at a position from 0 to 1, optionally interpolating between
// two entries; 0 for an empty table or a position outside the range.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkFloatTable {
    f32* values;
    u32 count;
};

static inline f32 Clamp01(f32 t) {
    return t <= 0.0f ? 0.0f : t >= 1.0f ? 1.0f : t;
}

static inline f32 Truncate(f32 v) {
    return v > 0.0f ? __builtin_floorf(v) : __builtin_ceilf(v);
}

static inline f32 Lerp(f32 from, f32 to, f32 fraction) {
    return (1.0f - fraction) * from + fraction * to;
}

f32 fn_7100065f50(UnkFloatTable* table, f32 t, bool interpolate) {
    if (table->count == 0)
        return 0.0f;
    if (t < 0.0f || t > 1.0f)
        return 0.0f;

    const f32 position = Clamp01(t) * (f32)(table->count - 1);
    const u32 index = (s32)Truncate(position);
    if (interpolate) {
        if (index < table->count - 1)
            return Lerp(table->values[index], table->values[index + 1], position - (f32)index);
        return table->values[index];
    }
    return table->values[index];
}
