#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/global/CStrId.h"

// A small fixed array of string ids with its count in front (0x24 bytes, 4-byte aligned).
struct __attribute__((packed)) UnkScenarioIdList_ovb0097 {
    u32 count;
    base::global::CStrId ids[4];  // 0x4
};
