#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkQuetzoaAI.h"
#include "types.h"

struct UnkQuetzoaXAI_ovb0134 : UnkQuetzoaAI_l649b44 {
    u8 pad_0x14b20[8];
    u8 field_0x14b28[0x60];
    void** field_0x14b88;
    u64 field_0x14b90;
    u64 field_0x14b98;
    u32 field_0x14ba0;
    bool field_0x14ba4;
    u32 field_0x14ba8;
    base::IAllocator* field_0x14bb0;
    u32 field_0x14bb8;
    u64 field_0x14bc0;
    bool blocked;  // 0x14bc8
    f32 value;     // 0x14bcc
    u64 field_0x14bd0[6];
    u8 pad_0x14c00[8];
    void** field_0x14c08;
    u64 field_0x14c10[3];
};
static_assert(__builtin_offsetof(UnkQuetzoaXAI_ovb0134, value) == 0x14bcc, "layout");
