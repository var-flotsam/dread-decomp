#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

// vtable g_unk_7101caa410
struct UnkPickable_7101caa410 {
    void** vtable;
    u8 pad_0x8[8];
    u64 field_0x10;
    u64 field_0x18;
    u8 pad_0x20[0x10];
    u32 field_0x30;
    u8 field_0x34;
    u8 pad_0x35[3];
    u64 field_0x38;
    u64 field_0x40;
    u64 field_0x48;
    u64 field_0x50;
    u64 field_0x58;
    u8 field_0x60;
    u8 pad_0x61[3];
    u8 field_0x64[18];
    u8 field_0x76;
    u8 pad_0x77;
    u64 field_0x78;
    u64 field_0x80;
    u8 field_0x88[13];
    u8 pad_0x95[3];
    u32 field_0x98;
    u8 field_0x9c;
    u8 pad_0x9d[3];
    f32 field_0xa0;
    f32 field_0xa4;
    u8 field_0xa8;
    u8 field_0xa9;
    u8 field_0xaa;
    u8 pad_0xab[5];
    u64 field_0xb0;
    base::global::CStrId field_0xb8;
    u8 field_0xc0[13];
    u8 pad_0xcd[3];
    u8 field_0xd0[13];
    u8 pad_0xdd[3];
    u64 field_0xe0;
    s64 field_0xe8;
};
