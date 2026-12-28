#pragma once

// UnkTU2177: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2177,
// 0x7100c66ab0-0x7100c77e78). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkElem188;
struct UnkTUHeader;

void fn_7100c66ab0(void* vector);
extern UnkTUHeader g_unk_7172791e70 __attribute__((visibility("hidden")));
extern base::global::CStrId g_unk_7172791e88 __attribute__((visibility("hidden")));
extern base::global::CRntVector<UnkElem188> g_unk_7172791e48;
