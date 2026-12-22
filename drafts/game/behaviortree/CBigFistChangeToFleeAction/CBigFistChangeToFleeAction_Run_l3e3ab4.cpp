// CBigFistChangeToFleeAction unit: the action's run. Changes the animation layers, asks the AI for the
// flee, listens to the animation and hands the owner a facing request. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/CEnemyMovement.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU2702.h"
#include "game/UnkXformNode.h"
#include "game/behaviortree/CBigFistChangeToFleeAction.h"
#include "game_s2/UnkParams.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CCharClassFleeTrack.h"
#include "reflected/CCharClassIgnoreFleeTrack.h"
#include "reflected/CCharClassPatrolTrack.h"
#include "types.h"

using base::global::CStrId;

// The two facings along x.
extern const base::math::Vector3 g_unk_7101649308 __attribute__((visibility("hidden")));
extern const base::math::Vector3 g_unk_7101649314 __attribute__((visibility("hidden")));

void fn_71003e3f5c();

// An object and the function to call on it, as the animation calls back.
struct UnkBigFistLink_l3e3ab4 {
    u8 pad_0x0[0x8];
    void* context;
    void (*callback)();
    UnkRefPtr track;  // 0x18

    // Listens to `animation` instead of what it listened to.
    void Attach(UnkWeakTarget* animation) {
        if (WeakHandle* h = static_cast<WeakHandle*>(track.ptr)) {
            if (UnkWeakTarget* target = h->target)
                fn_710117b3f0(target, this);
            ResetRef(&track.ptr);
        }
        if (animation) {
            UnkWeakRef* ref = reinterpret_cast<UnkWeakRef*>(&track);
            fn_7100316018(animation, ref);
            fn_710117b3e8(ref->handle ? ref->handle->target : nullptr, this);
        }
    }
};

struct UnkBigFistOwner_l3e3ab4 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x218 - 0x38 - sizeof(Transform)];
    void* movement;          // 0x218
    UnkWeakTarget* tracked;  // 0x220
    u8 pad_0x228[0x298 - 0x228];
    void* field_0x298;
};
static_assert(__builtin_offsetof(UnkBigFistOwner_l3e3ab4, field_0x298) == 0x298, "layout");

struct UnkBigFistChangeToFlee_l3e3ab4 {
    u8 pad_0x0[0x18];
    UnkBigFistOwner_l3e3ab4* owner;  // 0x18
    u8 pad_0x20[0x10];
    UnkInPathPatrolAI_l38ce9c* ai;     // 0x30
    UnkAnimationComponent* animation;  // 0x38
    UnkBigFistLink_l3e3ab4 link;       // 0x40
    bool fled;                         // 0x60
};

// Asks the AI whether it can flee under the id's key.
static inline bool CanFlee(UnkInPathPatrolAI_l38ce9c* ai, const CStrId& id) {
    u64 key = id.data->Key();
    u32 flags = 0;
    return fn_7101110964(ai, reinterpret_cast<const CStrId*>(&g_unk_71726c0b38),
                         reinterpret_cast<const UnkAnimKey_l38ce9c*>(&key),
                         reinterpret_cast<const UnkAnimFlags_l38ce9c*>(&flags), -1.0f, 0.0f);
}

u32 fn_71003e3ab4(UnkBigFistChangeToFlee_l3e3ab4* self) {
    if (self->fled)
        return 5;
    if (fn_710117b348(self->animation, CCharClassIgnoreFleeTrack::refl_GetClass()) ||
        fn_71010cab0c(self->owner->movement))
        return 2;
    fn_7101178e08(reinterpret_cast<UnkActorTarget*>(self->animation), 11, false, false, -1.0f);
    fn_7101178e08(reinterpret_cast<UnkActorTarget*>(self->animation), 6, false, false, -1.0f);
    fn_710117662c(reinterpret_cast<UnkActorTarget*>(self->animation), 12, 0, false, false, -1.0f);
    if (fn_710117b348(self->animation, CCharClassFleeTrack::refl_GetClass()) ||
        fn_710117b348(self->animation, CCharClassPatrolTrack::refl_GetClass()))
        return 5;
    if (!fn_710117b348(self->animation, fn_7100c1181c()))
        return 5;

    if (!CanFlee(self->ai, GameManagerIdTable().field_0x10c0))
        return 6;

    UnkBigFistLink_l3e3ab4* link = &self->link;
    link->context = self;
    link->callback = fn_71003e3f5c;
    link->Attach(self->owner->tracked);

    if (self->owner->field_0x298) {
        UnkParams params;
        __builtin_memset(params.field_0x8, 0, 13);
        params.field_0x30 = 0;
        __builtin_memset(params.field_0x20, 0, 16);
        params.field_0x34 = 5;
        params.field_0x39 = 0;
        params.field_0x3b = 0;
        params.field_0x3d = 0;
        params.vtable = g_unk_7101a25b10 + 2;
        params.field_0x18 = 0;
        params.field_0x1c = 1;
        const base::math::Matrix44& m = self->owner->xform.GetMatrix();
        params.field_0x8[12] = 1;
        *reinterpret_cast<base::math::Vector3*>(params.field_0x8) =
            m.m[2] > 0.0f ? g_unk_7101649308 : g_unk_7101649314;
        fn_71006f4b0c(self->owner->field_0x298, &params, 1);
    }
    return 2;
}
