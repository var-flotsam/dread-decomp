#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkAmiiboMessages_laf0d38;

struct UnkAmiiboGuiRef_laf0d38 {
    u8 pad_0x0[0x10];
    UnkAmiiboMessages_laf0d38* messages;  // 0x10
};
