// Unit 109: whether any polygon of a polygon array has an edge whose ends lie within a tolerance of a
// given segment's ends (with `either_way`, also when the edge runs the other way). Names and layouts are
// placeholders.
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

static inline bool Near_l124f84(f32 a, f32 b, f32 tolerance) {
    return a - tolerance <= b && a + tolerance >= b;
}

static inline bool NearPoint_l124f84(const base::math::CVector2D& a, const base::math::CVector2D& b, f32 tolerance) {
    return Near_l124f84(a.x, b.x, tolerance) && Near_l124f84(a.y, b.y, tolerance);
}

bool fn_7100124f84(UnkPolygonArray_l124f84* polygons, const UnkSegment2D* segment, bool either_way, f32 tolerance) {
    for (UnkPolygon_l124f84* p = polygons->data; p != polygons->data + polygons->count; ++p) {
        for (u64 i = 0; i < p->vertices.count; ++i) {
            base::math::Vector3* v = p->vertices.data;
            base::math::Vector3* next = i == p->vertices.count - 1 ? &v[0] : &v[i + 1];
            UnkSegment2D edge(*reinterpret_cast<base::math::CVector2D*>(&v[i]),
                              *reinterpret_cast<base::math::CVector2D*>(next));
            if (NearPoint_l124f84(edge.start, segment->start, tolerance) &&
                NearPoint_l124f84(edge.end, segment->end, tolerance))
                return true;
            if (either_way && NearPoint_l124f84(edge.start, segment->end, tolerance) &&
                NearPoint_l124f84(edge.end, segment->start, tolerance))
                return true;
        }
    }
    return false;
}
