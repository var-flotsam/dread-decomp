#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkNavProbePoint {
    f32 x;
    f32 y;
    UnkNavProbePoint(f32 x_, f32 y_) : x(x_), y(y_) {}
};

// fn_7100ebfa7c's result (game/UnkNavMeshManager.h): no cell (0xffff), no side (0xff), points cleared.
struct UnkNavProbeResult {
    u16 cell;
    u8 side;
    UnkNavProbePoint points[5];
    f32 distance;
    UnkNavProbeResult()
        : cell(0xffff), side(0xff),
          points{{0.0f, 0.0f}, {0.0f, 0.0f}, {0.0f, 0.0f}, {0.0f, 0.0f}, {0.0f, 0.0f}}, distance(0.0f) {}
};
static_assert(sizeof(UnkNavProbeResult) == 0x30, "UnkNavProbeResult layout");
