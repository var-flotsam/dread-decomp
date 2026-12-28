#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// An entry of 0x14 bytes whose last word (a float) starts at -1 whenever it is made or copied.
struct UnkHyperBeamEntry_ovb0127 {
    u32 values[4];
    f32 field_0x10;
    UnkHyperBeamEntry_ovb0127() : values{0, 0, 0, 0}, field_0x10(-1.0f) {}
    UnkHyperBeamEntry_ovb0127(const UnkHyperBeamEntry_ovb0127& o) {
        for (int i = 0; i < 4; ++i)
            values[i] = o.values[i];
        field_0x10 = -1.0f;
    }
};
