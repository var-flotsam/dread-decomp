#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntSmallDictionary.h"
#include "game/UnkCountedRef_l2a6d38.h"
#include "game/UnkTU365.h"
#include "types.h"

void fn_71002a6ab8(UnkCountedRefArrays_l2a6d38* self, const UnkCountedRefArrays_l2a6d38* other);

// A copy of a dictionary of string ids to counted references; destroying it clears it and frees its arrays.
struct UnkCountedRefArraysCopy {
    alignas(8) u8 storage[sizeof(UnkCountedRefArrays_l2a6d38)];

    UnkCountedRefArrays_l2a6d38* Get() { return reinterpret_cast<UnkCountedRefArrays_l2a6d38*>(storage); }
    explicit UnkCountedRefArraysCopy(const UnkCountedRefArrays_l2a6d38* other) { fn_71002a6ab8(Get(), other); }
    ~UnkCountedRefArraysCopy() {
        UnkCountedRefArrays_l2a6d38* dict = Get();
        dict->Clear();
        if (dict->keys)
            dict->allocator->Free(dict->keys);
        if (dict->values)
            dict->allocator->Free(dict->values);
    }
};
