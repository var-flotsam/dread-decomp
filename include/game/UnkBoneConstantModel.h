#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkBoneConstantModelData;

struct UnkBoneConstantModel {
    u8 pad_0x0[0x50];
    UnkBoneConstantModelData* data;  // 0x50
};
