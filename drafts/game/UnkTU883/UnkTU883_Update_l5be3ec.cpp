// CHydrogigaAIComponent's unit (unit 883): the boss's update. Updates its state machine (asking for state 3 once both
// tentacle parts are used up), keeps the half-empty water animations in step with the water level, and hits the parts
// the water no longer covers.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkUpdatedStateMachine.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "game/CAnimationComponent.h"
#include "game/CAttackComponent.h"
#include "game/CBossAIComponent.h"
#include "game/CWaterTriggerChangeComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkShakernautId.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU883.h"
#include "reflected/CCharClassHydrogigaHalfEmptyTrack.h"
#include "types.h"

using base::global::CStrId;
using base::global::timeline::AllLayers;
using base::global::timeline::NoLayers;

extern "C" int __cxa_guard_acquire(u64* guard);
extern "C" void __cxa_guard_release(u64* guard);

extern base::global::timeline::TLayers g_unk_7101d57cb8;  // every timeline layer, built on first use
extern u64 g_unk_7101d57cc0;                              // its guard

// AllLayers() with its guard named, so that it can be told from NoLayers()'s.
inline const base::global::timeline::TLayers& AllLayers_l5be3ec() {
    if (__builtin_expect(!(__atomic_load_n(reinterpret_cast<u8*>(&g_unk_7101d57cc0), __ATOMIC_ACQUIRE) & 1), 0)) {
        if (__cxa_guard_acquire(&g_unk_7101d57cc0)) {
            g_unk_7101d57cb8.bits = u8(~base::global::timeline::NoLayers().bits);
            __cxa_guard_release(&g_unk_7101d57cc0);
        }
    }
    return g_unk_7101d57cb8;
}

struct UnkAnimComp_l178aec;
bool fn_7101178aec(UnkAnimComp_l178aec* self, const u32* mask);

// An action by its name's hash.
struct UnkActionId_l5be3ec {
    u64 hash;
};
extern const UnkActionId_l5be3ec g_unk_710164a0c0;  // the half-empty idle
extern const UnkActionId_l5be3ec g_unk_710164a0c8;  // the full idle

struct UnkHydrogigaEntry_b63a3 {
    u8 pad_0x0[0x8];
    base::global::CStrId id;
    u8 pad_0x10[0x58 - 0x10];
};
struct UnkHydrogigaAIReset_b63a3;
void fn_71005c11fc(UnkHydrogigaAIReset_b63a3* self, UnkHydrogigaEntry_b63a3* entry, bool on);

struct UnkHydrogigaAI_A3_b66;
void CHydrogigaAIComponent_PublishAndDecayValue(UnkHydrogigaAI_A3_b66* self, f32 dt);

struct UnkHydrogigaAI_l5be3ec;
struct UnkHydrogigaZiplines_l5bf13c;
void fn_71005bf13c(UnkHydrogigaZiplines_l5bf13c* self);

// The boss's tunables.
struct UnkHydrogigaParams_l5be3ec {
    u8 pad_0x0[0x570];
    f32 field_0x570;
};

// A tentacle part: its owner and how much of it is used.
struct UnkHydrogigaPart_l5be3ec {
    u8 pad_0x0[0x18];
    u64 id;  // +0x18
    u8 pad_0x20[0x4b0 - 0x20];
    f32 limit;  // +0x4b0
    u8 pad_0x4b4[0x4bc - 0x4b4];
    f32 used;  // +0x4bc
};

struct UnkHydrogigaPartLink_l5be3ec {
    u8 pad_0x0[0x10];
    UnkHydrogigaPart_l5be3ec* part;

    bool UsedUp() const { return part->used >= part->limit; }
};

// The water a part shoots at (fn_71005c1008): whether its level is changing, and the level when it is not.
struct UnkHydrogigaWater_l5be3ec {
    u8 pad_0x0[0x44];
    bool changing;  // +0x44
    u8 pad_0x45[0x178 - 0x45];
    f32 level;  // +0x178
};

