// CAutsharpAIComponent unit: takes hold of the wall while the owner walks its path, once its target is near, level
// with it and not playing the release animation, and the path toward the target ends within 5 of the path's end: it
// sets the hold flag and switches the collider.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <functional>

#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkSegment2D.h"
#include "game/CAnimationComponent.h"
#include "game/CCollisionComponent.h"
#include "game/CEnemyMovement.h"
#include "game/UnkAIPathSearch.h"
#include "game/UnkActor.h"
#include "game/UnkAutsharpAI_b0117.h"
#include "game/UnkTU1501.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector2D;
using base::math::CVector3D;

__attribute__((visibility("hidden"))) extern CStrId g_unk_71726bee48;  // the collider to switch to

struct UnkAutsharpMovement_l3c97ec {
    u8 pad_0x0[0x58];
    CVector3D dir;  // 0x58
    u8 pad_0x64[0x90d];
    u8 field_0x971;
    u8 pad_0x972[0x9a];
    u8 field_0xa0c;
};
static_assert(__builtin_offsetof(UnkAutsharpMovement_l3c97ec, field_0xa0c) == 0xa0c, "layout");

// The path search's result as this function holds it: 0x14 bytes.
struct UnkSearchOut_l3c97ec {
    CVector2D a;
    CVector2D b;
    f32 distance;

    UnkSearchOut_l3c97ec() : a{0.0f, 0.0f}, b{0.0f, 0.0f}, distance(-1.0f) {}
};

// A 3D point or direction projected to 2D.
struct UnkPlanePoint_l3c97ec : CVector2D {
    explicit UnkPlanePoint_l3c97ec(const CVector3D& v) { fn_710007b430(this, &v); }
};

// The address of a temporary, for the search below, which takes its points by pointer.
static inline const CVector2D* AddressOf(const CVector2D& v) {
    return &v;
}

static inline UnkActor* OwnerActor(UnkAutsharpAI_b0117* self) {
    return reinterpret_cast<UnkActor*>(self->owner);
}

static inline CVector3D Point(f32 x, f32 y, f32 z) {
    return CVector3D{x, y, z};
}

static inline CVector3D Translation(const UnkActor* actor) {
    return CVector3D{actor->field_0x44, actor->field_0x54, actor->field_0x64};
}

// The third column of an actor's transform: the direction it faces.
static inline CVector3D FacingAxis(const UnkActor* actor) {
    const base::math::Matrix44& m =
        fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(actor->field_0x38));
    return CVector3D{m.m[2], m.m[6], m.m[10]};
}

static inline u32 PathEdgeCount(const UnkAutsharpAI_b0117* self) {
    return self->point_count - ((self->open == 0) & (self->point_count != 0));
}

// The path's edge from point i to the next one, which is the first point after the last.
static inline UnkSegment2D PathEdge(const UnkAutsharpAI_b0117* self, u32 i) {
    const auto* from = &self->points[i];
    const auto* to = self->point_count - 1 == i ? self->points : &self->points[i + 1];
    return UnkSegment2D(reinterpret_cast<const CVector2D&>(*from), reinterpret_cast<const CVector2D&>(*to));
}

// Whether `value` lies within `range` of `center`.
static inline bool IsAround(f32 value, f32 center, f32 range) {
    return center - range <= value && center + range >= value;
}

static inline bool IsAround(const CVector2D& value, const CVector2D& center, f32 range) {
    return IsAround(value.x, center.x, range) && IsAround(value.y, center.y, range);
}

void fn_71003c97ec(UnkAutsharpAI_b0117* self) {
    UnkAutsharpMovement_l3c97ec* movement = static_cast<UnkAutsharpMovement_l3c97ec*>(self->owner->field_0x218);
    if (fn_71010cc3a4(movement) != 1)
        return;
    UnkActor* target = fn_7100d7c990(OwnerActor(self));
    if (DistanceSq(Translation(OwnerActor(self)), Translation(target)) > 22500.0f)
        return;
    if (!target->field_0x208 || !fn_71009e12d0(target->field_0x208))
        return;
    UnkAnimationComponent* animation =
        static_cast<UnkAnimationComponent*>(fn_7100d7c990(OwnerActor(self))->field_0x220);
    if (animation && fn_7101177ae8(animation, 0xf4061ff25a2163d6)->data->Key() == 0x34fb0ed603175553)
        return;
    const UnkActor* owner = OwnerActor(self);
    const f32 target_height = target->field_0x54;
    const f32 height = owner->field_0x54;
    const bool above = target_height > height;
    const f32 reach = owner->field_0x37c + target->field_0x37c + 20.0f;
    const bool level = IsAround(height, target_height, reach);
    if (above || !level)
        return;

    const bool flag = (movement->field_0xa0c != 0) != (movement->field_0x971 != 0);
    CVector2D point = {0.0f, 0.0f};
    bool forward;  // unset in the original (the search sets it)
    bool blocked;  // unset in the original (the search sets it)
    s32 edge_from = -1;
    s32 edge_to = -1;
    f32 distance = -1.0f;
    UnkSearchOut_l3c97ec out;
    fn_710035e8d8(reinterpret_cast<UnkAIPathFollower*>(&self->points),
                 AddressOf(UnkPlanePoint_l3c97ec(Point(owner->field_0x44, height, owner->field_0x64))),
                  AddressOf(UnkPlanePoint_l3c97ec(Translation(target))), AddressOf(UnkPlanePoint_l3c97ec(movement->dir)),
                  AddressOf(UnkPlanePoint_l3c97ec(FacingAxis(OwnerActor(self)))), flag, &point,
                  reinterpret_cast<u32*>(&forward), 0.0f, &blocked, reinterpret_cast<f32*>(&edge_from),
                  reinterpret_cast<f32*>(&edge_to),
                  reinterpret_cast<u32*>(&distance), reinterpret_cast<UnkAIPathSearchOut*>(&out),
                  std::function<void()>());

    // The path's end in the direction it is walked.
    CVector3D last;
    last.x = 0.0f;
    last.y = 0.0f;
    last.z = 0.0f;
    if (self->field_0x14708) {
        UnkSegment2D edge = PathEdge(self, PathEdgeCount(self) - 1);
        last.x = edge.end.x;
        last.y = edge.end.y;
        last.z = 0.0f;
    } else {
        UnkSegment2D edge = PathEdge(self, 0);
        last.x = edge.start.x;
        last.y = edge.start.y;
        last.z = 0.0f;
    }
    if (IsAround(UnkPlanePoint_l3c97ec(last), point, 5.0f)) {
        if (UnkCollisionContainer* collision = OwnerActor(self)->field_0x2a0) {
            self->field_0x147a9 = true;
            const u32 flags = 0x100;
            fn_7100863730(collision, &g_unk_71726bee48, &flags);
        }
    }
}
