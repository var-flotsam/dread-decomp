#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkKeyData {
    u8 unk_0x0[0x30];
    u32 field_0x30;
    u32 field_0x34;
};

struct UnkAmountNode {
    UnkKeyData* key;
    f32* value;
    u8 unk_0x10[0x10];
    UnkAmountNode* next;
};

struct UnkInventory_7101147868 {
    u8 unk_0x0[0x50];
    UnkAmountNode** buckets;
    u32 count;
    u32 modulus;
};
