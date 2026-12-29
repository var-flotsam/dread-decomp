#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CArenaManager/UnkArenaRefObj_ovb0108.h"

struct UnkArenaRefPtr_ovb0108 {
    UnkArenaRefObj_ovb0108* ptr;

    UnkArenaRefPtr_ovb0108(const UnkArenaRefPtr_ovb0108& other) : ptr(other.ptr) {
        if (ptr)
            ++ptr->ref_count;
    }
    ~UnkArenaRefPtr_ovb0108() {
        if (UnkArenaRefObj_ovb0108* p = ptr) {
            if (--p->ref_count == 0)
                delete p;
        }
    }
};
