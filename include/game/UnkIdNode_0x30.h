#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkIdNode_0x18.h"

struct UnkIdNode_0x30 {
    u8 unk_0x0[0x18];
    UnkStrIdTwoStep id;
    u64 field_0x20;
    UnkIdNode_0x30* next;
};
