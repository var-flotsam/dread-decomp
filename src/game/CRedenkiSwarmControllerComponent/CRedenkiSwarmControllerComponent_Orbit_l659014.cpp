// CRedenkiSwarmControllerComponent's unit: moves a swarm member to its point on the area's circle around
// the parent, turns its heading (0 to 255) towards the way it moved, and takes the controller's speed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVectorOps.h"
#include "game/StartColorFadeFromToOverTime.h"
#include "game/UnkTU1159.h"
#include "game/UnkTU1161.h"
#include "game/UnkVec3Result.h"
#include "types.h"

using base::math::CVector3D;

struct UnkSwarmArea_l659014 {
    u8 pad_0x0[0x44];
    f32 radius;  // 0x44
};

struct UnkSwarmMember_l659014 {
    u8 pad_0x0[0x10];
    UnkSwarmArea_l659014* area;  // 0x10
    u8 pad_0x18[0x20];
    CVector3D direction;  // 0x38
    f32 scale;            // 0x44
    u8 pad_0x48[0x118];
    f32 speed;  // 0x160
    u8 pad_0x164[4];
    f32 heading;  // 0x168
};
static_assert(__builtin_offsetof(UnkSwarmMember_l659014, heading) == 0x168, "member layout");

struct UnkSwarmController_l659014;

struct UnkSwarmControllerVtable_l659014 {
    void* pad_0x0[0x208 / 8];
    f32 (*GetSpeed)(UnkSwarmController_l659014* self);  // 0x208
};

struct UnkSwarmController_l659014 {
    UnkSwarmControllerVtable_l659014* vtable;
};

// s times v, the scalar first as the original multiplies it.
static inline CVector3D Scaled_l659014(f32 s, const CVector3D& v) {
    return CVector3D{s * v.x, s * v.y, s * v.z};
}

// The offset moved to start at the center, which is read by reference.
inline CVector3D Moved_l659014(const CVector3D& offset, const UnkVec3Result& center) {
    return CVector3D{offset.x + center.x, offset.y + center.y, offset.z + center.z};
}

// Whether v is outside [-0.1, 0.1] (or not a number).
static inline bool NotNearZero_l659014(f32 v) {
    return !(v + 0.1f >= 0.0f) || !(v - 0.1f <= 0.0f);
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100659014(UnkSwarmController_l659014* self, UnkSwarmMember_l659014* member) {
    UnkSwarmArea_l659014* area = member->area;
    f32 radius = area->radius;
    UnkVec3Result center = fn_7100745e24(reinterpret_cast<UnkParent_71007455dc*>(area));
    CVector3D pos = Moved_l659014(Scaled_l659014(radius, member->direction) * member->scale, center);

    f32 heading = member->heading;
    UnkVec3Result current = GetPositionFromParentAndOffset(reinterpret_cast<UnkStruct_71007455dc*>(member));
    CVector3D moved = {pos.x - current.x, pos.y - current.y, pos.z - current.z};
    if (NotNearZero_l659014(moved.x) || NotNearZero_l659014(moved.y) || NotNearZero_l659014(moved.z)) {
        CVector3D way = base::math::Normalized(moved);
        CVector3D right = base::math::Normalized(CVector3D{1.0f, 0.0f, 0.0f});
        f32 cosine = base::math::Dot(way, right);
        cosine = !(cosine >= 1.0f) ? cosine : 1.0f;
        cosine = !(cosine < -1.0f) ? cosine : -1.0f;
        f32 angle = acosf(cosine);
        if (moved.y < 0.0f)
            angle = 6.2831855f - angle;
        heading = angle * 255.0f / 6.2831855f;
    }

    fn_710074566c(reinterpret_cast<UnkUnit2560Element*>(member), &pos.x);
    member->heading = heading;
    member->speed = self->vtable->GetSpeed(self);
    fn_71007456fc(reinterpret_cast<UnkUnit2560Element*>(member), heading);
}
