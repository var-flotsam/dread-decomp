#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// What fn_7100977c88 takes, together with the result of its slot 0x2a8. game/UnkEntryMovement.h is another view of one.
struct UnkObject_7100977c88 {
    void** vtable;
    char* vf_0x2a8() { return reinterpret_cast<char* (*)(UnkObject_7100977c88*)>(vtable[0x2a8 / 8])(this); }
};
