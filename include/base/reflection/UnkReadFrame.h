#pragma once

// The reflected collection being read, as each unit's own copy of the collection reader takes it
// (UnkReadCollection.h).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/reflection.h"
#include "types.h"

struct UnkReadFrame_0108f0 {
    u8 pad_0x0[0xe0];
    u32 kind;                                         // 0xe0: 2 for a map
    const base::reflection::CType* key_type;          // 0xe8
    base::reflection::ReflectedObject* element_type;  // 0xf0
};
