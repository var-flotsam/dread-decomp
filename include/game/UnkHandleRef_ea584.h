#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game_s2/WeakHandle.h"

struct UnkHandleRef_ea584 {
    WeakHandle* handle;

    explicit UnkHandleRef_ea584(WeakHandle* p) : handle(p) {
        if (handle)
            ++handle->ref_count;
    }
    ~UnkHandleRef_ea584() {
        if (handle && --handle->ref_count == 0)
            handle->vf_0x10();
    }
};
