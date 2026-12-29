#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkActor.h"
#include "types.h"

struct UnkGrappleOwnerComponent {
    u8 unk_0x0[0x10];
    UnkActor* actor;
};
