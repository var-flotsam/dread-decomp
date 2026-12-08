// UnkTU34: evaluates a per-segment mode curve (step, linear or cubic Hermite) with u16 key times and
// u16 quantised values and tangents. Names and layouts are placeholders.
#include "types.h"

struct UnkQuantKey {
    u16 value;
    u16 tangent;
};

struct UnkQuantKeys {
    f32 scale;
    f32 offset;

    // The quantised keys follow this header.
    const UnkQuantKey* Data() const { return (const UnkQuantKey*)(this + 1); }
    f32 Value(s32 i) const { return offset + scale * (Data()[i].value * (1.0f / 65535.0f)); }
    f32 Tangent(s32 i) const { return Data()[i].tangent * (64.0f / 65535.0f) - 32.0f; }
};

struct UnkModeCurve16q {
    u16 field_0x0;
    u16 count;
    u8 modes[1];

    const u16* Times() const { return (const u16*)(((u64)(modes + count) + 1) & ~(u64)1); }
    const UnkQuantKeys* Keys() const {
        return (const UnkQuantKeys*)(((u64)(Times() + count) + 3) & ~(u64)3);
    }
};

f32 fn_71000280e0(const UnkModeCurve16q* curve, f32 t) {
    s32 n = curve->count;
    const u16* times = curve->Times();
    s32 idx = n - 1;
    const UnkQuantKeys* keys = curve->Keys();

    if (!(times[(u32)idx] <= t)) {
        if (times[0] >= t)
            return keys->Value(0);

        s32 lo = 0;
        s32 hi = n;
        while (lo < hi) {
            s32 mid = (hi + lo) / 2;
            if (times[(u32)mid] > t)
                hi = mid;
            else
                lo = mid + 1;
        }
        idx = hi - 1;

        u8 mode = curve->modes[idx];
        if (mode != 2) {
            f32 t0 = times[(u32)idx];
            f32 t1 = times[(u32)hi];
            f32 d = t - t0;
            f32 u = d / (t1 - t0);
            if (mode == 0)
                return (1.0f - u) * keys->Value(idx) + u * keys->Value(hi);

            f32 v0 = keys->Value(idx);
            f32 v1 = keys->Value(hi);
            f32 m0 = keys->Tangent(idx);
            f32 m1 = keys->Tangent(hi);
            f32 um = u - 1.0f;
            return d * um * (um * m0 + u * m1) + (v0 + u * (u * ((u + u - 3.0f) * (v0 - v1))));
        }
    }
    return keys->Value(idx);
}
