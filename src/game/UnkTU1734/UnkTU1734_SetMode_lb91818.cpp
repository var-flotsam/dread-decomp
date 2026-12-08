// Unit 1734 (tools/tu_map.py): plays the menu's background effect, moves the menu's state machine to the state
// the mode asks for (mode 0 passes through state 2 with the flag cleared) and plays the new state's sound.
// Names and layouts are placeholders.
#include "base/math/UnkZeroVector3.h"
#include "game/GUI/CAmiiboComposition.h"
#include "game/UnkGameManager.h"
#include "game/UnkStateMachineFind.h"
#include "game/UnkTU2656.h"
#include "game/sound/SGUISoundEventsSelector.h"
#include "types.h"


struct UnkMenuState_lb91818 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
    u64 field_0x8;
    s32 id;
    u8 pad_0x14[0x30 - 0x14];
    void* sound_owner;
};
static_assert(__builtin_offsetof(UnkMenuState_lb91818, sound_owner) == 0x30, "layout");

// The states are only 4-aligned after the count.
typedef UnkMenuState_lb91818* __attribute__((aligned(4))) UnkMenuStatePtr_lb91818;

struct UnkMenuMachine_lb91818 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(UnkMenuState_lb91818* previous, UnkMenuState_lb91818* next);  // after entering
    virtual void vf_0x28(UnkMenuState_lb91818* current, UnkMenuState_lb91818* next);   // after leaving

    u64 field_0x8;
    UnkMenuState_lb91818* current;
    UnkMenuState_lb91818* previous;
    u32 count;
    UnkMenuStatePtr_lb91818 states[16];
    s32 pending;
    bool busy;

    static const s32 kNoState = 4;

    UnkMenuState_lb91818* FindState(s32 id) { return FindStateById(states, count, id); }

    void RequestState(s32 id) {
        pending = id;
        if (busy)
            return;
        UnkMenuState_lb91818* cur = current;
        if (!cur || cur->id != id) {
            if (UnkMenuState_lb91818* next = FindState(id)) {
                if (cur) {
                    cur->vf_0x18(id);
                    vf_0x28(current, next);
                }
                previous = current;
                current = next;
                next->vf_0x10(previous ? previous->id : kNoState);
                vf_0x20(previous, next);
            }
        }
        pending = kNoState;
    }
};

struct UnkMenu_lb91818 {
    u8 pad_0x0[0x50];
    UnkMenuMachine_lb91818 machine;
    u8 pad_0x100[0x551 - 0x100];
    bool highlighted;
};
static_assert(__builtin_offsetof(UnkMenu_lb91818, machine.pending) == 0xf4, "layout");
static_assert(__builtin_offsetof(UnkMenu_lb91818, highlighted) == 0x551, "layout");

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100b91818(UnkMenu_lb91818* self, u32 mode) {
    UnkGameManager* manager = g_unk_7101d47310;
    const base::math::CVector3D* origin = &g_unk_710164779c;
    fn_7101053850(manager->field_0x1040,
                  reinterpret_cast<UnkVec_710048a194*>(const_cast<base::math::CVector3D*>(origin)), 1, 0.0f,
                  1.0f);
    fn_7101053c14(manager->field_0x1040, origin, 0.1f, 0.3f, 1.0f);
    switch (mode) {
    case 0:
        self->highlighted = false;
        self->machine.RequestState(2);
        // fall through
    case 2:
        self->highlighted = true;
        self->machine.RequestState(2);
        break;
    case 1:
        self->machine.RequestState(3);
        break;
    }
    fn_7100fc9d78(g_unk_717275c380, &g_unk_71729f0178, self->machine.current->sound_owner);
}
