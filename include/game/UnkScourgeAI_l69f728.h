#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkScourgeAimDefaults_l69f728 {
    f32 angle;
    f32 distance;
};

struct UnkScourgeAI_l69f728 {
    u8 pad_0x0[0x14740];
    UnkScourgeAimDefaults_l69f728 aimDefaults;  // 0x14740
};
