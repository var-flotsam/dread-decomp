// build-flags: debug-info
// Translation unit 209 of data/tu_map.csv (0x710016e03c-0x710016e75c, no class hint): a spawn volume
// with a transform matrix at +0x1c, a size at +0x68, its shape at +0x8c (0 a point, 1 a disc in
// the x-z plane spread along y, 2 a sphere, 3 a cube; anything else a box) and the inner radius as
// a fraction at +0x90.
// Holds fn_710016e468 (a random point in the volume).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include <stdlib.h>

#include <algorithm>
#include "game/UnkMat4f.h"
#include "game/UnkSpawnVolume.h"

#include "game/UnkTU54.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "types.h"

static_assert(__builtin_offsetof(UnkSpawnVolume, shape) == 0x8c, "UnkSpawnVolume placeholder layout");

// A random value in [0, 1].
static inline f32 RandUnit() {
    return (f32)((rand() & 0x7fff) * (1.0 / 32767.0));
}

// The component-wise product.
static inline base::math::Vector3 operator*(const base::math::Vector3& a, const base::math::Vector3& b) {
    return base::math::Vector3(a.x * b.x, a.y * b.y, a.z * b.z);
}

// A random direction for the volume's shape: scaled to the cube's or the sphere's surface, or in the x-z plane
// to the disc's edge; any other shape takes the point in the box as it is.
static inline base::math::Vector3 RandomDirection_l16e468(const UnkSpawnVolume* self) {
    f32 x = RandUnit() * 2.0f - 1.0f;
    f32 y = RandUnit() * 2.0f - 1.0f;
    f32 z = RandUnit() * 2.0f - 1.0f;
    base::math::Vector3 d(x, y, z);
    if (self->shape == 3) {
        f32 hi = std::max(std::max(d.x, d.y), d.z);
        f32 lo = std::min(std::min(d.x, d.y), d.z);
        f32 m = std::max(-lo, hi);
        if (m > 0.0f)
            d = d * (1.0f / m);
        else
            d = base::math::Vector3(0.0f, 0.0f, 1.0f);
    } else if (self->shape == 2) {
        d = Normalized(d);
    } else if (self->shape == 1) {
        f32 len = sqrtf(d.x * d.x + d.z * d.z);
        if (len != 0.0f) {
            d.x = d.x / len;
            d.z = d.z / len;
        }
    }
    return d;
}

// A random point in the volume, transformed by its matrix (its scale applied twice: once through
// fn_7100076cec, once through the matrix).
base::math::Vector3 fn_710016e468(const UnkSpawnVolume* self) {
    base::math::Vector3 v;
    if (self->shape == 0) {
        v = base::math::Vector3(0.0f, 0.0f, 0.0f);
    } else {
        base::math::Vector3 d = RandomDirection_l16e468(self);
        f32 inner = self->inner * self->inner;
        f32 t = RandUnit();
        f32 r = sqrtf(inner + (1.0f - inner) * t);
        v.x = d.x * r;
        v.y = d.y * r;
        v.z = d.z * r;
    }
    const UnkMat4f* matrix = &self->matrix;
    base::math::Vector3 p = base::math::Vector3(v.x * self->size[0], v.y * self->size[1], v.z * self->size[2]) *
                            fn_7100076cec(reinterpret_cast<Transform*>(const_cast<UnkMat4f*>(matrix)));
    return TransformPointByMatrixWithPerspectiveDivide(matrix, &p);
}
