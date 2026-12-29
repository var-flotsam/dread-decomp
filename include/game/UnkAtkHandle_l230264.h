#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkAtkParams_l230264.h"
#include "game/UnkAtkSlotOwner_l230264.h"
#include "types.h"

struct UnkAtkHandle_l230264 {
    s32 priority;
    u32 field_0x4;
    f32 field_0x8;
    f32 field_0xc;
    UnkAtkParams_l230264 params;
    u64 field_0x70;
    u32 field_0x78;
    u16 field_0x7c;
    u8 field_0x7e;
    u8 pad_0x7f;
    u32 field_0x80;
    u32 field_0x84;
    u8 pad_0x88[0x20];
    u64 field_0xa8;
    u8 pad_0xb0[8];
    u64 field_0xb8;
    u8 pad_0xc0[0x18];
    UnkAtkSlotOwner_l230264* slot;
};
static_assert(__builtin_offsetof(UnkAtkHandle_l230264, slot) == 0xd8, "slot offset");
