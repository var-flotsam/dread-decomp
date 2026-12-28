// CAbilityShinespark's unit: answers a hit on the ability's owner. Turns the hit round into a damage request against
// the hit's source, and by the answer passes it to the source's damage receiver, stops the ability and throws the
// owner back, or sets the hit's field_0x1c.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/ActionInsertRequest.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAbilityShinespark.h"
#include "game/CAnimationComponent.h"
#include "game/CDamageSourceFactor.h"
#include "game/CLifeComponent.h"
#include "game/CMovementComponent.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkMovementVec_71010d08d4.h"
#include "game/UnkTU1370.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU357.h"
#include "game/UnkTimelineComponent.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::math::CVector3D;
using base::math::Vector3;
using base::reflection::ReflectedObject;

extern const u64 g_unk_7101648e98;  // reached through the GOT
extern const u64 g_unk_7101648ea0;  // reached through the GOT

struct UnkWeaponHolder_l9315b4;
UnkWeaponHolder_l9315b4* fn_710032df00(UnkActor* actor);
struct UnkSwarmTunables_l748424;
f32 fn_71007376d8(UnkSwarmTunables_l748424* swarm);
struct UnkBounce_l33c500;
void fn_710094b028(UnkBounce_l33c500* bounce, f32 value);
void fn_710094ac50(UnkBounce_l33c500* bounce, f32 value);
struct UnkHitAbility_l136bb4;
struct UnkHitInfo_l136bb4;

struct UnkShinesparkTunable_l32d684 {
    u8 pad_0x0[0x38];
    f32 field_0x38;
    f32 field_0x3c;
    f32 field_0x40;
};

// A hit's damage (the layout of game/DamageRequest.h).
struct UnkDamageData_l32d684 {
    void** vtable;
    WeakHandle* source;  // 0x8
    WeakHandle* target;  // 0x10
    u8 pad_0x18[0x4];
    s32 field_0x1c;
    u8 pad_0x20[0x40];
    void* field_0x60;
    s32 field_0x68;
    Vector3 field_0x6c;
    CVector3D field_0x78;
    CVector3D field_0x84;
    f32 field_0x90;
    u32 field_0x94;
    void* field_0x98;
    u8 pad_0xa0[0x14];
    u32 flags;  // 0xb4
    u8 pad_0xb8[0x40];
    f32 amount;  // 0xf8

    void Set(CVector3D field_0x84_, CVector3D field_0x78_, f32 field_0x90_, u32 field_0x94_) {
        field_0x94 = field_0x94_;
        field_0x78 = field_0x78_;
        field_0x84 = field_0x84_;
        field_0x90 = field_0x90_;
    }
};
static_assert(sizeof(UnkDamageData_l32d684) == 0x100, "layout");

struct UnkDamageRequest_l32d684 : UnkDamageData_l32d684 {
    UnkDamageRequest_l32d684() { fn_71008c0c74(reinterpret_cast<UnkStruct_71008c0c74*>(this)); }
    ~UnkDamageRequest_l32d684() { fn_71008c1558(reinterpret_cast<UnkBase_71003cc474*>(this)); }
};

struct UnkLife_l32d684 : ReflectedObject {
    u8 pad_0x8[0xa0];
    u8 factors[0x8];  // 0xa8
};

struct UnkDamageReceiver_l32d684;
struct UnkDamageReceiverVtable_l32d684 {
    void* pad_0x0[0x188 / 8];
    s32 (*vf_0x188)(UnkDamageReceiver_l32d684* self, UnkDamageData_l32d684* request);  // takes the damage
};
struct UnkDamageReceiver_l32d684 {
    UnkDamageReceiverVtable_l32d684* vtable;
    u8 pad_0x8[0x8];
    ReflectedObject* life;  // 0x10
    u8 pad_0x18[0x3c];
    f32 field_0x54;
};

struct UnkHitFilter_l32d684 {
    void** vtable;

    s32 vf_0x78(UnkWeakTarget* target, UnkWeakTarget* source, UnkDamageData_l32d684* request) {
        typedef s32 (*Fn)(UnkHitFilter_l32d684*, UnkWeakTarget*, UnkWeakTarget*, UnkDamageData_l32d684*);
        return reinterpret_cast<Fn>(vtable[0x78 / 8])(this, target, source, request);
    }
};
struct UnkHitFilterHolder_l32d684 {
    u8 pad_0x0[0x1610];
    UnkHitFilter_l32d684* filter;  // 0x1610
};

