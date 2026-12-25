#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/core/CAsset.h"
#include "base/global/CRntVector.h"
#include "types.h"

// A counted reference whose move constructor starts empty and takes a new reference to the other's resource.
struct UnkNavResRef_b64a2 {
    base::core::CAsset* ptr;

    UnkNavResRef_b64a2(UnkNavResRef_b64a2&& other) {
        ptr = nullptr;
        if (ptr != other.ptr) {
            base::core::CAsset* p = other.ptr;
            if (p)
                ++p->ref_count;
            base::core::CAsset* old = ptr;
            if (old && --old->ref_count == 0)
                fn_710001737c(old);
            ptr = p;
        }
    }
    ~UnkNavResRef_b64a2() {
        base::core::CAsset* p = ptr;
        if (p && --p->ref_count == 0)
            fn_710001737c(p);
    }
};

// Grows the array to `capacity` elements (src/game/navmesh/CNavMeshGenerator_ResRefReserve_A2_b64.cpp).
void fn_71002a790c(base::global::CRntVector<UnkNavResRef_b64a2>* self, u32 capacity);
