#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkTunables;

struct UnkProvider {
    void** vtable;
    UnkTunables* vf_0xd8() { return reinterpret_cast<UnkTunables* (*)(UnkProvider*)>(vtable[27])(this); }
};
