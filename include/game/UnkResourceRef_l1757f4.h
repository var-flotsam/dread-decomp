// Inferred names, layouts and comments are unchecked unless marked.
#pragma once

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
