// base::reflection unit: the view matrix of an eye looking at a target with an up direction (the
// rotation onto the side, up and backward axes times the translation by minus the eye).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "types.h"

struct UnkVec3_197 {
    f32 x, y, z;
};

// The matrix as the callers have it (src/base/UnkUnit197/UnkUnit197.cpp).
struct UnkMatrix44_197 {
    f32 m[16];

    UnkMatrix44_197& operator=(const UnkMatrix44_197& other) {
        for (u32 i = 0; i < 16; ++i)
            m[i] = other.m[i];
        return *this;
    }
};

// The product (fn_71000127c8), returned as the callers' matrix type.
using UnkMatrixProductFn_l0797b4 = UnkMatrix44_197 (*)(const base::math::Matrix44&, const base::math::Matrix44&);

static inline base::math::Matrix44 Zero() {
    base::math::Matrix44 m;
    for (int i = 0; i < 16; i++) m.m[i] = 0.0f;
    m.m[15] = 1.0f;
    return m;
}

static inline base::math::Matrix44 Translation(f32 x, f32 y, f32 z) {
    base::math::Matrix44 m = Zero();
    m.m[10] = 1.0f;
    m.m[5] = 1.0f;
    m.m[0] = 1.0f;
    m.m[3] = x;
    m.m[7] = y;
    m.m[11] = z;
    return m;
}

UnkMatrix44_197 fn_71000797b4(const UnkVec3_197* eye, const UnkVec3_197* target, const UnkVec3_197* up) {
    base::math::Matrix44 rot = Zero();

    // Towards the target.
    f32 fx = target->x - eye->x;
    f32 fy = target->y - eye->y;
    f32 fz = target->z - eye->z;
    f32 inv_f = 1.0f / (__builtin_sqrtf(fx * fx + fy * fy + fz * fz) + 0.0001f);
    fx *= inv_f;
    fy *= inv_f;
    fz *= inv_f;

    // To the side: forward x up.
    f32 sx = up->z * fy - up->y * fz;
    f32 sy = fz * up->x - up->z * fx;
    f32 sz = up->y * fx - fy * up->x;
    f32 inv_s = 1.0f / (__builtin_sqrtf(sx * sx + sy * sy + sz * sz) + 0.0001f);
    sx *= inv_s;
    sy *= inv_s;
    sz *= inv_s;

    // Up: side x forward.
    f32 ux = fz * sy - fy * sz;
    f32 uy = fx * sz - fz * sx;
    f32 uz = fy * sx - fx * sy;
    f32 inv_u = 1.0f / (__builtin_sqrtf(ux * ux + uy * uy + uz * uz) + 0.0001f);

    ux = inv_u * ux;
    uy = inv_u * uy;
    uz = inv_u * uz;

    rot.m[0] = sx;
    rot.m[4] = ux;
    rot.m[8] = -fx;
    rot.m[1] = sy;
    rot.m[5] = uy;
    rot.m[9] = -fy;
    rot.m[2] = sz;
    rot.m[6] = uz;
    rot.m[10] = -fz;

    UnkMatrixProductFn_l0797b4 product = reinterpret_cast<UnkMatrixProductFn_l0797b4>(&fn_71000127c8);
    return product(rot, Translation(-eye->x, -eye->y, -eye->z));
}
