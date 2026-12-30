// Unit 365 (navmesh::CNavMeshGenerator): joins a polygon to a set of polygons and traces the outlines of the
// joined polygons into a second set.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkNoArg.h"
#include "base/UnkVtableList.h"
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/UnkScaleTolerance.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkPolygonArray_710028f12c.h"
#include "game/UnkTU108.h"
#include "game/UnkTU365.h"
#include "game/UnkTU365_Lists.h"
#include "game/UnkTileOutline.h"
#include "game/UnkTilePoint.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkPathCopy_b0255;
struct UnkPolygonSet_l28f12c;
struct UnkPolygon_l28f12c;

extern char g_unk_7101a20fd0[];

// Adds every polygon but `skip` to `out` as an outline.
void fn_710028e71c(UnkNoArg, const UnkPolygonArray_710028f12c* polygons, const UnkPolygon_710028f12c* skip,
                   UnkPolygonArray_710028f12c* out);

// Where two polygons meet: an edge of each, and the point where both edges end.
struct UnkPortal_l28dbe0 {
    UnkPolygon_710028f12c* polygon_a;
    u32 edge_a;
    UnkPolygon_710028f12c* polygon_b;
    u32 edge_b;
    CVector2D point;          // 0x1c
    UnkPortal_l28dbe0* next;  // 0x28

    UnkPortal_l28dbe0(UnkPolygon_710028f12c* a, u32 ea, UnkPolygon_710028f12c* b, u32 eb, const CVector2D& p)
        : polygon_a(a), edge_a(ea), polygon_b(b), edge_b(eb), point(p), next(nullptr) {}

    UnkSegment2D EdgeA() const { return polygon_a->Edge(edge_a); }
    UnkSegment2D EdgeB() const { return polygon_b->Edge(edge_b); }
    // Whether its point is `p`.
    bool IsAt(const CVector2D& p) const {
        return point.x - g_unk_7101647774 <= p.x && point.x + g_unk_7101647774 >= p.x &&
               point.y - g_unk_7101647774 <= p.y && point.y + g_unk_7101647774 >= p.y;
    }
};
static_assert(sizeof(UnkPortal_l28dbe0) == 0x30, "UnkPortal_l28dbe0 layout");

struct UnkPortals_l28dbe0 : base::UnkVtableList<UnkPortal_l28dbe0> {
    UnkPortals_l28dbe0() {
        vtable = g_unk_7101a20fd0 + 0x10;
        count = 0;
        head = nullptr;
        tail = nullptr;
        allocator = GetDefaultAllocator();
        flags = 0x13;
    }

    // What the destructor does. The original has it once on each of the function's three ways out, where a
    // destructor would leave one copy that they share.
    void Destroy() {
        vtable = g_unk_7101a20fd0 + 0x10;
        for (UnkPortal_l28dbe0* portal = head; portal;) {
            UnkPortal_l28dbe0* next = portal->next;
            allocator->Free(portal);
            portal = next;
        }
    }

    // Whether one of the portals has the polygon on either side.
    bool Touches(const UnkPolygon_710028f12c* polygon) const {
        bool found = false;
        for (UnkPortal_l28dbe0* portal = head; portal; portal = portal->next) {
            if (portal->polygon_a == polygon || portal->polygon_b == polygon)
                found = true;
        }
        return found;
    }

    // The place in the list of the first portal at the point, or -1.
    s32 IndexOf(const CVector2D& point) const {
        u32 index = 0;
        for (UnkPortal_l28dbe0* portal = head; portal; portal = portal->next) {
            if (portal->IsAt(point))
                return index;
            ++index;
        }
        return -1;
    }

    void Add(UnkPolygon_710028f12c* a, u32 edge_a, UnkPolygon_710028f12c* b, u32 edge_b, const CVector2D& point) {
        void* memory = allocator->Allocate(sizeof(UnkPortal_l28dbe0), 8, flags);
        if (memory)
            PushBack(new (memory) UnkPortal_l28dbe0(a, edge_a, b, edge_b, point));
    }
};

