#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// A render object: its item for the render manager follows the vtable.
struct UnkFxRenderObject_b49a3 {
    void** vtable;
    u8 item[0x8];
};
