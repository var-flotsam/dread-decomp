#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkMatrix44_197 {
    f32 m[16];

    UnkMatrix44_197& operator=(const UnkMatrix44_197& other) {
        for (u32 i = 0; i < 16; ++i)
            m[i] = other.m[i];
        return *this;
    }
};
