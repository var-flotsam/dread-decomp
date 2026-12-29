#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkActor.h"
#include "game/UnkScorpiusAIVtbl_b59a4.h"
#include "types.h"

struct UnkScorpiusAI_b59a4 {
    UnkScorpiusAIVtbl_b59a4* vtable;
    u8 pad_0x8[0x28];
    UnkActor* owner;
    u8 pad_0x38[0x14cc0 - 0x38];
    bool field_0x14cc0;
    u8 pad_0x14cc1[0x14cd4 - 0x14cc1];
    u32 field_0x14cd4;
};
