#pragma once

// Unit 268: the table of the objects that owners hold, of two kinds.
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

// An object and the owner that has it.
struct UnkSlotEntry_l1ea0ec {
    UnkBoundTarget* object;
    UnkOwner_l1ea098* owner;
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
