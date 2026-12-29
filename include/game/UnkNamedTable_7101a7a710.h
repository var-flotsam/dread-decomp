#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkNamedRegistry.h"
#include "types.h"

// A named table whose entries are a plain array.
struct UnkNamedTable_7101a7a710 {  // vtable g_unk_7101a7a710
    void** vtable;
    base::UnkNamedEntry name;  // 0x8
    u64 capacity;              // 0x38
    void* entries;             // 0x40
};
