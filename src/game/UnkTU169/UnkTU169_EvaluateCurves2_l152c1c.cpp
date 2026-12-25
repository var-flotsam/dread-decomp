// Unit 169: evaluates two curves (sorted keys, Hermite between them) at a time and stores both results.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkCurveKey_l152c1c {
    f32 time;
    f32 inTangent;
    f32 outTangent;
    f32 value;
};

// The cubic between two keys at `t`.
inline f32 InterpolateKeys(const UnkCurveKey_l152c1c& prev, const UnkCurveKey_l152c1c& next, f32 t) {
    f32 offset = t - prev.time;
    f32 u = offset / (next.time - prev.time);
    f32 um1 = u - 1.0f;
    f32 cubic = u * (u * ((prev.value - next.value) * (u + u - 3.0f)));
    f32 value = prev.value + cubic;
    return offset * um1 * (um1 * prev.outTangent + u * next.inTangent) + value;
}

struct UnkCurve_l152c1c {
    u32 count;
    u8 pad_0x4[8];
    f32 defaultValue;
    f32* data;  // four values a key

    const UnkCurveKey_l152c1c* Keys() const { return reinterpret_cast<const UnkCurveKey_l152c1c*>(data); }

    // Finds the two keys around `t`, which is after the first key and before the last one.
    void EvaluateBetween(u32 last, const UnkCurveKey_l152c1c* last_key, f32 t, f32& out) const {
        const UnkCurveKey_l152c1c* keys = Keys();
        u32 lo = 0;
        u32 hi = last;
        const UnkCurveKey_l152c1c* next = last_key;
        const UnkCurveKey_l152c1c* prev = keys;
        while (lo != hi) {
            u32 mid = (lo + hi) / 2;
            const UnkCurveKey_l152c1c* key = &keys[mid];
            if (key->time > t) {
                hi = mid;
                next = key;
            } else {
                lo = mid + 1;
                prev = key;
            }
        }
        out = InterpolateKeys(*prev, *next, t);
    }

    void Evaluate(f32 t, f32& out) const {
        if (count == 0 || data == nullptr) {
            out = defaultValue;
            return;
        }
        if (data[0] >= t) {
            out = data[3];
            return;
        }
        u32 last = count - 1;
        const UnkCurveKey_l152c1c* last_key = &Keys()[last];
        if (last_key->time <= t) {
            out = Keys()[last].value;
            return;
        }
        EvaluateBetween(last, last_key, t, out);
    }
};

struct UnkVec2_710016d7c8;

struct UnkCurves2_l152c1c {
    f32 values[2];
    UnkCurve_l152c1c curves[2];
};

void fn_7100152c1c(UnkVec2_710016d7c8* out, f32 t) {
    UnkCurves2_l152c1c* self = reinterpret_cast<UnkCurves2_l152c1c*>(out);
    self->curves[0].Evaluate(t, self->values[0]);
    self->curves[1].Evaluate(t, self->values[1]);
}
