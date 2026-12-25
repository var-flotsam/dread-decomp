// CBigFistChangeToFleeAction unit: the action's run. Stops three animation layers and, on a combat track, asks the
// AI to flee, listens for its end and hands the owner's navigation a facing.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/CEnemyMovement.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkBigFistAction.h"
#include "game/UnkBigFistMsg.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU2702.h"
#include "game/behaviortree/CBigFistChangeToFleeAction.h"
#include "game_s2/UnkParams.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CCharClassCombatTrack.h"
#include "reflected/CCharClassFleeTrack.h"
#include "reflected/CCharClassIgnoreFleeTrack.h"
#include "reflected/CCharClassPatrolTrack.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector3D;

// The two facings along x.
__attribute__((visibility("hidden"))) extern const CVector3D g_unk_7101649308;
__attribute__((visibility("hidden"))) extern const CVector3D g_unk_7101649314;

bool fn_71003e3f5c(UnkBigFistAction* self, const UnkBigFistMsg* msg);

struct UnkBigFistFleeLink_l3e3ab4 {
    u8 pad_0x0[0x8];
    void* context;
    void* callback;
};

struct UnkBigFistFlee_l3e3ab4 {
    u8 pad_0x0[0x18];
    UnkActor* owner;  // 0x18
    u8 pad_0x20[0x10];
    UnkInPathPatrolAI_l38ce9c* ai;     // 0x30
    UnkAnimationComponent* animation;  // 0x38
    UnkBigFistFleeLink_l3e3ab4 link;   // 0x40
    UnkWeakRef handle;                 // 0x58
    bool triggered;                    // 0x60
};

// A direction that may be unset; constructed zeroed and unset.
struct UnkOptionalDir_l3e3ab4 {
    CVector3D value;
    bool isSet;
    UnkOptionalDir_l3e3ab4() : value(), isSet(false) {}
};

static inline CVector3D Copy(const CVector3D& v) {
    return v;
}

struct UnkRange_l3e3ab4 {
    u64 first;
    u64 last;
};

// The kind-5 parameter block with its direction.
struct UnkDirParams_l3e3ab4 {
    void** vtable;
    UnkOptionalDir_l3e3ab4 dir;  // 0x8
    u32 field_0x18;
    u8 field_0x1c;
    u8 pad_0x1d[3];
    UnkRange_l3e3ab4 field_0x20;
    u8 field_0x30;
    u8 pad_0x31[3];
    u32 field_0x34;
    u8 pad_0x38;
    u8 field_0x39;
    u8 pad_0x3a;
    u8 field_0x3b;
    u8 pad_0x3c;
    u8 field_0x3d;
};

// Takes the link off the object the handle refers to, if any, and drops the handle.
static inline void Unhook_l3e3ab4(UnkBigFistFlee_l3e3ab4* self, UnkBigFistFleeLink_l3e3ab4* link) {
    if (WeakHandle* handle = self->handle.handle) {
        if (UnkWeakTarget* target = handle->target)
            fn_710117b3f0(target, link);
        ResetRef(&self->handle.handle);
    }
}

// Asks the AI to play the flee under the id's key.
static inline bool PlayFlee_l3e3ab4(UnkInPathPatrolAI_l38ce9c* ai) {
    u64 key = GameManagerIdTable().field_0x10c0.data->Key();
    alignas(8) u32 flags = 0;
    return fn_7101110964(ai, reinterpret_cast<const CStrId*>(&g_unk_71726c0b38),
                         reinterpret_cast<const UnkAnimKey_l38ce9c*>(&key),
                         reinterpret_cast<const UnkAnimFlags_l38ce9c*>(&flags), -1.0f, 0.0f);
}

u32 fn_71003e3ab4(UnkBigFistFlee_l3e3ab4* self) {
    if (self->triggered)
        return 5;
    if (fn_710117b348(self->animation, CCharClassIgnoreFleeTrack::refl_GetClass()) ||
        fn_71010cab0c(self->owner->field_0x218))
        return 2;

    fn_7101178e08(reinterpret_cast<UnkActorTarget*>(self->animation), 11, false, false, -1.0f);
    fn_7101178e08(reinterpret_cast<UnkActorTarget*>(self->animation), 6, false, false, -1.0f);
    fn_710117662c(reinterpret_cast<UnkActorTarget*>(self->animation), 12, 0, false, false, -1.0f);

    if (fn_710117b348(self->animation, CCharClassFleeTrack::refl_GetClass()) ||
        fn_710117b348(self->animation, CCharClassPatrolTrack::refl_GetClass()) ||
        !fn_710117b348(self->animation, CCharClassCombatTrack::refl_GetClass()))
        return 5;

    if (!PlayFlee_l3e3ab4(self->ai))
        return 6;

    UnkBigFistFleeLink_l3e3ab4* link = &self->link;
    link->context = self;
    link->callback = reinterpret_cast<void*>(fn_71003e3f5c);
    UnkWeakTarget* tracked = static_cast<UnkWeakTarget*>(self->owner->field_0x220);
    Unhook_l3e3ab4(self, link);
    if (tracked) {
        fn_7100316018(tracked, &self->handle);
        fn_710117b3e8(self->handle.handle ? self->handle.handle->target : nullptr, link);
    }

    if (self->owner->field_0x298) {
        UnkDirParams_l3e3ab4 params;
        params.field_0x30 = 0;
        params.field_0x20 = {};
        params.vtable = g_unk_7101a25b10 + 2;
        params.field_0x39 = 0;
        params.field_0x3b = 0;
        params.field_0x3d = 0;
        params.field_0x34 = 5;
        params.field_0x18 = 0;
        params.field_0x1c = 1;
        const base::math::Matrix44& transform =
            fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->owner->field_0x38));
        const CVector3D facing = Copy(transform.m[2] > 0.0f ? g_unk_7101649308 : g_unk_7101649314);
        params.dir.value = facing;
        params.dir.isSet = true;
        fn_71006f4b0c(self->owner->field_0x298, &params, 1);
    }
    return 2;
}
