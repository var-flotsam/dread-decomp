#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU39.h"

// A counted reference to a resource.
struct UnkResourceRef_l1757f4 {
    base::core::CAsset* ptr;

    ~UnkResourceRef_l1757f4() {
        base::core::CAsset* resource = ptr;
        if (resource && --resource->ref_count == 0)
            fn_710001737c(resource);
    }
};
