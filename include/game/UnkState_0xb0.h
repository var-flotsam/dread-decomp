#pragma once

// UnkState_0xb0: one definition for the 2 sources that each wrote it out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneHelpers.h"
#include "types.h"

struct UnkState_0xb0 {
    base::IAllocator* alloc_0x0;
    s32 field_0x8;
    s32 field_0xc, field_0x10, field_0x14, field_0x18, field_0x1c;
    s32 field_0x20;
    u8 field_0x24;
    u8 pad_0x25[3];
    s32 field_0x28;
    u8 pad_0x2c[4];
    base::IAllocator* alloc_0x30;
    void* field_0x38;
    void* field_0x40;
    void* vtable_0x48;
    void* field_0x50;
    BlockFreeList sub_0x58;
    s32 field_0x80;
    u8 field_0x84;
    u8 pad_0x85[3];
    void* field_0x88;
    void* field_0x90;
    s32 field_0x98;
    u8 field_0x9c;
    u8 pad_0x9d[3];
    s32 field_0xa0;
    u8 pad_0xa4[4];
    base::IAllocator* alloc_0xa8;
};
