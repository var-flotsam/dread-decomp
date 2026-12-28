#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CClass.h"
#include "types.h"

struct UnkCentralUnitEntry {
    u8 pad_0x0[0x10];
    base::reflection::ReflectedObject* object;
};