// Never emptied here: the original has no destructor call for it.
struct UnkCorners_l28dbe0 : base::UnkVtableList<UnkNode30_l291390> {
    UnkCorners_l28dbe0() {
        vtable = g_unk_7101a20f68 + 0x10;
        count = 0;
        head = nullptr;
        tail = nullptr;
        allocator = GetDefaultAllocator();
        flags = 0x13;
    }
};

// Traces the outlines of the polygons that the portals join into `out`.
u32 fn_710028f12c(UnkNavGenerator_ovb0229* self, UnkPolygonArray_710028f12c* polygons, UnkPortals_l28dbe0* portals,
                  UnkPolygonArray_710028f12c* out);

inline bool IsNear_l28dbe0(f32 a, f32 b, f32 tolerance) {
    return a - tolerance <= b && a + tolerance >= b;
}

// Whether `a` lies within one unit of `b` on both axes.
inline bool IsNearPoint_l28dbe0(const CVector2D& a, const CVector2D& b) {
    return IsNear_l28dbe0(a.x, b.x, 1.0f) && IsNear_l28dbe0(a.y, b.y, 1.0f);
}

// The edge after edge i; for the last edge of an open polygon, a zero-length one at its end.
inline UnkSegment2D NextEdge_l28dbe0(const UnkPolygon_710028f12c* polygon, u32 i) {
    if (polygon->closed || i < polygon->EdgeCount() - 1)
        return polygon->Edge(i == polygon->EdgeCount() - 1 ? 0 : i + 1);
    UnkSegment2D last = polygon->Edge(i);
    return UnkSegment2D(last.end, last.end);
}

inline const CVector2D& XY_l28dbe0(const UnkVec2Result& v) {
    return reinterpret_cast<const CVector2D&>(v);
}

// The sum of the normals of the two edges at a corner.
inline CVector2D CornerNormal_l28dbe0(const UnkSegment2D& edge, const UnkSegment2D& next) {
    return XY_l28dbe0(fn_7100125e78(&edge)) + XY_l28dbe0(fn_7100125e78(&next));
}

// Whether two corners at the same point are joined: their normals point apart or are nearly square to each
// other, or the edge out of one runs back along the edge into the other.
static inline bool Joins_l28dbe0(const UnkSegment2D& a, const UnkSegment2D& next_a, const UnkSegment2D& b,
                          const UnkSegment2D& next_b) {
    f32 dot = Dot(CornerNormal_l28dbe0(a, next_a), CornerNormal_l28dbe0(b, next_b));
    return dot <= 0.0f || IsNear_l28dbe0(dot, 0.0f, 0.2f) ||
           (IsNearPoint_l28dbe0(next_a.end, b.start) && IsNearPoint_l28dbe0(next_a.start, b.end)) ||
           (IsNearPoint_l28dbe0(next_b.end, a.start) && IsNearPoint_l28dbe0(next_b.start, a.end));
}

inline void Resize_l28dbe0(UnkPolygonArray_710028f12c* set, u32 n) {
    if (n < set->count) {
        for (u32 i = n; i < set->count; ++i)
            set->data[i].~UnkPolygon_710028f12c();
    } else {
        set->Reserve(n);
        for (u32 i = set->count; i < n; ++i)
            new (&set->data[i]) UnkPolygon_710028f12c();
    }
    set->count = n;
    set->field_0x38 = true;
}

