#pragma once

#include "types.h"

struct UnkDoorState_l8d0250 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
    u64 field_0x8;
    s32 id;
};

typedef UnkDoorState_l8d0250* __attribute__((aligned(4))) UnkDoorStatePtr_l8d0250;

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
    u32 count;
    UnkDoorStatePtr_l8d0250 states[16];
    s32 pending;
    bool busy;
};
