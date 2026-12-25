#pragma once

// The Hydrogiga component as UnkTU883's functions see it: its two parts (+0x149a8), each with an object at
// +0x10 holding an id and the two values fn_71005c0f2c compares.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkHydrogigaObject_b0166 {
    u8 pad_0x0[0x18];
    u64 id;  // 0x18
    u8 pad_0x20[0x490];
    f32 field_0x4b0;
    u8 pad_0x4b4[8];
    f32 field_0x4bc;
};

struct UnkHydrogigaPart_b0166 {
    u8 pad_0x0[0x10];
    UnkHydrogigaObject_b0166* object;
};

struct UnkHydrogigaAI_b0166 {
    u8 pad_0x0[0x149a8];
    UnkHydrogigaPart_b0166* parts[2];  // 0x149a8
    u8 pad_0x149b8[1];
    bool pending;  // 0x149b9
    u8 pad_0x149ba[6];
    bool field_0x149c0;
    u8 pad_0x149c1[0x4e00 - 0x49c1];
    u8 entry[0x8];  // 0x14e00
};
static_assert(__builtin_offsetof(UnkHydrogigaAI_b0166, pending) == 0x149b9, "layout");
static_assert(__builtin_offsetof(UnkHydrogigaAI_b0166, field_0x149c0) == 0x149c0, "layout");
static_assert(__builtin_offsetof(UnkHydrogigaAI_b0166, entry) == 0x14e00, "layout");
