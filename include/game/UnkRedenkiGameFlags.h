#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// The game manager (g_unk_7101d47310, game/UnkGameManager.h) seen for the flags at +0xc4 and +0xc5.
// game/UnkSlomoFlags.h has the bytes from +0xc4 on their own.
struct UnkRedenkiGameFlags {
    u8 pad_0x0[0xc4];
    bool field_0xc4;
    bool field_0xc5;
};
static_assert(__builtin_offsetof(UnkRedenkiGameFlags, field_0xc5) == 0xc5, "UnkRedenkiGameFlags layout");
