// Unit 2562 (CLogicDroppedItemManager): the point on a path of cubics at a share of its length, found by walking
// the source points to the segment that holds that distance.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/Vector3.h"
#include "game/UnkSmoothPath.h"
#include "game/UnkVec3fOps.h"
#include "types.h"

using base::math::Vector3;

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
Vector3 fn_7100e2be9c(const UnkSmoothPath* self, f32 t) {
    const u32 count = self->source.count;
    if (count != 0) {
        const f32 target = self->length * t;
        f32 travelled = 0.0f;
        f32 span = 0.0f;
        Vector3 previous = self->source.data[0];
        u32 segment;
        for (segment = 1; segment < count; ++segment) {
            const Vector3& sample = self->source.data[segment];
            span = Length(sample - previous);
            const f32 next = travelled + span;
            if (next > target)
                break;
            travelled = next;
            previous = sample;
        }
        if (segment >= self->source.count)
            return self->points[self->points.count - 1];

        const Vector3 p0 = self->points[segment * 3 - 3];
        const Vector3 p1 = self->points[segment * 3 - 2];
        const Vector3 p2 = self->points[segment * 3 - 1];
        const Vector3 p3 = self->points[segment * 3];
        const Vector3 cubic = p1 * 3.0f - p0 - p2 * 3.0f + p3;
        const Vector3 square = p0 * 3.0f - p1 * 6.0f + p2 * 3.0f;
        const Vector3 linear = p1 * 3.0f - p0 * 3.0f;
        const f32 u = span != 0.0f ? (target - travelled) / span : 0.0f;
        const f32 u2 = u * u;
        const f32 u3 = u * u2;
        return p0 + (linear * u + (square * u2 + cubic * u3));
    }
    return Vector3(0.0f, 0.0f, 0.0f);
}
