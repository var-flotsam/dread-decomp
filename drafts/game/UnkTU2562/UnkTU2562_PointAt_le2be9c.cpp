// Unit 2562 (CLogicDroppedItemManager): the point on a cubic Bezier path at a fraction of its length,
// found by walking the path's sampled points to the segment that holds that distance.
// Names and layouts are placeholders.

#include <math.h>

#include "types.h"
#include "base/math/Vector3.h"

using base::math::Vector3;

struct UnkBezierPath {
    u8 pad_0x0[0x4];
    f32 length;  // 0x4
    Vector3* points;  // 0x8, three per segment plus the first
    u32 point_count;  // 0x10
    u8 pad_0x14[0x1c];
    Vector3* samples;  // 0x30, one per segment end
    u32 sample_count;  // 0x38
};
static_assert(__builtin_offsetof(UnkBezierPath, sample_count) == 0x38, "UnkBezierPath layout");

// The distance from `from` to `to`, reading `from`'s components first.
inline f32 Distance(const Vector3* from, const Vector3* to) {
    f32 fx = from->x;
    f32 dx = to->x - fx;
    f32 fy = from->y;
    f32 dy = to->y - fy;
    f32 fz = from->z;
    f32 dz = to->z - fz;
    return sqrtf(dx * dx + dy * dy + dz * dz);
}

Vector3 fn_7100e2be9c(UnkBezierPath* path, f32 t) {
    u32 count = path->sample_count;
    if (count == 1)
        return path->points[path->point_count - 1];
    if (count == 0)
        return Vector3(0.0f, 0.0f, 0.0f);

    {
        f32 target = path->length * t;
        f32 travelled = 0.0f;
        f32 span;
        const Vector3* prev = &path->samples[0];
        u32 seg;
        for (seg = 1; seg < count; ++seg) {
            const Vector3* cur = &path->samples[seg];
            span = Distance(prev, cur);
            f32 next = travelled + span;
            if (next > target)
                break;
            travelled = next;
            prev = cur;
        }

        if (seg < path->sample_count) {
            u32 k = seg * 3;
            const Vector3& p0 = path->points[k - 3];
            const Vector3& p1 = path->points[k - 2];
            const Vector3& p2 = path->points[k - 1];
            const Vector3& p3 = path->points[k];
            f32 u = span == 0.0f ? 0.0f : (target - travelled) / span;
            f32 u2 = u * u;
            f32 u3 = u * u2;
            f32 x = p0.x + ((p1.x * 3.0f - p0.x * 3.0f) * u +
                            (((p0.x * 3.0f - p1.x * 6.0f) + p2.x * 3.0f) * u2 +
                             (((p1.x * 3.0f - p0.x) - p2.x * 3.0f) + p3.x) * u3));
            f32 y = p0.y + ((p1.y * 3.0f - p0.y * 3.0f) * u +
                            (((p0.y * 3.0f - p1.y * 6.0f) + p2.y * 3.0f) * u2 +
                             (((p1.y * 3.0f - p0.y) - p2.y * 3.0f) + p3.y) * u3));
            f32 z = p0.z + ((p1.z * 3.0f - p0.z * 3.0f) * u +
                            (((p0.z * 3.0f - p1.z * 6.0f) + p2.z * 3.0f) * u2 +
                             (((p1.z * 3.0f - p0.z) - p2.z * 3.0f) + p3.z) * u3));
            return Vector3(x, y, z);
        }
    }
    return path->points[path->point_count - 1];
}
