#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkOwnedObj_b0261.h"

struct UnkOwnedSlot_b0261 {
    UnkOwnedObj_b0261* ptr;
    UnkOwnedSlot_b0261(UnkOwnedSlot_b0261&& other) {
        UnkOwnedObj_b0261* p = other.ptr;
        other.ptr = nullptr;
        ptr = p;
    }
    ~UnkOwnedSlot_b0261() {
        UnkOwnedObj_b0261* old = ptr;
        ptr = nullptr;
        if (old)
            old->vf_0x8();
    }
};
