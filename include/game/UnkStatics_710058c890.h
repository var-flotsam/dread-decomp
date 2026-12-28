#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkStaticInitIds.h"
#include "types.h"

struct UnkStatics_710058c890 {
    unk_static_init::HeaderIds ids;
    u8 pad_0x18[0x8];
    base::global::StrIdBase field_0x20;
    unk_static_init::UnkFilePathStrIdBase field_0x28;
    unk_static_init::UnkFilePathStrIdBase field_0x30;
    u8 pad_0x38[0x28];
    u8 field_0x60[0x10];
    u8 field_0x70[8];
};
