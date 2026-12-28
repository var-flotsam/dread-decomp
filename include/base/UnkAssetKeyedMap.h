#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>
#include "base/UnkDestructors.h"
#include "base/UnkStrIdPathPair.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "types.h"

// Values and keys in two arrays sharing one count (the layout of fn_7100018558.cpp's UnkIdMap).
template <class V, class K>
struct UnkAssetKeyedMap {
    V* values;
    K* keys;
    u32 count;
    u32 capacity;
    u32 step;
    u32 flags;
    base::IAllocator* allocator;

    UnkAssetKeyedMap(UnkAssetKeyedMap&& other)
        : values(other.values), keys(other.keys), count(other.count), capacity(other.capacity),
          step(other.step), flags(other.flags), allocator(other.allocator) {
        other.count = 0;
        other.values = nullptr;
        other.keys = nullptr;
    }
    __attribute__((always_inline)) ~UnkAssetKeyedMap() {
        if (keys)
            for (u64 i = 0; i < count; ++i)
                keys[i].~K();
        if (values)
            for (u32 i = 0; i < count; ++i)
                values[i].~V();
        count = 0;
        if (keys)
            allocator->Free(keys);
        if (values)
            allocator->Free(values);
    }
};
