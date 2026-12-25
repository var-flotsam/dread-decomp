#pragma once

// UnkTU442: functions of this translation unit that other files call (tools/tu_map.py unit 442,
// 0x710035debc-0x710035fa0c). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkElem.h"
#include "types.h"
void fn_710035f70c(base::global::CRntVector<UnkElem>* self, UnkElem* value);
void fn_710035f810(base::global::CRntVector<UnkElem>* self, UnkElem* value, u32 index);
