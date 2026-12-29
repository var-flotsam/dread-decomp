#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkNavMeshHit.h"

// A movement component, asked for a navigation mesh hit through slot 0x2d8.
struct UnkNavMovementView {
    void** vtable;
    UnkNavMeshHit vf_0x2d8() {
        return reinterpret_cast<UnkNavMeshHit (*)(UnkNavMovementView*)>(vtable[0x2d8 / 8])(this);
    }
};
