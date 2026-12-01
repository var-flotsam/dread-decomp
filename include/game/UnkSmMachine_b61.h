#pragma once

// UnkSmMachine_b61: one definition for the 3 sources that each wrote it out. Name and layout are placeholders.
#include "game/UnkSmState_b61.h"
#include "types.h"

typedef UnkSmState_b61* __attribute__((aligned(4))) UnkSmStatePtr_b61;

struct UnkSmMachine_b61 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(UnkSmState_b61* previous, UnkSmState_b61* next);
    virtual void vf_0x28(UnkSmState_b61* current, UnkSmState_b61* next);

    u64 field_0x8;
    UnkSmState_b61* current;
    UnkSmState_b61* previous;
    u32 count;
    UnkSmStatePtr_b61 states[16];
    u32 pending;
    bool busy;
};
