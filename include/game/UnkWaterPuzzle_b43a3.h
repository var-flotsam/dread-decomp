#pragma once

// UnkWaterPuzzle_b43a3: one definition for the 2 sources that each wrote it out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

struct UnkWaterPuzzle_b43a3 {
    const base::global::CStrId* id;
    f32 value;          // 0x8
    f32 scale;          // 0xc
    f32 inv_scale;      // 0x10
    bool flag_0x14;
    u64 field_0x18;
    u64 field_0x20;
    u32 capacity;       // 0x28
    bool enabled;       // 0x2c
    u32 step;           // 0x30
    base::IAllocator* allocator;  // 0x38
};
