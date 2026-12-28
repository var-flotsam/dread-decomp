#pragma once

// A read-only three-float vector in .rodata, (1, 1, 1), right after the zero vector g_unk_710164779c
// (base/math/UnkZeroVector3.h): the scale several units copy as their default. The name is inferred
// (data/global_names.csv, tools/rename_global.py); the engine's own is not known.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/math/CVector.h"

extern const base::math::CVector3D g_vector3d_one;
