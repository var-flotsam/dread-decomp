#pragma once

// Two read-only three-float vectors in .rodata, side by side and both zero, that several units copy as their
// default: g_unk_710164779c (two spit attacks' static vectors, a facing test's reference) and
// g_unk_7101647790 (the rumble players' offsets, a movement's velocity reset, the transform defaults'
// angles). The names are placeholders.
//
// Names, layouts and comments in this file: (checked #1411)

#include "base/math/CVector.h"

extern const base::math::CVector3D g_unk_7101647790;
extern const base::math::CVector3D g_unk_710164779c;
// The two-float zero vector 0x10 before them, the default several units copy for a 2D offset.
extern const base::math::CVector2D g_unk_7101647780;
// The two-float zero vector before that one, a default several constructors copy (the sensor, quarantine door
// and mushroom platform components' among them).
extern const base::math::CVector2D g_unk_7101647778;
// (1, 1), not zero: the two-float vector between them, an explosion effect's attribute default, and what the
// HUD subtracts from a doubled position.
extern const base::math::CVector2D g_unk_7101647788;
