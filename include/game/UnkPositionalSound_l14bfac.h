#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/snd/SoundHandle.h"
#include "types.h"

struct UnkPositionalSound_l14bfac {
    u8 unk_0x0[0x7c];
    f32 volume;  // 0x7c
    u8 unk_0x80[8];
    base::snd::SoundHandle handles[2];  // 0x88
};
