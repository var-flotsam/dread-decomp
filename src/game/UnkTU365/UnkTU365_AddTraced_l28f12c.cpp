// Unit 365 (navmesh::CNavMeshGenerator): adds to a set the polygons that no portal touches as they are, and
// for each portal the outlines traced from it, unless the set has them already.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkNoArg.h"
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkPolygonArray_710028f12c.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkNavGenerator_ovb0229;
struct UnkPolygon_l28f12c;
struct UnkPolygonSet_l28f12c;

// Where two polygons meet: an edge of each.
struct UnkPortal_l28f12c {
    UnkPolygon_710028f12c* polygon_a;
    u32 edge_a;
    UnkPolygon_710028f12c* polygon_b;
    u32 edge_b;
    u8 pad_0x20[0x8];
    UnkPortal_l28f12c* next;  // 0x28

    UnkSegment2D EdgeA() const { return polygon_a->Edge(edge_a); }
    UnkSegment2D EdgeB() const { return polygon_b->Edge(edge_b); }
};
static_assert(__builtin_offsetof(UnkPortal_l28f12c, next) == 0x28, "UnkPortal_l28f12c layout");

struct UnkPortalList_l28f12c {
    u8 pad_0x0[0x8];
    u32 count;                // 0x8
    UnkPortal_l28f12c* head;  // 0x10

    // Whether one of the portals has the polygon on either side.
    bool Touches(const UnkPolygon_710028f12c* polygon) const {
        bool found = false;
        for (UnkPortal_l28f12c* portal = head; portal; portal = portal->next) {
            if (portal->polygon_a == polygon || portal->polygon_b == polygon)
                found = true;
        }
        return found;
    }
};

// Traces an outline from the portal on.
bool fn_71002a45cc(UnkNavGenerator_ovb0229* self, UnkPortalList_l28f12c* portals, UnkPolygon_l28f12c* outline,
                   UnkPortal_l28f12c* portal, bool);
// Whether the outline is to be added to the set.
bool fn_71002a4814(UnkNoArg, UnkPolygon_l28f12c* outline, UnkPolygonSet_l28f12c* polygons);

u32 fn_710028f12c(UnkNavGenerator_ovb0229* self, UnkPolygonSet_l28f12c* region, UnkPortalList_l28f12c* portals,
                  UnkPolygonSet_l28f12c* outlines) {
    UnkPolygonArray_710028f12c* polygons = reinterpret_cast<UnkPolygonArray_710028f12c*>(region);
    UnkPolygonArray_710028f12c* out = reinterpret_cast<UnkPolygonArray_710028f12c*>(outlines);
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
    UnkPortal_l28f12c* portal = portals->head;
    while (portal) {
        UnkSegment2D forward(portal->EdgeA().end, portal->EdgeB().end);
        if (!out->HasEdge(forward)) {
            UnkPolygon_710028f12c outline;
            fn_71002a45cc(self, portals, reinterpret_cast<UnkPolygon_l28f12c*>(&outline), portal, false);
            if (fn_71002a4814(UnkNoArg(), reinterpret_cast<UnkPolygon_l28f12c*>(&outline), outlines))
                out->Add(outline);
        }
        UnkSegment2D backward(portal->EdgeB().end, portal->EdgeA().end);
        if (!out->HasEdge(backward)) {
            UnkPolygon_710028f12c outline;
            fn_71002a45cc(self, portals, reinterpret_cast<UnkPolygon_l28f12c*>(&outline), portal, false);
            if (fn_71002a4814(UnkNoArg(), reinterpret_cast<UnkPolygon_l28f12c*>(&outline), outlines))
                out->Add(outline);
        }
        portal = portal->next;
    }
    return 0;
}
