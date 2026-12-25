#pragma once

// CTutorialComposition: functions of this translation unit that other files call (tools/tu_map.py unit 1727,
// 0x7100b88a68-0x7100b892d4). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

struct UnkTutorialComposition;
struct UnkTutorialRequest;
void fn_7100b8903c(UnkTutorialComposition* self, UnkTutorialRequest* request);
bool fn_7100b88f10(UnkTutorialComposition* self, const base::global::CStrId* text);
