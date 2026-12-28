#pragma once

// CTrack: functions of this translation unit that other files call (tools/tu_map.py unit 44,
// 0x710006ad58-0x710006b6a4). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
void fn_710006b5dc(void* self);  // Derived classes call it as their base's destructor.
// CTrack's vtable: the base destructor resets to it, and derived tracks' constructors and copies store it first.
extern void* g_unk_7101a1a138[];
