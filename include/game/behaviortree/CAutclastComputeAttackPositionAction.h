#pragma once

// CAutclastComputeAttackPositionAction: functions and globals of this translation unit that other files use (tools/tu_map.py unit 554,
// 0x71003b2be0-0x71003b4280). One declaration per symbol: include this instead of declaring one.
// Inferred names, layouts and comments are unchecked unless marked.
#include "base/math/CVector.h"
#include "types.h"

struct UnkAutclastAction_l3b3e10;
struct UnkPolygon2D;

extern void* g_unk_7101a2ad48[];  // The node's vtable.
bool fn_71003b381c(UnkAutclastAction_l3b3e10* self, u32 edge, const UnkPolygon2D* polygon,
                   const base::math::CVector2D* point);
