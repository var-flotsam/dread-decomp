// Unit 34: evaluates a cubic Hermite curve stored as u8 key times followed by (value, tangent) pairs.
// Names and layouts are placeholders.
#include "types.h"

struct UnkHermiteCurveU8 {
    u16 field_0x0;
    u16 count;
    u8 times[1];
};

struct UnkHermiteKeyU8 {
    f32 value;
    f32 tangent;
};

f32 fn_7100027d08(f32 t, const UnkHermiteCurveU8* curve) {
    u64 count = curve->count;
    const u8* times = curve->times;
    const UnkHermiteKeyU8* keys =
        (const UnkHermiteKeyU8*)(((u64)(times + count) + 3) & ~(u64)3);

    u64 last = count - 1;
    f32 lastTime = times[(u32)last];
    if (lastTime <= t)
        return keys[last].value;
    f32 firstTime = times[0];
    if (firstTime >= t)
        return keys[0].value;

    u32 i0 = last;
    u32 i1 = 0;
    f32 t0, t1;
    if (count != 0) {
        s32 lo = 0;
        s32 hi = count;
        do {
            u32 mid = (hi + lo) / 2;
            if (times[mid] > t) {
                hi = mid;
            } else {
                lo = mid + 1;
            }
        } while (lo < hi);
        i0 = hi - 1;
        i1 = hi;
        t0 = times[i0];
        t1 = times[i1];
    } else {
        t1 = firstTime;
        t0 = lastTime;
    }
    f32 dt = t - t0;
    f32 s = dt / (t1 - t0);
    f32 a = s - 1.0f;
    f32 v0 = keys[(s32)i0].value;
    f32 hermite = s * (s * ((s + s - 3.0f) * (v0 - keys[(s32)i1].value)));
    return dt * a * (a * keys[(s32)i0].tangent + s * keys[(s32)i1].tangent) + (v0 + hermite);
}
