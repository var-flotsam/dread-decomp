// From unit 53 of tools/tu_map.py (0x7100075f78-0x71000769f0, no reflected class): the shaping of a
// curve parameter by a string of modifier letters, which the unit's other functions and dozens of
// callers apply to a 0..1 value. Each letter reshapes the value in turn ('2' squares it, 'i'
// inverts it, 'q' takes its root, 'R' and 'r' scale it by a random factor ...); some use the
// parameter itself as well. Letters without a meaning are skipped.
// Holds fn_7100076020 and fn_71000763c0 (a timed curve's step).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include <stdlib.h>

#include "game/UnkTU53.h"
#include "types.h"

// A random factor in 0..1.
static inline f32 Random01() {
    return (f32)((rand() & 0x7fff) * (1.0 / 32767.0));
}

// A random value between `lo` and `hi`.
static inline f32 RandomRange(f32 lo, f32 hi) {
    f32 r = Random01();
    return lo + (hi - lo) * r;
}

// `t` reshaped by each letter of `modifiers` in turn; at t = 1 a result within 1e-5 of 0 or 1 is
// snapped to it.
f32 fn_7100076020(f32 t, const char* modifiers) {
    f32 v = t;
    const char* p = modifiers;
    while (char c = *p++) {
        // The parameter's tent (0 at both ends, 1 in the middle) and its complement.
        f32 rest = 1.0f - t;
        f32 tent = t < 0.5f ? t + t : 2.0f - (t + t);
        switch (c) {
        case 'C':
            v = tent * (v + v) - tent;
            break;
        case 'I':
            v = rest * v;
            break;
        case 'O':
            v = tent * v;
            break;
        case 'P':
            v = rest * (v + v) - rest;
            break;
        case 'R':
            v = RandomRange(-v, v);
            break;
        case 'S': {
            f32 half = v * 0.5f;
            v = v < 0.5f ? sqrtf(half) : 1.0f - sqrtf(0.5f - half);
            break;
        }
        case 'a':
            v = v * v * (2.0f - v);
            break;
        case 'd':
            v = v < 0.1f ? 1.0f : v * 1.1f - 0.1f;
            break;
        case 'i':
            v = 1.0f - v;
            break;
        case 'o':
            v = v < 0.5f ? v + v : 2.0f - (v + v);
            break;
        case 'q':
            v = sqrtf(v);
            break;
        case 'r':
            v = RandomRange(0.0f, v);
            break;
        case 's':
            v = v < 0.5f ? 2.0f * v * v : 4.0f * v - 2.0f * v * v - 1.0f;
            break;
        case 'z':
            v = v + v - 1.0f;
            break;
        case '2':
            v = v * v;
            break;
        }
    }
    if (t == 1.0f) {
        if (v > -1e-5f && v < 1e-5f)
            v = 0.0f;
        else if (v > 0.99999f && v < 1.00001f)
            v = 1.0f;
    }
    return v;
}

#include "base/UnkTimedCurve.h"

inline f32 Clamp_l763c0(const f32& value, const f32& low, const f32& high) {
    if (value <= low)
        return low;
    return value >= high ? high : value;
}

// Advances the curve's time by `dt`, clamped to 0..duration, and returns its value there.
f32 fn_71000763c0(UnkTimedCurve* curve, f32 dt) {
    const f32 t = Clamp_l763c0(curve->time + dt, 0.0f, curve->duration);
    curve->time = t;
    if (t < curve->duration) {
        f32 u = t / curve->duration;
        if (curve->modifiers && *curve->modifiers)
            u = fn_7100076020(u, curve->modifiers);
        return curve->start + u * curve->delta;
    }
    return curve->end;
}

// ---- fn_7100075f78: setting a timed curve up ----

#include "base/global/CRntString.h"

// Sets the curve to run from `start` to `target` over `duration`, taking the modifier letters from
// `modifiers` when they differ, and works out the value it ends at.
void fn_7100075f78(f32 start, f32 target, f32 duration, UnkTimedCurve* curve,
                   const base::global::CRntString* modifiers) {
    // The modifier letters are the data of a string held at +0x18.
    auto* letters = reinterpret_cast<base::global::CRntString*>(&curve->modifiers);
    curve->field_0x4 = target;
    curve->start = start;
    curve->delta = target - start;
    curve->duration = duration;
    curve->time = 0.0f;
    if (CRntString_KeysDiffer(letters, modifiers))
        CRntString_Assign(letters, modifiers);
    if (curve->modifiers && *curve->modifiers) {
        f32 f = fn_7100076020(1.0f, curve->modifiers);
        curve->end = curve->start + f * curve->delta;
        return;
    }
    curve->end = curve->field_0x4;
}
