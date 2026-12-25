#pragma once

// The door unit's lists (tools/tu_map.py unit 1376), g_unk_7172731438: the doors opened and the doors registered
// (fn_710082d0ac adds to either), then the listeners told of a door (fn_71008d6f48).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/DeferredSet.h"
#include "types.h"

struct UnkStruct_7172731438 {
    u8 opened[0x80];
    u8 registered[0x80];
    base::DeferredSet<base::DeferredCallback<u64>> field_0x100;
};
