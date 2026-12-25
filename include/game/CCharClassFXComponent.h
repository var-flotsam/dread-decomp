#pragma once

// CCharClassFXComponent: functions of this translation unit that other files call (tools/tu_map.py unit 1189,
// 0x710078f480-0x7100790100). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkFxEntry_l78f700;
void fn_710078fe5c(base::global::CRntVector<UnkFxEntry_l78f700>* paths, u32 capacity);
