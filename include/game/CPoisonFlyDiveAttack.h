#pragma once

// CPoisonFlyDiveAttack: functions of this translation unit that other files call (tools/tu_map.py unit 950,
// 0x7100630f68-0x7100633be4). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkThermalComponent_ovb0097;
struct UnkWeakTarget;

void fn_7100631c90(void* self);
UnkThermalComponent_ovb0097* fn_710063337c(UnkWeakTarget* entity);
