#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkBoneConstantModel.h"
#include "types.h"

struct UnkBoneConstantOwner {
    u8 pad_0x0[0x228];
    UnkBoneConstantModel* model;  // 0x228
};
