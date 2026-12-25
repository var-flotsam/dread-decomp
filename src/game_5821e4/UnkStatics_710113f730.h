#pragma once

// UnkStatics_710113f730: one definition for the 2 sources that each wrote it out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "UnkStaticInit.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CGrabComponent.h"
#include "types.h"

struct UnkStatics_710113f730 {
    unk_static_init::HeaderIds ids;
    base::global::StrIdBase field_0x18;
    base::global::StrIdBase field_0x20;
    u8 pad_0x28[0x18];
    u8 field_0x40[8];
};
