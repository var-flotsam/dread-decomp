#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/core/CAsset.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "game/UnkModelValue_b0119.h"
#include "types.h"

// A counted reference to the loaded resource (as UnkResRef, base/UnkResKey.h).
struct UnkRef_7100938ba0 {
    base::core::CAsset* ptr;

    UnkRef_7100938ba0() : ptr(nullptr) {}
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

// UnkModelValue_b0119 (game/UnkModelValue_b0119.h) with its members, as fn_7100938ba0 builds it and fn_7100939804
// copies it.
struct UnkModelValue_7100938ba0 {
    base::global::CStrId field_0x0;
    base::global::CFilePathStrId field_0x8;
    UnkRef_7100938ba0 field_0x10;
    u64 field_0x18;
};
static_assert(sizeof(UnkModelValue_7100938ba0) == sizeof(UnkModelValue_b0119), "model value size");
