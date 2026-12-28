#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTgmRef_b205.h"

// The X parasites (fn_71006e9fb4's list, as src/game/UnkTU2553/UnkTU2553_Manager_ovb0205.cpp names it).
struct UnkTgmRefVector_b205 {
    UnkTgmRef_b205** data;
    u32 count;
};
