#pragma once

// UnkSmMachine_b60: one definition for the 2 sources that each wrote it out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedArray.h"
#include "game/UnkSmState_b60.h"
#include "types.h"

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
    base::UnkCountedArray<UnkSmState_b60*, 16> states;
    u32 pending;
    bool busy;
};
