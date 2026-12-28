// game::logic::collision::CPolygonCollectionShape's unit: a circle against every edge of every polygon
// of a collection; every point found goes to the query's sink.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/UnkSegment2D.h"
#include "base/math/Vector3.h"
#include "base/spatial/UnkPolygon2D.h"
#include "game/UnkLocalQuery.h"
#include "game/logic/collision/UnkColliderResult.h"
#include "game/logic/collision/UnkPolygonHit.h"
#include "types.h"

#include <utility>

// The empty result (game/logic/collision/UnkColliderResult.h).
inline const UnkColliderResult& NoContact() {
    static UnkColliderResult s_none;
    return s_none;
}

struct UnkCircle2D {
    f32 x, y;
    f32 radius;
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
            UnkContactStorage<2> found;
            found.count = 0;
            if (!fn_710012c7d0(circle, &edge, found.Out(), flag))
                continue;
            for (UnkContactPoint* c = found.begin(); !(result.bits & 2) && c != found.end(); ++c) {
                if (query) {
                    // The circle is the test's first shape: the sink gets the normals the other way round.
                    // Swapped as base::math::Vector3, which copies word by word.
                    std::swap(reinterpret_cast<base::math::Vector3&>(c->normal_a),
                              reinterpret_cast<base::math::Vector3&>(c->normal_b));
                    result.bits |= query->vf_0x10(UnkPolygonHit(p, (index << 16) + i, *c)).bits;
                } else {
                    result.bits |= 3;
                }
            }
        }
    }
    return result;
}
