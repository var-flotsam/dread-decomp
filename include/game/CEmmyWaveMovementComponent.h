#pragma once

// CEmmyWaveMovementComponent: functions of this translation unit that other files call (tools/tu_map.py unit 796,
// 0x71005022a0-0x71005035c4). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkChargeComponent;
void CEmmyWaveMovementComponent_SetSizeAndRescaleShapeAndFX(UnkChargeComponent* self, u32 mode, f32 value);
