#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkCamVec3_b0101.h"
#include "types.h"

// Two vectors (0x18 bytes), assigned one by one. The first two vectors of a CameraView (game/CameraView.h).
struct UnkCamVec3Pair_71010ea3e4 {
    UnkCamVec3_b0101 field_0x0;
    UnkCamVec3_b0101 field_0xc;

    UnkCamVec3Pair_71010ea3e4& operator=(const UnkCamVec3Pair_71010ea3e4& o) {
        field_0x0 = o.field_0x0;
        field_0xc = o.field_0xc;
        return *this;
    }
};
static_assert(sizeof(UnkCamVec3Pair_71010ea3e4) == 0x18, "UnkCamVec3Pair_71010ea3e4 layout");
