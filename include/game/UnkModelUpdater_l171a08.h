#pragma once

// CModelUpdaterComponent as the sources that read its model and height see it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/math/Vector3.h"
#include "game/UnkModel.h"
#include "types.h"

struct UnkModelOwner_l171a08 {
    u8 pad_0x0[0x94];
    base::math::Vector3 scale;  // 0x94
    u8 pad_0xa0[0x300];
    u32 keeps_model;  // 0x3a0
};

struct UnkModelUpdater_l171a08 {
    u8 pad_0x0[0x30];
    UnkModelOwner_l171a08* owner;  // 0x30
    u8 pad_0x38[0x8];
    s32 layer;                     // 0x40
    base::global::CFilePathStrId loaded_path;    // 0x48
    UnkModel* model;               // 0x50
    u8 pad_0x58[0x8];
    f32 height;  // 0x60
};
static_assert(__builtin_offsetof(UnkModelUpdater_l171a08, height) == 0x60, "UnkModelUpdater_l171a08 layout");
