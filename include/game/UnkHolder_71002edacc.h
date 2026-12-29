#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game_s2/UnkOwnedList.h"
#include "types.h"

struct UnkBlock_71002edacc {
    u8 pad_0x0[0x8];
    base::global::CStrId field_0x8;
    u8 pad_0x10[0x20];
    UnkOwned* field_0x30;
};

// A holder of a string id (+0x0) and an owned block (+0x8).
struct UnkHolder_71002edacc {
    base::global::CStrId field_0x0;
    UnkBlock_71002edacc* field_0x8;
};
