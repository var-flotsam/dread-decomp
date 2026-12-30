#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// Another view of UnkActor (game/UnkActor.h), with the member at +0x2b8.
struct UnkActor_7100d7cd4c {
    u8 pad_0x0[0x208];
    void* field_0x208;
    void* field_0x210;
    u8 pad_0x218[0xa0];
    void* field_0x2b8;
};
