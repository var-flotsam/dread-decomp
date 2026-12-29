#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// A fixed-capacity array of pointers (the count, then the items).
struct UnkPointerArray_7100727c94 {
    u32 count;
    u8 storage[32 * sizeof(void*)];

    void** items() { return reinterpret_cast<void**>(&storage); }

    // Grows or shrinks to `n` items, the new ones null.
    void Resize(u32 n) {
        u32 old = count;
        if (old < n) {
            u32 used = old * sizeof(void*);  // bytes
            __builtin_memset(storage + used, 0, (u64)(n - old) * sizeof(void*));
        } else if (old == n) {
            return;
        }
        count = n;
    }

    void** begin() { return items(); }
    void** end() { return items() + count; }

    void** Find(void* item) {
        void** it = begin();
        for (void** last = end(); it != last; ++it)
            if (*it == item)
                break;
        return it;
    }

    // Removes the item at `it`, moving the ones after it down.
    void Erase(void** it) {
        for (void** next = it + 1; next != end(); ++next)
            next[-1] = *next;
        Resize(count - 1);
    }

    void Remove(void* item) {
        void** it = Find(item);
        if (it != end())
            Erase(it);
    }
};
