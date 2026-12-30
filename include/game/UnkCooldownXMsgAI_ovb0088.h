#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkCooldownXMsgEntry_ovb0088.h"
#include "game/UnkCooldownXMsgOwner_ovb0088.h"
#include "types.h"

struct UnkCooldownXMsgAI_ovb0088 {
    u8 pad_0x0[0x30];
    UnkCooldownXMsgOwner_ovb0088* field_0x30;
    u8 pad_0x38[0x15130 - 0x38];
    u8 field_0x15130[0x15654 - 0x15130];
    bool field_0x15654;
    UnkCooldownXMsgEntry_ovb0088* field_0x15658 __attribute__((packed, aligned(4)));
    u8 pad_0x15660[8];
    u32 count;  // 0x15668
};
static_assert(__builtin_offsetof(UnkCooldownXMsgAI_ovb0088, count) == 0x15668, "layout");
