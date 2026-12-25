#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// Kind 1: the word is the object itself; otherwise it is the id the scene finds it by.
// An item of a group (src/game/UnkSceneGroupItem.cpp passes the flag on). Sorted lists of items are
// ordered by field_0x10, then field_0x8 (src/base/reflection/fn_71001f1ab4.cpp).
struct UnkSceneGroupItem {
    u64 field_0x0;
    u64 field_0x8;
    s32 field_0x10;
};

struct UnkScene;

// Passes `flag` on to what the item refers to (src/game/UnkSceneGroupItem.cpp).
void fn_71001f9e34(const UnkSceneGroupItem* self, UnkScene* scene, bool flag);
