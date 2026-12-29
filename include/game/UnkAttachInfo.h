#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/StringPool.h"
#include "types.h"

// The object at +0x8 of the objects of units 1383 and 1385 to 1387, as they read where to attach to a model.
struct UnkAttachInfo {
    u8 pad_0x0[0x4];
    s32 kind;  // 0x4
    u8 pad_0x8[0x8];
    base::global::StringPoolEntry* frame;  // 0x10: a string id
};
static_assert(sizeof(UnkAttachInfo) == 0x18, "UnkAttachInfo layout");
