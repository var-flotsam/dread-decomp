#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// The effect in CFXComponent's entry list, read for its kind. game/UnkFXEffect_l153c6c.h is the same object with
// a typed vtable only.
struct UnkFXKindEffect {
    void** vtable;
    u8 pad_0x8[3];
    u8 kind;  // 0xb
};
static_assert(__builtin_offsetof(UnkFXKindEffect, kind) == 0xb, "UnkFXKindEffect layout");
