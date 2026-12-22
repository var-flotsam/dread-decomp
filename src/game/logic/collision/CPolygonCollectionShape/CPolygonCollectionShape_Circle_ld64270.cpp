// game::logic::collision::CPolygonCollectionShape's unit: a circle against every edge of every polygon
// of a collection; every point found goes to the query's sink. Names and layouts are placeholders.
#include "base/math/UnkSegment2D.h"
#include "base/math/Vector3.h"
#include "base/spatial/UnkPolygon2D.h"
#include "game/UnkLocalQuery.h"
#include "game/logic/collision/UnkColliderResult.h"
#include "types.h"

#include <utility>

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

struct UnkCircle2D {
    f32 x, y;
    f32 radius;
};

// Up to N points, built in place.
template <u32 N>
struct UnkContactBuffer {
    u32 count;
    u8 storage[N * sizeof(UnkContactPoint)];
    UnkContactPoint* begin() { return reinterpret_cast<UnkContactPoint*>(storage); }
    UnkContactPoint* end() { return begin() + count; }
};

bool fn_710012c7d0(const UnkCircle2D* a, const void* b, UnkContactBuffer<2>* out, bool flag);

// The number of edges: an open polygon has none from its last vertex back to the first.
static inline u32 EdgeCount(const UnkPolygon2D& p) {
    return p.count - (!p.closed & (p.count != 0));
}

// The edge from vertex i to the next one; the last edge closes the outline.
static inline UnkSegment2D EdgeAt(const UnkPolygon2D& p, u32 i) {
    const UnkPolygonVertex* next = i == p.count - 1 ? p.vertices : &p.vertices[i + 1];
    return UnkSegment2D(p.vertices[i].pos, next->pos);
}

UnkColliderResult fn_7100d64270(UnkPolygonCollection2D* self, const UnkCircle2D* circle, bool flag,
                                UnkLocalQuery* query) {
    UnkColliderResult result = NoContact();
    u32 index = 0;
    for (const UnkPolygon2D *p = self->polygons, *end = p + self->count; p != end; ++p, ++index) {
        for (u32 i = 0; !(result.bits & 2) && i < EdgeCount(*p); ++i) {
            UnkSegment2D edge = EdgeAt(*p, i);
            UnkContactBuffer<2> found;
            found.count = 0;
            if (!fn_710012c7d0(circle, &edge, &found, flag))
                continue;
            for (UnkContactPoint* c = found.begin(); !(result.bits & 2) && c != found.end(); ++c) {
                if (query) {
                    // The circle is the test's first shape: the sink gets the normals the other way round.
                    std::swap(c->normal_a, c->normal_b);
                    result.bits |= query->vf_0x10(UnkPolygonHit(p, (index << 16) + i, *c)).bits;
                } else {
                    result.bits |= 3;
                }
            }
        }
    }
    return result;
}
