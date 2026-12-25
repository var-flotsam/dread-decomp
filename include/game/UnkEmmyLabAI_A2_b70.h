#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkActor.h"
#include "game/UnkEmmyLabMark_A2_b70.h"

struct UnkEmmyLabTarget_l4f7570;

struct UnkEmmyLabAI_A2_b70 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x27720 - 0x38];
    bool field_0x27720;
    u8 pad_0x27721[0x29ef0 - 0x27721];
    u32 field_0x29ef0;
    u8 pad_0x29ef4[0x4];
    f32 field_0x29ef8;
    u8 pad_0x29efc[0x2a6f8 - 0x29efc];
    UnkEmmyLabTarget_l4f7570* target;  // 0x2a6f8
    UnkEmmyLabMark_A2_b70 mark;        // 0x2a700
    u32 field_0x2a710;
};
static_assert(__builtin_offsetof(UnkEmmyLabAI_A2_b70, field_0x29ef0) == 0x29ef0, "layout");
static_assert(__builtin_offsetof(UnkEmmyLabAI_A2_b70, mark) == 0x2a700, "layout");
static_assert(__builtin_offsetof(UnkEmmyLabAI_A2_b70, field_0x2a710) == 0x2a710, "layout");
