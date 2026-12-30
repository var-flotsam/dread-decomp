#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// An element of the list that starts at +0x100 of the object fn_7100d35be4 and fn_7100d35cfc take
// (tools/tu_map.py puts both in game::logic::collision::CBroadphaseObject's unit).
struct UnkElement_7100d35be4 {
    void* field_0x0;  // the object fn_7100d35cfc calls
    u32 mask;         // 0x8: fn_7100d35cfc tests an event's +0x5c against it
    UnkElement_7100d35be4* next;  // 0x10
};
