#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU365.h"

// A collision query's callback object: the hit it found. UnkNearestHitQuery (game/UnkNearestHitQuery.h) adds an origin.
template <class Hit>
struct UnkHitQuery {  // vtable g_unk_7101a20ed8
    void** vtable;
    Hit hit;

    UnkHitQuery() : vtable(g_unk_7101a20ed8 + 2) {
        static_assert(sizeof(Hit) == 0x48, "UnkHitQuery layout");
    }
    ~UnkHitQuery() { vtable = g_unk_7101a20ed8 + 2; }
};
