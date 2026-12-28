#pragma once

// The resource manager of unit 426 (tools/tu_map.py; its instance is g_unk_71726ae8a8, include/game/UnkTU426.h):
// what is known of its interface.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkStrIdPathPair.h"
#include "game/UnkResourceHandle.h"
#include "types.h"

struct UnkResourceManager {
    virtual ~UnkResourceManager();  // slots 0 and 1
    // Slot 2: a handle to the resource the two ids name, of the given kind.
    virtual UnkResourceHandle Find(const UnkStrIdPathPair& ids, s32 kind, void* arg);
};
