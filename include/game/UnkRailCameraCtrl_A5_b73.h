#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// The rail camera controller (vtable g_unk_7101a89a80).
struct UnkRailCameraCtrl_A5_b73 {
    void* vtable;
    u8 unk_0x8[0x20];
    u32 field_0x28;
    u8 unk_0x2c[0xa4 - 0x2c];
    u32 field_0xa4;
    u8 unk_0xa8[0x265 - 0xa8];
    bool field_0x265;
    u8 unk_0x266[0x2a0 - 0x266];
    u64 field_0x2a0;
    s32 field_0x2a8;
    u64 field_0x2b0;
    u32 field_0x2b8;
    u64 field_0x2c0;
    u64 field_0x2c8;
    u64 field_0x2d0;
    u64 field_0x2d8;
    u64 field_0x2e0;
    u64 field_0x2e8;
    u64 field_0x2f0;
};
static_assert(__builtin_offsetof(UnkRailCameraCtrl_A5_b73, field_0x2f0) == 0x2f0, "layout");
