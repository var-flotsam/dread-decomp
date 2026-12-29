#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// The members of an actor (game/UnkActor.h) that tell whether it is active: 0x1b4 set, and either 0x1b0 clear or
// 0x1a8 non-null.
struct UnkActorActiveState {
    u8 pad_0x0[0x1a8];
    void* field_0x1a8;
    bool field_0x1b0;
    u8 pad_0x1b1[3];
    bool field_0x1b4;
};
static_assert(__builtin_offsetof(UnkActorActiveState, field_0x1b4) == 0x1b4, "UnkActorActiveState layout");
