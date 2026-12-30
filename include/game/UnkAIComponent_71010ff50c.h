#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// An actor's AI component (+0x240), as fn_71010ff50c takes it (UnkAIComponent in game/UnkAIComponent.h is another
// view).
struct UnkAIComponent_71010ff50c {
    void** vtable;

    bool vf_0x638() { return reinterpret_cast<bool (*)(UnkAIComponent_71010ff50c*)>(vtable[0x638 / 8])(this); }
};
