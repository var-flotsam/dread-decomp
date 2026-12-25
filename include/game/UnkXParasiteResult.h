#pragma once

// The X parasite AI component's pick among its entries (fn_71006eb7cc, unit 1102 of tools/tu_map.py) and its
// result: a counted reference to the entry picked, released when the result goes out of scope. The component
// itself is in game/UnkXParasiteAI.h.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkXParasiteAI;

struct UnkXParasiteResult_b0252 {
    WeakHandle* ptr;
    ~UnkXParasiteResult_b0252() {
        if (ptr && --ptr->ref_count == 0)
            ptr->vf_0x10();
    }
};

UnkXParasiteResult_b0252 XParasiteAI_FindFarthestEntry(UnkXParasiteAI* self);
