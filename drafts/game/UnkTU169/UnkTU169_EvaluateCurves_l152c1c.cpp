// Unit 169: evaluates two hermite key curves at a time and stores both results.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkCurveKey {
    f32 time;
    f32 inTangent;
    f32 outTangent;
    f32 value;
};

struct UnkCurve {
    u32 count;
    u8 pad_0x4[8];
    f32 defaultValue;
    UnkCurveKey* keys;

    void Evaluate(f32 t, f32* out) const {
        if (count == 0 || keys == nullptr) {
            *out = defaultValue;
            return;
        }
        if (t <= keys[0].time) {
            *out = keys[0].value;
            return;
        }
        u32 hi = count - 1;
        const UnkCurveKey* next = &keys[hi];
        if (t >= next->time) {
            *out = keys[hi].value;
            return;
        }
        u32 lo = 0;
        const UnkCurveKey* prev = keys;
        while (lo != hi) {
            u32 mid = (hi + lo) >> 1;
            const UnkCurveKey* key = &keys[mid];
            if (t < key->time) {
                next = key;
                hi = mid;
            } else {
                lo = mid + 1;
                prev = key;
            }
        }
        f32 span = next->time - prev->time;
        f32 offset = t - prev->time;
        f32 u = offset / span;
        f32 um1 = u - 1.0f;
        f32 cubic = u * (u * ((prev->value - next->value) * (u + u - 3.0f)));
        *out = offset * um1 * (um1 * prev->outTangent + u * next->inTangent) + (prev->value + cubic);
    }
};

struct UnkCurvePair {
    f32 first;
    f32 second;
    UnkCurve curveA;
    UnkCurve curveB;
};

void fn_7100152c1c(UnkCurvePair* self, f32 t) {
    self->curveA.Evaluate(t, &self->first);
    self->curveB.Evaluate(t, &self->second);
}
