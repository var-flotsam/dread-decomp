#pragma once

// UnkKeyedTable_b48: one definition for the 2 sources that each wrote it out. Name and layout are placeholders.
#include "base/UnkKeyedEntry.h"
#include "types.h"

struct UnkKeyedTable_b48 {
    void* vtable;
    UnkKeyedEntry* entries;  // 0x8
    void** keys;             // 0x10
    u32 count;               // 0x18
    u8 pad_0x1c[0x14];
    UnkKeyedEntry* cursor;   // 0x30
};
