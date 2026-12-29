#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkAtkKind1Params {
    u32 field_0x0[4];
};

struct UnkAtkInfoRecord {
    u32 field_0x0;
    UnkAtkKind1Params field_0x4;
};

struct UnkAtkNamedRecord {
    u32 field_0x0;
    u8 field_0x4;
    UnkAtkKind1Params field_0x8;
};
static_assert(__builtin_offsetof(UnkAtkNamedRecord, field_0x8) == 0x8, "layout");

struct UnkAtkKind1Record {
    u32 field_0x0;
    u32 field_0x4;
    u8 field_0x8;
    u8 field_0x9;
    u8 pad_0xa[0xa];
    UnkAtkKind1Params field_0x14;
};
static_assert(__builtin_offsetof(UnkAtkKind1Record, field_0x14) == 0x14, "layout");
