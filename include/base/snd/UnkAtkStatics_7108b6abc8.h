#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU99.h"
#include "types.h"

struct UnkAtkStatics_7108b6abc8 {
    u8 field_0x0[0x108];
    UnkArchivePlayer field_0x108;
};
static_assert(sizeof(UnkAtkStatics_7108b6abc8) == 0xa68, "layout");

struct UnkArchiveManager_7108b6acd0 {
    u8 pad_0x0[0x40];
    u32 field_0x40;
    u8 pad_0x44[0x4];
    f32 field_0x48;
    u8 pad_0x4c[0x14];
    u8 field_0x60[0x80];
    u8 field_0xe0[0x88];
    u8 field_0x168[0x88];
    u8 field_0x1f0[0x90];
    u8 field_0x280[0x98];
    u8 field_0x318[0xa8];
    u8 field_0x3c0[0x31c];
    u8 field_0x6dc[0x14];
};
static_assert(sizeof(UnkArchiveManager_7108b6acd0) == sizeof(UnkArchivePlayer::manager), "layout");
static_assert(__builtin_offsetof(UnkArchiveManager_7108b6acd0, field_0x3c0) == 0x3c0, "layout");
