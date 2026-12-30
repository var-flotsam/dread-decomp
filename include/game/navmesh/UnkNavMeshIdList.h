#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>

#include "base/UnkCountedArray.h"
#include "base/math/CVector.h"
#include "types.h"

// A list of up to N cell ids. Its copy constructor copies only the used entries; destroying it
// empties it.
template <u32 N>
struct UnkNavMeshIdList : base::UnkCountedArray<u16, N> {
    UnkNavMeshIdList() { this->count = 0; }
    UnkNavMeshIdList(const UnkNavMeshIdList& other) {
        // The entries follow the count.
        __builtin_memcpy(this->storage, &other.count + 1, other.count * sizeof(u16));
        this->count = other.count;
    }
    ~UnkNavMeshIdList() { this->count = 0; }

    bool Contains(u16 id) { return std::find(this->begin(), this->end(), id) != this->end(); }
    void Push(u16 id) {
        this->begin()[this->count] = id;
        this->count = this->count + 1;
    }
};

// A 2D box to look cells up in.
struct UnkNavMeshBox {
    base::math::CVector2D min;
    base::math::CVector2D max;
};
