#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkMeleeOwner.h"
#include "types.h"

struct UnkMeleeComponent {
    u8 pad_0x0[0x30];
    UnkMeleeOwner* owner;
};
