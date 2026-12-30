// Unit 259: the range of depths a cone of light covers, seen along a direction from a point: the cone's tip, two
// points of its far rim and the point its range reaches along the direction are measured, and the nearest and the
// farthest of those in front are projected and mapped to [0, 1].
#include <math.h>

#include "base/math/CVector4D.h"
#include "base/math/Vector3.h"
#include "game/UnkMat4f.h"
#include "game/UnkMatrixArg_l1d54e0.h"
#include "game/UnkVec3fOps.h"
#include "types.h"

using base::math::Vector3;

struct UnkVec4f {
    f32 x, y, z, w;
    UnkVec4f() {}
    UnkVec4f(const UnkVec4f& o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
};

UnkVec4f fn_7100078218(const UnkMat4f* m, const UnkVec4f* v);

struct UnkLight_l1d54e0;

struct UnkConeLight_l1c6fa0 {
    u8 pad_0x0[0x24];
    Vector3 position;   // 0x24
    Vector3 direction;  // 0x30
    u8 pad_0x3c[0x7c - 0x3c];
    f32 field_0x7c;
    f32 field_0x80;
    f32 field_0x84;
    f32 field_0x88;
    f32 field_0x8c;
    f32 field_0x90;

    f32 Range() const { return field_0x7c < field_0x80 ? field_0x80 : field_0x7c + 0.001f; }
    f32 Angle() const { return field_0x84 < field_0x88 ? field_0x88 : field_0x84 + 0.001f; }
    f32 Limit() const { return field_0x8c > field_0x90 ? field_0x90 : field_0x8c; }
};

static inline f32 ToRadians(f32 degrees) {
    return degrees * 3.141592653589793 / 180.0;
}

struct UnkPoint4_l1c6fa0 : UnkVec4f {
    explicit UnkPoint4_l1c6fa0(const Vector3& point) {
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

void fn_71001c6fa0(const UnkLight_l1d54e0* light, const Vector3& eye, const Vector3& dir,
                   UnkMatrixArg_l1d54e0 matrix, f32* outNear, f32* outFar) {
    const auto* cone = reinterpret_cast<const UnkConeLight_l1c6fa0*>(light);
    const UnkMat4f* viewProj = matrix.Get();

    const bool facesBack = Dot(cone->direction, dir) <= 0.0f;
    const f32 range = cone->Range();
    const Vector3 rimCenter = cone->position + cone->direction * range * cone->Limit();
    const Vector3 along = !facesBack ? cone->position + dir * range : cone->position - dir * range;

    const f32 sine = sinf(ToRadians(cone->Angle()));
    const f32 rimRadius = cone->Range() * sine;
    const Vector3 side = Cross(Cross(dir, cone->direction), cone->direction) * rimRadius;
    const Vector3 rimB = rimCenter - side;
    const Vector3 rimA = rimCenter + side;
    const Vector3 toAlong = along - eye;
    const bool alongInRange = Dot(toAlong, cone->direction) <= cone->Limit();
    const f32 rimDepthB = Dot(rimB - eye, dir);
    const f32 rimDepthA = Dot(rimA - eye, dir);
    const f32 tipDepth = Dot(cone->position - eye, dir);
    const f32 alongDepth = Dot(toAlong, dir);

    const f32 rimDistanceA = Length(dir * rimDepthA);
    const f32 rimDistanceB = Length(dir * rimDepthB);
    const f32 tipDistance = Length(dir * tipDepth);
    const f32 alongDistance = Length(dir * alongDepth);

    Vector3 points[4] = {Vector3(0.0f, 0.0f, 0.0f), Vector3(0.0f, 0.0f, 0.0f), Vector3(0.0f, 0.0f, 0.0f),
                         Vector3(0.0f, 0.0f, 0.0f)};
    f32 distances[4];
    s32 count = 0;
    if (alongDepth >= 0.0f && alongInRange) {
        points[count] = along;
        distances[count] = alongDistance;
        count++;
    }
    if (rimDepthA >= 0.0f) {
        points[count] = rimA;
        distances[count] = rimDistanceA;
        count++;
    }
    if (rimDepthB >= 0.0f) {
        points[count] = rimB;
        distances[count] = rimDistanceB;
        count++;
    }
    if (tipDepth >= 0.0f) {
        points[count] = cone->position;
        distances[count] = tipDistance;
        count++;
    }
    if (count == 0) {
        *outNear = 0.0f;
        *outFar = 0.0f;
        return;
    }

    s32 farIndex = -1;
    s32 nearIndex = -1;
    f32 nearest = 3.4028235e38f;
    f32 farthest = 0.0f;
    for (s32 i = 0; i < count; i++) {
        const f32 distance = distances[i];
        if (distance < nearest) {
            nearest = distance;
            nearIndex = i;
        }
        if (distance > farthest) {
            farthest = distance;
            farIndex = i;
        }
    }

    Vector3 nearPoint = points[nearIndex];
    Vector3 farPoint = points[farIndex];
    const Vector3 margin = dir * 100.0f;
    nearPoint.x -= margin.x;
    nearPoint.y -= margin.y;
    nearPoint.z -= margin.z;
    farPoint.x += margin.x;
    farPoint.y += margin.y;
    farPoint.z += margin.z;

    UnkVec4f nearClip = Project(viewProj, UnkPoint4_l1c6fa0(nearPoint));
    UnkVec4f farClip = Project(viewProj, UnkPoint4_l1c6fa0(farPoint));

    const f32 nearZ = nearClip.z;
    fn_710007b568(reinterpret_cast<base::math::CVector4D*>(&nearClip), nearClip.w);
    fn_710007b568(reinterpret_cast<base::math::CVector4D*>(&farClip), farClip.w);

    *outNear = nearClip.z;
    *outFar = farClip.z * 0.5f + 0.5f;
    f32 nearDepth = *outNear * 0.5f + 0.5f;
    if (count < 4) nearDepth = 0.0f;
    nearDepth = __builtin_fmaxf(nearDepth, 0.0f);
    *outNear = nearZ < 0.0f ? 0.0f : nearDepth;
    const f32 farDepth = *outFar > *outNear ? *outFar : *outNear;
    *outFar = farDepth < 1.0f ? farDepth : 1.0f;
}

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
