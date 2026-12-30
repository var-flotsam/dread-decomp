#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkSubAreaRequestFlags.h"
#include "types.h"

struct UnkElement_7100eea334 {
    base::global::CStrId id;
    UnkSubAreaRequestFlags flags;
};
static_assert(sizeof(UnkElement_7100eea334) == 0x10, "UnkElement_7100eea334 layout");

struct UnkReqQueue_b189 {
    void** vtable;
    UnkElement_7100eea334* read;
    UnkElement_7100eea334* write;
    u64 count;
    UnkElement_7100eea334 storage[64];
};
static_assert(sizeof(UnkReqQueue_b189) == 0x420, "UnkReqQueue_b189 layout");
