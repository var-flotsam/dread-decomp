// UnkTU34: evaluates a compressed cubic Hermite curve (u8 key times, u16 quantised values and tangents).
// Names and layouts are placeholders.
#include "types.h"

struct UnkQuantKey {
    u16 value;
    u16 tangent;
};

struct UnkQuantKeys {
    f32 scale;
    f32 offset;
    UnkQuantKey keys[1];

    f32 Value(s32 i) const { return offset + scale * (keys[i].value * (1.0f / 65535.0f)); }
    f32 Tangent(s32 i) const { return keys[i].tangent * (64.0f / 65535.0f) - 32.0f; }
};

struct UnkHermiteCurve8 {
    u16 field_0x0;
    u16 count;
    u8 times[1];

    const UnkQuantKeys* Keys() const {
        return (const UnkQuantKeys*)(((u64)(times + count) + 3) & ~(u64)3);
    }
};

f32 fn_7100027e10(const UnkHermiteCurve8* curve, f32 t) {
    const u8* times = curve->times;
    u32 n = curve->count;
    s32 last = n - 1;
    const UnkQuantKeys* keys = curve->Keys();

    s32 i;
    if (times[(u32)last] <= t) {
        i = last;
    } else if (times[0] >= t) {
        i = 0;
    } else {
        s32 lo = 0;
        s32 hi = n;
        while (lo < hi) {
            s32 mid = (hi + lo) / 2;
            if (times[(u32)mid] > t)
                hi = mid;
            else
                lo = mid + 1;
        }
        s32 prev = hi - 1;
        f32 t0 = times[(u32)prev];
        f32 t1 = times[(u32)hi];

        f32 d = t - t0;
        f32 u = d / (t1 - t0);
        f32 v0 = keys->Value(prev);
        f32 v1 = keys->Value(hi);
        f32 m0 = keys->Tangent(prev);
        f32 m1 = keys->Tangent(hi);
        f32 um = u - 1.0f;
        return d * um * (um * m0 + u * m1) + (v0 + u * (u * ((u + u - 3.0f) * (v0 - v1))));
    }
    return keys->Value(i);
}
