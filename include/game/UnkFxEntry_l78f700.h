#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "types.h"

// An effect path and a word: an entry of the array at +0x58 of CCharClassFXComponent.
struct UnkFxEntry_l78f700 {
    base::global::CFilePathStrId path;
    u64 field_0x8;
};
