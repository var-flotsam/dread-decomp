// Unit 365: whether a 2D polygon (open or closed) turns the same way at every corner: each edge's direction
// against the previous edge's unit normal.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVectorOps.h"
#include "base/math/UnkSegment2D.h"
#include "base/spatial/UnkPolygon2D.h"
#include "game/UnkPolygonEdges.h"
#include "types.h"

using base::math::CVector2D;

bool fn_7100289344(const UnkPolygon2D* self) {
    for (u32 i = 0; i < polygon_edges::EdgeCount(self); ++i) {
        UnkSegment2D edge = polygon_edges::EdgeAt(self, i);
        CVector2D dir = edge.end - edge.start;
        Normalize(dir);
        UnkSegment2D prev = polygon_edges::PrevEdge(self, i);
        UnkVec2Result normal = fn_7100125e78(&prev);
        if (dir.x * normal.x + dir.y * normal.y < -0.001f)
            return false;
    }
    return true;
}
