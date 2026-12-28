#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedArray.h"
#include "game/UnkAirMoveState_B71a6.h"
#include "types.h"

struct UnkAirMove_B71a6 {
    u8 pad_0x0[0x2d18];
    base::UnkCountedArray<UnkAirMoveState_B71a6*, 1> states;
};
