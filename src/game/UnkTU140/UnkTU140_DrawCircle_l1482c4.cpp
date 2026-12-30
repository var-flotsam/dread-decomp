// Unit 140: builds the points of a circle of `radius` around `center` (closed, and with the centre
// first when `mode` is set) and hands them with a colour to the object's renderer.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/global/CRntVector.h"
#include "base/math/Vector3.h"
#include "game/UnkSceneObject.h"
#include "game/UnkTrailColor_ovb0137.h"
#include "types.h"

struct UnkVec3_148190 {
    f32 x;
    f32 y;
    f32 z;
};

template <typename T>
struct UnkSpan_148190 {
    UnkSpan_148190(const T* data_, u64 count_) : data(data_), count(count_) {}

    const T* data;
    u64 count;
};

bool fn_71001be46c(UnkSceneObjectSub* renderer, u32 kind, u32 primitive,
                   UnkSpan_148190<UnkVec3_148190>* vertices,
                   UnkSpan_148190<UnkTrailColor_ovb0137>* colors, UnkSpan_148190<u8>* indices);

bool fn_71001482c4(f32 radius, UnkSceneObject* self, u32 kind, const base::math::Vector3* center,
                   u32 segments, UnkTrailColor_ovb0137 color, u32 mode) {
    if (radius <= 0.0f)
        return false;

    const f32 step = (f32)(6.283185307179586 / (f64)segments);
    base::global::CRntVector<base::math::Vector3> points(0xf);
    if (mode == 0) {
        points.Reserve(segments);
    } else {
        points.Reserve(segments + 1);
        points.PushBackCopy(base::math::Vector3(0.0f, 0.0f, 0.0f));
    }

    for (u32 i = 0; i <= segments; ++i) {
        const f32 angle = step * (f32)i;
        const f32 c = cosf(angle);
        const f32 s = sinf(angle);
        points.PushBackCopy(
            base::math::Vector3(c * radius + center->x, s * radius + center->y, center->z + 0.0f));
    }

    const u32 primitive = mode == 1 ? 3 : 5;
    UnkSpan_148190<UnkVec3_148190> vertices(reinterpret_cast<const UnkVec3_148190*>(points.data),
                                            points.count);
    UnkSpan_148190<UnkTrailColor_ovb0137> colors(&color, 1);
    UnkSpan_148190<u8> indices(nullptr, 0);
    const bool drawn = fn_71001be46c(self->field_0x130, kind, primitive, &vertices, &colors, &indices);
    points.Free();
    return drawn;
}
