#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/core/CAsset.h"
#include "game/UnkAssetRef_117d4d0.h"

// A counted reference to an asset, made from a plain pointer to it.
struct UnkAssetRef_7101175df4 {
    UnkObj_0117d4d0* ptr;

    UnkAssetRef_7101175df4(const base::core::CAsset* const& other) {
        ptr = static_cast<UnkObj_0117d4d0*>(const_cast<base::core::CAsset*>(other));
        if (ptr)
            ++ptr->ref_count;
    }
    ~UnkAssetRef_7101175df4() {
        if (ptr && --ptr->ref_count == 0)
            fn_710001737c(ptr);
    }
};
