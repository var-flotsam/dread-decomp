// CSamusMagnetGloveMovementState::CParams unit: fits a magnet surface segment to its neighbours on the polygon it
// comes from, by the kind of the surface (wall 0, ceiling 1, 45-degree ceiling 2); any other kind keeps
// the segment as it is.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkNoArg.h"
#include "base/math/CVectorOps.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkTU109.h"
#include "types.h"

using base::math::CVector2D;
using base::math::operator-;
using base::math::operator*;

UnkSegment2D fn_71009a79dc(UnkNoArg, const UnkSegment2D* seg, const UnkStruct_0x48* polygon, u32 index,
                           const CVector2D* dir);
UnkSegment2D fn_71009a7fdc(UnkNoArg, const UnkSegment2D* seg, const UnkStruct_0x48* polygon, u32 index,
                           const CVector2D* dir);
UnkSegment2D fn_71009a8378(UnkNoArg, const UnkSegment2D* seg, const UnkStruct_0x48* polygon, u32 index,
                           const CVector2D* dir);

struct UnkMagnetPolygons_l9a755c {
    u8 pad_0x0[0xa8];
    u8 pool[8];  // 0xa8
};

// The unit direction from the segment's start to its end, or zero for a degenerate one.
static inline CVector2D Direction(const UnkSegment2D* seg) {
    CVector2D dir = seg->end - seg->start;
    f32 length = Length(dir);
    if (length != 0.0f)
        dir = dir * (1.0f / length);
    return dir;
}

// A segment with the same points, its length not worked out yet.
static inline UnkSegment2D SamePoints(const UnkSegment2D* seg) {
    UnkSegment2D result;
    result.start.x = seg->start.x;
    result.start.y = seg->start.y;
    result.end.x = seg->end.x;
    result.end.y = seg->end.y;
    result.field_0x10 = -1.0f;
    return result;
}

// `handle` names an edge: the polygon it belongs to and, in the low half, the edge's index there.
UnkSegment2D fn_71009a755c(UnkNoArg, const UnkSegment2D* seg, UnkMagnetPolygons_l9a755c* polygons, const u32* handle,
                           const s32* surface) {
    const CVector2D dir = Direction(seg);
    const UnkStruct_0x48* polygon =
        ResolveHandleToPoolSlot(reinterpret_cast<UnkPool_0x48*>(polygons->pool), *handle);
    const u32 index = *handle & 0xffff;
    switch (*surface) {
    case 0:
        return fn_71009a79dc(UnkNoArg(), seg, polygon, index, &dir);
    case 1:
        return fn_71009a7fdc(UnkNoArg(), seg, polygon, index, &dir);
    case 2:
        return fn_71009a8378(UnkNoArg(), seg, polygon, index, &dir);
    }
    return SamePoints(seg);
}
