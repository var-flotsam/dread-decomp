#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "base/spatial/UnkPolygon2D.h"
#include "types.h"

struct UnkPolygon_l2a554c {
    UnkPolygonVertex* vertices;
    u32 count;

    UnkSegment2D Edge(u32 i) const {
        return UnkSegment2D(vertices[i].pos, count - 1 == i ? vertices[0].pos : vertices[i + 1].pos);
    }
};

inline const base::math::CVector2D& EndOf_l2a554c(const UnkSegment2D& segment) {
    return segment.end;
}

// Two sides, a and b: each an edge of a polygon, or a free point when there is no polygon.
struct UnkEdgePair_l2a554c {
    UnkPolygon_l2a554c* polygon_a;
    u32 edge_a;
    UnkPolygon_l2a554c* polygon_b;
    u32 edge_b;
    base::math::CVector2D point_a;
    base::math::CVector2D point_b;

    base::math::CVector2D PointA() const { return polygon_a ? EndOf_l2a554c(polygon_a->Edge(edge_a)) : point_a; }
    base::math::CVector2D PointB() const { return polygon_b ? EndOf_l2a554c(polygon_b->Edge(edge_b)) : point_b; }
};
