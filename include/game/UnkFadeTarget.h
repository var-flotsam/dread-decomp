#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// The object whose node at +0x18 shows the fade, and whether it is hidden for the game manager's
// object at +0x498.
struct UnkFadeTarget {
    u8 unk_0x0[0x18];
    u8 node[0x108];
    void* field_0x120;  // Handed to fn_71001c3438 when the object is created.
    u8 node_tail[0x28];
    bool hidden;  // +0x150
    u8 unk_0x151[7];
};
static_assert(sizeof(UnkFadeTarget) == 0x158, "UnkFadeTarget layout");
