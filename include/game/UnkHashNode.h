#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkHashKeyObj.h"
#include "types.h"

struct UnkHashNode {
    UnkHashKeyObj* key;
    u8 unk_0x8[0x8];
    UnkHashNode* next;
};
