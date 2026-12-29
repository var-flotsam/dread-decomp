#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkPooledStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

// An array of ids (CRntVector's layout) that takes the other's storage when moved and frees its own.
struct UnkMissionLogIdArray {
    base::UnkPooledStrId<g_string_pool>* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    base::IAllocator* allocator;

    UnkMissionLogIdArray(UnkMissionLogIdArray&& other)
        : data(other.data), count(other.count), capacity(other.capacity), step(other.step),
          field_0x14(other.field_0x14), flags(other.flags), allocator(other.allocator) {
        other.data = nullptr;
        other.count = 0;
        other.capacity = 0;
    }
    ~UnkMissionLogIdArray() {
        if (data) {
            for (u64 i = 0; i < count; ++i)
                data[i].~UnkPooledStrId();
            count = 0;
            allocator->Free(data);
            capacity = 0;
        }
    }
};
