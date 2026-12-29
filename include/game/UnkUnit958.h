#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkUnit958Entry;

struct UnkUnit958Array {
    UnkUnit958Entry* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    base::IAllocator* allocator;
};

struct UnkUnit958 {
    void** vtable;
    UnkUnit958Array entries;
    u8 field_0x30[0x70];
    u64 field_0xa0;
    u64 field_0xa8;
    bool field_0xb0;
};
