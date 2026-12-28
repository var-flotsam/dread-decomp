#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/CArenaManager/UnkArenaRefPtr_ovb0108.h"
#include "types.h"

struct UnkArenaRefArray_ovb0108 {
    UnkArenaRefPtr_ovb0108* data;
    u32 count;
    u32 capacity;
    u8 unk_0x10[0x10];
    base::IAllocator* allocator;  // 0x20

    UnkArenaRefPtr_ovb0108* begin() { return data; }
    UnkArenaRefPtr_ovb0108* end() { return data + count; }

    ~UnkArenaRefArray_ovb0108() {
        if (data) {
            if (count) {
                u64 i = 0;
                do {
                    data[i].~UnkArenaRefPtr_ovb0108();
                } while (++i < count);
            }
            count = 0;
            allocator->Free(data);
            capacity = 0;
        }
    }
};
