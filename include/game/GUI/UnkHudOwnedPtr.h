#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game_s2/UnkOwnedList.h"

struct UnkHudOwnedPtr {
    UnkOwned* ptr;
    UnkHudOwnedPtr(UnkHudOwnedPtr&& other) {
        UnkOwned* p = other.ptr;
        other.ptr = nullptr;
        ptr = p;
    }
    ~UnkHudOwnedPtr() {
        UnkOwned* old = ptr;
        ptr = nullptr;
        if (old)
            old->vf_0x10();
    }
};
