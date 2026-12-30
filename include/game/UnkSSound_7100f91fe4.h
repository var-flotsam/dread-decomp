#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/UnkTwoStepStrId.h"
#include "types.h"

// CEnvironmentSoundData::SSound, its id moved.
struct UnkSSound_7100f91fe4 {
    UnkMovedStrId id;
    u64 field_0x8;
    u64 field_0x10;
    u32 field_0x18;

    UnkSSound_7100f91fe4(UnkSSound_7100f91fe4&& other) = default;
};
