// Unit 54: the product of two quaternions.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkQuatMulVal {
    f32 x, y, z, w;
};

UnkQuatMulVal fn_7100079de0(const UnkQuatMulVal* a, const UnkQuatMulVal* b) {
    UnkQuatMulVal r;
    r.x = a->x * b->w + a->y * b->z - a->z * b->y + a->w * b->x;
    r.y = -a->x * b->z + a->y * b->w + a->z * b->x + a->w * b->y;
    r.z = a->x * b->y - a->y * b->x + a->z * b->w + a->w * b->z;
    r.w = -a->x * b->x - a->y * b->y - a->z * b->z + a->w * b->w;
    return r;
}
