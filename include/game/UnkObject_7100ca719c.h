#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// The object behind the game manager's +0x1af8 (UnkGameManagerSub_0x1af8 in game/UnkGameManager.h is another view),
// with a map of parallel arrays at +0x90 (the member names are base/UnkParallelFind.h's), which fn_7100ca719c and
// fn_7100ca79f0 search.
struct UnkObject_7100ca719c {
    u8 pad_0x0[0x90];
    void** values;  // 0x90
    u32* keys;      // 0x98
    u32 count;      // 0xa0
};
