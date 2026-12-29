#pragma once

// An object with a Transform at +0x84 (src/game_s1/fn_71001bc8a4.cpp).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkXformHolder_0x84 {
    u8 pad_0x0[0x70];
    bool field_0x70;
    u8 pad_0x71[0xf];
    bool face_0x80;
    bool active_0x81;
    u8 dirty_0x82;
    u8 pad_0x83;
    Transform xform;
};
