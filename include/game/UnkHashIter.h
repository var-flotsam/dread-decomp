#pragma once

// UnkHashIter: one definition for the 2 sources that each wrote it out. Name and layout are placeholders.
#include "base/global/ChainedHashSet.h"
#include "game/UnkHashNode.h"
#include "types.h"

using UnkHashMap = base::global::ChainedHashSet<UnkHashNode>;

struct UnkHashIter {
    UnkHashNode* node;
    UnkHashNode* prev;
    UnkHashMap* map;
    s32 bucket;
    u32 stamp;
};
