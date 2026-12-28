// Unit 53 (SmoothStepCubic): projects a point onto a plane through a second point, along a direction
// (given, or from a third point towards it); returns the squared miss.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVectorOps.h"
#include "game/UnkTU108.h"
#include "game/UnkTU53.h"
#include "types.h"

struct UnkPlane_l0764d0 {
    base::math::CVector3D normal{};
    f32 d;
};

f32 fn_71000764d0(const UnkPoint3f* from, const UnkPoint3f* to, const UnkPoint3f* planePoint, UnkPoint3f* outHit,
                  const UnkPoint3f* givenDir, f32* outDist) {
    using namespace base::math;
    UnkPlane_l0764d0 plane;
    const CVector3D& start = *reinterpret_cast<const CVector3D*>(from);
    if (givenDir)
        plane.normal = -*reinterpret_cast<const CVector3D*>(givenDir);
    else
        plane.normal = Normalized(start - *reinterpret_cast<const CVector3D*>(to));
    const CVector3D& point = *reinterpret_cast<const CVector3D*>(planePoint);
    plane.d = -Dot(point, plane.normal);
    f32 t = -fn_7100110ca8(reinterpret_cast<char*>(const_cast<UnkPoint3f*>(from)), reinterpret_cast<char*>(&plane));
    if (outDist)
        *outDist = t;
    CVector3D hit = plane.normal * t + start;
    if (outHit)
        *reinterpret_cast<CVector3D*>(outHit) = hit;
    return LengthSq(point - hit);
}
