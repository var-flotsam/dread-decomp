// Inferred names, layouts and comments are unchecked unless marked.
#pragma once

#include "types.h"
#include "game/UnkCameraCtrl.h"

// The camera controller once it tests as a CBossCameraCtrl (fn_710074eca8): the field written here.
struct UnkBossCameraCtrl : UnkCameraCtrl {
    u8 pad_0x28[0x31c];
    f32 field_0x344;
};
