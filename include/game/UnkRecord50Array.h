#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// The head of unit 2640's array of 0x50-byte records.
template <class Record>
struct UnkRecord50Array {
    Record* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool autoGrow;
};
