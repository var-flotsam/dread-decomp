#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// The game manager (g_unk_7101d47310) as far as its mode flags; UnkGameManager (game/UnkGameManager.h) has 0xc4 as one
// word.
struct UnkGameModeFlags {
    u8 pad_0x0[0xc4];
    bool field_0xc4;
    u8 pad_0xc5;
    bool field_0xc6;
    u8 pad_0xc7;
    s32 field_0xc8;
    u8 pad_0xcc[0x40];
    bool field_0x10c;
};
static_assert(__builtin_offsetof(UnkGameModeFlags, field_0x10c) == 0x10c, "UnkGameModeFlags layout");
