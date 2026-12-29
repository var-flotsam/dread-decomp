// Unit 365 (navmesh::CNavMeshGenerator): adds to a set the polygons that no portal touches as they are, and
// for each portal the outline traced from it either way, unless the set has an edge there already.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkPolygonArray_710028f12c.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkNavGenerator_ovb0229;
struct UnkPolygon_l28e928;

inline const UnkVec2Result& EndOf_l28e928(const UnkSegment2D& segment) {
    return reinterpret_cast<const UnkVec2Result&>(segment.end);
}

inline const CVector2D& XY_l28e928(const UnkVec2Result& v) {
    return reinterpret_cast<const CVector2D&>(v);
}

// A portal between two polygons. Each side is an edge of a polygon, or a free point when there is no polygon.
struct UnkPortal_l28e928 {
    UnkPolygon_710028f12c* polygon_a;
    u32 edge_a;
    UnkPolygon_710028f12c* polygon_b;
    u32 edge_b;
    UnkVec2Result point_a;
    UnkVec2Result point_b;
    UnkPortal_l28e928* next;  // 0x30

    UnkVec2Result PointA() const { return polygon_a ? EndOf_l28e928(polygon_a->Edge(edge_a)) : point_a; }
    UnkVec2Result PointB() const { return polygon_b ? EndOf_l28e928(polygon_b->Edge(edge_b)) : point_b; }
};
static_assert(__builtin_offsetof(UnkPortal_l28e928, next) == 0x30, "UnkPortal_l28e928 layout");

struct UnkPortalList_l28e928 {
    u8 pad_0x0[0x8];
    u32 count;                // 0x8
    UnkPortal_l28e928* head;  // 0x10

    // Whether one of the portals has the polygon on either side.
    bool Touches(const UnkPolygon_710028f12c* polygon) const {
        bool found = false;
        for (UnkPortal_l28e928* portal = head; portal; portal = portal->next) {
            if (portal->polygon_a == polygon || portal->polygon_b == polygon)
                found = true;
        }
        return found;
    }
};

// Traces an outline from the portal on, or the other way.
u32 fn_71002a3fb0(UnkNavGenerator_ovb0229* self, UnkPortalList_l28e928* portals, UnkPolygon_l28e928* outline,
                  UnkPortal_l28e928* portal, bool reverse, bool);

u32 fn_710028e928(UnkNavGenerator_ovb0229* self, u8* region, u8* part_a, u8* part_b) {
    UnkPolygonArray_710028f12c* polygons = reinterpret_cast<UnkPolygonArray_710028f12c*>(region);
    UnkPortalList_l28e928* portals = reinterpret_cast<UnkPortalList_l28e928*>(part_a);
    UnkPolygonArray_710028f12c* out = reinterpret_cast<UnkPolygonArray_710028f12c*>(part_b);
    if (portals->count == 0) {
        for (UnkPolygon_710028f12c *polygon = polygons->data, *end = polygon + polygons->count; polygon != end;
             ++polygon) {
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
        return 0;
    }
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
    UnkPortal_l28e928* portal = portals->head;
    while (portal) {
        UnkSegment2D forward(XY_l28e928(portal->PointA()), XY_l28e928(portal->PointB()));
        if (!out->HasEdge(forward)) {
            UnkPolygon_710028f12c outline;
            fn_71002a3fb0(self, portals, reinterpret_cast<UnkPolygon_l28e928*>(&outline), portal, false, false);
            out->Add(outline);
        }
        UnkSegment2D backward(XY_l28e928(portal->PointB()), XY_l28e928(portal->PointA()));
        if (!out->HasEdge(backward)) {
            UnkPolygon_710028f12c outline;
            fn_71002a3fb0(self, portals, reinterpret_cast<UnkPolygon_l28e928*>(&outline), portal, true, false);
            out->Add(outline);
        }
        portal = portal->next;
    }
    return 0;
}
