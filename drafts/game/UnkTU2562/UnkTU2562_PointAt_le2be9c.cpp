// Unit 2562 (CLogicDroppedItemManager): the point on a cubic Bezier path at a fraction of its length,
// found by walking the path's sampled points to the segment that holds that distance.
// Inferred names, layouts and comments are unchecked unless marked.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Vector3.h"
#include "types.h"

using base::math::CVector3D;
using base::math::Vector3;

struct UnkBezierPath {
    u8 pad_0x0[0x4];
    f32 length;       // 0x4
    Vector3* points;  // 0x8, three per segment plus the first
    u32 point_count;  // 0x10
    u8 pad_0x14[0x1c];
    Vector3* samples;  // 0x30, one per segment end
    u32 sample_count;  // 0x38
};
static_assert(__builtin_offsetof(UnkBezierPath, sample_count) == 0x38, "UnkBezierPath layout");

// A sampled point, with its y and z by themselves.
struct UnkSampleRef {
    const Vector3* point;
    const f32* y;
    const f32* z;

    explicit UnkSampleRef(const Vector3* point_) : point(point_), y(&point_->y), z(&point_->z) {}
};

inline const CVector3D& Point_le2be9c(const UnkBezierPath* path, u32 index) {
    return reinterpret_cast<const CVector3D&>(path->points[index]);
}

Vector3 fn_7100e2be9c(UnkBezierPath* path, f32 t) {
    const u32 count = path->sample_count;
    if (count != 0) {
        const f32 target = path->length * t;
        f32 travelled = 0.0f;
        f32 span = 0.0f;
        UnkSampleRef previous(path->samples);
        u32 segment;
        for (segment = 1; segment < count; ++segment) {
            const f32 from_x = previous.point->x;
            const f32 from_y = *previous.y;
            const f32 from_z = *previous.z;
            const UnkSampleRef sample(&path->samples[segment]);
            const CVector3D step{sample.point->x - from_x, sample.point->y - from_y, sample.point->z - from_z};
            span = Length(step);
            const f32 next = travelled + span;
            if (next > target)
                break;
            travelled = next;
            previous = sample;
        }
        if (segment >= path->sample_count)
            return path->points[path->point_count - 1];

        const CVector3D& p1 = Point_le2be9c(path, segment * 3 - 2);
        const CVector3D& p0 = Point_le2be9c(path, segment * 3 - 3);
        const CVector3D& p2 = Point_le2be9c(path, segment * 3 - 1);
        const CVector3D& p3 = Point_le2be9c(path, segment * 3);
        const CVector3D cubic = p1 * 3.0f - p0 - p2 * 3.0f + p3;
        const CVector3D square = p0 * 3.0f - p1 * 6.0f + p2 * 3.0f;
        const CVector3D linear = p1 * 3.0f - p0 * 3.0f;
        const f32 u = span != 0.0f ? (target - travelled) / span : 0.0f;
        const f32 u2 = u * u;
        const f32 u3 = u * u2;
        const CVector3D point = p0 + (linear * u + (square * u2 + cubic * u3));
        return Vector3(point.x, point.y, point.z);
    }
    return Vector3(0.0f, 0.0f, 0.0f);
}
