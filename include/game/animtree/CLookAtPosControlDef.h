#pragma once

// CLookAtPosControlDef: functions and globals of this translation unit that other files use (tools/tu_map.py unit 419,
// 0x71002e6d20-0x71002e7a30). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// A vtable laid out with this unit's data; the CLookAtPosControlDef and CLookAtEntityControlDef copies and
// destructors store it between their own and CBoneControlDef's (g_unk_7101a21af8).
extern void* g_unk_7101a21fc8[];
