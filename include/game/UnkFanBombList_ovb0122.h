#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/reflection/CClass.h"

struct UnkFanBombEntry_ovb0122 {
    u8 pad_0x0[0x10];
    base::reflection::ReflectedObject* movement;  // 0x10
};

struct UnkFanBombList_ovb0122 {
    UnkFanBombEntry_ovb0122** data;
    u32 count;
};

// The projectile list (the callers cast it to their own view); the result as src/lifted/lifted_0ab.cpp defines it.
char* fn_7100aba0a8();
