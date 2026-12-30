// build-flags: debug-info
// CRodotukSuckAttack's unit (990): one frame of the sucking. Catches the target when it is close enough, else pulls it
// (the player falls, the player info's effect runs over the cone in front of the owner); without a target in reach it
// stops pulling. Then the bombs: each one in reach is linked to the attack and drawn in, and goes off when it arrives,
// and the ones that got away are let go.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkZeroVector3.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/ActionInsertRequest.h"
#include "game/CAbilityGhostAura.h"
#include "game/CBombMovement.h"
#include "game/CLifeComponent.h"
#include "game/CMovementComponent.h"
#include "game/CPlayerInfo.h"
#include "game/CRodotukSuckAttack.h"
#include "game/UnkActionSend.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkRefList_l59cecc.h"
#include "game/UnkTU108.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2553.h"
#include "game/UnkTileOutline.h"
#include "game/UnkTilePoint.h"
#include "game/logic/collision/CPolygonCollectionShape.h"
#include "game_s2/WeakHandle.h"
#include "../../../src/game/UnkSmRequest_A5_b73.h"
#include "reflected/CCharClassIgnoreRodotukSuckAttackTrack.h"
#include "reflected/CSamusAirMovementState/CParams.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;
using base::reflection::ReflectedObject;

struct UnkBombExplodeMovement_ovb0078;
struct UnkBombTargetActor_ovb0078;
struct UnkPlayerInfoEffect_lf0dac0;
struct UnkRodotukAI;
struct UnkSuckAttack;

bool fn_710066aee8(UnkSuckAttack* self, void* arg);
u32 fn_710066b560(char* p0, char* p1);
void fn_710066c638(UnkRefList_l59cecc* list, const UnkRefPtr& ref);
f32 fn_7100672328(UnkRodotukAI* ai);
f32 fn_7100672364(UnkRodotukAI* ai);
f32 fn_7100672418(UnkRodotukAI* ai);
f32 fn_7100672470(char* p0);
f32 fn_71006724ac(char* p0);
f32 fn_71006724e8(char* p0);
f32 fn_7100672524(char* p0);
f32 fn_7100672560(char* p0);
f32 fn_710067259c(char* p0);
void fn_7100aaa7d8(UnkBombExplodeMovement_ovb0078* self, UnkBombTargetActor_ovb0078* actor, bool hit);
void CPlayerInfo_ActivateWithLoopingRumble(UnkPlayerInfoEffect_lf0dac0* self, const base::math::Vector3* pos, f32 a, f32 b, f32 c, f32 d,
                   const base::math::Vector3* other, void* source);

// The object when it is of the getter's class (or derives from it), else null.
template <class T>
static inline T* CastExisting(T* object, const base::reflection::CClass* (*get_class)()) {
    return fn_710009d50c(object->refl_GetDynamicClass(), get_class()) ? object : nullptr;
}

// The object as a T, or null when it is of another class.
template <class T>
static inline T* CastTo(ReflectedObject* object, const base::reflection::CClass* (*get_class)()) {
    return object ? CastExisting(static_cast<T*>(object), get_class) : nullptr;
}

// The default request: no action, the default time and start, no insert flags and the mask of all timeline
// layers.
static inline ActionInsertRequest DefaultRequest_l66b638() {
    return ActionInsertRequest(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                               base::global::timeline::AllLayers().bits);
}

// A 64-bit word at a 4-byte aligned offset.
typedef u64 UnkU64Align4_l66b638 __attribute__((aligned(4)));

// CSamusMovementState::CParams (vtable g_unk_7101a22cb8), given the vtable of the state it asks for.
struct UnkParams_l66b638 {
    void** vtable;
    ActionInsertRequest request;  // 0x8
    u32 field_0x38;
    UnkU64Align4_l66b638 field_0x3c;
    u32 field_0x44;

    explicit UnkParams_l66b638(void** state_vtable) : vtable(g_unk_7101a22cb8 + 2), request(DefaultRequest_l66b638()) {
        field_0x38 = 3;
        field_0x3c = 0;
        field_0x44 = 0;
        vtable = state_vtable;
    }

    // The id of the state the params are for.
    u32 GetStateId() { return reinterpret_cast<u32 (*)(UnkParams_l66b638*)>(vtable[0x18 / 8])(this); }
};
static_assert(sizeof(UnkParams_l66b638) == 0x48, "layout");

