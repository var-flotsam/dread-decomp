#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/core/CAsset.h"

// A counted resource reference (base/core/CAsset.h), as src/game/UnkEnvironmentFade.cpp's.
struct UnkLightResRef {
    base::core::CAsset* ptr;

    void Set(base::core::CAsset* p) {
        if (ptr != p) {
            if (p)
                ++p->ref_count;
            base::core::CAsset* old = ptr;
            if (old && --old->ref_count == 0)
                fn_710001737c(old);
            ptr = p;
        }
    }
};
