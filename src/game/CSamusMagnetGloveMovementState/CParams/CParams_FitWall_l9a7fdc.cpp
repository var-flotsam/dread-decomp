// CSamusMagnetGloveMovementState::CParams unit (tools/tu_map.py unit 1466): pulls the ends of a magnet ceiling segment
// in along its direction, by 42 units, or by 50 when the segment is 100 long, except at an end where the next
// surface of the polygon is a wall or a 45-degree slope.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/UnkNoArg.h"
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkPolygonEdges.h"
#include "types.h"

using base::math::CVector2D;
using polygon_edges::EdgeAt;
using polygon_edges::EdgeCount;

struct UnkStruct_0x48;

static inline bool Near(f32 value, f32 target, f32 tolerance) {
    return value - tolerance <= target && value + tolerance >= target;
}

// The edge after edge i; for the last edge of an open polygon, a zero-length one at its end.
static inline UnkSegment2D NextEdge(const UnkPolygon2D* polygon, u32 i) {
    if (!polygon->closed && EdgeCount(polygon) - 1 <= i) {
        UnkSegment2D last = EdgeAt(polygon, i);
        return UnkSegment2D(last.end, last.end);
    }
    return EdgeAt(polygon, EdgeCount(polygon) - 1 == i ? 0 : i + 1);
}

static inline f32 Dot(const UnkVec2Result& a, f32 x, f32 y) {
    return a.x * x + a.y * y;
}

// How far to pull in the end next to a surface with this normal: 42 units for a wall or a 45-degree slope under the
// glove, `inset` for any other.
static inline f32 InsetAt(const UnkVec2Result& normal, f32 inset) {
    if (Near(fabsf(Dot(normal, 1.0f, 0.0f)), 1.0f, 0.1f))
        return 42.0f;
    f32 cos = Dot(normal, 0.0f, -1.0f);
    if (!Near(cos, 1.0f, 0.1f) && Near(acosf(cos), 0.785398185f, 0.1f))
        return 42.0f;
    return inset;
}

static inline void SetPoints(UnkSegment2D* seg, const CVector2D& start, const CVector2D& end) {
    seg->start.x = start.x;
    seg->start.y = start.y;
    seg->end.x = end.x;
    seg->end.y = end.y;
    seg->field_0x10 = -1.0f;
}

UnkSegment2D fn_71009a7fdc(UnkNoArg, const UnkSegment2D* seg, const UnkStruct_0x48* polygon, u32 index,
                           const CVector2D* dir) {
    const UnkPolygon2D* edges = reinterpret_cast<const UnkPolygon2D*>(polygon);
    UnkSegment2D result;  // field_0x14 is unset in the original
    SetPoints(&result, seg->start, seg->end);

    const f32 inset = Near(fn_7100125fbc(seg), 100.0f, 0.001f) ? 50.0f : 42.0f;
    f32 start_inset = inset;
    f32 end_inset = inset;
    if (edges->closed || index < EdgeCount(edges) - 1) {
        UnkSegment2D next = NextEdge(edges, index);
        end_inset = InsetAt(fn_7100125e78(&next), inset);
    }
    if ((index != 0) | (edges->closed != 0)) {
        UnkSegment2D prev = EdgeAt(edges, (index != 0 ? index : EdgeCount(edges)) - 1);
        start_inset = InsetAt(fn_7100125e78(&prev), inset);
    }

    const CVector2D start_offset = {start_inset * dir->x, start_inset * dir->y};
    const CVector2D end_offset = {end_inset * dir->x, end_inset * dir->y};
    result.start = CVector2D{start_offset.x + seg->start.x, start_offset.y + seg->start.y};
    result.end = CVector2D{seg->end.x - end_offset.x, seg->end.y - end_offset.y};
    result.field_0x10 = -1.0f;
    return result;
}
