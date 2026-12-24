// Inferred names, layouts and comments are unchecked unless marked.
#pragma once

// The copies of a WeakHandleRef, which need the handle's own layout (game_s2/WeakHandle.h).
#include "game/WeakHandleRef.h"
#include "game_s2/WeakHandle.h"

inline WeakHandleRef::WeakHandleRef(const WeakHandleRef& other) {
    if (other.handle)
        *this = other;
}

// Unlike AssignRef there is no test for the same handle.
inline WeakHandleRef& WeakHandleRef::operator=(const WeakHandleRef& other) {
    WeakHandle* handle_now = other.handle;
    if (handle_now)
        ++handle_now->ref_count;
    if (WeakHandle* old = handle) {
        if (--old->ref_count == 0)
            old->vf_0x10();
    }
    handle = handle_now;
    return *this;
}
