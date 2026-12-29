#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkGrappleTargetHolder;

struct UnkGrappleLink {
    u8 unk_0x0[0x18];
    UnkGrappleTargetHolder* holder;
};
