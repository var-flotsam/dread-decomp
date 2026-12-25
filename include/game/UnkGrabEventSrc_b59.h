#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkGrabEventData_b59.h"

struct UnkGrabEventSrc_b59 {
    u8 pad_0x0[0x10];
    UnkGrabEventData_b59* data;
};
