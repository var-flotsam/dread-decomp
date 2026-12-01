#pragma once

// UnkSmMachine_b60: one definition for the 2 sources that each wrote it out. Name and layout are placeholders.
#include "game/UnkSmState_b60.h"
#include "types.h"

typedef UnkSmState_b60* __attribute__((aligned(4))) UnkSmStatePtr_b60;

struct UnkSmMachine_b60 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(UnkSmState_b60* previous, UnkSmState_b60* next);
    virtual void vf_0x28(UnkSmState_b60* current, UnkSmState_b60* next);

    u64 field_0x8;
    UnkSmState_b60* current;
    UnkSmState_b60* previous;
    u32 count;
    UnkSmStatePtr_b60 states[16];
    u32 pending;
    bool busy;
};
