#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "types.h"

// An object with a flat map from +0x18: `count` arrays of u32 and their u32 keys, in two arrays from `allocator`.
// Its vtable is g_unk_7101a1a2b0 (game/UnkTU46.h). UnkFlatMap_710006d9bc (game/UnkFlatMap_710006d9bc.h),
// UnkArrayMap_7100daad48 (game/UnkArrayMap_7100daad48.h) and base::global::CRntSmallDictionary
// (base/global/CRntSmallDictionary.h) have the map's layout.
struct UnkMap_7101a1a2b0 {
    void* vtable;
    u8 pad_0x8[0x10];
    base::global::CRntVector<u32>* values;  // 0x18
    u32* keys;                              // 0x20
    u32 count;                              // 0x28
    u8 pad_0x2c[0xc];
    base::IAllocator* allocator;  // 0x38
};
