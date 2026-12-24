// Dropped-item manager's unit (2562): builds a smooth path through at least three points. Each inner point
// gets an incoming and an outgoing control point along the tangent between its neighbours (scaled by
// `tension`), the ends one each, and the path's length is summed.
// Inferred names, layouts and comments are unchecked unless marked.
#include <math.h>

#include "base/global/CRntVector.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::global::CRntVector;

template <class T>
struct UnkCopiedVector;
struct UnkThreeWords;
UnkCopiedVector<UnkThreeWords>* fn_71000cbcf0(UnkCopiedVector<UnkThreeWords>* self,
                                              const UnkCopiedVector<UnkThreeWords>* other);

struct UnkSmoothPath_le2afe8 {
    f32 tension;
    f32 length;
    CRntVector<base::math::Vector3> points;    // 0x8: the path's points with their control points between them
    CRntVector<base::math::Vector3> source;    // 0x30: the points it was built from
    CRntVector<base::math::Vector3> controls;  // 0x58
};
static_assert(__builtin_offsetof(UnkSmoothPath_le2afe8, controls) == 0x58, "layout");

static inline f32 Distance(const base::math::Vector3& a, const base::math::Vector3& b) {
    f32 dx = a.x - b.x;
    f32 dy = a.y - b.y;
    f32 dz = a.z - b.z;
    return sqrtf(dx * dx + dy * dy + dz * dz);
}

// Appends a copy of `value`, growing as CRntVector::PushBackCopy does (including its hang).
inline void Append(CRntVector<base::math::Vector3>& array, const base::math::Vector3& value) {
    u32 n = array.count;
    u32 capacity = array.capacity;
    u32 grown = capacity;
    if (capacity <= n && array.step != 0)
        grown = (n / array.step + 1) * array.step;
    if ((s32)n >= (s32)grown)
        for (;;) {
        }
    array.Reserve(grown);
    new (&array.data[array.count]) base::math::Vector3(value);
    ++array.count;
}

bool fn_7100e2afe8(UnkSmoothPath_le2afe8* self, const CRntVector<base::math::Vector3>* input, f32 tension) {
    if (input->count < 3)
        return false;

    self->points.Clear();
    self->points.Reserve(input->count * 3);
    self->source.Clear();
    self->controls.Clear();
    self->controls.Reserve(input->count * 3);
    fn_71000cbcf0(reinterpret_cast<UnkCopiedVector<UnkThreeWords>*>(&self->source),
                  reinterpret_cast<const UnkCopiedVector<UnkThreeWords>*>(input));
    self->tension = tension;
    self->length = 0.0f;

    const base::math::Vector3& first = input->data[0];
    base::math::Vector3 prev = first;
    Append(self->points, first);

    {
        const base::math::Vector3& a = input->data[1];
        const base::math::Vector3& b = input->data[2];
        base::math::Vector3 start(a.x + (a.x - b.x) * tension, a.y + (a.y - b.y) * tension, a.z + (a.z - b.z) * tension);
        Append(self->controls, start);
        Append(self->points, start);
    }

    u32 n = input->count;
    for (u32 i = 1; i < n - 1; ++i) {
        const base::math::Vector3& cur = input->data[i];
        self->length += Distance(cur, prev);
        prev = cur;

        const base::math::Vector3& before = input->data[i - 1];
        const base::math::Vector3& after = input->data[i + 1];
        base::math::Vector3 out((after.x - before.x) * tension * 0.5f + cur.x, (after.y - before.y) * tension * 0.5f + cur.y,
                     (after.z - before.z) * tension * 0.5f + cur.z);
        base::math::Vector3 in(cur.x + (cur.x - out.x), cur.y + (cur.y - out.y), cur.z + (cur.z - out.z));
        Append(self->controls, in);
        Append(self->controls, out);
        Append(self->points, in);
        Append(self->points, cur);
        Append(self->points, out);
    }

    const base::math::Vector3& last = input->data[n - 1];
    const base::math::Vector3& a = input->data[n - 2];
    const base::math::Vector3& b = input->data[n - 3];
    base::math::Vector3 end(a.x + (a.x - b.x) * tension, a.y + (a.y - b.y) * tension, a.z + (a.z - b.z) * tension);
    Append(self->controls, end);
    Append(self->points, end);
    Append(self->points, last);
    self->length += Distance(last, a);
    return true;
}
