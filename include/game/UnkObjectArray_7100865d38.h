#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <string.h>

#include "types.h"

struct UnkCollisionPair_l865d38;

// What fn_7100865d38 calls through vf_0x0, fn_7100866034 through vf_0x8 and fn_7100866330 through vf_0x10.
struct UnkObject_7100865d38 {
    virtual u32 vf_0x0(UnkCollisionPair_l865d38* pair);
    virtual u32 vf_0x8(UnkCollisionPair_l865d38* pair);
    virtual u32 vf_0x10(UnkCollisionPair_l865d38* pair);
};

// Up to eight pointers in place, the count first.
struct UnkObjectArray_7100865d38 {
    u32 count;
    u8 storage[8 * sizeof(UnkObject_7100865d38*)];

    UnkObject_7100865d38** begin() { return reinterpret_cast<UnkObject_7100865d38**>(storage); }
    UnkObject_7100865d38** end() { return begin() + count; }
    const UnkObject_7100865d38* const* begin() const {
        return reinterpret_cast<const UnkObject_7100865d38* const*>(storage);
    }

    UnkObjectArray_7100865d38(const UnkObjectArray_7100865d38& other) {
        memcpy(begin(), other.begin(), other.count * sizeof(UnkObject_7100865d38*));
        count = other.count;
    }
};
static_assert(sizeof(UnkObjectArray_7100865d38) == 0x44, "UnkObjectArray_7100865d38 layout");
