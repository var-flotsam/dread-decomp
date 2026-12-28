#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "types.h"

namespace navmesh_item_stage {

template <class T>
struct Array {
    T* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool grow_on_access;
    u32 flags;
    base::IAllocator* allocator;

    T* begin() const { return data; }
    T* end() const { return data + count; }
    T& At(u32 index) const { return data[index]; }
};

}  // namespace navmesh_item_stage
