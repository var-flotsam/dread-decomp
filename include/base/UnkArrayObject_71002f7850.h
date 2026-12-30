#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "types.h"

// An object that holds an array: fn_71002f7850 and the other destructors that take one store the vtable, call the
// clear function of their class on the part from +0x8, then return `data` to `allocator`.
struct UnkArrayObject_71002f7850 {
    char* vtable;
    void* data;
    u32 count;
    u32 capacity;
    u8 pad_0x18[0x10];
    base::IAllocator* allocator;
};
