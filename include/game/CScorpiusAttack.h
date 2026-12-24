#pragma once

// CScorpiusAttack: functions of this translation unit that other files call (tools/tu_map.py unit 1016,
// 0x7100686298-0x7100686c40). One declaration per function: include this instead of declaring one.
// Inferred names, layouts and comments are unchecked unless marked.
#include "reflected/CAttack.h"
#include "types.h"

struct UnkGasAttack;
void fn_7100686960(UnkGasAttack* self, const void* name, u32 arg, f32 a, f32 b);
void fn_710068685c(CAttack* self, f32 dt);
