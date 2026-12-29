#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkActor.h"
#include "types.h"

struct UnkDredhedDiveAttack {
    void** vtable;
    UnkActor* actor;
    u8 pad_0x10[0x3c];
    f32 field_0x4c;
};
