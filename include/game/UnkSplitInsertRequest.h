#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/AnimTime.h"
#include "game/UnkInsertFlags.h"
#include "types.h"

// ActionInsertRequest (game/ActionInsertRequest.h) with flag words that are assigned one by one.
struct UnkSplitInsertRequest {
    s64 action;                  // 0x0
    ActionBlendTime time;        // 0x8
    AnimTimeRef start;           // 0x18
    UnkInsertFlags insertFlags;  // 0x24
    UnkInsertFlags layers;       // 0x28

    UnkSplitInsertRequest(ActionBlendTime time_, AnimTimeRef start_, u32 layers_)
        : action(-1), time(time_), start(start_), insertFlags(0), layers(layers_) {}
};
static_assert(sizeof(UnkSplitInsertRequest) == 0x30, "UnkSplitInsertRequest layout");
