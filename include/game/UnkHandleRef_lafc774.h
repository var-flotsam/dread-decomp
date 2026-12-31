#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

// The weak handle of `target`, created on first use (GetWeakHandle with the count set before the
// vtable, the order this unit stores them in).
static inline WeakHandle* WeakHandleOf(UnkWeakTarget* target) {
    WeakHandle** slot = target->vf_0x28();
    if (!slot)
        return nullptr;
    WeakHandle* handle = *slot;
    if (!handle) {
        handle = static_cast<WeakHandle*>(AllocateObject(0x18, 0x3e));
        handle->ref_count = 0;
        *reinterpret_cast<void***>(handle) = &g_unk_7101a209e0[2];
        handle->target = target;
        AssignRef(slot, handle);
    }
    return handle;
}

// A counted reference to a weak handle.
struct UnkHandleRef_lafc774 {
    WeakHandle* handle = nullptr;

    explicit UnkHandleRef_lafc774(WeakHandle* h) : handle(h) {
        if (h)
            ++h->ref_count;
    }
    UnkHandleRef_lafc774(const UnkHandleRef_lafc774& other) { *this = other; }
    UnkHandleRef_lafc774& operator=(const UnkHandleRef_lafc774& other) {
        AssignRef(&handle, other.handle);
        return *this;
    }
    ~UnkHandleRef_lafc774() {
        if (WeakHandle* p = handle) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }
};
