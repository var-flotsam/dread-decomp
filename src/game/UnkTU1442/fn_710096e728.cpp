// Unit 1442: the edge of a 2D polygon next to edge `i`, the following one when `forward` and the previous
// one otherwise; past the end of an open polygon it is the degenerate segment at that end.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkPolygon2D_l96e728.h"
#include "types.h"

using base::math::CVector2D;

// The edge after edge i; past the end of an open polygon, a zero-length one at its end.
static inline UnkSegment2D NextEdge(const UnkPolygon2D_l96e728* polygon, u32 i) {
    if (!polygon->closed && polygon->EdgeCount() - 1 <= i) {
        UnkSegment2D last = polygon->Edge(i);
        return UnkSegment2D(last.end, last.end);
    }
    return polygon->Edge(polygon->EdgeCount() - 1 == i ? 0 : i + 1);
}

UnkSegment2D fn_710096e728(const UnkPolygon2D_l96e728* polygon, u32 i, bool forward) {
    bool closed = polygon->closed != 0;
    if (forward)
        return NextEdge(polygon, i);
    if ((i != 0) | closed)
        return polygon->Edge((i != 0 ? i : polygon->EdgeCount()) - 1);
    UnkSegment2D first = polygon->Edge(0);
    return UnkSegment2D(first.start, first.start);
}
