#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/core/CAsset.h"

struct UnkSmartLinkRef_ovb0128 {
    base::core::CAsset* ptr;

    UnkSmartLinkRef_ovb0128() : ptr(nullptr) {}
    UnkSmartLinkRef_ovb0128(const UnkSmartLinkRef_ovb0128& other) : ptr(nullptr) {
        if (base::core::CAsset* p = other.ptr)
            Assign(p);
    }
    ~UnkSmartLinkRef_ovb0128() {
        if (base::core::CAsset* p = ptr) {
            if (--p->ref_count == 0)
                fn_710001737c(p);
        }
    }

    // Takes a reference to p (not null), dropping the held one.
    void Assign(base::core::CAsset* p) {
        ++p->ref_count;
        if (base::core::CAsset* old = ptr) {
            if (--old->ref_count == 0)
                fn_710001737c(old);
        }
        ptr = p;
    }
};
