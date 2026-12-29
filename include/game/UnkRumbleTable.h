#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// The rumble manager's players by key, two parallel arrays. `Player` is each source's own view of a player.
template <class Player>
struct UnkRumbleTable {
    u8 pad_0x0[0x20a0];
    Player** values;  // 0x20a0
    u64* keys;        // 0x20a8
    u32 count;        // 0x20b0

    Player** End() { return &values[count]; }
    Player** Find(u64 key) {
        for (u32 i = 0; i < count; ++i)
            if (keys[i] == key)
                return &values[i];
        return End();
    }
    bool Has(u64 key) { return Find(key) != End(); }
    Player*& At(u64 key) {
        u64 i = 0;
        while (i < count && keys[i] != key)
            ++i;
        return values[i];
    }
};
static_assert(__builtin_offsetof(UnkRumbleTable<void>, count) == 0x20b0, "UnkRumbleTable layout");
