#pragma once

// An nn::atk object (tools/tu_map.py unit 2772) that holds six reference tables, each as an offset from
// the object's start, read by kind: kinds 1, 2, 3 at +0x4, +0xc, +0x14, kind 4 at +0x2c, kinds 5 and 6 at
// +0x1c and +0x24.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkAtkHolder {
    u32 field_0x0;
    s32 table1;  // 0x4
    u32 pad_0x8;
    s32 table2;  // 0xc
    u32 pad_0x10;
    s32 table3;  // 0x14
    u32 pad_0x18;
    s32 table5;  // 0x1c
    u32 pad_0x20;
    s32 table6;  // 0x24
    u32 pad_0x28;
    s32 table4;  // 0x2c
};
