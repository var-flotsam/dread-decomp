// Unit 1454: whether the tracked target is out of reach: 50 units away in x, or 50 along the plan direction
// through the owner's rotation; then asks fn_7100985a08.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkNpc_b0248.h"
#include "game/UnkTU1450.h"
#include "game/UnkTU54.h"
#include "game/UnkTarget_b0248.h"
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkTrackedActor_b0248 {
    virtual void vf_0x0();
};

struct UnkTrackedPos_b0248;

struct UnkOwnerTf_b0248 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
};

struct UnkPlan_b0248 {
    u8 pad_0x0[0x30];
    UnkOwnerTf_b0248* owner;  // 0x30
    u8 pad_0x38[0x1a0];
    f32 dir[3];  // 0x1d8
};

struct UnkPositionSource_b0249;
struct UnkUnit1452_b56;
struct UnkSmOther_b60;
struct UnkSmBase_b60;
bool IsCircleAtTargetPositionFreeOfCollision(UnkNpc_b0248* self, UnkTarget_b0248* target);

bool fn_7100984d24(UnkNpc_b0248* self) {
    UnkTarget_b0248* target =
        reinterpret_cast<UnkTarget_b0248*>(fn_710097f1e0(reinterpret_cast<UnkUnit1452_b56*>(self)));
    if (self->state == 2) {
        UnkPlan_b0248* plan = reinterpret_cast<UnkPlan_b0248*>(fn_710097f198(reinterpret_cast<UnkSmBase_b60*>(self)));
        Transform* xf = &plan->owner->xform;
        f32 x = xf->m[0][3];
        bool far;
        {
            base::math::Vector3 pos = target->vf_0x188();
            far = __builtin_fabsf(x - pos.x) >= 50.0f;
        }
        if (!far) {
            base::math::Vector3 angle = xf->GetAngle();
            base::math::Matrix44 m = fn_7100078fc8(angle);
            base::math::Vector3 col(m.m[2], m.m[6], m.m[10]);
            far = col.x * plan->dir[0] + col.y * plan->dir[1] + col.z * plan->dir[2] >= 50.0f;
        }
        if (far)
            return IsCircleAtTargetPositionFreeOfCollision(self, target);
    }
    return false;
}
