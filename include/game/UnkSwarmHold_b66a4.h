#pragma once

// CRedenkiSwarmControllerComponent as its hold step and target read it: a flocking swarm controller
// (game/UnkFlockingSwarmController.h) that picks its area by `mode` (vf_0x1b8 when set, else vf_0x1b0) and
// counts the time its position has spent inside that area. A placeholder layout.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkFlockingSwarmController.h"
#include "game/UnkSwarmArea_b66a4.h"

struct UnkSwarmHold_b66a4 : UnkFlockingSwarmController {
    u8 pad_0x468[0x56c - 0x468];
    f32 area_time;  // 0x56c
    UnkSwarmArea_b66a4* Area(u32 slot) {
        return reinterpret_cast<UnkSwarmArea_b66a4* (*)(UnkSwarmHold_b66a4*)>(vtable[slot / 8])(this);
    }
};
static_assert(__builtin_offsetof(UnkSwarmHold_b66a4, area_time) == 0x56c, "UnkSwarmHold_b66a4 layout");
