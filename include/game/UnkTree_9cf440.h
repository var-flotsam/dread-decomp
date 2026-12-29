#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/DeferredSet.h"
#include "game/CPickableItemComponent.h"

// An entry registered with its root (fn_71009d4418 adds it, fn_71009d3dc4 removes it).
struct UnkTree_9cf440 {
    base::DeferredSet<void>* root;
    void* field_0x8;
    void* field_0x10;

    void Clear() {
        if (root) {
            fn_71009d3dc4(root, this);
            root = nullptr;
        }
        field_0x8 = nullptr;
        field_0x10 = nullptr;
    }
};
