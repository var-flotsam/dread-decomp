#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkRefObj_011a78a8.h"

struct UnkRef_011a78a8 {
    UnkRefObj_011a78a8* ptr;
    ~UnkRef_011a78a8() {
        if (auto* held = ptr; held && --held->ref_count == 0)
            held->vf_0x10();
    }
};
