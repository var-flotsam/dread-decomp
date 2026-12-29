#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkRewardEntry_b0242.h"
#include "types.h"

// The rewards screen's mode object, which unit 2596's functions pass between them.
struct UnkRewardsMode_b0242 {
    u8 pad_0x0[0x50];
    s32 field_0x50;
    s32 field_0x54;
    s32 field_0x58;
    u32 state;  // 0x5c
    u32 field_0x60;
    u8 pad_0x64[4];
    const char* field_0x68[3];
    UnkGuiDisplayObject* field_0x80[4];
    u8 pad_0xa0[0x38];
    UnkRewardEntry_b0242 entries[120];  // 0xd8
    u32 count;                          // 0xa38
    u8 pad_0xa3c[4];
    u32 field_0xa40;
    f32 timer;
    s32 field_0xa48;
    s32 field_0xa4c;
};
static_assert(__builtin_offsetof(UnkRewardsMode_b0242, count) == 0xa38, "UnkRewardsMode_b0242 layout");
static_assert(__builtin_offsetof(UnkRewardsMode_b0242, field_0xa4c) == 0xa4c, "UnkRewardsMode_b0242 layout");
