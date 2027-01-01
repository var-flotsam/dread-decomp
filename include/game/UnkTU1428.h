#pragma once

// UnkTU1428: functions of this translation unit that other files call (tools/tu_map.py unit 1428,
// 0x710093b200-0x71009506b0). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkBallMode_l93efdc;
struct UnkBallStep_l942550;
struct UnkEdgeHit_l943f3c;
struct UnkEdgeMovement_l943f3c;
struct UnkFloorMovement_l948e50;
struct UnkMorphBallDamp;
struct UnkMorphBall_l93f98c;
struct UnkMorphBall_eb64;
struct UnkEventOwner_m_ovb0137;
struct UnkEnergyWaveCompB_b49;
struct UnkEnergyWaveObject_b49;
void fn_710094f8f0(UnkEnergyWaveCompB_b49* comp, UnkEnergyWaveObject_b49* object);
void* fn_710094c9ac(UnkEventOwner_m_ovb0137* owner);
void fn_710094b508(void* object);
void fn_710093ed64(UnkMorphBall_eb64* self);
void fn_710093efdc(UnkBallMode_l93efdc* self, u32 a, u32 b, u32 c);
void fn_710093fab8(UnkMorphBall_l93f98c* self, f32 dt, bool rolling);
bool fn_71009438e8(UnkMorphBallDamp* self);  // whether the ball can turn
void fn_7100942550(UnkBallStep_l942550* self, f32 dt);
void fn_7100943f3c(UnkEdgeMovement_l943f3c* self, UnkEdgeHit_l943f3c* contact, bool follow);
void fn_7100948e50(UnkFloorMovement_l948e50* self);
