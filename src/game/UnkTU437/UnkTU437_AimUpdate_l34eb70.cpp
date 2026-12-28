// UnkTU437's unit (CAimComponent): the update. Advances three timers, hands the aim over from the old
// target to the new one, reads the angle limits from the animation's track and runs the state machine
// at +0x40.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/UnkCountedArray.h"
#include "base/UnkDestructors.h"
#include "base/global/CRntVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CAnimationComponent.h"
#include "game/CComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU437.h"
#include "reflected/CCharClassOverrideAnalogAimInvalidAnglesTrack.h"
#include "types.h"

struct UnkAimState_l34eb70 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
    virtual void vf_0x20(f32 dt);        // updated
    u64 field_0x8;
    u32 id;
};


struct UnkAimMachine_l34eb70 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(UnkAimState_l34eb70* previous, UnkAimState_l34eb70* next);
    virtual void vf_0x28(UnkAimState_l34eb70* current, UnkAimState_l34eb70* next);

    u64 field_0x8;
    UnkAimState_l34eb70* current;
    UnkAimState_l34eb70* previous;
    base::UnkCountedArray<UnkAimState_l34eb70*, 16> states;
    u32 pending;
    bool busy;
};

static inline bool FindState_l34eb70(UnkAimMachine_l34eb70* self, u32 id, UnkAimState_l34eb70*& out) {
    out = base::FindState(self->states, id);
    return out != nullptr;
}

// Moves to the pending state (none for id 0), then clears the request.
// CLEANUP(steering): goto: one exit for the unknown id and the transition, as the original branches
static inline void ApplyPending_l34eb70(UnkAimMachine_l34eb70* self) {
    u32 id = self->pending;
    if (id > 4)
        return;
    UnkAimState_l34eb70* current = self->current;
    if (!current || current->id != id) {
        UnkAimState_l34eb70* found;
        UnkAimState_l34eb70* next;
        u32 enter;
        if (FindState_l34eb70(self, id, found)) {
            next = found;
            enter = true;
        } else {
            if (id != 0)
                // An id that names no state only clears the request. A return here does not give the original's blocks.
                goto done;
            enter = false;
            next = nullptr;
        }
        if (current) {
            current->vf_0x18(id);
            self->vf_0x28(self->current, next);
        }
        self->previous = self->current;
        self->current = found;
        if (enter) {
            // The entered slot is read from the stored pointer and called on `next` (the same object).
            typedef void (*EnteredFn)(UnkAimState_l34eb70*, s32);
            s32 previous_id = self->previous ? self->previous->id : 5;
            EnteredFn entered = (*reinterpret_cast<EnteredFn**>(found))[2];
            entered(next, previous_id);
            self->vf_0x20(self->previous, next);
        }
    }
done:
    self->pending = 5;
}

// CLEANUP(steering): goto: inlines ApplyPending_l34eb70
static inline void Update_l34eb70(UnkAimMachine_l34eb70* self, f32 dt) {
    self->busy = true;
    ApplyPending_l34eb70(self);
    u32 i = 0;
    while (UnkAimState_l34eb70* state = self->current) {
        state->vf_0x20(dt);
        if (self->pending == 5)
            break;
        ApplyPending_l34eb70(self);
        if (++i == 10)
            break;
    }
    self->busy = false;
}

// A counted holder of an object (what the handles at +0x630, +0x638 and +0x680 refer to).
struct UnkAimHeld_l34eb70 : base::RefCounted {
    void* object;  // 0x10
};

struct UnkAimTargetView_l34eb70 {
    virtual void vf_0x0();
    void Virtual(u32 slot, bool on) {
        reinterpret_cast<void (*)(UnkAimTargetView_l34eb70*, bool)>((*reinterpret_cast<void***>(this))[slot / 8])(
            this, on);
    }
};

struct UnkAimTunable_l34eb70 {
    u8 pad_0x0[0x78];
    f32 delay;  // 0x78
};

struct UnkAimAnglesTrack_l34eb70 {
    u8 pad_0x0[0x1c];
    f32 from;  // 0x1c
    u32 pad_0x20;
    f32 to;  // 0x24
};

struct UnkAimTrackInfo_l34eb70 {
    u8 pad_0x0[0x24];
    s32 steps;  // 0x24
};

struct UnkAimOwner_l34eb70 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
};

