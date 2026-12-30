#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "types.h"

// The flat map fn_710006d9bc removes a value from: arrays of u32 and their u32 keys, in two arrays.
// UnkArrayMap_7100daad48 (game/UnkArrayMap_7100daad48.h) has the same layout, with arrays of other elements.
struct UnkFlatMap_710006d9bc {
    base::global::CRntVector<u32>* values;
    u32* keys;  // 0x8
    u32 count;  // 0x10

    // The value stored under `key`, else the end of the values.
    base::global::CRntVector<u32>* Find(u32 key) {
        for (u64 i = 0; i < count; ++i)
            if (keys[i] == key)
                return &values[i];
        return values + count;
    }
};
