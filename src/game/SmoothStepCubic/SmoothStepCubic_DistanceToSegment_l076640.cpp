// Unit 53 (SmoothStepCubic): squared distance from a point to the segment a-b; optionally returns the closest
// point and the segment parameter (0 at a, 1 at b).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVectorOps.h"
#include "game/UnkTU108.h"
#include "game/UnkTU53.h"
#include "types.h"

using base::math::CVector3D;

struct UnkPlane_l076640 {
    CVector3D normal;
    f32 d;
};

// Copies a point component by component.
inline void CopyPoint_l076640(CVector3D& dst, const CVector3D& src) {
    dst.x = src.x;
    dst.y = src.y;
    dst.z = src.z;
}

// A vector scaled, the factor first.
inline CVector3D Scaled_l076640(f32 s, const CVector3D& v) {
    return CVector3D{s * v.x, s * v.y, s * v.z};
}

f32 fn_7100076640(const UnkVec3_71001262e0* a, const UnkVec3_71001262e0* b, const UnkVec3_71001262e0* p,
                  UnkVec3_71001262e0* closest, f32* t) {
    using namespace base::math;
    const CVector3D& start = *reinterpret_cast<const CVector3D*>(a);
    const CVector3D& end = *reinterpret_cast<const CVector3D*>(b);
    const CVector3D& point = *reinterpret_cast<const CVector3D*>(p);
    CVector3D* outPoint = reinterpret_cast<CVector3D*>(closest);

    CVector3D dir = end - start;
    f32 lengthSq = LengthSq(dir);
    if (lengthSq == 0.0f) {
        if (outPoint)
            CopyPoint_l076640(*outPoint, start);
        if (t)
            *t = 0.0f;
        return LengthSq(point - start);
    }

    UnkPlane_l076640 plane;
    plane.normal = dir;
    plane.d = -Dot(point, plane.normal);
    f32 side = fn_7100110ca8(reinterpret_cast<char*>(const_cast<UnkVec3_71001262e0*>(a)),
                             reinterpret_cast<char*>(&plane));
    if (side >= 0.0f) {
        if (outPoint)
            CopyPoint_l076640(*outPoint, start);
        if (t)
            *t = 0.0f;
        return LengthSq(point - start);
    }
    f32 along = -side;
    if (lengthSq < along) {
        if (outPoint)
            CopyPoint_l076640(*outPoint, end);
        if (t)
            *t = 1.0f;
        return LengthSq(point - end);
    }
    f32 s = along / lengthSq;
    CVector3D hit = Scaled_l076640(s, plane.normal) + start;
    if (outPoint)
        *outPoint = hit;
    if (t)
        *t = s;
    return LengthSq(point - hit);
}
