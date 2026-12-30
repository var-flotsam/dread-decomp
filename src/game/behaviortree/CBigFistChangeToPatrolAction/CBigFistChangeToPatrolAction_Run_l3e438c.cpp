// CBigFistChangeToPatrolAction unit: the action's run. Stops the attack layers and, on the combat track, asks
// the AI to patrol and waits for its message.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/CEnemyMovement.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkBlock_7101a25b10.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU2702.h"
#include "game/behaviortree/CBigFistChangeToPatrolAction.h"
#include "game_s2/UnkParams.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CCharClassCombatTrack.h"
#include "reflected/CCharClassFleeTrack.h"
#include "reflected/CCharClassIgnorePatrolTrack.h"
#include "reflected/CCharClassPatrolTrack.h"
#include "types.h"

using base::global::CStrId;


struct UnkBigFistAction;
struct UnkBigFistMsg;
bool fn_71003e4834(UnkBigFistAction* self, const UnkBigFistMsg* msg);
// As src/game/behaviortree/CInPathPatrolAction/fn_710038ce9c.cpp declares it.
struct UnkInPathPatrolAI_l38ce9c;
struct UnkAnimKey_l38ce9c;
struct UnkAnimFlags_l38ce9c;

// The two facings along x.
extern const base::math::CVector3D g_unk_7101649320 __attribute__((visibility("hidden")));
extern const base::math::CVector3D g_unk_710164932c __attribute__((visibility("hidden")));

// An object and the function to call on it, as the animation calls back.
struct UnkBigFistLink_l3e438c {
    u8 pad_0x0[0x8];
    void* context;
    void* callback;
};

struct UnkBigFistOwner_l3e438c {
    u8 pad_0x0[0x38];
    base::math::Matrix44 matrix;  // 0x38
    u8 pad_0x78[0x218 - 0x38 - sizeof(base::math::Matrix44)];
    void* movement;          // 0x218
    UnkWeakTarget* tracked;  // 0x220
    u8 pad_0x228[0x298 - 0x228];
    void* field_0x298;
};
static_assert(__builtin_offsetof(UnkBigFistOwner_l3e438c, field_0x298) == 0x298, "layout");

struct UnkBigFistChangeToPatrol_l3e438c {
    u8 pad_0x0[0x18];
    UnkBigFistOwner_l3e438c* owner;  // 0x18
    u8 pad_0x20[0x10];
    void* ai;                          // 0x30
    UnkAnimationComponent* animation;  // 0x38
    UnkBigFistLink_l3e438c link;       // 0x40
    UnkWeakRef handle;                 // 0x58
    bool done;                         // 0x60
};

// Asks the AI whether it can patrol under the id's key.
static inline bool CanPatrol(void* ai, const CStrId& id) {
    u64 key = id.data->Key();
    alignas(8) u32 flags = 0;
    return fn_7101110964(static_cast<UnkInPathPatrolAI_l38ce9c*>(ai), reinterpret_cast<const CStrId*>(&g_unk_71726c0ca0),
                         reinterpret_cast<const UnkAnimKey_l38ce9c*>(&key),
                         reinterpret_cast<const UnkAnimFlags_l38ce9c*>(&flags), -1.0f, 0.0f);
}

// Takes the link off the object the handle refers to, if any, and drops the handle.
static inline void Unhook(UnkBigFistChangeToPatrol_l3e438c* self, UnkBigFistLink_l3e438c* link) {
    if (WeakHandle* handle = self->handle.handle) {
        if (UnkWeakTarget* target = handle->target)
            fn_710117b3f0(target, link);
        ResetRef(&self->handle.handle);
    }
}

static inline base::math::CVector3D Side_l3e438c(f32 z) {
    return z > 0.0f ? g_unk_7101649320 : g_unk_710164932c;
}

u32 fn_71003e438c(UnkBigFistChangeToPatrol_l3e438c* self) {
    if (self->done)
        return 5;
    if (fn_710117b348(self->animation, CCharClassIgnorePatrolTrack::refl_GetClass()) ||
        fn_71010cab0c(self->owner->movement))
        return 2;
    fn_7101178e08(reinterpret_cast<UnkActorTarget*>(self->animation), 12, false, false, -1.0f);
    fn_7101178e08(reinterpret_cast<UnkActorTarget*>(self->animation), 11, false, false, -1.0f);
    fn_710117662c(reinterpret_cast<UnkActorTarget*>(self->animation), 6, 0, false, false, -1.0f);
    if (fn_710117b348(self->animation, CCharClassFleeTrack::refl_GetClass()) ||
        fn_710117b348(self->animation, CCharClassPatrolTrack::refl_GetClass()) ||
        !fn_710117b348(self->animation, CCharClassCombatTrack::refl_GetClass()))
        return 5;

    if (!CanPatrol(self->ai, GameManagerIdTable().field_0x10c0))
        return 6;

    UnkBigFistLink_l3e438c* link = &self->link;
    link->context = self;
    link->callback = reinterpret_cast<void*>(fn_71003e4834);
    UnkWeakTarget* tracked = self->owner->tracked;
    Unhook(self, link);
    if (tracked) {
        fn_7100316018(tracked, &self->handle);
        fn_710117b3e8(self->handle.handle ? self->handle.handle->target : nullptr, link);
    }

    if (self->owner->field_0x298) {
        UnkBlock_7101a25b10 params;
        params.field_0x8.value = {};
        params.field_0x8.has_value = false;
        params.field_0x30 = 0;
        params.field_0x20 = nullptr;
        params.field_0x28 = nullptr;
        params.vtable = g_unk_7101a25b10 + 2;
        params.field_0x39 = 0;
        params.field_0x3b = 0;
        params.field_0x3d = 0;
        params.field_0x34 = 5;
        params.field_0x18 = 0;
        params.field_0x1c = 1;
        const base::math::Matrix44& m = fn_710002614c(&self->owner->matrix);
        const f32 z = m.m[2];
        params.field_0x8.has_value = true;
        params.field_0x8.value = Side_l3e438c(z);  // its direction
        fn_71006f4b0c(self->owner->field_0x298, &params, 1);
    }
    return 2;
}
