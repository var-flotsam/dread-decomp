#pragma once

// CParams: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1466,
// 0x71009a4770-0x71009afd3c). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTUProperty.h"
#include "types.h"

struct UnkGrappleMoveState_B71a6;
struct UnkFootstepMode;
struct UnkHangMoveState_A6_b70;
bool fn_71009ae798(UnkFootstepMode* mode);
void* fn_71009ad440(UnkHangMoveState_A6_b70* state);
extern void* g_unk_7101a874f0[];
u32 fn_71009a60fc();
struct UnkAirMoveState_B71a6;
struct UnkAirWords_B71a6;
struct UnkAirRequest_B71a6;
// Whether the movement state accepts the point (three words) for the request.
bool fn_71009a64cc(UnkAirMoveState_B71a6* state, const UnkAirWords_B71a6* words, s32 a, UnkAirRequest_B71a6* req,
                   s32 b);
extern void* g_unk_7101a87520[];
// A tunable of this unit, read by its users in other files.
extern UnkTunable g_tunable_samus_magnet_glove_movement_state;
bool fn_71009ad430(UnkGrappleMoveState_B71a6* state);
