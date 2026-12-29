#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// The payload of a sound system command (unit 99): a word and a float.
struct UnkSoundValuePayload {
    u32 id;
    f32 value;
};
