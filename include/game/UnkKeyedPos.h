#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/UnkScaleTolerance.h"
#include "types.h"

// An element of unit 2566's position lists: a key and a 2D position, equal when the keys are and the positions are
// within the tolerance g_unk_7101647774.
struct UnkKeyedPos {
    u64 key;
    f32 x;
    f32 y;

    bool operator==(const UnkKeyedPos& o) const {
        return key == o.key && x - g_unk_7101647774 <= o.x && g_unk_7101647774 + x >= o.x &&
               y - g_unk_7101647774 <= o.y && g_unk_7101647774 + y >= o.y;
    }
};
