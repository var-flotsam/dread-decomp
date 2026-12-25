#pragma once

// CAutclastChargeAttack: functions and globals of this translation unit that other files use (tools/tu_map.py unit 555,
// 0x71003b4280-0x71003b8158). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "types.h"

struct UnkAutclastChargeAttack_l3b6338;
struct UnkFxObject_ovb0041;
struct UnkModelManager;
struct UnkAutclastBody_ovb0088;

extern void* g_unk_7101a2aef8[];  // The listener's vtable.
extern void* g_unk_7101a2ae00[];  // The attack's vtable.
UnkFxObject_ovb0041* fn_71003b7db0(UnkModelManager* self, const void* path, u32 layer, u32 request);
// Whether the actor has a clear path from `from` along `to`.
bool fn_71003b514c(UnkAutclastBody_ovb0088* actor, const base::math::CVector2D* from, const base::math::CVector2D* to);
void fn_71003b69b0(UnkAutclastChargeAttack_l3b6338* self);
