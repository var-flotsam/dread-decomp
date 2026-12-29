#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkAnimationListener.h"
#include "reflected/CChozoCommanderGroundAttack.h"
#include "types.h"

struct UnkRecord_42e158 : CChozoCommanderGroundAttack {
    ~UnkRecord_42e158() override;
    UnkRecord_42e158& operator=(const UnkRecord_42e158& other) asm("_Z13fn_710042e158P16UnkRecord_42e158PKS_");
    u64 field_0x50;
    s32 field_0x58;
    f32 field_0x5c;
    u8 field_0x60[8];
    bool field_0x68;
    f32 field_0x6c;
    f32 field_0x70;
    UnkAnimationListener field_0x78;
};
