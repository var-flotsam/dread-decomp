#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkStaticInitIds.h"
#include "types.h"

// The statics of a unit that has two string ids at +0x20.
struct UnkIdStatics20 {
    unk_static_init::HeaderIds ids;
    u8 pad_0x18[0x8];
    base::global::StrIdBase field_0x20;
    base::global::StrIdBase field_0x28;
    u8 field_0x30[8];
};
static_assert(sizeof(UnkIdStatics20) == 0x38, "UnkIdStatics20 layout");
