#pragma once

// The edges of a 2D polygon as the checks of its corners walk them: how many there are, one of them, and the
// one before it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/UnkSegment2D.h"
#include "base/spatial/UnkPolygon2D.h"
#include "types.h"

namespace polygon_edges {

static inline u32 EdgeCount(const UnkPolygon2D* p) {
    return p->count - (!p->closed & (p->count != 0));
}

static inline UnkSegment2D EdgeAt(const UnkPolygon2D* p, u32 i) {
    const UnkPolygonVertex* v = p->vertices;
    return UnkSegment2D(v[i].pos, (i == p->count - 1 ? v[0] : v[i + 1]).pos);
}

// The edge before edge i; for the first edge of an open polygon, a zero-length one at its start.
static inline UnkSegment2D PrevEdge(const UnkPolygon2D* p, u32 i) {
    if ((i != 0) | (p->closed != 0))
        return EdgeAt(p, (i != 0 ? i : EdgeCount(p)) - 1);
    UnkSegment2D first = EdgeAt(p, 0);
    return UnkSegment2D(first.start, first.start);
}

}  // namespace polygon_edges
