#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game_s2/WeakHandle.h"

// As fn_7100b021fc with the reference at 0x238, which is only changed when there is a focused
// object.
struct UnkGuiFocusUser238 {
    u8 unk_0x0[0x238];
    WeakHandle* field_0x238;
};
