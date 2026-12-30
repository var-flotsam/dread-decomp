// Unit 365 (navmesh::CNavMeshGenerator): adds every polygon of a list but one to a set as an outline (the end
// point of each of its edges, flattened).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkNoArg.h"
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkPolygonArray_710028f12c.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

void fn_710028e71c(UnkNoArg, const UnkPolygonArray_710028f12c* polygons, const UnkPolygon_710028f12c* skip,
                   UnkPolygonArray_710028f12c* out) {
    for (const UnkPolygon_710028f12c *polygon = polygons->data, *end = polygon + polygons->count; polygon != end;
         ++polygon) {
        if (polygon != skip) {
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
}
