#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "types.h"

// What +0x130 of the object given to fn_71010ed98c points to (game/CameraView.h describes the same offsets).
// UnkLookAtView (game/UnkLookAtView.h) is another view, as fn_71001b7eb4 is given it, and UnkSceneObjectSub
// (game/UnkSceneObject.h) is one, as the minimap's camera holds it.
struct UnkBlock_71010ed98c {
    u8 pad_0x0[0x74];
    f32 field_0x74;
    u8 pad_0x78[0x8];
    f32 field_0x80;
    u8 pad_0x84[0xc];
    f32 field_0x90;
    u8 pad_0x94[0x20];
    base::math::Vector3 field_0xb4;
    u8 pad_0xc0[0x5c];
    base::math::Vector3 field_0x11c;
};
static_assert(__builtin_offsetof(UnkBlock_71010ed98c, field_0x11c) == 0x11c, "layout");
