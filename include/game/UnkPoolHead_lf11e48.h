#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU2594.h"
#include "types.h"

struct UnkPoolHead_lf11e48 {
    void* vtable;      // 0x0
    void* field_0x8;   // 0x8
    void* field_0x10;  // 0x10
    void* field_0x18;  // 0x18
    u32 field_0x20;    // 0x20
    u8 pad_0x24[0x80];
    u32 field_0xa4;    // 0xa4
    u16 field_0xa8;    // 0xa8
    u8 pad_0xaa[6];

    UnkPoolHead_lf11e48() {
        vtable = g_unk_7101caa698 + 0x10;
        field_0x8 = nullptr;
        field_0x10 = nullptr;
        field_0x18 = nullptr;
        field_0x20 = 0;
        field_0xa4 = 9;
        field_0xa8 = 0;
    }
};
static_assert(sizeof(UnkPoolHead_lf11e48) == 0xb0, "size");
