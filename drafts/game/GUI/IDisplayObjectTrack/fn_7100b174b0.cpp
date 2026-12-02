// GUI::IDisplayObjectTrack unit: evaluates a keyframe track value between key i and i + 1 (step, linear or cubic).
// Names and layouts are placeholders.
#include "types.h"

struct UnkKey174b0 {
    u32 field_0x0;
    f32 value;  // 0x4
};

struct UnkKeyArray174b0 {
    UnkKey174b0* data;
    u32 count;  // 0x8
};

f32 fn_7100b174b0(u32 mode, UnkKeyArray174b0* keys, u32 index, bool wrap, f32 t) {
    switch (mode) {
    case 1: {
        f32 inv = 1.0f - t;
        f32 a = keys->data[index].value;
        f32 b = keys->data[index + 1].value;
        return inv * a + b * t;
    }
    case 3: {
        f32 p2 = keys->data[index + 1].value;
        f32 p1 = keys->data[index].value;
        f32 d = p2 - p1;
        f32 p0;
        s32 prev = index - 1;
        if (prev >= 0) {
            p0 = keys->data[(u32)prev].value;
        } else if (wrap) {
            p0 = keys->data[keys->count - 1].value;
        } else {
            p0 = p1 - (d + d);
        }
        f32 p3;
        if (index + 2 < keys->count) {
            p3 = keys->data[index + 2].value;
        } else if (wrap) {
            p3 = keys->data[0].value;
        } else {
            p3 = p1 + (d + d);
        }
        f32 t2 = t * t;
        f32 t3 = t2 * t;
        f32 a = (p1 + p1) + (p2 - p0) * t;
        f32 b = (p0 + p0) + p1 * -5.0f;
        b = p2 * 4.0f + b;
        b -= p3;
        a += t2 * b;
        f32 c = p1 * 3.0f - p0;
        c -= p2 * 3.0f;
        c += p3;
        return (t3 * c + a) * 0.5f;
    }
    }
    return keys->data[index].value;
}
