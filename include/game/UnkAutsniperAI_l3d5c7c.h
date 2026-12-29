#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkReflCast.h"
#include "types.h"

struct UnkAutsniperAI_l3d5c7c : base::reflection::ReflectedObject {
    u8 pad_0x8[0x1795];
    bool field_0x179d;
    u8 pad_0x179e[0x27248 - 0x179e];
    bool field_0x27248;
};
static_assert(__builtin_offsetof(UnkAutsniperAI_l3d5c7c, field_0x179d) == 0x179d, "layout");
static_assert(__builtin_offsetof(UnkAutsniperAI_l3d5c7c, field_0x27248) == 0x27248, "layout");
