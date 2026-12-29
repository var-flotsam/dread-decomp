#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/StringPool.h"
#include "types.h"

// A word and a string id.
struct UnkFXPair_7101155de0 {
    u32 field_0x0;
    base::global::StringPoolEntry* id;  // 0x8
};

struct UnkFXPairArray_7101155de0 {
    UnkFXPair_7101155de0* pairs;
    u32 count;  // 0x8
    u8 pad_0xc[0x1c];

    UnkFXPair_7101155de0* begin() { return pairs; }
    UnkFXPair_7101155de0* end() { return &pairs[count]; }
};

// The arrays of pairs at +0x78 of CFXComponent, by string id.
struct UnkFXPairArrays_7101155de0 {
    UnkFXPairArray_7101155de0* values;
    base::global::StringPoolEntry** keys;
    u32 count;

    UnkFXPairArray_7101155de0* End() { return &values[count]; }
    UnkFXPairArray_7101155de0* Find(base::global::StringPoolEntry* const& key) {
        for (u64 i = 0; i < count; ++i)
            if (keys[i] == key)
                return &values[i];
        return End();
    }
    UnkFXPairArray_7101155de0* Get(base::global::StringPoolEntry* const& key) {
        UnkFXPairArray_7101155de0* p = Find(key);
        return p == End() ? nullptr : p;
    }
};
