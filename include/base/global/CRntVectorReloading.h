#pragma once

// base::global::CRntVector's layout (include/base/global/CRntVector.h). Some functions of the original
// reload the count: fn_710111c0fc (src/game/CSpawnGroupComponent.cpp) after each key it copies,
// fn_7100fa0b50 (src/base/reflection/reflection_ownedids_ovb0066.cpp) after each element is destroyed.
//
// A layout only: no default member initialisers (the functions that use it receive an existing
// array) and no operations. A unit whose original has an operation of its own derives from it and
// adds that operation.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/global/CRntVector.h"
#include "types.h"

namespace base::global {

template <class T>
struct CRntVectorReloading {
    using value_type = T;

    T* data;
    u32 count;
    u32 capacity;
    u32 step;  // capacity grows to the next multiple of this
    bool field_0x14;
    u32 flags;  // passed to the allocator
    IAllocator* allocator;

    T* begin() { return data; }
    T* end() { return data + count; }
};
static_assert(sizeof(CRntVectorReloading<void*>) == 0x28, "CRntVectorReloading layout");

}  // namespace base::global
