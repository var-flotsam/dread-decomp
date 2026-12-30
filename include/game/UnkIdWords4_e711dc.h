#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

struct UnkIdWords4_e711dc {
    base::global::CStrId field_0x0;
    u32 field_0x8;
    u32 field_0xc;
    u32 field_0x10;
    u32 field_0x14;

    UnkIdWords4_e711dc(const UnkIdWords4_e711dc& o)
        : field_0x0(o.field_0x0), field_0x8(o.field_0x8), field_0xc(o.field_0xc), field_0x10(o.field_0x10),
          field_0x14(o.field_0x14) {}
};
