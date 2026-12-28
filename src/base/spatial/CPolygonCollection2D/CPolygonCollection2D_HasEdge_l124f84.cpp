// CPolygonCollection2D: whether any polygon has an edge whose ends lie within a tolerance of a given
// segment's ends (with `either_way`, also an edge running the other way).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/UnkSegment2D.h"
#include "base/math/Vector3.h"
#include "types.h"

struct UnkPolygon_l124f84 {
    base::global::CRntVector<base::math::Vector3> vertices;
    u8 pad_0x28[0x20];
};
static_assert(sizeof(UnkPolygon_l124f84) == 0x48, "UnkPolygon_l124f84 layout");

struct UnkPolygonArray_l124f84 {
    UnkPolygon_l124f84* data;
    u32 count;
};

inline bool IsNearWithin_l124f84(f32 a, f32 b, f32 tolerance) {
    return a - tolerance <= b && a + tolerance >= b;
}

inline bool IsNearPoint_l124f84(const base::math::CVector2D& a, const base::math::CVector2D& b,
                                f32 tolerance) {
    return IsNearWithin_l124f84(a.x, b.x, tolerance) && IsNearWithin_l124f84(a.y, b.y, tolerance);
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_7100124f84(const UnkPolygonArray_l124f84* polygons, const UnkSegment2D* segment, bool either_way,
                   f32 tolerance) {
    for (const UnkPolygon_l124f84* polygon = polygons->data; polygon != polygons->data + polygons->count;
         ++polygon) {
        for (u64 i = 0; i < polygon->vertices.count; ++i) {
            const base::math::Vector3* vertices = polygon->vertices.data;
            const base::math::Vector3* next =
                i == polygon->vertices.count - 1 ? &vertices[0] : &vertices[i + 1];
            const UnkSegment2D edge(*reinterpret_cast<const base::math::CVector2D*>(&vertices[i]),
                                    *reinterpret_cast<const base::math::CVector2D*>(next));
            if (IsNearPoint_l124f84(edge.start, segment->start, tolerance) &&
                IsNearPoint_l124f84(edge.end, segment->end, tolerance))
                return true;
            if (either_way && IsNearPoint_l124f84(edge.start, segment->end, tolerance) &&
                IsNearPoint_l124f84(edge.end, segment->start, tolerance))
                return true;
        }
    }
    return false;
}
