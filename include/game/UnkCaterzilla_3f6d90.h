#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTimelineCalls.h"
#include "types.h"

struct UnkMovement_3f6d90 {
    void** vtable;
    u8 pad_0x8[0xf1];
    u8 field_0xf9;
};

struct UnkOwner_3f6d90 {
    u8 pad_0x0[0x38];
    u8 field_0x38[0x1b8];
    UnkMovement_3f6d90* field_0x1f0;
    u8 pad_0x1f8[0x20];
    void* field_0x218;
    u8 pad_0x220[0x78];
    void* field_0x298;
    u8 pad_0x2a0[0x48];
    UnkTimelineComponent* field_0x2e8;
};

struct UnkCaterzilla_3f6d90 {
    u8 pad_0x0[0x30];
    UnkOwner_3f6d90* owner;
    u8 pad_0x38[0x146a4];
    u8 field_0x146dc;
    u8 pad_0x146dd[3];
    u8 field_0x146e0[4];
    u8 pad_0x146e4[4];
    u8 field_0x146e8;
};