struct UnkMachine_l66b638;

// A state as the machine switches to it.
struct UnkStateBase_l66b638 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void OnEnter(u32 previous);
    virtual void OnExit(u32 next);
    virtual void vf_0x20();
    virtual void vf_0x28();

    UnkMachine_l66b638* machine;
    u32 id;
};

struct UnkState_l66b638 : UnkStateBase_l66b638 {
    virtual void SetParams(UnkParams_l66b638* params);
};

// The registered states, 4-byte aligned behind their count.
struct UnkStateArray_l66b638 {
    u32 count;
    u8 storage[16 * sizeof(UnkState_l66b638*)];

    UnkState_l66b638** begin() { return reinterpret_cast<UnkState_l66b638**>(storage); }
    UnkState_l66b638** end() { return begin() + count; }
};

// The player's movement state machine; state 0 may be missing.
struct UnkMachine_l66b638 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void OnEntered(UnkStateBase_l66b638* previous, UnkStateBase_l66b638* next);
    virtual void OnExited(UnkStateBase_l66b638* current, UnkStateBase_l66b638* next);

    void* owner;
    UnkState_l66b638* current;
    UnkState_l66b638* previous;
    UnkStateArray_l66b638 states;
    u32 pending;
    bool busy;

    // The registered state with `id`, or null.
    UnkState_l66b638* Find(u32 id) {
        UnkState_l66b638** it = states.begin();
        for (; it != states.end(); ++it) {
            if ((*it)->id == id)
                break;
        }
        return it != states.end() ? *it : nullptr;
    }

    void SwitchTo(u32 id) {
        SwitchState_A5_b73<15, true>(reinterpret_cast<UnkSmMachine_A5_b73*>(this), id,
                               reinterpret_cast<UnkSmState_A5_b73*>(current));
    }

    void SwitchToPending() {
        if (pending < 15)
            SwitchTo(pending);
    }
};
static_assert(__builtin_offsetof(UnkMachine_l66b638, busy) == 0xa8, "layout");

// The player's movement component.
struct UnkSuckedPlayerMovement_l66b638 {
    void** vtable;
    u8 pad_0x8[0x2cf0];
    UnkMachine_l66b638 machine;  // 0x2cf8

    bool vf_0x178() {
        return reinterpret_cast<bool (*)(UnkSuckedPlayerMovement_l66b638*)>(vtable[0x178 / 8])(this);
    }
};
static_assert(__builtin_offsetof(UnkSuckedPlayerMovement_l66b638, machine) == 0x2cf8, "layout");

// The Rodotuk's class: the squares of its radii say when a target is caught and when a bomb goes off.
struct UnkRodotukClass_l66b638 : ReflectedObject {
    u8 pad_0x8[0x410];
    bool is_reskin;  // 0x418
    u8 pad_0x419[0xf3];
    f32 catch_radius;  // 0x50c
    f32 bomb_radius;   // 0x510
};
static_assert(__builtin_offsetof(UnkRodotukClass_l66b638, catch_radius) == 0x50c, "layout");

struct UnkRodotukAI_l66b638 : ReflectedObject {
    u8 pad_0x8[0x8];
    UnkRodotukClass_l66b638* char_class;  // 0x10

    bool IsReskin() { return CastExisting(char_class, fn_7100408b2c)->is_reskin; }
};

struct UnkSuckBomb_l66b638 : ReflectedObject {
    u8 pad_0x8[0x10];
    UnkActor* actor;  // 0x18
    u8 pad_0x20[0x1b8];
    CVector3D velocity;  // 0x1d8
    u8 pad_0x1e4[0x24];
    CVector3D acceleration;  // 0x208
    u8 pad_0x214[0x274];
    bool exploded;  // 0x488
    u8 pad_0x489[0x27];
    WeakHandle* sucker;  // 0x4b0: the actor whose attack draws it in

    void SetVelocity(const CVector3D& v) {
        fn_71010d08d4(reinterpret_cast<UnkMovement_71010d08d4*>(this),
                      reinterpret_cast<const UnkMovementVec_71010d08d4*>(&v), true);
    }
    void AddImpulse(const CVector3D& impulse) {
        acceleration = acceleration + impulse;
        SetVelocity(impulse + velocity);
    }
    void Explode(UnkActor* actor_) {
        fn_7100aaa7d8(reinterpret_cast<UnkBombExplodeMovement_ovb0078*>(this),
                      reinterpret_cast<UnkBombTargetActor_ovb0078*>(actor_), true);
    }
    // The actor whose attack draws it in, or null.
    UnkActor* Sucker() const { return sucker ? reinterpret_cast<UnkActor*>(sucker->target) : nullptr; }
};
static_assert(__builtin_offsetof(UnkSuckBomb_l66b638, sucker) == 0x4b0, "layout");

