#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkBigFistMsgData.h"

struct UnkBigFistMsg {
    s32 kind;
    UnkBigFistMsgData* data;  // 0x8
};
