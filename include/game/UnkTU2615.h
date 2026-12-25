#pragma once

// UnkTU2615: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2615,
// 0x7100fb790c-0x7100fb969c). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

struct UnkApCallback_la6faf0;

extern void* g_unk_71729efa48;
void fn_7100fb790c(void* self);
bool fn_7100fb7a1c(f32 a, f32 b, void* manager, const base::global::CRntVector<base::global::CStrId>* names, bool stop, bool lower, void* text, UnkApCallback_la6faf0 callback);
