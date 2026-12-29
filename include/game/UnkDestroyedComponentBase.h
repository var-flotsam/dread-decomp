#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkComponent.h"
#include "types.h"

// A component as the base of one being destroyed: its destructor runs the component destructor fn_71010c4194
// out of line.
struct UnkDestroyedComponentBase : UnkBaseComponent {
    ~UnkDestroyedComponentBase() { fn_71010c4194(this); }
};
