#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU2702Component.h"

struct UnkTU2702ComponentVtbl {
    void* pad_0x0[0x440 / 8];
    bool (*vf_0x440)(UnkTU2702Component* self);
};
