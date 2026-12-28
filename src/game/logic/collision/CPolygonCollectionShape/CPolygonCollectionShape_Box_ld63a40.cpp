// game::logic::collision::CPolygonCollectionShape's unit: a box against every edge of every polygon
// of a collection; every point found goes to the query's sink.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/UnkSegment2D.h"
#include "base/spatial/UnkPolygon2D.h"
#include "game/UnkLocalQuery.h"
#include "game/logic/collision/UnkColliderResult.h"
#include "game/logic/collision/UnkPolygonHit.h"
#include "types.h"

// The empty result (game/logic/collision/UnkColliderResult.h).
inline const UnkColliderResult& NoContact() {
    static UnkColliderResult s_none;
    return s_none;
}

struct UnkBox2D {
    f32 min_x, min_y;
    f32 max_x, max_y;
};

bool fn_710012b2c0(const void* b, const UnkBox2D* a, UnkContactBuffer<2>* out, bool flag);

// The number of edges: an open polygon has none from its last vertex back to the first.
static inline u32 EdgeCount(const UnkPolygon2D& p) {
    return p.count - (!p.closed & (p.count != 0));
}

// The edge from vertex i to the next one; the last edge closes the outline.
static inline UnkSegment2D EdgeAt(const UnkPolygon2D& p, u32 i) {
    const UnkPolygonVertex* next = i == p.count - 1 ? p.vertices : &p.vertices[i + 1];
    return UnkSegment2D(p.vertices[i].pos, next->pos);
}

UnkColliderResult fn_7100d63a40(UnkPolygonCollection2D* self, const UnkBox2D* box, bool flag, UnkLocalQuery* query) {
    UnkColliderResult result = NoContact();
    u32 index = 0;
    for (const UnkPolygon2D *p = self->polygons, *end = p + self->count; p != end; ++p, ++index) {
        for (u32 i = 0; !(result.bits & 2) && i < EdgeCount(*p); ++i) {
            UnkSegment2D edge = EdgeAt(*p, i);
            UnkContactStorage<2> found;
            found.count = 0;
            if (!fn_710012b2c0(&edge, box, found.Out(), flag))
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
