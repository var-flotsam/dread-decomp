// CSamusMagnetGloveMovementState::CParams unit (tools/tu_map.py unit 1466): pulls the ends of a magnet wall segment in
// along its direction, by less at an end where the next surface of the polygon is a wall or a 45-degree slope.
// Names and layouts are placeholders.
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

static inline u32 NextIndex(const UnkPolygon2D* polygon, u32 i) {
    return i == EdgeCount(polygon) - 1 ? 0 : i + 1;
}

static inline f32 Dot(const UnkVec2Result& a, const CVector2D& b) {
    return a.x * b.x + a.y * b.y;
}

// Whether a surface with this normal is a wall or a 45-degree slope under the glove.
static inline bool IsWallOrSlope(const UnkVec2Result& normal) {
    if (Near(fabsf(Dot(normal, CVector2D{1.0f, 0.0f})), 1.0f, 0.1f))
        return true;
    f32 cos = Dot(normal, CVector2D{0.0f, -1.0f});
    if (Near(cos, 1.0f, 0.1f))
        return false;
    return Near(acosf(cos), 0.785398185f, 0.1f);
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

    f32 length = fn_7100125fbc(seg);
    f32 inset = Near(length, 100.0f, 0.001f) ? 50.0f : 42.0f;
    f32 start_inset = inset;
    f32 end_inset = inset;
    if (edges->closed || index < EdgeCount(edges) - 1) {
        UnkSegment2D next = EdgeAt(edges, NextIndex(edges, index));
        if (IsWallOrSlope(fn_7100125e78(&next)))
            end_inset = 42.0f;
    }
    if ((index != 0) | (edges->closed != 0)) {
        UnkSegment2D prev = EdgeAt(edges, (index != 0 ? index : EdgeCount(edges)) - 1);
        if (IsWallOrSlope(fn_7100125e78(&prev)))
            start_inset = 42.0f;
    }

    const CVector2D start_offset = {start_inset * dir->x, start_inset * dir->y};
    const CVector2D end_offset = {end_inset * dir->x, end_inset * dir->y};
    result.start = CVector2D{start_offset.x + seg->start.x, start_offset.y + seg->start.y};
    result.end = CVector2D{seg->end.x - end_offset.x, seg->end.y - end_offset.y};
    result.field_0x10 = -1.0f;
    return result;
}
