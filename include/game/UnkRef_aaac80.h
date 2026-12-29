#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkRefCounted_aaac80.h"

struct UnkRef_aaac80 {
    UnkRefCounted_aaac80* ptr = nullptr;

    ~UnkRef_aaac80() {
        if (auto* held = ptr; held && --held->ref_count == 0)
            held->Delete();
    }
};
