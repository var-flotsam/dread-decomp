#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkResourceNode.h"

struct UnkShared54Ref {
    base::core::CAsset* ptr;

    explicit UnkShared54Ref(base::core::CAsset* p) : ptr(nullptr) {
        if (p) {
            ++p->ref_count;
            ptr = p;
        }
    }
    ~UnkShared54Ref();

    UnkShared54Ref& operator=(base::core::CAsset* p) {
        if (ptr != p) {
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
