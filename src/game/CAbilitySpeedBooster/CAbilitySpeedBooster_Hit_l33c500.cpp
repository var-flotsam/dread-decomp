// CAbilitySpeedBooster's unit: the boosting owner struck something (`hit`, whose attacker is what it struck).
// Answers with a damage request the other way round: the struck actor's AI component or its movement says what
// becomes of the hit. A plain one is scaled by the target's life or swarm component and dealt; one that stops
// the boost also throws the owner back, puts it in the air and ends the boost. Returns whether the hit is
// taken care of.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/ActionInsertRequest.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAbilitySpeedBooster.h"
#include "game/CAnimationComponent.h"
#include "game/CDamageSourceFactor.h"
#include "game/CMovementComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkMovementVec_71010d08d4.h"
#include "game/UnkTU1370.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU357.h"
#include "game/UnkTimelineComponent.h"
#include "game/UnkVec3fOps.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CSamusAirMovementState/CParams.h"
#include "types.h"

using base::global::CStrId;
using base::math::Vector3;
using base::reflection::ReflectedObject;

struct UnkRefl_fn_710032df00;
template <>
base::reflection::ReflectedObject*
base::reflection::refl_FindTyped<UnkRefl_fn_710032df00>(void*);

extern const u64 g_unk_7101649018;  // two timelines, reached through the GOT
extern const u64 g_unk_7101649020;

struct UnkSwarmTunables_l748424;  // as CSwarmControllerComponent_Start_l748424.cpp spells it
f32 fn_71007376d8(UnkSwarmTunables_l748424* tunables);

struct UnkHitAbility_l136bb4;
struct UnkHitInfo_l136bb4;

struct UnkBounce_l33c500;
void fn_710094b028(UnkBounce_l33c500* self, f32 value);
void fn_710094ac50(UnkBounce_l33c500* self, f32 value);

struct UnkSpeedBoosterTunable_l33c500 {
    u8 pad_0x0[0x40];
    f32 damage;       // 0x40
    f32 air_speed;    // 0x44
    f32 throw_speed;  // 0x48
};

// The damage request (game/DamageRequest.h names more of it).
struct UnkDamageRequest_l33c500 {
    u8 pad_0x0[0x8];
    WeakHandle* source;  // 0x8
    WeakHandle* target;  // 0x10
    u8 pad_0x18[0x48];
    void* field_0x60;
    s32 field_0x68;
    Vector3 position;  // 0x6c
    Vector3 field_0x78;
    Vector3 direction;  // 0x84
    f32 field_0x90;
    u32 field_0x94;
    void* field_0x98;
    u8 pad_0xa0[0x14];
    u32 flags;  // 0xb4
    u8 pad_0xb8[0x40];
    f32 amount;  // 0xf8
    u8 pad_0xfc[0x4];

    UnkDamageRequest_l33c500() { fn_71008c0c74(reinterpret_cast<UnkStruct_71008c0c74*>(this)); }
    ~UnkDamageRequest_l33c500() { fn_71008c1558(reinterpret_cast<UnkBase_71003cc474*>(this)); }

    void SetAmount(f32 value) { fn_71008c1538(reinterpret_cast<UnkRequest*>(this), value); }

    void SetDirections(Vector3 other, Vector3 own, f32 blend, u32 word) {
        field_0x94 = word;
        field_0x78 = own;
        direction = other;
        field_0x90 = blend;
    }

    // Takes where `hit` struck, seen from its other end: the directions swapped, the blend run the other way.
    void Reverse(const UnkDamageRequest_l33c500& hit) {
        field_0x68 = hit.field_0x68;
        position = hit.position;
        SetDirections(hit.field_0x78, hit.direction, 1.0f - hit.field_0x90, hit.field_0x94);
        field_0x60 = hit.field_0x98;
        field_0x98 = hit.field_0x60;
    }
};
static_assert(sizeof(UnkDamageRequest_l33c500) == 0x100, "request layout");

struct UnkComponentHolder_l33c500 {
    u8 pad_0x0[0x10];
    ReflectedObject* component;  // 0x10
};

struct UnkLife_l33c500 : ReflectedObject {
    u8 pad_0x8[0xa0];
    u8 table[0x8];  // 0xa8
};

struct UnkDamageReceiver_l33c500;
struct UnkDamageReceiverVtbl_l33c500 {
    u8 pad_0x0[0x188];
    u32 (*vf_0x188)(UnkDamageReceiver_l33c500* self, UnkDamageRequest_l33c500* request);
};
struct UnkDamageReceiver_l33c500 {
    UnkDamageReceiverVtbl_l33c500* vtbl;
    u8 pad_0x8[0x8];
    ReflectedObject* life;  // 0x10
    u8 pad_0x18[0x3c];
    f32 damage;  // 0x54

