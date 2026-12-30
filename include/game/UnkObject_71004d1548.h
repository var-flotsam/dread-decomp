#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// The target of the first weak handle in the array that +0x8 of fn_710110c438's result (game/UnkCoreXQuery.h) points
// to, read when the result's word at +0x10 is 1: four floats at +0x40, read after a call of its vf_0x98 when its bool
// at +0x60 is set. UnkCollider (game/UnkCollider.h) has the same offsets.
struct UnkObject_71004d1548 {
    virtual void vf_0x0();
    u8 pad_0x8[0x38];
    f32 field_0x40;
    f32 field_0x44;
    f32 field_0x48;
    f32 field_0x4c;
    u8 pad_0x50[0x10];
    bool field_0x60;
};
