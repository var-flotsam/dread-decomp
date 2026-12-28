#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkRefList.h"
#include "types.h"

template <void** Vtable, class Node, u32 Pad>
struct UnkRefListOwner {
    void** vtable;
    UnkRefList<Node, Pad> list;

    ~UnkRefListOwner() { vtable = &Vtable[2]; }
};
