#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// A request's flags (an 8-byte slot when built as a temporary).
struct alignas(8) UnkAltFlags_ovb0115 {
    u32 value;
    UnkAltFlags_ovb0115() { value = 0; }
};