    u32 Take(UnkDamageRequest_l33c500* request) { return vtbl->vf_0x188(this, request); }
};

struct UnkFilter_l33c500;
struct UnkFilterVtbl_l33c500 {
    u8 pad_0x0[0x78];
    s32 (*vf_0x78)(UnkFilter_l33c500* self, void* victim, void* attacker, UnkDamageRequest_l33c500* request);
};
struct UnkFilter_l33c500 {
    UnkFilterVtbl_l33c500* vtbl;

    s32 vf_0x78(void* victim, void* attacker, UnkDamageRequest_l33c500* request) {
        return vtbl->vf_0x78(this, victim, attacker, request);
    }
};
struct UnkFilterHolder_l33c500 {
    u8 pad_0x0[0x1610];
    UnkFilter_l33c500* filter;  // 0x1610
};

struct UnkStruckMovement_l33c500;
struct UnkStruckMovementVtbl_l33c500 {
    u8 pad_0x0[0x2a0];
    s32 (*vf_0x2a0)(UnkStruckMovement_l33c500* self, void* victim, void* attacker);
};
struct UnkStruckMovement_l33c500 {
    UnkStruckMovementVtbl_l33c500* vtbl;

    s32 vf_0x2a0(void* victim, void* attacker) { return vtbl->vf_0x2a0(this, victim, attacker); }
};

struct UnkHitListener_l33c500;
struct UnkHitListenerVtbl_l33c500 {
    u8 pad_0x0[0x1e0];
    void (*vf_0x1e0)(UnkHitListener_l33c500* self, const UnkDamageRequest_l33c500* hit);
};
struct UnkHitListener_l33c500 {
    UnkHitListenerVtbl_l33c500* vtbl;
};

// The movement an actor has at +0x210.
struct UnkBounce_l33c500 {
    u8 pad_0x0[0x7c];
    f32 field_0x7c;
};

// TActionInsertFlagset with an assignment of its own, so that a request's assignment copies its two flag
// sets one by one after the block of plain members.
struct UnkInsertFlags_l33c500 {
    u32 bits;

    explicit UnkInsertFlags_l33c500(u32 bits_) : bits(bits_) {}
    UnkInsertFlags_l33c500(const UnkInsertFlags_l33c500& other) = default;
    UnkInsertFlags_l33c500& operator=(const UnkInsertFlags_l33c500& other) {
        bits = other.bits;
        return *this;
    }
};

// ActionInsertRequest with those flag sets.
struct UnkInsertRequest_l33c500 {
    s64 action;                          // 0x0
    ActionBlendTime time;                // 0x8
    AnimTimeRef start;                   // 0x18
    UnkInsertFlags_l33c500 insertFlags;  // 0x24
    UnkInsertFlags_l33c500 layers;       // 0x28

    UnkInsertRequest_l33c500(ActionBlendTime time_, AnimTimeRef start_, u32 layers_)
        : action(-1), time(time_), start(start_), insertFlags(0), layers(layers_) {}
};
static_assert(sizeof(UnkInsertRequest_l33c500) == sizeof(ActionInsertRequest), "layout");

// The default request: no action, the default time and start, no insert flags and the mask of all timeline
// layers.
static inline UnkInsertRequest_l33c500 DefaultRequest_l33c500() {
    return UnkInsertRequest_l33c500(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                                    base::global::timeline::AllLayers().bits);
}

// CSamusMovementState::CParams (vtable g_unk_7101a22cb8), then the vtable of the class built on it.
struct UnkParams_l33c500 {
    void* vtable;
    UnkInsertRequest_l33c500 request;  // 0x8
    u32 field_0x38;
    Vector3 field_0x3c;

    explicit UnkParams_l33c500(void* state_vtable)
        : vtable(reinterpret_cast<char*>(g_unk_7101a22cb8) + 0x10),
          request(DefaultRequest_l33c500()),
          field_0x38(3),
          field_0x3c(0.0f, 0.0f, 0.0f) {
        vtable = state_vtable;
    }
};
static_assert(sizeof(UnkParams_l33c500) == 0x48, "layout");

// The air state's params that ask for `request`.
static inline UnkParams_l33c500 AirParams_l33c500(const UnkInsertRequest_l33c500& request) {
    UnkParams_l33c500 params(g_unk_7101a22ce8 + 0x10);
    params.request = request;
    return params;
}

