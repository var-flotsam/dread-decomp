#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkIdTokens_b0141.h"
#include "types.h"

union UnkIdSlot_b0141 {
    base::global::CStrId id;
    UnkIdSlot_b0141() {}
    ~UnkIdSlot_b0141() {}
};
