#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkReflCast.h"
#include "types.h"

// A CKraidAIComponent (reflected/CKraidAIComponent.h) as fn_71005f2624 and fn_71005f6920 read it and give it to
// fn_71005ff8c0; they compare the addresses of its last three members with the attacks of a list. UnkKraidAI_l5f7058
// (game/UnkKraidAI_l5f7058.h) is another view.
struct UnkKraidAIComponent_71005ff8c0 : base::reflection::ReflectedObject {
    u8 pad_0x8[0x1138];
    s32 field_0x1140;
    u8 pad_0x1144[0x13994];
    u8 field_0x14ad8[0xa8];
    u8 field_0x14b80[0x40];
    u8 field_0x14bc0[0x40];
};
static_assert(__builtin_offsetof(UnkKraidAIComponent_71005ff8c0, field_0x14ad8) == 0x14ad8, "layout");
static_assert(__builtin_offsetof(UnkKraidAIComponent_71005ff8c0, field_0x14b80) == 0x14b80, "layout");
static_assert(__builtin_offsetof(UnkKraidAIComponent_71005ff8c0, field_0x14bc0) == 0x14bc0, "layout");
