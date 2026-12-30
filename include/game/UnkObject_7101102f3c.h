#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"

// What fn_7101102f3c returns.
struct UnkObject_7101102f3c {
    void** vtable;

    bool vf_0x50(const base::math::CVector2D* point) {
        return reinterpret_cast<bool (*)(UnkObject_7101102f3c*, const base::math::CVector2D*)>(vtable[0x50 / 8])(
            this, point);
    }
};

UnkObject_7101102f3c* fn_7101102f3c(void* ai);
