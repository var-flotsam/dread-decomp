// Unit 1176 (near CCentralUnitComponent): handles the event named by one id: unless the state machine is in
// state 6, turns the target's part off, drops the weak handle, asks for state 5 and looks the target up.
// Returns whether the message was ignored.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/UnkCountedArray.h"
#include "base/global/CStrId.h"
#include "game/CActorComponent.h"
#include "game/UnkTU1176.h"
#include "game/UnkTU437.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

#include <atomic>

struct UnkEntity_l7733a0 {
    u8 pad_0x0[0x240];
    std::atomic<UnkStruct_710024fa0c*> part;
};

struct UnkEntity_b0165;
struct UnkCentralUnit_l4065f4;
void fn_71004065f4(UnkCentralUnit_l4065f4* self);

struct UnkMsgEvent_l7733a0 {
    u8 pad_0x0[0x38];
    base::global::CStrId name;
};

struct UnkMsgSource_l7733a0 {
    u8 pad_0x0[0x10];
    UnkMsgEvent_l7733a0* event;
};

struct UnkMsg_l7733a0 {
    s32 type;
    u8 pad_0x4[4];
    UnkMsgSource_l7733a0* source;
};

struct UnkUnitState_l7733a0 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
    u64 field_0x8;
    s32 id;
};

struct UnkUnitMachine_l7733a0 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(UnkUnitState_l7733a0* previous, UnkUnitState_l7733a0* next);
    virtual void vf_0x28(UnkUnitState_l7733a0* current, UnkUnitState_l7733a0* next);
    u64 field_0x8;
    UnkUnitState_l7733a0* current;
    UnkUnitState_l7733a0* previous;
    base::UnkCountedArray<UnkUnitState_l7733a0*, 16> states;
    s32 pending;
    bool busy;
};

struct UnkUnitTarget_l7733a0 : base::RefCounted {
    std::atomic<UnkEntity_l7733a0*> entity;
    UnkEntity_l7733a0* Get() const { return entity.load(std::memory_order_relaxed); }
};

struct UnkUnit_l7733a0 {
    u8 pad_0x0[0x30];
    UnkUnitMachine_l7733a0 machine;
    u8 pad_0xe0[0x440 - 0xe0];
    u8 field_0x440[0x28];
    u32 state;
    u8 pad_0x46c[4];
    base::CountedRef target;
    u8 pad_0x478[0x768 - 0x478];
    u8 link[0x18];
    WeakHandle* weak;
};
static_assert(__builtin_offsetof(UnkUnit_l7733a0, machine) == 0x30, "layout");
static_assert(__builtin_offsetof(UnkUnit_l7733a0, state) == 0x468, "layout");
static_assert(__builtin_offsetof(UnkUnit_l7733a0, target) == 0x470, "layout");
static_assert(__builtin_offsetof(UnkUnit_l7733a0, link) == 0x768, "layout");
static_assert(__builtin_offsetof(UnkUnit_l7733a0, weak) == 0x780, "layout");

static inline void RequestState_l7733a0(UnkUnitMachine_l7733a0* self, s32 id) {
    self->pending = id;
    if (self->busy)
        return;
    UnkUnitState_l7733a0* current = self->current;
    if (!current || current->id != id) {
        if (UnkUnitState_l7733a0* next = base::FindState(self->states, id)) {
            if (current) {
                current->vf_0x18(id);
                self->vf_0x28(self->current, next);
            }
            self->previous = self->current;
            self->current = next;
            next->vf_0x10(self->previous ? self->previous->id : 8);
            self->vf_0x20(self->previous, next);
        }
    }
    self->pending = 8;
}

static inline void TakeTarget_l7733a0(UnkUnit_l7733a0* self) {
    if (self->state == 1) {
        {
            base::UnkRefPtrMember handle = fn_7100353be8(self->field_0x440);
            fn_710031d208(&self->target, reinterpret_cast<base::CountedRef*>(&handle));
        }
        self->state = 2;
    }
}

bool fn_71007733a0(UnkUnit_l7733a0* self, UnkMsg_l7733a0* message) {
    base::global::CStrId name = message->source->event->name;
    bool ignored = true;
    if (name.data->Key() == 0x7531238cb72381d8 && (!self->machine.current || self->machine.current->id != 6) &&
        message->type == 1) {
        TakeTarget_l7733a0(self);
        auto* target = static_cast<UnkUnitTarget_l7733a0*>(self->target.ptr);
        if (target) {
            if (UnkEntity_l7733a0* entity = target->Get()) {
                if (entity->part.load(std::memory_order_relaxed))
                    fn_710024fa0c(entity->part.load(std::memory_order_relaxed), false);
            }
        }
        if (self->weak) {
            if (self->weak->target)
                fn_710117b3f0(self->weak->target, self->link);
            ResetRef(&self->weak);
        }
        RequestState_l7733a0(&self->machine, 5);
        TakeTarget_l7733a0(self);
        target = static_cast<UnkUnitTarget_l7733a0*>(self->target.ptr);
        if (void* result = fn_710077368c(reinterpret_cast<UnkEntity_b0165*>(target ? target->Get() : nullptr)))
            fn_71004065f4(static_cast<UnkCentralUnit_l4065f4*>(result));
        ignored = false;
    }
    return ignored;
}