// Nothing is done when the set has the polygon already. When it has it with the vertices in the opposite order,
// `out` gets the other polygons. Otherwise the polygon is added to the set, and `out` gets the outlines traced
// where its corners join those of the others. When they join nowhere, the polygon is taken out again, `out` gets
// the rest and the result is false. With `keep` the polygon stays in the set and `out` is left alone.
bool fn_710028dbe0(UnkNavGenerator_ovb0229* self, UnkPolygon_l28f12c* outline, UnkPolygonArray_710028f12c** out,
                   UnkPolygonArray_710028f12c** set, bool keep) {
    UnkPolygon_710028f12c* polygon = reinterpret_cast<UnkPolygon_710028f12c*>(outline);
    bool done = false;
    for (u32 i = 0; i < (*set)->count; ++i) {
        bool same = fn_7100118ef0(reinterpret_cast<UnkPathCopy_b0255*>(&(*set)->data[i]), polygon);
        done |= same;
        if (same)
            break;
    }

    if (!done) {
        for (s32 i = 0; i < static_cast<s32>((*set)->count); ++i) {
            UnkPolygon_710028f12c* other = &(*set)->data[i];
            if (polygon->EdgeCount() != other->EdgeCount())
                continue;
            bool reversed = false;
            if (other->EdgeCount() == 0) {
                reversed = true;
            } else {
                for (s32 first = 0; first < static_cast<s32>(other->vertices.count); ++first) {
                    if (!IsNearPoint_l28dbe0(other->Position(first), polygon->Position(0)))
                        continue;
                    // The other's vertices from here back against the polygon's from the first on.
                    s32 at = first;
                    s32 matching = 0;
                    for (; matching < static_cast<s32>(polygon->vertices.count); ++matching) {
                        if (!IsNearPoint_l28dbe0(other->Position(at), polygon->Position(matching)))
                            break;
                        at = (at < 1 ? static_cast<s32>(other->vertices.count) : at) - 1;
                    }
                    bool all = matching == static_cast<s32>(polygon->vertices.count);
                    reversed |= all;
                    if (all)
                        break;
                }
            }
            if (reversed) {
                fn_710028e71c(UnkNoArg(), *set, other, *out);
                return true;
            }
        }
    }

    if (!done) {
        (*set)->Add(*polygon);
        const u32 last = (*set)->count - 1;
        UnkPolygon_710028f12c* added = &(*set)->data[last];
        UnkPortals_l28dbe0 portals;
        UnkPolygonArray_710028f12c* polygons = *set;
        for (u32 i = 0; i < polygons->count; ++i) {
            UnkPolygon_710028f12c* other = &polygons->data[i];
            if (added == other)
                continue;
            for (u32 e = 0; e < other->EdgeCount(); ++e) {
                UnkSegment2D edge = other->Edge(e);
                for (u32 a = 0; a < added->EdgeCount(); ++a) {
                    UnkSegment2D added_edge = added->Edge(a);
                    if (!IsNearPoint_l28dbe0(added_edge.end, edge.end))
                        continue;
                    UnkSegment2D next_edge = NextEdge_l28dbe0(other, e);
                    UnkSegment2D next_added = NextEdge_l28dbe0(added, a);
                    if (Joins_l28dbe0(edge, next_edge, added_edge, next_added)) {
                        CVector2D point = added_edge.end;
                        if (portals.IndexOf(point) < 0)
                            portals.Add(other, e, added, a, point);
                    }
                }
            }
        }

        if (keep) {
            portals.Destroy();
            return false;
        }
        if (portals.count == 0) {
            Resize_l28dbe0(*set, (*set)->count - 1);
            UnkCorners_l28dbe0 corners;
            fn_710028e928(self, reinterpret_cast<u8*>(*set), reinterpret_cast<u8*>(&corners),
                          reinterpret_cast<u8*>(*out));
            portals.Destroy();
        } else {
            fn_710028f12c(self, *set, &portals, *out);
            portals.Destroy();
            done = true;
        }
    }
    return done;
}

// Traces an outline from the portal on.
bool fn_71002a45cc(UnkNavGenerator_ovb0229* self, UnkPortals_l28dbe0* portals, UnkPolygon_l28f12c* outline,
                   UnkPortal_l28dbe0* portal, bool);
// Whether the outline is to be added to the set.
bool fn_71002a4814(UnkNoArg, UnkPolygon_l28f12c* outline, UnkPolygonSet_l28f12c* polygons);

