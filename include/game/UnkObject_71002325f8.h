#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkActorComponent.h"
#include "types.h"

// Another view of UnkActor (game/UnkActor.h), with the map at +0xa0: its objects and their count.
struct UnkObject_71002325f8 {
    u8 pad_0x0[0xa0];
    UnkActorComponent** field_0xa0;
    void* field_0xa8;
    u32 count;  // 0xb0
};
