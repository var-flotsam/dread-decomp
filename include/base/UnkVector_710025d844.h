#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "types.h"

// base::global::CRntVector's layout with allocation flags 0xf. It has no constructor of its own, so value-initialising
// one, as fn_710025d844 does, zero-fills it before the member initialisers run.
struct UnkVector_710025d844 {
    void* data = nullptr;
    u32 count = 0;
    u32 capacity = 0;
    u32 step = 10;
    bool field_0x14 = true;
    u32 flags = 0xf;
    base::IAllocator* allocator = GetDefaultAllocator();
};
static_assert(sizeof(UnkVector_710025d844) == 0x28, "UnkVector_710025d844 layout");
