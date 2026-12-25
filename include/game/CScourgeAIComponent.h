#pragma once

// CScourgeAIComponent: functions of this translation unit that other files call (tools/tu_map.py unit 1035,
// 0x710069ef40-0x71006a0bb0). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "types.h"

struct UnkProbeQuery_l6a01f8;
struct UnkScourgeAI_ovb0115;
struct UnkScourgeAI_b58a4;
void fn_710069f604(UnkScourgeAI_b58a4* self, f32 value, f32 distance);
bool fn_710069fe28(UnkScourgeAI_ovb0115* self, f32 angle, f32 range, f32 width, const base::math::Vector3* pos, const base::math::Vector3* forward, const base::math::Vector3* up, u32 mask, UnkProbeQuery_l6a01f8* query, f32* distance, bool flag);
