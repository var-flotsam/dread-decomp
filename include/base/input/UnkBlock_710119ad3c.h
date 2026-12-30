#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU2732.h"
#include "types.h"

// The 0x9a0 bytes of a base::input::InputListener (base/input/InputListener.h), destroyed by fn_710119ad3c.
struct UnkBlock_710119ad3c {
    u64 data[0x9a0 / 8];
    ~UnkBlock_710119ad3c() { fn_710119ad3c(this); }
};