struct UnkMoveState_l33c500 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void OnEnter(s32 previous);
    virtual void OnExit(s32 next);
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void SetParams(UnkParams_l33c500* params);

    void* machine;
    u32 id;
};

struct UnkMoveMachine_l33c500 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void OnEntered(UnkMoveState_l33c500* previous, UnkMoveState_l33c500* next);
    virtual void OnExited(UnkMoveState_l33c500* current, UnkMoveState_l33c500* next);

    void* owner;
    UnkMoveState_l33c500* current;
    UnkMoveState_l33c500* previous;
    u32 count;
    u32 states[0x20];  // UnkMoveState_l33c500* entries, 4-byte aligned
    u32 pending;
    bool busy;

    UnkMoveState_l33c500** States() { return reinterpret_cast<UnkMoveState_l33c500**>(states); }

    bool IsIn(u32 id) const { return current && current->id == id; }

    // Looks up the registered state with `id`.
    bool Find(u32 id, UnkMoveState_l33c500*& out) {
        UnkMoveState_l33c500** p = States();
        UnkMoveState_l33c500** end = p + count;
        while (p != end && (*p)->id != id)
            ++p;
        if (p == end)
            return false;
        out = *p;
        return out != nullptr;
    }

    void SwitchTo(u32 id) {
        if (current && current->id == id)
            return;
        UnkMoveState_l33c500* next;
        if (!Find(id, next))
            return;
        if (current) {
            current->OnExit(id);
            OnExited(current, next);
        }
        previous = current;
        current = next;
        next->OnEnter(previous ? previous->id : 15);
        OnEntered(previous, next);
    }

    void Request(u32 id) {
        pending = id;
        if (busy)
            return;
        SwitchTo(id);
        pending = 15;
    }
};
static_assert(__builtin_offsetof(UnkMoveMachine_l33c500, busy) == 0xa8, "layout");

struct UnkOwnMovement_l33c500 {
    u8 pad_0x0[0x2cf8];
    UnkMoveMachine_l33c500 machine;  // 0x2cf8
};
static_assert(__builtin_offsetof(UnkOwnMovement_l33c500, machine) == 0x2cf8, "layout");

struct UnkActor_l33c500 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38
    u8 pad_0x78[0x1b8 - 0x78];
    UnkDamageReceiver_l33c500* receiver;  // 0x1b8
    u8 pad_0x1c0[0x8];
    UnkHitListener_l33c500* listener;  // 0x1c8
    u8 pad_0x1d0[0x38];
    UnkMovement_71010d08d4* movement;  // 0x208
    UnkBounce_l33c500* bounce;         // 0x210
    u8 pad_0x218[0x8];
    UnkStruct_7101176ea8* animation;  // 0x220
    u8 pad_0x228[0x18];
    UnkFilterHolder_l33c500* field_0x240;
};
static_assert(__builtin_offsetof(UnkActor_l33c500, field_0x240) == 0x240, "layout");

struct UnkOwner_l33c500 {
    u8 pad_0x0[0x30];
    UnkActor_l33c500* actor;  // 0x30
};

struct UnkSpeedBooster_l33c500 {
    u8 pad_0x0[0xc0];
    UnkOwner_l33c500* owner;  // 0xc0
};

static inline void* Target_l33c500(WeakHandle* handle) {
    return handle ? handle->target : nullptr;
}

// Hands the air state (id 1) its params and requests it, if the air params are movement params.
static inline void RequestAir_l33c500(UnkMoveMachine_l33c500* machine, UnkParams_l33c500* params) {
    if (!fn_710009d50c(CSamusAirMovementState::CParams::refl_GetClass(), fn_71009b0304()))
        return;
    UnkMoveState_l33c500* state;
    if (machine->Find(1, state))
        state->SetParams(params);
    machine->Request(1);
}

static inline void AddVelocity_l33c500(UnkMovement_71010d08d4* movement, const Vector3& velocity) {
    fn_71010d08d4(movement, reinterpret_cast<const UnkMovementVec_71010d08d4*>(&velocity), true);
}

