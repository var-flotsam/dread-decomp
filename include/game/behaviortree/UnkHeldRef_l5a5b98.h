#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game_s2/WeakHandle.h"

// Keeps a counted reference for as long as it lives.
struct UnkHeldRef_l5a5b98 {
    WeakHandle* handle;

    explicit UnkHeldRef_l5a5b98(WeakHandle* h) : handle(h) {
        if (handle)
            ++handle->ref_count;
    }
    ~UnkHeldRef_l5a5b98() { ResetRef(&handle); }

    UnkWeakTarget* Target() const { return handle ? handle->target : nullptr; }
};
