#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkQuetzoaVec_A3_b76 {
    f32 x, y, z;
    u32 unk_0xc;
    UnkQuetzoaVec_A3_b76() = default;
    UnkQuetzoaVec_A3_b76(const UnkQuetzoaVec_A3_b76& o) : x(o.x), y(o.y), z(o.z) {}
    UnkQuetzoaVec_A3_b76& operator=(const UnkQuetzoaVec_A3_b76& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};
