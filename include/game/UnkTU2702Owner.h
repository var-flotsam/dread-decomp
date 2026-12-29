#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkAIComponent.h"
#include "types.h"

struct UnkActorTarget;

struct UnkTU2702Owner {
    u8 pad_0x0[0x220];
    UnkActorTarget* animation;  // 0x220
    u8 pad_0x228[0x298 - 0x228];
    UnkNavigation* navigation;  // 0x298
};
