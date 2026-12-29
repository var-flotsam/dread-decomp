#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU341.h"

// The first word of a list, set to the callback set base's table before the list's own.
struct UnkSetBaseVtable {  // vtable g_unk_7101a20998
    char* vtable;
    UnkSetBaseVtable() { vtable = reinterpret_cast<char*>(g_unk_7101a20998) + 0x10; }
};
