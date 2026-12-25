#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// A channel's base (as src/game_7100ece7fc/fn_7100fd0264.cpp defines it).
struct UnkBase_0x30_7100fe1050 {
    void** vtable;
    u8 unk_0x8[0x28];
    ~UnkBase_0x30_7100fe1050() asm("fn_7100fe1050");  // fn_7100fe1050
};
