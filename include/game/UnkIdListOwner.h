#pragma once

// UnkIdListOwner: one definition for the 3 sources that each wrote it out.
// Inferred names, layouts and comments are unchecked unless marked.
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
