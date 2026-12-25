// Unit 1176 (near CCentralUnitComponent): reads the saved state id from the scenario's blackboard section and
// puts the unit's state machine in that state (2, 5, 6 or 7); state 5 also relinks the unit's target.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/UnkCountedArray.h"
#include "base/global/CStrId.h"
#include "game/CBlackboard.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/CScenario.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU1176.h"
#include "game/UnkTU437.h"
#include "game/navmesh/SNavMeshPath.h"
#include "types.h"

#include <atomic>

struct UnkUnitState_l771358 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
    u64 field_0x8;
    s32 id;
};

struct UnkUnitMachine_l771358 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(UnkUnitState_l771358* previous, UnkUnitState_l771358* next);
    virtual void vf_0x28(UnkUnitState_l771358* current, UnkUnitState_l771358* next);
    u64 field_0x8;
    UnkUnitState_l771358* current;
    UnkUnitState_l771358* previous;
    base::UnkCountedArray<UnkUnitState_l771358*, 16> states;
    s32 pending;
    bool busy;
};

// The slot's weak handle (base::RefCounted's layout); its entity is at +0x10.
struct UnkUnitTarget_l771358 : base::RefCounted {
    std::atomic<void*> entity;
    void* Get() const { return entity.load(std::memory_order_relaxed); }
};

// What fn_71004056fc returns, as this function writes and reads it.
struct UnkUnitDoor_l771358 {
    u8 pad_0x0[0x7c8];
    u8 listeners[0x480];
    bool field_0xc48;
};

struct UnkPropertyKey_l771358 {
    u8 pad_0x0[0x10];
    u64 id;
};

struct UnkValue_l771358 {
    u64 field_0x0;
    u64 field_0x8;
};

struct UnkUnit_l771358 {
    u8 pad_0x0[0x30];
    UnkUnitMachine_l771358 machine;
    u8 pad_0xe0[0x500 - 0xe0];
    u8 field_0x500[0x28];
    u32 state;
    u8 pad_0x52c[4];
    base::CountedRef target;
    u8 pad_0x538[0x720 - 0x538];
    UnkLinkList* listening;
    u8 pad_0x728[0x7a0 - 0x728];
    UnkValue_l771358* values;
    u64* keys;
    u32 count;

    const UnkValue_l771358* Find(const UnkProperty& property) const {
        u64 index = 0;
        for (; index < count; ++index) {
            if (keys[index] == reinterpret_cast<const UnkPropertyKey_l771358&>(property).id)
                break;
        }
        return &values[index];
    }
};
static_assert(__builtin_offsetof(UnkUnit_l771358, machine) == 0x30, "layout");
static_assert(__builtin_offsetof(UnkUnit_l771358, state) == 0x528, "layout");
static_assert(__builtin_offsetof(UnkUnit_l771358, listening) == 0x720, "layout");
static_assert(__builtin_offsetof(UnkUnit_l771358, values) == 0x7a0, "layout");
static_assert(__builtin_offsetof(UnkUnitDoor_l771358, field_0xc48) == 0xc48, "layout");

static inline void RequestState_l771358(UnkUnitMachine_l771358* self, s32 id) {
    self->pending = id;
    if (self->busy)
        return;
    UnkUnitState_l771358* current = self->current;
    if (!current || current->id != id) {
        if (UnkUnitState_l771358* next = base::FindState(self->states, id)) {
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

static inline void TakeTarget_l771358(UnkUnit_l771358* self) {
    if (self->state == 1) {
        {
            base::UnkRefPtrMember handle = fn_7100353be8(self->field_0x500);
            fn_710031d208(&self->target, reinterpret_cast<base::CountedRef*>(&handle));
        }
        self->state = 2;
    }
}

void fn_7100771358(UnkUnit_l771358* self) {
    UnkGameManager* manager = g_unk_7101d47310;
    if (!manager->field_0x608)
        return;
    CBlackboard* blackboard = &manager->field_0x968;
    base::global::CStrId section_id = fn_71011a2fbc(manager->field_0x608);
    CBlackboard::CSection* section = fn_71010472e0(blackboard, section_id);
    if (!section)
        return;
    s32 state = 1;
    if (!fn_7100395a30(section, self->Find(g_unk_71727141f8), &state))
        return;
    switch (state) {
    case 2:
        RequestState_l771358(&self->machine, 2);
        break;
    case 5: {
        RequestState_l771358(&self->machine, 5);
        TakeTarget_l771358(self);
        auto* target = static_cast<UnkUnitTarget_l771358*>(self->target.ptr);
        if (target && target->Get()) {
            if (auto* door = reinterpret_cast<UnkUnitDoor_l771358*>(fn_71004056fc(target->Get()))) {
                door->field_0xc48 = false;
                if (self->listening) {
                    fn_71002aeb9c(self->listening, &self->listening);
                    self->listening = nullptr;
                }
                UnkLinkList* list = reinterpret_cast<UnkLinkList*>(door->listeners);
                self->listening = list;
                fn_71002af070(list, &self->listening);
            }
        }
        break;
    }
    case 6:
        RequestState_l771358(&self->machine, 6);
        break;
    case 7:
        RequestState_l771358(&self->machine, 7);
        break;
    }
}
