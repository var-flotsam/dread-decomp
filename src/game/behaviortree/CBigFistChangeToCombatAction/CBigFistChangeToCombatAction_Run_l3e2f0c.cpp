// CBigFistChangeToCombatAction unit: the action's run. Stops three animation layers and, on a calm track, asks the
// AI to play the turn towards where the target stands, then listens for its end.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/CEnemyMovement.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU2702.h"
#include "game/UnkVec3fOps.h"
#include "game/behaviortree/CBigFistChangeToCombatAction.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CCharClassCombatTrack.h"
#include "reflected/CCharClassFleeTrack.h"
#include "reflected/CCharClassIgnoreCombatTrack.h"
#include "reflected/CCharClassPatrolTrack.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::CClass;
using base::reflection::ReflectedObject;

struct UnkBigFistChangeToCombatAction;
struct UnkBigFistEvent;
bool fn_71003e35a0(UnkBigFistChangeToCombatAction* self, const UnkBigFistEvent* ev);

struct UnkInPathPatrolAI_l38ce9c;
struct UnkAnimKey_l38ce9c;
struct UnkAnimFlags_l38ce9c;

// The turn animations' ids.

struct UnkBigFistCombatLink_l3e2f0c {
    u8 pad_0x0[0x8];
    void* context;
    void* callback;
};

struct UnkBigFistCombat_l3e2f0c {
    u8 pad_0x0[0x18];
    UnkActor* owner;  // 0x18
    u8 pad_0x20[0x10];
    ReflectedObject* ai;                // 0x30
    UnkAnimationComponent* animation;   // 0x38
    UnkBigFistCombatLink_l3e2f0c link;  // 0x40
    UnkWeakRef handle;                  // 0x58
    bool triggered;                     // 0x60
};

static inline const base::math::Matrix44& Transform_l3e2f0c(UnkActor* actor) {
    return fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(actor->field_0x38));
}

// The transform's third column: where the actor faces.
static inline base::math::Vector3 Facing_l3e2f0c(const base::math::Matrix44& m) {
    return base::math::Vector3(m.m[2], m.m[6], m.m[10]);
}

static inline base::math::Vector3 Pos_l3e2f0c(const UnkActor* actor) {
    return base::math::Vector3(actor->field_0x44, actor->field_0x54, actor->field_0x64);
}

struct UnkGoliathAI_l3e2f0c : ReflectedObject {};
struct UnkGoliathXAI_l3e2f0c : ReflectedObject {};

template <class T, const CClass* (*GetClass)()>
static inline T* AiAs_l3e2f0c(UnkActor* owner) {
    ReflectedObject* ai = static_cast<ReflectedObject*>(owner->field_0x240);
    if (ai && fn_710009d50c(ai->refl_GetDynamicClass(), GetClass()))
        return static_cast<T*>(ai);
    return nullptr;
}

static inline const CStrId* TurnAnims_l3e2f0c() {
    return reinterpret_cast<const CStrId*>(g_unk_71726c09a8);
}

// Takes the link off the object the handle refers to, if any, and drops the handle.
static inline void Unhook_l3e2f0c(UnkBigFistCombat_l3e2f0c* self, UnkBigFistCombatLink_l3e2f0c* link) {
    if (WeakHandle* handle = self->handle.handle) {
        if (UnkWeakTarget* target = handle->target)
            fn_710117b3f0(target, link);
        ResetRef(&self->handle.handle);
    }
}

u32 fn_71003e2f0c(UnkBigFistCombat_l3e2f0c* self) {
    if (self->triggered)
        return 5;
    if (fn_710117b348(self->animation, CCharClassIgnoreCombatTrack::refl_GetClass()) ||
        fn_71010cab0c(self->owner->field_0x218))
        return 2;

    fn_7101178e08(reinterpret_cast<UnkActorTarget*>(self->animation), 12, false, false, -1.0f);
    fn_7101178e08(reinterpret_cast<UnkActorTarget*>(self->animation), 6, false, false, -1.0f);
    fn_710117662c(reinterpret_cast<UnkActorTarget*>(self->animation), 11, 0, false, false, -1.0f);

    if (fn_710117b348(self->animation, CCharClassCombatTrack::refl_GetClass()) ||
        (!fn_710117b348(self->animation, CCharClassFleeTrack::refl_GetClass()) &&
         !fn_710117b348(self->animation, CCharClassPatrolTrack::refl_GetClass()) &&
         !fn_710117b348(self->animation, fn_7100c219b8())))
        return 5;

    CStrId anim(g_empty_text, true);
    UnkActor* target = fn_7100d7c990(self->owner);
    base::math::Vector3 offset = Pos_l3e2f0c(target) - Pos_l3e2f0c(self->owner);
    f32 ahead = Dot(offset, Facing_l3e2f0c(Transform_l3e2f0c(self->owner)));

    if (fn_710117b348(self->animation, fn_7100c219b8())) {
        anim = ahead > 0.0f ? TurnAnims_l3e2f0c()[5] : TurnAnims_l3e2f0c()[4];
    } else {
        UnkGoliathAI_l3e2f0c* goliath = AiAs_l3e2f0c<UnkGoliathAI_l3e2f0c, fn_71005908ac>(self->owner);
        UnkGoliathXAI_l3e2f0c* goliath_x = AiAs_l3e2f0c<UnkGoliathXAI_l3e2f0c, fn_7100587ee4>(self->owner);
        if (goliath || goliath_x)
            anim = ahead > 0.0f ? TurnAnims_l3e2f0c()[1] : TurnAnims_l3e2f0c()[0];
        else if (ahead > 0.0f) {
            if (Dot(Facing_l3e2f0c(Transform_l3e2f0c(self->owner)), base::math::Vector3(1.0f, 0.0f, 0.0f)) > 0.0f)
                anim = TurnAnims_l3e2f0c()[2];
            else
                anim = TurnAnims_l3e2f0c()[3];
        } else
            anim = TurnAnims_l3e2f0c()[0];
    }

    ReflectedObject* ai = self->ai;
    u64 key = GameManagerIdTable().field_0x10c0.data->Key();
    alignas(8) u32 flags = 0;
    if (!fn_7101110964(reinterpret_cast<UnkInPathPatrolAI_l38ce9c*>(ai), &anim,
                       reinterpret_cast<const UnkAnimKey_l38ce9c*>(&key),
                       reinterpret_cast<const UnkAnimFlags_l38ce9c*>(&flags), -1.0f, 0.0f))
        return 6;

    UnkBigFistCombatLink_l3e2f0c* link = &self->link;
    link->context = self;
    link->callback = reinterpret_cast<void*>(fn_71003e35a0);
    UnkWeakTarget* tracked = static_cast<UnkWeakTarget*>(self->owner->field_0x220);
    Unhook_l3e2f0c(self, link);
    if (tracked) {
        fn_7100316018(tracked, &self->handle);
        fn_710117b3e8(self->handle.handle ? self->handle.handle->target : nullptr, link);
    }
    fn_710111094c(self->ai, 1);
    return 2;
}
