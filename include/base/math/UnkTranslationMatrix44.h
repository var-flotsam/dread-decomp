#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "types.h"

// A transform that only translates.
struct UnkTranslationMatrix44 {
    f32 m[16];

    explicit UnkTranslationMatrix44(const base::math::CVector3D& t) {
        for (int i = 0; i < 16; ++i)
            m[i] = 0.0f;
        m[15] = 1.0f;
        m[10] = 1.0f;
        m[5] = 1.0f;
        m[0] = 1.0f;
        f32 x = t.x, y = t.y, z = t.z;
        m[3] = x;
        m[7] = y;
        m[11] = z;
    }
};
