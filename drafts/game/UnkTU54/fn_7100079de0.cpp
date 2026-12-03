// Unit 54: the product of two quaternions (x, y, z, w), returned in s0..s3. Names and layouts are placeholders.
#include "types.h"

struct UnkQuatMulVal {
    f32 x, y, z, w;
};

// Not equivalent: this text's result differs from the original's. tools/equiv_test.py (RULES 10, 2026-12-03)
// verdict `fail`: on the inputs found for its mutants, the fourth float of the result (w, in s3) is not the
// original's. Do not promote it as it stands; first make w come out as the original computes it.
UnkQuatMulVal fn_7100079de0(const UnkQuatMulVal* a, const UnkQuatMulVal* b) {
    UnkQuatMulVal r;
    r.x = a->x * b->w + a->y * b->z - a->z * b->y + a->w * b->x;
    r.y = b->y * a->w + (b->w * a->y - b->z * a->x + a->z * b->x);
    r.z = b->z * a->w + (b->w * a->z + (a->x * b->y - a->y * b->x));
    r.w = b->w * a->w + (b->x * -a->x - a->y * b->y - b->z * a->z);
    return r;
}
