// Unit 1501 (tools/tu_map.py, CSamusMovement): updates the movement's state machine at +0x2cf8 (states 0 to 14,
// none 15). Applies a pending state change, then updates the current state and applies the changes it asks for, at
// most ten times.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkUpdatedStateMachine.h"
#include "types.h"

struct UnkSamusMovement_l9e13b4;
struct UnkBody_l9e13b4;

struct UnkMoveState_l9e2778 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
    virtual void vf_0x20(UnkBody_l9e13b4* body);  // updated
    u64 field_0x8;
    u32 id;
};

typedef base::UnkUpdatedStateMachine<UnkMoveState_l9e2778, 14, 15> UnkMoveStates_l9e2778;

struct UnkSamusMovement_l9e2778 {
    u8 pad_0x0[0x2cf8];
    UnkMoveStates_l9e2778 states;  // 0x2cf8
};
static_assert(__builtin_offsetof(UnkSamusMovement_l9e2778, states) == 0x2cf8, "layout");
static_assert(__builtin_offsetof(UnkMoveStates_l9e2778, busy) == 0xa8, "layout");

void fn_71009e2778(UnkSamusMovement_l9e13b4* movement, UnkBody_l9e13b4* body) {
    UnkSamusMovement_l9e2778* self = reinterpret_cast<UnkSamusMovement_l9e2778*>(movement);
    self->states.busy = true;
    self->states.ApplyPending();
    for (u32 repeats = 0; repeats < 10 && self->states.current; ++repeats) {
        self->states.current->vf_0x20(body);
        if (self->states.pending == 15)
            break;
        self->states.ApplyPending();
    }
    self->states.busy = false;
}
