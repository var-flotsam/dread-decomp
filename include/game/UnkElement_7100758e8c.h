#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkTileEntries_l758e8c.h"
#include "types.h"

// An element (0x48 bytes) of the vector fn_7100758e8c erases from.
struct UnkElement_7100758e8c {
    u64 field_0x0;
    u32 field_0x8;
    base::global::CStrId id;         // 0x10
    UnkTileEntries_l758e8c entries;  // 0x18
    bool field_0x40;

    UnkElement_7100758e8c(UnkElement_7100758e8c&& other)
        : field_0x0(other.field_0x0), field_0x8(other.field_0x8), id(other.id),
          entries(static_cast<UnkTileEntries_l758e8c&&>(other.entries)), field_0x40(other.field_0x40) {}
};
static_assert(sizeof(UnkElement_7100758e8c) == 0x48, "UnkElement_7100758e8c layout");
