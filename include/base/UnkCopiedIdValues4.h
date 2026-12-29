#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

// An id and four values, assigned member by member (game/UnkReleasedStrIdRecords.h's UnkIdValues4 only moves).
struct UnkCopiedIdValues4 {
    base::global::CStrId id;
    u32 field_0x8;
    u32 field_0xc;
    u32 field_0x10;
    u32 field_0x14;

    UnkCopiedIdValues4& operator=(const UnkCopiedIdValues4& other) {
        id = other.id;
        field_0x8 = other.field_0x8;
        field_0xc = other.field_0xc;
        field_0x10 = other.field_0x10;
        field_0x14 = other.field_0x14;
        return *this;
    }
};
static_assert(sizeof(UnkCopiedIdValues4) == 0x18, "UnkCopiedIdValues4 layout");
