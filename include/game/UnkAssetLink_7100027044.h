#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkStrIdPathPair.h"

// A base::core::CAssetLink destroyed inline: fn_7100027044, then its CAsset's count, then the ids.
// UnkAssetLink_7100027118 (game/UnkAssetLink_7100027118.h), UnkAssetLink_7100027464 (game/UnkAssetLink_7100027464.h)
// and UnkBreakableTileSlot (game/UnkBreakableTile.h) are other views.
struct UnkAssetLink_7100027044 {
    base::core::CAssetLink value;

    ~UnkAssetLink_7100027044() {
        fn_7100027044(&value);
        if (base::core::CAsset* r = value.resource) {
            if (--r->ref_count == 0)
                fn_710001737c(r);
        }
    }
};
