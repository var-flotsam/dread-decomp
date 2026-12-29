#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkShapeContactPoint.h"
#include "types.h"

// Up to N contact points of the 2D shape tests, built in place.
template <u32 N>
struct UnkShapeContactList {
    u32 count;
    u8 storage[N * sizeof(UnkShapeContactPoint)];

    UnkShapeContactPoint* Begin() { return reinterpret_cast<UnkShapeContactPoint*>(storage); }

    // The point at `index`; the points up to it are zeroed and counted when it lies past the count.
    UnkShapeContactPoint& At(u32 index) {
        u32 size = index + 1;
        if (count < size) {
            __builtin_memset(&storage[count * sizeof(UnkShapeContactPoint)], 0,
                             (u64)(size - count) * sizeof(UnkShapeContactPoint));
            count = size;
        }
        return Begin()[index];
    }

    // Counts a first point, zeroed.
    void AddFirst() {
        UnkShapeContactPoint* first = Begin();
        first->point = {};
        first->normal_a = {};
        first->normal_b = {};
        first->param = 0.0f;
        first->flags = 0;
        count = 1;
    }
};
