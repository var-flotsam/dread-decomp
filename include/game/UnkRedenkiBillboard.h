#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkRedenkiKeyHolder {
    u8 pad_0x0[0x30];
    u64 field_0x30;
};
static_assert(sizeof(UnkRedenkiKeyHolder) == 0x38, "UnkRedenkiKeyHolder layout");

// The billboard of CRedenkiSwarmControllerComponent's swarm.
struct UnkRedenkiBillboard {
    void** vtable;
    u8 pad_0x8[0xc8];
    UnkRedenkiKeyHolder* field_0xd0;
};
static_assert(sizeof(UnkRedenkiBillboard) == 0xd8, "UnkRedenkiBillboard layout");
