#pragma once

// UnkTU2656: functions of this translation unit that other files call (tools/tu_map.py unit 2656,
// 0x7101053650-0x7101053e24). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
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
// Fades the screen to a colour at `alpha` over `duration`, after `delay` (none: at once).
void fn_7101053c14(void* fx, f32 delay, f32 duration, const base::math::CVector3D* color, f32 alpha);
void fn_7101053968(void* effects, base::math::Vector3* a, base::math::Vector3* b, f32 x, f32 y, f32 z);
struct UnkScreenFadeState_b48a3;
bool fn_7101053a1c(UnkScreenFadeState_b48a3* self, f32 t);
