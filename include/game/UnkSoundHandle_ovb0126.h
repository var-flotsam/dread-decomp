#pragma once

// UnkSoundHandle_ovb0126: one definition for the 2 sources that each wrote it out.
// Inferred names, layouts and comments are unchecked unless marked.
#include "game/UnkSoundRef_ovb0126.h"
#include "types.h"

struct UnkSoundHandle_ovb0126 {
    UnkSoundRef_ovb0126* ref;
    s64 serial;

    bool Playing() const { return ref && ref->serial == serial && serial != -1 && ref->sound; }
    UnkInterp_7100105d34* Get() const { return ref && ref->serial == serial && serial != -1 ? ref->sound : nullptr; }
};
