// UnkTU1176 (central unit): reads the saved state id from the scenario's blackboard section and puts the
// unit's state machine in that state (2, 5, 6 or 7); state 5 also relinks the unit's target. Names and
// layouts are placeholders.
#include "base/UnkRefHandle.h"
#include "base/global/CStrId.h"
#include "game/CBlackboard.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/CScenario.h"
#include "game/UnkGameManager.h"
#include "game/UnkStateMachineFind.h"
#include "game/UnkTU1176.h"
#include "game/UnkTU437.h"
#include "game/navmesh/SNavMeshPath.h"
#include "types.h"

struct UnkCuMachine_l771358;

struct UnkCuState_l771358 {
    void** vtable;
    UnkCuMachine_l771358* machine;
    u32 id;

    void Enter(u32 previous_id) {
        reinterpret_cast<void (*)(UnkCuState_l771358*, u32)>(vtable[0x10 / 8])(this, previous_id);
    }
    void Leave(u32 next_id) {
        reinterpret_cast<void (*)(UnkCuState_l771358*, u32)>(vtable[0x18 / 8])(this, next_id);
    }
};

static const u32 kNoState_l771358 = 8;

struct UnkCuMachine_l771358 {
    void** vtable;
    void* owner;
    UnkCuState_l771358* current;
    UnkCuState_l771358* previous;
    u32 count;
    u32 states[0x20];
    UnkCuState_l771358** States() { return reinterpret_cast<UnkCuState_l771358**>(states); }
    u32 requested;
    bool locked;
    u8 pad_0xa9[0xb0 - 0xa9];

    void OnEntered(UnkCuState_l771358* from, UnkCuState_l771358* to) {
        reinterpret_cast<void (*)(UnkCuMachine_l771358*, UnkCuState_l771358*, UnkCuState_l771358*)>(
            vtable[0x20 / 8])(this, from, to);
    }
    void OnLeaving(UnkCuState_l771358* from, UnkCuState_l771358* to) {
        reinterpret_cast<void (*)(UnkCuMachine_l771358*, UnkCuState_l771358*, UnkCuState_l771358*)>(
            vtable[0x28 / 8])(this, from, to);
    }

    UnkCuState_l771358* Find(u32 id) { return FindStateById(States(), count, id); }

    void ChangeTo(u32 id) {
        if (current && current->id == id)
            return;
        UnkCuState_l771358* next = Find(id);
        if (!next)
            return;
        if (current) {
            current->Leave(id);
            OnLeaving(current, next);
        }
        previous = current;
        current = next;
        next->Enter(previous ? previous->id : kNoState_l771358);
        OnEntered(previous, next);
    }

    void Request(u32 id) {
        u32& pending = requested;
        pending = id;
        if (locked)
            return;
        ChangeTo(id);
        requested = kNoState_l771358;
    }
};
static_assert(sizeof(UnkCuMachine_l771358) == 0xb0, "layout");

struct UnkCuLinkTarget_l771358 {
    u8 pad_0x0[0x10];
    void* object;  // 0x10
};

struct UnkCuAi_l771358 {
    u8 pad_0x0[0xc48];
    u8 field_0xc48;
};

struct UnkCuValue_l771358 {
    u64 id;
    u64 field_0x8;
};

struct UnkCentralUnit_l771358 {
    u8 pad_0x0[0x30];
    UnkCuMachine_l771358 machine;  // 0x30
    u8 pad_0xe0[0x500 - 0xe0];
    u8 source[0x28];  // 0x500
    u32 link_state;   // 0x528
    u8 pad_0x52c[4];
    base::UnkRefHandle link;  // 0x530
    u8 pad_0x538[0x720 - 0x538];
    UnkLinkList* list_slot;  // 0x720
    u8 pad_0x728[0x7a0 - 0x728];
    UnkCuValue_l771358* values;  // 0x7a0
    u64* keys;                   // 0x7a8
    u32 count;                   // 0x7b0

    void RefreshLink() {
        if (link_state == 1) {
            base::UnkRefPtrMember handle = fn_7100353be8(source);
            fn_710031d208(&link, reinterpret_cast<const base::UnkRefHandle*>(&handle));
            link_state = 2;
        }
    }

    UnkCuValue_l771358* Find(const UnkProperty& property) {
        u64 index = 0;
        u32 n = count;
        if (n) {
            u64* k = keys;
            u64 key = *reinterpret_cast<const u64*>(reinterpret_cast<const u8*>(&property) + 0x10);
            for (; index != n; ++index) {
                if (k[index] == key)
                    break;
            }
        }
        return &values[index];
    }
};

void fn_7100771358(UnkCentralUnit_l771358* self) {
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
        self->machine.Request(2);
        break;
    case 5: {
        self->machine.Request(5);
        self->RefreshLink();
        UnkCuLinkTarget_l771358* target = reinterpret_cast<UnkCuLinkTarget_l771358*>(self->link.ptr);
        if (target && target->object) {
            if (UnkCuAi_l771358* ai = reinterpret_cast<UnkCuAi_l771358*>(fn_71004056fc(target->object))) {
                ai->field_0xc48 = 0;
                if (self->list_slot) {
                    fn_71002aeb9c(self->list_slot, &self->list_slot);
                    self->list_slot = nullptr;
                }
                self->list_slot = reinterpret_cast<UnkLinkList*>(reinterpret_cast<u8*>(ai) + 0x7c8);
                fn_71002af070(self->list_slot, &self->list_slot);
            }
        }
        break;
    }
    case 6:
        self->machine.Request(6);
        break;
    case 7:
        self->machine.Request(7);
        break;
    }
}
