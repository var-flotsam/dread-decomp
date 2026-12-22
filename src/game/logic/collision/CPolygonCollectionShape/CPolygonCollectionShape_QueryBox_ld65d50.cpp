// game::logic::collision::CPolygonCollectionShape's unit: a query box against every edge of every
// polygon of a collection; every hit goes to the query's sink. Names and layouts are placeholders.
#include "base/math/UnkSegment2D.h"
#include "base/spatial/UnkPolygon2D.h"
#include "game/UnkContact2D.h"
#include "game/UnkLocalQuery.h"
#include "game/UnkQueryBox.h"
#include "game/UnkTU110.h"
#include "game/logic/collision/UnkColliderResult.h"
#include "types.h"

// The empty result (game/logic/collision/UnkColliderResult.h).
inline const UnkColliderResult& NoContact() {
    static UnkColliderResult s_none;
    return s_none;
}

// What the sink receives: the polygon, the edge (polygon index << 16 | edge index) and the contact.
struct UnkPolygonHit {
    const UnkPolygon2D* polygon;
    u32 handle;
    UnkContact2D point;
    UnkPolygonHit(const UnkPolygon2D* p, u32 h, UnkContact2D c)
        : polygon(p),
          handle(h),
          point{{c.point.x, c.point.y, c.point.z},
                {c.normal_a.x, c.normal_a.y, c.normal_a.z},
                {c.normal_b.x, c.normal_b.y, c.normal_b.z},
                c.param,
                c.flags} {}
};
static_assert(sizeof(UnkPolygonHit) == 0x38, "UnkPolygonHit layout");

// The number of edges: an open polygon has none from its last vertex back to the first.
static inline u32 EdgeCount(const UnkPolygon2D& p) {
    return p.count - (!p.closed & (p.count != 0));
}

// The edge from vertex i to the next one; the last edge closes the outline.
static inline UnkSegment2D EdgeAt(const UnkPolygon2D& p, u32 i) {
    const UnkPolygonVertex& start = p.vertices[i];
    return UnkSegment2D(start.pos, i == p.count - 1 ? p.vertices->pos : p.vertices[i + 1].pos);
}

UnkColliderResult fn_7100d65d50(UnkPolygonCollection2D* self, const UnkQueryBox* box, UnkLocalQuery* query) {
    UnkColliderResult result = NoContact();
    u32 base = 0;
    for (const UnkPolygon2D *p = self->polygons, *end = p + self->count; !(result.bits & 2) && p != end;
         ++p, base += 0x10000) {
        for (u32 i = 0; !(result.bits & 2) && i < EdgeCount(*p); ++i) {
            UnkSegment2D edge = EdgeAt(*p, i);
            UnkContact2D contact = {};
            if (fn_710012bcd0(reinterpret_cast<const UnkSweep2D*>(box), &edge, &contact)) {
                if (query)
                    result.bits |= query->vf_0x10(UnkPolygonHit(p, base + i, contact)).bits;
                else
                    result.bits |= 3;
            }
        }
    }
    return result;
}
