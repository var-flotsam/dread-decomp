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

Vector3 fn_7100e2be9c(UnkBezierPath* path, f32 t) {
    u32 count = path->sample_count;
    if (count != 0) {
        if (count != 1) {
        f32 target = path->length * t;
        f32 travelled = 0.0f;
        f32 span;
        const f32* prevX = &path->samples[0].x;
        const f32* prevY = &path->samples[0].y;
        const f32* prevZ = &path->samples[0].z;
        u32 seg;
        for (seg = 1; seg < count; ++seg) {
            const Vector3* cur = &path->samples[seg];
            f32 dx = cur->x - *prevX;
            f32 dy = cur->y - *prevY;
            f32 dz = cur->z - *prevZ;
            span = sqrtf(dx * dx + dy * dy + dz * dz);
            f32 next = travelled + span;
            if (next > target)
                break;
            travelled = next;
            prevX = &cur->x;
            prevY = &cur->y;
            prevZ = &cur->z;
        }

        if (seg < path->sample_count) {
            u32 k = seg * 3;
            const Vector3& p1 = path->points[k - 2];
            const Vector3& p0 = path->points[k - 3];
            const Vector3& p3 = path->points[k];
            const Vector3& p2 = path->points[k - 1];
            f32 u = span != 0.0f ? (target - travelled) / span : 0.0f;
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
    return Vector3(0.0f, 0.0f, 0.0f);
}
