// CShineonAIComponent unit: after the base update, eases the up/down factor towards the vertical part of
// the owner's normalized velocity and reports it to the owner's value bag as "UpDownFactor".
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "game/PropertyBag.h"
#include "game/UnkBehaviorTree.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector3D;

struct UnkShineonMovement_l6bef78 {
    u8 pad_0x0[0x40];
    CVector3D velocity;  // 0x40

    CVector3D GetVelocity() const { return velocity; }
};

struct UnkShineonBagOwner_l6bef78 {
    u8 pad_0x0[0x80];
    PropertyBag bag;  // 0x80
};

struct UnkShineonOwner_l6bef78 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38
    u8 pad_0x78[0x178];
    UnkShineonMovement_l6bef78* movement;  // 0x1f0
    u8 pad_0x1f8[0x28];
    UnkShineonBagOwner_l6bef78* bag_owner;  // 0x220
};
static_assert(__builtin_offsetof(UnkShineonOwner_l6bef78, movement) == 0x1f0, "layout");
static_assert(__builtin_offsetof(UnkShineonOwner_l6bef78, bag_owner) == 0x220, "layout");

struct UnkShineonAI_l6bef78 {
    u8 pad_0x0[0x30];
    UnkShineonOwner_l6bef78* owner;  // 0x30
    u8 pad_0x38[0x14698];
    f32 up_down_factor;  // 0x146d0
};
static_assert(__builtin_offsetof(UnkShineonAI_l6bef78, up_down_factor) == 0x146d0, "layout");

void fn_71006bef78(UnkShineonAI_l6bef78* self, f32 dt) {
    fn_7100369c44(reinterpret_cast<UnkSelf_7100369c44*>(self), dt);
    const CVector3D velocity = self->owner->movement->GetVelocity();
    f32 target = velocity.y * base::math::InvLengthEps(velocity);
    fn_710002614c(&self->owner->transform);

    f32& factor = self->up_down_factor;
    const f32 step = dt + dt;
    if (target > factor) {
        const f32 high = step + factor;
        factor = target < high ? target : high;
    } else {
        const f32 low = factor - step;
        factor = target > low ? target : low;
    }

    fn_710033187c(&self->owner->bag_owner->bag, CStrId("UpDownFactor", true), factor);
}
