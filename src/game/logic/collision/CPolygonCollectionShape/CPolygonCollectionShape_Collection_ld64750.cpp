// game::logic::collision::CPolygonCollectionShape's unit: one collection of polygons against another, the first moved
// by an offset. Every pair of polygons whose boxes meet is tested edge against edge; with the flag set and no edge
// hit, each polygon is also asked whether it holds the other's first vertex. Every hit goes to the query's sink.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVectorOps.h"
#include "base/math/UnkSegment2D.h"
#include "base/spatial/UnkPolygon2D.h"
#include "game/UnkLocalQuery.h"
#include "game/UnkTU108.h"
#include "game/logic/collision/UnkColliderResult.h"
#include "game/logic/collision/UnkPolygonHit.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;

// The empty result (game/logic/collision/UnkColliderResult.h).
inline const UnkColliderResult& NoContact() {
    static UnkColliderResult s_none;
    return s_none;
}

struct UnkContact_710012be70 : UnkContactPoint {};

// The word before the polygon's closed flag, which UnkPolygon2D leaves unnamed.
struct UnkPolygonView_ld64750 {
    u8 pad_0x0[0x28];
    f32 field_0x28;
};

// The polygon's first vertex, with that word as its z.
static inline CVector3D FirstVertex(const UnkPolygon2D* p) {
    const CVector2D& v = p->vertices[0].pos;
    return CVector3D{v.x, v.y, reinterpret_cast<const UnkPolygonView_ld64750*>(p)->field_0x28};
}

static inline f32 Min(f32 a, f32 b) {
    return b > a ? a : b;
}

static inline f32 Max(f32 a, f32 b) {
    return b < a ? a : b;
}

struct UnkBounds_ld64750 {
    CVector2D min;
    CVector2D max;

    UnkBounds_ld64750(const CVector2D& a, const CVector2D& b) : min{a.x, a.y}, max{b.x, b.y} {}
    // The box around a segment.
    explicit UnkBounds_ld64750(const UnkSegment2D& s)
        : min{Min(s.start.x, s.end.x), Min(s.start.y, s.end.y)},
          max{Max(s.start.x, s.end.x), Max(s.start.y, s.end.y)} {}
};

inline void Move_ld64750(CVector2D& v, const CVector2D& by) {
    v.x += by.x;
    v.y += by.y;
}

// Brings the polygon's box up to date.
static inline void UpdateBox(UnkPolygon2D* p) {
    if (p->box_dirty)
        fn_7100119b88(p);
}

static inline bool Meet(const UnkBounds_ld64750& a, const UnkBounds_ld64750& b, UnkContactStorage<4>& found) {
    found.count = 0;
    return fn_710012b330(reinterpret_cast<const UnkBox2D*>(&a), &b, found.Out(), true);
}

static inline bool Contains(const UnkPolygon2D* p, const CVector2D& point) {
    return fn_7100116de0(reinterpret_cast<UnkEntry*>(const_cast<UnkPolygon2D*>(p)), const_cast<CVector2D*>(&point), 1, 1,
                         1.0f);
}

static inline CVector3D Plus(const CVector3D& v, const CVector2D& by) {
    return CVector3D{v.x + by.x, v.y + by.y, v.z};
}

static inline CVector3D Minus(const CVector3D& v, const CVector2D& by) {
    return CVector3D{v.x - by.x, v.y - by.y, v.z};
}

// A hit inside a polygon: no edge and no normals.
static inline UnkPolygonHit InsideHit(const CVector3D& point, const UnkPolygon2D* p, u32 handle) {
    return UnkPolygonHit(p, handle, UnkContactPoint{point, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, 0, 8});
}

// The number of edges: an open polygon has none from its last vertex back to the first.
static inline u32 EdgeCount(const UnkPolygon2D& p) {
    return p.count - (!p.closed & (p.count != 0));
}

// The edge from vertex i to the next one; the last edge closes the outline.
static inline UnkSegment2D EdgeAt(const UnkPolygon2D& p, u32 i) {
    const UnkPolygonVertex& start = p.vertices[i];
    return UnkSegment2D(start.pos, i == p.count - 1 ? p.vertices->pos : p.vertices[i + 1].pos);
}

UnkColliderResult fn_7100d64750(const void* first, const void* second, const CVector2D* offset, bool inside,
                                UnkLocalQuery* query) {
    auto* self = static_cast<const UnkPolygonCollection2D*>(first);
    auto* other = static_cast<const UnkPolygonCollection2D*>(second);
    UnkColliderResult result = NoContact();
    for (UnkPolygon2D *a = self->polygons, *aEnd = a + self->count; !(result.bits & 2) && a != aEnd; ++a) {
        UnkPolygon2D* bEnd = other->polygons + other->count;
        UpdateBox(a);
        UnkBounds_ld64750 aBounds(a->box_min, a->box_max);
        Move_ld64750(aBounds.min, *offset);
        Move_ld64750(aBounds.max, *offset);
        u32 index = 0;
        for (UnkPolygon2D* b = other->polygons; !(result.bits & 2) && b != bEnd; ++b, ++index) {
            UpdateBox(b);
            UnkBounds_ld64750 bBounds(b->box_min, b->box_max);
            UnkContactStorage<4> boxes;
            if (!Meet(aBounds, bBounds, boxes))
                continue;
            bool hit = false;
            for (u32 i = 0; !(result.bits & 2) && i < EdgeCount(*a); ++i) {
                UnkSegment2D aEdge = EdgeAt(*a, i);
                Move_ld64750(aEdge.start, *offset);
                Move_ld64750(aEdge.end, *offset);
                UnkBounds_ld64750 aEdgeBounds(aEdge);
                for (u32 j = 0; !(result.bits & 2) && j < EdgeCount(*b); ++j) {
                    UnkSegment2D bEdge = EdgeAt(*b, j);
                    UnkBounds_ld64750 bEdgeBounds(bEdge);
                    UnkContactStorage<4> edgeBoxes;
                    if (!Meet(aEdgeBounds, bEdgeBounds, edgeBoxes))
                        continue;
                    UnkContact_710012be70 contact = {};
                    if (!fn_710012be70(&aEdge, &bEdge, &contact, false, 0.0f))
                        continue;
                    contact.point = contact.point - CVector3D{offset->x, offset->y, 0.0f};
                    contact.flags |= 8;
                    result.bits |= query ? query->vf_0x10(UnkPolygonHit(b, (index << 16) + j, contact)).bits : 3;
                    hit = true;
                }
            }
            const bool skip = hit || !inside;
            if (skip)
                continue;
            if (a->closed && a->count >= 3 && b->count != 0 &&
                Contains(a, b->vertices[0].pos - *offset)) {
                result.bits |= query ? query->vf_0x10(InsideHit(Minus(FirstVertex(b), *offset), b, index << 16)).bits
                                     : 3;
            }
            if (inside && b->closed && b->count >= 3 && a->count != 0 &&
                Contains(b, a->vertices[0].pos + *offset)) {
                result.bits |= query ? query->vf_0x10(InsideHit(Plus(FirstVertex(a), *offset), b, index << 16)).bits
                                     : 3;
            }
        }
    }
    return result;
}
