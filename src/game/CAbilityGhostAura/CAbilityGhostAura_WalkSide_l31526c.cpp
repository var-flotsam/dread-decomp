// CAbilityGhostAura unit: one step of a walk along navigation-mesh cell sides, toward one end of a side and
// no further than the distance left; records the point and the side's normal, and tells whether any distance
// is left.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/global/CRntVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkNavMeshCell.h"
#include "types.h"

using base::global::CRntVector;
using base::math::CVector2D;

// The walk so far: its length, the points reached and the normals of the sides crossed.
struct UnkGhostAuraWalk_l31526c {
    f32 length;
    CRntVector<UnkVec2Result> points;
    CRntVector<UnkVec2Result> normals;
};
static_assert(__builtin_offsetof(UnkGhostAuraWalk_l31526c, normals) == 0x30, "layout");

// The callback's captures, all by reference.
struct UnkGhostAuraWalkStep_l31526c {
    UnkGhostAuraWalk_l31526c** walk;
    UnkVec2Result* position;
    f32* remaining;
    u8* forward;  // 0: the walk goes to the sides' start points; otherwise to their end points
    f32* max_distance;
};

// Scales `v` to unit length, leaving a zero vector as it is.
static inline void NormalizeByReciprocal(CVector2D& v) {
    f32 length = Length(v);
    if (length != 0.0f) {
        f32 inv = 1.0f / length;
        v.x *= inv;
        v.y *= inv;
    }
}

// The point of the side that the walk reaches last.
static inline const UnkVec2Result& FarPoint(const UnkNavMeshSideSegment& segment, u8 forward) {
    if (forward == 0)
        return reinterpret_cast<const UnkVec2Result&>(segment.start);
    return reinterpret_cast<const UnkVec2Result&>(segment.end);
}

// Whether v lies within 0.1 of zero.
static inline bool IsNearZero(f32 v) {
    return v - 0.1f <= 0.0f && v + 0.1f >= 0.0f;
}

bool fn_710031526c(UnkGhostAuraWalkStep_l31526c* self, const UnkNavMeshCell* cell, const u8* side) {
    UnkNavMeshSideSegment segment;
    segment.start.x = 0.0f;
    segment.start.y = 0.0f;
    segment.end.x = 0.0f;
    segment.end.y = 0.0f;
    segment.field_0x10 = -1.0f;
    if (!fn_71002afea8(cell, side, &segment))
        return false;
    u8 forward = *self->forward;
    UnkVec2Result point = FarPoint(segment, forward);
    CVector2D d;
    d.x = point.x - self->position->x;
    d.y = point.y - self->position->y;
    if (forward ? d.x < 0.0f : d.x > 0.0f)
        return false;
    f32 distance = Length(d);
    // How much the side's direction points up.
    f32 inv = 1.0f / distance;
    f32 rise = d.y * inv + d.x * inv * 0.0f;
    if (IsNearZero(d.x)) {
        if (distance > *self->max_distance)
            return false;
    } else if (rise >= 0.6f) {
        return false;
    }
    if (distance > *self->remaining) {
        UnkVec2Result* position = self->position;
        NormalizeByReciprocal(d);
        f32 remaining = *self->remaining;
        CVector2D step = d * remaining;
        point = UnkVec2Result(position->x + step.x, position->y + step.y);
        (*self->walk)->length += remaining;
        *self->remaining = 0.0f;
    } else {
        *self->remaining -= distance;
        (*self->walk)->length += distance;
    }
    *self->position = point;
    (*self->walk)->points.PushBackCopy(point);
    (*self->walk)->normals.PushBackCopy(fn_7100125e78(reinterpret_cast<const UnkSegment2D*>(&segment)));
    return *self->remaining > 0.0f;
}
