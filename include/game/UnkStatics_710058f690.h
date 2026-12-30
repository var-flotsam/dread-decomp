#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkStaticInitIds.h"
#include "types.h"

// The statics of a unit that has three string ids at +0x20.
struct UnkStatics_710058f690 {
    unk_static_init::HeaderIds ids;
    u8 pad_0x18[0x8];
    base::global::StrIdBase field_0x20;
    base::global::StrIdBase field_0x28;
    base::global::StrIdBase field_0x30;
    u8 field_0x38[8];
};
static_assert(sizeof(UnkStatics_710058f690) == 0x40, "UnkStatics_710058f690 layout");
