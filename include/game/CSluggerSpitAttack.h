#pragma once

// CSluggerSpitAttack: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1060,
// 0x71006c01d0-0x71006c4528). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "types.h"

// The spit's launch direction, worked out on first use (the unit's initialiser sets it to zero).
extern base::math::CVector3D g_unk_7172707b90;

struct UnkSluggerSpitAttack_b46a2;
struct UnkSluggerAimTrack_l6c0e38;
struct UnkSluggerAim_l6c0e38;

extern void* g_unk_7101a64db0[];
void fn_71006c0e38(UnkSluggerSpitAttack_b46a2* attack, bool mode, base::math::Vector3* angles);
void fn_71006c1c04(UnkSluggerAim_l6c0e38* self, bool mode, base::math::Vector3* angles, bool* ok, UnkSluggerAimTrack_l6c0e38* track, base::math::Vector3* p0, base::math::Vector3* p1, f32* f0, f32* f1, base::math::Vector3* p2, f32* f2, bool flag);

struct UnkSluggerSpitAttack_l6c2290;
// Plays the turn towards the target; whether it was sent.
bool fn_71006c2290(UnkSluggerSpitAttack_l6c2290* self);
