#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// A point of the area effect, returned in memory.
struct UnkAreaFXResult_A5_b66 {
    f32 x;
    f32 y;

    UnkAreaFXResult_A5_b66(f32 x_, f32 y_) : x(x_), y(y_) {}
    UnkAreaFXResult_A5_b66(const UnkAreaFXResult_A5_b66& other) : x(other.x), y(other.y) {}
};

struct UnkAreaFXResultPair_A5_b66 {
    UnkAreaFXResult_A5_b66 first;
    UnkAreaFXResult_A5_b66 second;
};
