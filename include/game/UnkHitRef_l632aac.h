#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/RefCounted.h"
#include "game/UnkAssignedSlot.h"
#include "game/UnkHitObject_l632aac.h"

// A reference to a counted object, released when the count drops to zero; assigned out of line.
struct UnkHitRef_l632aac {
    UnkHitObject_l632aac* ptr;

    UnkHitRef_l632aac() : ptr(nullptr) {}
    ~UnkHitRef_l632aac() {
        if (UnkHitObject_l632aac* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
    UnkHitRef_l632aac& operator=(const UnkHitRef_l632aac& other) {
        fn_71002a5d1c(reinterpret_cast<UnkAssignedSlot*>(this), reinterpret_cast<const UnkAssignedSlot*>(&other));
        return *this;
    }
};
