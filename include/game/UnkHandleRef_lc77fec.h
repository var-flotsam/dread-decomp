#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game_s2/WeakHandle.h"

struct UnkHandleRef_lc77fec {
    WeakHandle* handle = nullptr;

    UnkHandleRef_lc77fec() = default;
    UnkHandleRef_lc77fec(const UnkHandleRef_lc77fec& other) { *this = other; }
    ~UnkHandleRef_lc77fec() {
        Release();
    }
    UnkHandleRef_lc77fec& operator=(const UnkHandleRef_lc77fec& other) {
        if (WeakHandle* p = other.handle) {
            ++p->ref_count;
            Release();
            handle = p;
        }
        return *this;
    }
    void Release() {
        if (WeakHandle* h = handle) {
            if (--h->ref_count == 0)
                h->vf_0x10();
        }
    }
    UnkWeakTarget* Target() const { return handle ? handle->target : nullptr; }
};
