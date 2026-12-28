#pragma once

// A read-only four-float vector in .rodata, (0, 0, 0, 0), that several units copy as a default colour or
// offset.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/math/CVector4D.h"

extern const base::math::CVector4D g_unk_71016477b4;