// A counted reference to a bomb's weak handle (an UnkRefPtr, read as what it holds).
struct UnkSuckBombRef_l66b638 {
    WeakHandle* handle;

    bool IsEmpty() const { return handle == nullptr; }
    UnkSuckBomb_l66b638* Target() const { return reinterpret_cast<UnkSuckBomb_l66b638*>(handle->target); }
    UnkSuckBomb_l66b638* Get() const { return handle ? Target() : nullptr; }
    const UnkRefPtr& Ref() const { return *reinterpret_cast<const UnkRefPtr*>(this); }
};

struct UnkSuckBombList_l66b638 {
    UnkSuckBombRef_l66b638* data;
    u32 count;

    UnkSuckBombRef_l66b638* begin() { return data; }
    UnkSuckBombRef_l66b638* end() { return data + count; }
};

// The bombs the attack draws in.
struct UnkSuckedList_l66b638 : UnkRefList_l59cecc {
    // Where the reference to `key`'s object is, or -1; `empty` says whether `key` has no handle.
    s32 IndexOf(const UnkSuckBombRef_l66b638 key, bool empty) const {
        u32 i = 0;
        for (UnkRefNode_l59cecc* n = head; n; n = n->next, ++i) {
            if (reinterpret_cast<const UnkSuckBombRef_l66b638&>(n->ref).Get() == (empty ? nullptr : key.Target()))
                return static_cast<s32>(i);
        }
        return -1;
    }

    void Add(const UnkRefPtr& ref) {
        auto* node = static_cast<UnkRefNode_l59cecc*>(allocator->Allocate(sizeof(UnkRefNode_l59cecc), 8, flags));
        if (!node)
            return;
        new (&node->ref) UnkRefPtr(ref);
        node->next = nullptr;
        PushBack(node);
    }
};

struct UnkSuck_l66b638 {
    u8 pad_0x0[0x8];
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x18];
    UnkSuckedList_l66b638 bombs;  // 0x28
    u8 pad_0x58[0x10];
    bool pulling;  // 0x68: the player info's effect runs
    bool caught;   // 0x69
    u8 pad_0x6a[0x6];
    u8 cone[0x98];      // 0x70: the outlines the effect shows
    bool cone_changed;  // 0x108

    void StopPulling() {
        if (pulling) {
            fn_7100f0dd3c(reinterpret_cast<UnkPlayerInfo_ovb0071*>(g_unk_7101d47310->field_0x38));
            pulling = false;
        }
    }
};
static_assert(__builtin_offsetof(UnkSuck_l66b638, pulling) == 0x68, "layout");
static_assert(__builtin_offsetof(UnkSuck_l66b638, cone_changed) == 0x108, "layout");

static inline f32 Squared(f32 v) { return v * v; }

static inline CVector3D Pos(const UnkActor* actor) {
    return CVector3D{actor->field_0x44, actor->field_0x54, actor->field_0x64};
}

// The actor's up axis.
static inline CVector3D Up(const UnkActor* actor) {
    const base::math::Matrix44& m = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(actor->field_0x38));
    return CVector3D{m.m[1], m.m[5], m.m[9]};
}

static inline Vector3 UpVector(const UnkActor* actor) {
    const base::math::Matrix44& m = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(actor->field_0x38));
    return Vector3(m.m[1], m.m[5], m.m[9]);
}

static inline CVector2D Projected(const CVector3D& v) {
    CVector2D out;
    fn_710007b430(&out, &v);
    return out;
}

static inline UnkTilePoint FlatPoint(const CVector2D& p) { return UnkTilePoint{p.x, p.y, 0.0f}; }

static inline void AddPoint(UnkTileOutline* outline, UnkTilePoint&& point) {
    fn_7100118b94(outline, reinterpret_cast<UnkVec3_71003e6530*>(&point));
}

static inline void StartEffect(UnkPlayerInfoEffect_lf0dac0* info, const Vector3& pos, f32 a, f32 b, f32 c, f32 d,
                               const Vector3& up, void* source) {
    CPlayerInfo_ActivateWithLoopingRumble(info, &pos, a, b, c, d, &up, source);
}

