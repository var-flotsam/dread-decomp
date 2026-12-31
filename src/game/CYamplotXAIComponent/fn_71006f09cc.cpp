// CYamplotXAIComponent's unit: the edge after the one a polygon handle names (wrapping to edge 0).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/UnkSegment2D.h"
#include "base/spatial/UnkPolygon2D.h"
#include "game/UnkPolygonEdges.h"
#include "game/UnkTU109.h"
#include "types.h"

using polygon_edges::EdgeAt;
using polygon_edges::EdgeCount;

// The edge after edge i; past the end of an open polygon, a zero-length one at its end.
static inline UnkSegment2D NextEdge(const UnkPolygon2D* polygon, u32 i) {
    if (!polygon->closed && EdgeCount(polygon) - 1 <= i) {
        UnkSegment2D last = EdgeAt(polygon, i);
        return UnkSegment2D(last.end, last.end);
    }
    return EdgeAt(polygon, EdgeCount(polygon) - 1 == i ? 0 : i + 1);
}

UnkSegment2D fn_71006f09cc(UnkPool_0x48* pool, u32 handle) {
    const UnkPolygon2D* polygon = reinterpret_cast<const UnkPolygon2D*>(ResolveHandleToPoolSlot(pool, handle));
    return NextEdge(polygon, handle & 0xffff);
}
