#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "game/UnkTU253.h"

struct UnkReturnAreaKey_ovb0123 {
    u8 pad_0x0[0x30];
    u64 key;
};

struct UnkReturnAreaModel_ovb0123 {
    u8 pad_0x0[0x138];
    UnkSlots* slots;
};

struct UnkReturnAreaRender_ovb0123 {
    u8 pad_0x0[0x50];
    UnkReturnAreaModel_ovb0123* model;
};

struct UnkReturnAreaOwner_ovb0123 {
    u8 pad_0x0[0x228];
    UnkReturnAreaRender_ovb0123* render;
};
