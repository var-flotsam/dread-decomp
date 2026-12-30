#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkNavRegion.h"
#include "types.h"

struct UnkRegionArray_l29668c : base::global::CRntVector<UnkRegion_l29668c> {
    UnkRegionArray_l29668c() : base::global::CRntVector<UnkRegion_l29668c>(0xf) {}
    ~UnkRegionArray_l29668c() {
        if (data) {
            Clear();
            allocator->Free(data);
            capacity = 0;
        }
    }
};
