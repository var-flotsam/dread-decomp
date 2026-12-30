#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/core/CAsset.h"

// A counted reference to an asset.
struct UnkCopiedAssetRef {
    base::core::CAsset* ptr;

    UnkCopiedAssetRef(const UnkCopiedAssetRef& other) : ptr(nullptr) {
        if (base::core::CAsset* asset = other.ptr) {
            ++asset->ref_count;
            if (base::core::CAsset* held = ptr; held && --held->ref_count == 0)
                fn_710001737c(held);
            ptr = asset;
        }
    }
};
