#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedArray.h"
#include "types.h"

struct UnkDoorState_l8d0250 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
    u64 field_0x8;
    s32 id;
};

struct UnkDoorStateMachine_l8d0250 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(UnkDoorState_l8d0250* previous, UnkDoorState_l8d0250* next);  // after entering
    virtual void vf_0x28(UnkDoorState_l8d0250* current, UnkDoorState_l8d0250* next);   // after leaving

    u64 field_0x8;
    UnkDoorState_l8d0250* current;
    UnkDoorState_l8d0250* previous;
    base::UnkCountedArray<UnkDoorState_l8d0250*, 16> states;
    s32 pending;
    bool busy;
};
