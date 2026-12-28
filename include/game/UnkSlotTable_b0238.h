#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkSlot_b0238 {
    u32 words[23];       // 0x0
    u8 unk_0x5c[0x20];
    u32 link;            // 0x7c: index in the active list, -1 when inactive
    u8 active;           // 0x80
    u8 field_0x81;
    u8 field_0x82;
    u8 pad_0x83;
};

struct UnkSlotTable_b0238 {
    u8 unk_0x0[0x120];
    UnkSlot_b0238* slots;    // 0x120
    UnkSlot_b0238** active;  // 0x128
    u32 active_count;        // 0x130
    u8 unk_0x134;
    u8 dirty_a;              // 0x135
    u8 unk_0x136;
    u8 dirty_b;              // 0x137
};
