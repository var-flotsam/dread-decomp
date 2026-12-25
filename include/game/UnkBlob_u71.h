#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// A block that is either owned (copied on assignment) or borrowed.
struct UnkBlob_u71 {
    u32 size;
    void* data;  // 0x8
    bool owns;   // 0x10
};
