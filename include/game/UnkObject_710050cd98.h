#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkEmmyGrabSamusAttack.h"
#include "types.h"

// The object fn_710050cd98 and fn_7100510fd8 take: UnkGrabAttack_b58a3 of game/UnkEmmyGrabSamusAttack.h, whose
// state_machine.current is at +0x38.
struct UnkObject_710050cd98 {
    u8 pad_0x0[0x38];
    UnkGrabState_l507d24* field_0x38;
    u8 pad_0x40[0x6b4 - 0x40];
    f32 field_0x6b4;
    f32 field_0x6b8;
    f32 field_0x6bc;
    f32 field_0x6c0;
};
