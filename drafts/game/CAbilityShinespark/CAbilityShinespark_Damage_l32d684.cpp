// CAbilityShinespark's unit: what the spark does to something that struck its owner. Turns the hit round into a
// damage request against the attacker, asks the attacker whether it takes it, and then hurts it, stops the spark and
// throws the owner back, or marks the hit as blocked.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../src/game_s2/UnkSpitSend.h"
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
f32 fn_71007376d8(void* swarm);
void fn_710094b028(void* movement, f32 value);
void fn_710094ac50(void* movement, f32 value);

struct UnkShinesparkTunable_l32d684 {
    u8 pad_0x0[0x38];
    f32 damage;       // 0x38
    f32 hop_speed;    // 0x3c
    f32 throw_speed;  // 0x40
};

// A hit's damage (the layout of game/DamageRequest.h).
struct UnkDamageData_l32d684 {
    void** vtable;
    WeakHandle* source;  // 0x8
    WeakHandle* target;  // 0x10
    u8 pad_0x18[0x4];
    s32 mode;  // 0x1c
    u8 pad_0x20[0x40];
    void* object;        // 0x60
    s32 field_0x68;      // 0x68
    Vector3 position;    // 0x6c
    CVector3D from;      // 0x78
    CVector3D to;        // 0x84
    f32 fraction;        // 0x90
    u32 field_0x94;      // 0x94
    void* other_object;  // 0x98
    u8 pad_0xa0[0x14];
    u32 flags;  // 0xb4
    u8 pad_0xb8[0x40];
    f32 amount;  // 0xf8

    void SetPath(CVector3D to_, CVector3D from_, f32 fraction_, u32 field_0x94_) {
        field_0x94 = field_0x94_;
        from = from_;
        to = to_;
        fraction = fraction_;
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
    f32 damage;  // 0x54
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

struct UnkAirMovement_l32d684 {
    u8 pad_0x0[0x7c];
    u32 field_0x7c;
};

struct UnkMovementState_l32d684 {
    u8 pad_0x0[0x10];
    s32 kind;
};

struct UnkGroundMovement_l32d684 {
    u8 pad_0x0[0x2d08];
    UnkMovementState_l32d684* state;  // 0x2d08
};

struct UnkShinesparkActor_l32d684 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38
    u8 pad_0x78[0x1b8 - 0x78];
    void* receiver;  // 0x1b8
    u8 pad_0x1c0[0x8];
    UnkActorEvents_l32d684* events;  // 0x1c8
    u8 pad_0x1d0[0x38];
    UnkGroundMovement_l32d684* ground;  // 0x208
    UnkAirMovement_l32d684* air;        // 0x210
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

// The request handed to the ground movement: which state it asks for is in its vtable.
struct UnkReqBase_l32d684 {
    void* vtable;
    UnkReqBase_l32d684() { vtable = g_unk_7101a22cb8 + 2; }
};

struct UnkReqSpeed_l32d684 {
    f32 x;
    f32 y;
};

struct UnkRequest_l32d684 : UnkReqBase_l32d684 {
    ActionInsertRequest params;
    u32 mode;
    UnkReqSpeed_l32d684 speed;
    u32 field_0x44;

    void SetStart(AnimTimeRef start) { params.start = start; }

    UnkRequest_l32d684(const ActionInsertRequest& insert, void* state_vtable)
        : params(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                 base::global::timeline::AllLayers().bits) {
        params.action = insert.action;
        params.time = insert.time;
        SetStart(insert.start);
        params.insertFlags = insert.insertFlags;
        params.mask = insert.mask;
        vtable = state_vtable;
        mode = 3;
        speed = UnkReqSpeed_l32d684();
        field_0x44 = 0;
    }
};
static_assert(sizeof(UnkRequest_l32d684) == 0x48, "layout");

static inline UnkWeakTarget* Target(const WeakHandle* handle) {
    return handle ? handle->target : nullptr;
}

static inline UnkMovementVec_71010d08d4 Scaled(f32 x, f32 y, f32 z, f32 speed) {
    return {x * speed, y * speed, z * speed};
}

s32 fn_710032d684(UnkShinespark_l32d684* self, UnkDamageData_l32d684* hit) {
    UnkShinesparkActor_l32d684* actor = self->link->actor;
    UnkDamageRequest_l32d684 request;
    request.field_0x68 = hit->field_0x68;
    request.position = hit->position;
    request.SetPath(hit->from, hit->to, 1.0f - hit->fraction, hit->field_0x94);
    request.object = hit->other_object;
    request.other_object = hit->object;
    AssignRef(&request.source, fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(actor)));
    AssignRef(&request.target, fn_7100d78378(Target(hit->source)));
    const UnkShinesparkTunable_l32d684* tunable =
        reinterpret_cast<const UnkShinesparkTunable_l32d684*>(&g_tunable_ability_shinespark);
    fn_71008c1538(reinterpret_cast<UnkRequest*>(&request), tunable->damage);
    request.flags = 0x8000;

    // What the attacker makes of it.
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
        fn_71008c1538(reinterpret_cast<UnkRequest*>(&request), receiver->damage);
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
                fn_71008c1538(reinterpret_cast<UnkRequest*>(&request), fn_71007376d8(swarm));
        }
        return receiver->vtable->vf_0x188(receiver, &request);
    }
    case 4:
        return 1;
    default:  // blocked
        if (fn_7101161088(self->link->actor->receiver) && hit->mode == 0)
            hit->mode = 1;
        self->vtable->vf_0xa0(self, true);
        return 0;
    case 2: {
        self->vtable->vf_0xa0(self, true);
        actor->events->vtable->vf_0x1e0(actor->events, hit);
        result = receiver->vtable->vf_0x188(receiver, &request);

        // The jump skips these, so they keep slots of their own.
        u64 action;
        UnkStruct_7101176ea8* animation;
        if (!actor->air)
            goto on_ground;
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
        if (UnkAirMovement_l32d684* air = actor->air) {
            air->field_0x7c = 0;
            fn_710094b028(air, 0.1f);
            fn_710094ac50(air, 0.3f);
            f32 facing = fn_710002614c(&actor->transform).m[2];
            UnkMovementVec_71010d08d4 velocity = Scaled(-facing, 0.7f, 0.0f, tunable->throw_speed);
            fn_71010d08d4(reinterpret_cast<UnkMovement_71010d08d4*>(air), &velocity, true);
            fn_7100d7c828(reinterpret_cast<UnkActor*>(actor), &g_unk_7101648ea0, false);
        }

    on_ground:
        if (UnkGroundMovement_l32d684* ground = actor->ground) {
            UnkStruct_7101176ea8* track = actor->animation;
            ActionInsertRequest insert(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                                       base::global::timeline::AllLayers().bits);
            insert.insertFlags.bits |= 1;
            insert.action = 0xdef8e40da5acd4af;
            if (ground->state && ground->state->kind == 1) {
                CAnimationComponent_SendActionRequestRecordToTrack(
                    track, reinterpret_cast<const UnkRequest_7101176ea8*>(&insert), 0xf4061ff25a2163d6);
            } else {
                UnkRequest_l32d684 enter(insert, g_unk_7101a22ce8 + 0x10);
                fn_710031433c(reinterpret_cast<UnkAccessTarget_la70e48*>(ground), &enter);
            }
            UnkMovementVec_71010d08d4 velocity = Scaled(0.0f, 1.0f, 0.0f, tunable->hop_speed);
            fn_71010d08d4(reinterpret_cast<UnkMovement_71010d08d4*>(ground), &velocity, true);
        }
        return result;
    }
    }
}
