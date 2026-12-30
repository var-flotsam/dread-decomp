#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkFloatPair_7100194050.h"
#include "types.h"

struct UnkTimed_ovb0167;

// What +0x8 of UnkObject_7100194050 points to: a UnkTimed_ovb0167 and an array of pairs.
struct UnkObject_7100194050_0x8 {
    u8 pad_0x0[8];
    UnkTimed_ovb0167* field_0x8;
    u8 pad_0x10[8];
    UnkFloatPair_7100194050* field_0x18;
};

// What fn_7100194050 and fn_710019413c blend pairs from: two times and three pairs.
struct UnkObject_7100194050 {
    u8 pad_0x0[8];
    UnkObject_7100194050_0x8* field_0x8;
    f32 field_0x10;
    f32 field_0x14;
    UnkFloatPair_7100194050 field_0x18;
    UnkFloatPair_7100194050 field_0x20;
    UnkFloatPair_7100194050 field_0x28;
};
