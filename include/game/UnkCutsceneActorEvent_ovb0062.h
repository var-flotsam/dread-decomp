#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU341.h"
#include "types.h"

struct UnkCutsceneActorEvent_ovb0062 {
    u8 unk_0x0[0x10];
    base::global::CStrId actor;  // 0x10
    bool flag;     // 0x18
};
