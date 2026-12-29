#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/GUI/UnkAmiiboChild_laf0d38.h"
#include "types.h"

struct UnkAmiiboComposition_laf0d38 {
    u8 pad_0x0[0x230];
    bool field_0x230;
    u8 pad_0x231[7];
    UnkAmiiboChild_laf0d38* child;  // 0x238
};
