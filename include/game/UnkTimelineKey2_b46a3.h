#pragma once

// Static timeline keys of CProjectileMovement's unit, 0x18 bytes each: a pointer to the key's record (its
// id at +0x30), then two words.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkTimelineKeyHead_b46a3 {
    u8 pad_0x0[0x30];
    u64 id;  // 0x30
};

struct UnkTimelineKey2_b46a3 {
    UnkTimelineKeyHead_b46a3* head;
    u8 data[0x10];
};

extern UnkTimelineKey2_b46a3 g_unk_71727556b8[2] __attribute__((visibility("hidden")));
