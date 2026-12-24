// Unit 259: projects a sphere to the screen: the pixel its centre falls on and the radius it covers there.
// Names and layouts are placeholders.
#include <math.h>

#include "base/math/CVectorOps.h"
#include "game/UnkMat4f.h"
#include "game/UnkTU54.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

struct UnkVec4f {
    f32 x, y, z, w;
    UnkVec4f() {}
    UnkVec4f(const UnkVec4f& o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
};

UnkVec4f fn_7100078218(const UnkMat4f* m, const UnkVec4f* v);

struct UnkSphere_l1c6960 {
    u8 pad_0x0[0x8];
    f32 radius;  // 0x8
    u8 pad_0xc[0x18 - 0xc];
    CVector3D center;  // 0x18
};

struct UnkPoint4_l1c6960 : UnkVec4f {
    explicit UnkPoint4_l1c6960(const CVector3D& point) {
        x = point.x;
        y = point.y;
        z = point.z;
        w = 1.0f;
    }
    explicit UnkPoint4_l1c6960(const Vector3& point) {
        x = point.x;
        y = point.y;
        z = point.z;
        w = 1.0f;
    }
};

static inline UnkVec4f ProjectPoint(const UnkMat4f* viewProj, const UnkVec4f& point) {
    return fn_7100078218(viewProj, &point);
}

static inline void DivideByW(UnkVec4f& v) {
    fn_710007b568(reinterpret_cast<base::math::CVector4D*>(&v), v.w);
}

// Maps a clip coordinate from [-1, 1] to [0, 1].
static inline f32 ToUnit(f32 v) {
    return (v + 1.0f) * 0.5f;
}

static inline bool IsOnScreen(const CVector2D& p, f32 width, f32 height) {
    return p.x >= 0.0f && p.x <= width && p.y >= 0.0f && p.y <= height;
}

// Normalises in place, with the engine's epsilon.
static inline void NormalizeAxis(CVector3D& axis) {
    const f32 scale = base::math::InvLengthEps(axis);
    axis.x *= scale;
    axis.y *= scale;
    axis.z *= scale;
}

// The pixel a point in clip space falls on.
static inline CVector2D ToPixel(const UnkVec4f& clip, f32 width, f32 height) {
    return CVector2D{ToUnit(clip.x) * width, (1.0f - ToUnit(clip.y)) * height};
}

static inline void MapToPixel(UnkVec4f& clip, f32 width, f32 height) {
    const CVector2D pixel = ToPixel(clip, width, height);
    clip.x = pixel.x;
    clip.y = pixel.y;
}

static inline f32 PixelDistance(const CVector2D& a, const UnkVec4f& b) {
    return base::math::Length(CVector2D{a.x - b.x, a.y - b.y});
}

void fn_71001c6960(const UnkSphere_l1c6960* sphere, const CVector3D* eye, const CVector3D* viewDir,
                   const UnkMat4f* viewProj, f32 width, f32 height, CVector2D* outCenter, f32* outRadius) {
    const f32 radius = sphere->radius;

    UnkVec4f center = ProjectPoint(viewProj, UnkPoint4_l1c6960(sphere->center));
    DivideByW(center);
    *outCenter = ToPixel(center, width, height);

    const CVector3D toCenter = sphere->center - *eye;
    const f32 distance = base::math::Length(toCenter);
    if (radius <= distance) {
        // The eye is outside the sphere: measure to the two points where the lines from the eye touch it.
        const f32 angle = asinf(radius / distance);
        const f32 tangentLength = radius / tanf(angle);
        const CVector3D onAxis = *eye + *viewDir * base::math::Dot(toCenter, *viewDir);
        const CVector3D side = base::math::Normalized(onAxis - sphere->center);
        const CVector3D forward = base::math::Normalized(toCenter);
        CVector3D axis = base::math::Cross(forward, side);
        NormalizeAxis(axis);

        Vector3 firstPoint(forward.x, forward.y, forward.z);
        Vector3 secondPoint(forward.x, forward.y, forward.z);

        CVector2D firstPixel;
        f32 firstRadius;
        {
            const base::math::Matrix44 rotation = fn_710007966c(&axis, angle);
            {
                const Vector3 turned = TransformDirectionByMatrix3x3(rotation, firstPoint);
                firstPoint = Vector3(turned.x * tangentLength + eye->x, turned.y * tangentLength + eye->y,
                                     turned.z * tangentLength + eye->z);
            }
            UnkVec4f clip = ProjectPoint(viewProj, UnkPoint4_l1c6960(firstPoint));
            DivideByW(clip);
            MapToPixel(clip, width, height);
            firstPixel = CVector2D{clip.x, clip.y};
            firstRadius = PixelDistance(*outCenter, clip);
        }

        CVector2D secondPixel;
        f32 secondRadius;
        {
            const base::math::Matrix44 rotation = fn_710007966c(&axis, -angle);
            {
                const Vector3 turned = TransformDirectionByMatrix3x3(rotation, secondPoint);
                secondPoint = Vector3(turned.x * tangentLength + eye->x, turned.y * tangentLength + eye->y,
                                      turned.z * tangentLength + eye->z);
            }
            UnkVec4f clip = ProjectPoint(viewProj, UnkPoint4_l1c6960(secondPoint));
            DivideByW(clip);
            MapToPixel(clip, width, height);
            secondPixel = CVector2D{clip.x, clip.y};
            secondRadius = PixelDistance(*outCenter, clip);
        }

        const bool firstVisible = IsOnScreen(firstPixel, width, height);
        const bool secondVisible = IsOnScreen(secondPixel, width, height);
        if (firstVisible) {
            if (secondVisible) {
                *outRadius = firstRadius > secondRadius ? firstRadius : secondRadius;
            } else {
                *outRadius = firstRadius;
            }
        } else {
            if (secondVisible) {
                *outRadius = secondRadius;
            } else {
                *outRadius = firstRadius > secondRadius ? firstRadius : secondRadius;
            }
        }
    } else {
        // Inside it: measure to the point of its surface towards the view axis.
        const CVector3D onAxis = *eye + *viewDir * base::math::Dot(toCenter, *viewDir);
        const CVector3D side = base::math::Normalized(onAxis - sphere->center);
        UnkVec4f edge = ProjectPoint(viewProj, UnkPoint4_l1c6960(sphere->center + side * radius));
        DivideByW(edge);
        MapToPixel(edge, width, height);
        *outRadius = PixelDistance(*outCenter, edge);
    }
}
