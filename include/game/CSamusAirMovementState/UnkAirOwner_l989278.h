#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CSamusAirMovementState/UnkAirGrab_l989278.h"
#include "game/UnkAnimationComponent.h"
#include "types.h"

struct UnkAirOwner_l989278 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x2a8 - 0x228];
    UnkAirGrab_l989278* grab;  // 0x2a8
};
