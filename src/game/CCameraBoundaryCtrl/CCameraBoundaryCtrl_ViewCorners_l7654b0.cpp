// CCameraBoundaryCtrl unit: the four corners of the view a camera at `pos` looking along `dir` with the given
// field of view has where it meets the plane through `plane`, optionally inset by a margin. Flat views look
// straight down the z axis.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/Vector3.h"
#include "base/tunable/CTunable.h"
#include "game/UnkTU311.h"
#include "game/UnkVec2f_A5.h"
#include "game/UnkVec3fOps.h"
#include "types.h"

using base::math::Vector3;

struct UnkPoint3f;
namespace base::math {
struct CVector3D;
}  // namespace base::math

f32 fn_71000764a0(const UnkPoint3f* from, const UnkPoint3f* to, const UnkPoint3f* planePoint, UnkPoint3f* outHit,
                  const UnkPoint3f* normal, f32* outT);
u32 fn_7100110cd4(const base::math::CVector3D* a, const base::math::CVector3D* b,
                  const base::math::CVector3D* planePoint, const base::math::CVector3D* normal,
                  base::math::CVector3D* out);

// The plane's normal.
__attribute__((visibility("hidden"))) extern const base::math::CVector3D g_unk_710164aa78;

inline f32 ToRadians_l7654b0(f32 degrees) {
    return degrees * 3.141592653589793 / 180.0;
}

inline f32 ToDegrees_l7654b0(f32 radians) {
    return radians * 180.0f / 3.141592653589793;
}

inline f32 Max_l7654b0(f32 a, f32 b) {
    return a > b ? a : b;
}

inline f32 Min_l7654b0(f32 a, f32 b) {
    return a < b ? a : b;
}

// Half the width and height of what the view covers at `distance`, less the margin.
inline UnkVec2f_A5 ViewHalfSize_l7654b0(f32 distance, f32 halfFov, UnkVec2f_A5 margin) {
    const f32 halfWidth = tanf(halfFov) * distance - margin.x;
    const f32 aspect = fn_7100132fa0();
    const f32 halfHeight =
        distance * tanf(ToRadians_l7654b0(fn_7100217ee0(ToDegrees_l7654b0(halfFov), aspect))) - margin.y;
    return UnkVec2f_A5(halfWidth, halfHeight);
}

inline void SetCorners_l7654b0(const Vector3& center, const Vector3& across, const Vector3& along, Vector3* c0,
                               Vector3* c1, Vector3* c2, Vector3* c3) {
    *c0 = center + across + along;
    *c1 = center - across + along;
    *c2 = center + across - along;
    *c3 = center - across - along;
}

// Intersects the segment from `pos` to `point` with the plane.
inline void OntoPlane_l7654b0(const Vector3* pos, const Vector3* point, const Vector3* plane, Vector3* out) {
    fn_7100110cd4(reinterpret_cast<const base::math::CVector3D*>(pos),
                  reinterpret_cast<const base::math::CVector3D*>(point),
                  reinterpret_cast<const base::math::CVector3D*>(plane), &g_unk_710164aa78,
                  reinterpret_cast<base::math::CVector3D*>(out));
}

void fn_71007654b0(const Vector3* pos, f32 fov, const Vector3* dir, const Vector3* plane, Vector3* c0, Vector3* c1,
                   Vector3* c2, Vector3* c3, bool flat, bool inset) {
    const UnkVec2f_A5 margin = inset ? UnkVec2f_A5(40.0f, 24.0f) : UnkVec2f_A5(0.0f, 0.0f);
    const f32 halfFov = ToRadians_l7654b0(fov) * 0.5f;

    if (flat) {
        const Vector3 center(pos->x, pos->y, plane->z);
        const f32 distance = pos->z - center.z;
        const UnkVec2f_A5 half = ViewHalfSize_l7654b0(distance, halfFov, margin);
        SetCorners_l7654b0(center, Vector3(1.0f, 0.0f, 0.0f) * half.x, Vector3(0.0f, 1.0f, 0.0f) * half.y, c0, c1, c2,
                           c3);
        return;
    }

    Vector3 hit(0.0f, 0.0f, 0.0f);
    Vector3 point = *dir * 500.0f + *pos;
    fn_71000764a0(reinterpret_cast<const UnkPoint3f*>(pos), reinterpret_cast<const UnkPoint3f*>(&point),
                  reinterpret_cast<const UnkPoint3f*>(plane), reinterpret_cast<UnkPoint3f*>(&hit), nullptr, nullptr);
    const f32 distance = Distance(hit, *pos);
    const Vector3 forward = *dir;
    const Vector3 right = Cross(forward, Vector3(0.0f, 1.0f, 0.0f));
    const Vector3 up = Cross(right, forward);
    const UnkVec2f_A5 half = ViewHalfSize_l7654b0(distance, halfFov, margin);
    SetCorners_l7654b0(hit, right * half.x, up * half.y, c0, c1, c2, c3);

    // Moves each corner to where the ray from `pos` through it crosses the plane.
    point = *c0 + (*c0 - *pos);
    OntoPlane_l7654b0(pos, &point, plane, c0);
    point = *c1 + (*c1 - *pos);
    OntoPlane_l7654b0(pos, &point, plane, c1);
    point = *c2 + (*c2 - *pos);
    OntoPlane_l7654b0(pos, &point, plane, c2);
    point = *c3 + (*c3 - *pos);
    OntoPlane_l7654b0(pos, &point, plane, c3);

    c0->y = c1->y = Max_l7654b0(c0->y, c1->y);
    c2->y = c3->y = Min_l7654b0(c2->y, c3->y);
    c0->x = c2->x = Max_l7654b0(c0->x, c2->x);
    c1->x = c3->x = Max_l7654b0(c1->x, c3->x);
}
