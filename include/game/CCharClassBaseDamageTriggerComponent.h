#pragma once

// CCharClassBaseDamageTriggerComponent: functions of this translation unit that other files call (tools/tu_map.py unit 1561,
// 0x7100a45414-0x7100a461c0). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkCharClassDamageTrigger_b0119;
struct UnkHeatActor_ovb0083;
struct UnkHeatRoom_ovb0083;
struct UnkBaseDamageTrigger3;
struct UnkLiquidPoolActor_ovb0075;
struct UnkLiquidPoolComponent_ovb0075;
struct UnkLiquidPoolDtor_ovb0075;
struct UnkLiquidPool_b44a2;
void fn_7100a45cac(UnkLiquidPool_b44a2* self);
void fn_7100a45a84(UnkLiquidPoolDtor_ovb0075* self);
void fn_7100a45f08(UnkLiquidPoolComponent_ovb0075* self, UnkLiquidPoolActor_ovb0075* actor, const base::math::Vector3* pos);
void fn_7100a45a30(UnkBaseDamageTrigger3* self);
void fn_7100a45f04(UnkHeatRoom_ovb0083* self, UnkHeatActor_ovb0083* actor);
void fn_7100a45ac4(UnkCharClassDamageTrigger_b0119* self, f32 dt);