static inline UnkActor* ActorOf(const UnkSuckBomb_l66b638* bomb) { return bomb ? bomb->actor : nullptr; }

// Whether no other attack draws the bomb in.
static inline bool IsFree(const UnkSuck_l66b638* self, const UnkSuckBomb_l66b638* bomb) {
    UnkActor* sucker = bomb->Sucker();
    return !sucker || sucker == self->owner;
}

// The weak handle of `target`, created on first use.
static inline WeakHandle* WeakHandleOf(UnkWeakTarget* target) {
    WeakHandle** slot = target->vf_0x28();
    if (!slot)
        return nullptr;
    WeakHandle* handle = *slot;
    if (!handle) {
        handle = static_cast<WeakHandle*>(AllocateObject(0x18, 0x3e));
        handle->ref_count = 0;
        *reinterpret_cast<void***>(handle) = &g_unk_7101a209e0[2];
        handle->target = target;
        AssignRef(slot, handle);
    }
    return handle;
}

// Hands the air state its params and requests it, if they are movement params.
static inline void RequestAir(UnkMachine_l66b638* machine, UnkParams_l66b638* params) {
    if (!fn_710009d50c(CSamusAirMovementState::CParams::refl_GetClass(), fn_71009b0304()))
        return;
    u32 id = params->GetStateId();
    if (id < 15) {
        if (UnkState_l66b638* state = machine->Find(id))
            state->SetParams(params);
    }
    machine->pending = id;
    if (!machine->busy)
        machine->SwitchToPending();
}

