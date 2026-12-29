#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <nn/os.h>

#include "types.h"

struct UnkUnit2771Obj {
    void** vtable;
    u8 pad_0x8[0x298];
    u8 field_0x2a0[0x48];
    u8 field_0x2e8[0x80];
    u16 field_0x368;
    u8 pad_0x36a[0x2];
    u32 field_0x36c;
    u8 pad_0x370[0x280];
    nn::os::MutexType field_0x5f0;
};
