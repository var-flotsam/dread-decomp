#pragma once

// What spells the reflected collection base::global::CRntVector<std::unique_ptr<CAttackPreset>> as a member
// (CCharClassAttack's tPresets, whose type object is g_type_CRntVector_std_unique_ptr_CAttackPreset, built by CAttackPreset_InitStatics under
// that name): the array of owned attack presets. A member of it needs no more of CAttackPreset than its name
// (reflected/CAttackPreset.h lays the class out).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <memory>

#include "base/global/CRntVector.h"

class CAttackPreset;
