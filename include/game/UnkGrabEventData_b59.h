#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkGrabEventInfo_b59.h"

struct UnkGrabEventData_b59 {
    u8 pad_0x0[0x38];
    UnkGrabEventInfo_b59* info;
};
