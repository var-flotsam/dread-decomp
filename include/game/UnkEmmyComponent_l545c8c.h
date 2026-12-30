#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkActor.h"
#include "types.h"

// The E.M.M.I.'s AI component as fn_7100545c8c and fn_7100546074 take it.
struct UnkEmmyComponent_l545c8c {
    u8 pad_0x0[0x30];
    UnkActor* field_0x30;
    u8 pad_0x38[0x2a60c - 0x38];
    bool field_0x2a60c;
    bool field_0x2a60d;
};
