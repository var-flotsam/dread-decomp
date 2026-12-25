// Unit 1117 of tools/tu_map.py (no class hint): places the object on its path. Along the path's main
// axis (fixed, or the longer side of the path's bounds), finds the two points around the goal (a set
// position, or the player's), then clamps the goal to them or interpolates the other coordinate
// between them, and records the distance from the owner.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkPlayer;

struct UnkBounds_l6fbe54 {
    base::math::Vector3 min;
    base::math::Vector3 max;
};

// A path, its pieces and their points: a tree of nodes.
struct UnkPathNode_l6fbe54 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual const base::math::Vector3& Position();  // 0x18
    virtual void vf_0x20();
    virtual u32 ChildCount();                           // 0x28
    virtual UnkPathNode_l6fbe54* Child(u32 index);       // 0x30
    virtual const UnkBounds_l6fbe54& Bounds();          // 0x38
};

struct UnkEntity_l6fbe54 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
};

struct UnkPathFollower_l6fbe54 {
    u8 pad_0x0[0x30];
    UnkEntity_l6fbe54* owner;  // 0x30
    base::math::Vector3 position;         // 0x38
    u8 pad_0x44[0xc];
    f32 field_0x50;
    u8 pad_0x54[0x74];
    f32 field_0xc8;
    bool has_field_0xc8;  // 0xcc
    u8 pad_0xcd[0x1b];
    UnkPathNode_l6fbe54* path;  // 0xe8
    bool has_path;              // 0xf0
    u8 pad_0xf1[0xb];
    s32 axis;          // 0xfc: 1 along x, 2 along y
    bool fixed_axis;   // 0x100
    bool field_0x101;
    bool field_0x102;
    u8 pad_0x103;
    base::math::Vector3 goal;     // 0x104
    bool has_goal;     // 0x110
    u8 pad_0x111[0x7];
    bool interpolated;  // 0x118
    u8 pad_0x119[0x3];
    f32 distance;  // 0x11c
};
static_assert(__builtin_offsetof(UnkPathFollower_l6fbe54, distance) == 0x11c, "layout");

// The coordinate along `axis`: 0 for x, 1 for y.
static inline f32 Component(const base::math::Vector3& v, u32 axis) {
    return (&v.x)[axis];
}

// -1, 0 or 1.
static inline f32 Sign(f32 v) {
    return (s32)((v > 0.0f) - (v < 0.0f));
}

void fn_71006fbe54(UnkPathFollower_l6fbe54* self) {
    UnkPathNode_l6fbe54* path = self->has_path ? self->path : nullptr;
    u32 along;
    if (self->fixed_axis && self->axis == 1) {
        along = 0;
    } else if (self->fixed_axis && self->axis == 2) {
        along = 1;
    } else {
        const UnkBounds_l6fbe54& bounds = path->Child(0)->Bounds();
        along = !(bounds.max.x - bounds.min.x > bounds.max.y - bounds.min.y);
    }

    base::math::Vector3 target(0.0f, 0.0f, 0.0f);
    if (self->field_0x102 && self->field_0x101 && self->has_goal)
        target = self->goal;
    else
        target = reinterpret_cast<UnkEntity_l6fbe54*>(fn_7100dec788(g_unk_7101d47310))->xform.GetTranslation();
    f32 goal = Component(target, along);
    f32 here = Component(self->owner->xform.GetTranslation(), along);

    // The point the owner is nearest to on the goal's side, and the first one past it.
    UnkPathNode_l6fbe54* best = path->Child(0)->Child(0);
    const f32 first = Sign(Component(best->Position(), along) - Component(self->owner->xform.GetTranslation(), along));
    UnkPathNode_l6fbe54* next = nullptr;
    for (u32 i = 1; i < path->Child(0)->ChildCount(); ++i) {
        next = path->Child(0)->Child(i);
        if (first == 0.0f)
            break;
        const f32 side =
            Sign(Component(next->Position(), along) - Component(self->owner->xform.GetTranslation(), along));
        if (first == -side)
            break;
        const f32 toward_goal = Sign(goal - here);
        if (i != path->Child(0)->ChildCount() - 1 && (side != 0.0f || toward_goal != first))
            best = next;
    }

    bool best_higher = Component(best->Position(), along) > Component(next->Position(), along);
    UnkPathNode_l6fbe54* upper = best_higher ? best : next;
    UnkPathNode_l6fbe54* lower = best_higher ? next : best;
    if (self->has_field_0xc8)
        self->field_0x50 = self->field_0xc8;
    else
        self->field_0x50 = 1.0f;
    if (goal >= Component(upper->Position(), along)) {
        base::math::Vector3 point = upper->Position();
        self->position = point;
        self->interpolated = false;
    } else if (goal <= Component(lower->Position(), along)) {
        base::math::Vector3 point = lower->Position();
        self->position = point;
        self->interpolated = false;
    } else {
        self->interpolated = true;
        const u32 across = along ^ 1;
        f32 slope = (Component(lower->Position(), across) - Component(upper->Position(), across)) /
                    (Component(lower->Position(), along) - Component(upper->Position(), along));
        f32 value = slope * (goal - Component(upper->Position(), along)) + Component(upper->Position(), across);
        if (along == 0) {
            self->position.x = target.x;
            self->position.y = value;
        } else {
            self->position.x = value;
            self->position.y = target.y;
        }
        self->position.z = self->owner->xform.m[2][3];
    }
    const base::math::Vector3 at = self->owner->xform.GetTranslation();
    const base::math::Vector3 offset(self->position.x - at.x, self->position.y - at.y, self->position.z - at.z);
    self->distance = sqrtf(offset.x * offset.x + offset.y * offset.y + offset.z * offset.z);
}
