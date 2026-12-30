#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkKeyedVals.h"
#include "game/UnkTUProperty.h"
#include "types.h"

// The value stored under `property`'s name (one past the end when there is none).
template <class V>
inline V* FindByPropertyName(UnkKeyedVals<V>& vals, const UnkProperty& property) {
    u64 index = 0;
    u32 n = vals.count;
    if (n) {
        u64* k = vals.keys;
        u64 key = (u64)property.name.data;
        for (; index != n; ++index) {
            if (k[index] == key)
                break;
        }
    }
    return &vals.values[index];
}
