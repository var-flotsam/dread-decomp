#pragma once

// What spells the reflected collection base::global::CRntVector<std::unique_ptr<CEnemyPreset>> as a member
// (CCharClassAIComponent's tPresets, whose type object is g_unk_71726e36c8, built by CEnemyPreset_InitStatics under
// that name): the array of owned presets. A member of it needs no more of CEnemyPreset than its name
// (reflected/CEnemyPreset.h lays the class out).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <memory>

#include "base/global/CRntVector.h"

class CEnemyPreset;
