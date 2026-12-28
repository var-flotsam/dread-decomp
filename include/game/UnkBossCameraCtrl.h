#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "game/UnkCameraCtrl.h"

// The camera controller once it tests as a CBossCameraCtrl (fn_710074eca8): the field written here.
struct UnkBossCameraCtrl : UnkCameraCtrl {
    u8 pad_0x28[0x31c];
    f32 field_0x344;
};
