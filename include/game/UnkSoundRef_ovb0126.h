// Inferred names, layouts and comments are unchecked unless marked.
#pragma once

#include "game/UnkTU101.h"
#include "types.h"

// A sound handle as src/game/CEntity_2.cpp returns it: the sound's record (its own serial at +8) and the
// serial it had.
struct UnkSoundRef_ovb0126 {
    UnkInterp_7100105d34* sound;
    s64 serial;
};
