// CAbilityGhostAura unit: one step of a walk along navmesh cell sides, a callback over a side: moves the
// position towards the side's far point by the distance left and records the point and the side's normal.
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
struct UnkSideWalk_l315658 {
    f32 length;
    u8 pad_0x4[0x4];
    CRntVector<UnkVec2Result> points;   // 0x8
    CRntVector<UnkVec2Result> normals;  // 0x30
};

// The callback's captures, all by reference.
struct UnkSideWalkStep_l315658 {
    UnkSideWalk_l315658** walk;
    f32* remaining;
    UnkVec2Result* position;
    u8* reversed;  // not 0: the walk goes from the sides' end points to their start points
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
static inline const UnkVec2Result& FarPoint(const UnkNavMeshSideSegment& segment, u8 reversed) {
    if (reversed == 0)
        return reinterpret_cast<const UnkVec2Result&>(segment.end);
    return reinterpret_cast<const UnkVec2Result&>(segment.start);
}

bool fn_7100315658(UnkSideWalkStep_l315658* self, const UnkNavMeshCell* cell, const u8* side) {
    UnkNavMeshSideSegment segment;
    segment.start.x = 0.0f;
    segment.start.y = 0.0f;
    segment.end.x = 0.0f;
    segment.end.y = 0.0f;
    segment.field_0x10 = -1.0f;
    if (!fn_71002afea8(cell, side, &segment))
        return false;
    u8 reversed = *self->reversed;
    UnkVec2Result point = FarPoint(segment, reversed);
    CVector2D d;
    d.x = point.x - self->position->x;
    d.y = point.y - self->position->y;
    if ((reversed ? d.x < 0.0f : d.x > 0.0f) || d.y > 0.001f)
        return false;
    f32 distance = Length(d);
    if (d.x + 0.1f >= 0.0f && d.x - 0.1f <= 0.0f && distance > *self->max_distance)
        return false;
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
    return true;
}
