// Unit 108: walks a distance along a 2D polygon's edges from a point, forward or backward, counting only from
// the edge that holds a given point; false when an edge's normal is not the wanted one (if one is given).
// Names and layouts are placeholders.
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
    if (distance > 0.0f) {
        f32 x = point->x;
        f32 y = point->y;
        bool counting = false;
        do {
            UnkSegment2D edge = polygon_edges::EdgeAt(polygon, vertex);
            u32 next = vertex + 1;
            if (wanted) {
                UnkVec2Result normal = fn_7100125e78(&edge);
                if (!IsNear(wanted->x, normal.x) || !IsNear(wanted->y, normal.y))
                    return false;
            }

            u8 closed = polygon->closed;
            const CVector2D* corner = &edge.start;
            if (forward) {
                if (!closed && polygon_edges::EdgeCount(polygon) - 1 <= vertex)
                    return true;
                vertex = polygon_edges::EdgeCount(polygon) - 1 == vertex ? 0 : next;
                corner = &edge.end;
            } else {
                if (vertex == 0 && !closed)
                    return true;
                vertex = vertex == 0 ? polygon_edges::EdgeCount(polygon) - 1 : vertex - 1;
            }

            counting = counting || fn_7100125c64(&edge, mark, false, 0.1f);
            if (counting) {
                f32 dx = x - corner->x;
                f32 dy = y - corner->y;
                distance -= sqrtf(dx * dx + dy * dy);
            }
            x = corner->x;
            y = corner->y;
        } while (distance > 0.0f);
    }
    return true;
}
