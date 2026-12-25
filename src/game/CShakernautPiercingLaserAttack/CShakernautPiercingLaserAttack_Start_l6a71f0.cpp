// CShakernautPiercingLaserAttack's unit: the attack's start. Records the side the AI component faces, the
// start position and translation, picks the step from the animation's id and hooks the callback up to the
// animation.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/CModelUpdaterComponent.h"
#include "game/CShakernautPiercingLaserAttack.h"
#include "game/UnkActor.h"
#include "game/UnkAttack.h"
#include "game/UnkCollisionRecord.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector3D;
using base::reflection::ReflectedObject;

u32 fn_71006a9a5c();

extern const u64 g_unk_710164a660;
extern CStrId g_unk_7172705cf0 __attribute__((visibility("hidden")));

struct UnkShakernautFacing_l6a71f0 {
    f32 x;
    f32 y;
};

struct UnkShakernautAI_l6a71f0 : ReflectedObject {
    u8 pad_0x8[0x14810 - 0x8];
    UnkShakernautFacing_l6a71f0 facing;  // 0x14810
};

struct UnkShakernautOwner_l6a71f0 {
    u8 pad_0x0[0x220];
    UnkWeakTarget* anim;         // 0x220
    void* model_updater;         // 0x228
    u8 pad_0x230[0x10];
    ReflectedObject* ai;         // 0x240
    u8 pad_0x248[0x58];
    ReflectedObject* collision;  // 0x2a0
};

struct UnkShakernautLaserLink_l6a71f0 {
    u8 pad_0x0[0x8];
    void* context;
    u32 (*callback)();
};

struct UnkShakernautLaserAttack_l6a71f0 {
    u8 pad_0x0[0x8];
    UnkShakernautOwner_l6a71f0* owner;
    u8 pad_0x10[0x20];
    u32 step;  // 0x30
    u8 pad_0x34[0x4];
    UnkShakernautLaserLink_l6a71f0 link;  // 0x38
    UnkWeakRef handle;                    // 0x50
    UnkWeakTarget* anim;                  // 0x58
    u64 field_0x60;
    u64 field_0x68;
    u8 pad_0x70[0x4];
    u8 grapple_answer[0x18];  // 0x74
    CVector3D facing;         // 0x8c
    u8 pad_0x98[0x4];
    CVector3D origin;         // 0x9c
    u64 field_0xa8;
    u32 side;  // 0xb0
    u8 pad_0xb4[0x4];
    UnkCollisionObject* collider;  // 0xb8
};
static_assert(__builtin_offsetof(UnkShakernautLaserAttack_l6a71f0, collider) == 0xb8, "layout");

// Takes the link off the object the handle refers to, if any, and drops the handle.
static inline void UnhookLaserLink_l6a71f0(UnkShakernautLaserAttack_l6a71f0* self,
                                           UnkShakernautLaserLink_l6a71f0* link) {
    if (WeakHandle* handle = self->handle.handle) {
        if (UnkWeakTarget* target = handle->target)
            fn_710117b3f0(target, link);
        ResetRef(&self->handle.handle);
    }
}

void fn_71006a71f0(UnkShakernautLaserAttack_l6a71f0* self) {
    fn_71003608ac(reinterpret_cast<UnkAttackBase*>(self));
    self->step = 0;
    ReflectedObject* ai = self->owner->ai;
    UnkShakernautAI_l6a71f0* shakernaut =
        fn_710009d50c(ai->refl_GetDynamicClass(), fn_71006ad0a4()) ? static_cast<UnkShakernautAI_l6a71f0*>(ai)
                                                                   : nullptr;
    UnkShakernautFacing_l6a71f0* facing = &shakernaut->facing;
    self->side = facing->x + facing->y * 0.0f > 0.0f ? 2 : 1;
    fn_710117364c(self->owner->model_updater, &g_unk_710164a660,
                  reinterpret_cast<UnkGrappleAnswer_b50*>(self->grapple_answer));
    f32 facing_x = facing->x;
    f32 facing_y = facing->y;
    self->facing.x = facing_x;
    self->facing.y = facing_y;
    self->facing.z = 0.0f;
    self->anim = self->owner->anim;
    CStrId id(*fn_7101177ae8(reinterpret_cast<UnkAnimationComponent*>(self->anim), 0xf4061ff25a2163d6));
    const CStrId* ids = g_unk_7172705c70;
    bool known = (id.data == ids[0].data) | (id.data == ids[1].data);
    self->field_0x60 = 0;
    self->field_0xa8 = 0;
    self->step = known ? 2 : 1;
    self->field_0x68 = 0;
    UnkActor* actor = fn_7100d7c990(reinterpret_cast<UnkActor*>(self->owner));
    f32 origin_x = actor->field_0x44;
    f32 origin_y = actor->field_0x54;
    f32 origin_z = actor->field_0x64;
    self->origin.x = origin_x;
    self->origin.y = origin_y;
    self->origin.z = origin_z;
    ReflectedObject* collision = self->owner->collision;
    if (collision && !fn_710009d50c(collision->refl_GetDynamicClass(), fn_710085fc44()))
        collision = nullptr;
    self->collider = fn_71008640a4(reinterpret_cast<UnkCollisionContainer*>(collision), &g_unk_7172705cf0);
    UnkShakernautLaserLink_l6a71f0* link = &self->link;
    link->context = self;
    link->callback = fn_71006a9a5c;
    UnkWeakTarget* track = self->anim;
    UnhookLaserLink_l6a71f0(self, link);
    if (track) {
        fn_7100316018(track, &self->handle);
        fn_710117b3e8(self->handle.handle ? self->handle.handle->target : nullptr, link);
    }
}
