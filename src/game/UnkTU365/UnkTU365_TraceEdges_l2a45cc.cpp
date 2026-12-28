// Unit 365 ("navmesh::CNavMeshGenerator"; no reliable name): traces an outline from a link between two
// polygon edges, walking each polygon's edges and crossing over at the links of a list until it is back at
// the start.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkTU108.h"
#include "game/UnkTileOutline.h"
#include "game/UnkTilePoint.h"
#include "types.h"

using base::math::CVector2D;

// As UnkTU365_AddTraced_l28f12c.cpp declares the parameters.
struct UnkNavGenerator_ovb0229;
struct UnkPortalList_l28f12c;
struct UnkPolygon_l28f12c;
struct UnkPortal_l28f12c;

// One edge of a polygon: the polygon and the index of the edge's first point.
struct UnkEdgeRef_l2a45cc {
    UnkTileOutline* polygon;  // 0x0
    u32 index;                // 0x8

    // Whether it is edge `i` of `p`.
    bool Is(const UnkTileOutline* p, u32 i) const { return polygon == p && index == i; }
};

// Two edges that meet, and the next link of the list.
struct UnkEdgeLink_l2a45cc {
    UnkEdgeRef_l2a45cc a;  // 0x0
    UnkEdgeRef_l2a45cc b;  // 0x10
    u8 pad_0x20[8];
    UnkEdgeLink_l2a45cc* next;  // 0x28
};
static_assert(__builtin_offsetof(UnkEdgeLink_l2a45cc, next) == 0x28, "UnkEdgeLink_l2a45cc layout");

struct UnkEdgeLinks_l2a45cc {
    u8 pad_0x0[0x10];
    UnkEdgeLink_l2a45cc* head;  // 0x10
};

static inline UnkSegment2D EdgeOf_l2a45cc(const UnkTileOutline* polygon, u32 index) {
    const UnkTilePoint* start = &polygon->points.data[index];
    const UnkTilePoint* end =
        polygon->points.count - 1 == index ? polygon->points.data : &polygon->points.data[index + 1];
    return UnkSegment2D(*reinterpret_cast<const CVector2D*>(start), *reinterpret_cast<const CVector2D*>(end));
}

// The index of the edge after `index`: an open polygon has one edge fewer than it has points.
static inline u32 NextEdge_l2a45cc(const UnkTileOutline* polygon, u32 index) {
    bool open = !polygon->field_0x2c;
    u32 count = polygon->points.count;
    u32 edges = count - (open && count != 0);
    return index == edges - 1 ? 0 : index + 1;
}

// Whether `b` lies within one unit of `a`.
static inline bool IsNear_l2a45cc(f32 a, f32 b) {
    return a - 1.0f <= b && a + 1.0f >= b;
}

static inline void AddPoint_l2a45cc(UnkTileOutline* outline, UnkTilePoint&& point) {
    fn_7100118b94(outline, reinterpret_cast<UnkVec3_71003e6530*>(&point));
}

static inline const CVector2D& LastPoint_l2a45cc(UnkTileOutline* outline) {
    return *static_cast<const CVector2D*>(
        fn_7100118950(reinterpret_cast<UnkPointSet_b61*>(outline), outline->points.count - 1));
}

static inline bool Find_l2a45cc(const UnkEdgeLinks_l2a45cc* links, const UnkTileOutline* polygon, u32 index, const UnkEdgeLink_l2a45cc** out) {
    for (UnkEdgeLink_l2a45cc* link = links->head; link; link = link->next)
        if (link->a.Is(polygon, index) || link->b.Is(polygon, index)) {
            *out = link;
            return true;
        }
    return false;
}

// NON_MATCHING(minor): the two sources of one `and` are swapped where the loop's end tests for the start.
bool fn_71002a45cc(UnkNavGenerator_ovb0229*, UnkPortalList_l28f12c* portals, UnkPolygon_l28f12c* polygon_out,
                   UnkPortal_l28f12c* portal, bool) {
    const UnkEdgeLinks_l2a45cc* links = reinterpret_cast<const UnkEdgeLinks_l2a45cc*>(portals);
    UnkTileOutline* outline = reinterpret_cast<UnkTileOutline*>(polygon_out);
    const UnkEdgeLink_l2a45cc* from = reinterpret_cast<const UnkEdgeLink_l2a45cc*>(portal);
    outline->points.count = 0;
    outline->field_0x28 = 0.0f;
    outline->field_0x2c = false;
    outline->field_0x2d = true;

    UnkEdgeRef_l2a45cc start = from->a;
    UnkSegment2D first = EdgeOf_l2a45cc(start.polygon, start.index);
    AddPoint_l2a45cc(outline, {first.end.x, first.end.y, 0.0f});

    bool crossed;
    u32 index = from->b.index;
    UnkTileOutline* polygon = from->b.polygon;
    bool stay = true;  // the first edge, and one just crossed to, are not crossed from
    do {
        u32 next = NextEdge_l2a45cc(polygon, index);
        UnkSegment2D segment = EdgeOf_l2a45cc(polygon, index);
        const CVector2D& last = LastPoint_l2a45cc(outline);
        if (!(IsNear_l2a45cc(last.x, segment.end.x) && IsNear_l2a45cc(last.y, segment.end.y)))
            AddPoint_l2a45cc(outline, {segment.end.x, segment.end.y, 0.0f});
        const UnkEdgeLink_l2a45cc* link;
        if (!stay && Find_l2a45cc(links, polygon, index, &link)) {
            crossed = true;
            if (link->a.Is(polygon, index)) {
                polygon = link->b.polygon;
                index = link->b.index;
            } else {
                polygon = link->a.polygon;
                index = link->a.index;
            }
        } else {
            crossed = false;
            index = next;
        }
        stay = crossed | (index == start.index && polygon == start.polygon);
    } while (index != start.index || (polygon != start.polygon || crossed));

    fn_7100119f98(outline, true);
    return false;
}
