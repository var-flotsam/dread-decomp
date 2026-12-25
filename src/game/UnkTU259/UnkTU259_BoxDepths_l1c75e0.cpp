// Unit 259: projects the near and far corners of a box, seen along a direction from a point, and
// returns their depths mapped to [0, 1].
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector4D.h"
#include "game/UnkMat4f.h"
#include "game/UnkMatrixArg_l1d54e0.h"
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkVec4f {
    f32 x, y, z, w;
    UnkVec4f() {}
    UnkVec4f(const UnkVec4f& o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
};

UnkVec4f fn_7100078218(const UnkMat4f* m, const UnkVec4f* v);

struct UnkLight_l1d54e0;

struct UnkVec3_l1c75e0 {
    f32 x, y, z;
};

struct UnkDepthBox_l1c75e0 {
    u8 pad_0x0[0x24];
    UnkVec3_l1c75e0 center;  // 0x24
    UnkVec3_l1c75e0 extent;  // 0x30
    u8 pad_0x3c[0x7c - 0x3c];
    f32 field_0x7c;
    f32 field_0x80;
};

static inline UnkVec3_l1c75e0 Sub(const UnkVec3_l1c75e0& a, const base::math::Vector3& b) {
    return {a.x - b.x, a.y - b.y, a.z - b.z};
}

static inline f32 Dot(const UnkVec3_l1c75e0& a, const base::math::Vector3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

struct UnkPoint4_l1c75e0 : UnkVec4f {
    explicit UnkPoint4_l1c75e0(const UnkVec3_l1c75e0& point) {
        x = point.x;
        y = point.y;
        z = point.z;
        w = 1.0f;
    }
};

// The point in clip space, not yet divided by w.
static inline UnkVec4f Project(const UnkMat4f* viewProj, const UnkVec4f& point) {
    return fn_7100078218(viewProj, &point);
}

// Picks the corner the direction reaches last and the one it reaches first, from the corners' distances along it.
// Returns whether the direction starts past the first one, which is then left at zero.
static inline bool PickCorners(bool minBehind, f32 dMin, f32 dMax, const UnkVec3_l1c75e0& min,
                               const UnkVec3_l1c75e0& max, UnkVec3_l1c75e0* farPoint,
                               UnkVec3_l1c75e0* nearPoint) {
    if (minBehind) {
        *farPoint = max;
        return true;
    }
    if (dMax < 0.0f) {
        *farPoint = min;
        return true;
    }
    if (dMin < dMax) {
        *farPoint = max;
        *nearPoint = min;
        return false;
    }
    *farPoint = min;
    *nearPoint = max;
    return false;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71001c75e0(const UnkLight_l1d54e0* light, const base::math::Vector3* point,
                   const base::math::Vector3* dir, UnkMatrixArg_l1d54e0 matrix, f32* outNear, f32* outFar) {
    const auto* box = reinterpret_cast<const UnkDepthBox_l1c75e0*>(light);
    const UnkMat4f* viewProj = matrix.Get();
    const UnkVec3_l1c75e0 min = {box->center.x - box->extent.x, box->center.y - box->extent.y,
                                 box->center.z - box->extent.z};
    const UnkVec3_l1c75e0 max = {box->center.x + box->extent.x, box->center.y + box->extent.y,
                                 box->center.z + box->extent.z};

    const f32 dMin = Dot(Sub(min, *point), *dir);
    const f32 dMax = Dot(Sub(max, *point), *dir);

    const bool minBehind = dMin <= 0.0f;
    if (minBehind && dMax <= 0.0f) {
        *outFar = 0.0f;
        *outNear = 0.0f;
        return;
    }

    UnkVec3_l1c75e0 farPoint = {0.0f, 0.0f, 0.0f};
    UnkVec3_l1c75e0 nearPoint = {0.0f, 0.0f, 0.0f};
    const bool behind = PickCorners(minBehind, dMin, dMax, min, max, &farPoint, &nearPoint);

    const f32 offset = box->field_0x7c < box->field_0x80 ? box->field_0x80 : box->field_0x7c + 0.001f;
    const UnkVec3_l1c75e0 step = {dir->x * offset, dir->y * offset, dir->z * offset};
    nearPoint.x -= step.x;
    nearPoint.y -= step.y;
    nearPoint.z -= step.z;
    farPoint.x += step.x;
    farPoint.y += step.y;
    farPoint.z += step.z;

    UnkVec4f nearClip = Project(viewProj, UnkPoint4_l1c75e0(nearPoint));
    UnkVec4f farClip = Project(viewProj, UnkPoint4_l1c75e0(farPoint));

    const bool clipped = behind | (nearClip.w < 0.0f);
    fn_710007b568(reinterpret_cast<base::math::CVector4D*>(&nearClip), nearClip.w);
    fn_710007b568(reinterpret_cast<base::math::CVector4D*>(&farClip), farClip.w);

    *outNear = nearClip.z;
    *outFar = farClip.z * 0.5f + 0.5f;
    const f32 nearDepth = __builtin_fmaxf(*outNear * 0.5f + 0.5f, 0.0f);
    *outNear = clipped ? 0.0f : nearDepth;
    const f32 farDepth = *outFar > *outNear ? *outFar : *outNear;
    *outFar = farDepth < 1.0f ? farDepth : 1.0f;
}