s32 fn_710033c500(UnkHitAbility_l136bb4* ability, UnkHitInfo_l136bb4* hit_info) {
    UnkSpeedBooster_l33c500* self = reinterpret_cast<UnkSpeedBooster_l33c500*>(ability);
    const UnkDamageRequest_l33c500* hit = reinterpret_cast<const UnkDamageRequest_l33c500*>(hit_info);
    UnkActor_l33c500* actor = self->owner->actor;
    UnkDamageRequest_l33c500 request;
    request.Reverse(*hit);
    AssignRef(&request.source, fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(actor)));
    AssignRef(&request.target, fn_7100d78378(static_cast<UnkWeakTarget*>(Target_l33c500(hit->source))));
    const UnkSpeedBoosterTunable_l33c500* tunable =
        reinterpret_cast<const UnkSpeedBoosterTunable_l33c500*>(&g_tunable_ability_speed_booster);
    request.SetAmount(tunable->damage);
    request.flags = 0x2000000;

    UnkActor_l33c500* struck = reinterpret_cast<UnkActor_l33c500*>(hit->source->target);
    UnkDamageReceiver_l33c500* receiver = struck->receiver;
    s32 answer;
    if (UnkFilterHolder_l33c500* holder = struck->field_0x240) {
        answer = holder->filter->vf_0x78(Target_l33c500(request.target), Target_l33c500(request.source), &request);
    } else if (UnkStruckMovement_l33c500* movement = reinterpret_cast<UnkStruckMovement_l33c500*>(
                   base::reflection::refl_FindTyped<UnkRefl_fn_710032df00>(struck))) {
        answer = movement->vf_0x2a0(Target_l33c500(hit->target), Target_l33c500(hit->source));
    } else {
        answer = 1;
    }

    if (!receiver) {
        switch (answer) {
        case 2:
        case 3:
            answer = 3;
            break;
        default:
            answer = 4;
            break;
        }
    }
    switch (answer) {
    case 1: {
        fn_7100d7c828(reinterpret_cast<UnkActor*>(self->owner->actor), &g_unk_7101649018, false);
        request.SetAmount(receiver->damage);
        ReflectedObject* life = receiver->life;
        if (life && fn_710009d50c(life->refl_GetDynamicClass(), fn_71008b3b04())) {
            f32 factor = CDamageSourceFactor_GetFactorForDamageFlags(
                reinterpret_cast<UnkRobotSoldierTable_A2_b69*>(static_cast<UnkLife_l33c500*>(life)->table),
                request.flags);
            if (!(factor >= 1.0f))
                request.SetAmount(1.0f / factor * request.amount + 0.001f);
        } else if (UnkWeakTarget* swarm = fn_7100286ad4(Target_l33c500(hit->source))) {
            ReflectedObject* controller = reinterpret_cast<UnkComponentHolder_l33c500*>(swarm)->component;
            if (controller && fn_710009d50c(controller->refl_GetDynamicClass(), fn_7100733464()))
                request.SetAmount(fn_71007376d8(reinterpret_cast<UnkSwarmTunables_l748424*>(controller)));
        }
        return receiver->Take(&request);
    }
    case 2: {
        actor->listener->vtbl->vf_0x1e0(actor->listener, hit);
        u32 taken = receiver->Take(&request);
        if (actor->bounce) {
            fn_7100df31b8(g_unk_7101d47310, true, false, 2, CStrId::Empty(), true);
            actor = self->owner->actor;
            if (UnkBounce_l33c500* bounce = actor->bounce) {
                bounce->field_0x7c = 0.0f;
                fn_710094b028(bounce, 0.1f);
                fn_710094ac50(bounce, 0.3f);
                const base::math::Matrix44& transform = fn_710002614c(&actor->transform);
                AddVelocity_l33c500(reinterpret_cast<UnkMovement_71010d08d4*>(bounce),
                                    Vector3(-transform.m[2], 0.7f, 0.0f) * tunable->throw_speed);
                fn_7100d7c828(reinterpret_cast<UnkActor*>(actor), &g_unk_7101649020, false);
            }
        }
        if (UnkMovement_71010d08d4* movement = actor->movement) {
            UnkMoveMachine_l33c500* machine = &reinterpret_cast<UnkOwnMovement_l33c500*>(movement)->machine;
            UnkStruct_7101176ea8* animation = actor->animation;
            UnkInsertRequest_l33c500 action = DefaultRequest_l33c500();
            action.insertFlags.bits |= 1;
            action.action = 0xf50dc228bd6e1fbf;
            if (machine->IsIn(1)) {
                CAnimationComponent_SendActionRequestRecordToTrack(
                    animation, reinterpret_cast<const UnkRequest_7101176ea8*>(&action), 0xf4061ff25a2163d6);
            } else {
                UnkParams_l33c500 params = AirParams_l33c500(action);
                RequestAir_l33c500(machine, &params);
            }
            AddVelocity_l33c500(movement, Vector3(0.0f, 1.0f, 0.0f) * tunable->air_speed);
        }
        fn_710033cd50(reinterpret_cast<UnkUnit435Self*>(self), 1);
        return taken;
    }
    case 4:
        return 1;
    default:
        return 0;
    }
}