struct UnkHydrogigaState_l5be3ec {
    UnkHydrogigaParams_l5be3ec* params;    // +0x0
    UnkHydrogigaPartLink_l5be3ec* parts[2];  // +0x8
    bool field_0x18;
    bool field_0x19;
    u8 pad_0x1a[0x2c - 0x1a];
    s32 target_side;  // +0x2c
    u8 pad_0x30[0x40 - 0x30];
    UnkHydrogigaEntry_b63a3* entries;  // +0x40
    u8 pad_0x48[8];
    u32 entry_count;  // +0x50
};

struct UnkHydrogigaMovement_l5be3ec {
    u8 pad_0x0[0x50];
    f32 field_0x50;
    f32 field_0x54;
};

// The boss's state machine: states 0 to 6, 7 for none (base/UnkUpdatedStateMachine.h).
struct UnkHydrogigaMachine_l5be3ec {
    typedef base::UnkUpdatedState State;
    static const u32 kLast = 6;
    static const u32 kNone = 7;
    static const u32 kLastRepeat = 8;

    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void OnEntered(State* previous, State* next);
    virtual void OnLeft(State* current, State* next);

    void* owner;
    State* current;
    State* previous;
    base::UnkCountedArray<State*, 16> states;
    u32 pending;
    bool busy;

    bool Find(u32 id, State*& out) {
        u8* storage = states.storage;
        // Keeps the states' address from being derived from the machine's.
        asm("" : "+r"(storage));
        State** slot;
        out = base::FindStateSlot(storage, states.count, id, slot) ? *slot : nullptr;
        return out != nullptr;
    }

    // Leaves the current state for state `id`; only state 0 may be missing, which leaves it for none.
    inline void SwitchState(u32 id) {
        State* old = current;
        if (old && old->id == id)
            return;
        State* found;
        State* next;
        bool enter;
        if (Find(id, found)) {
            next = found;
            enter = true;
        } else {
            if (id != 0)
                return;
            next = nullptr;
            enter = false;
        }
        if (old) {
            old->vf_0x18(id);
            OnLeft(current, next);
        }
        previous = current;
        current = found;
        if (enter) {
            typedef void (*EnteredFn)(State*, s32);
            s32 previous_id = previous ? previous->id : kNone;
            EnteredFn entered = (*reinterpret_cast<EnteredFn**>(found))[2];
            entered(next, previous_id);
            OnEntered(previous, next);
        }
    }

    inline void ApplyPending() {
        u32 id = pending;
        if (id > kLast)
            return;
        SwitchState(id);
        pending = kNone;
    }

    void Request(u32 id) {
        pending = id;
        if (!busy)
            ApplyPending();
    }

    // Updates the current state and applies the state its update asks for; whether it asked for one.
    inline bool UpdateCurrent(f32 dt) {
        current->Update(dt);
        if (pending == kNone)
            return false;
        ApplyPending();
        return true;
    }

};

static inline void UpdateStates(UnkHydrogigaMachine_l5be3ec* states, f32 dt) {
    states->busy = true;
    states->ApplyPending();
    u32 repeats = 0;
    while (states->current) {
        if (!states->UpdateCurrent(dt) || repeats++ > states->kLastRepeat)
            break;
    }
    states->busy = false;
}

struct UnkHydrogigaAI_l5be3ec {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkActor* owner;  // +0x30
    u8 pad_0x38[0x149a0 - 0x38];
    UnkHydrogigaState_l5be3ec state;  // +0x149a0
    u8 pad_0x149f8[0x14ca8 - 0x149f8];
    UnkHydrogigaMachine_l5be3ec states;  // +0x14ca8
    u8 pad_0x14d58[0x14df4 - 0x14d58];
    f32 water_height;  // +0x14df4

