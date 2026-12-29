#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// The 0x58-byte polymorphic element of the camera rail's and logic path's arrays.
struct UnkPolyRecord_0x58 {
    virtual void vf_0x0();
    virtual ~UnkPolyRecord_0x58();
    u8 unk_0x8[0x50];
};
static_assert(sizeof(UnkPolyRecord_0x58) == 0x58, "UnkPolyRecord_0x58 layout");
