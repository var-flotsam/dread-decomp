#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkGuiDisplayObject.h"
#include "types.h"

struct UnkListButton_l200790 : UnkGuiDisplayObject {
    u8 pad_0x198[0x98];
    base::global::CStrId labels[2];  // 0x230
};
static_assert(__builtin_offsetof(UnkListButton_l200790, labels) == 0x230, "layout");
