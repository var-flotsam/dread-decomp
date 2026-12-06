#pragma once

// What spells the reflected collection base::global::CRntVector<std::unique_ptr<CAttackPreset>> as a member
// (CCharClassAttack's tPresets, whose type object is g_unk_71726b28e0, built by CAttackPreset_InitStatics under
// that name): the array of owned attack presets. A member of it needs no more of CAttackPreset than its name
// (reflected/CAttackPreset.h lays the class out).
#include <memory>

#include "base/global/CRntVector.h"

class CAttackPreset;
