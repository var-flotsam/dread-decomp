// Unit 178: builds a 2x4 rotation/scale matrix from an angle, a translation pair and a scale pair.
// Names and layouts are placeholders.
#include <math.h>

#include "types.h"

struct UnkPair32 {
    u32 a, b;
};

struct UnkScale2 {
    f32 x, y;
};

struct UnkRotScaleRows {
    f32 r0x, r0y;
    u32 r0t, r0w;
    f32 r1x, r1y;
    u32 r1t, r1w;
};

void fn_710015c020(UnkRotScaleRows* out, f32 angle, const UnkPair32* trans, const UnkScale2* scale) {
    f32 sx = scale->x;
    f32 sy = scale->y;
    u32 t0 = trans->a;
    u32 t1 = trans->b;
    f32 c = cosf(angle);
    f32 s = sinf(angle);
    out->r0x = sx * c;
    out->r0y = sx * s;
    out->r0t = t0;
    out->r0w = 0;
    out->r1x = -s * sy;
    out->r1y = sy * c;
    out->r1t = t1;
    out->r1w = 0;
}
