#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game_s2/UnkRefObject.h"

// A counted reference released on destruction.
struct UnkQueryRef_l696088 {
    UnkRefObject* p;
    ~UnkQueryRef_l696088() {
        if (p) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }
};
