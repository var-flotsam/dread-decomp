// CAbilityGhostAura unit: one step of a walk along navigation-mesh cell sides, toward one end of a side and
// no further than the distance left; records the point and the side's normal. Names and layouts are placeholders.
#include <math.h>

#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkNavMeshCell.h"
#include "types.h"

using base::math::CVector2D;

struct UnkGhostAuraWalkPath_l31526c {
    f32 walked;
    base::global::CRntVector<UnkVec2Result> points;
    base::global::CRntVector<UnkVec2Result> normals;
};
static_assert(__builtin_offsetof(UnkGhostAuraWalkPath_l31526c, normals) == 0x30, "UnkGhostAuraWalkPath_l31526c layout");

// The walk's state, each member captured by reference.
struct UnkGhostAuraWalk_l31526c {
    UnkGhostAuraWalkPath_l31526c** path;
    UnkVec2Result* pos;
    f32* remaining;
    const u8* direction;  // 0: toward a side's start; otherwise toward its end
    const f32* max_step;
};

// Whether v lies within 0.1 of zero.
static inline bool IsNearZero(f32 v) {
    return v - 0.1f <= 0.0f && v + 0.1f >= 0.0f;
}

bool fn_710031526c(const UnkGhostAuraWalk_l31526c* walk, const UnkNavMeshCell* cell, const u8* side) {
    UnkNavMeshSideSegment seg;
    seg.start.x = 0.0f;
    seg.start.y = 0.0f;
    seg.end.x = 0.0f;
    seg.end.y = 0.0f;
    seg.field_0x10 = -1.0f;
    if (!fn_71002afea8(cell, side, &seg))
        return false;

    u8 direction = *walk->direction;
    const CVector2D& end = direction == 0 ? seg.start : seg.end;
    UnkVec2Result target(reinterpret_cast<const UnkVec2Result&>(end));
    const CVector2D delta{target.x - walk->pos->x, target.y - walk->pos->y};
    f32 dx = delta.x;
    if (direction != 0) {
        if (dx < 0.0f)
            return false;
    } else if (dx > 0.0f) {
        return false;
    }
    f32 dy = delta.y;
    f32 len = sqrtf(dx * dx + dy * dy);
    if (IsNearZero(dx)) {
        if (len > *walk->max_step)
            return false;
    } else {
        // Too steep a side: its direction points up too much.
        f32 inv = 1.0f / len;
        if (dy * inv + dx * inv * 0.0f >= 0.6f)
            return false;
    }

    if (len > *walk->remaining) {
        const UnkVec2Result* pos = walk->pos;
        f32 length = sqrtf(dx * dx + dy * dy);
        if (length != 0.0f) {
            f32 inv = 1.0f / length;
            dx *= inv;
            dy *= inv;
        }
        f32 step = *walk->remaining;
        target.x = pos->x + dx * step;
        target.y = dy * step + pos->y;
        (*walk->path)->walked = step + (*walk->path)->walked;
        *walk->remaining = 0.0f;
    } else {
        *walk->remaining -= len;
        (*walk->path)->walked = len + (*walk->path)->walked;
    }
    *walk->pos = target;
    (*walk->path)->points.EmplaceBack(static_cast<UnkVec2Result&&>(target));
    (*walk->path)->normals.EmplaceBack(fn_7100125e78(reinterpret_cast<const UnkSegment2D*>(&seg)));
    return *walk->remaining > 0.0f;
}
