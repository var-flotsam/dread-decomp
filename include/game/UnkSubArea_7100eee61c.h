#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

// A sub-area (0x188 bytes): the elements of the manager's array at +0x860, and what its pointer at +0x858 points
// to. UnkSubArea (game/UnkSubArea.h) is the same object, without field_0x105.
struct UnkSubArea_7100eee61c {
    base::global::CStrId field_0x0;
    u8 pad_0x8[0x30];
    char field_0x38[0x18];
    base::global::CStrId field_0x50;
    u8 pad_0x58[0xad];
    bool field_0x105;
    u8 pad_0x106[0x82];
};
static_assert(sizeof(UnkSubArea_7100eee61c) == 0x188, "UnkSubArea_7100eee61c layout");
static_assert(__builtin_offsetof(UnkSubArea_7100eee61c, field_0x105) == 0x105,
              "UnkSubArea_7100eee61c layout");
