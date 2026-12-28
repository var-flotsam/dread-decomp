// Unit 108: walks a given distance along a 2D polygon's edges from a point on one of them, forward or
// backward, and reports where it stops; it ends early at an edge whose normal is not the wanted one (or
// not upright enough).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "base/spatial/UnkPolygon2D.h"
#include "game/UnkPolygonEdges.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkPolygon2D_710011958c;

// The polygon with the height its corners are reported at.
struct UnkPolygonHeight_l1191d0 {
    u8 pad_0x0[0x28];
    f32 z;  // 0x28
};

static inline f32 Z(const UnkPolygon2D* polygon) {
    return reinterpret_cast<const UnkPolygonHeight_l1191d0*>(polygon)->z;
}

static inline bool IsNear(f32 wanted, f32 value) {
    return wanted - 0.001f <= value && wanted + 0.001f >= value;
}

inline bool IsNear(const CVector2D& wanted, const UnkVec2Result& value) {
    return IsNear(wanted.x, value.x) && IsNear(wanted.y, value.y);
}

void fn_71001191d0(UnkPolygon2D_710011958c* object, u32 vertex, const CVector2D* point, bool forward, f32 distance,
                   void* out_position, void* out_vertex, void* out_fraction, void* out_reached, f32 min_normal_y,
                   void* out_remaining, void* wanted_normal) {
    const UnkPolygon2D* polygon = reinterpret_cast<const UnkPolygon2D*>(object);
    CVector3D* position = static_cast<CVector3D*>(out_position);
    u32* stop_vertex = static_cast<u32*>(out_vertex);
    f32* fraction = static_cast<f32*>(out_fraction);
    bool* reached = static_cast<bool*>(out_reached);
    f32* left = static_cast<f32*>(out_remaining);
    const CVector2D* wanted = static_cast<const CVector2D*>(wanted_normal);

    f32 x = point->x;
    f32 y = point->y;
    f32 remaining = distance;
    while (distance < 0.0f || remaining > 0.0f) {
        UnkSegment2D edge = polygon_edges::EdgeAt(polygon, vertex);
        u32 next = vertex + 1;
        if (wanted) {
            if (!IsNear(*wanted, fn_7100125e78(&edge)))
                return;
        } else {
            if (fn_7100125e78(&edge).y < min_normal_y)
                return;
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

        f32 length = 0.0f;
        if (distance >= 0.0f) {
            f32 dx = x - corner->x;
            f32 dy = y - corner->y;
            length = sqrtf(dx * dx + dy * dy);
            if (length >= remaining) {
                f32 dir_x, dir_y;
                if (forward) {
                    dir_x = edge.end.x - edge.start.x;
                    dir_y = edge.end.y - edge.start.y;
                } else {
                    dir_x = edge.start.x - edge.end.x;
                    dir_y = edge.start.y - edge.end.y;
                }
                f32 edge_length = sqrtf(dir_x * dir_x + dir_y * dir_y);
                if (position)
                    *position = CVector3D{x + remaining * (dir_x / edge_length), y + remaining * (dir_y / edge_length),
                                          Z(polygon)};
                if (stop_vertex)
                    *stop_vertex = vertex;
                if (fraction) {
                    *fraction = remaining / edge_length;
                    if (forward)
                        *fraction = 1.0f - *fraction;
                }
                if (reached)
                    *reached = true;
                if (left)
                    *left = 0.0f;
                return;
            }
        }
        if (!more)
            return;
        if (distance >= 0.0f)
            remaining -= length;

        if (position)
            *position = CVector3D{corner->x, corner->y, Z(polygon)};
        if (stop_vertex)
            *stop_vertex = vertex;
        if (fraction)
            *fraction = forward ? 1.0f : 0.0f;
        if (reached)
            *reached = false;
        if (left)
            *left = remaining;

        if (forward)
            vertex = polygon_edges::EdgeCount(polygon) - 1 == vertex ? 0 : next;
        else
            vertex = vertex == 0 ? polygon_edges::EdgeCount(polygon) - 1 : vertex - 1;
        x = corner->x;
        y = corner->y;
    }
}
