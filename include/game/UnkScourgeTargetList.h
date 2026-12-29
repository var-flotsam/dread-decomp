#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkRefList_l59cecc.h"
#include "types.h"

struct UnkScourgeTargetList {
    void** vtable;
    u8 pad_0x8[0x250];
    f32 field_0x258;
    u8 pad_0x25c[4];
    UnkRefList_l59cecc field_0x260;
    u8 pad_0x290[0x40];
    WeakHandle* current;  // 0x2d0
    UnkRefList_l59cecc field_0x2d8;
};
static_assert(__builtin_offsetof(UnkScourgeTargetList, field_0x260) == 0x260, "layout");
static_assert(__builtin_offsetof(UnkScourgeTargetList, field_0x2d8) == 0x2d8, "layout");
