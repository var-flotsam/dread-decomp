// CHyperBeamGun's unit: one step of a walk over navigation-mesh sides: within its budget, takes the side's
// segment and adds the leg to its far point (or to the goal) to the path.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkNavMeshCell.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;

struct UnkCachedSegment2D;

// A leg of the beam's path; its length is measured later (-1 until then), and a copy is unmeasured.
struct UnkBeamLeg_l848f74 {
    CVector2D start;
    CVector2D end;
    f32 length;

    explicit UnkBeamLeg_l848f74(const UnkSegment2D& segment) {
        start.x = segment.start.x;
        start.y = segment.start.y;
        end.x = segment.end.x;
        end.y = segment.end.y;
        length = -1.0f;
    }
    UnkBeamLeg_l848f74(const UnkBeamLeg_l848f74& other) {
        start.x = other.start.x;
        start.y = other.start.y;
        end.x = other.end.x;
        end.y = other.end.y;
        length = -1.0f;
    }
};
static_assert(sizeof(UnkBeamLeg_l848f74) == 0x14, "layout");

using UnkBeamLegs_l848f74 = base::global::CRntVector<UnkBeamLeg_l848f74>;

// Appends the leg of `segment`, growing the array when it is full.
static inline void AddLeg(UnkBeamLegs_l848f74* v, const UnkSegment2D& segment) {
    u32 n = v->count;
    u32 old_capacity = v->capacity;
    u32 new_capacity = old_capacity;
    if (old_capacity <= n && v->step != 0)
        new_capacity = (n / v->step + 1) * v->step;
    if ((s32)n >= (s32)new_capacity)
        for (;;) {
        }
    v->Reserve(new_capacity);
    n = v->count;
    new (&v->data[n]) UnkBeamLeg_l848f74(segment);
    ++v->count;
}

struct UnkBeamTarget_l848f74 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual bool vf_0x50(const CVector2D& point);  // whether the beam may pass the point
};

// The side the walk ends at and the point on it.
struct UnkBeamGoal_l848f74 {
    u16 cell;
    u8 side;
    u8 pad_0x3;
    CVector2D point;
};

// The walk's state, all by reference.
struct UnkBeamWalk_l848f74 {
    const bool* reversed;
    UnkBeamLegs_l848f74* legs;
    f32* length;
    const UnkBeamGoal_l848f74* goal;
    CVector2D* last;
    UnkBeamTarget_l848f74* target;
    s32* budget;
};

bool fn_7100848f74(UnkBeamWalk_l848f74* walk, const UnkNavMeshCell* cell, const u8* side) {
    if (--*walk->budget <= 0) {
        walk->legs->count = 0;
        return false;
    }
    UnkNavMeshSideSegment segment = {};
    segment.field_0x10 = -1.0f;
    if (!fn_71002afea8(cell, side, &segment))
        return false;

    if (walk->target->vf_0x50(*walk->reversed ? segment.end : segment.start)) {
        UnkSegment2D leg(*walk->last, *walk->reversed ? segment.end : segment.start);
        const CVector2D& point = *walk->reversed ? segment.end : segment.start;
        CVector2D& last = *walk->last;
        last.x = point.x;
        last.y = point.y;
        AddLeg(walk->legs, leg);
        *walk->length += fn_7100126238(reinterpret_cast<UnkCachedSegment2D*>(&leg));
        return true;
    }

    const UnkBeamGoal_l848f74* goal = walk->goal;
    if (*cell->Id() == goal->cell && *side == goal->side) {
        UnkSegment2D leg(*walk->last, goal->point);
        *walk->length += fn_7100126238(reinterpret_cast<UnkCachedSegment2D*>(&leg));
        AddLeg(walk->legs, leg);
        return false;
    }
    walk->legs->count = 0;
    *walk->length = -1.0f;
    return false;
}
