#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkGuiDisplayObject.h"
#include "types.h"

// Calls vtable slot 0x1e8, past the slots UnkGuiDisplayObject spells out.
static inline void Call_0x1e8(UnkGuiDisplayObject* object, const char* name, bool b) {
    reinterpret_cast<void (*)(UnkGuiDisplayObject*, const char*, bool)>(
        (*reinterpret_cast<void***>(object))[0x1e8 / 8])(object, name, b);
}