// CLEANUP(steering): barrier, goto: SwitchState_A5_b73's (UnkSmRequest_A5_b73.h), which this inlines
void fn_710066b638(UnkSuck_l66b638* self) {
    auto* ai = CastTo<UnkRodotukAI_l66b638>(static_cast<ReflectedObject*>(self->owner->field_0x240), fn_7100671df8);
    UnkActor* owner = self->owner;
    UnkRodotukClass_l66b638* def = static_cast<UnkRodotukAI_l66b638*>(owner->field_0x240)->char_class;
    void* animation = owner->field_0x220;
    if (!ai || !def || !animation || self->caught)
        return;

    UnkActor* target = fn_7100d7c990(owner);
    CLifeComponent* life = target ? target->field_0x1c0 : nullptr;
    if (target && fn_710066aee8(reinterpret_cast<UnkSuckAttack*>(self), target) && life && !fn_7101161088(life)) {
        f32 radius = def->catch_radius;
        if (DistanceSq(Pos(self->owner), Pos(target)) < radius * radius)
            self->caught = UnkSendAction(animation, 0x305fa41220d1276aull, 0xf4061ff25a2163d6ull, 0,
                                         base::global::timeline::AllLayers().bits);
        if (ai->IsReskin())
            return;
        void* movement = target->field_0x208;
        if (movement && (fn_71009e12d0(movement) || fn_71009e6434(static_cast<UnkHelper*>(movement)))) {
            auto* player_movement = static_cast<UnkSuckedPlayerMovement_l66b638*>(target->field_0x208);
            auto* player_animation = static_cast<UnkAnimationComponent*>(target->field_0x220);
            if ((player_movement && player_movement->vf_0x178()) ||
                (player_animation &&
                 fn_710117b348(player_animation, CCharClassIgnoreRodotukSuckAttackTrack::refl_GetClass()))) {
                self->StopPulling();
                return;
            }
            UnkParams_l66b638 params(reinterpret_cast<void**>(g_unk_7101a22ce8) + 2);
            params.request.action = 0x519ba7a1e35e9102;
            RequestAir(&static_cast<UnkSuckedPlayerMovement_l66b638*>(movement)->machine, &params);
        }
        if (fn_7100df5874(reinterpret_cast<UnkPlayer*>(g_unk_7101d47310)) || fn_7100df5a4c(g_unk_7101d47310)) {
            self->StopPulling();
        } else if (!self->pulling) {
            char* values = reinterpret_cast<char*>(ai);
            UnkRodotukAI* rodotuk = reinterpret_cast<UnkRodotukAI*>(ai);
            f32 b = fn_7100672470(values);
            f32 d = fn_71006724ac(values);
            f32 c = fn_7100672524(values);
            f32 a = fn_71006724e8(values);
            f32 back = fn_7100672364(rodotuk) - fn_7100672328(rodotuk);
            CVector2D eye;
            {
                CVector3D pos = Pos(self->owner) - Up(self->owner) * back;
                fn_710007b430(&eye, &pos);
            }
            f32 up_y = Up(self->owner).y;
            f32 up_x = Up(self->owner).x;
            // The middle of the cone's far side, and half that side.
            CVector2D far = eye;
            f32 reach = fn_7100672364(rodotuk);
            CVector2D axis = Projected(Up(self->owner));
            far = far + axis * reach;
            f32 angle = fn_7100672418(rodotuk);
            f32 half = reach / cosf(angle) * sinf(angle);

            UnkTileOutline outline;
            f32 dx = up_y * half;
            f32 dy = up_x * half;
            CVector2D right = {far.x + dx, far.y - dy};
            CVector2D left = {far.x - dx, far.y + dy};
            AddPoint(&outline, FlatPoint(eye));
            AddPoint(&outline, FlatPoint(right));
            AddPoint(&outline, FlatPoint(left));
            fn_7100119f98(&outline, true);
            fn_7100d633ec(reinterpret_cast<UnkTileOutlines*>(self->cone));
            fn_7100d62d40(reinterpret_cast<UnkTileOutlines*>(self->cone), &outline);
            self->cone_changed = true;

            StartEffect(reinterpret_cast<UnkPlayerInfoEffect_lf0dac0*>(g_unk_7101d47310->field_0x38),
                        Vector3(self->owner->field_0x44, self->owner->field_0x54, self->owner->field_0x64), a, b, c, d,
                        UpVector(self->owner), self->cone);
            self->pulling = true;
            UnkSendAction(animation, 0x2f42f624fd2d6769ull, 0xf4061ff25a2163d6ull, 0,
                          base::global::timeline::AllLayers().bits);
        }
    } else {
        if (ai->IsReskin())
            return;
        if (self->pulling) {
            UnkSendAction(animation, 0x694c6e1eeaf609d3ull, 0xf4061ff25a2163d6ull, 0,
                          base::global::timeline::AllLayers().bits);
            self->StopPulling();
        }
    }

    for (UnkSuckBombRef_l66b638& ref : *reinterpret_cast<UnkSuckBombList_l66b638*>(fn_7100aa9ecc())) {
        UnkSuckBomb_l66b638* held = ref.Get();
        const bool is_bomb = held && fn_710009d50c(held->refl_GetDynamicClass(), fn_7100aa9174());
        const bool empty = ref.IsEmpty();
        UnkSuckBomb_l66b638* bomb = is_bomb ? held : nullptr;
        UnkActor* actor = ActorOf(ref.Get());
        if (actor && bomb && !self->caught && !bomb->exploded && IsFree(self, bomb)) {
            if (!(fn_710066b560(reinterpret_cast<char*>(self), reinterpret_cast<char*>(actor)) & 1))
                continue;
            CVector3D way = Pos(self->owner) - Pos(actor);
            f32 distance_sq = LengthSq(way);
            CVector3D dir = Normalized(way);
            if (self->bombs.IndexOf(ref, ref.IsEmpty()) < 0) {
                auto* owner = reinterpret_cast<UnkWeakTarget*>(self->owner);
                AssignRef(&bomb->sucker, owner ? WeakHandleOf(owner) : nullptr);
                self->bombs.Add(ref.Ref());
                bomb->SetVelocity(dir * fn_7100672560(reinterpret_cast<char*>(ai)) + bomb->velocity);
            }
            if (distance_sq < def->bomb_radius * def->bomb_radius) {
                bomb->Explode(self->owner);
                bomb->AddImpulse(g_unk_7101647790);
            } else {
                bomb->acceleration = bomb->acceleration + dir * fn_710067259c(reinterpret_cast<char*>(ai));
            }
        } else if (self->bombs.IndexOf(ref, empty) >= 0) {
            if (self->caught) {
                if (LengthSq(Pos(self->owner) - Pos(actor)) < Squared(def->bomb_radius * 2.5f))
                    bomb->Explode(self->owner);
            }
            bomb->acceleration = bomb->acceleration + g_unk_7101647790;
            bomb->SetVelocity(g_unk_7101647790);
            fn_710066c638(&self->bombs, ref.Ref());
        }
    }
}
