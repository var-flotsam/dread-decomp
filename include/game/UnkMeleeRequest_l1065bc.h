#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

struct UnkMeleeRequest_l1065bc {
    u64 key;  // 0x0
    u8 pad_0x8[0x1c];
    u32 field_0x24;
    u8 pad_0x28[0x8];
    base::global::CStrId id;  // 0x30
};
