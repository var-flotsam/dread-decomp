#pragma once

// A chained hash map (base/UnkChainedMap.h) followed by the block pool its nodes come from
// (base/UnkCloneHelpers.h), as unit 2669 (tools/tu_map.py) builds it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkChainedMap.h"
#include "base/UnkCloneHelpers.h"

struct UnkPooledChainedMap {
    UnkChainedMap map;
    base::BlockPool pool;  // 0x48
};
static_assert(__builtin_offsetof(UnkPooledChainedMap, pool) == 0x48, "UnkPooledChainedMap layout");

// Sizes the buckets and the node pool (base::refl_HashMapInit, a generated clone in src/clones/).
void fn_710109e290(UnkPooledChainedMap* self, u32 buckets, u32 nodes);
