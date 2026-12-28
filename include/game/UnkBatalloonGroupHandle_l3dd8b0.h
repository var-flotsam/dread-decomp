#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// A spawned member (0x40 bytes).
struct UnkBatalloonMember_l3dd8b0 {
    u8 pad_0x0[0x40];
};

struct UnkBatalloonGroup_l3dd8b0 {
    u8 pad_0x0[0x68];
    UnkBatalloonMember_l3dd8b0* members;  // +0x68
    u32 memberCount;                    // +0x70
};

struct UnkBatalloonGroupSource_l3dd8b0 {
    u8 pad_0x0[0x60];
    u8 part[1];  // +0x60
};

struct UnkBatalloonGroupHandle_l3dd8b0 {
    u8 pad_0x0[0x10];
    void* target;  // +0x10
};
