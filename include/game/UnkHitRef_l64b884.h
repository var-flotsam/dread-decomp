#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkHitObj_l64b884.h"

struct UnkHitRef_l64b884 {
    UnkHitObj_l64b884* ptr;

    UnkHitRef_l64b884() : ptr(nullptr) {}
    ~UnkHitRef_l64b884() {
        if (UnkHitObj_l64b884* p = ptr) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }
};
