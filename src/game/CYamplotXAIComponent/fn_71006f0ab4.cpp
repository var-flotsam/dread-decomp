// CYamplotXAIComponent's unit: the edge before the one a polygon handle names (the last edge for edge 0).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "base/spatial/UnkPolygon2D.h"
#include "game/UnkTU109.h"
#include "types.h"

using base::math::CVector2D;

static inline u32 EdgeCount(const UnkPolygon2D* p) {
    return p->count - (!p->closed & (p->count != 0));
}

static inline UnkSegment2D EdgeAt(const UnkPolygon2D* p, u32 i) {
    return UnkSegment2D(p->vertices[i].pos, (i == p->count - 1 ? p->vertices : &p->vertices[i + 1])->pos);
}

UnkSegment2D fn_71006f0ab4(UnkPool_0x48* pool, u32 handle) {
    const UnkPolygon2D* polygon = reinterpret_cast<const UnkPolygon2D*>(ResolveHandleToPoolSlot(pool, handle));
    u32 edge = handle & 0xffff;
    if (polygon->closed || edge != 0) {
        u32 last = edge != 0 ? edge : EdgeCount(polygon);
        return EdgeAt(polygon, last - 1);
    }
    UnkSegment2D first = EdgeAt(polygon, 0);
    return UnkSegment2D(first.start, first.start);
}
