#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkActionEntry_lc976e4.h"
#include "types.h"

// Another view of UnkPlaybackDef (game/UnkActionPlayback.h).
struct UnkObject_7100c976e4 {
    u8 pad_0x0[0x10];
    s32 field_0x10;
    s32 field_0x14;
    u8 pad_0x18[0xc];
    s32 field_0x24;
    f32 field_0x28;
    u8 pad_0x2c[0x16c];
    UnkActionEntry_lc976e4* entries;  // 0x198
    u32 entry_count;                  // 0x1a0
};
static_assert(__builtin_offsetof(UnkObject_7100c976e4, entries) == 0x198, "");
