#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// The payload of a sound command that sets a value on a voice: the voice's id and the value.
struct UnkSoundValuePayload {
    u32 id;
    f32 value;
};