struct UnkHitMovement_l32d684 {
    void** vtable;

    s32 vf_0x2a0(UnkWeakTarget* target, UnkWeakTarget* source) {
        typedef s32 (*Fn)(UnkHitMovement_l32d684*, UnkWeakTarget*, UnkWeakTarget*);
        return reinterpret_cast<Fn>(vtable[0x2a0 / 8])(this, target, source);
    }
};

struct UnkVictim_l32d684 {
    u8 pad_0x0[0x1b8];
    UnkDamageReceiver_l32d684* receiver;  // 0x1b8
    u8 pad_0x1c0[0x80];
    UnkHitFilterHolder_l32d684* filter_holder;  // 0x240
};

// What fn_7100286ad4 finds: a component's handle.
struct UnkSwarmRef_l32d684 {
    u8 pad_0x0[0x10];
    ReflectedObject* component;  // 0x10
};

struct UnkActorEvents_l32d684;
struct UnkActorEventsVtable_l32d684 {
    void* pad_0x0[0x1e0 / 8];
    void (*vf_0x1e0)(UnkActorEvents_l32d684* self, UnkDamageData_l32d684* hit);
};
struct UnkActorEvents_l32d684 {
    UnkActorEventsVtable_l32d684* vtable;
};

// The movement an actor has at +0x210.
struct UnkBounce_l33c500 {
    u8 pad_0x0[0x7c];
    f32 field_0x7c;
};

struct UnkMovementState_l32d684 {
    u8 pad_0x0[0x10];
    s32 kind;
};

struct UnkOwnMovement_l32d684 {
    u8 pad_0x0[0x2d08];
    UnkMovementState_l32d684* state;  // 0x2d08
};

struct UnkShinesparkActor_l32d684 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38
    u8 pad_0x78[0x1b8 - 0x78];
    void* receiver;  // 0x1b8
    u8 pad_0x1c0[0x8];
    UnkActorEvents_l32d684* field_0x1c8;
    u8 pad_0x1d0[0x38];
    UnkOwnMovement_l32d684* movement;  // 0x208
    UnkBounce_l33c500* field_0x210;
    u8 pad_0x218[0x8];
    UnkStruct_7101176ea8* animation;  // 0x220
};

struct UnkShinesparkLink_l32d684 {
    u8 pad_0x0[0x30];
    UnkShinesparkActor_l32d684* actor;  // 0x30
};

struct UnkShinespark_l32d684;
struct UnkShinesparkVtable_l32d684 {
    void* pad_0x0[0xa0 / 8];
    void (*vf_0xa0)(UnkShinespark_l32d684* self, bool flag);  // stops the ability
};
struct UnkShinespark_l32d684 {
    UnkShinesparkVtable_l32d684* vtable;
    u8 pad_0x8[0xb8];
    UnkShinesparkLink_l32d684* link;  // 0xc0
};

// TActionInsertFlagset with an assignment of its own, so that a request's assignment copies its two flag
// sets one by one after the block of plain members.
struct UnkInsertFlags_l32d684 {
    u32 bits;

    explicit UnkInsertFlags_l32d684(u32 bits_) : bits(bits_) {}
    UnkInsertFlags_l32d684(const UnkInsertFlags_l32d684& other) = default;
    UnkInsertFlags_l32d684& operator=(const UnkInsertFlags_l32d684& other) {
        bits = other.bits;
        return *this;
    }
};

// ActionInsertRequest with those flag sets.
struct UnkInsertRequest_l32d684 {
    s64 action;                          // 0x0
    ActionBlendTime time;                // 0x8
    AnimTimeRef start;                   // 0x18
    UnkInsertFlags_l32d684 insertFlags;  // 0x24
    UnkInsertFlags_l32d684 layers;       // 0x28

    UnkInsertRequest_l32d684(ActionBlendTime time_, AnimTimeRef start_, u32 layers_)
        : action(-1), time(time_), start(start_), insertFlags(0), layers(layers_) {}
};
static_assert(sizeof(UnkInsertRequest_l32d684) == sizeof(ActionInsertRequest), "layout");

