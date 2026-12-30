#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// CFrozenAsFrostbiteComponent::CTunableFrozenAsFrostbiteComponent (g_tunable_frozen_as_frostbite_component), as far as
// that component's unit reads it; the member names are the reflected ones.
struct UnkTunableFrostbite_7172720dc0 {
    u8 pad_0x0[0x24];
    f32 fFrostbiteColorR;     // 0x24
    f32 fFrostbiteColorG;     // 0x28
    f32 fFrostbiteColorB;     // 0x2c
    f32 fFrostbiteColorMinA;  // 0x30
    f32 fFrostbiteColorMaxA;  // 0x34
};
