// CAutoolGoToRepairPointAction's unit: advances the action's state machine, sending the owner's animation
// component the pending action on the way from state 1.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkUpdatedStateMachine.h"
#include "game/UnkActionSend.h"
#include "types.h"

struct UnkAutoolOwner_l3c133c {
    u8 pad_0x0[0x220];
    void* animation;
};

// States 0 to 6, none 7.
struct UnkRepairMachine_l3c133c : base::UnkUpdatedStateMachine<base::UnkUpdatedState, 6, 7> {
    // Asks for state `id`: switched to at once, unless the machine is updating.
    void Request(u32 id) {
        pending = id;
        if (busy)
            return;
        base::UnkUpdatedState* old = current;
        if (!old || old->id != id) {
            if (base::UnkUpdatedState* next = base::FindState(states, id)) {
                if (old) {
                    old->vf_0x18(id);
                    vf_0x28(current, next);
                }
                previous = current;
                current = next;
                next->vf_0x10(previous ? previous->id : 7);
                vf_0x20(previous, next);
            }
        }
        pending = 7;
    }
};

struct UnkAutoolGoToRepairPoint_l3c133c {
    u8 pad_0x0[0x18];
    UnkAutoolOwner_l3c133c* owner;
    u8 pad_0x20[0x2d0 - 0x20];
    UnkRepairMachine_l3c133c machine;  // 0x2d0
    u8 pad_0x380[0x3a0 - 0x380];
    u64 action_hash;
};
static_assert(__builtin_offsetof(UnkAutoolGoToRepairPoint_l3c133c, action_hash) == 0x3a0, "layout");

void fn_71003c133c(UnkAutoolGoToRepairPoint_l3c133c* self) {
    if (!self->machine.current)
        return;
    switch (self->machine.current->id) {
    case 1: {
        void* animation = self->owner->animation;
        const u64 action_hash = self->action_hash;
        if (action_hash != static_cast<u64>(-1))
            UnkSendAction(animation, action_hash, 0xf4061ff25a2163d6, 0,
                          base::global::timeline::AllLayers().bits);
        self->machine.Request(2);
        break;
    }
    case 4:
        self->machine.Request(5);
        break;
    }
}
