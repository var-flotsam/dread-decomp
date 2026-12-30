#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/core/CAsset.h"
#include "base/global/CRntSmallDictionary.h"
#include "game/UnkElement_710071e27c.h"
#include "types.h"

// The dictionary at +0x98 of CAudioComponent, which fn_710071e27c walks, with a reserve that copies its values one
// by one.
struct UnkDictionary_710071e27c : base::global::CRntSmallDictionary<const base::core::CAsset*, UnkElement_710071e27c> {
    void Reserve(u32 new_capacity) {
        if (count >= new_capacity)
            return;
        UnkElement_710071e27c* new_values = static_cast<UnkElement_710071e27c*>(
            allocator->Allocate((u64)new_capacity * sizeof(UnkElement_710071e27c), 8, flags));
        const base::core::CAsset** new_keys = static_cast<const base::core::CAsset**>(
            allocator->Allocate((u64)new_capacity * sizeof(const base::core::CAsset*), 8, flags));
        if (UnkElement_710071e27c* src = values) {
            UnkElement_710071e27c* dst = new_values;
            for (u32 i = 0; i < count; ++i, ++src, ++dst)
                new (dst) UnkElement_710071e27c(*src);
            allocator->Free(values);
        }
        if (keys) {
            __builtin_memcpy(new_keys, keys, (u64)count * sizeof(const base::core::CAsset*));
            allocator->Free(keys);
        }
        values = new_values;
        keys = new_keys;
        capacity = new_capacity;
    }

    void Add(const base::core::CAsset* key, const UnkElement_710071e27c& value) {
        if (count == capacity)
            Reserve(count + step);
        keys[count] = key;
        values[count] = value;
        ++count;
    }
};
