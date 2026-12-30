#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "types.h"

// base::global::CRntVector's layout (base/global/CRntVector.h) with its count and capacity as one u64, as
// fn_71005d69b8 sets it up.
struct UnkVector_71005d69b8 {
    void* data;
    u64 field_0x8;
    u32 field_0x10;
    bool field_0x14;
    u32 field_0x18;
    base::IAllocator* allocator;
};
static_assert(sizeof(UnkVector_71005d69b8) == 0x28, "UnkVector_71005d69b8 layout");
