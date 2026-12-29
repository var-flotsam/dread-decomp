// CEmmyGrabSamusAttack's unit: the attack's message handler. On message 0xf4061ff25a2163d6 of kind 1 it
// moves the grab's state machine on from the state it is in.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/StateMachine.h"
#include "base/UnkCountedArray.h"
#include "types.h"

// The grab's state machine.
struct UnkGrabStateMachine_l50aae4 {
    static const s32 kNone = 0xe;

    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(base::State* previous, base::State* next);  // after entering
    virtual void vf_0x28(base::State* current, base::State* next);   // after leaving

    u64 field_0x8;
    base::State* current;
    base::State* previous;
    base::UnkCountedArray<base::State*, 16> states;
    s32 pending;
    bool field_0xa8;

    base::State* Find(s32 id) {
        return base::FindState(states, id);
    }

    void Request(s32 id) {
        SetPending(id);
        if (field_0xa8)
            return;
        base::State* cur = current;
        if (!cur || cur->id != id) {
            if (base::State* next = Find(id)) {
                if (cur) {
                    cur->OnLeave(id);
                    vf_0x28(current, next);
                }
                previous = current;
                current = next;
                next->OnEnter(previous ? previous->id : kNone);
                vf_0x20(previous, next);
            }
        }
        SetPending(kNone);
    }
    void SetPending(s32 id) {
        s32* slot = &pending;
        *slot = id;
    }
};
static_assert(__builtin_offsetof(UnkGrabStateMachine_l50aae4, pending) == 0xa4, "layout");

struct UnkEmmyGrabAttack_l50aae4 {
    u8 pad_0x0[0x28];
    UnkGrabStateMachine_l50aae4 state_machine;  // 0x28
};

struct UnkGrabSm_b61;
void fn_710050add4(UnkGrabSm_b61* self);

struct UnkGrabMessageType_l50aae4 {
    u8 pad_0x0[0x30];
    u64 id;
};
struct UnkGrabMessage_l50aae4 {
    u32 kind;
    u8 pad_0x4[0xc];
    UnkGrabMessageType_l50aae4* type;
};

bool fn_710050aae4(UnkEmmyGrabAttack_l50aae4* self, const UnkGrabMessage_l50aae4* message) {
    if (message->type->id != 0xf4061ff25a2163d6ull || message->kind != 1)
        return true;
    UnkGrabStateMachine_l50aae4* sm = &self->state_machine;
    if (!sm->current)
        return true;
    switch (sm->current->id) {
    case 3:
        sm->Request(9);
        break;
    case 4:
        sm->Request(5);
        break;
    case 5:
        sm->Request(9);
        break;
    case 6:
        sm->Request(10);
        break;
    case 8:
        sm->Request(10);
        break;
    case 9:
        sm->Request(10);
        break;
    case 10:
        fn_710050add4(reinterpret_cast<UnkGrabSm_b61*>(self));
        break;
    }
    return true;
}
