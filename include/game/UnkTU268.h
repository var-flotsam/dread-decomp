#pragma once

// Unit 268: a table of two lists of objects and, for each, the entries that pair an object with a pointer.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkOwnerInfo_l1ea0ec {
    u8 pad_0x0[0x1be];
    u8 field_0x1be;
};

struct UnkOwner_l1ea098 {
    u8 pad_0x0[0x78];
    UnkOwnerInfo_l1ea0ec* field_0x78;
};

struct UnkBoundTarget;

struct UnkSlotEntry_l1ea0ec {
    UnkBoundTarget* field_0x0;
    UnkOwner_l1ea098* field_0x8;
};

struct UnkSlotTable_l1ea098 {
    u8 pad_0x0[8];
    UnkBoundTarget* field_0x8[4];
    u32 field_0x28;  // how many of field_0x8 are taken
    u8 pad_0x2c[0xc];
    UnkBoundTarget* field_0x38[10];
    u32 field_0x88;  // how many of field_0x38 are taken
    u8 pad_0x8c[4];
    UnkSlotEntry_l1ea0ec field_0x90[4];
    u32 field_0xd0;  // how many entries field_0x90 has
    u8 pad_0xd4[4];
    UnkSlotEntry_l1ea0ec field_0xd8[10];
    u32 field_0x178;  // how many entries field_0xd8 has
    bool field_0x17c;
};
static_assert(__builtin_offsetof(UnkSlotTable_l1ea098, field_0x88) == 0x88, "layout");
static_assert(__builtin_offsetof(UnkSlotTable_l1ea098, field_0xd0) == 0xd0, "layout");
static_assert(__builtin_offsetof(UnkSlotTable_l1ea098, field_0x17c) == 0x17c, "layout");
