#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkReflCast.h"

// The entities whose component (+0x10) of class fn_7101117478 is told about each id.
struct UnkSubAreaEntity {
    u8 pad_0x0[0x10];
    base::reflection::ReflectedObject* field_0x10;
};
