#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// What fn_7101211fc8, fn_7101211e48 and fn_710121279c get their buffers from.
struct UnkAllocator_7101211fc8 {
    virtual void vf_0x0() = 0;
    virtual void vf_0x8() = 0;
    virtual void* Alloc(u64 size) = 0;  // 0x10
};
