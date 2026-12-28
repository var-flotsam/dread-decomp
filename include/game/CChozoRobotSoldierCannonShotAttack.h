#pragma once

// CChozoRobotSoldierCannonShotAttack: functions and globals of this translation unit that other files use (tools/tu_map.py unit 680,
// 0x7100464700-0x7100467e70). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "types.h"

struct UnkLineOfFire_l477e48;

namespace base::math {
struct Matrix44;
}

struct UnkAimSamples_b8fb48;
struct UnkCannonShot_l464fc4;

extern u8 g_unk_71726cbb88[];
extern void* g_unk_7101a383a0[];  // the cannon shot attack's vtable
void fn_7100467cc4(UnkAimSamples_b8fb48* self, s32 capacity);
extern UnkAimSamples_b8fb48 g_unk_71726cb9c8;
extern bool g_unk_71726cb9c0;
f32 fn_710046534c(UnkCannonShot_l464fc4* self);
// The aim sample for an angle in degrees, turned and moved into frame.
base::math::Matrix44 fn_71004674d8(void* self, const base::math::Matrix44& frame, f32 angle);
bool fn_7100464be8(UnkLineOfFire_l477e48* self, const base::math::Vector3* pos, void* ignore, u32 flags);
