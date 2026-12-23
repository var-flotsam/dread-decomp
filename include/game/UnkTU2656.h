#pragma once

// UnkTU2656: functions of this translation unit that other files call (tools/tu_map.py unit 2656,
// 0x7101053650-0x7101053e24). One declaration per function: include this instead of declaring one.
// Names and layouts are placeholders.
#include "base/math/CVector.h"
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkVec;
struct UnkVec_710048a194;
// Fades the screen from a colour (three floats) at `alpha` over `time`; with `request` the player's input
// component is asked for an input request meanwhile.
void fn_7101053850(void* effects, const UnkVec_710048a194* color, bool request, f32 time, f32 alpha);
bool fn_7101053a0c(void* effects);
bool fn_7101053a7c(void* effects);
bool fn_7101053a98(void* state);
void fn_710105383c(void* effects);
// Flashes the screen through the game manager's effect player: colour, two zeros, time.
void fn_7101053c14(void* fx, const base::math::CVector3D* color, f32 a, f32 b, f32 time);
void fn_7101053968(void* effects, base::math::Vector3* a, base::math::Vector3* b, f32 x, f32 y, f32 z);
