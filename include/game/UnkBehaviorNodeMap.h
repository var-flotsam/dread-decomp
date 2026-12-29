#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/ReflectedClass.h"
#include "types.h"

// The part of a behaviour tree (at +0x40) that finds its nodes by a 64-bit key.
struct UnkBehaviorNodeMap {
    u8 pad_0x0[0x78];
    base::reflection::ReflectedObject** values;  // 0x78
    u64* keys;                                   // 0x80
    u32 count;                                   // 0x88

    base::reflection::ReflectedObject** Find(const u64& key) {
        for (u64 i = 0; i != count; ++i) {
            if (keys[i] == key)
                return &values[i];
        }
        return values + count;
    }
};
static_assert(__builtin_offsetof(UnkBehaviorNodeMap, count) == 0x88, "UnkBehaviorNodeMap layout");
