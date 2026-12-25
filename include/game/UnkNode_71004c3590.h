#pragma once

// UnkNode_71004c3590: one definition for the 2 sources that each wrote it out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkPacked.h"
#include "types.h"

struct UnkNode_71004c3590 {
    void** vtable;
    u8 pad_0x8[0x60];
    u64 field_0x68;
    void** field_0x70;
    u64 field_0x78;
    u64 field_0x80;
    u64 field_0x88;
    u8 pad_0x90[0x10];
    u8 field_0xa0[0x120];  // a POLYCOLLECTION2D shape (fn_7100d62b04)
    u64 field_0x1c0;
    u8 pad_0x1c8[0x8];
    u64 field_0x1d0;
    u32 field_0x1d8;
    u8 pad_0x1dc[0x5a0];
    UnkPacked<u64> field_0x77c;
    u16 field_0x784;
    u8 field_0x786;
};