// The default request: no action, the default time and start, no insert flags and all timeline layers.
static inline UnkInsertRequest_l32d684 DefaultRequest_l32d684() {
    return UnkInsertRequest_l32d684(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                                    base::global::timeline::AllLayers().bits);
}

// CSamusMovementState::CParams (vtable g_unk_7101a22cb8), then the vtable of the class built on it.
struct UnkParams_l32d684 {
    void* vtable;
    UnkInsertRequest_l32d684 request;  // 0x8
    u32 field_0x38;
    Vector3 field_0x3c;

    explicit UnkParams_l32d684(void* state_vtable)
        : vtable(reinterpret_cast<char*>(g_unk_7101a22cb8) + 0x10),
          request(DefaultRequest_l32d684()),
          field_0x38(3),
          field_0x3c(0.0f, 0.0f, 0.0f) {
        vtable = state_vtable;
    }
};
static_assert(sizeof(UnkParams_l32d684) == 0x48, "layout");

// The params under `state_vtable` that ask for `request`.
static inline UnkParams_l32d684 StateParams_l32d684(const UnkInsertRequest_l32d684& request, void* state_vtable) {
    UnkParams_l32d684 params(state_vtable);
    params.request = request;
    return params;
}

static inline UnkWeakTarget* Target(const WeakHandle* handle) {
    return handle ? handle->target : nullptr;
}

static inline UnkMovementVec_71010d08d4 Scaled(f32 x, f32 y, f32 z, f32 speed) {
    return {x * speed, y * speed, z * speed};
}

