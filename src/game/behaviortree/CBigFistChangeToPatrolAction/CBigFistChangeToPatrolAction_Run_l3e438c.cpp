// CBigFistChangeToPatrolAction unit: the action's run. Stops the attack layers and, on the combat track, asks
// the AI to patrol and waits for its message.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/CEnemyMovement.h"
#include "game/UnkAnimationComponent.h"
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

// Three floats, copied as they lie.
struct UnkFacing_l3e438c {
    f32 x, y, z;
};

// The two facings along x.
extern const UnkFacing_l3e438c g_unk_7101649320 __attribute__((visibility("hidden")));
extern const UnkFacing_l3e438c g_unk_710164932c __attribute__((visibility("hidden")));

// A direction that may be unset: three floats and a flag, cleared as 13 bytes.
struct UnkOptDir_l3e438c {
    UnkFacing_l3e438c value;
    bool set;

    void Clear() { __builtin_memset(this, 0, 13); }
};

// The kind-5 block with its direction at +0x8.
struct UnkDirParams_l3e438c {
    void** vtable;
    UnkOptDir_l3e438c dir;
    u32 field_0x18;
    u8 field_0x1c;
    u8 pad_0x1d[3];
    u8 field_0x20[16];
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

static inline UnkFacing_l3e438c Side_l3e438c(f32 z) {
    return z > 0.0f ? g_unk_7101649320 : g_unk_710164932c;
}

// CLEANUP(steering): fixed-store: the 13-byte clear of the unset direction (three floats and the flag)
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
        UnkDirParams_l3e438c params;
        params.dir.Clear();
        params.field_0x30 = 0;
        __builtin_memset(params.field_0x20, 0, 16);
        params.vtable = g_unk_7101a25b10 + 2;
        params.field_0x39 = 0;
        params.field_0x3b = 0;
        params.field_0x3d = 0;
        params.field_0x34 = 5;
        params.field_0x18 = 0;
        params.field_0x1c = 1;
        const base::math::Matrix44& m = fn_710002614c(&self->owner->matrix);
        const f32 z = m.m[2];
        params.dir.set = true;
        params.dir.value = Side_l3e438c(z);
        fn_71006f4b0c(self->owner->field_0x298, &params, 1);
    }
    return 2;
}
