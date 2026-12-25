#pragma once

// UnkTU210: globals of this translation unit that more than one file uses (tools/tu_map.py unit 210,
// 0x710016e75c-0x7100170300). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

namespace base {
namespace math {
struct CVector3D;
}
}  // namespace base

struct UnkSlot_b0235;
struct UnkOwner_710016fa84;

extern UnkSlot_b0235* g_unk_716e34c420[];  // the slot table (game/UnkSlot_b0235.h)
extern u32 g_unk_716e34e428;               // the top of the slot table's used part
extern UnkSlot_b0235* g_unk_716e34e430[];  // slots queued for release
extern u32 g_unk_716e352430;               // how many are queued
extern void** g_unk_716e34c3c0;
extern u32 g_unk_716e34c3c8;
extern void* g_unk_716e34c3d0;
extern u32 g_unk_716e34c3d8;

// The two axes perpendicular to `up` that a particle's quad spans (game_lo/fn_710016fa84.cpp).
void fn_710016fa84(UnkOwner_710016fa84* self, const base::math::CVector3D* up,
                   const base::math::CVector3D* rot, base::math::CVector3D* side,
                   base::math::CVector3D* fwd);
