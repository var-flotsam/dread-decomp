// CPullableGrapplePointComponent's unit (tools/tu_map.py, unit 1295): whether the grapple point can be pulled.
// The hit position (moved 5 units towards the actor when flag 0x20 is set) must pass fn_7100219588; then an
// actor whose CSamusMovement is in its kind-3 state passes only if fn_7100996edc accepts.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedArray.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CPullableGrapplePointComponent.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU315.h"
#include "game/UnkVec3fOps.h"
#include "types.h"

using base::math::Vector3;

struct UnkPullMoveState_l82cb24;

bool fn_7100996edc(UnkPullMoveState_l82cb24* state, void* owner, const void* hit);

struct UnkPullMoveState_l82cb24 {
    void* vtable;
    u8 pad_0x8[0x8];
    s32 id;  // 0x10
};

struct UnkPullMovementVtbl_l82cb24 {
    const base::reflection::CType* (*GetClass)(void* self);
};

struct UnkPullMovement_l82cb24 {
    UnkPullMovementVtbl_l82cb24* vtable;
    u8 pad_0x8[0xf9 - 0x8];
    bool disabled;  // 0xf9
    u8 pad_0xfa[0x2d08 - 0xfa];
    UnkPullMoveState_l82cb24* current;
    u8 pad_0x2d10[0x2d18 - 0x2d10];
    base::UnkCountedArray<UnkPullMoveState_l82cb24*, 15> states;  // 0x2d18
};

struct UnkPullActor_l82cb24 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x1f0 - 0x68];
    UnkPullMovement_l82cb24* movement;  // 0x1f0
};

struct UnkPullHit_l82cb24 {
    u8 pad_0x0[0x14];
    Vector3 pos;  // 0x14
    u8 pad_0x20[0x3c - 0x20];
    u8 flags;  // 0x3c
};

struct UnkPullableGrapplePoint_l82cb24 {
    u8 pad_0x0[0x30];
    void* owner;  // 0x30
};

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_710082cb24(void* self_, void* arg, void* msg) {
    auto* self = static_cast<UnkPullableGrapplePoint_l82cb24*>(self_);
    auto* actor = static_cast<UnkPullActor_l82cb24*>(arg);
    const auto* hit = static_cast<const UnkPullHit_l82cb24*>(msg);
    Vector3 pos = hit->pos;
    if (hit->flags & 0x20) {
        const Vector3 dir = Normalized(Vector3(actor->x, actor->y, actor->z) - pos);
        pos = Vector3(dir.x * 5.0f + pos.x, dir.y * 5.0f + pos.y, dir.z * 5.0f + pos.z);
    }
    if (!IsPositionOnScreen(g_unk_7101d47300, &pos, 0, 0))
        return false;
    UnkPullMovement_l82cb24* movement = actor->movement;
    if (!movement)
        return true;
    if (movement->disabled)
        return false;
    if (!fn_710009d50c(movement->vtable->GetClass(movement),
                       reinterpret_cast<const base::reflection::CType*>(fn_71009dda1c())))
        return true;
    if (fn_71009e12d0(movement))
        return false;
    UnkPullMoveState_l82cb24* state = base::FindState(movement->states, 3);
    if (state && movement->current == state && !fn_7100996edc(state, self->owner, hit))
        return false;
    return true;
}
