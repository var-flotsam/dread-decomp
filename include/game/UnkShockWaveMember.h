#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAutsharpAIComponent.h"

struct UnkShockWaveMember {
    u8 unk_0x0[0x210];
    ~UnkShockWaveMember() { fn_71003cc474(this); }
};
