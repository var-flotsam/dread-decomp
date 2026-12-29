// CCentralUnitCannonAIComponent unit: starts the cannon: after the base's part, takes the owner's heading
// from its transform and moves the component's state machine to state 1.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include "base/StateMachine.h"
#include "base/UnkCountedArray.h"
#include "base/math/Matrix44.h"
#include "types.h"

struct UnkCannonMachine_l3fbf60 {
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
    bool busy;

    static const s32 kNoState = 0x7fffffff;

    // The state with the id, or null.
    base::State* FindState(s32 id) {
        u8* storage = states.storage;
        // Keeps the states' address from being derived from the machine's: the original adds it to the component.
        asm("" : "+r"(storage));
        base::State** slot;
        return base::FindStateSlot(storage, states.count, id, slot) ? *slot : nullptr;
    }

    void RequestState(s32 id) {
        pending = id;
        if (busy)
            return;
        base::State* cur = current;
        if (!cur || cur->id != id) {
            if (base::State* next = FindState(id)) {
                if (cur) {
                    cur->OnLeave(id);
                    vf_0x28(current, next);
                }
                previous = current;
                current = next;
                next->OnEnter(previous ? previous->id : kNoState);
                vf_0x20(previous, next);
            }
        }
        pending = kNoState;
    }
};

struct UnkCannonOwner_l3fbf60 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38
};

struct UnkCannonAim_l3fbf60 {
    f32 heading[3];
    u8 pad_0xc[0xc];
    bool field_0x18;
};

struct UnkCannonAI_l3fbf60 {
    u8 pad_0x0[0x30];
    UnkCannonOwner_l3fbf60* owner;
    u8 pad_0x38[0x14680];
    UnkCannonAim_l3fbf60 aim;  // 0x146b8
    u8 pad_0x146d4[0x2a4];
    UnkCannonMachine_l3fbf60 machine;  // 0x14978
};
static_assert(__builtin_offsetof(UnkCannonAI_l3fbf60, aim) == 0x146b8, "layout");
static_assert(__builtin_offsetof(UnkCannonAI_l3fbf60, machine) == 0x14978, "layout");

void fn_71010fa290(char* self);

// CLEANUP(steering): empty barrier: FindState's, the states' address added to the component, not the machine
void fn_71003fbf60(UnkCannonAI_l3fbf60* self) {
    fn_71010fa290(reinterpret_cast<char*>(self));
    const base::math::Matrix44& m = fn_710002614c(&self->owner->transform);
    f32 x = m.m[1];
    f32 heading = atan2f(m.m[5], x);
    self->aim.heading[0] = heading;
    self->aim.heading[1] = heading;
    self->aim.heading[2] = heading;
    self->machine.RequestState(1);
    self->aim.field_0x18 = false;
}
