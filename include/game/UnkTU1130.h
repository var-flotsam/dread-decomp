#pragma once

// UnkTU1130: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1130,
// 0x7100706818-0x71007080dc). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkSelf_nq41;
extern void* g_unk_7101a6bff8[];  // The member's vtable.
void fn_7100706818(UnkSelf_nq41* self, void* owner);  // The path query's constructor.
void fn_71007071e0(UnkSelf_nq41* self);
void fn_7100708034(void* self, void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, void* a7, u32 a8);
