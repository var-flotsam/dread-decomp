// Unit 178: builds the two rows of a 2D transform from an angle, a translation and a scale.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "types.h"

struct UnkPair32_710015c020 {
    u32 x, y;
};

struct UnkScale2_710015c020 {
    f32 x, y;
};

struct UnkTransform2D_710015c020 {
    f32 r0x, r0y;
    u32 r0t, r0w;
    f32 r1x, r1y;
    u32 r1t, r1w;
};

// CLEANUP(steering): barrier: keeps the fneg of the sine apart from the multiply (no fnmul)
// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_710015c020(UnkTransform2D_710015c020* out, f32 angle,
                   const UnkPair32_710015c020* translation, const UnkScale2_710015c020* scale) {
    const f32 sx = scale->x;
    const f32 sy = scale->y;
    const u32 tx = translation->x;
    const u32 ty = translation->y;
    const f32 c = cosf(angle);
    const f32 s = sinf(angle);
    f32 minusS = -s;
    // Keeps the negation a separate instruction.
#if defined(__aarch64__)
    asm("" : "+w"(minusS));
#endif
    out->r0x = sx * c;
    out->r0y = sx * s;
    out->r0t = tx;
    out->r0w = 0;
    out->r1x = sy * minusS;
    out->r1y = sy * c;
    out->r1t = ty;
    out->r1w = 0;
}
