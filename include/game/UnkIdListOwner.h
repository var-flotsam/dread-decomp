#pragma once

// UnkIdListOwner: one definition for the 3 sources that each wrote it out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkIdNodeList.h"
#include "types.h"

template <void** Vtable, class Node, u32 Pad>
struct UnkIdListOwner {
    void** vtable;
    UnkIdList<Node, Pad> list;

    ~UnkIdListOwner() { vtable = &Vtable[2]; }
};
