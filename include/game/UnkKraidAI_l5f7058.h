#pragma once

// The CKraidAIComponent as its flying spikes and spinning nails attacks read it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedArray.h"
#include "base/reflection/UnkReflCast.h"
#include "types.h"

struct UnkKraidAI_l5f7058 : base::reflection::ReflectedObject {
    u8 pad_0x8[0x1140 - 0x8];
    s32 phase;  // 0x1140
    u8 pad_0x1144[0x1170 - 0x1144];
    u32 field_0x1170;
    u8 pad_0x1174[0x1618 - 0x1174];
    base::UnkCountedArray<char*, 25> field_0x1618;
    u8 pad_0x16e4[0x14a30 - 0x16e4];
    base::reflection::ReflectedObject* field_0x14a30;
    u8 pad_0x14a38[0x14d30 - 0x14a38];
    f32 field_0x14d30;
};
static_assert(__builtin_offsetof(UnkKraidAI_l5f7058, field_0x14d30) == 0x14d30, "layout");
