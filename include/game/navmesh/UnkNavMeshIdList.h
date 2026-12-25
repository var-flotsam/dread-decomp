#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>

#include "base/math/CVector.h"
#include "types.h"

// A list of up to N cell ids. Its copy constructor copies only the used entries; destroying it
// empties it.
template <u32 N>
struct UnkNavMeshIdList {
    u32 count;
    u16 ids[N];

    UnkNavMeshIdList() : count(0) {}
    UnkNavMeshIdList(const UnkNavMeshIdList& other) {
        u32 n = other.count;
        __builtin_memcpy(ids, other.ids, (u64)n * sizeof(u16));
        count = n;
    }
    ~UnkNavMeshIdList() { count = 0; }

    u16* begin() { return ids; }
    u16* end() { return ids + count; }
    bool Contains(u16 id) { return std::find(begin(), end(), id) != end(); }
    void Push(u16 id) {
        ids[count] = id;
        count = count + 1;
    }
};

// A 2D box to look cells up in.
struct UnkNavMeshBox {
    base::math::CVector2D min;
    base::math::CVector2D max;
};
