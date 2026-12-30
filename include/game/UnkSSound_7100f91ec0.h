#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

// CEnvironmentSoundData::SSound, its id copied.
struct UnkSSound_7100f91ec0 {
    base::global::CStrId id;
    u64 field_0x8;
    u64 field_0x10;
    u32 field_0x18;

    UnkSSound_7100f91ec0(const UnkSSound_7100f91ec0& other) = default;
};
