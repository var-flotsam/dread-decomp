#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkFxPooledObject;

// A pool of effects made from one path: the objects, and a bit per object in use.
struct UnkFxObjectPool {
    u8 pad_0x0[0x10];
    base::global::CRntVector<UnkFxPooledObject*> objects;  // 0x10
    u32 used;                                              // 0x38
};
static_assert(__builtin_offsetof(UnkFxObjectPool, used) == 0x38, "UnkFxObjectPool layout");
