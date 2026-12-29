#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/RefCounted.h"
#include "game/UnkAssignedSlot.h"

// A reference to a counted object (base::RefCounted), released when the count drops to zero.
struct UnkHitRefA_ovb0198u {
    base::RefCounted* ptr;

    UnkHitRefA_ovb0198u() : ptr(nullptr) {}
    UnkHitRefA_ovb0198u(const UnkHitRefA_ovb0198u& other) : ptr(nullptr) { Set(other.ptr); }
    ~UnkHitRefA_ovb0198u() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
    UnkHitRefA_ovb0198u& operator=(const UnkHitRefA_ovb0198u& other) {
        fn_71002a5d1c(reinterpret_cast<UnkAssignedSlot*>(this), reinterpret_cast<const UnkAssignedSlot*>(&other));
        return *this;
    }
    void Set(base::RefCounted* p) {
        if (ptr != p) {
            if (p)
                ++p->ref_count;
            if (base::RefCounted* old = ptr) {
                if (--old->ref_count == 0)
                    old->Delete();
            }
            ptr = p;
        }
    }
};
