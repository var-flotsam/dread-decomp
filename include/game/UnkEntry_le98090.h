#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU2566.h"
#include "game/UnkValue_le98090.h"
#include "types.h"

struct UnkEntry_le98090 {
    u64 field_0x0[6];
    u32 kind;                // 0x30
    UnkValue_le98090 value;  // 0x34
    u64 field_0x40[2];

    UnkEntry_le98090() : field_0x0{}, kind(0), value{}, field_0x40{} { fn_7100ea9dcc(this); }
};
static_assert(sizeof(UnkEntry_le98090) == 0x50, "UnkEntry_le98090 layout");
