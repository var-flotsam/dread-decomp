// Unit 108: walks a distance along a 2D polygon's edges from a point, forward or backward, counting only from
// the edge that holds a given point; false when an edge's normal is not the wanted one (if one is given).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "base/spatial/UnkPolygon2D.h"
#include "game/UnkPolygonEdges.h"
#include "types.h"

using base::math::CVector2D;

struct UnkPolygon2D_71001196d8;

static inline bool IsNear(f32 wanted, f32 value) {
    return wanted - 0.001f <= value && wanted + 0.001f >= value;
}

bool fn_7100119800(UnkPolygon2D_71001196d8* object, u32 vertex, const CVector2D* point, bool forward, f32 distance,
                   void* from, void* wanted_normal) {
    const UnkPolygon2D* polygon = reinterpret_cast<const UnkPolygon2D*>(object);
    const CVector2D* mark = static_cast<const CVector2D*>(from);
    const CVector2D* wanted = static_cast<const CVector2D*>(wanted_normal);
    f32 x = point->x;
    f32 y = point->y;
    bool counting = false;
    while (distance > 0.0f) {
        UnkSegment2D edge = polygon_edges::EdgeAt(polygon, vertex);
        u32 next = vertex + 1;
        if (wanted) {
            UnkVec2Result normal = fn_7100125e78(&edge);
            if (!IsNear(wanted->x, normal.x) || !IsNear(wanted->y, normal.y))
                return false;
        }

        u8 closed = polygon->closed;
        const CVector2D* corner;
        bool more;
        if (forward) {
            corner = &edge.end;
            more = closed || polygon_edges::EdgeCount(polygon) - 1 > vertex;
        } else {
            corner = &edge.start;
            more = vertex != 0 || closed;
        }
        if (!more)
            break;
        if (forward)
            vertex = polygon_edges::EdgeCount(polygon) - 1 == vertex ? 0 : next;
        else
            vertex = vertex == 0 ? polygon_edges::EdgeCount(polygon) - 1 : vertex - 1;

        if (counting || fn_7100125c64(&edge, mark, false, 0.1f)) {
            f32 dx = x - corner->x;
            f32 dy = y - corner->y;
            distance -= sqrtf(dx * dx + dy * dy);
            counting = true;
        }
        x = corner->x;
        y = corner->y;
    }
    return true;
}