u32 fn_710028f12c(UnkNavGenerator_ovb0229* self, UnkPolygonArray_710028f12c* polygons, UnkPortals_l28dbe0* portals,
                  UnkPolygonArray_710028f12c* out) {
    if (portals->count == 0)
        return 1;
    for (UnkPolygon_710028f12c *polygon = polygons->data, *end = polygon + polygons->count; polygon != end;
         ++polygon) {
        if (!portals->Touches(polygon)) {
            UnkPolygon_710028f12c outline;
            for (u32 i = 0; i < polygon->EdgeCount(); ++i) {
                UnkSegment2D edge = polygon->Edge(i);
                CVector2D position = edge.end;
                CVector3D point = {position.x, position.y, 0.0f};
                outline.AddVertex(point);
            }
            outline.SetClosed();
            out->Add(outline);
        }
    }
    UnkPortal_l28dbe0* portal = portals->head;
    while (portal) {
        UnkSegment2D forward(portal->EdgeA().end, portal->EdgeB().end);
        if (!out->HasEdge(forward)) {
            UnkPolygon_710028f12c outline;
            fn_71002a45cc(self, portals, reinterpret_cast<UnkPolygon_l28f12c*>(&outline), portal, false);
            if (fn_71002a4814(UnkNoArg(), reinterpret_cast<UnkPolygon_l28f12c*>(&outline),
                              reinterpret_cast<UnkPolygonSet_l28f12c*>(out)))
                out->Add(outline);
        }
        UnkSegment2D backward(portal->EdgeB().end, portal->EdgeA().end);
        if (!out->HasEdge(backward)) {
            UnkPolygon_710028f12c outline;
            fn_71002a45cc(self, portals, reinterpret_cast<UnkPolygon_l28f12c*>(&outline), portal, false);
            if (fn_71002a4814(UnkNoArg(), reinterpret_cast<UnkPolygon_l28f12c*>(&outline),
                              reinterpret_cast<UnkPolygonSet_l28f12c*>(out)))
                out->Add(outline);
        }
        portal = portal->next;
    }
    return 0;
}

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

inline void AddPoint_l2a45cc(UnkNavGenerator_ovb0229*, UnkTileOutline* outline, UnkTilePoint&& point) {
    fn_7100118b94(outline, reinterpret_cast<UnkVec3_71003e6530*>(&point));
}

static inline const CVector2D& LastPoint_l2a45cc(UnkTileOutline* outline) {
    return *static_cast<const CVector2D*>(
        fn_7100118950(reinterpret_cast<UnkPointSet_b61*>(outline), outline->points.count - 1));
}

static inline bool Find_l2a45cc(const UnkEdgeLinks_l2a45cc* links, const UnkTileOutline* polygon, u32 index,
                                const UnkEdgeLink_l2a45cc** out) {
    for (UnkEdgeLink_l2a45cc* link = links->head; link; link = link->next)
        if (link->a.Is(polygon, index) || link->b.Is(polygon, index)) {
            *out = link;
            return true;
        }
    return false;
}

// NON_MATCHING(minor): the two sources of one `and` are swapped where the loop's end tests for the start.
bool fn_71002a45cc(UnkNavGenerator_ovb0229* self, UnkPortals_l28dbe0* portals, UnkPolygon_l28f12c* polygon_out,
                   UnkPortal_l28dbe0* portal, bool) {
    const UnkEdgeLinks_l2a45cc* links = reinterpret_cast<const UnkEdgeLinks_l2a45cc*>(portals);
    UnkTileOutline* outline = reinterpret_cast<UnkTileOutline*>(polygon_out);
    const UnkEdgeLink_l2a45cc* from = reinterpret_cast<const UnkEdgeLink_l2a45cc*>(portal);
    outline->points.count = 0;
    outline->field_0x28 = 0.0f;
    outline->field_0x2c = false;
    outline->field_0x2d = true;

    UnkEdgeRef_l2a45cc start = from->a;
    UnkSegment2D first = EdgeOf_l2a45cc(start.polygon, start.index);
    AddPoint_l2a45cc(self, outline, {first.end.x, first.end.y, 0.0f});

    bool crossed;
    u32 index = from->b.index;
    UnkTileOutline* polygon = from->b.polygon;
    bool stay = true;  // the first edge, and one just crossed to, are not crossed from
    do {
        u32 next = NextEdge_l2a45cc(polygon, index);
        UnkSegment2D segment = EdgeOf_l2a45cc(polygon, index);
        const CVector2D& last = LastPoint_l2a45cc(outline);
        if (!(IsNear_l2a45cc(last.x, segment.end.x) && IsNear_l2a45cc(last.y, segment.end.y)))
            AddPoint_l2a45cc(self, outline, {segment.end.x, segment.end.y, 0.0f});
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
