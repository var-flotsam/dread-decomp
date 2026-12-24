#pragma once

// CBoneControlDef: functions and globals of this translation unit that other files use (tools/tu_map.py unit 408,
// 0x71002e1140-0x71002e1f50). One declaration per symbol: include this instead of declaring one.
// Inferred names, layouts and comments are unchecked unless marked.
#include "types.h"

// CBoneControlDef's vtable: its constructors store it over CAnimatedNodeDef's (g_unk_7101a21718), and the
// CLookAtEntityControlDef and CLookAtPosControlDef destructors reset to it on the way down.
extern void* g_unk_7101a21af8[];
