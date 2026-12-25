// CHydrogigaZiplineComponent's unit (1410): records the rail part's flag and moves its state machine on: when
// set, from state 1 to 2 or from 5 to 3; when cleared, from 2 to 1, or else (not from 1) to 5.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CHydrogigaZiplineComponent.h"
#include "game/UnkStateMachineFind.h"
#include "types.h"

struct UnkZiplineState_l91c994 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
    u64 field_0x8;
    s32 id;
};

// The states are only 4-aligned after the count.
typedef UnkZiplineState_l91c994* __attribute__((aligned(4))) UnkZiplineStatePtr_l91c994;

struct UnkZiplineMachine_l91c994 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(UnkZiplineState_l91c994* previous, UnkZiplineState_l91c994* next);  // after entering
    virtual void vf_0x28(UnkZiplineState_l91c994* current, UnkZiplineState_l91c994* next);   // after leaving

    u64 field_0x8;
    UnkZiplineState_l91c994* current;
    UnkZiplineState_l91c994* previous;
    u32 count;
    UnkZiplineStatePtr_l91c994 states[16];
    s32 pending;
    bool busy;

    static const s32 kNoState = 6;

    UnkZiplineState_l91c994* FindState(s32 id) { return FindStateById(states, count, id); }

    void RequestState(s32 id) {
        pending = id;
        if (busy)
            return;
        UnkZiplineState_l91c994* cur = current;
        if (!cur || cur->id != id) {
            if (UnkZiplineState_l91c994* next = FindState(id)) {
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

struct UnkZiplineRailPart_b49 {
    u8 pad_0x0[0x48];
    bool enabled;  // 0x48
    u8 pad_0x49[0x280 - 0x49];
    UnkZiplineMachine_l91c994 machine;  // 0x280
    u8 pad_0x330[0x531 - 0x330];
    bool field_0x531;
};
static_assert(__builtin_offsetof(UnkZiplineRailPart_b49, field_0x531) == 0x531, "layout");

void fn_710091c994(UnkZiplineRailPart_b49* self, bool dead) {
    self->field_0x531 = dead;
    if (dead) {
        if (!self->enabled)
            return;
        if (UnkZiplineState_l91c994* current = self->machine.current) {
            switch (current->id) {
            case 5:
                self->machine.RequestState(3);
                break;
            case 1:
                self->machine.RequestState(2);
                break;
            }
        }
    } else {
        if (UnkZiplineState_l91c994* current = self->machine.current) {
            switch (current->id) {
            case 2:
                self->machine.RequestState(1);
                return;
            case 1:
                return;
            }
        }
        self->machine.RequestState(5);
    }
}