// CLEANUP(steering): goto: keeps the sent action's two arguments in stack slots of their own
s32 fn_710032d684(UnkHitAbility_l136bb4* ability, UnkHitInfo_l136bb4* hit_info) {
    UnkShinespark_l32d684* self = reinterpret_cast<UnkShinespark_l32d684*>(ability);
    UnkDamageData_l32d684* hit = reinterpret_cast<UnkDamageData_l32d684*>(hit_info);
    UnkShinesparkActor_l32d684* actor = self->link->actor;
    UnkDamageRequest_l32d684 request;
    request.field_0x68 = hit->field_0x68;
    request.field_0x6c = hit->field_0x6c;
    request.Set(hit->field_0x78, hit->field_0x84, 1.0f - hit->field_0x90, hit->field_0x94);
    request.field_0x60 = hit->field_0x98;
    request.field_0x98 = hit->field_0x60;
    AssignRef(&request.source, fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(actor)));
    AssignRef(&request.target, fn_7100d78378(Target(hit->source)));
    const UnkShinesparkTunable_l32d684* tunable =
        reinterpret_cast<const UnkShinesparkTunable_l32d684*>(&g_tunable_ability_shinespark);
    fn_71008c1538(reinterpret_cast<UnkRequest*>(&request), tunable->field_0x38);
    request.flags = 0x8000;

    // The source's answer to it.
    UnkVictim_l32d684* victim = reinterpret_cast<UnkVictim_l32d684*>(hit->source->target);
    UnkDamageReceiver_l32d684* receiver = victim->receiver;
    s32 result = 1;
    if (UnkHitFilterHolder_l32d684* holder = victim->filter_holder) {
        result = holder->filter->vf_0x78(Target(request.target), Target(request.source), &request);
    } else if (UnkHitMovement_l32d684* movement = reinterpret_cast<UnkHitMovement_l32d684*>(
                   fn_710032df00(reinterpret_cast<UnkActor*>(victim)))) {
        result = movement->vf_0x2a0(Target(hit->target), Target(hit->source));
    }

    if (!receiver) {
        // Nothing to hurt: what would have hurt it is only blocked.
        switch (result) {
        case 2:
        case 3:
            result = 3;
            break;
        default:
            return 1;
        }
    }

    switch (result) {
    case 1: {
        fn_7100d7c828(reinterpret_cast<UnkActor*>(self->link->actor), &g_unk_7101648e98, false);
        fn_71008c1538(reinterpret_cast<UnkRequest*>(&request), receiver->field_0x54);
        ReflectedObject* life = receiver->life;
        if (life && fn_710009d50c(life->refl_GetDynamicClass(), fn_71008b3b04())) {
            f32 factor = CDamageSourceFactor_GetFactorForDamageFlags(
                reinterpret_cast<UnkRobotSoldierTable_A2_b69*>(static_cast<UnkLife_l32d684*>(life)->factors),
                request.flags);
            if (!(factor >= 1.0f))
                fn_71008c1538(reinterpret_cast<UnkRequest*>(&request), 1.0f / factor * request.amount + 0.001f);
        } else if (UnkWeakTarget* found = fn_7100286ad4(Target(hit->source))) {
            ReflectedObject* swarm = reinterpret_cast<UnkSwarmRef_l32d684*>(found)->component;
            if (swarm && fn_710009d50c(swarm->refl_GetDynamicClass(), fn_7100733464()))
                fn_71008c1538(reinterpret_cast<UnkRequest*>(&request),
                              fn_71007376d8(reinterpret_cast<UnkSwarmTunables_l748424*>(swarm)));
        }
        return receiver->vtable->vf_0x188(receiver, &request);
    }
    case 4:
        return 1;
    default:  // blocked
        if (fn_7101161088(self->link->actor->receiver) && hit->field_0x1c == 0)
            hit->field_0x1c = 1;
        self->vtable->vf_0xa0(self, true);
        return 0;
    case 2: {
        self->vtable->vf_0xa0(self, true);
        actor->field_0x1c8->vtable->vf_0x1e0(actor->field_0x1c8, hit);
        result = receiver->vtable->vf_0x188(receiver, &request);

        u64 action;
        UnkStruct_7101176ea8* animation;
        if (!actor->field_0x210)
            // The jump leaves the scope of `mode` and `mask` open, so they keep slots of their own.
            goto own_movement;
        animation = actor->animation;
        action = GameManagerIdTable().field_0x1d78.data->Key();
        base::reflection::UnkReflTypeIdArg mode;
        mode.id = 0;
        base::reflection::UnkReflTypeIdArg mask;
        mask.id = base::global::timeline::AllLayers().bits;
        CAnimationComponent_SendActionToTrack(animation, action, 0xf4061ff25a2163d6, &mode,
                                              &g_action_blend_time_default, &g_anim_time_ref_start, &mask);
        fn_7100df31b8(g_unk_7101d47310, true, false, 2, base::global::CStrId::Empty(), true);
        actor = self->link->actor;
        if (UnkBounce_l33c500* bounce = actor->field_0x210) {
            bounce->field_0x7c = 0.0f;
            fn_710094b028(bounce, 0.1f);
            fn_710094ac50(bounce, 0.3f);
            f32 facing = fn_710002614c(&actor->transform).m[2];
            UnkMovementVec_71010d08d4 velocity = Scaled(-facing, 0.7f, 0.0f, tunable->field_0x40);
            fn_71010d08d4(reinterpret_cast<UnkMovement_71010d08d4*>(bounce), &velocity, true);
            fn_7100d7c828(reinterpret_cast<UnkActor*>(actor), &g_unk_7101648ea0, false);
        }

    own_movement:
        if (UnkOwnMovement_l32d684* movement = actor->movement) {
            UnkStruct_7101176ea8* track = actor->animation;
            UnkInsertRequest_l32d684 insert = DefaultRequest_l32d684();
            insert.insertFlags.bits |= 1;
            insert.action = 0xdef8e40da5acd4af;
            if (movement->state && movement->state->kind == 1) {
                CAnimationComponent_SendActionRequestRecordToTrack(
                    track, reinterpret_cast<const UnkRequest_7101176ea8*>(&insert), 0xf4061ff25a2163d6);
            } else {
                UnkParams_l32d684 enter = StateParams_l32d684(insert, g_unk_7101a22ce8 + 0x10);
                fn_710031433c(reinterpret_cast<UnkAccessTarget_la70e48*>(movement), &enter);
            }
            UnkMovementVec_71010d08d4 velocity = Scaled(0.0f, 1.0f, 0.0f, tunable->field_0x3c);
            fn_71010d08d4(reinterpret_cast<UnkMovement_71010d08d4*>(movement), &velocity, true);
        }
        return result;
    }
    }
}
