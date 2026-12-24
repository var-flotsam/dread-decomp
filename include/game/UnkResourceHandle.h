// Inferred names, layouts and comments are unchecked unless marked.
#pragma once

#include "base/UnkPathIdsFromText.h"

// A reference-counted resource (base/core/CAsset.h), dropped when the handle dies.
struct UnkResourceHandle {
    base::core::CAsset* ptr;

    ~UnkResourceHandle() {
        if (auto* held = ptr; held && --held->ref_count == 0)
            fn_710001737c(held);
    }
};
