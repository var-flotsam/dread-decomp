#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkAimMatrix {
    f32 m[16];

    UnkAimMatrix& operator=(const UnkAimMatrix& other) {
        for (s32 i = 0; i < 16; i++)
            m[i] = other.m[i];
        return *this;
    }
};
