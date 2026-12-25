#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "game/UnkListEntry_b0236.h"

// The entries (0x68 bytes each) follow a 4-byte count, so they are only 4-aligned.
#pragma pack(push, 4)

struct UnkEntryList_b0236 {
    u32 count;
    UnkListEntry_b0236 entries[100];
};

struct UnkListOwner_b0236 {
    char* type;  // 0x0
    void* ptr;   // 0x8
    u32 field_0x10;
    UnkEntryList_b0236 list;  // 0x14
    s32 field_0x28b8;
    u8 field_0x28bc;
};

#pragma pack(pop)
