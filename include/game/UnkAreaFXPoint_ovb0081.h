#pragma once

// UnkAreaFXPoint_ovb0081: one definition for the 2 sources that each wrote it out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAreaFXComponent.h"
#include "types.h"

typedef u32 a_u32_ovb0081;

struct UnkAreaFXPoint_ovb0081 {
    f32 x, y;
    UnkAreaFXPoint_ovb0081() : x(0.0f), y(0.0f) {}
    UnkAreaFXPoint_ovb0081(const UnkAreaFXPoint_ovb0081& o) : x(o.x), y(o.y) {}
    void Set(const UnkAreaFXResult_A5_b66& r) {
        ((a_u32_ovb0081*)this)[0] = ((const a_u32_ovb0081*)&r)[0];
        ((a_u32_ovb0081*)this)[1] = ((const a_u32_ovb0081*)&r)[1];
    }
};

// The points for two targets (fn_71007fe090).
struct UnkAreaFXPointPair_ovb0081 {
    UnkAreaFXPoint_ovb0081 first;
    UnkAreaFXPoint_ovb0081 second;
};
