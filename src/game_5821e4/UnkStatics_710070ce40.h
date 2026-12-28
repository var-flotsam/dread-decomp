#pragma once

// UnkStatics_710070ce40: one definition for the 2 sources that each wrote it out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "UnkStaticInit.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflTypeDtors.h"
#include "base/reflection/UnkReflTypeGlobals.h"
#include "game/UnkTUInit.h"
#include "types.h"

struct UnkStatics_710070ce40 {
    unk_static_init::HeaderIds ids;
    u8 pad_0x18[0x8];
    u8 field_0x20[8];
};
