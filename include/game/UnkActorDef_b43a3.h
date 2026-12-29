#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CClass.h"
#include "game/UnkActorDefKey_b43a3.h"
#include "types.h"

struct UnkActorDef_b43a3 : base::reflection::ReflectedObject {
    u8 pad_0x8[0x90];
    UnkActorDefKey_b43a3* key;  // 0x98
};
