#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkNavMeshCell;

// The CCharacterMovement an actor has at +0x1f8.
struct UnkCharacterMovement_7100550644 {
    void** vtable;

    UnkNavMeshCell* vf_0x2d0() {
        return reinterpret_cast<UnkNavMeshCell* (*)(UnkCharacterMovement_7100550644*)>(vtable[0x2d0 / 8])(this);
    }
};
