#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// The slot a weak entry of unit 2645's lists names: the object, and the serial the entry must still have.
struct UnkSerialSlot {
    void* object;
    s64 serial;
};
