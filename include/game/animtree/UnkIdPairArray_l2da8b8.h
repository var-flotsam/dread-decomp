#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkStrIdPair.h"
#include "game/animtree/CAnimTreeDef.h"
#include "types.h"

struct UnkIdPairArray_l2da8b8 {
    UnkStrIdPair* data;
    u32 count;
    u32 capacity;
    u32 step;

    void Reserve(u32 n) { fn_71002da674(reinterpret_cast<UnkAnimTreeIdPairs_b49a1*>(this), n); }
};
