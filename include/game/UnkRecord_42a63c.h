#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkAnimationListener.h"
#include "reflected/CChozoCommanderAirAttack.h"
#include "types.h"

struct UnkRecord_42a63c : CChozoCommanderAirAttack {
    ~UnkRecord_42a63c() override;
    UnkRecord_42a63c& operator=(const UnkRecord_42a63c& other) asm("_Z13fn_710042a63cP16UnkRecord_42a63cPKS_");
    u64 field_0x50;
    s32 field_0x58;
    void* field_0x60;
    bool field_0x68;
    f32 field_0x6c;
    f32 field_0x70;
    f32 field_0x74;
    f32 field_0x78;
    f32 field_0x7c;
    f32 field_0x80;
    UnkAnimationListener field_0x88;
    bool field_0xa8;
    u32 field_0xac;
};
