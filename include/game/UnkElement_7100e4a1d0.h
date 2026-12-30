#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU2563.h"
#include "types.h"

// A UnkRecord60 (game/UnkRecord60.h, 0x60 bytes) as an element, destroyed by fn_7100e4a1d0.
struct UnkElement_7100e4a1d0 {
    u8 bytes[0x60];

    ~UnkElement_7100e4a1d0() { fn_7100e4a1d0(reinterpret_cast<UnkRecord60*>(this)); }
};
