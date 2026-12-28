#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkGrappleTarget.h"
#include "types.h"

struct UnkGrappleTargetHolder {
    u8 unk_0x0[0x208];
    UnkGrappleTarget* target;
};
