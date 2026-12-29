#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkItem_7100daad48 {
    u8 pad_0x0[0x8];
    u8 vec[0x10];
};

struct UnkArray_7100daad48 {
    UnkItem_7100daad48* items;  // 0x0
    u32 count;                  // 0x8
    u8 pad_0xc[0x1c];
};

struct UnkArrayMap_7100daad48 {
    UnkArray_7100daad48* values;
    u32* keys;
    u32 count;

    UnkArray_7100daad48* End() { return &values[count]; }
    UnkArray_7100daad48* Find(u32 key) {
        for (u32 i = 0; i < count; ++i)
            if (keys[i] == key)
                return &values[i];
        return End();
    }
    bool Has(u32 key) { return Find(key) != End(); }
    UnkArray_7100daad48& At(u32 key) {
        u64 i = 0;
        while (i < count && keys[i] != key)
            ++i;
        return values[i];
    }
};
