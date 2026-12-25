// Unit 108: whether a point lies on the inner side of an edge of a 2D polygon, within a horizontal reach of
// that edge; optionally the distance to the nearest such edge (measured as asked) and the last such edge.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <float.h>
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "base/spatial/UnkPolygon2D.h"
#include "game/UnkPolygonEdges.h"
#include "game/UnkTU108.h"
#include "types.h"

using base::math::CVector2D;

struct UnkSegment2D_71001262e0;  // a segment's two points (src/game/malloc/fn_71001262e0.cpp)

f32 fn_71001262b4(const UnkSegment2D_71001262e0* seg, const CVector2D* p, CVector2D* closest, f32* t);

static inline UnkSegment2D EdgeAt(const UnkPolygon2D* polygon, u64 i) {
    const UnkPolygonVertex* v = polygon->vertices;
    return UnkSegment2D(v[i].pos, (i == polygon->count - 1 ? v[0] : v[i + 1]).pos);
}

bool fn_71001176e8(UnkShakernautArea_b65a4* area, const CVector2D* pos, u32* out, void* filter, u32 flags, f32 radius) {
    const UnkPolygon2D* polygon = reinterpret_cast<const UnkPolygon2D*>(area);
    f32* nearest = reinterpret_cast<f32*>(out);
    u32* index = static_cast<u32*>(filter);
    if (nearest)
        *nearest = FLT_MAX;

    // Without a distance or an index to report, the first edge in reach is enough.
    bool found = false;
    for (u64 i = 0; i < polygon_edges::EdgeCount(polygon) && (!found || nearest || index); ++i) {
        UnkSegment2D edge = EdgeAt(polygon, i);
        f32 dx = pos->x - edge.start.x;
        f32 dy = pos->y - edge.start.y;
        f32 length = sqrtf(dx * dx + dy * dy);
        if (length != 0.0f) {
            f32 inverse = 1.0f / length;
            dx *= inverse;
            dy *= inverse;
        }
        UnkVec2Result normal = fn_7100125e78(&edge);
        if (dx * normal.x + dy * normal.y >= -0.001f && edge.start.x <= pos->x + radius &&
            edge.end.x >= pos->x - radius) {
            if (nearest) {
                f32 distance = -1.0f;
                switch (flags) {
                    case 0:
                        distance = fn_71001262b4(reinterpret_cast<const UnkSegment2D_71001262e0*>(&edge), pos,
                                                 nullptr, nullptr);
                        break;
                    case 1:
                        distance = fabsf((edge.start.y + edge.end.y) * 0.5f - pos->y);
                        break;
                }
                if (*nearest > distance)
                    *nearest = distance;
            }
            found = true;
            if (index)
                *index = i;
        }
    }
    return found;
}
