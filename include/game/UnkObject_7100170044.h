#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// What the pointers in the array at +0x210 of fn_7100170044's object point to: it passes each one's vtable slot 0x18
// its index array (+0x398) and that array's count (+0x390).
struct UnkObject_7100170044 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18(u32* indices, u32 count);
};
