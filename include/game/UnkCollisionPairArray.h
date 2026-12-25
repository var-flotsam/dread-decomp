#pragma once

// The items CCollisionComponent (unit 1319) keeps under each mask key, at most eight a key.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedArray.h"
#include "base/global/CRntSmallDictionary.h"
#include "types.h"

struct UnkCollisionEntry_b51 {
    base::UnkCountedArray<void*, 8> items;

    // The slot of `item`, or items.end().
    void** Find(void* item) {
        void** it = items.begin();
        void** end = items.end();
        for (; it != end; ++it) {
            if (*it == item)
                break;
        }
        return it;
    }
    bool Contains(void* item) { return Find(item) != items.end(); }
};

// count: 0x10
// capacity: 0x14
// flags: 0x1c
// allocator: 0x20
using UnkCollisionPairArray = base::global::CRntSmallDictionary<u32, UnkCollisionEntry_b51>;
void fn_7100866c74(UnkCollisionPairArray* self, u32 capacity);
