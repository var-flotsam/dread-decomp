#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkBigFistMsgInfo.h"

struct UnkBigFistMsgData {
    u8 pad_0x0[0x10];
    UnkBigFistMsgInfo* field_0x10;
};