struct UnkAim_l34eb70 {
    u8 pad_0x0[0x30];
    UnkAimOwner_l34eb70* owner;  // 0x30
    u8 pad_0x38[0x8];
    UnkAimMachine_l34eb70 machine;  // 0x40
    u8 pad_0xf0[0x2b0 - 0xf0];
    UnkAimTunable_l34eb70* tunable;  // 0x2b0
    u8 pad_0x2b8[0x2c0 - 0x2b8];
    f32 angle_from;   // 0x2c0
    f32 angle_to;     // 0x2c4
    bool field_0x2c8;
    f32 angle_range;  // 0x2cc
    u8 pad_0x2d0[0x2d8 - 0x2d0];
    f32 field_0x2d8;
    u8 pad_0x2dc[0x4cc - 0x2dc];
    f32 timer;       // 0x4cc
    f32 field_0x4d0;
    f32 cooldown;    // 0x4d4
    bool field_0x4d8;
    u8 pad_0x4d9[0x62c - 0x4d9];
    bool keep_target;               // 0x62c
    base::CountedRef next_target;  // 0x630
    base::CountedRef target;       // 0x638
    u8 pad_0x640[0x8];
    base::global::CRntVector<base::UnkRefPtrMember> held;  // 0x648
    u8 pad_0x670[0x680 - 0x670];
    base::CountedRef field_0x680;
    u8 pad_0x688[0x691 - 0x688];
    bool field_0x691;
};
static_assert(__builtin_offsetof(UnkAim_l34eb70, machine.pending) == 0xe4, "layout");
static_assert(__builtin_offsetof(UnkAim_l34eb70, timer) == 0x4cc, "layout");
static_assert(__builtin_offsetof(UnkAim_l34eb70, held) == 0x648, "layout");
static_assert(__builtin_offsetof(UnkAim_l34eb70, field_0x691) == 0x691, "layout");

struct UnkAimUpdate_b49;
void fn_7100344904(UnkAim_l34eb70* self, f32 dt);
char* fn_710034f220(char* p0);

static inline void* HeldObject_l34eb70(const base::CountedRef& handle) {
    auto* held = static_cast<UnkAimHeld_l34eb70*>(handle.ptr);
    return held ? held->object : nullptr;
}

// CLEANUP(steering): goto: ApplyPending_l34eb70's one exit, which the original's block layout needs
void fn_710034eb70(UnkAim_l34eb70* self, f32 dt) {
    fn_71010c4234(reinterpret_cast<char*>(self));
    fn_7100344904(self, dt);
    fn_7100347540(reinterpret_cast<UnkAimUpdate_b49*>(self));

    f32 timer = self->timer;
    if (timer >= 0.0f) {
        UnkAimTunable_l34eb70* tunable = self->tunable;
        bool before = timer < tunable->delay;
        self->timer = timer + dt;
        if (before && self->timer >= tunable->delay)
            self->field_0x2d8 = 0.001f;
    }
    if (self->field_0x4d0 >= 0.0f)
        self->field_0x4d0 += dt;
    if (self->cooldown > 0.0f) {
        self->cooldown -= dt;
        if (self->cooldown < 0.0f)
            self->cooldown = 0.0f;
    }

    if (self->next_target.ptr && HeldObject_l34eb70(self->next_target) && self->keep_target) {
        if (auto* view = static_cast<UnkAimTargetView_l34eb70*>(
                fn_710035379c(HeldObject_l34eb70(self->next_target))))
            view->Virtual(0x168, true);
    } else if (self->target.ptr && HeldObject_l34eb70(self->target)) {
        if (auto* view =
                static_cast<UnkAimTargetView_l34eb70*>(fn_710035379c(HeldObject_l34eb70(self->target))))
            view->Virtual(0x168, false);
    }
    fn_710031d208(&self->target, &self->next_target);
    if (base::RefCounted* p = self->next_target.ptr) {
        if (--p->ref_count == 0)
            p->Delete();
        self->next_target.ptr = nullptr;
    }
    self->held.Clear();

    UnkTrackQuery query;
    query.cls = CCharClassOverrideAnalogAimInvalidAnglesTrack::refl_GetClass();
    query.result = nullptr;
    query.value = -1.0f;
    if (UnkAnimationComponent* animation = self->owner->animation) {
        fn_710117b08c(animation, &query);
        if (auto* track = reinterpret_cast<UnkAimAnglesTrack_l34eb70*>(query.result)) {
            f32 from = track->from;
            f32 to = track->to;
            auto* info = static_cast<UnkAimTrackInfo_l34eb70*>(
                fn_7101177d2c(self->owner->animation, 0xf4061ff25a2163d6));
            const f32 kTurn = 6.2831855f;
            f32 steps = static_cast<f32>(info->steps);
            // Each limit is taken to the track's step units and back.
            f32 step = kTurn / steps;
            from = from / kTurn * steps;
            to = to / kTurn;
            to = to * steps;
            from = from * step;
            to = to * step;
            self->field_0x2c8 = false;
            self->angle_to = to;
            self->angle_from = from;
            self->angle_range = (to - from) * kTurn / 1.5707964f;
        }
    }

    Update_l34eb70(&self->machine, dt);
    self->field_0x4d8 = false;
    fn_710034f220(reinterpret_cast<char*>(self));
    if (self->field_0x691 && !HeldObject_l34eb70(self->field_0x680))
        self->field_0x691 = false;
}
