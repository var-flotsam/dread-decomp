#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkReflValue.h"
#include "types.h"

// A blackboard section's values and their ids (UnkPropertyArrays in game/CBlackboard.h), the ids compared as
// 64-bit words.
struct UnkSectionValues {
    base::reflection::UnkReflValue* values;
    u64* ids;
    u32 count;

    base::reflection::UnkReflValue* Find(const u64& id) {
        for (u64 i = 0; i < count; ++i)
            if (ids[i] == id)
                return &values[i];
        return &values[count];
    }
};
