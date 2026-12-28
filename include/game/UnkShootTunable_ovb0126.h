#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// CShootActivatorComponent::CTunableShootActivatorComponent's fields (reflection).
struct UnkShootTunable_ovb0126 {
    u8 pad_0x0[0x24];
    f32 volume_min;               // fVolumeMin
    f32 decrease_volume_factor;   // fDecreaseVolumeFactor
    f32 pitch_min;                // fPitchMin
};
