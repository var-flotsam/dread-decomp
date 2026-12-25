#pragma once

// The object at +0x1b8 of an actor as CLifeComponent's unit (tools/tu_map.py unit 2715) reads it in fn_710115fe20:
// its owner at +0x30 and a weak handle at +0x48 cached from the owner's spawn id. Its callers reach it through
// views of their own (a holder with a child at +0x48 whose +0x10 is the object).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkSpawnedActor_ovb0065;

struct UnkLifeHolder {
    u8 pad_0x0[0x30];
    UnkSpawnedActor_ovb0065* owner;  // 0x30
    u8 pad_0x38[0x10];
    WeakHandle* handle;  // 0x48
};
