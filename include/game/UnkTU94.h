#pragma once

// UnkTU94: functions and globals of this translation unit that other files use (tools/tu_map.py unit 94,
// 0x71000efdb0-0x71000f3410). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkTypedRefWriter;
struct UnkReflType;
extern UnkReflType g_unk_7101d67d80;  // SBaseContext's class descriptor.
void fn_71000f0648(UnkTypedRefWriter* writer);
