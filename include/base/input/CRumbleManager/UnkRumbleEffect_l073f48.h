#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkRumbleFile_l073f48;

struct UnkRumbleEffect_l073f48 {
    u8 pad_0x0[0x68];
    UnkRumbleFile_l073f48* file;  // +0x68
    u8 pad_0x70[0x2c];
    bool playing;  // +0x9c
    u8 pad_0x9d[6];
    bool finished;  // +0xa3
};
