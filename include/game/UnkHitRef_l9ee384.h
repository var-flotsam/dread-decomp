#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/RefCounted.h"
#include "game/UnkAssignedSlot.h"
#include "game/UnkHitObject_l9ee384.h"

// A reference to a counted object, released when the count drops to zero; assigned out of line.
struct UnkHitRef_l9ee384 {
    UnkHitObject_l9ee384* ptr;

    UnkHitRef_l9ee384() : ptr(nullptr) {}
    ~UnkHitRef_l9ee384() {
        if (UnkHitObject_l9ee384* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
    UnkHitRef_l9ee384& operator=(const UnkHitRef_l9ee384& other) {
        fn_71002a5d1c(reinterpret_cast<UnkAssignedSlot*>(this), reinterpret_cast<const UnkAssignedSlot*>(&other));
        return *this;
    }
};
