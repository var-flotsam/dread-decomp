#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/core/CAsset.h"
#include "types.h"

struct UnkShared54Ptr {
    base::core::CAsset* ptr;
    __attribute__((always_inline)) ~UnkShared54Ptr() {
        if (base::core::CAsset* p = ptr) {
            if (--p->ref_count == 0)
                fn_710001737c(p);
        }
    }
    UnkShared54Ptr(const UnkShared54Ptr& other) {
        ptr = nullptr;
        *this = other.ptr;
    }
    UnkShared54Ptr& operator=(base::core::CAsset* p) {
        if (p != ptr) {
            if (p)
                ++p->ref_count;
            if (base::core::CAsset* old = ptr) {
                if (--old->ref_count == 0)
                    fn_710001737c(old);
            }
            ptr = p;
        }
        return *this;
    }
};