    void vf_0x308() { reinterpret_cast<void (*)(UnkHydrogigaAI_l5be3ec*)>(vtable[0x308 / 8])(this); }
};
static_assert(__builtin_offsetof(UnkHydrogigaAI_l5be3ec, state) == 0x149a0, "layout");
static_assert(__builtin_offsetof(UnkHydrogigaAI_l5be3ec, states) == 0x14ca8, "layout");
static_assert(__builtin_offsetof(UnkHydrogigaAI_l5be3ec, water_height) == 0x14df4, "layout");

// A part's collider: a round shape under a transform.
struct UnkHydrogigaShape_l5be3ec {
    void** vtable;
    u8 pad_0x8[0xa0];
    f32 radius;  // +0xa8

    s32 Kind() { return reinterpret_cast<s32 (*)(UnkHydrogigaShape_l5be3ec*)>(vtable[0x18 / 8])(this); }
};

struct UnkHydrogigaTransform_l5be3ec {
    u8 pad_0x0[0x1c];
    f32 y;  // +0x1c
};

struct UnkHydrogigaCollider_l5be3ec {
    void** vtable;
    u8 pad_0x8[0x62];
    bool enabled;  // +0x6a
    u8 pad_0x6b[0x158 - 0x6b];
    UnkHydrogigaShape_l5be3ec* shape;  // +0x158

    const UnkHydrogigaTransform_l5be3ec* Transform() {
        typedef const UnkHydrogigaTransform_l5be3ec* (*Fn)(UnkHydrogigaCollider_l5be3ec*);
        return reinterpret_cast<Fn>(vtable[0x70 / 8])(this);
    }
};

static inline UnkHydrogigaShape_l5be3ec* AsSphere(UnkHydrogigaShape_l5be3ec* shape) {
    return shape->Kind() == 2 ? shape : nullptr;
}

static inline f32 Sign(f32 value) {
    return (value > 0.0f) - (value < 0.0f);
}

// The component's flags, passed by value as an action's are (game/UnkActionSend.h).
inline bool HasFlags_l5be3ec(UnkAnimationComponent* animation, UnkFlags_7101176ea8 flags) {
    return fn_7101178aec(reinterpret_cast<UnkAnimComp_l178aec*>(animation), &flags.value);
}
inline void SetFlags_l5be3ec(UnkAnimationComponent* animation, UnkFlags_7101176ea8 flags) {
    fn_7101178564(reinterpret_cast<UnkShakernautCtrl_b53*>(animation),
                  reinterpret_cast<const UnkShakernautId_b53*>(&flags), true, false);
}
inline void ClearFlags_l5be3ec(UnkAnimationComponent* animation, UnkFlags_7101176ea8 flags) {
    fn_71011785a8(reinterpret_cast<UnkShakernautCtrl_b53*>(animation),
                  reinterpret_cast<const UnkShakernautId_b53*>(&flags), true, false);
}

// The level of the water both parts fill.
static inline f32 WaterLevel(UnkHydrogigaState_l5be3ec* state) {
    auto* a = reinterpret_cast<UnkHydrogigaWater_l5be3ec*>(fn_71005c1008(state->parts[0]->part->id));
    auto* b = reinterpret_cast<UnkHydrogigaWater_l5be3ec*>(fn_71005c1008(state->parts[1]->part->id));
    if (a->changing | b->changing)
        return fn_7100a68874(reinterpret_cast<char*>(a->changing ? a : b));
    return a->level;
}

// Whether a track plays one of the two idle actions of the water.
static inline bool IsWaterIdle(const CStrId& action) {
    return action.data->Key() == 0x3954ef6c55b6cdf5 || action.data->Key() == 0xf8d7c7585050c061;
}

