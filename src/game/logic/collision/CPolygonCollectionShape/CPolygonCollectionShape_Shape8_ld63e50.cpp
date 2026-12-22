// game::logic::collision::CPolygonCollectionShape's unit: a type-8 shape against every edge of every
// polygon of a collection; every point found goes to the query's sink. Names and layouts are
// placeholders.
#include "base/math/UnkSegment2D.h"
#include "base/math/Vector3.h"
#include "base/spatial/UnkPolygon2D.h"
#include "game/UnkLocalQuery.h"
#include "game/logic/collision/UnkColliderResult.h"
#include "types.h"

using base::math::Vector3;

// The empty result (game/logic/collision/UnkColliderResult.h).
inline const UnkColliderResult& NoContact() {
    static UnkColliderResult s_none;
    return s_none;
}

struct UnkContactPoint {
    Vector3 point;
    Vector3 normal_a;
    Vector3 normal_b;
    u32 field_0x24;
    u32 flags;
    UnkContactPoint(const UnkContactPoint& o)
        : point(o.point), normal_a(o.normal_a), normal_b(o.normal_b), field_0x24(o.field_0x24), flags(o.flags) {}
};
static_assert(sizeof(UnkContactPoint) == 0x2c, "UnkContactPoint layout");

// What the sink receives: the polygon, the edge (polygon index << 16 | edge index) and the point.
struct UnkPolygonHit {
    const UnkPolygon2D* polygon;
    u32 handle;
    UnkContactPoint point;
    UnkPolygonHit(const UnkPolygon2D* p, u32 h, UnkContactPoint c) : polygon(p), handle(h), point(c) {}
};
static_assert(sizeof(UnkPolygonHit) == 0x38, "UnkPolygonHit layout");

struct UnkShape8Geometry {
    f32 x, y;
    f32 field_0x8;
    f32 field_0xc;
};

// Up to N points, built in place.
template <u32 N>
struct UnkContactBuffer {
    u32 count;
    u8 storage[N * sizeof(UnkContactPoint)];
    const UnkContactPoint* begin() const { return reinterpret_cast<const UnkContactPoint*>(storage); }
    const UnkContactPoint* end() const { return begin() + count; }
};

bool fn_710012c760(const UnkShape8Geometry* a, const void* b, UnkContactBuffer<4>* out, bool flag);

// The number of edges: an open polygon has none from its last vertex back to the first.
static inline u32 EdgeCount(const UnkPolygon2D& p) {
    return p.count - (!p.closed & (p.count != 0));
}

// The edge from vertex i to the next one; the last edge closes the outline.
static inline UnkSegment2D EdgeAt(const UnkPolygon2D& p, u32 i) {
    const UnkPolygonVertex* next = i == p.count - 1 ? p.vertices : &p.vertices[i + 1];
    return UnkSegment2D(p.vertices[i].pos, next->pos);
}

UnkColliderResult fn_7100d63e50(UnkPolygonCollection2D* self, const UnkShape8Geometry* shape, bool flag,
                                UnkLocalQuery* query) {
    UnkColliderResult result = NoContact();
    u32 index = 0;
    for (const UnkPolygon2D *p = self->polygons, *end = p + self->count; !(result.bits & 2) && p != end;
         ++p, ++index) {
        for (u32 i = 0; !(result.bits & 2) && i < EdgeCount(*p); ++i) {
            UnkSegment2D edge = EdgeAt(*p, i);
            UnkContactBuffer<2> found;
            found.count = 0;
            if (!fn_710012c760(shape, &edge, reinterpret_cast<UnkContactBuffer<4>*>(&found), flag))
                continue;
            for (const UnkContactPoint* c = found.begin(); !(result.bits & 2) && c != found.end(); ++c) {
                if (query)
                    result.bits |= query->vf_0x10(UnkPolygonHit(p, (index << 16) + i, *c)).bits;
                else
                    result.bits |= 3;
            }
        }
    }
    return result;
}
