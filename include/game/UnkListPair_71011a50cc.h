#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkSList.h"
#include "types.h"

struct UnkListTag_71011a50cc {};

// The first two lists of UnkObj_71011a50cc (game/UnkObj_71011a50cc.h).
struct UnkListPair_71011a50cc {
    base::UnkSList<UnkListTag_71011a50cc> field_0x0;
    base::UnkSList<UnkListTag_71011a50cc> field_0x30;
};
static_assert(__builtin_offsetof(UnkListPair_71011a50cc, field_0x30) == 0x30, "UnkListPair_71011a50cc layout");
