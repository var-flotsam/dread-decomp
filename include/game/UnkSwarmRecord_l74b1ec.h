#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// A 16-byte record of the swarm controller's per-group array (fn_710074b1ec grows it; fn_710074ab2c fills
// each with a group's total member weight and its weighted centre). Four words, all zero when constructed;
// copied word by word.
struct UnkSwarmRecord_l74b1ec {
    u32 words[4];

    UnkSwarmRecord_l74b1ec() : words() {}
    UnkSwarmRecord_l74b1ec(const UnkSwarmRecord_l74b1ec& o) {
        for (u32 i = 0; i < 4; ++i)
            words[i] = o.words[i];
    }
    ~UnkSwarmRecord_l74b1ec() {}
};
