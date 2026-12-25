#pragma once

// UnkTU2666: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2666,
// 0x7101076e20-0x7101097e40). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"
extern base::global::CStrId g_unk_7172a01968[2] __attribute__((visibility("hidden")));
s32 fn_7101097578(const char* name);

void fn_7101156058(void* self, u64 hash, f32 x, f32 y, bool a, bool b, f32 z);
void* fn_71010973c0(void* self, const void* path, u32 a, u32 b);
