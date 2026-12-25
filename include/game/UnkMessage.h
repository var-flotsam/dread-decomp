#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkPayload;

struct UnkMessage {
    u32 field_0x0;
    u8 pad_0x4[4];
    UnkPayload* field_0x8;
};
