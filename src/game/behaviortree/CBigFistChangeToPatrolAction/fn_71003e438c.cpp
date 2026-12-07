// CBigFistChangeToPatrolAction unit. fn_71003e438c, the action's run: 5 once the patrol message came
// (+0x60); 2 while the animation (+0x38) is on an ignore-patrol track or the movement says so; otherwise stops
// layers 12 and 11, plays layer 6 and, when the animation is on the combat track (and neither flee nor
// patrol), asks fn_7101110964 for the patrol (6 when it says no), links the message callback (link at +0x40,
// handle at +0x58) to the owner's +0x220 and hands the owner's +0x298 a block facing the owner's z axis.
// Names and layouts are placeholders.
#include "base/UnkAtExit.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/CEnemyMovement.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU2702.h"
#include "game/UnkXformNode.h"
#include "game/behaviortree/CBigFistChangeToPatrolAction.h"
#include "game_s2/UnkParams.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CCharClassFleeTrack.h"
#include "reflected/CCharClassIgnorePatrolTrack.h"
#include "reflected/CCharClassPatrolTrack.h"
#include "types.h"

using base::global::CStrId;

// The two facings along x.
extern const base::math::CVector3D g_unk_7101649320 __attribute__((visibility("hidden")));
extern const base::math::CVector3D g_unk_710164932c __attribute__((visibility("hidden")));

struct UnkBigFistAction;
struct UnkBigFistMsg;
bool fn_71003e4834(UnkBigFistAction* self, const UnkBigFistMsg* msg);
// As src/game/behaviortree/CInPathPatrolAction/fn_710038ce9c.cpp declares it.
struct UnkInPathPatrolAI_l38ce9c;
struct UnkAnimKey_l38ce9c;
struct UnkAnimFlags_l38ce9c;

// The id table's slot this action reads (not yet a member of UnkGameManagerIdTable).
struct UnkPatrolIdTable_l3e438c {
    u8 pad_0x0[0x10c0];
    CStrId field_0x10c0;
};

inline const CStrId& PatrolId_l3e438c() {
    static UnkGameManagerIdTable s_table asm("g_unk_7101d552d0");
    return reinterpret_cast<const UnkPatrolIdTable_l3e438c*>(&s_table)->field_0x10c0;
}

// A direction that may be unset: three floats and a flag, cleared as 13 bytes.
struct UnkOptDir_l3e438c {
    base::math::CVector3D value;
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
    void* object;
    void* function;
};

struct UnkBigFistOwner_l3e438c {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x218 - 0x94];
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
    void* ai;                              // 0x30
    UnkAnimationComponent* animation;      // 0x38
    UnkBigFistLink_l3e438c link;           // 0x40
    WeakHandle* handle;                 // 0x58
    bool done;                             // 0x60
};

// What fn_7101110964 writes back: a word, then one the caller leaves to it.
struct UnkPatrolAnswer_l3e438c {
    u32 value;
    u32 field_0x4;
};

// Asks the AI whether it can patrol under the id's key.
static inline bool CanPatrol(void* ai, const CStrId& id) {
    u64 key = id.data->Key();
    UnkPatrolAnswer_l3e438c answer;
    answer.value = 0;
    return fn_7101110964(static_cast<UnkInPathPatrolAI_l38ce9c*>(ai), reinterpret_cast<const CStrId*>(&g_unk_71726c0ca0),
                         reinterpret_cast<const UnkAnimKey_l38ce9c*>(&key),
                         reinterpret_cast<const UnkAnimFlags_l38ce9c*>(&answer.value), -1.0f, 0.0f);
}

static inline bool OnTrack(UnkAnimationComponent* animation, const base::reflection::CClass* track) {
    return fn_710117b348(animation, track);
}

// NON_MATCHING(functional): Operations differ from the original; behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
u32 fn_71003e438c(UnkBigFistChangeToPatrol_l3e438c* self) {
    if (self->done)
        return 5;
    if (OnTrack(self->animation, CCharClassIgnorePatrolTrack::refl_GetClass()) || fn_71010cab0c(self->owner->movement))
        return 2;
    fn_7101178e08(reinterpret_cast<UnkActorTarget*>(self->animation), 12, false, false, -1.0f);
    fn_7101178e08(reinterpret_cast<UnkActorTarget*>(self->animation), 11, false, false, -1.0f);
    fn_710117662c(reinterpret_cast<UnkActorTarget*>(self->animation), 6, 0, false, false, -1.0f);
    if (OnTrack(self->animation, CCharClassFleeTrack::refl_GetClass()) || OnTrack(self->animation, CCharClassPatrolTrack::refl_GetClass()) ||
        !OnTrack(self->animation, fn_7100c1181c()))
        return 5;

    if (!CanPatrol(self->ai, PatrolId_l3e438c()))
        return 6;

    UnkBigFistLink_l3e438c* link = &self->link;
    link->object = self;
    link->function = reinterpret_cast<void*>(fn_71003e4834);
    UnkWeakTarget* tracked = self->owner->tracked;
    if (WeakHandle* handle = self->handle) {
        if (handle->target)
            fn_710117b3f0(handle->target, link);
        ResetRef(&self->handle);
    }
    if (tracked) {
        fn_7100316018(tracked, reinterpret_cast<UnkWeakRef*>(&self->handle));
        fn_710117b3e8(self->handle ? self->handle->target : nullptr, link);
    }

    UnkBigFistOwner_l3e438c* owner = self->owner;
    if (owner->field_0x298) {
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
        const base::math::Matrix44& m = owner->xform.GetMatrix();
        params.dir.value = m.m[2] > 0.0f ? g_unk_7101649320 : g_unk_710164932c;
        params.dir.set = true;
        fn_71006f4b0c(self->owner->field_0x298, &params, 1);
    }
    return 2;
}
