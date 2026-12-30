#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// Words copied one by one.
struct UnkCopiedWords13 {
    u32 w[13];

    UnkCopiedWords13& operator=(const UnkCopiedWords13& other) {
        for (int i = 0; i < 13; i++)
            w[i] = other.w[i];
        return *this;
    }
};
