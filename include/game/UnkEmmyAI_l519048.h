#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkReflCast.h"
#include "types.h"

struct UnkEmmyAI_l519048 : base::reflection::ReflectedObject {
    u8 pad_0x8[0x29410];
    u8 timer[0xb0c];  // 0x29418
    bool busy;        // 0x29f24
    bool field_0x29f25;
    bool locked;  // 0x29f26
};
static_assert(__builtin_offsetof(UnkEmmyAI_l519048, busy) == 0x29f24, "layout");
