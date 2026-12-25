// CRockDiverAIComponent's unit: after the base update, resets the dive track and, when the linked actor has
// a path, stores its last point and aims at its first one (the signed angle from the owner's forward axis,
// mapped from [-45, 45] degrees to [0, 1]) into the property bag.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/CRockDiverAIComponent.h"
#include "game/PropertyBag.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkBehaviorTree.h"
#include "game/UnkTU365.h"
#include "game/behaviortree/CGoToWallFronPathAction.h"
#include "base/math/CVectorOps.h"
#include "game/UnkVec3fOps.h"
#include "types.h"

using base::math::CVector3D;

// The two value keys the dive track fills: the aim and the dive ratio.

struct UnkRockDiverTunable_l6633b8 {
    u8 pad_0x0[0x50c];
    f32 radius;  // 0x50c
};

struct UnkRockDiverTrack_l6633b8 {
    UnkRockDiverTunable_l6633b8* tunable;
    base::math::Vector3 target;  // 0x8
    s32 state;                   // 0x14
    f32 radius_sq;               // 0x18
    f32 ratio;                   // 0x1c
    f32 aim;                     // 0x20
};

struct UnkPathPoint_l6633b8;
struct UnkPathPointVtable_l6633b8 {
    void* slots_0x0[3];
    const base::math::Vector3* (*GetPosition)(UnkPathPoint_l6633b8* self);  // 0x18
};
struct UnkPathPoint_l6633b8 {
    UnkPathPointVtable_l6633b8* vtable;
};

struct UnkPath_l6633b8;
struct UnkPathVtable_l6633b8 {
    void* slots_0x0[5];
    s32 (*GetCount)(UnkPath_l6633b8* self);                          // 0x28
    UnkPathPoint_l6633b8* (*GetPoint)(UnkPath_l6633b8* self, s32 i);  // 0x30
};
struct UnkPath_l6633b8 {
    UnkPathVtable_l6633b8* vtable;
};

struct UnkPathSet_l6633b8;
struct UnkPathSetVtable_l6633b8 {
    void* slots_0x0[6];
    UnkPath_l6633b8* (*GetPath)(UnkPathSet_l6633b8* self, s32 i);  // 0x30
};
struct UnkPathSet_l6633b8 {
    UnkPathSetVtable_l6633b8* vtable;
};

struct UnkPathHolder_l6633b8 {
    u8 pad_0x0[0x30];
    UnkPathSet_l6633b8 paths;  // 0x30
};

struct UnkPartLink_l6633b8 {
    u8 pad_0x0[0x10];
    UnkActor* object;
};

struct UnkRockDiverAI_l6633b8 {
    u8 pad_0x0[0x30];
    UnkActor* owner;
    u8 pad_0x38[0x1350 - 0x38];
    u8 part_0x1350[0x146c8 - 0x1350];
    UnkRockDiverTrack_l6633b8 track;  // 0x146c8
};

inline UnkActor* LinkedActor_l6633b8(void* part) {
    auto* link = reinterpret_cast<UnkPartLink_l6633b8*>(*fn_71002a76a4(static_cast<UnkBreakablePart*>(part)));
    return link ? link->object : nullptr;
}

inline const base::math::Matrix44& Placement_l6633b8(const UnkActor* owner) {
    return *reinterpret_cast<const base::math::Matrix44*>(owner->field_0x38);
}

inline CVector3D Position_l6633b8(const UnkActor* owner) {
    const base::math::Matrix44& placement = Placement_l6633b8(owner);
    return CVector3D{placement.m[3], placement.m[7], placement.m[11]};
}

// The angle in degrees between two directions.
inline f32 AngleBetween_l6633b8(const CVector3D& a, const CVector3D& b) {
    f32 cosine = base::math::Dot(a, b) / (base::math::Length(a) * base::math::Length(b));
    if (cosine >= 1.0f)
        return 0.0f;
    if (cosine <= -1.0f)
        return 180.0f;
    return acosf(cosine) * 57.29578f;
}

void fn_71006633b8(UnkRockDiverAI_l6633b8* self) {
    UnkRockDiverTrack_l6633b8* track = &self->track;
    fn_7100369650(reinterpret_cast<char*>(self));
    track->ratio = 1.0f;
    track->aim = 0.5f;
    track->state = 0;

    if (UnkActor* linked = LinkedActor_l6633b8(self->part_0x1350)) {
        auto* holder = reinterpret_cast<UnkPathHolder_l6633b8*>(fn_7100382150(linked));
        UnkPathSet_l6633b8* paths = &holder->paths;
        UnkPath_l6633b8* path = paths->vtable->GetPath(paths, 0);
        s32 count = path->vtable->GetCount(path);
        UnkPathPoint_l6633b8* last = path->vtable->GetPoint(path, count - 1);
        track->target = *last->vtable->GetPosition(last);
        f32 radius = track->tunable->radius;
        track->radius_sq = radius * radius;

        UnkPathPoint_l6633b8* first = path->vtable->GetPoint(path, 0);
        const CVector3D at = reinterpret_cast<const CVector3D&>(*first->vtable->GetPosition(first));
        const UnkActor* owner = self->owner;
        const CVector3D origin = CVector3D{owner->field_0x44, owner->field_0x54, owner->field_0x64};
        const CVector3D offset{at.x - origin.x, at.y - origin.y, at.z - origin.z};
        const CVector3D direction = base::math::Normalized(offset);

        const base::math::Matrix44& m = fn_710002614c(&Placement_l6633b8(self->owner));
        const CVector3D forward{m.m[2], m.m[6], m.m[10]};
        const f32 angle = AngleBetween_l6633b8(forward, direction);

        const base::math::Matrix44& side = fn_710002614c(&Placement_l6633b8(self->owner));
        const CVector3D axis{side.m[1], side.m[5], side.m[9]};
        track->aim = ((base::math::Dot(direction, axis) < 0.0f ? -angle : angle) + 45.0f) / 90.0f;
    }

    fn_710033187c(
        reinterpret_cast<PropertyBag*>(
            static_cast<UnkAnimationComponent*>(self->owner->field_0x220)->field_0x80),
        g_unk_71726fd810[0], track->aim);
    fn_710033187c(
        reinterpret_cast<PropertyBag*>(
            static_cast<UnkAnimationComponent*>(self->owner->field_0x220)->field_0x80),
        g_unk_71726fd810[1], track->ratio);
}