// CLEANUP(steering): barrier: the states' address comes from the component's base (self + 0x14ccc), not from the
// machine's; it sits in UnkHydrogigaMachine_l5be3ec::Find
// NON_MATCHING(minor): x25 and x26 are swapped.
void fn_71005be3ec(UnkHydrogigaAI_l5be3ec* self, f32 dt) {
    fn_71003ae15c(reinterpret_cast<UnkBossAI_l3ae15c*>(self), dt);
    UpdateStates(&self->states, dt);
    if (self->states.current && self->states.current->id == 2 && self->state.parts[0]->UsedUp() &&
        self->state.parts[1]->UsedUp() && (!self->owner->field_0x258 || !fn_7101136308(self->owner->field_0x258)))
        self->states.Request(3);

    UnkAnimationComponent* animation = static_cast<UnkAnimationComponent*>(self->owner->field_0x220);
    if (animation && fn_710117b348(animation, CCharClassHydrogigaHalfEmptyTrack::refl_GetClass())) {
        // Switches the tracks between the full and the half-empty idle when the water passes three quarters.
        const u32 half_empty_flag = 0x80;
        bool half_empty = HasFlags_l5be3ec(animation, half_empty_flag);
        bool changed;
        if (WaterLevel(&self->state) < 0.75f) {
            changed = !half_empty;
            if (changed)
                SetFlags_l5be3ec(animation, half_empty_flag);
        } else {
            changed = half_empty;
            if (changed)
                ClearFlags_l5be3ec(animation, half_empty_flag);
        }
        if (changed) {
            const u64 track = 0xf4061ff25a2163d6;
            const u64 left_track = 0xbd794f4bf6d1d598;
            const u64 right_track = 0x853f6fad912026e1;
            const UnkActionId_l5be3ec& idle_action = half_empty ? g_unk_710164a0c0 : g_unk_710164a0c8;
            CStrId action(*fn_7101177ae8(animation, track));
            CStrId left_action(*fn_7101177ae8(animation, left_track));
            u64 idle = idle_action.hash;
            CStrId right_action(*fn_7101177ae8(animation, right_track));
            if (IsWaterIdle(action))
                UnkSendAction(animation, idle, track, 2, AllLayers_l5be3ec().bits);
            if (IsWaterIdle(left_action))
                UnkSendAction(animation, idle, left_track, 2, NoLayers().bits);
            if (IsWaterIdle(right_action))
                UnkSendAction(animation, idle, right_track, 2, NoLayers().bits);
        }
    }

    if (!self->state.field_0x18) {
        auto* movement = static_cast<UnkHydrogigaMovement_l5be3ec*>(self->owner->field_0x1d0);
        if (movement && movement->field_0x50 - movement->field_0x54 >= self->state.params->field_0x570) {
            self->state.field_0x18 = true;
            self->state.field_0x19 = true;
        }
    }
    CHydrogigaAIComponent_PublishAndDecayValue(reinterpret_cast<UnkHydrogigaAI_A3_b66*>(self), dt);

    if (UnkCollisionContainer* collision = self->owner->field_0x2a0) {
        for (UnkHydrogigaEntry_b63a3 *entry = self->state.entries, *end = entry + self->state.entry_count; entry != end; ++entry) {
            auto* collider = reinterpret_cast<UnkHydrogigaCollider_l5be3ec*>(fn_71008640a4(collision, &entry->id));
            if (!collider || !collider->enabled)
                continue;
            f32 y = collider->Transform()->y;
            if (y - AsSphere(collider->shape)->radius + -20.0f <= self->water_height)
                fn_71005c11fc(reinterpret_cast<UnkHydrogigaAIReset_b63a3*>(self), entry, false);
        }
    }
    fn_71005bf13c(reinterpret_cast<UnkHydrogigaZiplines_l5bf13c*>(self));
    self->vf_0x308();

    UnkActor* target = fn_7100d7c990(self->owner);
    if (target && target->field_0x208) {
        if (fn_71009e6434(static_cast<UnkHelper*>(target->field_0x208))) {
            if (self->state.target_side == 0)
                self->state.target_side = Sign(target->field_0x44 - self->owner->field_0x44);
        } else {
            self->state.target_side = 0;
        }
    }
}
