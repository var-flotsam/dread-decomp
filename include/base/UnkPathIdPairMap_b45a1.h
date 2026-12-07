#pragma once

#include "types.h"
#include "base/global/CStrId.h"

// The copy constructor of a map of file path ids to id and path pairs (values at 0, keys at 8):
// reserved by fn_7100018244, then the values (a string id and a file path id each) and the keys
// copied, counting a use of each.
struct UnkIdPathValue_b45a1 {
    base::global::StringPoolEntry* id;
    base::global::StringPoolEntry* path;
};

struct UnkPathIdPairMap_b45a1 {
    UnkIdPathValue_b45a1* values;
    base::global::StringPoolEntry** keys;
    u32 count;
    u32 capacity;
    u32 step;
    u32 flags;
    base::IAllocator* allocator;
};
